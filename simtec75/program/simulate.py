#!/usr/bin/env python3
"""The changed program against the stock program, on this car's recorded foot movements (tools/simtec_emu, tools/calsim).

    python3 ecu/simtec75/program/simulate.py steps                    # steps in wanted torque at fixed revs, on engines that differ from the ECU's model
    python3 ecu/simtec75/program/simulate.py drives                   # recorded tip-ins, lift-offs, blips; Level-2 load check and fuelling error alongside
    python3 ecu/simtec75/program/simulate.py starts                   # first-gear clutch starts
    python3 ecu/simtec75/program/simulate.py drives --every 4 --set al_up=96,96,80,64,32,16,0,0

The versions: v4 and v5 on the stock program, v5 on the changed one, and `v5 p2`, which also has the longer tip-in ramps. Torque is the charge really in the cylinders, not the ECU's estimate.
"""
import argparse
import copy
import statistics as st
import tempfile
from multiprocessing import Pool
from pathlib import Path
from unittest.mock import patch

import build
from tools.calsim import cases, engine, scenarios
from tools.drivelog.airpath import AirPath
from tools.simtec_emu import replay
from tools.simtec_emu.airloop import AirLoop, Plant

PLANTS = {
    "as the ECU's model": Plant(stop=0, learnt=0), "this car (plate offset)": Plant(), "30% slower intake": Plant(stop=0, learnt=0, volume=1.3),
    "30% faster intake": Plant(stop=0, learnt=0, volume=0.7), "slow throttle motor": Plant(stop=0, learnt=0, motor_dead_ms=12, motor_tau_ms=45),
    "15% less throttle area": Plant(stop=0, learnt=0, area=0.85), "15% more throttle area": Plant(stop=0, learnt=0, area=1.15),
    "breathes 10% worse": Plant(stop=0, learnt=0, breathing=0.9),
}
MODEL = AirPath()
TMP = tempfile.TemporaryDirectory(prefix="simtec_prog_")
L2_INIT, L2_LOAD = 0xA517E, 0xA51E8


class Checked(AirLoop):
    """Runs the real Level-2 load check every 40 ms and compares the charge used for fuelling with what the cylinder gets."""
    last = None

    def __init__(self, *a, **kw):
        self.charges, self.guesses, self.margin, self.count, self.ready = [], [], [], 0, False
        super().__init__(*a, **kw)
        self.c.call(L2_INIT)
        self.c.bit("FD5C", 6, 1)
        self.c["E494"], self.c["E496"] = 100, 900
        self.charges, self.guesses, self.ready = [], [], True
        Checked.last = self

    def step(self, rpm, nm=None, charge=None, idle=False):
        super().step(rpm, nm, charge, idle)
        c = self.c
        if self.ready and self.ms % 40 == 0:
            adc = round(self.plate * 1024 / 14349)
            c["F9C0"], c["F9BE"] = 100 + adc, 900 - adc
            c.b[0xC1E6], c.b[0xC1E9] = c.b[0xCADA], ~c.b[0xCADA] & 255
            c.call(L2_LOAD)
            if c.b[0xCADA] > c.b[0x73A30]:
                self.margin.append(c.b[0xD6DF] - max(0, c.b[0xCC71] - c.b[0x7E8E0]))
            self.count = max(self.count, c.b[0xC1C4])

    def segment(self):
        self.charges.append(self.true_charge)
        self.guesses.append(self.c["D6DE"])

    def fuel_error(self, segments=2):
        """Most lean and most rich moment, %: charge used for the fuel against the charge drawn in one revolution later."""
        e = [100 * (g / t - 1) for g, t in zip(self.guesses, self.charges[segments:]) if t > 1500]
        return (min(e), max(e)) if e else (0, 0)


def equip(values, ramps):
    """Versions to compare: name -> (calibration, program). Calibrations are written to a temporary folder, because calsim loads them by path."""
    img, _ = build.program()
    v5, out = engine.image_path("v5").read_bytes(), {"v4": ("v4", None), "v5": ("v5", None)}
    for name, r in (("v5+air lead", 1.0), (f"v5 {build.VERSION}", ramps)):
        f = Path(TMP.name) / f"{name}.dr"
        f.write_bytes(build.calibration(v5, values, ramps=r))
        out[name] = str(f), img
    return out


def rise(y, a, b, share):
    return next((10 * (i + 1) for i, v in enumerate(y) if (v - a) * (b - a) > share * (b - a) ** 2), None)


def _step(job):
    name, rpm, a, b, img, cal = job
    x = AirLoop(rpm, a, program=img, calibration=engine.load(cal).data, plant=PLANTS[name], model=MODEL)
    y0, y = x.true_nm, []
    for _ in range(150):
        x.step(rpm, b)
        y.append(x.true_nm)
    end = st.mean(y[-20:])
    return name, rpm, a, b, rise(y, y0, end, .632), rise(y, y0, end, .9), (max(y) - end if b > a else end - min(y)), end


