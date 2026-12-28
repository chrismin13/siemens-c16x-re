"""python3 -m unittest tools.simtec_emu.test_speed

The quick way to run a simulation (ECU program compiled, engine loop in C) against the plain one (interpreter, Python): every bit has to agree.
"""
import ctypes
import json
import random
import subprocess
import sys
import tempfile
import unittest
import unittest.mock
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from tools.calsim import cases, firmware
from tools.calsim.engine import Cal
from . import check, cpu, engineloop, native, translate
from .cpu import CAL_BASE, CALIBRATION, PROG_BASE, PROGRAM, REPO, SIMTEC, Cpu, EmulatorError
from .driveloop import DriveLoop

sys.path.insert(0, str(SIMTEC / "program"))
import build  # noqa: E402


class Loops(unittest.TestCase):
    def test_c_copy_belongs_to_this_python_model(self):
        self.assertEqual(native.fingerprint(), native.FINGERPRINT.read_text().strip(),
                         "the Python model was changed: change plant.c alike, then python3 -m tools.simtec_emu.check accept")

    def test_random_drives(self):
        """All loop classes. reference.json: the same drives as computed by the emulator of 2026-12-24 that had no C besides the interpreter."""
        bad, slow = check.compare(range(check.SEEDS))
        self.assertEqual(bad, [])
        self.assertEqual(slow, json.loads(check.REFERENCE.read_text()), "both agree with each other, but no longer with the recorded results")

    def test_side_by_side(self):
        """Engines that take turns in C (native.run) against each one alone, step by step."""
        for car, sport, kmh in ((engineloop.Car(cam="petrol"), False, 0.0), (engineloop.Car(cam="LPG", **engineloop.LIVELY), True, 20.0)):
            cal, stop = Cal("v4", sport=sport), 1900
            holds = [(p, load) for p in (0, 12, 25, 60) for load in (-1.0, 1.0)]
            engines = [firmware.warm(engineloop.EngineLoop, cal, car, lane) for lane in range(len(holds))]
            for _ in range(2):                                      # the second time on from where the first one ended
                for e, (_, load) in zip(engines, holds):
                    e.extra_nm = load
                before = [(bytes(e.c.b), firmware._shelf(e), e.c.machine.count) for e in engines]
                rpm = firmware.hold(engines, cal, [p for p, _ in holds], 6.55, kmh, stop)
                after = [check.state(e) for e in engines]
                self.assertGreater(len({len(x) for x in rpm}), 1)           # one of them ran past `stop` and left early
                for e, (ram, shelf, count) in zip(engines, before):
                    e.c.load(0, ram)
                    e.c.machine.count = count
                    e.__dict__.update(shelf)
                for i, (e, (p, _)) in enumerate(zip(engines, holds)):
                    with unittest.mock.patch.object(native, "run", lambda *_: None):
                        self.assertEqual(firmware.hold([e], cal, [p], 6.55, kmh, stop), [rpm[i]])
                    self.assertEqual(check.state(e), after[i])

    def test_recorded_movements_side_by_side(self):
        """firmware.replays in C against the same movements step by step, with another calibration than the recorded one."""
        moves = cases.moves(cases.raw(["2026-12-23"]))
        some = [c for kind in ("tipin", "liftoff", "blip") for c in [m for m in moves if m.kind == kind][:3]]
        self.assertEqual(len(some), 9)
        for cal in (Cal("v7"), Cal("stock", sport=True)):
            firmware.replays(some, cal)

            def done():
                for e in firmware._KEPT[next(reversed(firmware._KEPT))][0]:
                    e.c.machine.count = 0
                out = firmware.replays(some, cal)
                states = []
                for lane, _ in enumerate(some):
                    e = firmware._KEPT[next(reversed(firmware._KEPT))][0][lane]
                    e.fired[:-e.DELAY] = []                         # only the last ones are kept in C
                    states.append(check.state(e))
                return out, states
            quick = done()
            with unittest.mock.patch.object(native, "run", lambda *_: None):
                plain = done()
            self.assertTrue(quick[0] == plain[0], "torque")
            self.assertEqual([a == b for a, b in zip(quick[1], plain[1])], [True] * 9)

    def test_changed_program(self):
        """p2 patches functions in the middle of the translated program: those have to be interpreted, and only those."""
        img, _ = build.program()
        c = Cpu(img)
        self.assertTrue(0 < sum(c.machine.changed) < 40)
        self.assertEqual(sum(Cpu().machine.changed), 0)
        for seed in (0, 1, 2, 4):
            quick = check.digest(seed, program=img, length=.5)
            with check.slow():
                self.assertEqual(quick, check.digest(seed, program=img, length=.5))
            self.assertNotEqual(quick, check.digest(seed, length=.5))                  # it is not the stock program that ran

    def test_replaced_methods_are_used(self):
        """A subclass, or an instance, with its own physics gets the Python loop."""
        class Forced(DriveLoop):
            def _crank(self):
                self.rpm, self.omega = 1500., 1500 * engineloop.W

        def run(e):
            for _ in range(20):
                e.step(5)
            return e
        e = run(Forced(settle=.1))
        self.assertEqual(e.rpm, 1500.)
        e, seen = DriveLoop(settle=.1), []
        plain = e.segment
        e.segment = lambda: (seen.append(e.rpm), plain())[1]
        run(e)
        self.assertTrue(seen)
        f = run(DriveLoop(settle=.1))
        self.assertEqual(check.state(e), check.state(f))


