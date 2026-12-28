"""Is the quick simulation still the slow one? Random drives with everything in C against the Python model on the interpreted program, bit by bit.

    python3 -m tools.simtec_emu.check                  # compare (some seconds)
    python3 -m tools.simtec_emu.check --seeds 100      # more of them
    python3 -m tools.simtec_emu.check accept           # after changing the Python model AND plant.c alike: compare, then record both the new
                                                       # fingerprint (native.py) and the new reference results (reference.json)
    python3 -m tools.simtec_emu.check interpreted      # what of a drive still runs in the interpreter (for the roots in translate.py)

A drive is random in everything: loop class, calibration, car, driveline, pedal, gears, clutch, brake, load, Normal and Sport. Compared after every
10 ms: all numbers of the loop, all RAM of the ECU and the number of instructions it has executed.
"""
import argparse
import hashlib
import json
import random
import struct
import sys
from contextlib import contextmanager
from multiprocessing import Pool
from pathlib import Path

from tools.calsim.engine import image_path
from tools.simtec_emu import native
from tools.simtec_emu.airloop import AirLoop, Plant
from tools.simtec_emu.driveloop import DriveLoop, GearLoop, Line, per_rad
from tools.simtec_emu.engineloop import Car, CutLoop, EngineLoop, W

REFERENCE = Path(__file__).with_name("reference.json")
SEEDS = 24


class Hooked(AirLoop):
    """An AirLoop with its own segment()."""
    def __init__(self, *a, **k):
        self.charges = []
        super().__init__(*a, **k)

    def segment(self):
        self.charges.append(self.true_charge)


KINDS = DriveLoop, GearLoop, CutLoop, EngineLoop, AirLoop, Hooked
SKIPPED = {"c", "m", "maps", "car", "line", "plant", "tasks10", "want"}


@contextmanager
def slow(plant=True, program=True):
    """Python model and interpreted program (or only one of the two) for the loops made in here."""
    from tools.simtec_emu import cpu
    before, make = native.enabled, cpu.Cpu.__init__

    def init(self, *a, **k):
        make(self, *a, **k)
        self.machine.interpret = 1
    native._plans.clear()
    native.enabled = before and not plant
    if program:
        cpu.Cpu.__init__ = init
    try:
        yield
    finally:
        native._plans.clear()
        native.enabled, cpu.Cpu.__init__ = before, make


def state(e) -> bytes:
    """Everything the loop knows and the ECU's memory, as bytes."""
    out = []
    for k, v in sorted(e.__dict__.items()):
        if k not in SKIPPED and not callable(v):
            v = v if hasattr(v, "__len__") and not isinstance(v, (str, dict)) else [v]
            out.append(b"".join(struct.pack("<d", x) for x in list(v)[-300:] if isinstance(x, (int, float))))
    ram = memoryview(e.c.b).cast("B")
    return b"".join(out) + struct.pack("<Q", e.c.instructions) + bytes(ram[0xC000:0x10000])


