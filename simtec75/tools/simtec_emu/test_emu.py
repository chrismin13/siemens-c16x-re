"""python3 -m unittest tools.simtec_emu.test_emu

The interpreter against Ghidra's listing and against the Python replicas of the firmware, which were checked against RAM reads of the car.
The patched program (ecu/simtec75/program) against stock: identical with its switches off.
"""
import random
import re
import sys
import unittest

try:
    from tools.drivelog.airpath import AirPath, div
    from tools.drivelog.powertrain import surface
except ImportError:
    AirPath = div = surface = None
from .airloop import AirLoop, Plant
from .asm import assemble
from .cpu import REPO, SIMTEC, Cpu, EmulatorError
from .engineloop import Car, CutLoop, EngineLoop, KMH_PER_KRPM, W

sys.path.insert(0, str(SIMTEC / "program"))
import build  # noqa: E402
from patches import FW, RAM, RAM_END  # noqa: E402

V5 = (SIMTEC / "custom/out/SA58300A_custom_v5.dr").read_bytes()
STOCK_CAL = (SIMTEC / "sps/SA58300A.dr").read_bytes()


class Emulator(unittest.TestCase):
    def test_instruction_lengths_against_ghidra(self):
        c, listing = Cpu(), {}
        for f in (SIMTEC / "re/decomp").glob("*.c"):
            s = f.read_text(errors="replace")
            for m in re.finditer(r"^0([0-9a-f]{5})  (?:\w+: )?(\S+)", s[s.find("---- disassembly"):], re.M):
                listing[int(m[1], 16)] = m[2]
        at, n = sorted(listing), 0
        for a, b in zip(at, at[1:]):
            if a >= 0x94000 and b - a <= 4 and not (bytes(c.b[a + 2:a + 4]) in (b"\xDB\x00", b"\xCB\x00", b"\xDB\xFF") or listing[a] in ("rets", "ret") or a == 0x9FDE2):       # gaps between functions
                self.assertEqual(c.lib.oplen(c.b[a]), b - a, f"{a:06x} {listing[a]}")
                n += 1
        self.assertGreater(n, 90000)

    def test_library(self):
        c = Cpu()
        for fn, args, want in ((0xA4B74, (0x8000, 0x4000), 0x2000), (0xA4504, (100, 200), 0x8000), (0xA461A, (1000, 2000, 4000), 500), (0xA438A, (0, 10000, 0x8000), 5000),
                               (0xA4D2E, (60000, 200, 5), 65535), (0xA4D2E, (3000, 80, 5), 7500), (0xA4EB2, (5, 9), 0), (0xA42E6, (65000, 900), 65535)):
            self.assertEqual(c.call(fn, *args), want)

    def test_word_access_at_an_odd_address_is_an_error(self):
        c = Cpu()
        code, _ = assemble("mov r12,#0xd781\n mov r4,[r12]\n rets", 0xE7000, {})
        c.load(0xE7000, code)
        with self.assertRaises(EmulatorError):
            c.call(0xE7000)

    def test_torque_to_charge_map_against_replica(self):
        c, m, rnd = Cpu(), AirPath(), random.Random(1)
        for _ in range(300):
            rpm32, nm = rnd.randrange(20, 200), rnd.randrange(0, 4000)
            self.assertLessEqual(abs(c.call(MAP2D, 0xA2A0, rpm32, nm) - surface(m.inverse, rpm32, nm)), 2)

    def test_throttle_setpoint_against_replica(self):
        a = AirLoop(1500, 30)
        c, m = a.c, a.m
        for rpm, nm in ((900, 20), (1500, 30), (2500, 70), (3500, 40)):
            for _ in range(150):
                a.step(rpm, nm)
            cmd = m.command(rpm, c["E50A"], slope=c["E096"], offset=c["E094"], density=c["D6F4"], baro=c["D768"])
            self.assertLessEqual(abs(cmd.flow - c["D760"]), 2)
            self.assertLessEqual(abs(cmd.pressure - c["D762"]), 40)
            self.assertLessEqual(abs(cmd.area - c["D76C"]), 4)
            self.assertLessEqual(abs(div(c["D76E"] - c.s["D752"] << 15, 32767 + c.s["D6FC"]) - c["D770"]), 2)


MAP2D = 0xA3C84      # lib_map2d_u16_x8y16


def ram(c):
    """RAM that belongs to the firmware, without the register bank, the stacks and the interpreter's own scratch registers.
    Without the few bytes the new code owns, too: the stock program never touches them."""
    skip = set(range(RAM, RAM_END)) | set(range(0xF290, 0xF2B0)) | set(range(0xE012, 0xE092)) | set(range(0xF200, 0xF290)) | set(range(0xFE00, 0xFF20))
    return bytes(0 if a in skip else c.b[a] for a in range(0xC000, 0x10000))


class FuelReturn(unittest.TestCase):
    """Fuel return after an overrun cut: v5 ends the staging at once when the clutch is pressed, and keeps it in gear (0x709F0)."""

    @staticmethod
    def coast(cal, clutch):
        e = CutLoop(calibration=cal, car=Car(drag_nm=10), settle=4)
        e.gear, e.locked, e.clutch_nm, e.rpm = 3, True, 250.0, 1900.0
        e.omega, e.kmh = e.rpm * W, 1.9 * KMH_PER_KRPM[2]
        for _ in range(150):
            e.step(12)
        cut, skipped, low, since = False, 0, 9999, 0
        for _ in range(1200):
            cut = cut or e.state == 5 and e.c["F6E8"] & 255 == 255
            e.brake_n = 900.0 if cut else 0.0
            if cut and clutch and e.rpm < 1400:
                e.clutch_nm, e.locked = 0.0, False
            e.step(0)
            if cut and e.state != 5:
                since += 1
                skipped += e.c["F6E8"] & 255 != 0
                low = min(low, e.rpm)
                if since > 200:
                    break
        return low, skipped, e.faults()

    def test_clutch_ends_the_staging_and_gear_keeps_it(self):
        v4 = (SIMTEC / "custom/out/SA58300A_custom_v4.dr").read_bytes()
        (low4, skip4, _), (low5, skip5, faults) = self.coast(v4, True), self.coast(V5, True)
        self.assertGreater(low5, low4 + 25)
        self.assertGreater(skip4, 30)
        self.assertLess(skip5, 10)
        self.assertEqual(faults, [])
        self.assertGreater(self.coast(V5, False)[1], 60)        # in gear the return stays soft


