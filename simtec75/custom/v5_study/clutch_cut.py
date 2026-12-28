#!/usr/bin/env python3
"""Clutch pressed while the overrun fuel cut is active: how far do the revs fall? The real firmware with a simulated engine, injection by injection.

    python3 ecu/simtec75/custom/v5_study/clutch_cut.py                       # v2 v3 v4 v5
    python3 ecu/simtec75/custom/v5_study/clutch_cut.py v5 v5+709F0=-25       # + changes signed bytes in the image, comma separated

Coasts in 3rd with the foot off until the fuel is cut, brakes, presses the clutch at a given speed and watches the lowest rpm. The last block coasts
on in gear, where the return should stay soft. Compare versions, the drag and inertia are assumptions.
"""
import sys
from multiprocessing import Pool
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(ROOT))
from tools.calsim.engine import image_path                                            # noqa: E402
from tools.simtec_emu.engineloop import KMH_PER_KRPM, W, Car, CutLoop                 # noqa: E402

CARS = {"as modelled": Car(), "LPG, -8 % torque": Car(burn=.92), "+6 Nm drag": Car(drag_nm=6), "+10 Nm drag": Car(drag_nm=10),
        "+10 Nm drag, LPG": Car(drag_nm=10, burn=.92), "lighter flywheel, +6 Nm drag": Car(inertia=.16, drag_nm=6)}
CLUTCH = (1650, 1500, 1400, 1300, 1230)
GEAR = 3


def image(name):
    base, _, edits = name.partition("+")
    b = bytearray(image_path(base).read_bytes())
    for e in filter(None, edits.split(",")):
        a, v = e.split("=")
        b[int(a, 16) - 0x70000] = int(v) & 255
    return bytes(b)


def coast(name, car, clutch_rpm, brake=900.0):
    """Lowest rpm after the clutch, seconds from the fuel's return to all cylinders, half turns without fuel after the return, faults."""
    e = CutLoop(calibration=image(name), car=CARS[car], settle=6)
    e.gear, e.locked, e.clutch_nm = GEAR, True, 250.0
    e.rpm = 1900.0
    e.omega, e.kmh = e.rpm * W, e.rpm / 1000 * KMH_PER_KRPM[GEAR - 1]
    for _ in range(150):
        e.step(12)
    cut = back = full = None
    skipped, low, worst, pressed = 0, 9999.0, 0, False
    trace = []
    for i in range(1500):
        if cut and not pressed and clutch_rpm and e.rpm < clutch_rpm:
            pressed, e.clutch_nm, e.locked = True, 0.0, False
        e.brake_n = brake if cut else 0.0
        e.step(0)
        c = e.c
        incut = e.state == 5
        worst = max(worst, *e.level2().values())
        if incut and c["F6E8"] & 0xFF == 0xFF:
            cut = cut or i
        if cut and not incut and back is None:
            back = i
        if back is not None:
            low = min(low, e.rpm)
            if full is None and c["F6E8"] & 0xFF == 0 and c.b[0xCC02] == 0:
                full = i
            if i > back + 250:
                break
        trace.append(e.rpm)
    return round(low) if back else None, None if full is None else (full - back) / 100, worst, e.faults()


def job(a):
    return a, coast(*a)


if __name__ == "__main__":
    names = sys.argv[1:] or ["v2", "v3", "v4", "v5"]
    jobs = [(n, car, r) for car in CARS for r in CLUTCH + (0,) for n in names]
    with Pool() as p:
        res = dict(p.imap_unordered(job, jobs))
    w = max(18, *(len(n) + 2 for n in names))
    for car in CARS:
        print(f"\n{car}: lowest rpm (seconds until all cylinders fire again)")
        print(f"{'clutch pressed at':<20}" + "".join(f"{n:>{w}}" for n in names))
        for r in CLUTCH + (0,):
            print(f"{r or 'not (in gear)':<20}" + "".join(f"{'-' if (x := res[n, car, r])[0] is None else f'{x[0]} ({x[1]})':>{w}}" for n in names))
    print("\nhighest Level-2 counter (a fault at 12):", {n: max(v[2] for k, v in res.items() if k[0] == n) for n in names},
          "faults:", sorted({f for v in res.values() for f in v[3]}) or "none")
