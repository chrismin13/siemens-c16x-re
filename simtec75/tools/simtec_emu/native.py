"""Runs the 10 ms step of AirLoop, EngineLoop, CutLoop, DriveLoop and GearLoop in C (plant.c) instead of Python, with the same result to the last bit.

The Python classes stay the model. They call `air()` or `engine()` first and go on in Python when the answer is False, which happens when
- a subclass or an instance replaces one of the methods that plant.c copies (only AirLoop.segment may be replaced, it is called back),
- the copied Python code was edited: plant.c would be out of date then. A line on stderr says so, results stay right, only slower,
- SIMTEC_PLANT=python is set.

After a change of the model, make the same change in plant.c and run

    python3 -m tools.simtec_emu.check accept        # Python and C side by side on random drives; if every bit agrees, records the new fingerprint
"""
import ctypes
import hashlib
import inspect
import io
import math
import os
import struct
import sys
import tokenize
from itertools import chain
from operator import attrgetter
from pathlib import Path

from tools.calsim import engine as calsim_engine
from tools.calsim import hold
from tools.drivelog import airpath, powertrain, v2_model
from tools.simtec_emu.cpu import cache_folder, library

FINGERPRINT = Path(__file__).with_name("plant.fingerprint")
AXIS, LATE, DEAD, LANES = 64, 1024, 256, 16
D, Q, I = ctypes.c_double, ctypes.c_int64, ctypes.c_int32            # noqa: E741
OUT = ("rpm", "plate", "map", "p", "phase", "true_charge", "flow_cyl", "true_nm", "ecu_nm"), ("omega", "kmh", "cam_deg"), ("twist", "disc", "accel", "shaft_nm", "net_nm")
INTS = ("ms", "sp"), ("tick", "cyl", "locked"), ("now",)
CAR = ("volume", "area", "breathing", "motor_tau_ms", "map_lag_ms", "stop", "inertia", "mass", "burn", "friction", "drag_nm", "gain", "road_n", "fuel_base", "fuel_per_deg", "hz", "damping", "slack", "disc_inertia")


class Table(ctypes.Structure):
    _fields_ = [("nx", I), ("ny", I), ("x", D * AXIS), ("y", D * AXIS), ("z", D * AXIS * AXIS)]

    def set(self, xs, ys, rows):
        self.nx, self.ny = len(xs), len(ys)
        self.x[:len(xs)], self.y[:len(ys)] = xs, ys
        for z, row in zip(self.z, rows):
            z[:len(row)] = row


class Curve(ctypes.Structure):
    _fields_ = [("n", I), ("x", D * AXIS), ("y", D * AXIS)]

    def set(self, xs, ys):
        self.n = len(xs)
        self.x[:len(xs)], self.y[:len(ys)] = xs, ys


class Loop(ctypes.Structure):
    """L in plant.c."""
    _fields_ = ([(n, D) for n in chain(*OUT)] + [("cam_to", D * 2), ("cam_at", D * 2)] + [(n, Q) for n in chain(*INTS)]
                + [(n, D) for n in ("extra_nm", "brake_n", "clutch_nm", "pedal", "want0", "want1", "nm", "charge")]
                + [(n, Q) for n in ("gear", "free", "sw", "cams", "state", "idle", "has_charge", "hook", "todo")]
                + [(n, D) for n in CAR] + [("has_cam", Q), ("late_max", Q)]
                + [("w", D), ("pi", D), ("cam_lag", D), ("drag", D), ("kmh_per_krpm", D * 8), ("kind", Q), ("delay", Q)]
                + [("n10", I), ("n100", I), ("nseg", I), ("ntimer", I), ("tasks10", ctypes.c_uint8 * 64), ("tasks100", ctypes.c_uint8 * 64), ("tasks_seg", ctypes.c_uint8 * 64), ("skip", ctypes.c_uint8 * 256)]
                + [("timer", I * 4 * 8), ("queue", I * 2 * 3), ("table", ctypes.c_uint32)]
                + [("cam_curve", Curve), ("psi_b", Curve), ("psi_k", Curve), ("forward", Table), ("inverse", Table), ("area_map", Table), ("cam_map", Table * 2)]
                + [(n, I) for n in ("n_dead", "n_late", "n_fired", "n_hist", "n_new", "failed")]
                + [("dead", D * (DEAD + 16)), ("late", D * (LATE + 16)), ("hist", D * 16), ("fired", I * (AXIS + 16))])