def drive(seed, program=None, length=1.0):
    """Yields the loop after every 10 ms of a random drive."""
    r = random.Random(seed)
    u, cls, sport = r.uniform, KINDS[seed % len(KINDS)], seed % 4 == 3
    cal = image_path(r.choice(("stock", "v4", "v5", "v6"))).read_bytes()
    air = Plant(volume=u(.7, 1.3), area=u(.85, 1.15), breathing=u(.9, 1.1), motor_dead_ms=r.randrange(0, 13), motor_tau_ms=u(20, 45), stop=u(0, 310))
    if issubclass(cls, EngineLoop):
        car = Car(inertia=u(.15, .3), mass=u(1200, 1700), burn=u(.85, 1.05), friction=u(.8, 1.2), drag_nm=u(-5, 8), cam=r.choice(("", "petrol", "LPG")), gain=r.choice((1.0, 1.7, 1.9)),
                  gain_lag_ms=r.choice((0, 5, 37, 150, 200)), air=air)
        k = dict(line=Line(hz=u(2, 4), damping=u(.03, .2), slack=u(0, 1.2)), cams=r.random() < .8) if issubclass(cls, DriveLoop) else {}
        e = cls(program, cal, car=car, settle=u(.3, 1.5) * length, coolant_c=r.choice((90, 90, 20, 60)), iat_c=r.choice((20, 40, -5)), **k)
    else:
        e = cls(u(700, 3000), u(15, 80), program, cal, air, settle=u(.3, 1), idle=r.random() < .3)
    yield e
    for _ in range(round(8 * length)):
        n = r.randrange(20, 100)
        if not isinstance(e, EngineLoop):
            a, b, nm, idle = u(500, 6000), u(500, 6000), u(5, 130), r.random() < .2
            for i in range(n):
                if r.random() < .1:
                    e.step(a + (b - a) * i / n, charge=u(1000, 20000))
                else:
                    e.step(a + (b - a) * i / n, nm, idle=idle)
                yield e
            continue
        mode, ped = r.randrange(6), r.choice((0, 0, u(1, 10), u(10, 40), 100))
        if mode < 2 and isinstance(e, DriveLoop):
            g, a, b = r.randrange(1, 4), u(900, 3500), u(900, 3500)
            for i in range(n):
                e.c.bit("FD32", 14, sport)
                w = a + (b - a) * i / n
                e.follow(w, w * W * per_rad(g) * 3.6, ped, g, down=r.random() < .1)
                yield e
            e.release(g, r.choice((0., 60., 250.)), e.net_nm)
        elif mode == 2:
            e.gear = 0
        elif mode in (3, 4):
            e.gear = r.randrange(1, 6)
            e.clutch_nm, e.kmh, e.locked = r.choice((0., 10., 40., 120., 250.)), u(0, e.gear * 20), r.random() < .3
        else:
            e.brake_n, e.extra_nm = r.choice((0., 900., 6000.)), u(-5, 15)
        if isinstance(e, GearLoop):
            e.switch = r.choice((None, True, False))
        for i in range(n):
            e.c.bit("FD32", 14, sport)
            e.step(ped)
            yield e
            if r.random() < .02:
                e.clutch_nm = u(0, 250)


def digest(seed, **k):
    """Checksums along a drive, one per 25 steps. Errors count as a result."""
    h, out = hashlib.sha256(), []
    try:
        for i, e in enumerate(drive(seed, **k)):
            h.update(state(e))
            if i % 25 == 0:
                out.append(h.hexdigest()[:12])
    except Exception as x:                                                  # noqa: BLE001
        out.append(repr(x))
    return [*out, h.hexdigest()[:12]]


def _both(seed):
    quick = digest(seed)
    with slow():
        return seed, quick, digest(seed)


def compare(seeds):
    """Seeds whose drive differs between C and Python, and all slow results."""
    with Pool() as p:
        res = p.map(_both, seeds, 1)
    bad = [(s, next(i for i, (x, y) in enumerate(zip([*a, 0], [*b, 0])) if x != y)) for s, a, b in res if a != b]
    return bad, {str(s): b[-1] for s, _, b in res}


def interpreted(seed=1):
    """Instructions left to the interpreter, by the translated-or-not function it was working in."""
    from tools.simtec_emu.cpu import library
    share = library().stepped
    share.restype = __import__("ctypes").c_uint64
    before = share()
    n = [e.c.instructions for e in drive(seed)]
    print(f"seed {seed}: {n[-1]} instructions, {share() - before} of them interpreted (the start-up of the loop included: {n[0]})")


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("what", nargs="?", choices=("compare", "accept", "interpreted"), default="compare")
    p.add_argument("--seeds", type=int, default=SEEDS)
    a = p.parse_args()
    if a.what == "interpreted":
        for s in range(6):
            interpreted(s)
        return
    old = native.FINGERPRINT.read_text() if native.FINGERPRINT.exists() else ""
    new = native.fingerprint()
    if old.strip() != new:
        if a.what == "compare":
            sys.exit("The Python model was changed. Change plant.c alike, then: python3 -m tools.simtec_emu.check accept")
        native.FINGERPRINT.write_text(new + "\n")                           # or the workers would refuse to use plant.c
    bad, slow_results = compare(range(max(a.seeds, SEEDS) if a.what == "accept" else a.seeds))
    if bad:
        native.FINGERPRINT.write_text(old)
        sys.exit("C and Python differ:\n" + "\n".join(f"  seed {s} ({KINDS[s % len(KINDS)].__name__}), step {25 * (i - 1) + 1} to {25 * i}" for s, i in bad))
    print(f"{len(slow_results)} random drives, equal to the last bit")
    if a.what == "accept":
        REFERENCE.write_text(json.dumps({k: v for k, v in slow_results.items() if int(k) < SEEDS}, indent=1) + "\n")
        print("fingerprint and reference results recorded")


if __name__ == "__main__":
    main()