class Program(unittest.TestCase):
    def test_errors_are_the_same(self):
        for what, kw, change in ((0xC4C08, {"limit": 5}, None), (0xC4C08, {"limit": 21000}, None), (0xD06A0, {}, (0xD06A0, b"\x9b\x64"))):
            res = []
            for interpret in (0, 1):
                c = Cpu()
                c.machine.interpret = interpret
                if change:
                    c.load(*change)
                try:
                    res.append(c.call(what, **kw))
                except EmulatorError as x:
                    res.append(str(x))
                res += [c.instructions, bytes(c.b[0xC000:0x10000])]
            self.assertEqual(res[:3], res[3:])

    def test_random_programs(self):
        """The translator on code no compiler would write: random functions that jump, loop, call each other, change DPP0, lose their return
        address, write to flash, never end. Result, error, instruction count and memory have to be those of the interpreter."""
        def compiled(seed):
            r = random.Random(seed)
            image, entries = random_program(r)
            with tempfile.TemporaryDirectory(dir=cpu.cache_folder()) as tmp:           # /tmp may be mounted noexec
                files = [Path(tmp) / f"{i}.c" for i in range(2)]
                for f, text in zip(files, translate.generate(image, 1, entries), strict=True):
                    f.write_text(text)
                so = Path(tmp) / "random.so"
                subprocess.run([*cpu.GCC, "-O1", "-Wno-unused", "-I", str(cpu.HERE), "-shared", "-o", str(so), *map(str, files), str(cpu.HERE / "c166.c"), "-lm"], check=True)
                return seed, r, image, entries, ctypes.CDLL(str(so))
        with ThreadPoolExecutor(4) as pool:
            programs = list(pool.map(compiled, range(4)))
        for seed, r, image, entries, lib in programs:
            lib.run.argtypes = [ctypes.c_void_p, ctypes.c_uint32, ctypes.c_int, ctypes.c_uint32]
            quick, slow = cpu.Machine(), cpu.Machine()
            slow.interpret, codes = 1, set()
            for m in (quick, slow):
                ctypes.memmove(ctypes.addressof(m) + PROG_BASE, image, len(image))
                ctypes.memmove(ctypes.addressof(m) + CAL_BASE, CALIBRATION.read_bytes(), 0x10000)
            for _ in range(800):
                a, ram, limit = r.choice(entries), random_ram(r), r.choice((30000, 40000))
                res = []
                for m in (quick, slow):
                    ctypes.memmove(ctypes.addressof(m), ram, len(ram))
                    m.count = 0
                    code = lib.run(ctypes.addressof(m), a, 0, limit)
                    res.append((code, m.count, m.fault_pc if code else 0, bytearray(ctypes.string_at(ctypes.addressof(m), len(ram)))))
                if res[0][0] != 6:                                  # says itself that translated code cannot do this
                    self.assertEqual(res[0][:3], res[1][:3], f"seed {seed}, function {a:x}")
                    if res[1][0]:                                   # after an error the flags are not kept up to date
                        for x in res:
                            x[3][0xFF10] = 0
                    self.assertTrue(res[0][3] == res[1][3], f"seed {seed}, function {a:x}: memory differs")
                codes.add(res[1][0])
            self.assertTrue({0, 2, 3, 5} <= codes, codes)           # finished, ran too long, wrote to flash, odd address


