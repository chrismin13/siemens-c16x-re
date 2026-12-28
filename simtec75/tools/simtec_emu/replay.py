"""Recorded foot movements through the emulated throttle and air path, against the plate and torque the car reported.

    python3 -m tools.simtec_emu.replay                       # stock program: how well does the loop describe this car?
    python3 -m tools.simtec_emu.replay --session _v3 --kind liftoff

Each movement starts with the MAP correction reset, which overstates the effect of Plant.stop (ecu/simtec75/custom/v6_study/README.md).
The torque request is the calibration's smoothed request (tools/drivelog/powertrain.Ramp), so this only tests the air part. The whole torque path
against the recordings: `python3 -m tools.calsim validate`.
"""
import argparse
import statistics as st
from functools import lru_cache

from tools.calsim import cases, engine
from tools.drivelog import session
from tools.drivelog.airpath import AirPath
from tools.drivelog.signals import Signals
from tools.simtec_emu.airloop import AirLoop, Plant

# Base torque the air never goes below, by rpm: minimum charge while driving or coasting, and idle control's air with its spark reserve.
# Medians of E518/E55C with the foot off, v3 drives of 2026-12-21.
LEAST = [1200, 1500, 1800, 2100, 2400, 2700], [18.0, 19.0, 19.3, 20.0, 24.0, 25.5]
IDLE = [900, 1200, 1500], [31.2, 25.8, 23.1]
MODEL = AirPath()
# Fuel cut and return, fitted to the drives. AirLoop has no injection (EngineLoop and CutLoop do)
CUT_ENTRY = 0.4               # s: in gear, from there to full engine braking as the cylinders are cut one after another
CUT_ENTRY_NEUTRAL = 0.07      # s: clutch down (blip tail), fuel cuts at once
CUT_EXIT = 0.06, 0.06         # s: after a cut, until the first cylinder fires again, and from there until all do


@lru_cache(maxsize=2)
def log(name):
    return Signals.load(session.DRIVES / name / "ecu.log")


def plate(case):
    s = log(case.session)
    t0 = case.t - case.i0 * engine.DT
    return [s.at("throttle_pct", t0 + i * engine.DT, 0.1) for i in range(len(case.rows))]


def wanted(rows, net):
    """Base torque asked from the air for a smoothed net request."""
    return [max(engine.interp(*(IDLE if r.idle else LEAST), r.rpm), q + r.loss) for q, r in zip(net, rows)]


def air(rows, net, loop=AirLoop, **kw):
    """Net torque the air allows: in the cylinders, as the ECU sees it, and the plate in %."""
    want = wanted(rows, net)
    a = loop(rows[0].rpm, want[0], model=MODEL, settle=1.5, idle=bool(rows[0].idle), **kw)
    out = []
    for r, w in zip(rows, want):
        a.step(max(500, r.rpm), w, idle=bool(r.idle))
        out.append((a.true_nm - r.loss, a.ecu_nm - r.loss, a.plate_pct))
    return list(zip(*out))


def flywheel(cal, rows, smoothed, allowed, cut_before=0.0, cut_entry=CUT_ENTRY):
    """Torque at the flywheel: the air (allowed) follows late, spark takes the surplus away as far as it has been handed the request (0d1ed4)."""
    lead = next((i for i, x in enumerate(rows) if not x.cut), 0) * engine.DT      # part of the cut that lies inside rows
    blend = max(0.0, 1 - max(0.0, cut_before - lead) * 100 * cal.dn_reserve / 65535)
    out, entry, since, low = [], None, None, 0.0
    for x, q, a in zip(rows, smoothed, allowed):
        if x.idle or x.cut:
            blend = max(0.0, blend - (cal.dn_idle if x.idle else cal.dn_reserve) / 65535)
        else:
            blend = min(1.0, blend + cal.up / 65535)
        if x.cut:
            entry = (out[-1] if out and entry is None else entry) if out else q
            step = max(0.0, entry - q) * engine.DT / cut_entry
            out.append(min(out[-1], max(q, out[-1] - step)) if out else q)       # without fuel it only falls, whatever is asked for
            since, low = 0.0, out[-1]
        else:
            entry = None
            y = q + (a - q) * blend if a > q else a
            if since is not None and y > low:                                   # firing again after a cut
                since += engine.DT
                y = low + (y - low) * max(0.0, min(1.0, (since - CUT_EXIT[0]) / CUT_EXIT[1]))
            out.append(y)
    return out


def pull(y, i0, level=0.0):
    return next((i - i0 for i in range(i0, len(y)) if y[i] > level), None)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--session", nargs="*")
    p.add_argument("--kind", default="tipin")
    p.add_argument("--dead", type=int, default=Plant.motor_dead_ms)
    p.add_argument("--tau", type=float, default=Plant.motor_tau_ms)
    p.add_argument("--volume", type=float, default=1.0)
    p.add_argument("--stop", type=float, default=Plant.stop)
    a = p.parse_args()
    plant = Plant(motor_dead_ms=a.dead, motor_tau_ms=a.tau, volume=a.volume, stop=a.stop)
    e_plate, e_loop, late, n = [], [], [], 0
    for c in cases.moves(cases.raw(a.session)):
        if c.kind != a.kind:
            continue
        cal = engine.load(c.version)
        smooth = engine.ramp(cal, c.rows, [r.req for r in c.rows], c.gear)
        (true, seen, pos), rec = air(c.rows, smooth, calibration=cal.data, plant=plant), plate(c)
        use = [i for i in range(c.i0, len(c.rows)) if not c.rows[i].cut and not c.rows[i].idle and rec[i] is not None]
        if len(use) < 60:
            continue
        n += 1
        e_plate.append((sum((pos[i] - rec[i]) ** 2 for i in use) / len(use)) ** .5)
        y = flywheel(cal, c.rows, smooth, seen, c.cut_s)
        act = [r.act for r in c.rows]
        e_loop.append((sum((y[i] - act[i]) ** 2 for i in use) / len(use)) ** .5)
        lv = max(act[c.i0:]) * .6
        if a.kind == "tipin" and lv > 10:
            k, q = pull(act, c.i0, lv), pull(y, c.i0, lv)
            if None not in (k, q):
                late.append(10 * (q - k))
    q = lambda v: f"median {st.median(v):.1f}, 90% {sorted(v)[int(.9 * (len(v) - 1))]:.1f}" if v else "-"
    print(f"{n} {a.kind}s\nplate, % open       {q(e_plate)}\ntorque, Nm          {q(e_loop)}")
    if late:
        print(f"ms late at 60% of the peak: median {st.median(late):+.0f}, spread {st.pstdev(late):.0f}")


if __name__ == "__main__":
    main()