def steps(versions):
    jobs = [(n, r, a, b, i, c) for n in PLANTS for r in (800, 1200, 1600, 2000, 3000, 4500) for a, b in ((22, 60), (22, 34), (60, 25)) for c, i in (versions["v5"], versions["v5+air lead"])]
    with Pool() as p:
        res = p.map(_step, jobs, 4)
    print(f"{'engine':<26}{'rpm':>5} {'Nm':>9} | {'63 %, ms':>13} | {'90 %, ms':>13} | overshoot, Nm")
    for s, n in zip(res[::2], res[1::2]):
        print(f"{s[0]:<26}{s[1]:5} {s[2]:4}→{s[3]:<4} | {s[4] or 0:5} →{n[4] or 0:5} | {s[5] or 0:5} →{n[5] or 0:5} | {s[6]:5.1f} →{n[6]:5.1f}")


def play(case, name, img, plant):
    cal = engine.load(name)
    own = engine.load(case.version)
    req = [cal.request(r.rpm, cal.pedal_from(own, r.pedal), r.floor, r.loss, r.cap) for r in case.rows]
    smooth = engine.ramp(cal, case.rows, req, case.gear)
    true, _, pos = replay.air(case.rows, smooth, loop=Checked, program=img, calibration=cal.data, plant=plant)
    return smooth, replay.flywheel(cal, case.rows, smooth, true, case.cut_s), pos, Checked.last


def _drive(job):
    case, configs, plant = job
    out = []
    for name, img in configs:
        smooth, y, pos, loop = play(case, name, img, plant)
        m = scenarios.MEASURE[case.kind](case, y)
        up = [q for q in smooth[case.i0:]]
        half = (smooth[case.i0] + max(up)) / 2
        r, t = (next((i for i in range(case.i0, len(v)) if v[i] > half), None) for v in (smooth, y))
        m["behind"] = None if case.kind != "tipin" or None in (r, t) or max(up) - smooth[case.i0] < 12 else 10 * (t - r)
        m["over"] = max(a - max(smooth[max(0, i - 25):i + 1]) for i, a in enumerate(y) if i >= case.i0 and not case.rows[i].idle)
        m["lean"], m["rich"] = loop.fuel_error()
        m["l2_margin"], m["l2_count"], m["plate"] = min(loop.margin, default=99), loop.count, max(pos)
        out.append(m)
    return case.kind, list(scenarios.groups(case)), out


def show(title, rows, keys, configs):
    if not rows:
        return
    print(f"\n{title} ({len(rows)})")
    for k, text, fmt, how in keys:
        cols = []
        for i in range(len(configs)):
            v = [r[i][k] for r in rows if r[i][k] is not None]
            cols.append(fmt.format(how(v)) if v else "-")
        print(f"  {text:<58}" + "".join(f"{c:>13}" for c in cols))


def drives(versions, every, plant, kind=None):
    configs = list(versions.values())
    todo = [cases.add_floors(c) for c in [c for c in cases.moves(cases.raw()) if kind in (None, c.kind)][::every]]
    with Pool() as p:
        res = p.map(_drive, [(c, configs, plant) for c in todo], 2)
    p90, p10 = (lambda v: sorted(v)[int(.9 * (len(v) - 1))]), (lambda v: sorted(v)[int(.1 * (len(v) - 1))])
    print(" " * 60 + "".join(f"{c:>13}" for c in versions))
    tip = [("behind", "torque behind the smoothed request, ms", "{:.0f}", st.median), ("pull_ms", "until the engine pulls, ms", "{:.0f}", st.median)]
    safe = [("over", "most torque above the smoothed request, Nm, 90%", "{:.1f}", p90), ("lean", "leanest moment, 10%", "{:.0f}%", p10), ("rich", "richest moment, 90%", "{:.0f}%", p90),
            ("l2_margin", "Level-2 load check, smallest margin (fault below 0)", "{:.0f}", min), ("l2_count", "Level-2 load check, highest count (fault at 12)", "{:.0f}", max)]
    for g, text in scenarios.GROUPS.items():
        show("Tip-in: " + text, [r for k, gs, r in res if k == "tipin" and g in gs], tip, configs)
    show("All tip-ins", [r for k, _, r in res if k == "tipin"], tip + safe, configs)
    show("Downshift blips", [r for k, _, r in res if k == "blip"], [("pull_ms", "until the engine pulls, ms", "{:.0f}", st.median), ("revs", "revs the torque can add", "{:.0f}", st.median)] + safe, configs)
    show("Lift-offs", [r for k, _, r in res if k == "liftoff"], [("drop", "biggest 50 ms fall, Nm", "{:.1f}", st.median)] + safe, configs)


