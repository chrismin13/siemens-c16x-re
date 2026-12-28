"""EngineLoop with an elastic driveline: slack and spring between clutch and wheels, so that surging in gear and the clutch biting can be simulated
with the ECU's own code in the loop (ramps, anti-stall, reserve, spark, anti-jerk, air).

    e = DriveLoop(calibration=cal, car=Car(...), line=Line())
    e.follow(rpm, kmh, pedal, gear, clutch_down)        # 10 ms with the recorded engine speed forced on it: the ECU and the intake take up the recorded state
    e.release(gear, clutch_nm)                          # from here on the engine and the car are free
    e.step(pedal)                                       # .rpm, .kmh, .accel (m/s2 at the wheels), .shaft_nm

Driveline constants: fitted to the hard presses of traces/drives/2026-12-23_2352_v5 (ecu/simtec75/custom/v6_study/hardfit.py, 2nd gear).
"""
import math
import struct
from dataclasses import dataclass

from tools.drivelog.v2_model import interpolate2
from tools.simtec_emu.cpu import CALIBRATION
from tools.simtec_emu.engineloop import KMH_PER_KRPM, MS10, W, CutLoop


@dataclass(frozen=True)
class Line:
    hz: float = 3.0             # engine against the car in 2nd, clutch closed
    damping: float = 0.12
    slack: float = 0.9          # rad at the engine, in 2nd
    disc: float = 0.02          # kg m2, clutch disc and gearbox input


def _map(cal, a):
    w = lambda x, n: struct.unpack_from(f"<{n}H", cal, x - 0x70000)             # noqa: E731
    v = cal[a - 0x70000:a - 0x70000 + 14 * 12]
    return w(0x7466E, 14), w(0x74690, 12), [v[12 * i:12 * i + 12] for i in range(14)]


def _table(m, x, y):
    return interpolate2(*m, x, y)


def per_rad(gear):
    """Metres travelled per radian of the crank."""
    return KMH_PER_KRPM[gear - 1] / 3.6 / (1000 * W)


class DriveLoop(CutLoop):
    def __init__(self, *a, line=Line(), cams=True, **k):
        cal = k.get("calibration") or CALIBRATION.read_bytes()
        self.cams, self.maps, self.cam_to, self.cam_at = cams, (_map(cal, 0x756CD), _map(cal, 0x7560D)), [160.0, 144.0], [160.0, 144.0]
        self.line, self.free, self.want, self.accel, self.shaft_nm, self.net_nm = line, True, None, 0.0, 0.0, 0.0
        self.twist = self.disc = 0.0
        super().__init__(*a, **k)

    def segment(self):
        """The injector release sees no hardware, masks all four cylinders and so blocks the anti-jerk. Skipped injections (0xC92F) still block it."""
        super().segment()
        c = self.c
        c.b[0xCD26] = 0
        c.bit("FD4C", 1, c.b[0xC92F] != 0)
        if self.cams:
            self._cams()

    def _cams(self):
        """Exhaust and intake cam follow their stock maps (0x7560D, 0x756CD) by speed and load, parked at idle; rates and lag as recorded (v6 study)."""
        c, r, dt = self.c, max(500.0, self.rpm), 30 / max(self.rpm, 300)
        load = c["E50A"]
        want = (160, 144) if self.state != 3 else (_table(self.maps[0], r, load), _table(self.maps[1], r, load))
        for i, (w, lo, hi) in enumerate(zip(want, (240, 190), (420, 340))):
            rate = lo + (hi - lo) * min(1.0, max(0.0, (r - 1000) / 1000))                # counts per second
            self.cam_to[i] += min(rate * dt, max(-rate * dt, w - self.cam_to[i]))
            self.cam_at[i] += (self.cam_to[i] - self.cam_at[i]) * min(1.0, dt / .10)
        c.b[0xD534], c.b[0xD668] = round(self.cam_at[0]), 171 if self.cam_at[1] > 163 else round(self.cam_at[1])

    # --- spring as seen from the crank in the present gear -------------------------------------------------------------------------------
    def _spring(self):
        l, J, M = self.line, self.car.inertia, self.car.mass
        r2, r = per_rad(2), per_rad(self.gear)
        k2 = (2 * math.pi * l.hz) ** 2 / (1 / J + 1 / (M * r2 * r2))
        k = k2 * (r / r2) ** 2                                   # same shafts behind another ratio
        return k, 2 * l.damping * math.sqrt(k / (1 / J + 1 / (M * r * r))), l.slack * r2 / r

    def follow(self, rpm, kmh, pedal, gear=0, down=False):
        self.free, self.want, self.gear, self.locked = False, (self.omega, rpm * W), gear, bool(gear) and not down
        self.kmh = kmh
        self.step(pedal)
        self.free = True

    def release(self, gear, clutch_nm=250.0, shaft_nm=0.0):
        self.gear, self.clutch_nm, self.locked = gear, clutch_nm, clutch_nm >= 200
        k, _, slack = self._spring()
        self.disc = self.omega if self.locked else self.kmh / 3.6 / per_rad(gear)
        self.twist = shaft_nm / k + (slack / 2 if shaft_nm >= 0 else -slack / 2)

    def _crank(self):
        if not self.free:
            a, b = self.want
            self.late.append(self.m.base_nm(self.rpm, round(self.true_charge)) * self.c["E764"] / 32768 * self.c["E670"] / 32768 * self.car.burn)
            self.net_nm = self.indicated() - self.drag()
            self.omega += (b - a) / 10
            self.rpm = self.omega / W
            return
        if not self.gear:
            self.net_nm = self.indicated() - self.drag()
            return super()._crank()
        k, c, slack = self._spring()
        car, r, dt = self.car, per_rad(self.gear), .001
        self.late.append(self.m.base_nm(self.rpm, round(self.true_charge)) * self.c["E764"] / 32768 * self.c["E670"] / 32768 * car.burn)
        nm = self.net_nm = self.indicated() - self.drag()
        wheel = self.kmh / 3.6 / r
        x = self.twist - slack / 2 if self.twist > slack / 2 else self.twist + slack / 2 if self.twist < -slack / 2 else 0.0
        s = k * x + c * (self.disc - wheel) if x else 0.0
        s = max(s, 0.0) if x > 0 else min(s, 0.0)
        if self.locked:
            slip = nm - (nm - s) * car.inertia / (car.inertia + self.line.disc)          # what the clutch has to carry
            if abs(slip) > self.clutch_nm:
                self.locked = False
        if self.locked:
            self.omega += (nm - s) / (car.inertia + self.line.disc) * dt
            self.disc = self.omega
        else:
            sign = 1 if self.omega > self.disc else -1
            o = self.omega + (nm - sign * self.clutch_nm) / car.inertia * dt
            d = self.disc + (sign * self.clutch_nm - s) / self.line.disc * dt
            if (o - d) * sign <= 0 and self.clutch_nm > 0:
                self.locked, o = True, (o * car.inertia + d * self.line.disc) / (car.inertia + self.line.disc)
                d = o
            self.omega, self.disc = o, d
        self.twist += (self.disc - wheel) * dt
        resist = (car.road_n if self.kmh > .1 else 0.0) + self.brake_n
        self.shaft_nm, self.accel = s, s / r / car.mass
        self.kmh = max(0.0, self.kmh + (s / r - resist) / car.mass * .0036)
        self.omega = max(self.omega, 0.0)
        self.rpm = self.omega / W

    def _car_inputs(self):
        super()._car_inputs()
        c, on = self.c, self.gear > 0 and self.locked
        c.b[0xCBC2] = c.b[0xCBC3] = self.gear if on else 0        # copies made by 0d410c, which is not run


