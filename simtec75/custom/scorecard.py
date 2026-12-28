#!/usr/bin/env python3
"""One scorecard for every calibration version: the same recorded foot movements replayed through each of them.

    python3 ecu/simtec75/custom/scorecard.py                    # stock v2 v3 v4 v5
    python3 ecu/simtec75/custom/scorecard.py v4 v5 v5+Z3=20,PF12=255/200/100/60
    python3 ecu/simtec75/custom/scorecard.py --air 200,0        # same, faster intake: a ranking that flips is not firm
    python3 ecu/simtec75/custom/scorecard.py --check            # model against the recorded torque and rpm

A candidate is `base+KEY=value,...`: Z1 Z2 Z3 tip-in passes (Normal), PF pedal factor of the tip-in zones at 0/14/30/60 %
pedal (/256; PF12 = zones 1 and 2 only), LO HI reserve limits km/h, FI FO reserve fade steps, HO spark hand-over step.

Replay: pedal map, anti-stall gain (unfiltered), 0d1538 ramps, reserve 0d211c, spark hand-over 0d1ed4. The intake delay is
fitted to the recorded ECU torque, not calibration. Use it to rank versions, not to predict exact numbers. Not covered: idle control,
the anti-stall filter while the clutch slips (v5_study/roll.py), injection staging, LPG.
For downshift blips use tools/calsim (blip.*): the rows here miss blips given before the clutch, which is how the owner does it, and the
synthetic blip starts with fuel on and overrates short blips.
"""
import bisect
import math
import pickle
import statistics as st
import struct
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
from types import SimpleNamespace as NS

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
sys.path.insert(0, str(ROOT))
from tools.drivelog.powertrain import Ramp  # noqa: E402
from tools.drivelog.signals import GEAR_KMH_PER_KRPM, Signals  # noqa: E402
from tools.ecudash import cal  # noqa: E402
from tools.simtec_vis import extract_damping_tables  # noqa: E402

CACHE = Path(tempfile.gettempdir()) / "ehuconnect_scorecard"
DRIVES = ROOT / "traces/drives"
W = 2 * math.pi / 60
PRE = 300                       # 10 ms steps kept before each event, so ramp, reserve and hand-over have settled
AIR = (320., 0.)                # intake filling and dead time, ms at 1000 rpm; --check refits
LAG = .12                       # request smoothing where spark can follow at once (v5_study/start_fit.py)
J_ENG = .21                     # kg m2, engine and flywheel; --check compares


# ---------------------------------------------------------------- calibration

class Cal:
    def __init__(self, spec):
        self.name, _, edits = spec.partition("+")
        path = HERE / ("stock/SA58300A.dr" if self.name == "stock" else f"out/SA58300A_custom_{self.name}.dr")
        self.b = b = path.read_bytes()
        u8, u16 = lambda a: b[a - 0x70000], lambda a: struct.unpack_from("<H", b, a - 0x70000)[0]
        _, self.rpm, self.ped, self.z = cal._load(b, "w2", 0x921CC)          # Normal, moving
        d, x = cal.sm.desc(0x92274, 2)
        self.kx = cal.sm.axis_w(x)
        self.k = [v - 32768 for v in struct.unpack_from("<%dH" % len(self.kx), b, d - 0x70000)]
        self.capk, self.maxk = u16(0x7080A), u16(0x7080C)
        self.ramp = NS(damping=extract_damping_tables(b),
                       idle={u: cal._load(b, "b2", a)[1:] for u, a in ((True, 0x923F8), (False, 0x923D4))})
        self.lo, self.hi, self.fi, self.fo = u8(0x7045E), u8(0x7045D), u16(0x705A8), u16(0x705AA)
        self.ho, self.up = u16(0x70594), u16(0x7059A)
        d, x, y = cal.sm.desc(0x922B8, 3)
        self.rx, self.ry = [v * 32 for v in cal.sm.axis_b(x)], [v / 32 for v in cal.sm.axis_w(y)]
        n = len(self.ry)
        self.rz = [[(v - 32768) / 32 for v in struct.unpack_from("<%dH" % n, b, d - 0x70000 + 2 * i * n)] for i in range(len(self.rx))]
        for e in filter(None, edits.split(",")):
            key, v = e.split("=")
            if key in ("Z1", "Z2", "Z3"):
                t = self.ramp.damping["tipin_z" + key[1]]
                t["z"] = [[int(v)] * len(r) for r in t["z"]]
            elif key.startswith("PF"):
                for i in key[2:] or "123":
                    self.ramp.damping["ped_fac" + i]["z"] = [[int(p)] * 4 for p in v.split("/")]
            elif key in ("LO", "HI", "FI", "FO", "HO"):
                setattr(self, key.lower(), int(v))
            else:
                raise SystemExit(f"unknown edit {key}")
        self.spec = spec

    def request(self, rpm, p, loss, cap):
        """Net Nm for pedal byte p, before the ramps."""
        k = max(-4096, lin(self.kx, self.k, 8192 * rpm / 780)) / 4096
        mx = (cap + loss) * self.maxk / self.capk - loss
        f = loss * k
        return max(-loss, min(cap, f + bilin(self.rpm, self.ped, self.z, rpm, p) / 65536 * (mx - f)))

    def reserve(self, rpm, ind):
        return bilin(self.rx, self.ry, self.rz, rpm, ind)