class Program(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.img, cls.listing = build.program()
        cls.stock = build.STOCK.read_bytes()

    def test_only_the_hooks_the_new_code_and_the_crc_change(self):
        allowed = {0, 1}
        for _, hooks, at, code, _ in self.listing:
            allowed |= set(range(at - build.BASE, at - build.BASE + len(code)))
            for hook in hooks:
                allowed |= set(range(hook - build.BASE, hook - build.BASE + 4))
        self.assertEqual(len(self.img), len(self.stock))
        self.assertEqual({i for i, (x, y) in enumerate(zip(self.img, self.stock)) if x != y} - allowed, set())

    def test_switched_off_is_stock(self):
        """Every firmware RAM byte equal after every 10 ms, with a calibration that has never heard of the new items."""
        for cal in (None, V5):
            a, b = AirLoop(1200, 25, calibration=cal), AirLoop(1200, 25, program=self.img, calibration=cal)
            rnd = random.Random(2)
            for i in range(300):
                if i % 25 == 0:
                    rpm, nm = rnd.uniform(600, 5000), rnd.uniform(5, 120)
                a.step(rpm, nm)
                b.step(rpm, nm)
                self.assertEqual(ram(a.c), ram(b.c), f"step {i}")

    def test_idle_is_untouched_with_the_lead_switched_on(self):
        stock = STOCK_CAL
        a, b = (AirLoop(850, 25, program=i, calibration=c, state=2, idle=True) for i, c in ((None, stock), (self.img, build.calibration(stock))))
        for i in range(300):
            for x in (a, b):
                x.step(850 + 40 * (i // 40 % 2), 25 + 8 * (i // 25 % 3), idle=True)
            self.assertEqual(ram(a.c), ram(b.c), f"step {i}")

    def test_lead_opens_further_then_settles_on_the_same_place(self):
        stock = STOCK_CAL
        flat = Plant(stop=0, learnt=0)
        a, b = (AirLoop(1500, 22, program=i, calibration=c, plant=flat)
                for i, c in ((None, stock), (self.img, build.calibration(stock, {"al_on": 1, "al_up": [48, 48, 44, 38, 20, 8, 0, 0]}))))
        most, soon = [0, 0], []
        for i in range(250):
            for k, x in enumerate((a, b)):
                x.step(1500, 60)
                most[k] = max(most[k], x.plate_pct)
            if i == 14:
                soon = a.true_nm, b.true_nm
        self.assertGreater(most[1], most[0] + 2)
        self.assertGreater(soon[1], soon[0] + 10)
        self.assertLess(abs(a.plate_pct - b.plate_pct), 0.15)
        self.assertLess(abs(a.true_nm - b.true_nm), 0.6)

    def test_pump_primes_at_ignition_on_only_when_switched_on(self):
        stock = STOCK_CAL
        for img, cal, want in ((None, stock, (0, 0)), (self.img, stock, (0, 0)), (self.img, build.calibration(stock), (1, 3))):
            c = Cpu(img, cal)
            c.bit("FDBE", 0, 1)                  # engine stopped, after-run
            c.call(0xDFC92, limit=2000000)
            self.assertEqual((c.bit("FDE8", 14), c["F674"]), want)
            c.call(0xD4E5C)                      # the timer has run out: the pump always stops
            self.assertEqual(c.bit("FDE8", 14), 0)

    def test_keeps_the_callers_registers(self):
        c = Cpu(self.img, build.calibration(STOCK_CAL))
        c.b[0xCADA] = 50
        for want, now in ((1000, 200), (200, 1000), (500, 500), (0, 65535), (65535, 0)):
            c["D760"], c["D6E8"] = want, now
            for n in (6, 7, 8, 9, 11, 15):
                c.r(n, 0x1111 * n)
            before = [c.r(n) for n in range(16)]
            c.call(self.listing[0][2])
            after = [c.r(n) for n in range(16)]
            for n in (0, 6, 7, 8, 9, 11, 15):
                self.assertEqual(before[n], after[n], f"r{n}")

    def test_items_do_not_overlap(self):
        used = {}
        for p in build.PATCHES:
            for i in p.items:
                for a in range(i.address, i.address + len(i.encode(build.VALUES[i.name]))):
                    self.assertNotIn(a, used, f"{i.name} and {used.get(a)}")
                    used[a] = i.name
        self.assertLess(max(used), 0x78000)

    def test_whole_torque_path_switched_off_is_stock(self):
        """The same with idle control, engine states, fan, cruise and Level 2 running, foot and load moving."""
        a, b = (EngineLoop(i, V5, settle=2) for i in (None, self.img))
        for i in range(700):
            for e in (a, b):
                e.extra_nm = 10 * (i // 90 % 2)
                e.step((0, 1, 6, 0, 25, 2, 0)[i // 100])
            self.assertEqual(ram(a.c), ram(b.c), f"step {i}")

    def cruise(self, cal, target_kmh, clicks):
        c = Cpu(self.img, cal)
        c.b[0xC7DE] = clicks & 255
        entry = self.label("cruise_snap", "cruise_up" if clicks > 0 else "cruise_down")
        return c.call(entry, round(target_kmh * 128), abs(clicks) * 5 * 128) / 128

    def label(self, patch, name):
        return next(labels[name] for n, *_, labels in self.listing if n == patch)

    def test_cruise_click_goes_to_the_next_multiple_of_ten(self):
        """Not chosen for clicks (cs_on = 0), only for held buttons, but still there."""
        on = build.calibration(V5, {"cs_on": 1})
        for kmh, clicks, want in ((83, 1, 90), (83, -1, 80), (90, 1, 100), (90, -1, 80), (89.8, 1, 100), (90.2, -1, 80), (80, 3, 110), (80, -3, 50), (3, -2, 0), (117.4, 1, 120)):
            self.assertEqual(self.cruise(on, kmh, clicks), want, (kmh, clicks))
        for kmh, clicks in ((83, 1), (83, -1), (80, 3)):
            self.assertEqual(self.cruise(V5, kmh, clicks), kmh + 5 * clicks)

    def test_cruise_clicks_through_the_whole_routine(self):
        """cru_command_apply with the limits around it: 10 km/h per click in v5 on the stock program, 2 in p2."""
        def click(img, cal, target, clicks, speed):
            c = Cpu(img, cal)
            c.b[0xC7BD], c.b[0xC7D8], c.b[0xC7DE] = 3, 1, clicks & 255
            c["D19C"], c["D1AC"], c["D1AA"] = round(target * 128), round(speed * 128), 238 * 128
            c.call(0xB440E)
            return c["D19C"] / 128
        for target, clicks, speed, v5, p2 in ((83, 1, 83, 93, 85), (83, -1, 83, 73, 81), (90, 3, 89, 120, 96), (90, 4, 90, 90, 98), (90, -3, 91, 60, 84), (26, -1, 26, 25, 25), (237, 1, 237, 238, 238)):
            self.assertEqual((click(None, V5, target, clicks, speed), click(self.img, build.calibration(V5), target, clicks, speed)), (v5, p2), (target, clicks, speed))

    def cruise_drive(self, img, cal, presses, speed, seconds, target=None, follow=0.0):
        """Decoder, latch and state machine as cru_task (0b338e) calls them. presses: (from, to, bit of C7DD's source). Returns the target after every 10 ms."""
        c = Cpu(img, cal)
        c.b[0xC7D8], c.b[0xCB7F], c.b[0xC7BF], c.b[0xC8B6] = 1, 1, 9, 240
        c["D19C"], v, out = round((target or speed) * 128), speed, []
        c["FD8A"], c["FD3C"], c["FD74"] = 1 << 11, 1 << 14, 1 << 8
        for i in range(round(seconds * 100)):
            t = i / 100
            keys = sum(bit for a, b, bit in presses if a <= t < b)
            c["FD32"] = 1 << 2 | (keys & 1) << 0 | (keys >> 1 & 1) << 1
            c["D1AC"] = round(v * 128)
            c.call(0xB4600)
            if c.b[0xC7DC] == 1 or c.b[0xC7BD] == 0 or c.b[0xC7BF] == 9:
                c.b[0xC7BD] = c.b[0xC7DC]
            if c.b[0xC7BF] == 0:
                c.call(0xB3ED2)
                c.b[0xC7BF] = 9
            else:
                c.b[0xC7BF] -= 1
            out.append(c["D19C"] / 128)
            v += max(-follow, min(follow, out[-1] - v)) / 100 if follow else 0
        return out

    def steps(self, run):
        return [run[0]] + [b for a, b in zip(run, run[1:]) if a != b]

    def test_cruise_button_held_jumps_in_tens(self):
        p2 = build.calibration(V5)
        up, down = 1, 2
        for bit, start, held, want in ((up, 83, 0.2, [83, 85]), (down, 83, 0.2, [83, 81]), (up, 83, 0.8, [83, 90]), (up, 83, 1.7, [83, 90, 100]), (down, 83, 1.7, [83, 80, 70]), (up, 90, 0.8, [90, 100]),
                                       (up, 83, 6, [83, 90, 100, 110]), (down, 83, 6, [83, 80, 70, 60, 50]), (down, 41, 6, [41, 40, 30, 25]), (up, 217, 6, [217, 220, 230, 238])):
            for shift in range(0, 100, 7):                    # wherever the press falls in the 100 ms rhythm of the state machine
                a = 0.5 + shift / 1000
                self.assertEqual(self.steps(self.cruise_drive(self.img, p2, [(a, a + held, bit)], start, 8)), want, (bit, start, held, shift))
        run = self.cruise_drive(self.img, p2, [(0.5, 1.4, up)], 83, 4)
        self.assertLessEqual(run.index(90), 95)               # 0.3 s hold time and at most one round of the state machine
        self.assertEqual(self.steps(self.cruise_drive(self.img, p2, [(0.5, 8, up)], 83, 9, follow=8)), [83, *range(90, 161, 10)])      # further than 35 km/h once the car follows
        self.assertEqual(self.steps(self.cruise_drive(self.img, p2, [(0.5, 1.3, up), (1.6, 1.7, up), (1.9, 2.0, down)], 83, 4)), [83, 90, 92, 90])           # clicks after a jump

    def test_cruise_button_held_is_stock_without_the_switch(self):
        for bit in (1, 2):
            runs = [[], []]
            for r, img in zip(runs, (None, self.img)):
                r += self.cruise_drive(img, V5, [(0.5, 0.6, bit), (1.0, 3.0, bit)], 83, 4)
            self.assertEqual(*runs)

    def starter(self, img, cal, seconds, key, clutch, setup=None, running_from=None):
        """The starter task 0ce35c every 10 ms with the engine standing still. key and clutch: functions of time. Returns when the starter was on."""
        c = Cpu(img, cal)
        c["FD8A"], c["FDBE"], c.b[0xCB57] = 1 << 11, 1, 100
        for a, v in (setup or {}).items():
            c[a] |= v
        on = []
        for i in range(round(seconds * 100)):
            t = i / 100
            c["FD30"] = 1 << 14 if key(t) else 0
            c["FD40"] = 1 << 7 if clutch(t) else 0
            if running_from is not None and t >= running_from:
                c["FDBE"], c.b[0xCADA] = 8, 40
            c.call(0xCE35C)
            on.append(c["FD66"] >> 5 & 1)
        edges = [i / 100 for i, (a, b) in enumerate(zip([0] + on, on + [0])) if a != b]
        return list(zip(edges[::2], edges[1::2]))

    def test_starter_needs_the_clutch_or_a_long_hold(self):
        p2, yes, no = build.calibration(V5), lambda t: True, lambda t: False
        flick, hold = (lambda t: 1 <= t < 1.2), (lambda t: 1 <= t < 9)
        near = lambda got, want: self.assertTrue(len(got) == len(want) and all(abs(a - b) < 0.06 for g, w in zip(got, want) for a, b in zip(g, w)), (got, want))
        run = lambda *a, **k: self.starter(self.img, p2, 12, *a, **k)
        near(run(hold, yes, running_from=1.6), [(1, 1.6)])                      # as always with the clutch down
        near(run(flick, yes, running_from=1.8), [(1, 1.8)])                     # one-touch
        near(run(flick, no), [])
        near(run(lambda t: 1 <= t < 3.8, no), [])                               # not long enough
        near(run(hold, no, running_from=4.6), [(4, 4.6)])                       # override after 3 s
        near(run(lambda t: 1 <= t < 4.3, no), [(4, 4.3)])                       # ... only while the key is held
        near(run(flick, lambda t: t < 1.5), [(1, 1.5)])                         # clutch let up during one-touch
        near(run(hold, lambda t: t > 2, running_from=2.7), [(2, 2.7)])          # clutch pressed with the key already held
        near(run(lambda t: 1 <= t < 3 or 4 <= t < 6.5, no), [])                 # two holds do not add up
        near(run(hold, no, setup={0xFD9E: 1 << 10}, running_from=1.6), [(1, 1.6)])      # P0704 stored: do not wait
        near(run(flick, no, setup={0xFD9E: 1 << 10}), [(1, 1.2)])
        for cal in (V5, build.calibration(V5, {"ct_on": 0})):                   # switched off: nothing changes
            for k in (flick, hold):
                for cl in (yes, no):
                    self.assertEqual(self.starter(self.img, cal, 12, k, cl), self.starter(None, V5, 12, k, cl))

    def can(self, c, obj):
        """id, data of a message object that is being sent, or None."""
        if not c[obj] & 0x2000 and c[obj] != 0x6695:
            return None
        uar = c[obj + 2]
        return (uar & 0xFF) << 3 | uar >> 13, bytes(c.b[obj + 7:obj + 7 + (c.b[obj + 6] >> 4)])

    def hot(self, cal, raw, passes, flags=8):
        c = Cpu(self.img, cal)
        c.call(self.label("ram_clear", "ram_clear"))
        c["FDBE"], c.b[0xCB55] = flags, raw
        entry, sent = self.label("heat_and_log", "can_extra"), []
        for i in range(passes):
            for o in (FW["can_obj11"], FW["can_obj12"]):
                c[o] = 0x5555
            c.call(entry, 0x1234)
            self.assertEqual(c["D12E"], 0x1234)
            sent += [(i, *m) for o in (FW["can_obj11"], FW["can_obj12"]) if c[o] == 0x6695 and (m := self.can(c, o))]
        return c, sent

    def test_overheat_chime_and_lamp(self):
        on = build.calibration(V5, {"tl_on": 0, "tr_on": 0})
        c, sent = self.hot(on, 212, 1300)
        self.assertEqual([(i, d) for i, d, _ in sent], [(199, 0x279), (1200, 0x279)])
        self.assertEqual(sent[0][2], bytes([0x20, 3, 0x3C, 5, 0x7F]))
        self.assertEqual(c.b[RAM + 2], 1)
        for raw, flags, cal in ((208, 8, on), (212, 1, on), (212, 8, V5)):      # not hot enough, engine stopped, switched off
            c, sent = self.hot(cal, raw, 400, flags)
            self.assertEqual((sent, c.b[RAM + 2]), ([], 0))

    def test_overheat_lamp_byte(self):
        src = "probe:\n calls lamp\n movb rl4,rl1\n movbz r4,rl4\n rets"
        code, _ = assemble(src, 0xE7000, {"lamp": self.label("heat_and_log", "lamp_byte")})
        img = bytearray(self.img)
        img[0xE7000 - build.BASE:0xE7000 - build.BASE + len(code)] = code
        for cal, hot, want in ((build.calibration(V5), 1, 0x56), (build.calibration(V5), 0, 0x55), (V5, 1, 0x55)):
            c = Cpu(bytes(img), cal)
            c.b[0xC768], c.b[RAM + 2] = 0x55, hot
            self.assertEqual(c.call(0xE7000), want)

    def test_log_frames_carry_the_chosen_words(self):
        c = Cpu(self.img, build.calibration(V5))
        c.call(self.label("ram_clear", "ram_clear"))
        words = {a: 0x1100 + 37 * n for n, a in enumerate(build.VALUES["tl_a"] + build.VALUES["tl_b"])}
        for a, v in words.items():
            c[a] = v
        c["FDBE"], words[0xFDBE] = 8, 8
        for o in (FW["can_obj11"], FW["can_obj12"]):
            c[o] = 0x5555
        c.call(self.label("heat_and_log", "can_extra"), 0)
        for o, ident, names in ((FW["can_obj11"], 0x7F0, "tl_a"), (FW["can_obj12"], 0x7F1, "tl_b")):
            i, data = self.can(c, o)
            self.assertEqual(i, ident)
            self.assertEqual(data, b"".join(c[a].to_bytes(2, "little") for a in build.VALUES[names]))

    def test_odd_log_address_is_harmless(self):
        with self.assertRaises(ValueError):
            build.calibration(V5, {"tl_a": [0xCB35] * 4})
        cal = bytearray(build.calibration(V5))
        item = next(i for p in build.PATCHES for i in p.items if i.name == "tl_a")
        cal[item.address - 0x70000] |= 1
        c = Cpu(self.img, bytes(cal))
        c.call(self.label("ram_clear", "ram_clear"))
        c["EFB0"] = c["EFC0"] = 0x5555
        c.call(self.label("heat_and_log", "can_extra"), 0)

    def test_fan_relay_waits_for_the_torque(self):
        seen = {}
        for name, img, cal in (("stock", None, V5), ("off", self.img, V5), ("on", self.img, build.calibration(V5))):
            e = EngineLoop(img, cal, settle=3)
            e.c.b[0xCB55], stage, relay = 200, None, None
            e.c["E46E"] = 800
            for i in range(100):
                e.step(0)
                stage = i if stage is None and e.c.b[0xC805] else stage
                relay = i if relay is None and (e.c.bit(0xFDCC, 11) or e.c.bit(0xFDD2, 6) or e.c.bit(0xFDCC, 13)) else relay
            seen[name] = stage, relay - stage
        self.assertEqual(seen["off"], seen["stock"])
        self.assertEqual(seen["on"][0], seen["stock"][0])
        self.assertAlmostEqual(seen["on"][1] - seen["stock"][1], 30, delta=1)

    def test_idle_support_holds_the_revs_without_a_level2_fault(self):
        low = {}
        for name, img, cal in (("v5", None, V5), ("on", self.img, build.calibration(V5))):
            e = EngineLoop(img, cal, Car(drag_nm=3), settle=8)
            for _ in range(300):
                e.step(1)
            for i in range(400):
                e.extra_nm = 12 * min(1, i / 20)
                e.step(1)
                low[name] = min(low.get(name, 9999), e.rpm)
                self.assertEqual(max(v for v in e.level2().values()), 0)
            self.assertEqual(e.faults(), [])
        self.assertGreater(low["on"], low["v5"] + 80)

    def test_idle_support_adds_nothing_above_the_idle_speed(self):
        only_ls = {"al_on": 0, "fl_dly": 0, "p10_on": 0, "pf_on": 0, "sc_on": 0, "dr_on": 0, "ls_nostack": 0, "ls_res_max": 0}
        a, b = (EngineLoop(i, c, settle=8) for i, c in ((None, V5), (self.img, build.calibration(V5, only_ls))))
        for i in range(300):
            for e in (a, b):
                e.step(12)
            if i > 60:
                self.assertLess(abs(a.rpm - b.rpm), 10)          # what is left of the moment the foot came down
                self.assertEqual((b.c[RAM + 8], b.c[RAM + 14]), (0, 0))

    def test_pedal_10ms_updates_on_odd_tick_and_preserves_blends(self):
        """Ford-style 10 ms pedal sampling updates v_tq_target on the odd 10 ms tick without double-stepping blends."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal_off = build.calibration(v12, {"p10_on": 0, "pf_on": 0, "sc_on": 0, "dr_on": 0, "ls_on": 0, "fl_dly": 0})
        cal_on = build.calibration(v12, {"p10_on": 1, "pf_on": 0, "sc_on": 0, "dr_on": 0, "ls_on": 0, "fl_dly": 0})
        a, b = EngineLoop(self.img, cal_off, settle=3), EngineLoop(self.img, cal_on, settle=3)
        # Ensure we hit an odd 10 ms tick (0xFD66.9 == 1) when pedal steps from 0% to 10%
        while a.c.bit("FD66", 9) == 0:
            a.step(0); b.step(0)
        stand_a0, stand_b0 = a.c["E4C4"], b.c["E4C4"]
        a.step(10.0); b.step(10.0)
        # On the odd tick, p10_on=1 updates v_tq_target immediately while p10_on=0 waits an extra 10 ms
        self.assertGreater(b.c.s["E4E6"], a.c.s["E4E6"] + 300)
        # Standstill blend was NOT double-stepped on the odd tick
        self.assertEqual(b.c["E4C4"] - stand_b0, a.c["E4C4"] - stand_a0)
        self.assertEqual(b.faults(), [])

    def test_fine_pedal_4x_resolution_and_soft_zero_exit(self):
        """Fine 10-bit bottom pedal (0..23.5%): every count 1..60 splits smoothly, strictly monotone, <= stock, smooth cutoff."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal_off = build.calibration(v12, {"pf_on": 0, "p10_on": 1, "sc_on": 0, "dr_on": 0, "ls_on": 0, "fl_dly": 0})
        cal_on = build.calibration(v12, {"pf_on": 1, "pf_max": 60, "p10_on": 1, "sc_on": 0, "dr_on": 0, "ls_on": 0, "fl_dly": 0})
        a, b = EngineLoop(self.img, cal_off, settle=2), EngineLoop(self.img, cal_on, settle=2)
        for e in (a, b):
            e.gear, e.locked, e.clutch_nm, e.kmh = 2, True, 200, 30.0
            e.rpm = 2000.0; e.omega = e.rpm * W
        by_p, prev = {}, -1
        stock_by_p = {}
        for adc in range(218, 350):                             # full raw 10-bit ADC sweep across 0..25% pedal
            for e in (a, b):
                e.rpm = 2000.0; e.omega = e.rpm * W; e.kmh = 30.0
                e.c[0xF9BC] = adc; e.c[0xF9BA] = adc // 2
                e.task(0x3D)
                e.task(0x81); e.task(0x81)
            p = b.c.b[0xCB35]
            da, db = a.c["E4BE"], b.c["E4BE"]
            self.assertLessEqual(db, da, f"adc={adc} p={p} exceeded stock ({db} > {da})")
            self.assertGreaterEqual(db, prev, f"non-monotonic at adc={adc} p={p}: {db} < {prev}")
            prev = db
            by_p.setdefault(p, set()).add(db)
            stock_by_p[p] = da
        # Soft 0->1 exit: first non-zero demand <= 50% of stock's p=1 step
        self.assertLessEqual(min(by_p[1]), stock_by_p[1] * 0.5)
        # Every single integer pedal step 1..60 with >=2 raw ADC points must split into >=2 distinct levels (catches rounding bugs!)
        for p in range(1, 61):
            self.assertGreaterEqual(len(by_p[p]), 2, f"pedal count {p} collapsed to {by_p[p]}")
        # Smooth hand-off across pf_max=60 -> 61 (no sudden jump > 1.35x a normal 1-count step)
        normal_step = stock_by_p[61] - stock_by_p[60]
        cutoff_jump = min(by_p[61]) - max(by_p[60])
        self.assertLessEqual(cutoff_jump, normal_step * 1.35 + 2)

    def test_behavioral_sweeps_and_oracles(self):
        """Full-range behavioral/oracle sweeps for cold glide, spark cushion taper, electrical dip, and cruise soft-cancel floor."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal = build.calibration(v12, {})
        # 1) Cruise stalk-Cancel rate lower clamp: live-writing 1 must clamp to >=15, keep L2 torque check happy
        #    even after cru_speed_controller zeroes 0xD18E, and finish well inside L2's 3.4 s window (both p10_on=1 and 0)
        for p10 in (1, 0):
            e = EngineLoop(self.img, build.calibration(v12, {"cr_so_rate": 1, "p10_on": p10}), settle=2)
            self.assertGreaterEqual(e.c.b[FW["lv_cr_so_rate"]], 15)
            e.gear, e.locked, e.clutch_nm, e.kmh = 4, True, 250, 100.0
            e.rpm = 3000.0; e.omega = e.rpm * W
            for _ in range(30):
                e.step(40.0)
            self.assertGreater(e.c.b[0xCB6D], 20)               # verify Level-2 mon_tq_actual is genuinely active!
            e.c.bit("FD3C", 14, True); e.c[0xD18E] = 26000; e.c[FW["cr_dmd_f"]] = 26000
            for _ in range(30):
                e.c.bit("FD3C", 14, True); e.c[0xD18E] = 26000
                e.step(0)
            # Real stalk Cancel: cru_state_machine clears FD3C.14 AND cru_speed_controller zeroes 0xD18E
            e.c.bit("FD3C", 14, False); e.c[0xD18E] = 0
            e.c.b[FW["cr_soft_off"]] = 1; e.c[FW["cr_dmd_f"]] = 26000
            active = sum(1 for _ in range(340) if (e.step(0), e.c.b[FW["cr_soft_off"]] == 1)[1])
            self.assertLess(active, 250)                        # < 2.5 s (safely inside L2's 3.4 s hold)
            self.assertEqual(e.c[0xD18E], 0)                    # zeroed cleanly when glide-off ends
            self.assertEqual(e.faults(), [])                    # zero L2 torque faults with active mon_tq_actual!
        # 2) Cold-start idle glide: strictly monotone decay over 20 s at 20 C, never exceeding 1150 rpm
        e = EngineLoop(self.img, cal, settle=1)
        e.c.b[0xCB55] = 91                                      # 20 C
        e.c.bit("FDBE", 0, False); e.c.bit("FDBE", 1, True); e.task(0x80)
        e.c.bit("FDBE", 1, False); e.c[0xE15A] = 900
        prev = 9999
        for _ in range(2050):
            e.task(0x80)
            tgt = e.c[0xE16A]
            self.assertLessEqual(tgt, 1150)
            self.assertLessEqual(tgt, prev)
            prev = tgt
        self.assertEqual(prev, 780)
        # 3) Low-RPM spark cushion pedal taper matches exact linear oracle from ped=15 to ped=30
        e = EngineLoop(self.img, build.calibration(v12, {"ls_res_max": 320}), settle=2)
        e.c[0xE596] = e.c[0xE5B6] = e.c[0xE4EE] = 0
        for ped, want in ((0, 320), (15, 320), (18, 256), (20, 213)):
            e.c[0xD002] = 0; e.c.b[0xCB35] = ped; e.c[0xE15A] = 850
            e.c.bit("FDBE", 3, True); e.c.bit("FDBE", 0, False); e.c.bit("FDBE", 1, False); e.c.bit("FDBE", 5, False)
            e.c[0xE58C] = 0; e.c.call(0x0AB596, limit=50000)
            self.assertEqual(e.c.s[0xD002], want, f"spark cushion mismatch at ped={ped}")
        # 4) Electrical dip catch: 0 Nm for <=0.4 V dip, ramps cleanly and caps at 4.0 Nm
        e = EngineLoop(self.img, cal, settle=2)
        e.c.bit("FDBE", 2, True); e.c.bit("FDBE", 0, False); e.c.bit("FDBE", 1, False); e.c.bit("FDBE", 5, False)
        for dip, lo_nm, hi_nm in ((0, 0.0, 0.0), (4, 0.0, 0.0), (5, 2.0, 3.0), (12, 3.9, 4.1)):
            e.c[FW["el_tq"]] = 0; e.c[FW["el_vref"]] = 142 << 8; e.c.b[0xCD3A] = 142 - dip
            e.c[0xE5F6] = 0; e.c[FW["fi_tq"]] = 0
            e.task(0x82)
            got = e.c[FW["lc_last"]] / 32.0
            self.assertTrue(lo_nm <= got <= hi_nm, f"dip={dip/10}V gave {got} Nm")

    def test_damping_air_reserve_and_scurve_and_neutral_bypass(self):
        """Damping Air Reserve pre-fills air on tip-in and drops to 0 at steady state; S-curve bypasses neutral."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal = build.calibration(v12, {"ls_res_max": 0})
        e = EngineLoop(self.img, cal, settle=3)
        e.gear, e.locked, e.clutch_nm = 2, True, 250
        e.rpm = 1050.0; e.omega = e.rpm * W; e.kmh = 1.05 * KMH_PER_KRPM[1]
        for _ in range(100):
            e.step(0)
        res_peak = 0.0
        for _ in range(80):
            e.step(15.0)
            res_peak = max(res_peak, e.c.s["D002"] / 32.0)
        self.assertGreater(res_peak, 10.0)                       # Ford C1 Damping Air Reserve fires
        # Hold steady -> reserve drops cleanly back to 0 (no steady-state fuel penalty)
        for _ in range(80):
            e.step(15.0)
        self.assertEqual(e.c.s["D002"], 0)
        self.assertEqual(e.faults(), [])
        # In neutral (gear 0): sc_step stays 0 (S-curve bypassed, keeping stock-fast g0 upshifts/blips)
        e.gear, e.locked, e.clutch_nm = 0, False, 0
        for _ in range(20):
            e.step(20.0)
        self.assertEqual(e.c.s[RAM + 18], 0)

    def test_vvt_hot_oil_exhaust_cam_park(self):
        """Ford SIM29 C2 hot-oil exhaust cam park: feeds park target BEFORE stock slew/PT1 so entry & exit ramp smoothly."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal = build.calibration(v12)
        entry = self.label("vvt_oil_park", "oil_cam_park")
        # Probe wrapper to inspect returned r12 from oil_cam_park
        probe_src = "probe:\n calls fn\n mov r4,r12\n rets"
        probe_code, _ = assemble(probe_src, 0xE7100, {"fn": entry})
        c = Cpu(self.img, cal)
        c.load(0xE7100, probe_code)
        c.call(self.label("ram_clear", "ram_clear"))
        c.b[0xD63D] = 120                           # unparked raw target
        # Normal 95 C (raw 135) at 1000 rpm: returns unparked raw target (120)
        c.b[0xCB19], c.b[0xCADA] = 135, 31
        self.assertEqual(c.call(0xE7100), 120)
        # Hot 108 C (raw 148) at 1000 rpm: returns park target (171) into stock slew/PT1
        c.b[0xCB19], c.b[0xCADA] = 148, 31
        self.assertEqual(c.call(0xE7100), 171)
        # Hysteresis: 105 C (raw 145 >= 146-3) stays parked
        c.b[0xCB19], c.b[0xCADA] = 145, 31
        self.assertEqual(c.call(0xE7100), 171)
        # Cooled to 100 C (raw 140 < 143): unparks cleanly
        c.b[0xCB19], c.b[0xCADA] = 140, 31
        self.assertEqual(c.call(0xE7100), 120)
        # Very hot 136 C (raw 176) at 3200 rpm: parks even at high RPM
        c.b[0xCB19], c.b[0xCADA] = 176, 100
        self.assertEqual(c.call(0xE7100), 171)
        # Full cam_target_schedule slew/PT1 integration: entering & exiting park must ramp smoothly (never jump in 1 tick!)
        c2 = Cpu(self.img, cal)
        c2.call(self.label("ram_clear", "ram_clear"))
        c2["FDBE"] = 8                              # running drive
        c2["E15A"] = 1200; c2.b[0xCADA] = 1200 // 32
        c2["D402"] = 15000                          # part-load cam load
        c2.b[0xD3EA] = 2                            # v_cam_ctrl_state = normal active
        c2.b[0xD65D] = 1                            # exhaust map enabled
        c2.b[0xD643] = 0                            # warm blend
        c2.b[0xD540] = 0                            # exhaust cam active
        c2["D65E"] = c2["D660"] = 0x0400            # 4 counts/tick slew rate
        c2.b[0xCB19] = 135                          # 95 C oil -> unparked
        c2.call(0x0C15E0)
        raw = c2.b[0xD63D]
        c2["D63E"] = c2["D640"] = raw << 8
        c2.b[0xD63C] = raw
        c2.b[0xCB19] = 148                          # 108 C oil -> trigger hot-oil park
        for _ in range(5):
            c2.call(0x0C15E0)
        self.assertGreater(c2.b[0xD63C], raw)
        self.assertLess(c2.b[0xD63C], 171)          # ramped via stock slew/PT1, NOT jumped in 1 tick!
        # Settle into park, then cool down -> exit must also ramp smoothly (not slam back in 1 tick!)
        for _ in range(80):
            c2.call(0x0C15E0)
        self.assertEqual(c2.b[0xD63C], 171)
        c2.b[0xCB19] = 135                          # cool down -> unpark
        for _ in range(5):
            c2.call(0x0C15E0)
        self.assertLess(c2.b[0xD63C], 171)
        self.assertGreater(c2.b[0xD63C], raw + 10)  # smooth ramp out, no 38-deg jump!
        # Switched off (v12 stock cal): untouched even at 136 C
        c_off = Cpu(self.img, v12)
        c_off.load(0xE7100, probe_code)
        c_off.b[0xCB19], c_off.b[0xCADA], c_off.b[0xD63D] = 176, 31, 120
        self.assertEqual(c_off.call(0xE7100), 120)

    def test_fuel_cut_reentry_ramp_and_pedal_cancel(self):
        """Silky fuel-cut re-entry ramps v_tq_min smoothly on 0-pedal return to idle, and cancels immediately on pedal touch."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal_off = build.calibration(v12, {"fc_on": 0})
        cal_on = build.calibration(v12, {"fc_on": 1, "fc_step": 40})

        def run_reentry(cal, tap_pedal=False):
            e = CutLoop(self.img, cal, car=Car(drag_nm=8), settle=3)
            e.gear, e.locked, e.clutch_nm, e.rpm = 3, True, 250.0, 2200.0
            e.omega, e.kmh = e.rpm * W, 2.2 * KMH_PER_KRPM[2]
            for _ in range(100):
                e.step(14)
            cut, steps, exited = False, [], 0
            prev_min = e.c.s["E4D6"]
            for _ in range(900):
                cut = cut or (e.state == 5)
                e.brake_n = 1200.0 if cut else 0.0
                ped = 0.0
                if cut and e.state != 5:
                    exited += 1
                    if tap_pedal and exited >= 3:
                        ped = 10.0
                e.step(ped)
                cur_min = e.c.s["E4D6"]
                if cut and e.state != 5 and exited <= 35:
                    steps.append(cur_min - prev_min)
                prev_min = cur_min
                if exited >= 40:
                    break
            return max(steps) if steps else 0, e.c.b[FW["fc_act"]], e.faults()

        jump_off, _, f_off = run_reentry(cal_off)
        jump_on, _, f_on = run_reentry(cal_on)
        _, act_after_tap, f_tap = run_reentry(cal_on, tap_pedal=True)
        self.assertEqual((f_off, f_on, f_tap), ([], [], []))
        self.assertGreater(jump_off, 200)          # stock jumps >6 Nm in one 10 ms step
        self.assertLessEqual(jump_on, 45)          # ramped to <=1.4 Nm/10 ms
        self.assertEqual(act_after_tap, 0)         # touching gas cancels ramp immediately
        # Touching the top-of-travel clutch switch while still coupled (in gear, not plunging) must NOT
        # snap torque early; actual decoupling (neutral or steep RPM plunge <= -608 rpm/s) aborts immediately.
        c = Cpu(self.img, cal_on)
        c.call(self.label("ram_clear", "ram_clear"))
        c["FDBE"] = 4; c["E15A"] = 1100; c["E16A"] = 780
        c.b[0xCBC5] = 3; c["FD40"] = (1 << 7); c.b[0xCADB] = 250  # gentle -192 rpm/s while coupled
        c.b[FW["fc_act"]] = 1; c.s[FW["fc_out"]] = -400; c.s["E4D6"] = 100
        c.call(self.label("idle_support", "support_floor"))
        self.assertEqual(c.b[FW["fc_act"]], 1, "top-of-travel clutch switch alone must not snap fc_on")
        for setup in ("neutral", "plunge"):
            c = Cpu(self.img, cal_on)
            c.call(self.label("ram_clear", "ram_clear"))
            c["FDBE"] = 4; c["E15A"] = 1100; c["E16A"] = 780
            c.b[0xCBC5] = 0 if setup == "neutral" else 3
            c["FD40"] = 0
            c.b[0xCADB] = (256 - 20) if setup == "plunge" else 0
            c.b[FW["fc_act"]] = 1; c.s[FW["fc_out"]] = -400; c.s["E4D6"] = 100
            c.call(self.label("idle_support", "support_floor"))
            self.assertEqual(c.b[FW["fc_act"]], 0, f"fc_on did not abort on {setup}")

    def test_coast_idle_i_freeze(self):
        """Freezes negative idle-I integration while coasting > idle_target + 100 rpm (>3 km/h), lets positive idle-I unwind to 0, and blends ls_nostack smoothly."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal = build.calibration(v12)
        entry = self.label("idle_support", "idle_i_freeze")
        # 1) Already-negative idle I freezes while coasting (25 km/h), still integrates when parked (0 km/h)
        for speed, should_freeze in ((25, True), (0, False)):
            c = Cpu(self.img, cal)
            c.call(self.label("ram_clear", "ram_clear"))
            c.b[0xC93C] = 1                         # state 1 = integrating
            c["FD4E"] = 1 << 2                      # idle CL active
            c["FDBE"] = 4                           # idle state
            c["E16A"], c["E15A"] = 780, 1200        # +420 rpm above target
            c.b[0xCBC6] = speed
            c.s["D3BA"] = -420                      # negative error (rpm > target -> integrates down)
            c.s["D3B8"] = c.s["D3D4"] = -40
            for _ in range(30):
                c.call(entry)
            if should_freeze:
                self.assertEqual(c.s["D3B8"], -40)
            else:
                self.assertLess(c.s["D3B8"], -40)
        # 2) Positive wound-up idle I (+100) MUST unwind to 0 Nm while coasting downhill (never lock positive!)
        c = Cpu(self.img, cal)
        c.call(self.label("ram_clear", "ram_clear"))
        c.b[0xC93C] = 1
        c["FD4E"] = 1 << 2
        c["FDBE"] = 4
        c["E16A"], c["E15A"] = 780, 1200
        c.b[0xCBC6] = 25
        c.s["D3BA"] = -420
        c.s["D3B8"] = c.s["D3D4"] = 100
        for _ in range(150):
            c.call(entry)
        self.assertEqual(c.s["D3B8"], 0)            # unwound cleanly to 0 Nm and stopped (no negative dip, no stuck push!)
        # 3) ls_nostack ramps smoothly across idle_target..idle_target+128 rpm (no 1-rpm cliff at 779->780!)
        cuts = []
        for rpm in (779, 780, 781, 844, 908):
            c = Cpu(self.img, cal)
            c.call(self.label("ram_clear", "ram_clear"))
            c["FDBE"] = 8                           # drive state
            c["E16A"], c["E15A"] = 780, rpm
            c.b[0xCB35] = 10                        # light pedal
            c.s["D3B8"] = 320                       # +10 Nm wound-up idle I
            c.s["E646"] = c.s["E648"] = -400
            c.s["E4D6"] = 200
            c.call(self.label("idle_support", "support_floor"))
            cuts.append(c.s["E4D6"])
        self.assertEqual(cuts[0], cuts[1])          # 779 and 780 rpm identical (zero cliff!)
        self.assertLess(cuts[1] - cuts[2], 10)      # +1 rpm steps by <0.3 Nm (not 10 Nm!)
        self.assertGreater(cuts[2], cuts[3])        # ~50% blended at +64 rpm
        self.assertGreater(cuts[3], cuts[4])        # 100% blended at +128 rpm

    def test_load_catches_fan_elec_ac(self):
        """Fan relay inrush pulse, electrical voltage-dip catch, and fast A/C lag catch all fire cleanly and decay/fade."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal = build.calibration(v12)
        # 1) Fan inrush pulse fires on rising fl_stage
        c = Cpu(self.img, cal)
        c.call(self.label("ram_clear", "ram_clear"))
        c["FD8A"], c["FDBE"] = 1 << 11, 4           # KL15 on, idling
        for _ in range(4):
            c.b[0xC805] = 1                         # stage 0 -> 1 requested
            c.call(self.label("fan_lead", "fan_step"))
        self.assertEqual(c[FW["fi_tq"]], 4 * 32)    # +4.0 Nm inrush loaded when relay closes
        # 2) Electrical voltage-dip catch + 3) Fast A/C lag catch
        c["FDBE"] = 4
        c.b[0xCD3A] = 140                           # steady 14.3 V
        c.call(self.label("idle_support", "support_floor"))
        self.assertEqual(c[FW["el_tq"]], 0)
        c.b[0xCD3A] = 132                           # sudden 0.8 V drop (blower/defroster/lights)
        c.call(self.label("idle_support", "support_floor"))
        self.assertGreaterEqual(c[FW["el_tq"]], 64) # immediate >=2 Nm catch
        # 3) Fast A/C lag catch (OFF by default because stock 700 ms pre-lead + 130% boost handles A/C; works when enabled live)
        cal_ac = build.calibration(v12, {"ac_on": 1})
        c_ac = Cpu(self.img, cal_ac)
        c_ac.call(self.label("ram_clear", "ram_clear"))
        c_ac["FDBE"] = 4
        c_ac.b[0xCD3A] = 140
        c_ac[FW["el_vref"]] = 140 << 8
        c_ac.s["E5F6"] = -192                       # -6.0 Nm A/C compressor load
        c_ac.s["E646"] = -512                       # live loss -16 Nm
        c_ac.s["E648"] = -320                       # slow filtered loss still -10 Nm (6 Nm lag!)
        c_ac.call(self.label("idle_support", "support_floor"))
        self.assertEqual(c_ac[FW["lc_last"]], 192)  # exact +6.0 Nm A/C lag compensated when enabled
        # Once slow loss catches up, A/C catch fades cleanly to 0
        c_ac.s["E648"] = -512
        c_ac.call(self.label("idle_support", "support_floor"))
        self.assertEqual(c_ac[FW["lc_last"]], 0)

    def test_cold_start_idle_glide_and_koeo_oil_fix(self):
        """Cold start (<45 C) glides idle target up to <=1150 rpm; warm start (90 C) adds 0; KOEO freezes oil temp."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal = build.calibration(v12)
        # KOEO oil temp fix
        for flags, moved in ((1, False), (8, True)):
            c = Cpu(self.img, cal)
            c.call(self.label("ram_clear", "ram_clear"))
            c["FDBE"] = flags
            c["E488"] = (40 + 90) << 8              # 90 C hot oil
            c.b[0xCB44] = c.b[0xCB55] = 80          # cool ambient/ECT -> stock would cool oil down
            c.call(0xCF9A8)
            if moved:
                self.assertNotEqual(c["E488"], (40 + 90) << 8)
            else:
                self.assertEqual(c["E488"], (40 + 90) << 8)
        # Cold vs warm start glide
        cold = EngineLoop(self.img, cal, coolant_c=20, settle=0.2)
        warm = EngineLoop(self.img, cal, coolant_c=90, settle=0.2)
        warm_stock = EngineLoop(None, v12, coolant_c=90, settle=0.2)
        cold_stock = EngineLoop(None, v12, coolant_c=20, settle=0.2)
        self.assertGreater(cold.c["E16A"], cold_stock.c["E16A"] + 80)
        self.assertLessEqual(cold.c["E16A"], 1150)  # strictly below Level-2 1216 rpm cap
        self.assertEqual(warm.c["E16A"], warm_stock.c["E16A"])
        self.assertEqual(cold.faults(), [])
        # After 21 seconds, cold glide has cleanly decayed to 0
        for _ in range(2100):
            cold.step(0)
        self.assertEqual(cold.c[FW["cs_tmr"]], 0)

    def test_cruise_shift_survival_soft_cancel_and_10ms_smooth(self):
        """Cruise survives quick clutch shifts (<3.5 s) with instant 0 torque, glides smoothly on stalk Cancel, cuts immediately on brake."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal = build.calibration(v12)
        c = Cpu(self.img, cal)
        c.call(self.label("ram_clear", "ram_clear"))
        c["FD74"] = 1 << 8
        c["FD3C"] = (1 << 14) | (1 << 11)           # cruise active, brake-seen-once
        c["D1AC"] = 80 * 128                        # 80 km/h
        c["D18E"] = 4000                            # active cruise demand
        c["FDBE"] = 8
        c.b[0xCBBA] = 0                             # manual trans
        # 10 ms smoothing chases v_cru_demand smoothly
        c.call(self.label("cruise_plus", "pub_cruise_maxsel"))
        first_dmd = c["E5EE"]
        self.assertGreater(first_dmd, 0)
        self.assertLess(first_dmd, 4000)
        for _ in range(40):
            c.call(self.label("cruise_plus", "pub_cruise_maxsel"))
        self.assertGreater(c["E5EE"], 3800)
        # Quick clutch shift 3rd -> 4th running BOTH cru_cancel_wrap AND cru_dev_wrap (real cru_deviation_cancel):
        # gear drops to 0 during clutch-in, RPM drops from 2700 -> 2000 (ratio change >30%), then 4th gear engages!
        c.b[0xCD3A] = 140                           # 14.3 V battery (above ubatt min)
        c.b[0xC7DC] = 0; c.b[0xC7BD] = 0
        c.b[0xCBC5] = 3                             # 3rd gear
        c["E15A"] = 2700                            # 2700 rpm @ 80 km/h
        c["D19C"] = 80 * 128                        # cruise target = 80 km/h
        c.b[0xC7C2] = 1                             # cru_state = hold
        c.call(self.label("cruise_plus", "cru_dev_wrap"))
        c["D19E"] = c["D184"]                       # latch 3rd-gear ratio on engagement
        c["FD40"] = 1 << 7                          # clutch pressed
        c.b[0xCBC5] = 0                             # neutral during shift!
        c["E15A"] = 1400                            # RPM drops while clutch is in
        for _ in range(80):
            c.call(self.label("cruise_plus", "cru_cancel_wrap"))
            c.call(self.label("cruise_plus", "cru_dev_wrap"))
            c.call(self.label("cruise_plus", "pub_cruise_maxsel"))
        self.assertEqual(c.bit("FD3C", 8), 0)       # NOT hardware-cancelled!
        self.assertEqual(c.bit("FD3C", 9), 0)       # NOT deviation-cancelled despite gear==0 & ratio drop!
        self.assertEqual(c.b[FW["cr_cl_hold"]], 1)
        self.assertEqual(c["E5EE"], 0)              # zero cruise torque -> no clutch-in rev blip!
        # Release clutch into 4th gear (2000 rpm @ 80 km/h: 26% lower ratio; first 50 ms gear filter still says 0, then 4)
        c["FD40"] = 0
        c["E15A"] = 2000
        for i in range(60):
            if i == 5:
                c.b[0xCBC5] = 4                     # 4th gear recognized after 50 ms
            c.call(self.label("cruise_plus", "cru_cancel_wrap"))
            c.call(self.label("cruise_plus", "cru_dev_wrap"))
        self.assertEqual(c.bit("FD3C", 8), 0)
        self.assertEqual(c.bit("FD3C", 9), 0)       # survived full 3rd->4th shift AND re-latched 4th gear ratio!
        self.assertEqual(c.b[FW["cr_cl_hold"]], 0)  # settle window cleanly finished
        self.assertEqual(c["D19E"], c["D184"])      # v_cru_ratio_engaged updated to 4th gear!
        self.assertEqual(c.bit("FD3C", 15), 1)
        self.assertEqual(c["D18E"], 0)
        # Shifting into 1st gear MUST cancel immediately once clutch is released!
        c["FD40"] = 1 << 7; c.b[0xCBC5] = 0
        c.call(self.label("cruise_plus", "cru_cancel_wrap"))
        c.call(self.label("cruise_plus", "cru_dev_wrap"))
        c["FD40"] = 0; c.b[0xCBC5] = 1              # released into 1st gear!
        c.call(self.label("cruise_plus", "cru_cancel_wrap"))
        c.call(self.label("cruise_plus", "cru_dev_wrap"))
        self.assertEqual(c.bit("FD3C", 9), 1)       # 1st gear immediately suspends cruise!
        c["FD3C"] &= ~(1 << 9); c.b[0xCBC5] = 4
        # Holding clutch past 3.5 s cancels cruise
        c["FD40"] = 1 << 7
        for _ in range(360):
            c.call(self.label("cruise_plus", "cru_cancel_wrap"))
        self.assertEqual(c.bit("FD3C", 8), 1)
        # Safety suspend (v_cru_cmd == 2 or FD3C.9 == 1) must NEVER arm soft glide-off!
        c["FD40"] = 0
        c["FD3C"] = (1 << 14) | (1 << 11)
        c[FW["cr_dmd_f"]] = 3000
        c.b[0xC7BD] = 2                             # suspend command (overspeed/ratio/gear)
        c.call(self.label("cruise_plus", "cru_sm_wrap"))
        self.assertEqual(c.b[FW["cr_soft_off"]], 0) # NEVER glides on safety suspend!
        # Stalk Cancel (v_cru_cmd == 1, no brake, FD3C.8 == 0, FD3C.9 == 0): glides smoothly down to 0 and keeps 0xD18E mirroring cr_dmd_f for L2
        c["FD40"] = 0
        c["FD3C"] = (1 << 14) | (1 << 11)
        c[FW["cr_dmd_f"]] = 3000
        c.b[0xC7BD] = 1                             # stalk cancel command
        c.call(self.label("cruise_plus", "cru_sm_wrap"))
        self.assertEqual(c.bit("FD3C", 14), 0)      # state machine turned cruise off
        self.assertEqual(c.b[FW["cr_soft_off"]], 1)
        c.call(self.label("cruise_plus", "pub_cruise_maxsel"))
        self.assertEqual(c["E5EE"], 2800)           # smoothly stepped down by 200
        self.assertEqual(c["D18E"], 2800)           # mirrors glide-off for Level-2 mon_cruise_check
        # Pressing clutch during Cancel glide-off cuts immediately to 0 (no rev flare into disengaged clutch!)
        c["FD40"] = 1 << 7
        c.call(self.label("cruise_plus", "pub_cruise_maxsel"))
        self.assertEqual((c["E5EE"], c["D18E"], c.b[FW["cr_soft_off"]]), (0, 0, 0))
        # Pressing brake during Cancel glide-off also cuts immediately to 0!
        c["FD40"] = 0; c.b[FW["cr_soft_off"]] = 1; c[FW["cr_dmd_f"]] = 3000
        c["FD40"] = 1 << 8                          # brake pressed
        c.call(self.label("cruise_plus", "pub_cruise_maxsel"))
        self.assertEqual((c["E5EE"], c["D18E"], c.b[FW["cr_soft_off"]]), (0, 0, 0))

    def test_delayed_crank_preprime_and_safe_oil_prime(self):
        """Delayed pre-prime waits 1.5 s after >=180 s pump idle & aborts if clutch lifts; oil-prime needs Cancel pressed after key-on, flashes MIL, cuts fuel, and aborts on gas/brake."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal = build.calibration(v12)
        # 1) Delayed crank pre-prime: clutch lifted mid-wait cancels cleanly
        c = Cpu(self.img, cal)
        c.call(self.label("ram_clear", "ram_clear"))
        c["FD8A"], c["FDBE"], c.b[0xCB57] = 1 << 11, 1, 100
        c[FW["pp_idle_s"]] = 200                    # > 180 s pump idle
        c["FD30"], c["FD40"] = 1 << 14, 1 << 7      # key START + clutch down
        c.call(0xCE35C)
        self.assertEqual(c.bit("FD66", 5), 0)       # starter held off during pre-prime
        self.assertEqual(c.bit("FDE8", 14), 1)      # fuel pump ON
        self.assertEqual(c[FW["pp_wait"]], 150)
        # Lift clutch after 0.5 s -> pre-prime cancels immediately, starter stays OFF!
        for _ in range(50):
            c.call(0xCE35C)
        c["FD40"] = 0
        c.call(0xCE35C)
        self.assertEqual(c[FW["pp_wait"]], 0)
        self.assertEqual(c.bit("FD66", 5), 0)
        # Hold key + clutch full 1.5 s WITH 1 s oil_temp_koeo_fix firing mid-wait -> must NOT start early!
        c["FD40"] = 1 << 7
        started_at = None
        for i in range(160):
            if i in (30, 130):
                c.call(0xCF9A8)                     # 1 s task sees pump ON; must NOT clear pp_idle_s early
            c.call(0xCE35C)
            if c.bit("FD66", 5) and started_at is None:
                started_at = i
        self.assertEqual(started_at, 150)           # engaged at exact 1.50 s!
        # 1b) 3 s key-hold clutch override + delayed pre-prime -> counts down full 1.5 s and cranks cleanly
        c = Cpu(self.img, cal)
        c.call(self.label("ram_clear", "ram_clear"))
        c["FD8A"], c["FDBE"], c.b[0xCB57] = 1 << 11, 1, 100
        c[FW["pp_idle_s"]] = 200
        c["FD30"], c["FD40"] = 1 << 14, 0           # NO clutch pressed
        started_at = None
        for i in range(500):
            if i % 100 == 50:
                c.call(0xCF9A8)
            c.call(0xCE35C)
            if c.bit("FD66", 5) and started_at is None:
                started_at = i
        self.assertIsNotNone(started_at)
        self.assertTrue(448 <= started_at <= 455, f"expected ~4.50 s (3.0 s override + 1.5 s prime), got {started_at/100:.2f} s")
        # 2) Safe oil-prime: stuck Cancel at key-on CANNOT arm
        c = Cpu(self.img, cal)
        c.call(self.label("ram_clear", "ram_clear"))
        c["FD8A"], c["FDBE"], c.b[0xCB57] = 1 << 11, 1, 100
        c["FD32"] = (1 << 2) | (1 << 3)             # CAN valid, Cancel STUCK at boot
        c.call(0xCE35C)
        self.assertEqual(c.b[FW["op_st"]] & 2, 0)   # NOT armed!
        # Release Cancel -> saw_rel set, then press Cancel -> ARMED!
        c["FD32"] = (1 << 2)
        c.call(0xCE35C)
        self.assertEqual(c.b[FW["op_st"]], 1)
        c["FD32"] = (1 << 2) | (1 << 3)
        c.call(0xCE35C)
        self.assertEqual(c.b[FW["op_st"]], 3)       # ARMED!
        # Cluster MIL flashes (0x55 -> 0x56) when oil-prime is armed!
        src = "probe:\n calls lamp\n movb rl4,rl1\n movbz r4,rl4\n rets"
        code, _ = assemble(src, 0xE7000, {"lamp": self.label("heat_and_log", "lamp_byte")})
        c.load(0xE7000, code)
        c.b[0xC768] = 0x55
        self.assertEqual(c.call(0xE7000), 0x56)
        # Fuel cuts: prime_cut, crank_cut, and REAL 10 ms tq_cyl_cut_apply (with v_cut_ramp_mode == 0 during crank!) all zero/skip 8/8
        c["F6B6"] = c["F6B2"] = 1234
        c.b[0xCC02] = 0                             # v_cut_ramp_mode = 0 during cranking!
        c.b[0xCBB6] = 0                             # v_cyl_cut_pattern_req = 0
        c.call(self.label("clutch_start", "prime_cut"))
        c.call(self.label("clutch_start", "crank_cut"))
        c.call(0x0D0CE4)                            # real tq_cyl_cut_apply -> hooks fuel_cut_pattern
        self.assertEqual((c["F6B6"], c["F6B2"], c.b[0xC92F], c["F6C2"]), (0, 0, 8, 0x80FF))
        # Verify one-touch starter (0x7075A=200), fast Damping Air Reserve spark blend (0x70594=8192), and 1 Nm reserve hyst (0x7096C=32)
        self.assertEqual(int.from_bytes(cal[0x75A:0x75C], "little"), 200)
        self.assertEqual(int.from_bytes(cal[0x594:0x596], "little"), 8192)
        self.assertEqual(int.from_bytes(cal[0x96C:0x96E], "little"), 32)
        # Tap gas (>3%) -> immediately aborts oil-prime & stops MIL flashing!
        c.b[0xCB35] = 10
        c.call(0xCE35C)
        self.assertEqual(c.b[FW["op_st"]] & 2, 0)
        self.assertEqual(c.call(0xE7000), 0x55)

    def test_rich_telemetry_flight_recorder_and_live_tune_3d(self):
        """4 Hz telemetry 0x7F2-0x7F6 + flight recorder + KWP2000 $3D live RAM tuning (clamping, range checks, live fast-log swap, reset)."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal = build.calibration(v12)
        c = Cpu(self.img, cal)
        c.call(self.label("ram_clear", "ram_clear"))
        # Simulate key-on rest (12.4 V), cranking dip (10.2 V for 40 ticks), then running with peaks
        c["FDBE"], c.b[0xCD3A] = 1, 122
        c[FW["can_obj11"]] = c[FW["can_obj12"]] = 0x5555
        c.call(self.label("heat_and_log", "can_extra"), 0)
        c["FDBE"], c.b[0xCD3A] = 2, 100
        for _ in range(40):
            c[FW["can_obj11"]] = c[FW["can_obj12"]] = 0x5555
            c.call(self.label("heat_and_log", "can_extra"), 0)
        c["FDBE"], c.b[0xCD3A], c["E15A"] = 8, 140, 740
        c.b[0xCB55], c.b[0xCB19] = 190, 142
        c.b[0xCA5A], c.b[0xCA5B], c.b[0xCA5C], c.b[0xCA5D] = 0x80, 0x78, 0x80, 0x80   # 8 counts retard on cyl 3
        c["E3F8"], c["E3FA"] = 2, 1
        seen = {}
        for _ in range(25):
            c[FW["can_obj11"]] = c[FW["can_obj12"]] = 0x5555
            c.call(self.label("heat_and_log", "can_extra"), 0)
            for o in (FW["can_obj11"], FW["can_obj12"]):
                if m := self.can(c, o):
                    seen[m[0]] = m[1]
        for cid in range(0x7F0, 0x7F7):
            self.assertIn(cid, seen, f"missing 0x{cid:03X}")
        self.assertEqual(seen[0x7F5][0], 122)       # pre-crank vrest
        self.assertEqual(seen[0x7F5][1], 100)       # crank vmin
        self.assertEqual(int.from_bytes(seen[0x7F5][2:4], "little"), 40)
        self.assertEqual(seen[0x7F5][4:8], bytes([190, 142, 8, 3]))
        self.assertEqual(int.from_bytes(seen[0x7F6][0:2], "little"), 740)   # post-start RPM dip

        # KWP2000 $3D live RAM tuning helper
        def send_3d(payload):
            buf = 0xC800
            for i, b in enumerate(payload):
                c.b[buf + i] = b
            c["F422"] = buf
            c["F428"] = 1 + len(payload)
            c.b[0xF435] = 0xFF
            c.call(0xAD2A4)
            return c.b[0xF435], c["F428"]

        # Reject out-of-range write (0xC000) with NRC 0x31
        self.assertEqual(send_3d(bytes([0x00, 0xC0, 0x00, 1, 0x42]))[0], 0x31)
        # Reject wrong length with NRC 0x13
        self.assertEqual(send_3d(bytes([0x00, 0xD7, 0xD0, 2, 0x01]))[0], 0x13)
        # Write absurd fi_nm=99 -> accepted (NRC 0) and clamped to safe ceiling 8!
        a_fi = FW["lv_fi_nm"]
        self.assertEqual(send_3d(bytes([0x00, a_fi >> 8, a_fi & 0xFF, 1, 99])), (0, 5))
        self.assertEqual(c.b[a_fi], 8)
        self.assertEqual(c.b[FW["lv_seq"]], 1)
        # Live-swap fast-log address 0 to an odd address 0xE15B -> masked even (0xE15A) and streamed on 0x7F0!
        a_log = FW["lv_tl_a"]
        self.assertEqual(send_3d(bytes([0x00, a_log >> 8, a_log & 0xFF, 2, 0x5B, 0xE1])), (0, 5))
        self.assertEqual(c[a_log], 0xE15A)
        # Reset magic 3D 00 00 00 00 -> restores flash default fi_nm=4 & clears lv_seq=0
        self.assertEqual(send_3d(bytes([0x00, 0x00, 0x00, 0x00])), (0, 5))
        self.assertEqual((c.b[a_fi], c.b[FW["lv_seq"]]), (4, 0))

    def test_vvt_cam_lead_off_by_default_and_live_toggleable(self):
        """VVT cam lead is OFF by default and nudges v_cam_load upward on positive tip-in once enabled via live RAM."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal = build.calibration(v12)
        c = Cpu(self.img, cal)
        c.call(self.label("ram_clear", "ram_clear"))
        c["FDBE"], c["E50A"], c["E58C"] = 8, 5000, 320      # part load, +10 Nm damping lag
        c.call(self.label("vvt_cam_lead", "cam_load_lead"))
        self.assertEqual(c["D402"], 5000)                   # OFF by default -> untouched
        # Enable live via RAM overlay
        c.b[FW["lv_vl_on"]] = 1
        c.call(self.label("vvt_cam_lead", "cam_load_lead"))
        self.assertEqual(c["D402"], 5000 + (320 * 24 >> 2)) # +1920 load lead on tip-in
        # At steady state (damp_lag == 0): back to exact stock v_air_charge_sp
        c["E58C"] = 0
        c.call(self.label("vvt_cam_lead", "cam_load_lead"))
        self.assertEqual(c["D402"], 5000)

    def test_3d_off_preserves_r4_r5_and_no_odd_word_accesses(self):
        """When lv_on != 1, diag_3d_live must preserve r4:r5 for sys_call_far_r4r5; no patch may contain odd word ops."""
        syms = build.names()
        for p in build.PATCHES:
            for line in p.source.splitlines():
                s = line.split(";")[0].strip().lower()
                if not s or s.endswith(":"):
                    continue
                op, _, rest = s.partition(" ")
                if op in ("mov", "add", "sub", "cmp", "and", "or", "xor"):
                    for tok in rest.split(","):
                        tok = tok.strip()
                        if tok.startswith("[") and tok.endswith("]"):
                            inner = tok[1:-1]
                            if re.fullmatch(r"r\d+", inner):
                                continue
                            v = syms.get(inner, int(inner, 16) if inner.startswith("0x") else None)
                            if v is not None:
                                self.assertEqual(v & 1, 0, f"{p.name}: odd word access {s} (0x{v:04X})")
        # Verify diag_3d_live with lv_on=0 jumps to r5:r4 with r4 and r5 completely untouched
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        c = Cpu(self.img, v12)                      # lv_on is 0xFF (stock)
        # Put a tiny probe at 0x0E7000 that saves r4/r5 to 0xD7FE and returns
        probe, _ = assemble("mov [0xd7fc],r4\n mov [0xd7fe],r5\n rets", 0xE7000, {})
        c.load(0xE7000, probe)
        c.r(4, 0x7000)
        c.r(5, 0x000E)
        c.call(self.label("live_tune", "diag_3d_live"))
        self.assertEqual((c[0xD7FC], c[0xD7FE]), (0x7000, 0x000E))

    def test_all_hooks_preserve_callee_saved_registers_and_stacks(self):
        """Every patch entry point preserves C166 callee-saved regs (r6-r9) and leaves user stack r0 & SP balanced."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal_on = build.calibration(v12, {"al_on": 1, "vl_on": 1})
        # (patch, label, allowed_changed_callee_regs, setup_fn)
        def _setup_3d(c):
            c.b[0xC800:0xC805] = bytes([0, 0xD7, 0xD0, 1, 1])
            c["F422"], c["F428"] = 0xC800, 6
        cases = (
            ("ram_clear", "ram_clear", set(), None),
            ("air_lead", "air_lead", set(), lambda c: c.__setitem__("FDBE", 8)),
            ("pump_prime", "pump_prime", set(), lambda c: c.__setitem__("FDBE", 1)),
            ("cruise_snap", "cruise_up", set(), lambda c: None),
            ("cruise_snap", "cruise_down", set(), lambda c: None),
            ("cruise_snap", "cruise_held", set(), lambda c: None),
            ("fan_lead", "fan_step", set(), lambda c: c.__setitem__("FD8A", 1 << 11)),
            ("fan_lead", "fan_relay_b", {6}, None),             # rl6 is the hook's output register
            ("fan_lead", "fan_relay_w", {6}, None),             # rl6 is clobbered before stock reloads it
            ("heat_and_log", "can_extra", set(), lambda c: (c.__setitem__(FW["can_obj11"], 0x5555), c.__setitem__(FW["can_obj12"], 0x5555))),
            ("heat_and_log", "lamp_byte", set(), None),
            ("heat_and_log", "gauge_byte", set(), None),
            ("idle_support", "support_pd", set(), lambda c: c.__setitem__("FDBE", 8)),
            ("idle_support", "support_floor", set(), lambda c: c.__setitem__("FDBE", 8)),
            ("idle_support", "idle_i_freeze", set(), lambda c: c.__setitem__("FDBE", 4)),
            ("cold_glide_and_oil", "oil_temp_koeo_fix", set(), lambda c: c.__setitem__("FDBE", 1)),
            ("cold_glide_and_oil", "cold_idle_glide", set(), lambda c: c.__setitem__("FDBE", 4)),
            ("cruise_plus", "cru_cancel_wrap", set(), lambda c: c.__setitem__("FD3C", 1 << 14)),
            ("cruise_plus", "cru_sm_wrap", set(), lambda c: c.__setitem__("FD3C", 1 << 14)),
            ("cruise_plus", "pub_cruise_maxsel", set(), lambda c: c.__setitem__("FD3C", 1 << 14)),
            ("clutch_start", "start_count", set(), lambda c: c.__setitem__("FDBE", 1)),
            ("clutch_start", "start_allowed", set(), lambda c: c.__setitem__("FDBE", 1)),
            ("clutch_start", "start_goes_on", set(), None),
            ("clutch_start", "prime_cut", set(), None),
            ("clutch_start", "crank_cut", set(), None),
            ("clutch_start", "seg_cut", set(), None),
            ("pedal_fine_10ms", "pedal_10ms_odd", set(), lambda c: c.__setitem__("FDBE", 8)),
            ("pedal_fine_10ms", "pedal_demand_fine", set(), lambda c: (c.__setitem__("FDBE", 8), c.b.__setitem__(0xCB35, 3))),
            ("scurve_and_reserve", "scurve_damping", set(), lambda c: (c.__setitem__("FDBE", 8), c.b.__setitem__(0xCBC5, 2))),
            ("scurve_and_reserve", "reserve_inject", {8}, lambda c: (c.__setitem__("FDBE", 8), c.__setitem__("E58C", 320))),
            ("vvt_oil_park", "oil_cam_park", {6}, lambda c: c.b.__setitem__(0xCB19, 180)),
            ("vvt_cam_lead", "cam_load_lead", set(), lambda c: (c.__setitem__("FDBE", 8), c.__setitem__("E58C", 320))),
            ("live_tune", "diag_3d_live", set(), _setup_3d),
        )
        for patch, lbl, allow, setup in cases:
            for cal in (v12, cal_on):
                if patch == "live_tune" and cal is v12:
                    continue                                    # tested separately with probe above
                c = Cpu(self.img, cal)
                c.call(self.label("ram_clear", "ram_clear"))
                if setup:
                    setup(c)
                r0_before, sp_before = c.r(0), c[0xFE12]
                for reg in (6, 7, 8, 9):
                    c.r(reg, 0x1111 * reg)
                c.call(self.label(patch, lbl), 100, 200)
                self.assertEqual(c.r(0), r0_before, f"{patch}:{lbl} unbalanced user stack r0")
                self.assertEqual(c[0xFE12], sp_before, f"{patch}:{lbl} unbalanced sys stack SP")
                for reg in (6, 7, 8, 9):
                    if reg not in allow:
                        self.assertEqual(c.r(reg), 0x1111 * reg, f"{patch}:{lbl} clobbered r{reg}")

    def test_stack_watermarks_stock_vs_p3(self):
        """p3 adds <=24 B user stack and <=16 B system stack over stock across active driving + CAN + starter + oil tasks."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal_p3 = build.calibration(v12)

        def peak(prog, cal):
            e = EngineLoop(prog, cal, settle=1.0)
            c = e.c
            r0_top, sp_top = c.r(0), c[0xFE12]
            for a in range(0xE012, r0_top, 2):
                c[a] = 0x7F7D
            for a in range(0xF220, sp_top, 2):
                c[a] = 0x7D7F
            e.gear, e.locked, e.clutch_nm, e.rpm = 2, True, 250.0, 1050.0
            e.omega, e.kmh = e.rpm * W, 1.05 * KMH_PER_KRPM[1]
            c.s["E5F6"] = -192
            for i, ped in enumerate([0.0] * 5 + [1.2] * 5 + [15.0] * 10):
                c.b[0xCD3A] = 132 if i == 8 else 140
                e.pedal(ped)
                e._car_inputs()
                adc = round(e.plate * 1024 / 14349)
                c["F9C0"], c["F9BE"] = 100 + adc, 900 - adc
                c["E494"], c["E496"] = 100, 900
                c["D0BC"] = round(e.plate)
                c.call(0xC4C08)
                e.timers()
                for t in e.tasks10:
                    e.task(t)
                if e.tick % 10 == 0:
                    for t in (0x51, 0x76, 0x89, 0x8A, 0x8B):
                        e.task(t)
                if prog is not None:
                    c[FW["can_obj11"]] = c[FW["can_obj12"]] = 0x5555
                    c.call(self.label("heat_and_log", "can_extra"), 0)
                c.call(0xCE35C)
                if i == 0:
                    c.call(0xCF9A8)
                for _ in range(10):
                    e._ms()
                    e._crank()
                e.tick += 1
            return (
                r0_top - next(a for a in range(0xE012, r0_top, 2) if c[a] != 0x7F7D),
                sp_top - next(a for a in range(0xF220, sp_top, 2) if c[a] != 0x7D7F),
            )

        u0, s0 = peak(None, v12)
        u1, s1 = peak(self.img, cal_p3)
        self.assertLessEqual(u1 - u0, 24)
        self.assertLessEqual(s1 - s0, 16)

    def test_obd_reprogramming_path_and_3d_security_on_p3(self):
        """Through real diag_service_dispatch (0x0AD206): $3D requires $27 unlock, and $28 + $A5 01 reprogramming entry stays intact."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal_p3 = build.calibration(v12)
        for cal, is_p3 in ((v12, False), (cal_p3, True)):
            c = Cpu(self.img, cal)
            c.call(0xDCD76, limit=5_000_000)
            c.b[0xF434] = 1                                     # 1 = physical addressing (mask_p), 2 = functional (mask_f)
            c["FD02"] = 0
            c.b[0xF3BE] = 0                                     # engine stopped

            def kwp(req):
                buf = 0xC800
                c.b[0xF436] = req[0]
                for i, b in enumerate(req[1:]):
                    c.b[buf + i] = b
                c["F422"] = c["F424"] = buf
                c["F428"] = len(req)
                c.b[0xF435] = 0xFF
                c.call(0xAD206)
                return c.b[0xF435]

            # Locked (default session = 1): $3D must be rejected with NRC 0x33!
            c.b[0xF433] = 1
            self.assertEqual(kwp(bytes([0x3D, 0, 0, 0, 0])), 0x33)
            # Unlocked ($27 01/02 -> bit 1 set): $28 and $A5 01 (OBD reflash exit) must succeed!
            c.b[0xF433] = 3
            self.assertEqual(kwp(bytes([0x28])), 0)
            self.assertEqual(kwp(bytes([0xA5, 0x01])), 0)
            if is_p3:
                self.assertEqual(kwp(bytes([0x3D, 0, 0, 0, 0])), 0)

    def test_fail_safe_limp_mode_stand_down(self):
        """When throttle limp mode (v_thr_limp_level != 0) or Level-2 reaction (FD20.11) is active, all custom driveability patches stand down."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal = build.calibration(v12, {"al_on": 1, "vl_on": 1})
        for limp_setup in (lambda c: c.b.__setitem__(0xC804, 1), lambda c: c.bit("FD20", 11, 1)):
            c = Cpu(self.img, cal)
            c.call(self.label("ram_clear", "ram_clear"))
            limp_setup(c)
            # air_lead returns unmodified v_air_flow_sp in r12
            c["FDBE"], c["D760"], c["D6E8"], c.b[0xCADA] = 8, 2000, 500, 40
            c.call(self.label("air_lead", "air_lead"))
            self.assertEqual(c.r(12), 2000)
            # reserve_inject leaves r8 untouched even with huge damp_lag
            c["E58C"], c["E4EE"] = 1000, 0
            c.r(8, 0)
            c.call(self.label("scurve_and_reserve", "reserve_inject"))
            self.assertEqual(c.r(8), 0)
            # cam_load_lead leaves v_cam_load == v_air_charge_sp
            c["E50A"] = 5000
            c.call(self.label("vvt_cam_lead", "cam_load_lead"))
            self.assertEqual(c["D402"], 5000)
            # support_floor clears transient load catches & fuel-cut ramp
            c[FW["fi_tq"]] = 128
            c[FW["el_tq"]] = 96
            c.b[FW["fc_act"]] = 1
            c.call(self.label("idle_support", "support_floor"))
            self.assertEqual((c[FW["fi_tq"]], c[FW["el_tq"]], c.b[FW["fc_act"]]), (0, 0, 0))
            # cruise_snap zero-grid guard never traps or corrupts
            cal_zero = build.calibration(v12, {"cs_on": 1, "cs_grid": 0})
            cz = Cpu(self.img, cal_zero)
            cz.b[0xC7DE] = 1
            self.assertEqual(cz.call(self.label("cruise_snap", "cruise_up"), 10000, 256), 10256)
            cz.b[0xC7DE] = 0xFF
            self.assertEqual(cz.call(self.label("cruise_snap", "cruise_down"), 10000, 256), 9744)

    def test_extreme_live_tuning_fuzz_and_state_recovery(self):
        """Fuzz all 64 live-tuning RAM bytes with extreme/random values via $3D: zero traps, strict clamps, zero L2 faults, zero stuck states."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        cal = build.calibration(v12)
        rnd = random.Random(2026)
        patterns = [
            bytes([0x00] * 64),
            bytes([0xFF] * 64),
            bytes([0x01] * 64),
            bytes([0xFE] * 64),
            bytes([0x7F] * 64),
        ] + [bytes(rnd.randrange(256) for _ in range(64)) for _ in range(8)]
        for idx, pat in enumerate(patterns):
            e = EngineLoop(self.img, cal, settle=0.5)
            c = e.c
            # Write all 64 live-overlay bytes via $3D (0x00D7C0..0x00D7FF) using ISO-TP buffer 0xC210
            buf = 0xC210
            hdr = bytes([0x00, 0xD7, 0xC0, 64])
            for i, b in enumerate(hdr + pat):
                c.b[buf + i] = b
            c["F422"], c["F428"], c.b[0xF435] = buf, 5 + 64, 0xFF
            c.call(0xAD2A4)
            self.assertEqual(c.b[0xF435], 0, f"pattern {idx} $3D write failed")
            # Verify all hard safety ceilings and even fast-log addresses
            for a in range(0xD7C0, 0xD7D0, 2):
                self.assertEqual(c[a] & 1, 0, f"pattern {idx} odd log addr at 0x{a:04X}")
            for name, ceiling in (
                ("lv_fi_nm", 8), ("lv_el_nm", 8), ("lv_ac_cap", 12), ("lv_cg_rpm", 250),
                ("lv_cg_sec", 40), ("lv_dr_scale", 64), ("lv_pf_max", 60), ("lv_ls_ns_gain", 128),
                ("lv_ls_res_ped", 100), ("lv_iz_band", 60), ("lv_fc_step", 128), ("lv_cr_so_rate", 100),
                ("lv_vl_gain", 64),
            ):
                v = c.b[FW[name]]
                if v != 0xFF:
                    self.assertLessEqual(v, ceiling, f"pattern {idx} {name}={v} > {ceiling}")
            v_csr = c.b[FW["lv_cr_so_rate"]]
            if v_csr not in (0, 0xFF):
                self.assertGreaterEqual(v_csr, 15, f"pattern {idx} lv_cr_so_rate={v_csr} < 15")
            for name, ceiling in (("lv_ls_res_max", 384), ("lv_cr_cl_max", 500), ("lv_sc_band", 255)):
                v = c[FW[name]]
                if v != 0xFFFF:
                    self.assertLessEqual(v, ceiling, f"pattern {idx} {name}={v} > {ceiling}")
            # Drive through idle -> light pedal -> brisk tip-in -> lift-off + telemetry + starter + oil + cam
            e.gear, e.locked, e.clutch_nm = 2, True, 250.0
            e.rpm = 1200.0
            e.omega, e.kmh = e.rpm * W, 1.2 * KMH_PER_KRPM[1]
            for i, ped in enumerate([0.0, 1.5, 18.0, 0.0, 50.0, 0.0] * 3):
                e.step(ped)
                c[FW["can_obj11"]] = c[FW["can_obj12"]] = 0x5555
                c.call(self.label("heat_and_log", "can_extra"), 0)
                c.call(0xCE35C)
                c.call(self.label("vvt_cam_lead", "cam_load_lead"))
            self.assertEqual(e.faults(), [], f"pattern {idx} tripped L2 faults: {e.faults()}")
            # Verify brake + engine stop clears all transient states cleanly (no stuck flags)
            c["FD40"] = 1 << 8                                  # brake pressed
            c["FDBE"] = 1                                       # engine stopped
            c["FD32"] = 1 << 2                                  # Cancel released
            c.call(self.label("cruise_plus", "pub_cruise_maxsel"))
            c.call(self.label("idle_support", "support_floor"))
            c.call(0xCE35C)
            self.assertEqual((c.b[FW["cr_soft_off"]], c.b[FW["fc_act"]], c.b[FW["op_st"]] & 2, c[FW["pp_wait"]]), (0, 0, 0, 0))

    def test_p3_review_regressions(self):
        """Regression checks: S-curve reversal never overshoots, $3D 0xFF/0xFFFF clamps when ON, ls_res_rpm clamped,
        v12_stock_tstat overheat thresholds above stock fans, op_act clears when toggled off, tr_misf_pk is sticky."""
        v12 = (SIMTEC / "custom/out/SA58300A_custom_v12.dr").read_bytes()
        v12_st = (SIMTEC / "custom/out/SA58300A_custom_v12_stock_tstat.dr").read_bytes()
        cal = build.calibration(v12)
        # 1) Universal torque-direction law: across sharp reversals (hard/light lift-off, brisk stabs, rapid taps)
        #    in multiple gears, damped torque (0xE58A) may NEVER move away from live requested torque (0xE4E6).
        seq = [(0.0, 20), (80.0, 12), (0.0, 15), (45.0, 10), (12.0, 10), (0.0, 12), (35.0, 6), (0.0, 6), (60.0, 6), (0.0, 10)]
        for gear, rpm in ((1, 1500.0), (2, 2000.0), (4, 2800.0)):
            e = EngineLoop(self.img, cal, settle=2)
            e.gear, e.locked, e.clutch_nm = gear, True, 250
            e.rpm = rpm; e.omega = rpm * W; e.kmh = (rpm / 1000.0) * KMH_PER_KRPM[gear - 1]
            for ped, ticks in seq:
                for _ in range(ticks):
                    prev_d = e.c.s[0xE58A]
                    e.step(ped)
                    tgt, cur_d = e.c.s[0xE4E6], e.c.s[0xE58A]
                    if tgt < prev_d:
                        self.assertLessEqual(cur_d, prev_d, f"g{gear} ped={ped}: damped climbed ({prev_d}->{cur_d}) while tgt={tgt} < prev")
                    elif tgt > prev_d:
                        self.assertGreaterEqual(cur_d, prev_d, f"g{gear} ped={ped}: damped dropped ({prev_d}->{cur_d}) while tgt={tgt} > prev")
            self.assertEqual(e.faults(), [])
        # 2) $3D 0xFF/0xFFFF cannot bypass ceilings when owning feature is ON, and lv_ls_res_rpm clamps <= 2000
        c = Cpu(self.img, cal)
        c.call(self.label("ram_clear", "ram_clear"))

        def send_3d(addr, data):
            buf = 0xC800
            hdr = bytes([0, addr >> 8, addr & 0xFF, len(data)]) + data
            for i, b in enumerate(hdr):
                c.b[buf + i] = b
            c["F422"], c["F428"], c.b[0xF435] = buf, 1 + len(hdr), 0xFF
            c.call(0xAD2A4)
            self.assertEqual(c.b[0xF435], 0)

        send_3d(FW["lv_dr_scale"], bytes([0xFF]))
        send_3d(FW["lv_ls_res_max"], bytes([0xFF, 0xFF]))
        send_3d(FW["lv_ls_res_rpm"], (50000).to_bytes(2, "little"))
        send_3d(FW["lv_sc_band"], bytes([0xFF, 0xFF]))
        send_3d(FW["lv_pf_max"], bytes([0xFF]))
        send_3d(FW["lv_fi_nm"], bytes([0xFF]))
        self.assertEqual(c.b[FW["lv_dr_scale"]], 64)
        self.assertEqual(c[FW["lv_ls_res_max"]], 384)
        self.assertEqual(c[FW["lv_ls_res_rpm"]], 2000)
        self.assertEqual(c[FW["lv_sc_band"]], 255)
        self.assertEqual(c.b[FW["lv_pf_max"]], 60)
        self.assertEqual(c.b[FW["lv_fi_nm"]], 8)
        # 3) v12_stock_tstat overheat guard rejects 96 C oh_hi (109.5 C) and accepts CAL_OVERRIDES (116.25 C)
        with self.assertRaises(SystemExit):
            build.calibration(v12_st, check_overheat=True)
        cal_st = build.calibration(v12_st, values=build.CAL_OVERRIDES["v12_stock_tstat"], check_overheat=True)
        self.assertGreater(cal_st[0x77CD8 - 0x70000] * 0.75 - 48.0, 114.0)
        # 4) vvt_oil_park clears op_act when lv_op_on is toggled OFF live
        c.b[0xCB19], c.b[0xCADA], c.b[0xD63C] = 180, 31, 120
        c.call(self.label("vvt_oil_park", "oil_cam_park"))
        self.assertEqual(c.b[FW["op_act"]], 1)
        c.b[FW["lv_op_on"]] = 0
        c.call(self.label("vvt_oil_park", "oil_cam_park"))
        self.assertEqual(c.b[FW["op_act"]], 0)
        # 5) flight_rec_update tr_misf_pk stays sticky even if v_misf_cyl_cnt resets
        c["FDBE"] = 8; c[FW["can_obj11"]] = c[FW["can_obj12"]] = 0x5555
        c["E3F8"] = 5
        c.call(self.label("heat_and_log", "can_extra"), 0)
        self.assertEqual(c.b[FW["tr_misf_pk"]], 5)
        c["E3F8"] = 0
        c[FW["can_obj11"]] = c[FW["can_obj12"]] = 0x5555
        c.call(self.label("heat_and_log", "can_extra"), 0)
        self.assertEqual(c.b[FW["tr_misf_pk"]], 5)

    def test_static_safety_linter_passes_on_p3_and_catches_bugs(self):
        import lint
        from patches import PATCHES, Patch
        st = lint.lint_patches(PATCHES, self.listing)
        self.assertGreater(st["instructions"], 1500)
        self.assertGreater(st["divisions"], 0)
        # Negative self-checks: linter must catch odd word access, unguarded divu, unapproved write, stack leak
        for label, bad_src in (
            ("odd-word", "entry:\n    mov r4,[0xd781]\n    rets"),
            ("unguarded-divu", "entry:\n    divu r4\n    rets"),
            ("unapproved-write", "entry:\n    mov [0xe15a],r4\n    rets"),
            ("stack-leak", "entry:\n    push r4\n    rets"),
            ("infinite-loop", "entry:\nloop:\n    jmp uc,loop\n    rets"),
        ):
            bad = (Patch("air_lead", ((0xC4DF0, "da0cc84c", "entry"),), source=bad_src),)
            with self.assertRaises(lint.LintError, msg=f"linter missed {label}"):
                lint.lint_patches(bad, values={})


class DrivelineTest(unittest.TestCase):
    """DriveLoop: the engine on an elastic driveline (v6 study)."""

    @staticmethod
    def press(cal, pedal):
        """2nd gear at 1000 rpm, foot off, then pedal %: how far the pull drops back before it comes again, m/s2."""
        from .driveloop import DriveLoop, Line, per_rad
        e = DriveLoop(calibration=cal, line=Line(3.0, .06, .9))
        for _ in range(150):
            e.follow(1000, 1000 * .10472 * per_rad(2) * 3.6, 0, 2)
        e.release(2, 250, e.net_nm)
        a = []
        for _ in range(110):
            e.step(pedal)
            a.append(e.accel)
        top, dip = a[0], 0.0
        later = [max(a[i:]) for i in range(len(a))]
        for v, w in zip(a, later):
            top = max(top, v)
            dip = max(dip, min(top, w) - v)
        return dip, max(e.level2().values())

    def test_hard_press_from_zero_swings_less_on_v6(self):
        out = SIMTEC / "custom/out"
        (v4, _), (v6, level2) = (self.press((out / f"SA58300A_custom_{v}.dr").read_bytes(), 100) for v in ("v4", "v6"))
        self.assertGreater(v4, 0.8)
        self.assertLess(v6, 0.7 * v4)
        self.assertEqual(level2, 0)


if __name__ == "__main__":
    unittest.main()
