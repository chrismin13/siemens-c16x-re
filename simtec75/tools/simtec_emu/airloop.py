"""The real throttle and air-model code of the ECU in a loop with a simulated intake.

Every 10 ms the firmware's own `0d06a0` turns the wanted air charge into a throttle setpoint; every half revolution its own `0c4a38` estimates the
charge from the plate and the MAP sensor. Between them sits an intake that is not firmware: throttle motor, plenum pressure and what the
cylinders really draw, in 1 ms steps, with errors that can be set. So a changed program can be judged on an engine that is not exactly the
one it was built for.

    from tools.simtec_emu.airloop import AirLoop
    a = AirLoop(rpm=1500, nm=25)                   # settles there; program=, calibration=, plant=Plant(volume=1.3)
    for _ in range(100): a.step(1500, 60); print(a.ms, a.plate_pct, a.true_nm, a.ecu_nm)

`step` runs in C (plant.c through native.py); the Python code here is the model and gives the same to the last bit.

Torques are at best spark ("base torque"), without losses. No purge, no VIS or swirl flap movement, fixed camshafts.
"""
from collections import deque
from dataclasses import dataclass
from functools import lru_cache

from tools.drivelog.airpath import AirPath
from tools.drivelog.v2_model import interpolate2
from tools.simtec_emu import native
from tools.simtec_emu.cpu import Cpu

TASK, SEG = 0x0D06A0, 0x0C4A38          # thr_setpoint_task, air_model_seg_task
GAINS, SLOW = 0x0C4C08, 0x0C4CF2        # air_model_10ms_gains, air_path_adapt_1s
DENSITY, INIT = 0x0C5C16, 0x0C493A


@dataclass(frozen=True)
class Plant:
    """What the real engine does differently from the ECU's model (1.0 = the same) and how the throttle motor follows."""
    volume: float = 1.0          # bigger: fills more slowly
    area: float = 1.0            # throttle area, a leaking or dirty throttle
    breathing: float = 1.0       # what the cylinders draw at a given pressure
    motor_dead_ms: int = 6
    motor_tau_ms: float = 25.0
    map_lag_ms: float = 5.0
    stop: float = 310.0          # angle counts: this car's plate stands 2.8 % further open than the area map says, at every load (steady driving)
    learnt: int = -70            # D752, what the ECU has learnt for it at idle


@lru_cache(maxsize=1)
def air_path():
    """The ECU's own air model, read once."""
    return AirPath()


class AirLoop:
    def __init__(self, rpm=1500.0, nm=25.0, program=None, calibration=None, plant=Plant(), iat_c=20, ect_c=90, cams=(190, 120), state=3, model=None,
                 settle=2.5, idle=False):
        c = self.c = Cpu(program, calibration)
        self.m, self.plant, self.state = model or air_path(), plant, state
        c["D74E"] = 0x2E2B                                      # 1013 hPa
        c.b[0xCB4F], c.b[0xCB55] = round((iat_c + 48) / .75), round((ect_c + 48) / .75)
        c["E46E"] = c.b[0xCB55] * 4
        c.b[0xD534], c.b[0xD668] = cams
        c.b[0xCC01] = state
        c["E742"] = 1000                                        # running long enough for the air PI
        c.bit("FD8A", 11, 1)                                    # engine electronics on, throttle control allowed
        c.bit("FD56", 3, 1)                                     # MAP sensor in use
        c.s["D752"] = plant.learnt
        self.ms, self.phase, self.plate, self.sp = 0, 0.0, 700.0, 700
        self.dead = deque([700.0] * (plant.motor_dead_ms + 1))
        self._speed(rpm)
        c.call(INIT)
        slope, offset = self.m.ve(rpm, cams[0], 8)
        self.p = self.map = float(min(11000, self.m.command(round(rpm), self.m.charge(rpm, nm), slope=slope, offset=offset, density=29000, baro=11819).pressure))
        c["D702"] = c["D734"] = c["D736"] = round(self.p)
        c["E4B2"] = c["E4BA"] = 700
        self.hist = deque([0.0] * 8, 8)
        self.true_charge = self.flow_cyl = 0.0
        self.true_nm = self.ecu_nm = 0.0
        for _ in range(round(settle * 100)):
            self.step(rpm, nm, idle=idle)

    def _speed(self, rpm):
        c = self.c
        self.rpm = rpm
        c["E15A"], c.b[0xCADA] = round(rpm), min(255, int(rpm) >> 5)
        c["E15C"] = min(65535, round(7500000 / rpm))
        c.bit("FD3A", 8, 0)
        c.bit("FD3A", 9, 0)

    def step(self, rpm, nm=None, charge=None, idle=False):
        """10 ms: throttle task first, then ten steps of 1 ms of the intake with the segment task wherever a half revolution ends."""
        if native.air(self, rpm, nm, charge, idle):             # the same in C
            return
        c, m = self.c, self.m
        self._speed(rpm)
        c.bit("FDBE", 2, idle)
        c.b[0xCC01] = 2 if idle else self.state
        if self.ms % 1000 == 0:
            c.call(DENSITY)
            c.call(SLOW)
        c.call(GAINS)
        c["E50A"] = m.charge(rpm, nm) if charge is None else round(charge)
        c["D0BC"] = round(self.plate)
        c.call(TASK)
        self.sp = c["E4B2"]
        for _ in range(10):
            self._ms()
        self.true_nm = m.base_nm(rpm, round(self.true_charge))
        self.ecu_nm = m.base_nm(rpm, c["D6DE"])

    def _ms(self):
        c, m, p = self.c, self.m, self.plant
        self.dead.append(float(self.sp))
        self.plate += (self.dead.popleft() - self.plate) / p.motor_tau_ms
        self.map += (self.p - self.map) / p.map_lag_ms
        up = c["E098"] or c["D74E"]
        area = m_area(m, max(0.0, self.plate - p.stop), self.rpm) * p.area * c["D6F4"] / 65536
        ratio = min(65535, max(0, self.p * 65536 / up))
        b, k = m.psi(int(ratio))
        inflow = max(0.0, area * (b - k * ratio / 65536) / 2048 * up / 2048)
        slope, offset = c["E096"], c["E094"]
        self.flow_cyl = max(0.0, (self.p * slope / 2048 - offset) * p.breathing)
        self.p += (inflow - self.flow_cyl) * (c["D74C"] / p.volume) / 16384 * 500 / 16384      # D704 is half the gradient (0c5480 steps by the trapezoidal rule)
        self.p = min(max(self.p, 500.0), up - 1)
        self.phase += self.rpm / 30000
        self.ms += 1
        if self.phase >= 1:
            self.phase -= 1
            self.true_charge = self.flow_cyl * 0xC000 / (self.rpm * 4)
            c["D0BA"] = round(self.plate)
            c["E0DA"] = round(self.map)
            c.call(SEG)
            self.hist.append(self.true_charge)
            self.segment()

    def segment(self):
        """Hook for checks that need every half revolution."""

    @property
    def plate_pct(self):
        return self.plate / 11105 * 100


def m_area(m, plate, rpm):
    """Throttle area map 0x91EA8 without rounding."""
    return interpolate2(*m.area, plate, rpm / 32)
