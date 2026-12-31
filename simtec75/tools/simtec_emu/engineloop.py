"""The ECU's whole torque path running a simulated engine: pedal voltage in, crankshaft speed out.

The firmware's own tasks run in the order and at the rates of its scheduler (note 02_sys): pedal, engine states, idle control, torque
coordination, throttle, air model, ignition, fan, cruise and the complete Level-2 monitor, after the real start-up initialisation `0dcd76`.
The engine around them is not firmware: intake and throttle motor of `airloop`, a crankshaft with inertia and friction, and a clutch with a
car behind it. So a change in the program can be tried where it matters: idling, stalling, light pedal, pulling away.

    from tools.simtec_emu.engineloop import EngineLoop
    e = EngineLoop(calibration=cal)                     # starts it and lets it settle at idle
    for _ in range(300): e.step(pedal=4.0)              # %, foot travel; .rpm, .true_nm (indicated), .faults()

`CutLoop` below also leaves out single injections (overrun fuel cut and the staged return after it).

What is left out: temperatures (fixed), CAN reception, knock, purge, cam movement (`Car.cam` adds its measured torque loss), lambda control. Fuel is always right unless `Car.burn` says so.
"""
import math
from collections import deque
from dataclasses import dataclass, field

from tools.calsim import hold
from tools.simtec_emu import native
from tools.simtec_emu.airloop import AirLoop, Plant

TABLE, W = 0x92EF8, 2 * math.pi / 60
MS10 = (0x3D, 0x3E, 0x2A, 0x58, 0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88)
MS100 = (0x51, 0x76, 0x89, 0x8A, 0x8B)
SEGMENT = (0x15, 0x5B, 0x16, 0x8C, 0x8D, 0x02, 0x03, 0x17)
TIMERS = ((1, 0x92DDC, 0xF5F0, 26), (10, 0x92E44, 0xF624, 35), (100, 0x92ED0, 0xF66A, 10))
QUEUES = ((0xCE0D, 0xCE13), (0xCE0F, 0xCE53), (0xCE11, 0xCE93))
SKIP_QUEUED = {0x3A, 0x3B, 0x3C, 0x54, 0x55, 0x56, 0x05, 0x27, 0x48, 0x4A, 0x4B, 0x61, 0x66}       # diagnosis and CAN jobs that need hardware
CAM_LAG = 0.4            # s, exhaust cam behind the load in the same recording
KMH_PER_KRPM = (7.4, 14.1, 21.3, 29.2, 37.2)


@dataclass(frozen=True)
class Car:
    """What the engine is bolted to, and how it differs from what the ECU believes."""
    inertia: float = 0.21           # kg m2, engine and flywheel (tools/calsim)
    mass: float = 1400
    burn: float = 1.0               # torque of the same air: LPG or a tired engine below 1
    friction: float = 1.0           # drag against the ECU's own loss estimate
    drag_nm: float = 0.0            # drag the ECU does not know about (steering pump, headlights, a stiff gearbox)
    cam: str = ""                   # "petrol" or "LPG": torque lost to the exhaust cam's movement as measured on 2026-12-23 (tools/calsim/hold.py)
    gain: float = 1.0               # part load: real torque changes against the ECU's estimate, about 22 Nm indicated (parked v5 test, 2026-12-23: see LIVELY)
    gain_lag_ms: int = 0            # and how much later they come
    road_n: float = 170.0
    air: Plant = field(default_factory=Plant)


# Fitted to the swinging revs of traces/drives/2026-12-23_2030_v5. Without it the simulated engine is too tame: it settles where the car hunts.
LIVELY = dict(gain=1.7, gain_lag_ms=150, drag_nm=3.0)
HARSH = dict(gain=1.9, gain_lag_ms=200, drag_nm=3.0)