class GearLoop(DriveLoop):
    """DriveLoop in which the ECU works out by itself whether a gear is engaged (`0d410c`, `0b505e`), from speed, revs and the clutch switch.

    DriveLoop simply tells it "no gear" while the clutch slips. The real one mostly ignores the clutch pedal: it sees no gear below 2 km/h, and
    after a change of the rpm/speed ratio. Against the flag recorded on four drives it agrees in 96 to 99 % of all samples, with the clutch pressed
    in 82 to 91 % (`ecu/simtec75/custom/v6_study/gearseen.py`). Give it some seconds of `follow` or call `engaged(...)`: at idle speed in gear with
    the foot off the flag is not set again until the pedal is pressed.
    """
    switch = None                   # clutch switch as recorded (it trips near the top of the pedal); None: whenever the clutch slips

    def __init__(self, *a, **k):
        super().__init__(*a, **{"tasks10": MS10[:2] + (0x2B,) + MS10[2:], **k})

    def engaged(self, gear, rpm, kmh):
        """Start with the gear already recognised (and the filtered rpm/speed ratio where it belongs, or it is lost again at once)."""
        c = self.c
        c["E690"] = c["E692"] = min(65535, round(rpm * 256 / max(round(kmh), 1)))
        c.b[0xC7F4] = gear
        c.b[0xCBC5] = c.b[0xCBC2] = c.b[0xCBC3] = gear
        c.bit("FD40", 13, gear > 0)

    def _car_inputs(self):
        c = self.c
        keep = c.b[0xCBC2], c.b[0xCBC3], c.b[0xCBC5], c.bit("FD40", 13)
        super()._car_inputs()
        c.b[0xCBC2], c.b[0xCBC3], c.b[0xCBC5] = keep[:3]
        c.bit("FD40", 13, keep[3])
        pressed = self.switch if self.switch is not None else self.gear > 0 and not self.locked
        c.bit("FD40", 7, pressed)
        c.bit("FDC4", 5, pressed)
        c.bit("FD36", 7, 1)                                      # speed comes from CAN
        c.b[0xC8B4] = 100                                        # tyre scale
        c["D160"] = round(self.kmh * 0x42B / 100)