class AirAdapter:
    """calsim's clutch-start engine on the emulated air path (net torque in, net torque in the cylinders out)."""

    def __init__(self, want, rpm, cal_bytes, img, plant):
        self.idle = want <= 0 and rpm < 1100          # foot still off: idle control holds its air reserve
        self.loop = AirLoop(rpm, self.base(want, rpm), idle=self.idle, program=img, calibration=cal_bytes, plant=plant, model=MODEL, settle=1.5)

    def base(self, want, rpm):
        return max(engine.interp(*(replay.IDLE if self.idle else replay.LEAST), rpm), want + engine.interp(engine.START_RPM, engine.START_LOSS, rpm))

    def step(self, want, rpm):
        self.loop.step(max(rpm, 450), self.base(want, rpm), idle=self.idle)
        return self.loop.true_nm - engine.interp(engine.START_RPM, engine.START_LOSS, rpm)


def start_engine(img, plant, ahead=0.0):
    """ClutchEngine on the emulated air; ahead: seconds the anti-stall floor looks ahead while revs fall (an idea that was dropped)."""
    class Engine(engine.ClutchEngine):
        def __init__(self, cal, rpm, pedal_pct, w, actual=None):
            super().__init__(cal, rpm, pedal_pct, w, actual)
            self.air, self.revs = AirAdapter(self.q + self._reserve(rpm, pedal_pct, w), rpm, cal.data, img, plant), [rpm] * 5

        def step(self, rpm, pedal_pct, w):
            self.revs, self.air.idle = [*self.revs[1:], rpm], pedal_pct <= 0
            fall = min(0.0, (self.revs[-1] - self.revs[0]) / 0.04)
            cal, real = self.cal, self.cal.support
            if ahead and rpm < 1300 and pedal_pct > 0:
                self.cal = copy.copy(cal)
                self.cal.support = lambda r: real(max(500, r + ahead * fall))
            try:
                return super().step(rpm, pedal_pct, w)
            finally:
                self.cal = cal
    return Engine


def _start(job):
    foot, kmh, arrived, name, img, ahead, plant = job
    cal = engine.load(name)
    with patch.object(engine, "ClutchEngine", start_engine(img, plant, ahead)):
        return min(engine.clutch_start(cal, kmh, arrived=arrived, **scenarios.FOOT[foot]))


def _start_check(job):
    x, version, emulated = job
    cal = engine.load(version)
    if not emulated:
        return scenarios.validate_start(x, cal)
    with patch.object(engine, "ClutchEngine", start_engine(None, Plant())):
        return scenarios.validate_start(x, cal)


def starts(versions, plant):
    data = [(x, d["version"]) for d in cases.raw() for x in d["starts"]]
    with Pool() as p:
        for emulated in (False, True):
            r = p.map(_start_check, [(x, v, emulated) for x, v in data], 4)
            print(f"recorded starts ({len(r)}), {'emulated air' if emulated else 'calsim fitted air'}: drop in revs off by median {st.median(abs(a - b) for a, b in r):.0f} rpm, bias {st.median(b - a for a, b in r):+.0f}")
        configs = {n: (*v, 0) for n, v in versions.items()} | {"+ look 0.2 s": (*versions[f"v5 {build.VERSION}"], .2)}
        jobs = [(f, v, a, *c, plant) for f in scenarios.FOOT for v, a in ((0, "stopped"), (3, "rolling"), (6, "rolling")) for c in configs.values()]
        res = iter(p.map(_start, jobs, 2))
    print("\nlowest rpm in a first-gear start" + " " * 18 + "".join(f"{c:>14}" for c in configs))
    for f in scenarios.FOOT:
        for v, a in ((0, "standing"), (3, "rolling 3 km/h"), (6, "rolling 6 km/h")):
            print(f"  {scenarios.FEET[f] + ', ' + a:<48}" + "".join(f"{next(res):14.0f}" for _ in configs))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("what", choices=("steps", "drives", "starts"))
    p.add_argument("--set", action="append", default=[], help="item=value[,value...]")
    p.add_argument("--every", type=int, default=1)
    p.add_argument("--ramps", type=float, default=build.RAMPS, help="factor on the Normal tip-in ramps of 'v5 p2'")
    p.add_argument("--kind", help="only tipin, liftoff or blip")
    p.add_argument("--plant", default="this car (plate offset)", choices=PLANTS)
    a = p.parse_args()
    values = {}
    for s in a.set:
        k, v = s.split("=")
        v = [int(x) for x in v.split(",")]
        values[k] = v if isinstance(build.VALUES[k], list) else v[0]
    versions = equip(values, a.ramps)
    if a.what == "steps":
        steps(versions)
    elif a.what == "starts":
        starts(versions, PLANTS[a.plant])
    else:
        drives(versions, a.every, PLANTS[a.plant], a.kind)


if __name__ == "__main__":
    main()