FAILED, HOOK = 1, 2
NAMES = tuple(sum(OUT[:n], ()) for n in range(1, 4))
INAMES = tuple(sum(INTS[:n], ()) for n in range(1, 4))
_double = [(attrgetter(*n), struct.Struct(f"<{len(n)}d")) for n in NAMES]
_int = [(attrgetter(*n), struct.Struct("<" + "".join("?7x" if k == "locked" else "q" for k in n))) for n in INAMES]
_cams, _in, _air_in = struct.Struct("<4d"), struct.Struct("<6d16x4q"), struct.Struct("<2d32x5q")
_inputs = attrgetter("extra_nm", "brake_n", "clutch_nm")
AT_INT, AT_IN, AT_AIR, AT_CAM = Loop.ms.offset, Loop.extra_nm.offset, Loop.nm.offset, Loop.cam_to.offset

# ---- may this object use the C copy? ----------------------------------------------------------------------------------------------------
AIR_METHODS = ("_ms", "_speed")
METHODS = AIR_METHODS + ("_crank", "indicated", "drag", "segment", "_segment_inputs", "_car_inputs", "_cams", "_spring", "task", "timers", "pedal", "state")
_plans, enabled = {}, os.environ.get("SIMTEC_PLANT", "") != "python"


def _kinds():
    from tools.simtec_emu import airloop, driveloop, engineloop
    return airloop.AirLoop, engineloop.EngineLoop, engineloop.CutLoop, driveloop.DriveLoop, driveloop.GearLoop


def copied():
    """The Python code that plant.c repeats."""
    from tools.simtec_emu import airloop, driveloop
    out = []
    for c in _kinds():
        out += [c.__dict__[n] for n in ("step", *METHODS) if n in c.__dict__]
    out = [f.fget if isinstance(f, property) else f for f in out]
    return out + [airloop.m_area, driveloop.per_rad, driveloop._table, calsim_engine.interp, v2_model.interpolate, v2_model.interpolate2, powertrain.surface,
                  powertrain.Powertrain.charge, powertrain.Powertrain.base_nm, airpath.AirPath.psi]


def fingerprint():
    """Changes with the code and the firmware addresses in it, not with comments or line breaks. Other constants are handed to plant.c (_setup)."""
    from tools.simtec_emu import airloop as al
    h = hashlib.sha256(repr((al.TASK, al.SEG, al.DENSITY, al.SLOW, al.GAINS)).encode())
    for f in copied():
        for t in tokenize.generate_tokens(io.StringIO(inspect.cleandoc("\n" + inspect.getsource(f))).readline):
            if t.type not in (tokenize.COMMENT, tokenize.NL, tokenize.NEWLINE, tokenize.INDENT, tokenize.DEDENT) and not t.string.startswith('"""'):
                h.update(t.string.encode() + b"\0")
    return h.hexdigest()


def _say(text):
    """Once per command, not once per worker of a pool."""
    try:
        os.close(os.open(cache_folder() / f"said-{os.getpgrp()}-{hashlib.sha256(text.encode()).hexdigest()[:8]}", os.O_CREAT | os.O_EXCL))
    except FileExistsError:
        return
    print(text, file=sys.stderr, flush=True)


def _plan(cls):
    """(kind, segment is Python) or None."""
    global enabled
    if enabled and not _plans and fingerprint() != (FINGERPRINT.read_text().strip() if FINGERPRINT.exists() else ""):
        enabled = False
        _say("simtec_emu: the Python engine model was changed and plant.c was not, so the slow Python code runs. See tools/simtec_emu/native.py.")
    kinds = _kinds()
    kind = max(i for i, k in enumerate(kinds) if issubclass(cls, k))
    same = lambda n: getattr(cls, n, None) is getattr(kinds[kind], n, None)                 # noqa: E731
    ok = enabled and all(map(same, METHODS if kind else AIR_METHODS))
    _plans[cls] = (kind, not kind and not same("segment"), frozenset(METHODS if kind else (*AIR_METHODS, "segment"))) if ok else None
    return _plans[cls]


