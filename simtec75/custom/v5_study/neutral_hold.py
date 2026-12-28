#!/usr/bin/env python3
"""Pedal held still in neutral: where do the revs settle, and do they settle at all? The real firmware with a simulated engine.

    python3 ecu/simtec75/custom/v5_study/neutral_hold.py stock v4 v5                 # versions, .dr files, or v5+709F0=-25
    python3 ecu/simtec75/custom/v5_study/neutral_hold.py v4 v5 --kmh 40              # rolling in neutral: no reserve above 13 km/h
    python3 ecu/simtec75/custom/v5_study/neutral_hold.py v5 v5+FLAT=6 --harsh        # FLAT=n: n Nm of reserve below 36 Nm requested, the same from 1216 to 2016 rpm

Each pedal is tried twice: coming down from higher revs and coming up from idle. Two different answers mean the revs can drop from one to the
other with the foot still (v4 parked, 2026-12-23 19:29). A wide range within one answer means they swing by themselves (v5 parked, 20:30).
Trust the second one only: the engine used here (LIVELY) shows no two speeds on v4 either. For the first use `python3 -m tools.calsim hold`.
Pedal percentages count to the kick-down voltage, not to the calibration's end point: the car would show 13 % more on v1 and later, 24 % more on stock.
"""
import argparse
import sys
from multiprocessing import Pool
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parents[4]), str(Path(__file__).parent)]
from clutch_cut import image                                                           # noqa: E402
from tools.simtec_emu.engineloop import HARSH, LIVELY, Car, EngineLoop                 # noqa: E402

PEDALS = {"stock": (6, 8, 10, 11, 12, 13, 14)}
DEFAULT = (1.6, 2.4, 3, 3.6, 4.3, 4.7, 5.5, 6.7, 7.5, 8.5, 9.5)
SWING = 150                  # rpm in the last 10 s, clearly visible on the rev counter


def cal(name):
    base, _, edits = name.partition("+")
    keep, flat = [], None
    for e in filter(None, edits.split(",")):
        flat, keep = (float(e[5:]), keep) if e.startswith("FLAT=") else (flat, keep + [e])
    if flat is not None:
        w = 0x8000 + round(flat * 32)
        keep += [f"{a + 2 * p + i:X}={w >> 8 * i & 255}" for a in (0x7DC12, 0x7DC22, 0x7DC32) for p in (0, 1) for i in (0, 1)]
    return image(base + "+" + ",".join(keep))


def settle(name, fuel, pedal, above, kmh=0.0, engine=LIVELY):
    e = EngineLoop(calibration=cal(name), car=Car(cam=fuel, **engine))
    if above:
        for _ in range(500):
            e.step(16)
            if e.rpm > 900 + 150 * pedal:
                break
    worst, tail = 0, []
    for i in range(2500):
        e.kmh = kmh
        e.step(pedal)
        worst = max(worst, *e.level2().values())
        if i >= 1500:
            tail.append(e.rpm)
        if e.rpm > 3600:
            return None, worst, e.faults()
    return (round(min(tail)), round(max(tail))), worst, e.faults()


def job(a):
    return a, settle(*a)


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*", default=["stock", "v4", "v5"])
    ap.add_argument("--kmh", type=float, default=0.0)
    ap.add_argument("--harsh", action="store_true", help="an engine that reacts still more strongly and later than fitted")
    ap.add_argument("--pedals", type=lambda s: tuple(map(float, s.split(","))))
    o = ap.parse_args()
    ped = lambda n: o.pedals or PEDALS.get(n, DEFAULT)                                 # noqa: E731
    jobs = [(n, f, p, a, o.kmh, HARSH if o.harsh else LIVELY) for n in o.names for f in ("petrol", "LPG") for p in ped(n) for a in (True, False)]
    with Pool() as pool:
        res = {k[:4]: v for k, v in pool.imap_unordered(job, jobs)}
    for n in o.names:
        print(f"\n{n}, {o.kmh:g} km/h: lowest-highest rpm from 15 to 25 s after the pedal stopped moving (~ = swings by {SWING} rpm or more)")
        for f in ("petrol", "LPG"):
            for a in (False, True):
                cells = []
                for p in ped(n):
                    x = res[n, f, p, a][0]
                    cells.append(f"{p:g}%: " + ("runs up" if x is None else f"{x[0]}-{x[1]}" + ("~" if x[1] - x[0] >= SWING else "")))
                print(f"  {f:<7}{'from above' if a else 'from idle':<11}" + "  ".join(cells))
        r = [v for k, v in res.items() if k[0] == n]
        print(f"  widest swing {max(x[0][1] - x[0][0] for x in r if x[0])} rpm; worst Level-2 counter {max(x[1] for x in r)} of 12, "
              f"faults: {sorted({q for x in r for q in x[2]}) or 'none'}")