def lin(xs, ys, x):
    if x <= xs[0]: return ys[0]
    if x >= xs[-1]: return ys[-1]
    i = bisect.bisect_right(xs, x) - 1
    return ys[i] + (ys[i + 1] - ys[i]) * (x - xs[i]) / (xs[i + 1] - xs[i])


def bilin(xs, ys, z, x, y):
    if x <= xs[0]: return lin(ys, z[0], y)
    if x >= xs[-1]: return lin(ys, z[-1], y)
    i = bisect.bisect_right(xs, x) - 1
    a, b = lin(ys, z[i], y), lin(ys, z[i + 1], y)
    return a + (b - a) * (x - xs[i]) / (xs[i + 1] - xs[i])


# ---------------------------------------------------------------- recorded events

def grid(s, k, t0, n):
    """Last value at or before each 10 ms step; one pass instead of one search per step."""
    if k not in s.t: return None
    T, V = s.t[k], s.v[k]
    j = bisect.bisect_right(T, t0) - 1
    if j < 0: return None
    o = []
    for i in range(n):
        t = t0 + i * .01
        while j + 1 < len(T) and T[j + 1] <= t: j += 1
        if t - T[j] > .6: return None
        o.append(V[j])
    return o


KEYS = dict(rpm="rpm", ped="pedal_b6", loss="tq_loss_raw", cap="tq_max_nm", tgt="tq_target_nm", act="tq_actual_nm", idle="can_idle",
            cut="can_cut", clutch="can_clutch", v="speed_kmh")


def extract(path):
    """Presses and lift-offs of one drive, sampled every 10 ms from 3 s before to 1.2 s after."""
    log = Path(path) / "ecu.log"
    f = CACHE / f"{Path(path).name}-{log.stat().st_mtime_ns}-1.pkl"
    if f.exists(): return pickle.loads(f.read_bytes())
    s = Signals.load(log)
    out, speed = [], None
    if "can_clutch" in s.t and "pedal_b6" in s.t:
        speed = (s.t["speed_kmh"], s.v["speed_kmh"])
        T, P = s.t["pedal_b6"], s.v["pedal_b6"]
        for i in range(1, len(T)):
            press, lift = P[i] > 0 == P[i - 1], P[i] == 0 < P[i - 1]
            if not (press or lift) or T[i] - T[i - 1] > .1: continue
            g = {k: grid(s, n, T[i] - PRE * .01, PRE + 121) for k, n in KEYS.items()}
            if any(x is None or None in x for x in g.values()): continue
            if lift and max(g["ped"][PRE - 60:PRE]) < 26 or press and max(g["ped"][PRE:PRE + 100]) < 20: continue
            if press and max(g["ped"][PRE - 30:PRE]) > 0: continue
            g.update(kind="press" if press else "lift", t=T[i], drive=Path(path).name, lpg=s.at("lpg", T[i]))
            c, v = g["clutch"], g["v"][PRE]
            if all(c[PRE - 20:PRE + 31]): g["group"] = "clutch"
            elif any(c[PRE - 30:PRE + 101]): continue
            else: g["group"] = "drive" if v >= 14 else "slow" if v >= 3 else "still"
            g["gear"] = min(range(5), key=lambda k: abs(GEAR_KMH_PER_KRPM[k] - 1000 * v / max(500, g["rpm"][PRE]))) + 1
            out.append(g)
    CACHE.mkdir(exist_ok=True)
    f.write_bytes(pickle.dumps((out, speed)))
    return out, speed