def _setup(e, kind):
    """A Loop for this CPU with everything that does not change while it runs."""
    from tools.simtec_emu import engineloop as el
    lib, l, m = library(), Loop(), e.m
    if lib.plant_size() != ctypes.sizeof(l):
        raise RuntimeError("native.py and plant.c disagree about the structure L")
    l.kind, l.w, l.pi, l.cam_lag, l.drag = kind, el.W, math.pi, el.CAM_LAG, hold.DRAG
    l.kmh_per_krpm[:len(el.KMH_PER_KRPM)] = el.KMH_PER_KRPM
    for t, src in ((l.forward, m.forward), (l.inverse, m.inverse), (l.area_map, m.area)):
        t.set(*src)
    l.psi_b.set(m.psi_axis, m.psi_b)
    l.psi_k.set(m.psi_axis, m.psi_m)
    l.cam_curve.set(hold.AIR, hold.CAM)
    if kind:
        l.n100, l.nseg, l.ntimer, l.table = len(el.MS100), len(el.SEGMENT), len(el.TIMERS), el.TABLE
        l.tasks100[:l.n100], l.tasks_seg[:l.nseg] = el.MS100, el.SEGMENT
        for i in el.SKIP_QUEUED:
            l.skip[i] = 1
        for t, v in zip(l.timer, el.TIMERS):
            t[:] = v
        for t, v in zip(l.queue, el.QUEUES):
            t[:] = v
    if kind >= 3:
        for t, v in zip(l.cam_map, e.maps):
            t.set(*v)
    l.at, l.m, l.maps, l.car, l.plant, l.line, l.tasks = ctypes.addressof(l), m, getattr(e, "maps", None), None, None, None, None
    return l


def _parameters(e, l, kind):
    """Again after e.car = replace(...)."""
    p, l.plant = e.plant, e.plant
    l.volume, l.area, l.breathing, l.motor_tau_ms, l.map_lag_ms, l.stop = p.volume, p.area, p.breathing, p.motor_tau_ms, p.map_lag_ms, p.stop
    if kind:
        k, l.car = e.car, e.car
        l.inertia, l.mass, l.burn, l.friction, l.drag_nm, l.gain, l.road_n = k.inertia, k.mass, k.burn, k.friction, k.drag_nm, k.gain, k.road_n
        l.has_cam, (l.fuel_base, l.fuel_per_deg) = bool(k.cam), hold.FUEL[k.cam] if k.cam else (0, 0)
    if kind >= 3:
        n, l.line = e.line, e.line
        l.hz, l.damping, l.slack, l.disc_inertia = n.hz, n.damping, n.slack, n.disc


def _loop(e, kind):
    c = e.c
    l = c.plant
    if l is None or l.m is not e.m or l.kind != kind or kind >= 3 and l.maps is not e.maps:
        l = c.plant = _setup(e, kind)
    if l.plant is not e.plant or kind and l.car is not e.car or kind >= 3 and l.line is not e.line:
        _parameters(e, l, kind)
    return l


def _give(e, l, group):
    get, pack = _double[group]
    pack.pack_into(l, 0, *get(e))
    n = l.n_dead = len(e.dead)
    l.dead[:n] = e.dead
    l.n_new = l.n_hist = 0


def _take(e, l, group, ints):
    d = e.__dict__
    d.update(zip(NAMES[group], _double[group][1].unpack_from(l, 0)))
    d.update(zip(INAMES[ints], _int[ints][1].unpack_from(l, AT_INT)))
    if k := l.n_new:
        x = [*e.dead, *[float(e.sp)] * k][k:]
        e.dead.clear()
        e.dead.extend(x)
    if l.n_hist:
        e.hist.extend(l.hist[:l.n_hist])


def _fits(e):
    return len(e.dead) <= DEAD


def air(e, rpm, nm, charge, idle):
    """AirLoop.step. False: not done, do it in Python."""
    plan = _plans.get(e.__class__, 0)
    if plan == 0:
        plan = _plan(e.__class__)
    if plan is None or plan[0] or not plan[2].isdisjoint(e.__dict__) or not _fits(e) or nm is None and charge is None:
        return False
    c = e.c
    l, run = _loop(e, 0), c.lib.air_step
    e.rpm, todo = rpm, 10
    while True:
        _give(e, l, 0)
        _int[0][1].pack_into(l, AT_INT, e.ms, e.sp)
        _air_in.pack_into(l, AT_AIR, nm or 0.0, charge or 0.0, e.state, bool(idle), charge is not None, plan[1], todo)
        r = run(l.at, c.at)
        _take(e, l, 0, 0)
        if r == FAILED:
            raise c.error(l.failed)
        if r != HOOK:
            e.rpm = rpm
            return True
        todo = l.todo
        e.segment()


class Move(ctypes.Structure):
    """10 ms of a recorded movement, as in plant.c. omega: rad/s at the end. foot: as in Job. loss, lead_loss: Nm * 32. ratio: rpm/speed as the ECU filters it."""
    _fields_ = [("omega", D), ("kmh", D), ("foot", D), ("loss", I), ("ratio", I), ("down", I), ("lead", I), ("lead_loss", I), ("unused", I)]


class Job(ctypes.Structure):
    """What an engine does in run(). foot: pedal byte / 2.56 times the calibration's range, zero: end of its dead travel; the ECU's full travel divides it."""
    _fields_ = [("foot", D), ("zero", D), ("kmh", D), ("stop", D), ("sport", Q), ("steps", Q), ("gear", Q), ("moves", ctypes.POINTER(Move)), ("out", ctypes.POINTER(D)), ("done", Q)]


