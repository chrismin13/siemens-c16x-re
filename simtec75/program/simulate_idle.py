#!/usr/bin/env python3
"""Idle, light pedal, stall and fan-start tests: the whole firmware torque path driving a simulated engine and car (tools/simtec_emu/engineloop).

    python3 ecu/simtec75/program/simulate_idle.py light               # lowest revs with a foot barely on the gas, v5 against the changed program
    python3 ecu/simtec75/program/simulate_idle.py stress              # Level-2 checks while the clutch is dumped with the brakes on
    python3 ecu/simtec75/program/simulate_idle.py fan                 # radiator fan start at idle and at 1 % pedal
    python3 ecu/simtec75/program/simulate_idle.py light --set ls_kp=80 --set ls_imax=800

Judge differences between versions, not single numbers: friction, load steps and the fan's current are assumptions, the control is the real code.
"""
import argparse
import math
from multiprocessing import Pool

import build
from simtec_emu.engineloop import KMH_PER_KRPM, W, Car, EngineLoop

CARS = {"as modelled": Car(), "LPG, -8 % torque": Car(burn=.92), "+6 Nm drag": Car(drag_nm=6), "-6 Nm drag": Car(drag_nm=-6)}
STRESS_CARS = {"as modelled": Car(), "LPG, +6 Nm drag": Car(drag_nm=6, burn=.92), "-6 Nm drag": Car(drag_nm=-6), "coolant 20 C": Car()}
LEAST_LIMIT = 1600             # 0x73A88, how far the least torque may be over Level 2's own estimate, 1/32 Nm
FAN = ((5, 4), (3.9, 2))       # torque a fan costs, and the extra while it spins up (0.3 s): the first reproduces the car's recorded 35-65 rpm dip


class Watched(EngineLoop):
    """Keeps the closest approach to a Level-2 fault."""
    excess, count, margin = -9999, 0, 99

    def step(self, *a, **k):
        super().step(*a, **k)
        c = self.c
        if self.tick > 1000:                               # the settling at the start does not count
            self.excess = max(self.excess, c.s["E5DA"] if c.b[0xCAD2] else c.s["E5D6"] - c.s["E5BE"])
            self.count = max(self.count, *self.level2().values())
            if c.b[0xC1FB] < 128:
                self.margin = min(self.margin, c.b[0xC1FC] - c.b[0xC1FB])


def run(e, n, pedal):
    out = []
    for _ in range(n):
        e.step(pedal)
        out.append(e.rpm)
    return out


def after_revs(e, pedal, load=0):
    """Neutral, revved to 3500, then the foot falls to a bare touch."""
    e.extra_nm = load
    for _ in range(400):
        e.step(25 if e.rpm < 3500 else 3)
    run(e, 20, 0)
    r = run(e, 900, pedal)
    return r[next((i for i, x in enumerate(r) if x < 1000), 0):]


def load_step(e, pedal, nm):
    """A load the ECU does not know (steering pump, lights) while the foot is held."""
    run(e, 500, pedal)
    out = []
    for i in range(500):
        e.extra_nm = nm * min(1, i / 20)
        out += run(e, 1, pedal)
    return out


def creep(e, pedal, gear, clutch):
    """Pulling away: the clutch comes up to `clutch` Nm within a second, stays, then closes."""
    run(e, 100, pedal)
    e.gear, out = gear, []
    for i in range(600):
        t = i / 100
        e.clutch_nm = min(clutch, clutch * t) if t < 2.5 else clutch + (t - 2.5) * 60
        out += run(e, 1, pedal)
    return out


def roll(e, pedal, gear, kmh):
    """Rolling in gear below the idle speed with the clutch closed."""
    e.gear, e.kmh, e.clutch_nm, e.locked = gear, kmh, 200, True
    e.omega = kmh / 3.6 / (KMH_PER_KRPM[gear - 1] / 3.6 / (1000 * W))
    e.rpm = e.omega / W
    return run(e, 800, pedal)


def dump(e, pedal, gear, clutch):
    """The clutch is let in against the brakes for 1.5 s, twice."""
    run(e, 200, pedal)
    e.gear, e.brake_n, out = gear, 8000, []
    for i in range(600):
        e.clutch_nm = clutch * min(1, i / 30) if i // 150 % 2 == 0 else 0
        if not e.clutch_nm:
            e.locked = False
        out += run(e, 1, pedal)
    return out


def tapping(e):
    return [x for i in range(25) for x in run(e, 60, (0, 2, 0, 6, 1, 0, 3, 30, 1, 0)[i % 10])]