def weight(speed, c):
    """E4C4 over a drive: 0 = reserve available, 1 = none."""
    T, V = speed
    w, o = 1. if V[0] > c.hi else 0., []
    for i in range(len(T)):
        if i:
            n = min(50, (T[i] - T[i - 1]) / .02)
            if V[i - 1] < c.lo: w = max(0., w - c.fi * n / 65535)
            elif V[i - 1] > c.hi: w = min(1., w + c.fo * n / 65535)
        o.append(w)
    return T, o


# ---------------------------------------------------------------- replay

def replay(e, c, w0, free=False, air=None, j=J_ENG):
    """Request, ramped request, torque and rpm per 10 ms. free = clutch down: rpm follows the replayed torque after the event.
    Ramp and hand-over start 3 s earlier with the recorded foot."""
    air = air or AIR
    n = len(e["rpm"])
    a = PRE - 60
    ramp, blend = Ramp(c.ramp, e["tgt"][a]), 1.
    active = False
    for i in range(a):            # hand-over history only
        blend = max(0., blend - c.ho / 65535) if e["cut"][i] or e["idle"][i] or (e["ped"][i] and w0[i] < .8) else min(1., blend + c.up / 65535)
    q = lp = y = e["tgt"][a]
    hist, rpm = [q] * 60, float(e["rpm"][a])
    O = []
    for i in range(a, n):
        L, cap, p = e["loss"][i] + .5, e["cap"][i], e["ped"][i]
        if not free or i <= PRE: rpm = float(e["rpm"][i])
        x = c.request(rpm, p, L, cap) if p else e["tgt"][i] if i < PRE or e["kind"] == "press" else -L
        q = ramp.step(x, rpm, p, 0 if free else 2, L, cap + 2, idle=bool(e["idle"][i]))
        lp += (q - lp) * (1 - math.exp(-.01 / LAG))
        res = (1 - w0[i]) * c.reserve(rpm, q + L) if p and not e["idle"][i] and w0[i] < 1 else 0.
        res = min(max(0., cap - q), res) if res > 3 else 0.
        blend = max(0., blend - c.ho / 65535) if active or e["cut"][i] or e["idle"][i] else min(1., blend + c.up / 65535)
        active = res > 0
        r = max(rpm, 400.)
        hist.append(q + res)
        y += (hist[-1 - min(59, round(air[1] / r / .01))] - y) * (1 - math.exp(-.01 * r / air[0]))
        tq = lp + (y - lp) * blend if y > lp else y
        if i == PRE - 1 and free: base = e["act"][i] - tq
        if free and i >= PRE:
            rpm = max(400., rpm + (tq + base * math.exp(-(i - PRE) / 20)) / j * .01 / W)
        O.append((x, q, tq, rpm))
    return O[PRE - a:]


def driveline(tq, gear, f=3.6, lash=.2, zeta=.09):
    """Car acceleration, m/s2: engine, slack, spring, car (as v5_study/sim.py)."""
    je, r = .17, GEAR_KMH_PER_KRPM[gear - 1] / 3.6 / (1000 * W)
    jv = 1400 * r * r
    k = .17 * (2 * math.pi * f) ** 2
    cc = 2 * zeta * math.sqrt(k * je * jv / (je + jv))
    tw, w, A = tq[0] / k * jv / (je + jv) + (lash / 2 if tq[0] >= 0 else -lash / 2), 0., []
    for t in tq:
        for _ in range(5):
            s = tw - lash / 2 if tw > lash / 2 else tw + lash / 2 if tw < -lash / 2 else 0.
            ts = k * s + (cc * w if s else .15 * w)
            w += (t / je - ts * (1 / je + 1 / jv)) * .002
            tw += w * .002
        A.append(ts / jv * r)
    return A