class EngineLoop(AirLoop):
    def __init__(self, program=None, calibration=None, car=Car(), coolant_c=90, iat_c=20, settle=6.0, tasks10=MS10, before=None):
        self.car, self.tick, self.cyl, self.extra_nm = car, 0, 0, 0.0
        self.kmh, self.gear, self.clutch_nm, self.locked, self.brake_n, self.foot = 0.0, 0, 0.0, False, 0.0, 0.0
        self.cam_deg = hold.CAM[0]
        self.tasks10, self.running = tasks10, False
        self.late = deque(maxlen=max(1, car.gain_lag_ms))
        super().__init__(850, 25, program, calibration, car.air, iat_c, coolant_c, settle=0)
        c = self.c
        if before:
            before(self)
        c.b[0xCB57] = c.b[0xCB4F]
        c.b[0xCB44] = c.b[0xCB45] = c.b[0xCB4F]
        c.b[0xCD3A] = c.b[0xCD3B] = 140
        c.b[0xCB19] = 40 + coolant_c
        c["E488"] = (40 + coolant_c) << 8
        c["D74E"] = 0x2E2B
        c.call(0xDCD76, limit=5_000_000)
        c[0xFDDE] = 0x000F                                      # all 4 injectors firing so Level-2 mon_tq_actual (0xCB6D) is active
        c.s["D752"] = car.air.learnt
        c.b[0xCB55] = round((coolant_c + 48) / .75)
        c["E46E"] = c.b[0xCB55] * 4
        c.b[0xCB19] = 40 + coolant_c
        c.b[0xCBBA] = 0
        for phase in (1, 2, 3):                                 # tables by temperature: idle targets, fuel-cut rpm, ignition
            c.b[0xCB60] = phase
            c.call(0xCF418)
        c.call(0xD379A)                                         # friction by temperature
        c.b[0xCF11], c.b[0xCF12], c.b[0xCF13] = 0, 255, 0       # answers of the external watchdog
        c.b[0xC8B6] = c.b[0x70441]                              # top speed 240 km/h (0b852e, not run). At 0 the top-speed limiter 0c885c caps the revs while the car moves
        c["CC60"] = 0
        c["F5EC"] = 0xF460                                      # lambda object, set by the 5 ms lambda task that is left out
        c.bit("FD8A", 11, 1)
        c.bit("FD56", 3, 1)
        c["FDBE"] = 2                                           # cranking
        c.b[0xCC01] = 1
        self.rpm, self.omega = 850.0, 850 * W
        self.seg = 0.0
        self.pedal(0)
        self._segment_inputs()
        for _ in range(1000):                                   # ignition on for a while: the idle target creeps up by 1 rpm per pass
            self.task(0x80)
        for _ in range(round(settle * 100)):
            self.step(0)
        self.faults_at_start = self.faults()

    # --- firmware side -------------------------------------------------------------------------------------------------------------------
    def task(self, i):
        c, a = self.c, TABLE + 4 * i
        c.call(c[a] | c[a + 2] << 16, limit=2_000_000)
        for idx, buf in QUEUES:                                  # jobs it queued for other tasks
            while c.b[idx] != c.b[idx + 1]:
                j = c.b[buf + c.b[idx]]
                c.b[idx] = c.b[idx] + 1 & 63
                if j not in SKIP_QUEUED:
                    self.task(j)

    def timers(self):
        c = self.c
        for every, table, words, n in TIMERS:
            if self.tick % every:
                continue
            for i in range(n):
                if v := c[words + 2 * i]:
                    c[words + 2 * i] = v - 1
                    if v == 1:
                        a = c[table + 4 * i] | c[table + 4 * i + 2] << 16
                        c.call(a, limit=2_000_000)

    def pedal(self, pct):
        """Both sensors at this share of the travel between the calibration's end points."""
        c, self.foot = self.c, pct
        for adc, lo8, dead, full in ((0xF9BC, 0x703F4, 0x703F8, 0xE446), (0xF9BA, 0x703F5, 0x703F9, 0xE448)):
            lo, hi = c.b[lo8] * 4 + c.b[dead], c[full]
            c[adc] = round(lo + pct / 100 * (hi - lo)) if pct > 0 else c.b[lo8] * 4

    def _segment_inputs(self):
        c, t = self.c, round(5_625_000 / max(self.rpm, 60))
        c["F730"], c["F732"] = t & 0xFFFF, t >> 16
        c["F744"] = min(65535, round(22.5e6 / max(self.rpm, 350)))
        c.b[0xCD43] = self.cyl

    def segment(self):
        """End of a half revolution: the segment tasks."""
        self.cyl = self.c.b[0x93552 + self.cyl]
        self._segment_inputs()
        for i in SEGMENT:
            if i != 0x5B:                                       # AirLoop already ran it
                self.task(i)

    def _car_inputs(self):
        c, on = self.c, self.gear > 0 and self.locked
        c.b[0xCBC6], c["D1AC"] = round(self.kmh), round(self.kmh * 128)
        c.b[0xCBC5] = self.gear if on else 0
        c.bit("FD40", 13, on)
        c.bit("FD40", 7, self.gear > 0 and not self.locked)
        c["CC60"] = 0

    def step(self, pedal=0.0, *_, **__):
        """10 ms with the foot at pedal %."""
        if native.engine(self, pedal):                          # the same in C
            return
        c = self.c
        self.pedal(pedal)
        self._car_inputs()
        adc = round(self.plate * 1024 / 14349)
        c["F9C0"], c["F9BE"] = 100 + adc, 900 - adc
        c["E494"], c["E496"] = 100, 900
        c["D0BC"] = round(self.plate)
        c.b[0xCD3A] = 140
        if self.tick % 100 == 0:
            for a in (0xC5C16, 0xC4CF2):
                c.call(a)
        c.call(0xC4C08)
        self.timers()
        for i in self.tasks10:
            self.task(i)
        if self.tick % 10 == 0:
            for i in MS100:
                self.task(i)
        self.sp = c["E4B2"]
        self.cam_deg += (hold.interp(hold.AIR, hold.CAM, c.s["CFFC"] / 32) - self.cam_deg) * .01 / CAM_LAG
        for _ in range(10):
            self._ms()
            self._crank()
        self.tick += 1
        self.true_nm, self.ecu_nm = self.indicated(), c.s["CFF2"] / 32

    # --- the engine and the car ----------------------------------------------------------------------------------------------------------
    def indicated(self):
        c = self.c
        eff = c["E764"] / 32768 * c["E670"] / 32768
        nm = self.m.base_nm(self.rpm, round(self.true_charge)) * eff * self.car.burn
        if self.car.gain == 1.0:
            return nm
        return 22 + (self.late[0] - 22) * self.car.gain if self.late and self.state == 3 else nm

    def drag(self):
        cam = 0.0
        if self.car.cam and self.state == 3:                    # part load only: at idle the cams stand still
            base, per_deg = hold.FUEL[self.car.cam]
            cam = base + per_deg * self.cam_deg + hold.DRAG * max(0.0, self.rpm - 2100)
        return -self.c.s["E646"] / 32 * self.car.friction + self.car.drag_nm + self.extra_nm + cam

    def _crank(self):
        k = self.car
        if self.rpm < 60:
            self.omega = self.rpm = 0.001
            return
        self.late.append(self.m.base_nm(self.rpm, round(self.true_charge)) * self.c["E764"] / 32768 * self.c["E670"] / 32768 * k.burn)
        nm = self.indicated() - self.drag()
        r = KMH_PER_KRPM[self.gear - 1] / 3.6 / (1000 * W) if self.gear else 0.0        # m per rad
        if not self.gear:
            self.locked = False
            self.omega += nm / k.inertia * .001
            self.kmh = max(0.0, self.kmh - (k.road_n + self.brake_n) / k.mass * .0036)
        else:
            wheel = self.kmh / 3.6 / r
            resist = (k.road_n if self.kmh > .1 else 0.0) + self.brake_n
            if self.locked:
                self.omega += (nm - resist * r) / (k.inertia + k.mass * r * r) * .001
                self.kmh = self.omega * r * 3.6
                if self.clutch_nm <= 0:
                    self.locked = False
            else:
                sign = 1 if self.omega > wheel else -1
                new = self.omega + (nm - sign * self.clutch_nm) / k.inertia * .001
                self.kmh = max(0.0, self.kmh + (sign * self.clutch_nm / r - resist) / k.mass * .0036)
                if (new - self.kmh / 3.6 / r) * sign <= 0 and self.clutch_nm > 0:
                    self.locked = True
                self.omega = new
        self.omega = max(self.omega, 0.0)
        self.rpm = self.omega / W

    def _ms(self):
        if self.rpm > 60:
            super()._ms()

    # --- what to look at -----------------------------------------------------------------------------------------------------------------
    @property
    def state(self):
        return self.c.b[0xCC01]

    @state.setter
    def state(self, v):
        pass

    def level2(self):
        """Debounce counters of the Level-2 checks that a torque change can upset (a fault at 12)."""
        b = self.c.b
        return {"torque": b[0xC1FD], "idle P/D": b[0xCB81], "idle I": b[0xCB84], "least torque": b[0xCB97], "most torque": b[0xCB94], "losses": b[0xCB92], "load": b[0xC1C4],
                "rpm": b[0xC1E7], "pedal": b[0xC1ED]}

    def faults(self):
        c = self.c
        bits = {"torque": ("FD28", 15), "idle P/D": ("FD6E", 8), "idle I": ("FD6E", 9), "least torque": ("FD70", 5), "most torque": ("FD70", 4), "losses": ("FD70", 2),
                "load": ("FD22", 4), "limp rpm": ("FD22", 6), "rpm": ("FD28", 8), "pedal": ("FD28", 9), "monitor itself": ("FD94", 7), "reaction": ("FD20", 11)}
        return [k for k, (w, n) in bits.items() if c.bit(w, n)]