FUNCTIONS, SIZE, AT = 40, 128, 0xC0000


def random_program(r):
    byte = lambda: r.choice((0, 1, 2, 0x7F, 0x80, 0xFF, 0xF0 | r.randrange(16), 0xF0 | r.randrange(16), r.randrange(256)))        # noqa: E731
    word = lambda v: v.to_bytes(2, "little")                                                                                 # noqa: E731
    plain, pointers = list(translate.OPS), {0x84, 0xA4, 0x94, 0xB4, 0xB8, 0xB9, 0xC4, 0xE4, 0xD8, 0xC8, 0xE8, 0xC9, 0xD9, 0xE9}

    def instruction(room, me):
        k, ahead, cc = r.random(), r.randrange(max(1, room // 4)), r.randrange(16) << 4
        later = (AT & 0xFFFF) + SIZE * r.randrange(me + 1, FUNCTIONS) if me < FUNCTIONS - 1 else 0
        if k < .10:
            return bytes([cc | 13, ahead])                                                                                  # JMPR
        if k < .13:
            return bytes([r.choice((0x8A, 0x9A, 0xAA, 0xBA)), r.choice((0x88, 0xF0 | r.randrange(16), r.randrange(0x40))), ahead, cc])      # JB JNB JBC JNBS
        if k < .18 and later:
            return (bytes([0xDA, AT >> 16]) if k < .16 else bytes([0xCA, cc])) + word(later)                                # CALLS, CALLA
        if k < .23:
            op = r.choice((0xD7, 0xDC, 0xD1))                                                                               # EXTx
            return bytes([op, r.randrange(4) << 6 | r.randrange(4) << 4 | (r.randrange(16) if op == 0xDC else 0)]) + (bytes([r.randrange(4), 0]) if op == 0xD7 else b"")
        if k < .25:
            return bytes([cc | 13, 256 - r.randrange(1, 8)])                                                                # a loop
        while True:
            op = r.choice(plain)
            if not (op in pointers and r.random() < .7 or op & 15 in (4, 5) and op < 0x80 and r.random() < .3):              # mostly end in an error
                break
        b = [op, byte(), byte(), byte()]
        if op in translate.STATIC and r.random() < .8:
            b[2:] = word(r.randrange(0xC000, 0xF200, 2))
        if op in translate.REG:
            b[1] = 0xF0 | r.randrange(16) if r.random() < .7 else r.choice((b[1], b[1], 0, 0x88, 6, 7))
        if op & 15 in (14, 15) and r.random() < .3:
            b[1] = 0x88                                                                                                     # flags
        return bytes(b[:4 if op in translate.FOUR else 2])
    image, entries = bytearray(PROGRAM.read_bytes()), [AT + SIZE * i for i in range(FUNCTIONS)]
    for i, a in enumerate(entries):
        code = b""
        while len(code) < SIZE - 14:
            code += instruction(SIZE - 14 - len(code), i)
        code += r.choice((b"\xDB\x00", b"\xDB\x00", b"\xCB\x00")) * 64                                                       # RETS, sometimes RET
        image[a - PROG_BASE:a - PROG_BASE + SIZE] = code[:SIZE]
    return bytes(image), entries


def random_ram(r):
    m = bytearray(0x10000)
    m[0xC000:0xF200] = r.randbytes(0x3200)
    regs = [r.choice((0, 1, 0x7FFF, 0x8000, 0xFFFF, r.randrange(65536), *(r.randrange(0xC000, 0xF000, 2) for _ in range(12)))) for _ in range(16)]
    for a, v in ((0xFE00, 0x1C), (0xFE02, 0x1D), (0xFE04, 0x24), (0xFE06, 3), (0xFE10, 0xF290), (0xFE12, 0xF290), (0xFF1E, 0xFFFF), (0xFF10, r.randrange(256)),
                 *((0xF290 + 2 * i, v) for i, v in enumerate(regs))):
        m[a:a + 2] = v.to_bytes(2, "little")
    return bytes(m)


if __name__ == "__main__":
    unittest.main()