def measure(e, c, w0):
    if e["group"] == "clutch":
        o = replay(e, c, w0, free=True)
        up = next((i for i, x in enumerate(e["clutch"][PRE:]) if not x), 121)
        return {"rpm300": o[30][3] - o[0][3]} if up >= 30 else {}
    o = replay(e, c, w0)
    y, sign = [x[2] for x in o], 1 if e["kind"] == "press" else -1
    a = driveline(y, e["gear"])
    d = lambda v, n: max(sign * (v[i + n] - v[i]) for i in range(len(v) - n))
    end = y[-1] if sign < 0 else max(y)
    m = dict(step=d(y, 5), step200=d(y, 20), jerk=d(a, 6) / .06,
             t90=next(i for i, v in enumerate(y) if sign * (v - y[0]) >= .9 * sign * (end - y[0])) * 10,
             over=max(v[2] - max(v[0], v[1], o[0][2]) for v in o))
    m["t0"] = next((i * 10 for i, v in enumerate(y) if sign * v > 0), None)
    return m


def work(job):
    global AIR
    path, specs, AIR = job
    ev, speed = extract(path)
    R = []
    if not ev: return R, None
    use = {}
    for spec in specs:
        c = Cal(spec)
        T, w = weight(speed, c)
        use[spec] = (T[-1] - T[0], sum(1 for i in range(1, len(w)) if (w[i] < .5) != (w[i - 1] < .5)))
        for n, e in enumerate(ev):
            j, w0 = bisect.bisect_right(T, e["t"] - PRE * .01) - 1, []
            for i in range(len(e["rpm"])):
                while j + 1 < len(T) and T[j + 1] <= e["t"] + (i - PRE) * .01: j += 1
                w0.append(w[max(0, j)])
            R.append((spec, n, dict(kind=e["kind"], group=e["group"], pmax=max(e["ped"][PRE - 60:PRE + 100]) / 2.55, rpm=e["rpm"][PRE], v=e["v"][PRE],
                                    gear=e["gear"], drive=e["drive"], cut=e["cut"][PRE - 5], lpg=e["lpg"], t=e["t"]), measure(e, c, w0)))
    return R, use


def drives(): return [str(p) for p in sorted(DRIVES.iterdir()) if (p / "ecu.log").exists()]


# ---------------------------------------------------------------- output

ROWS = [
    ("Getting on the gas, driving", lambda e: e["kind"] == "press" and e["group"] == "drive", [
        ("t0", "time until it pulls, ms", 50), ("step", "largest 50 ms step, Nm", 50), ("jerk", "jerk", 50), ("jerk", "jerk, worst 10%", 90), ("t90", "time to 90%, ms", 50)]),
    ("  same, firm (40% pedal and up)", lambda e: e["kind"] == "press" and e["group"] == "drive" and e["pmax"] >= 40, [
        ("t0", "time until it pulls, ms", 50), ("jerk", "jerk", 50), ("t90", "time to 90%, ms", 50)]),
    ("Getting on the gas, 3 to 13 km/h", lambda e: e["kind"] == "press" and e["group"] == "slow", [
        ("t0", "time until it pulls, ms", 50), ("step", "largest 50 ms step, Nm", 50), ("jerk", "jerk", 50), ("jerk", "jerk, worst 10%", 90),
        ("over", "torque above the request, worst 10%, Nm", 90)]),
    ("Lifting off, driving", lambda e: e["kind"] == "lift" and e["group"] == "drive", [
        ("step", "largest 50 ms drop, Nm", 50), ("jerk", "jerk", 50), ("jerk", "jerk, worst 10%", 90), ("t90", "time to 90%, ms", 50)]),
    ("Lifting off, 3 to 13 km/h", lambda e: e["kind"] == "lift" and e["group"] == "slow", [
        ("step", "largest 50 ms drop, Nm", 50), ("jerk", "jerk", 50), ("jerk", "jerk, worst 10%", 90)]),
    ("Gas with the clutch down", lambda e: e["kind"] == "press" and e["group"] == "clutch", [
        ("rpm300", "rpm change after 300 ms", 50)]),
    ("  same, moving, 25% pedal and up", lambda e: e["kind"] == "press" and e["group"] == "clutch" and e["v"] >= 8 and e["pmax"] >= 25, [
        ("rpm300", "rpm change after 300 ms", 50)]),
]


def blip(c, rpm, ped, hold):
    """rpm gained by a neutral blip from overrun, foot 60 ms down and 60 ms up."""
    n = PRE + 121
    foot = [0] * PRE + [round(2.55 * ped * max(0., min(1., i * .01 / .06, (hold + .12 - i * .01) / .06))) for i in range(121)]
    L = 21
    e = dict(kind="press", rpm=[rpm] * n, ped=foot, loss=[L] * n, cap=[122.] * n, tgt=[-L - .5] * n, act=[-L - .5] * n, idle=[0] * n, cut=[0] * n)
    o = replay(e, c, [1.] * n, free=True)
    none = replay(dict(e, ped=[0] * n), c, [1.] * n, free=True)
    return max(x[3] - z[3] for x, z in zip(o, none)), max(x[3] for x in o) - rpm