def run(engines, jobs):
    """Every engine does its job, all of them side by side. Holds (EngineLoop) give the rpm after every step, movements (GearLoop) three numbers per step:
    torque request, smoothed request and torque, Nm. None: cannot be done here, do it step by step. Of the skipped injections only the last ones are kept."""
    from tools.simtec_emu import driveloop, engineloop
    kind = 4 if jobs[0].moves else 1
    cls, group, ints = (driveloop.GearLoop, 2, 2) if kind == 4 else (engineloop.EngineLoop, 1, 1)
    for e in engines:
        plan = _plans.get(e.__class__, 0)
        if plan == 0:
            plan = _plan(e.__class__)
        if e.__class__ is not cls or plan is None or not plan[2].isdisjoint(e.__dict__) or not _fits(e) or e.late.maxlen > LATE or e.tasks10 != engines[0].tasks10 or len(engines) > LANES:
            return None
    n, loops, out = len(engines), [_load(e, kind, 0.0) for e in engines], [(D * (j.steps * (3 if kind == 4 else 1)))() for j in jobs]
    todo = (Job * n)(*jobs)
    for j, o in zip(todo, out):
        j.out = o
    r = engines[0].c.lib.engine_run(n, (ctypes.c_void_p * n)(*(l.at for l in loops)), (ctypes.c_void_p * n)(*(e.c.at for e in engines)), todo)
    for e, l, j in zip(engines, loops, todo):
        if r and l.failed:
            l.failed, a = 0, l.failed
            raise e.c.error(a)
        _take(e, l, group, ints)
        for d, x in ((e.dead, l.dead[:l.n_dead]), (e.late, l.late[:l.n_late])):
            d.clear()
            d.extend(x)
        e.foot = l.pedal
        if kind == 4:
            v = _cams.unpack_from(l, AT_CAM)
            e.cam_to[:], e.cam_at[:], e.fired[-e.DELAY:] = v[:2], v[2:], l.fired[:e.DELAY]
            e.want, e.gear, e.switch = (l.want0, l.want1), l.gear, bool(l.sw)
    return [o[:j.done * (3 if kind == 4 else 1)] for o, j in zip(out, todo)]


def _load(e, kind, pedal):
    """The loop's numbers into its struct L, before a step."""
    l, drive = _loop(e, kind), kind >= 3
    group, ints = 1 + drive, 1 + (kind >= 2)
    _give(e, l, group)
    get, pack = _int[ints]
    pack.pack_into(l, AT_INT, *get(e))
    if drive:
        want = e.want or (0.0, 0.0)
        _cams.pack_into(l, AT_CAM, *e.cam_to, *e.cam_at)
        _in.pack_into(l, AT_IN, *_inputs(e), pedal, *want, e.gear, e.free, -1 if kind < 4 or e.switch is None else bool(e.switch), bool(e.cams))
    else:
        _in.pack_into(l, AT_IN, *_inputs(e), pedal, 0.0, 0.0, e.gear, 1, -1, 0)
    if l.tasks is not e.tasks10:
        l.tasks, l.n10 = e.tasks10, len(e.tasks10)
        l.tasks10[:l.n10] = e.tasks10
    n = l.n_late = len(e.late)
    l.late[:n], l.late_max = e.late, e.late.maxlen
    if kind >= 2:
        l.delay = l.n_fired = e.DELAY
        l.fired[:e.DELAY] = e.fired[-e.DELAY:]
    return l


def engine(e, pedal):
    """EngineLoop.step."""
    plan = _plans.get(e.__class__, 0)
    if plan == 0:
        plan = _plan(e.__class__)
    if plan is None or not plan[2].isdisjoint(e.__dict__) or not _fits(e) or e.late.maxlen > LATE:
        return False
    kind, c = plan[0], e.c
    l, drive, late, n = _load(e, kind, pedal), kind >= 3, e.late, len(e.late)
    group, ints = 1 + drive, 1 + (kind >= 2)
    e.foot = pedal
    r = c.lib.engine_step(l.at, c.at)
    _take(e, l, group, ints)
    if drive:
        v = _cams.unpack_from(l, AT_CAM)
        e.cam_to[:], e.cam_at[:] = v[:2], v[2:]
    late.extend(l.late[n:l.n_late])
    if kind >= 2 and l.n_fired > e.DELAY:
        e.fired.extend(l.fired[e.DELAY:l.n_fired])
    if r:
        raise c.error(l.failed)
    return True