LIGHT = {
    "neutral, foot off, +12 Nm load": lambda e: load_step(e, 0, 12), "neutral, 1 %, +12 Nm load": lambda e: load_step(e, 1, 12),
    "neutral, 3 %, +15 Nm load": lambda e: load_step(e, 3, 15), "after revs, 1 %": lambda e: after_revs(e, 1), "after revs, 2 %": lambda e: after_revs(e, 2),
    "1st gear, 2 %, clutch 15 Nm": lambda e: creep(e, 2, 1, 15), "1st gear, 4 %, clutch 25 Nm": lambda e: creep(e, 4, 1, 25), "1st gear, 8 %, clutch 40 Nm": lambda e: creep(e, 8, 1, 40),
    "rolling 5 km/h in 1st, 2 %": lambda e: roll(e, 2, 1, 5), "rolling 9 km/h in 2nd, 2 %": lambda e: roll(e, 2, 2, 9), "rolling 11 km/h in 2nd, 5 %": lambda e: roll(e, 5, 2, 11),
}
STRESS = {
    "1st, 2 %, clutch 40 Nm": lambda e: dump(e, 2, 1, 40), "1st, 2 %, clutch 60 Nm": lambda e: dump(e, 2, 1, 60), "2nd, 5 %, clutch 60 Nm": lambda e: dump(e, 5, 2, 60),
    "1st, 1 %, clutch 30 Nm": lambda e: dump(e, 1, 1, 30), "tapping the pedal": tapping, "neutral, 1 %, +25 Nm load": lambda e: load_step(e, 1, 25),
    "after revs, 1 %, +20 Nm": lambda e: after_revs(e, 1, 20), "1st gear, 8 %, clutch 40 Nm": LIGHT["1st gear, 8 %, clutch 40 Nm"], "rolling 9 km/h in 2nd, 2 %": LIGHT["rolling 9 km/h in 2nd, 2 %"],
}


def fan(e, pedal, load):
    """Coolant to 102 C, later back to 90 C. The load follows the relay outputs. Returns revs before, lowest after the request, highest after switching off."""
    c, on, log = e.c, {}, []
    for i in range(900):
        if i in (100, 500):
            c.b[0xCB55] = round(((102 if i == 100 else 90) + 48) / .75)
            c["E46E"] = c.b[0xCB55] * 4
        n = c.bit(0xFDCC, 11) + c.bit(0xFDD2, 6) + c.bit(0xFDCC, 13)
        for k in range(1, 4):
            if n >= k:
                on.setdefault(k, i)
            else:
                on.pop(k, None)
        e.extra_nm = sum(load[0] + load[1] * math.exp(-(i - t) / 30) for t in on.values())
        e.step(pedal)
        log.append((e.rpm, n, c.b[0xC805]))
    r = [x[0] for x in log]
    asked, relay = (next(i for i, x in enumerate(log) if x[k]) for k in (2, 1))
    off = next(i for i in range(relay, 900) if not log[i][1])
    return r[asked - 1], min(r[asked:asked + 250]), max(r[off:off + 200]), 10 * (relay - asked)


def _job(job):
    what, name, car, cal, img = job
    if what == "fan":
        pedal, load = name
        e = Watched(img, cal, settle=14)
        before, low, high, ms = fan(e, pedal, load)
        return f"{before:.0f} → {low:.0f}, off {high:.0f}, relay +{ms} ms{' FAULT ' + ','.join(e.faults()) if e.faults() else ''}"
    cold = "20 C" in car
    e = Watched(img, cal, car=(CARS if what == "light" else STRESS_CARS)[car], settle=10.01, coolant_c=20 if cold else 90)
    r = (LIGHT if what == "light" else STRESS)[name](e)
    bad = " FAULT " + ",".join(e.faults()) if e.faults() else ""
    return f"{min(r):.0f}, ends {r[-1]:.0f}{bad}" if what == "light" else f"{min(r):.0f} rpm, over {e.excess}/{LEAST_LIMIT}, count {e.count}, margin {e.margin}{bad}"


def versions(values=None, base="v12"):
    img, _ = build.program()
    src = (build.SIMTEC / f"custom/out/SA58300A_custom_{base}.dr").read_bytes()
    return {base: (src, None), f"{base} {build.VERSION}": (build.calibration(src, values, ramps=build.RAMPS), img)}


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("what", choices=("light", "stress", "fan"))
    p.add_argument("--base", default="v12", help="base calibration name (default v12)")
    p.add_argument("--set", action="append", default=[], help="item=value")
    a = p.parse_args()
    v = versions({k: int(x) for k, x in (s.split("=") for s in a.set)}, base=a.base)
    rows = ([(n, c) for n in LIGHT for c in CARS] if a.what == "light" else [(n, c) for n in STRESS for c in STRESS_CARS] if a.what == "stress"
            else [((ped, load), "as modelled") for load in FAN for ped in (0, 1)])
    with Pool() as pool:
        res = iter(pool.map(_job, [(a.what, n, c, *x) for n, c in rows for x in v.values()], 1))
    print({"light": "lowest and final rpm", "stress": "lowest rpm, least torque over Level 2's estimate, highest fault counter (fault at 12), smallest torque margin",
           "fan": "rpm before → lowest, highest after switching off"}[a.what])
    width = 30 if a.what == "light" else 52
    print(" " * 52 + "".join(f"{x:{width}}" for x in v))
    for n, c in rows:
        n = n if isinstance(n, str) else f"{n[0]} % pedal, fan {n[1][0]} + {n[1][1]} Nm"
        print(f"{n:<33}{c:<19}" + "".join(f"{next(res):{width}}" for _ in v))


if __name__ == "__main__":
    main()