def pct(v, p):
    v = sorted(x for x in v if x is not None)
    return v[round(p / 100 * (len(v) - 1))] if v else None


def main(specs):
    with ProcessPoolExecutor() as ex: parts = list(ex.map(work, [(d, specs, AIR) for d in drives()]))
    R = [r for p, _ in parts for r in p]
    fmt = lambda v: "-" if v is None else f"{v:.0f}" if abs(v) >= 20 else f"{v:.1f}"
    w = max(12, *(len(s) + 2 for s in specs))
    print(f"{'':46s}" + "".join(f"{s:>{w}}" for s in specs))
    for title, sel, ms in ROWS:
        L = [r for r in R if sel(r[2])]
        print(f"{title}  ({len(L) // len(specs)} recorded)")
        for k, lab, p in ms:
            print(f"    {lab:42s}" + "".join(f"{fmt(pct([m.get(k) for s, _, _, m in L if s == spec], p)):>{w}}" for spec in specs))
    print("Neutral blip from 2000 rpm: highest rpm above the start (above no blip at all)")
    C = [Cal(s) for s in specs]
    for ped, h in ((30, .15), (50, .15), (50, .3), (80, .3)):
        print(f"    {f'{ped}% pedal held {h * 1000:.0f} ms':42s}" + "".join(f"{'%+.0f (%.0f)' % blip(c, 2000, ped, h)[::-1]:>{w}}" for c in C))
    H = {s: [sum(u[s][i] for _, u in parts if u) for i in (0, 1)] for s in specs}
    print(f"    {'Reserve switching in or out, per hour':42s}" + "".join(f"{H[s][1] / H[s][0] * 3600:>{w}.0f}" for s in specs))


def check_one(path):
    ev, speed = extract(path)
    v = Path(path).name.split("_")[2][:2]
    if v == "st" or not ev: return []
    c, o = Cal(v), []
    T, w = weight(speed, c)
    for e in ev:
        if e["kind"] != "press": continue
        w0 = [w[max(0, bisect.bisect_right(T, e["t"] + (i - PRE) * .01) - 1)] for i in range(len(e["rpm"]))]
        g = e["group"] + (" reserve" if w0[PRE] < .3 else "")
        for air in ((160, 40), (200, 0), (200, 80), (260, 40), (320, 0), (320, 40), (320, 80), (400, 0), (400, 40), (480, 0), (560, 0), (700, 0)):
            r = replay(e, c, w0, air=air)
            o.append((g, "air", air, (sum((x[2] - a) ** 2 for x, a in zip(r[:70], e["act"][PRE:])) / 70) ** .5))
        if e["group"] == "clutch" and all(e["clutch"][PRE:PRE + 51]):
            for j in (.17, .21, .25, .3, .35):
                r = replay(e, c, w0, free=True, j=j)
                for h in (30, 50): o.append((g + f" {h}0 ms" + (" firm" if max(e["ped"][PRE:PRE + 60]) > 63 else ""), "J", j, r[h][3] - e["rpm"][PRE + h]))
    return o


def check():
    with ProcessPoolExecutor() as ex: R = [r for p in ex.map(check_one, drives()) for r in p]
    for g in sorted({(r[0], r[1]) for r in R}):
        for v in sorted({r[2] for r in R if r[:2] == g}):
            L = [r[3] for r in R if r[:2] == g and r[2] == v]
            print(f"{g[0]:28s} {g[1]} {str(v):12s} n {len(L):4d}  " + (f"torque error {st.median(L):.1f} Nm (worst 10% {pct(L, 90):.1f})" if g[1] == "air"
                  else f"rpm bias {st.median(L):+.0f}, abs {st.median(map(abs, L)):.0f}"))


if __name__ == "__main__":
    a = sys.argv[1:]
    if "--air" in a:
        i = a.index("--air")
        AIR = tuple(map(float, a[i + 1].split(",")))
        del a[i:i + 2]
    check() if "--check" in a else main(a or ["stock", "v2", "v3", "v4", "v5"])