class CutLoop(EngineLoop):
    """EngineLoop in which single injections can be missing: overrun fuel cut and the staged return after it.

    The crank dispatcher `0d5812` steps the real pattern code `0bb0dc`; the 8-event rotator of the injector interrupt (note 19 §2) is copied
    here, because the interrupt itself needs the timers. A skipped injection takes the torque of that cylinder away `DELAY` half turns later.
    """
    DELAY = 3               # injection ends before the intake stroke, the power stroke comes about 1.5 turns later

    def __init__(self, *a, **k):
        self.fired, self.now = [1] * self.DELAY, 1
        super().__init__(*a, **k)

    def segment(self):
        c = self.c
        heads = {i: c.b[i] for pair in QUEUES for i in (pair[0], pair[0] + 1)}
        c.call(0xD5812, limit=2_000_000)
        for i, v in heads.items():                               # segment() starts the tasks itself
            c.b[i] = v
        super().segment()
        req, pat = c["F6C2"], c["F6E8"]
        if req != pat:
            if req & 0x8000:
                req &= 0x7FFF
                c["F6C2"], c["F6E6"] = req, 0x80
            c["F6E8"] = pat = req
        rot = c["F6E6"] & 0xFF or 0x80
        c["F6E6"] = rot >> 1 or 0x80
        self.fired.append(0 if rot & pat else 1)
        self.now = self.fired[-1 - self.DELAY]

    def indicated(self):
        return super().indicated() * self.now
