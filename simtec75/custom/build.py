#!/usr/bin/env python3
"""Build & verify the Simtec 75 custom calibrations (SA58300A -> SA58300A_custom_v1.dr / _v2.dr).

v2 (see CHANGES_v2.md) = v1 with a new pedal curve, a real Sport mode, a 0.45 s fuel-cut delay, the stock cold idle
reserve, and the same ramps, fuel-cut delay and fuel-return rpm in neutral, in gear and with the A/C on or off.
Everything else is shared; the differences are the fields of `Variant`.

Calibration-only build targeting the owner's complaints in docs/OWNER_COMPLAINTS.md
while strictly preserving mechanical health (stock VVT, fueling, spark, knock, rev limiter,
stock warm idle below ~110 C oil in v1 / 120 C oil in v2, stock alternator/fan load filters,
clutch-friendly A/C pull-away) and all ECU safety layers (Level-2 torque monitor, Level-3
external watchdog Q/A, both checksums).

Usage:
    python3 ecu/simtec75/custom/build.py [v1] [v2]      # default: both
"""
from __future__ import annotations

import hashlib
import json
import math
import struct
import sys
from dataclasses import dataclass, replace
from pathlib import Path
from typing import Callable

CUSTOM_DIR = Path(__file__).resolve().parent
SIMTEC_DIR = CUSTOM_DIR.parent
ROOT = SIMTEC_DIR.parent
sys.path.insert(0, str(ROOT))

from simtec75.tools import simtec_cks, simtec_vis as sv

STOCK_CAL = CUSTOM_DIR / "stock/SA58300A.dr"
SPS_CAL = SIMTEC_DIR / "sps/SA58300A.dr"
STOCK_PROG = CUSTOM_DIR / "stock/O758301C.BIN"
PEDAL_SWEEP = Path.cwd() / "traces/2026-12-07_ecu/pedal_sweep.jsonl"

CAL_BASE = 0x70000

# ---------------------------------------------------------------------------
# Complete Level-3 External Watchdog Q/A (task 0x59, 0c7344..0c799c)
# DO-NOT-TOUCH LIST: all scalars, all 7 shared maps + axes, and all 23
# 10-question test vector arrays loaded in sys_wdm_qa_load_vec (0c738a).
# Any edit here without recomputing the Q/A answer table causes hardware
# watchdog resets. Enforced as a hard build failure below.
# ---------------------------------------------------------------------------
L3_FORBIDDEN_RANGES: list[tuple[int, int, str]] = [
    # Scalars (0c7516..0c799c)
    (0x700CB, 0x700CC, "L3 Q/A debounce step"),
    (0x700D1, 0x700D2, "L3 Q/A debounce limit"),
    (0x70279, 0x70279, "L3 Q/A cut rpm threshold"),
    (0x7034A, 0x7034A, "L3 Q/A hold"),
    (0x70560, 0x70561, "L3 Q/A scalar"),
    (0x70912, 0x70917, "L3 Q/A IIR coefficients"),
    # The 10 expected answers (09a3da)
    (0x716F6, 0x71709, "L3 Q/A answers"),
    # Maps & axes only the self-test reads (0x91F1E..0x91F52, 0x7810A). Ends corrected 2026-12-24 to the real map sizes
    # (re/notes/40_watchdog_level2.md): the old ranges also blocked cruise, knock and cam items.
    (0x70E09, 0x70E18, "L3 Q/A map 0x91F52 axis"),
    (0x740EA, 0x7413F, "L3 Q/A map axes (0x91F1E..0x91F4A)"),
    (0x75A7E, 0x75A8D, "L3 Q/A maps 0x75A7E/0x75A86"),
    (0x75C86, 0x75C8B, "L3 Q/A map 0x75C86"),
    (0x75F22, 0x75F61, "L3 Q/A map 0x75F22"),
    (0x76BDC, 0x76C1B, "L3 Q/A map 0x76BDC"),
    (0x7810A, 0x78149, "L3 Q/A tol 0x7810A & map 0x7811A"),
    # All 23 test vector arrays in sys_wdm_qa_load_vec (0c738a, 10 questions each)
    (0x74AEC, 0x74AF5, "L3 Q/A vec tq_deb (page 0x1D)"),
    (0x74AF6, 0x74AFF, "L3 Q/A vec cut_deb (page 0x1D)"),
    (0x74D70, 0x74D79, "L3 Q/A vec ca9f (page 0x1D)"),
    (0x74E0F, 0x74E18, "L3 Q/A vec caa0..3 (page 0x1D)"),
    (0x75077, 0x75080, "L3 Q/A vec e11c (page 0x1D)"),
    (0x7508E, 0x75097, "L3 Q/A vec caa5 (page 0x1D)"),
    (0x7511B, 0x75124, "L3 Q/A vec caa6 (page 0x1D)"),
    (0x75125, 0x7512E, "L3 Q/A vec caa7 (page 0x1D)"),
    (0x75167, 0x75170, "L3 Q/A vec caaa (page 0x1D)"),
    (0x751BD, 0x751C6, "L3 Q/A vec perm_f (page 0x1D)"),
    (0x78262, 0x78275, "L3 Q/A vec e12a (page 0x1E)"),
    (0x78276, 0x78289, "L3 Q/A vec e12c (page 0x1E)"),
    (0x782FA, 0x7830D, "L3 Q/A vec e118 (page 0x1E)"),
    (0x7830E, 0x78321, "L3 Q/A vec e11a (page 0x1E)"),
    (0x7832E, 0x78341, "L3 Q/A vec e12e (page 0x1E)"),
    (0x78342, 0x78355, "L3 Q/A vec status (page 0x1E)"),
    (0x7E50C, 0x7E515, "L3 Q/A vec caa4 (page 0x1F)"),
    (0x7E576, 0x7E589, "L3 Q/A vec e124 (page 0x1F)"),
    (0x7E58A, 0x7E59D, "L3 Q/A vec e11e (page 0x1F)"),
    (0x7E59E, 0x7E5B1, "L3 Q/A vec e122 (page 0x1F)"),
    (0x7E5B2, 0x7E5C5, "L3 Q/A vec e120 (page 0x1F)"),
    (0x7E5C6, 0x7E5D9, "L3 Q/A vec e126 (page 0x1F)"),
    (0x7E5DA, 0x7E5ED, "L3 Q/A vec e128 (page 0x1F)"),
]

MANUAL_PEDAL_DESCS: list[tuple[int, str]] = [
    (0x921D8, "m_pedal_man_normal_standstill"),  # 0x7AD00, ped ax 0x74260
    (0x921CC, "m_pedal_man_normal_moving"),      # 0x7B300, ped ax 0x74260
    (0x9222C, "m_pedal_man_sport_standstill"),   # 0x7BB00, ped ax 0x74271
    (0x92220, "m_pedal_man_sport_moving"),       # 0x7C200, ped ax 0x74271
]


@dataclass
class EditRecord:
    group: str
    complaints: str
    name: str
    addr: int
    length: int
    before_summary: str
    after_summary: str
    reason: str


class CalPatcher:
    def __init__(self, stock: bytes):
        self.stock = stock
        self.buf = bytearray(stock)
        self.edits: list[EditRecord] = []

    def u8(self, addr: int, src: bytes | None = None) -> int:
        b = self.buf if src is None else src
        return b[addr - CAL_BASE]

    def u16(self, addr: int, src: bytes | None = None) -> int:
        b = self.buf if src is None else src
        return struct.unpack_from("<H", b, addr - CAL_BASE)[0]

    def s16(self, addr: int, src: bytes | None = None) -> int:
        b = self.buf if src is None else src
        return struct.unpack_from("<h", b, addr - CAL_BASE)[0]

    def set_u8(self, group: str, complaints: str, addr: int, val: int, name: str, reason: str, fmt=str):
        assert 0 <= val <= 0xFF, f"{name}: u8 out of range: {val}"
        old = self.u8(addr, self.stock)
        self.buf[addr - CAL_BASE] = val
        self.edits.append(EditRecord(group, complaints, name, addr, 1, fmt(old), fmt(val), reason))

    def set_u16(self, group: str, complaints: str, addr: int, val: int, name: str, reason: str, fmt=str):
        assert 0 <= val <= 0xFFFF, f"{name}: u16 out of range: {val}"
        old = self.u16(addr, self.stock)
        struct.pack_into("<H", self.buf, addr - CAL_BASE, val)
        self.edits.append(EditRecord(group, complaints, name, addr, 2, fmt(old), fmt(val), reason))

    def set_s16(self, group: str, complaints: str, addr: int, val: int, name: str, reason: str, fmt=str):
        assert -32768 <= val <= 32767, f"{name}: s16 out of range: {val}"
        old = self.s16(addr, self.stock)
        struct.pack_into("<h", self.buf, addr - CAL_BASE, val)
        self.edits.append(EditRecord(group, complaints, name, addr, 2, fmt(old), fmt(val), reason))

    def set_bytes(self, group: str, complaints: str, addr: int, vals: list[int], name: str, reason: str, before_s: str, after_s: str):
        for i, v in enumerate(vals):
            assert 0 <= v <= 0xFF
            self.buf[addr - CAL_BASE + i] = v
        self.edits.append(EditRecord(group, complaints, name, addr, len(vals), before_s, after_s, reason))

    def set_u16_array(self, group: str, complaints: str, addr: int, vals: list[int], name: str, reason: str, before_s: str, after_s: str):
        for i, v in enumerate(vals):
            assert 0 <= v <= 0xFFFF
            struct.pack_into("<H", self.buf, addr - CAL_BASE + 2 * i, v)
        self.edits.append(EditRecord(group, complaints, name, addr, 2 * len(vals), before_s, after_s, reason))


# ---------------------------------------------------------------------------
# Helpers for interpolation, descriptor reading & continuous pedal curve
# ---------------------------------------------------------------------------
def far_ptr(prog: bytes, desc_addr: int) -> int:
    off, seg = struct.unpack_from("<HH", prog, desc_addr - 0x90010)
    return (seg << 14) + off


def read_pedal_desc(prog: bytes, cal: bytes, desc_addr: int) -> tuple[int, list[int], list[int]]:
    """Read (data_addr, rpm_axis_u16, ped_axis_u8) directly from a w2 pedal descriptor."""
    da = far_ptr(prog, desc_addr)
    ax_x = far_ptr(prog, desc_addr + 4)
    ax_y = far_ptr(prog, desc_addr + 8)
    nx = struct.unpack_from("<H", cal, ax_x - CAL_BASE)[0]
    rpm_ax = [struct.unpack_from("<H", cal, ax_x - CAL_BASE + 2 + 2 * i)[0] for i in range(nx)]
    ny = cal[ax_y - CAL_BASE]
    ped_ax = [cal[ax_y - CAL_BASE + 1 + i] for i in range(ny)]
    return da, rpm_ax, ped_ax


def interp1d(xs: list[float], ys: list[float], x: float) -> float:
    if x <= xs[0]:
        return ys[0]
    if x >= xs[-1]:
        return ys[-1]
    for i in range(len(xs) - 1):
        if xs[i] <= x <= xs[i + 1]:
            if xs[i + 1] == xs[i]:
                return ys[i]
            t = (x - xs[i]) / (xs[i + 1] - xs[i])
            return ys[i] + t * (ys[i + 1] - ys[i])
    return ys[-1]


def interp2d(rx: list[float], cy: list[float], z: list[list[float]], r: float, c: float) -> float:
    row_vals = [interp1d(cy, row, c) for row in z]
    return interp1d(rx, row_vals, r)


def eval_unified_pedal_demand(rpm: float, ped_pct: float, l2: dict) -> float:
    """Continuous, smooth, dent-free driver-demand surface f(rpm, ped_pct) -> [0..100%].

    Evaluated on each map's OWN (rpm_ax, ped_ax) so Normal (0x74260) and Sport (0x74271)
    produce the exact same torque demand everywhere.
    - 0% pedal = 0% demand (preserves FD3E.12 idle/fuel-cut gate).
    - 100% pedal = 100% demand.
    - Smooth progressive curve using ~80-85% of pedal travel (doubling modulation vs stock 37%).
    - Proportional low-RPM support (<=1200 rpm) so 800-1000 rpm pull-away & slow rolls feel
      confident (stronger than stock moving through ~20% travel) without stock standstill's
      binary 1100 rpm jump.
    - Smooth monotonic high-RPM taper (2400 -> 6800 rpm) staying strictly under L2 monitor 0x7E75C.
    """
    if ped_pct <= 0.0:
        return 0.0
    if ped_pct >= 100.0:
        return 100.0

    # Continuous base progressive curve at 1600-2400 rpm
    # Linear on [60.4%, 80.4%] and naturally <= L2*0.92 so Normal (0x74260) & Sport (0x74271) match within <0.6%!
    base_x = [0.0, 0.4, 2.4, 5.1,  7.5, 10.2, 12.5, 14.9, 20.0, 30.2, 40.0, 50.2, 60.4, 70.2, 80.4, 100.0]
    base_y = [0.0, 1.6, 5.2, 10.0, 14.5, 19.2, 23.4, 27.6, 36.2, 52.0, 65.0, 75.5, 84.5, 89.2, 94.0, 100.0]
    base = interp1d(base_x, base_y, ped_pct)

    # Smooth proportional low-RPM lift (strongest at <=600 rpm, fading smoothly to 0 by 1400 rpm)
    # Kept gentle at 0.4% pedal (~7.5% @ 800 rpm vs stock standstill's 21%) so no binary jump,
    # while making 800-1000 rpm pull-aways stronger than stock moving through ~20% travel.
    lift_x = [0.0, 0.4, 2.4, 5.1, 7.5, 10.2, 14.9, 20.0, 30.2, 40.0, 55.0, 100.0]
    lift_600 = [0.0, 9.5, 11.5, 12.5, 12.5, 12.0, 10.5, 9.0, 6.0, 3.0, 0.5, 0.0]
    low_wt = interp1d([0.0, 600.0, 800.0, 1000.0, 1200.0, 1600.0],
                      [1.0, 1.0,   0.62,  0.30,   0.10,   0.0], rpm)
    val = min(100.0, base + low_wt * interp1d(lift_x, lift_600, ped_pct))

    # Smooth monotonic high-RPM taper (2400 -> 6800 rpm), blended linearly back to 100% by full pedal
    hi_scale = interp1d(
        [0.0, 2400.0, 2800.0, 3200.0, 3800.0, 4400.0, 5000.0, 6000.0, 6800.0],
        [1.0, 1.0,    0.94,   0.88,   0.80,   0.73,   0.67,   0.61,   0.58],
        rpm,
    )
    if hi_scale < 1.0:
        if ped_pct <= 40.0:
            eff_s = hi_scale
        else:
            t = (ped_pct - 40.0) / 60.0
            eff_s = hi_scale + (1.0 - hi_scale) * t
        val = min(100.0, val * eff_s)

    # Hard L2 safety envelope for rpm >= 1200 (keeps >= 2% or 10% headroom under 0x7E75C)
    if rpm >= 1200.0:
        l2_lim = interp2d(l2["rpm"], l2["ped_pct"], l2["z"], rpm, ped_pct)
        cap = min(l2_lim * 0.92, l2_lim - 2.0) if l2_lim > 20.0 else l2_lim * 0.88
        val = min(val, max(0.0, cap))

    return val


LIFT_X = [0.0, 0.4, 2.4, 5.1, 7.5, 10.2, 14.9, 20.0, 30.2, 40.0, 60.4, 100.0]


def _pedal_shape(rpm: float, p: float, l2: dict, base: float, lift: float, lo: float, hi: float,
                 blend_y: list[float] | None = None) -> float:
    """base + launch lift, faded with rpm (lo = light pedal, hi = from half pedal up), kept under the L2 monitor map 0x7E75C."""
    # Launch lift: full at 800 rpm, gone by 1600, so the request rises when the clutch drags the revs down
    v = base + lift * interp1d([600.0, 800.0, 1000.0, 1200.0, 1600.0], [1.35, 1.0, 0.5, 0.18, 0.0], rpm)
    by = blend_y if blend_y is not None else [0.0, 0.12, 0.42, 0.78, 1.0]
    v *= lo + (hi - lo) * interp1d([14.9, 20.0, 30.2, 40.0, 50.2], by, p)
    c = interp2d(l2["rpm"], l2["ped_pct"], l2["z"], rpm, p)
    return min(v, 100.0, c * 0.88 if c <= 20.0 else min(c * 0.92, c - 2.0) if c <= 60.0 else c - 3.5)


def eval_pedal_demand_v2(rpm: float, ped_pct: float, l2: dict) -> float:
    """v2 driver demand: "same pedal, same share of torque" at any rpm, plus a launch lift below 1600 rpm."""
    if ped_pct <= 0.0:
        return 0.0
    if ped_pct >= 100.0:
        return 100.0
    # One curve for all rpm. Same as v1 up to ~20% pedal, stronger in the middle, flat near the end.
    # High-rpm fade (lo) tapers smoothly underneath the L2 ceiling 0x7E75C so there is no flat-then-surge knee.
    return _pedal_shape(
        rpm, ped_pct, l2,
        base=interp1d([0.0, 0.4, 2.4, 5.1, 7.5, 10.2, 12.5, 14.9, 20.0, 30.2, 40.0, 50.2, 60.4, 80.4, 100.0],
                      [0.0, 1.6, 5.0, 9.6, 14.5, 20.0, 24.8, 29.8, 40.5, 60.0, 75.5, 87.0, 94.5, 99.3, 100.0], ped_pct),
        lift=interp1d(LIFT_X, [0.0, 6.0, 11.0, 14.0, 16.0, 17.0, 17.0, 15.0, 10.0, 5.0, 1.0, 0.0], ped_pct),
        lo=interp1d([2500.0, 4000.0, 5000.0, 6000.0, 6800.0], [1.0, 0.87, 0.74, 0.56, 0.44], rpm),
        hi=interp1d([2500.0, 4000.0, 6800.0], [1.0, 0.97, 0.92], rpm),
        blend_y=[0.0, 0.12, 0.42, 0.78, 1.0])


def eval_pedal_demand_v2_sport(rpm: float, ped_pct: float, l2: dict) -> float:
    """v2 Sport: shorter pedal, nearly full torque around half travel, tapered smoothly under L2 at high rpm."""
    if ped_pct <= 0.0:
        return 0.0
    if ped_pct >= 100.0:
        return 100.0
    return _pedal_shape(
        rpm, ped_pct, l2,
        base=interp1d([0.0, 0.4, 2.4, 5.1, 7.5, 10.2, 12.5, 14.9, 20.0, 30.2, 40.0, 50.2, 60.4, 80.4, 100.0],
                      [0.0, 1.8, 7.0, 14.0, 21.0, 29.0, 35.5, 42.0, 55.0, 76.0, 89.0, 96.0, 98.5, 99.5, 100.0], ped_pct),
        lift=interp1d(LIFT_X, [0.0, 6.0, 11.0, 14.0, 16.0, 17.0, 17.0, 15.0, 9.0, 4.0, 0.0, 0.0], ped_pct),
        lo=interp1d([2500.0, 3200.0, 3800.0, 4400.0, 5000.0, 6000.0, 6800.0],
                    [1.0,    0.85,   0.73,   0.63,   0.54,   0.405,  0.32], rpm),
        hi=interp1d([2500.0, 4000.0, 6800.0], [1.0, 0.97, 0.93], rpm),
        blend_y=[0.0, 0.10, 0.36, 0.72, 1.0])


def eval_pedal_demand_v3(rpm: float, ped_pct: float, l2: dict) -> float:
    """v3 Normal: softer byte-1 launch step (+3 Nm vs +8.5 Nm) and lower light-pedal rpm slope, keeping 10-25% pull-away strong."""
    if ped_pct <= 0.0:
        return 0.0
    if ped_pct >= 100.0:
        return 100.0
    return _pedal_shape(
        rpm, ped_pct, l2,
        base=interp1d([0.0, 0.4, 2.4, 5.1, 7.5, 10.2, 12.5, 14.9, 20.0, 30.2, 40.0, 50.2, 60.4, 80.4, 100.0],
                      [0.0, 1.3, 4.6, 9.2, 14.2, 19.8, 24.8, 29.8, 40.5, 60.0, 75.5, 87.0, 94.5, 99.3, 100.0], ped_pct),
        lift=interp1d(LIFT_X, [0.0, 1.4, 4.5, 8.5, 11.5, 13.5, 14.5, 13.5, 9.5, 5.0, 1.0, 0.0], ped_pct),
        lo=interp1d([2500.0, 4000.0, 5000.0, 6000.0, 6800.0], [1.0, 0.87, 0.74, 0.56, 0.44], rpm),
        hi=interp1d([2500.0, 4000.0, 6800.0], [1.0, 0.97, 0.92], rpm),
        blend_y=[0.0, 0.12, 0.42, 0.78, 1.0])


def eval_pedal_demand_v3_sport(rpm: float, ped_pct: float, l2: dict) -> float:
    """v3 Sport: same softer byte-1 step and lower light-pedal rpm slope, with Sport's shorter mid-pedal travel."""
    if ped_pct <= 0.0:
        return 0.0
    if ped_pct >= 100.0:
        return 100.0
    return _pedal_shape(
        rpm, ped_pct, l2,
        base=interp1d([0.0, 0.4, 2.4, 5.1, 7.5, 10.2, 12.5, 14.9, 20.0, 30.2, 40.0, 50.2, 60.4, 80.4, 100.0],
                      [0.0, 1.5, 6.2, 13.2, 20.5, 28.5, 35.5, 42.0, 55.0, 76.0, 89.0, 96.0, 98.5, 99.5, 100.0], ped_pct),
        lift=interp1d(LIFT_X, [0.0, 1.6, 5.0, 9.0, 12.0, 14.0, 15.0, 13.5, 9.0, 4.0, 0.0, 0.0], ped_pct),
        lo=interp1d([2500.0, 3200.0, 3800.0, 4400.0, 5000.0, 6000.0, 6800.0],
                    [1.0,    0.85,   0.73,   0.63,   0.54,   0.405,  0.32], rpm),
        hi=interp1d([2500.0, 4000.0, 6800.0], [1.0, 0.97, 0.93], rpm),
        blend_y=[0.0, 0.10, 0.36, 0.72, 1.0])


def _apply_rpm_governor(v: float, rpm: float, ped_pct: float) -> float:
    """Gentle negative-feedback light-pedal RPM taper (>=1200 rpm, cosine fade 5->30% pedal).

    Applied identically to Standstill and Moving so there is zero speed-dependent pedal switch,
    neutral 2000 rpm holds rock-steady (dT/dRPM < 0), and hill starts (>=30% pedal or <=1000 rpm)
    keep 100% full torque with <=1.65x smoothness across both Normal and Sport.
    """
    if rpm <= 1000.0 or ped_pct <= 0.0 or ped_pct >= 100.0:
        return v
    gov_rpm = interp1d([1000.0, 1200.0, 1600.0, 2000.0, 2400.0, 3200.0, 4000.0],
                       [1.00,   0.95,   0.80,   0.70,   0.61,   0.52,   0.46], rpm)
    if ped_pct <= 5.0:
        ped_wt = 1.0
    elif ped_pct >= 30.0:
        ped_wt = 0.0
    else:
        t = (ped_pct - 5.0) / 25.0
        ped_wt = 0.5 * (1.0 + math.cos(math.pi * t))
    return v * (1.0 - ped_wt * (1.0 - gov_rpm))


def _v4_normal_shape(rpm: float, ped_pct: float, l2: dict) -> float:
    """v4 Normal curve and launch lift, before the light-pedal rpm factor."""
    return _pedal_shape(
        rpm, ped_pct, l2,
        base=interp1d([0.0, 0.4, 2.4, 5.1, 7.5, 10.2, 12.5, 14.9, 20.0, 30.2, 40.0, 50.2, 60.4, 80.4, 100.0],
                      [0.0, 1.3, 4.7, 9.3, 14.3, 19.8, 24.8, 29.8, 40.5, 60.0, 75.5, 87.0, 94.5, 99.3, 100.0], ped_pct),
        lift=interp1d(LIFT_X, [0.0, 1.4, 7.5, 11.5, 14.0, 15.5, 16.0, 14.5, 9.8, 5.0, 1.0, 0.0], ped_pct),
        lo=interp1d([2500.0, 4000.0, 5000.0, 6000.0, 6800.0], [1.0, 0.87, 0.74, 0.56, 0.44], rpm),
        hi=interp1d([2500.0, 4000.0, 6800.0], [1.0, 0.97, 0.92], rpm),
        blend_y=[0.0, 0.12, 0.42, 0.78, 1.0])


def eval_pedal_demand_v4(rpm: float, ped_pct: float, l2: dict) -> float:
    """v4 Normal (unified Standstill == Moving): silky 0.4% touch, half of v2's 2.4-14.9% launch lift, gentle light-pedal RPM governor."""
    if ped_pct <= 0.0:
        return 0.0
    if ped_pct >= 100.0:
        return 100.0
    return _apply_rpm_governor(_v4_normal_shape(rpm, ped_pct, l2), rpm, ped_pct)


def _v4_sport_shape(rpm: float, ped_pct: float, l2: dict) -> float:
    """v4 Sport curve and launch lift, before the light-pedal rpm factor."""
    return _pedal_shape(
        rpm, ped_pct, l2,
        base=interp1d([0.0, 0.4, 2.4, 5.1, 7.5, 10.2, 12.5, 14.9, 20.0, 30.2, 40.0, 50.2, 60.4, 80.4, 100.0],
                      [0.0, 1.5, 6.2, 13.2, 20.5, 28.5, 35.5, 42.0, 55.0, 76.0, 89.0, 96.0, 98.5, 99.5, 100.0], ped_pct),
        lift=interp1d(LIFT_X, [0.0, 1.6, 8.0, 12.0, 14.5, 16.0, 16.5, 14.5, 9.2, 4.0, 0.0, 0.0], ped_pct),
        lo=interp1d([2500.0, 3200.0, 3800.0, 4400.0, 5000.0, 6000.0, 6800.0],
                    [1.0,    0.85,   0.73,   0.63,   0.54,   0.405,  0.32], rpm),
        hi=interp1d([2500.0, 4000.0, 6800.0], [1.0, 0.97, 0.93], rpm),
        blend_y=[0.0, 0.10, 0.36, 0.72, 1.0])


def eval_pedal_demand_v4_sport(rpm: float, ped_pct: float, l2: dict) -> float:
    """v4 Sport (unified Standstill == Moving): smooth first touch, stronger launch lift, gentle light-pedal RPM governor, Sport mid-pedal."""
    if ped_pct <= 0.0:
        return 0.0
    if ped_pct >= 100.0:
        return 100.0
    return _apply_rpm_governor(_v4_sport_shape(rpm, ped_pct, l2), rpm, ped_pct)


# Steeper below 2000 rpm since the parked test of 2026-12-23: with 1.02 / 1.15 at 1200 / 1600 and 0.89 at 2400 the revs had two resting speeds
# (tools/calsim, neutral.spread). The factor at 2000 rpm is unchanged.
V5_GOV_RPM = [1000.0, 1200.0, 1600.0, 2000.0, 2400.0, 2800.0, 3200.0, 4000.0]      # the map has no rows in between
V5_GOV_NORMAL = [1.00, 1.13, 1.27, 0.98, 0.86, 0.81, 0.77, 0.72]
V5_GOV_SPORT = V5_GOV_NORMAL


def _v5_light_pedal(v: float, rpm: float, ped_pct: float, l2: dict, gov: list[float]) -> float:
    """v5 light-pedal rpm factor: full to 8% pedal, gone by 20%.

    Above 1 at 1200-1800 rpm and a mild taper above, so the pedal position where drive begins rises with rpm (a held pedal
    means one speed in neutral) without moving drive deep into the travel as v4 did.
    """
    w = 1.0 if ped_pct <= 8.0 else 0.0 if ped_pct >= 20.0 else 0.5 * (1.0 + math.cos(math.pi * (ped_pct - 8.0) / 12.0))
    v *= 1.0 - w * (1.0 - interp1d(V5_GOV_RPM, gov, rpm))
    c = interp2d(l2["rpm"], l2["ped_pct"], l2["z"], rpm, ped_pct)
    return min(v, 100.0, c * 0.88) if c <= 20.0 else min(v, 100.0)


def eval_pedal_demand_v5(rpm: float, ped_pct: float, l2: dict) -> float:
    """v5 Normal: v4's curve and launch lift, with the milder v5 light-pedal rpm factor (drive begins at 7-8% pedal again)."""
    if ped_pct <= 0.0:
        return 0.0
    if ped_pct >= 100.0:
        return 100.0
    return _v5_light_pedal(_v4_normal_shape(rpm, ped_pct, l2), rpm, ped_pct, l2, V5_GOV_NORMAL)


def eval_pedal_demand_v5_sport(rpm: float, ped_pct: float, l2: dict) -> float:
    """v5 Sport: v4 Sport's curve and launch lift, with the same treatment as v5 Normal."""
    if ped_pct <= 0.0:
        return 0.0
    if ped_pct >= 100.0:
        return 100.0
    return _v5_light_pedal(_v4_sport_shape(rpm, ped_pct, l2), rpm, ped_pct, l2, V5_GOV_SPORT)


# v6: extra share of the torque range (%) at a light pedal, by rpm. Steep below 1600 rpm, so the engine pushes back when the clutch pulls the revs down
# (first-gear starts, ecu/simtec75/custom/v6_study/lab6.py), and slightly less above, so the revs in neutral no longer jump 1000 rpm for half a percent of pedal.
V6_ADD_RPM = [800.0, 1000.0, 1200.0, 1600.0, 2000.0, 2400.0, 2800.0, 3200.0]
V6_ADD = [20.0, 14.0, 7.0, 2.5, -0.5, -1.5, -1.5, 0.0]
V6_ADD_PED = [0.4, 2.4, 5.1, 7.5, 12.5, 14.9, 20.0, 30.2, 40.0]
V6_ADD_WT = [0.0, 0.3, 0.8, 1.0, 1.0, 0.85, 0.5, 0.12, 0.0]


def _v6_light_pedal(v4: float, rpm: float, ped_pct: float, l2: dict) -> float:
    add = interp1d(V6_ADD_RPM, V6_ADD, rpm) * interp1d(V6_ADD_PED, V6_ADD_WT, ped_pct)
    return max(v4, min(v4 + add, 0.9 * interp2d(l2["rpm"], l2["ped_pct"], l2["z"], rpm, ped_pct))) if add > 0 else max(0.0, v4 + add)


def eval_pedal_demand_v6(rpm: float, ped_pct: float, l2: dict) -> float:
    """v6 Normal: v4 with a steeper light-pedal rpm slope at low rpm."""
    return _v6_light_pedal(eval_pedal_demand_v4(rpm, ped_pct, l2), rpm, ped_pct, l2)


def eval_pedal_demand_v6_sport(rpm: float, ped_pct: float, l2: dict) -> float:
    """v6 Sport: the same addition on v4 Sport."""
    return _v6_light_pedal(eval_pedal_demand_v4_sport(rpm, ped_pct, l2), rpm, ped_pct, l2)


# v7: the lightest touch (first pedal column, 0.4 %), share of the torque range (%). Idle control stops at any pedal above 0, so the map has to hold the engine there.
# v4 and v6 asked for too little: the revs settled at 680 (petrol), 100 below idle. v6 values: 3.1 / 3.1 / 2.6 / 2.0 / 1.4. Study: v6_study/light.py
V7_FIRST_RPM = [400.0, 600.0, 800.0, 1000.0, 1200.0]
V7_FIRST = [14.0, 11.0, 5.5, 1.5, 0.5]


def _v7_first_step(v6: float, rpm: float, ped_pct: float) -> float:
    return interp1d(V7_FIRST_RPM, V7_FIRST, rpm) if 0.0 < ped_pct < 1.0 and rpm <= V7_FIRST_RPM[-1] else v6


def eval_pedal_demand_v7(rpm: float, ped_pct: float, l2: dict) -> float:
    """v7 Normal: v6 with a fuller first pedal step below 900 rpm."""
    return _v7_first_step(eval_pedal_demand_v6(rpm, ped_pct, l2), rpm, ped_pct)


def eval_pedal_demand_v7_sport(rpm: float, ped_pct: float, l2: dict) -> float:
    """v7 Sport: the same first step on v6 Sport."""
    return _v7_first_step(eval_pedal_demand_v6_sport(rpm, ped_pct, l2), rpm, ped_pct)


# v8: clean-sheet separation of Moving (long, fine, nearly RPM-flat control >9 km/h) and Standstill
# (<5/9 km/h launch support + neutral RPM governor that beats the -8 Nm VVT dip without v7's 800-rpm cliff).
V8_PED_AX = [0.0, 0.392157, 2.352941, 5.098039, 7.450980, 10.196078, 12.549020, 14.901961,
             20.0, 30.196078, 40.0, 50.196078, 60.392157, 70.196078, 80.392157, 100.0]
V8_NORM_CURVE  = [0.0, 0.9, 4.6, 9.8, 14.4, 19.8, 24.4, 29.0, 38.5, 54.5, 68.0, 79.5, 88.5, 94.5, 98.0, 100.0]
V8_SPORT_CURVE = [0.0, 1.2, 6.2, 13.0, 19.2, 26.2, 32.0, 37.8, 49.0, 67.0, 81.0, 91.0, 97.0, 99.5, 100.0, 100.0]


def _v8_clamp_l2(val: float, rpm: float, ped_pct: float, l2: dict) -> float:
    ceil = interp2d(l2["rpm"], l2["ped_pct"], l2["z"], max(rpm, 400.0), ped_pct)
    if ceil > 0.0:
        cap = ceil * 0.88 if ceil <= 20.0 else min(ceil * 0.92, ceil - 2.0) if ceil <= 60.0 else ceil - 2.0
        val = min(val, cap)
    return max(0.0, min(100.0, val))


def _v8_moving_shape(curve: list[float], rpm: float, ped_pct: float, l2: dict,
                     taper_3800: float = 0.22, boost_800: float = 5.0, boost_1000: float = 2.0) -> float:
    if ped_pct <= 0.0:
        return 0.0
    if ped_pct >= 100.0:
        return 100.0
    b = interp1d(V8_PED_AX, curve, ped_pct)
    rf = max(0.0, min(1.0, (rpm - 800.0) / 3000.0))
    val = b * (1.0 - rf * taper_3800 * ((1.0 - b / 100.0) ** 1.2))
    # Above 2400 rpm, smoothly taper light/mid pedal so the curve stays naturally below the
    # falling Level-2 ceiling at 3200..6800 rpm without ever hitting a sharp clip knee.
    if rpm > 2400.0:
        hi_s = interp1d([2400.0, 3200.0, 3800.0, 4400.0, 5000.0, 6000.0, 6800.0],
                        [1.00, 0.88, 0.74, 0.62, 0.50, 0.36, 0.28], rpm)
        w_hi = max(0.0, 1.0 - (ped_pct / 100.0)) ** 1.1
        val = val * (1.0 - w_hi * (1.0 - hi_s))
    if rpm <= 1200.0 and (boost_800 > 0.0 or boost_1000 > 0.0):
        rb = interp1d([400.0, 800.0, 1000.0, 1200.0], [boost_800, boost_800, boost_1000, 0.0], rpm)
        pb = interp1d([0.0, 0.4, 2.4, 5.1, 10.2, 20.0, 40.0, 100.0],
                      [0.0, 0.04, 0.35, 0.75, 1.0, 0.75, 0.25, 0.0], ped_pct)
        val += rb * pb
    return _v8_clamp_l2(val, rpm, ped_pct, l2)


def _v8_standstill_shape(moving_val: float, rpm: float, ped_pct: float, l2: dict,
                         b800: float = 30.0, b1000: float = 15.0, b1200: float = 4.0,
                         pb_ax: list[float] | None = None, pb_vals: list[float] | None = None) -> float:
    if ped_pct <= 0.0:
        return 0.0
    if ped_pct >= 100.0:
        return 100.0
    pb_lo = interp1d(
        pb_ax or [0.0, 0.4, 2.4, 5.1, 10.2, 15.0, 25.0, 50.0, 100.0],
        pb_vals or [0.0, 0.04, 0.28, 0.68, 0.95, 1.0, 0.80, 0.30, 0.0],
        ped_pct,
    )
    rb_lo = interp1d([400.0, 800.0, 1000.0, 1200.0, 1600.0],
                     [b800, b800, b1000, b1200, 0.0], rpm)
    # Smoothly decaying governor weight across pedal (strong 1600-2400 rpm slope so both Normal & Sport pass real-firmware parked hold)
    pf_hi = max(0.0, 1.0 - (ped_pct / 100.0)) ** 1.05
    rf_hi = interp1d([800.0, 1000.0, 1200.0, 1600.0, 2000.0, 2400.0, 2800.0, 3200.0, 3800.0],
                     [0.0, 0.0, 0.08, 0.36, 0.74, 0.90, 0.91, 0.91, 0.91], rpm)
    val = moving_val * (1.0 - rf_hi * pf_hi) + rb_lo * pb_lo
    return _v8_clamp_l2(val, rpm, ped_pct, l2)


V10_STANDSTILL_PB_AX = [0.0, 0.4, 2.4, 5.1, 7.5, 10.2, 15.0, 25.0, 50.0, 100.0]
# Soften 0.4-5.1% crawl zone (60% of <7.5 km/h 1st-gear traffic crawl in 1608_v9) close to Moving while blending smoothly back to full launch support by 10-15% (knee <=1.31x).
V10_STANDSTILL_PB_VALS = [0.0, 0.02, 0.08, 0.22, 0.48, 0.78, 1.00, 0.80, 0.30, 0.0]


def eval_pedal_demand_v8_moving(rpm: float, ped_pct: float, l2: dict) -> float:
    """v8 Normal Moving (>9 km/h): long, linear, fine low-speed control with tiny 1-count step and minimal power fade."""
    return _v8_moving_shape(V8_NORM_CURVE, rpm, ped_pct, l2)


def eval_pedal_demand_v8_standstill(rpm: float, ped_pct: float, l2: dict) -> float:
    """v8 Normal Standstill (<5/9 km/h): gentle 1-count touch, strong 800-1000 rpm launch assist, clean neutral RPM governor."""
    return _v8_standstill_shape(eval_pedal_demand_v8_moving(rpm, ped_pct, l2), rpm, ped_pct, l2)


def eval_pedal_demand_v8_sport_moving(rpm: float, ped_pct: float, l2: dict) -> float:
    """v8 Sport Moving: ~1.3x punchier initial travel than Normal, reaching full torque around ~70% pedal."""
    return max(eval_pedal_demand_v8_moving(rpm, ped_pct, l2),
               _v8_moving_shape(V8_SPORT_CURVE, rpm, ped_pct, l2))


def eval_pedal_demand_v8_sport_standstill(rpm: float, ped_pct: float, l2: dict) -> float:
    """v8 Sport Standstill: punchier standstill governor staying >= Normal Standstill everywhere."""
    return max(eval_pedal_demand_v8_standstill(rpm, ped_pct, l2),
               _v8_standstill_shape(eval_pedal_demand_v8_sport_moving(rpm, ped_pct, l2), rpm, ped_pct, l2))


def eval_pedal_demand_v10_standstill(rpm: float, ped_pct: float, l2: dict) -> float:
    """v10 Normal Standstill (<7/9 km/h): calm 0.4-5.1% 1st-gear traffic crawl near Moving, smoothly ramping into full launch support by 10-15%."""
    return _v8_standstill_shape(
        eval_pedal_demand_v8_moving(rpm, ped_pct, l2), rpm, ped_pct, l2,
        pb_ax=V10_STANDSTILL_PB_AX, pb_vals=V10_STANDSTILL_PB_VALS,
    )


def eval_pedal_demand_v10_sport_standstill(rpm: float, ped_pct: float, l2: dict) -> float:
    """v10 Sport Standstill: same calm 0.4-5.1% crawl softening, staying >= Normal Standstill everywhere."""
    return max(
        eval_pedal_demand_v10_standstill(rpm, ped_pct, l2),
        _v8_standstill_shape(
            eval_pedal_demand_v8_sport_moving(rpm, ped_pct, l2), rpm, ped_pct, l2,
            pb_ax=V10_STANDSTILL_PB_AX, pb_vals=V10_STANDSTILL_PB_VALS,
        ),
    )


@dataclass(frozen=True)
class Variant:
    """What differs between the builds; everything else is common."""
    label: str
    diff_name: str
    pedal_demand: Callable[[float, float, dict], float]
    fc_delay: int                # 0x7D600, gears 1-6, 10 ms units
    fc_delay_reason: str
    reserve_ect_wt: list[int]    # 0x780FA, weights at -30 -20 -10 0 20 40 60 90 C, 64 = 1.0x
    reserve_ect_reason: str
    fc_delay_g0: int | None = None  # optional override for col 0 (no gear / clutch in) when same_everywhere=True
    sport_demand: Callable[[float, float, dict], float] | None = None   # None = Sport copies Normal
    standstill_demand: Callable[[float, float, dict], float] | None = None  # None = Standstill copies Moving
    sport_standstill_demand: Callable[[float, float, dict], float] | None = None
    sport_passes: dict[int, tuple[int, list[int]]] | None = None        # ramp map descriptor -> (gear 0, gears 1-5), 10 ms passes
    same_everywhere: bool = False   # neutral uses the 1st-gear ramps and the in-gear fuel-cut delay; one fuel-return rpm with/without A/C
    fc_exit_warm_rpm32: int = 40    # 0x770F5/0x77073 warm row when same_everywhere=True (40 = 1280 rpm)
    fc_exit_warm_ac_rpm32: int | None = None  # None = match fc_exit_warm_rpm32
    flatten_fc_exit_ac_50c: bool = False      # True = also flatten 0x77073 row 4 (50 C A/C on) to fc_exit_warm_ac_rpm32
    oil_idle_floor: tuple[int, ...] = (700, 700, 700, 920, 1020, 1100)  # 0x7D02C at [-30, -20, 105, 120, 130, 140 C] oil
    idle_i_diseng_min: int = -256   # 0x70984, 1/32 Nm (-256 = -8.0 Nm in v1, -320 = -10.0 Nm in v2)
    tipin_z1_passes: int = 2        # 0x922D8: 3 in v2 so (3 * 255) >> 8 = 2 (true 20 ms ramp, not 10 ms)
    gap_fac: tuple[int, ...] = (255, 255, 255, 224, 192, 160, 160, 192, 224, 255, 255, 255)
    normal_passes: dict[int, tuple[int, list[int]]] | None = None
    passes_at_800: dict[int, int] | None = None    # ramp map descriptor -> passes in the 800 rpm row alone (rows 800 992 1216 1504 2016 2400 3008 4000), all gears alike
    passes_by_rpm: dict[int, tuple[int, ...]] | None = None   # ramp map descriptor -> 8 passes across [800, 992, 1216, 1504, 2016, 2400, 3008, 4000] rpm, all gears alike
    no_gear_passes: dict[int, int] | None = None   # ramp map descriptor -> passes in columns 0-2, used while the ECU itself sees no gear. The one exception to "nothing gear-specific"
    idle_i_eng: tuple[int, ...] = (-2611, -1782, -1179, -705, -472, -249, 380, 780, 1050, 1250, 1250, 1250)   # 0x7DC92, 50 Nm/s per 8192, 500..10 rpm above the target, then 10..500 below
    idle_tipin_by_rpm: tuple[int, ...] | None = None
    idle_tipout_by_rpm: tuple[int, ...] | None = None
    z_in_lo_nm: float | None = None
    z_in_hi_nm: float | None = None
    z_out_lo_nm: float | None = None
    z_out_hi_nm: float | None = None
    antistall_pt1: int = 32
    antistall_lo_ratio: int = 6554
    alt_filt: tuple[int, int] | None = None      # (0x7054C dn, 0x7054E up) alternator load voltage filter (GM 2011 XA: 6554, 328)
    idle_res_scale: float = 1.25                 # 0x7DB62 scale (1.0 = stock 6.0-10.0 Nm & stock 0x780FA coolant weight)
    ac_pullaway_end_kmh: int | None = None       # 0x7044E: speed where standstill >40% A/C cutout ends (stock 3 km/h)
    ac_rpm32_max: int | None = None              # 0x7026A: max rpm/32 to engage a stopped A/C clutch (stock 185 = 5920 rpm)
    standstill_launch_assist: bool = False       # True when standstill map adds low-rpm launch support above moving map (<5/9 km/h)
    fc_reentry_mode2: tuple[int, ...] = (0x2088, 0x1040)
    fc_reentry_cancel_grad: int | None = None     # 0x709F0, s8, 32 rpm/s per unit: staged return ends at once when rpm falls at least this fast
    fc_rpm_offset_rows: tuple[int, ...] | None = None
    ignpath_blend_dn_flare: int | None = None
    ignpath_blend_dn_idle: int | None = None
    ignpath_blend_dn_reserve: int | None = None  # 0x70594, spark hand-over while a reserve is active or fuel is cut
    reserve_kmh: tuple[int, int] | None = None    # (0x7045E, 0x7045D): air reserve E596 comes in below / goes above, km/h
    reserve_from_nm: float | None = None          # 0x74806: from about 1100 rpm up the reserve only starts above this torque request, Nm indicated (stock: full from 10)
    reserve_fade: tuple[int, int] | None = None   # (0x705A8, 0x705AA): fade-in / fade-out step per 20 ms; None = stock (0.4 s / 4 s)
    tipin_ped_fac_z12: tuple[int, int, int, int] = (255, 255, 255, 255)   # 0x92344/0x92350, passes x n/256 at 0 / 14 / 30 / 60 % pedal
    tipin_ped_fac_z3: tuple[int, int, int, int] = (255, 255, 255, 255)    # 0x9235C, the same for zone 3
    tipin_ped_fac_fast: tuple[tuple[int, int], tuple[int, int]] | None = None   # ((zones 1+2 at 30, 60 % pedal), (zone 3 at 30, 60 %)), from 2016 rpm up only; 255 at 800 rpm
    starter_keyoff: int | None = None      # 0x7075A, 10 ms: least cranking time once a start was asked for, even if the key is let go
    starter_lockout: int | None = None     # 0x7033D, 10 ms: no new cranking for this long after a failed one
    cruise_tap: tuple[int, int] | None = None     # (0x708AA, 0x70894) km/h x 128: step per click, furthest target from the real speed
    cruise_ramp_tapup_t: tuple[int, ...] | None = None   # 0x75210 (desc 0x90CFE): 5x u8 time scale at [0, 0.5, 1.2, 2.1, 5.0] s for tap+/accel
    cruise_ramp_resume_t: tuple[int, ...] | None = None  # 0x77200 (desc 0x90CF6): 5x u8 time scale at [0, 0.5, 1.2, 2.1, 5.0] s for Resume
    cruise_demand_rate: int | None = None                # 0x705C6: u16 max cruise demand slew per 100 ms (stock 1638 = 5.0%)
    cruise_i_init_scale: float | None = None             # 0x75F8A (desc 0x90CC6): uniform scale on 10x4 manual engagement integral seed
    fc_cyl_masks: tuple[int, ...] | None = None          # 0x7194A (9x u16): 8-event injection-skip bitmasks indexed by 0..8 (ESP / soft revlim)
    strict_no_gear_specific: bool = False
    verify_neutral_stability: bool = False
    custom_cooling: bool = True         # True = 96 C lower-opening thermostat fan/afterrun; False = stock 105 C fan curves
    overheat_protection: str = "96c"    # "96c" (105.75 C tstat / 111.9 C AC / 119.25 C OLS), "stock_tstat" (111.75 C tstat / 115.1 C AC / 119.25 C OLS), or "off" (stock)
    custom_ols: bool = True             # True = 7,500 km / 180-day Oil Life System; False = stock 35,000 km / 720-day OLS
    knk_adapt_decay: int | None = None              # 0x701BF: NVM key-off knock-adapt decay counts (stock 3 = +1.125 deg/save; 0 = remember across trips)
    knk_cell_adapt_adv: tuple[int, ...] | None = None  # 0x7C884 (6x u16 at [512,832,2112,3488,4992,6016] rpm): advance recovery rate /256 per knock-free firing
    ign_base_retard_counts: dict[int, dict[int, int]] | None = None  # row_idx (0..15) -> {col_idx (0..11): counts to subtract} applied equally to all 4 cam corner maps 0x76164/224/2E4/3A4
    va_ign_temp_base_w: bool = False    # True = copy GM 2010-2011 Z16XER VA58301A hot-IAT negative spark weight map 0x765CC (8x6 u8)
    va_ign_temp_axis_and_opt_w: bool = False  # True = also copy VA58301A shared load axis 0x743F0 [13,26,37,48,61,68] & matching 0x76CBC opt-neg weight (fixes v11/v12 1-col axis shift!)
    fc_reentry_tags_aligned: bool = False     # True = align 0x71976/80/86 staged overrun fuel-cut upper-nibble tags (1,3,5) with monotonic 0x7194A masks
    fc_fastfall: tuple[int, int] | None = None  # (0x70275 c_fc_fastfall_rpm32, 0x709ED c_fc_fastfall_grad s8): GM 2010 VA58301A (36=1152 rpm, -19=-608 rpm/s)
    lam_dly_cat_age_max: int | None = None    # 0x7011A c_lam_dly_adapt_cat_age_max: GM 2010 Euro-4 VA58301A = 24 (stock 64)
    rolling_idle_kmh: tuple[int, ...] | None = None   # 0x74485 (6x u8 after length byte 0x74484=6): speed breakpoints for rolling idle floor 0x91F6A
    rolling_idle_rpm: tuple[int, ...] | None = None   # 0x7D038 (6x u16): rolling idle floor target rpm (descriptor 0x91F6A; stock inactive 255)
    ex_vvt_min_raw_by_row: dict[int, int] | None = None  # row_idx (0..3 only) -> min u8 raw in m_cam_ex_base_warm (0x7560D, park=171, 0.375 deg/count)
    cam_fl_pedal_thr: int | None = None               # 0x7513F (16x u8, desc 0x91D02): full-load 1D VVT pedal threshold (stock 243 = 95.3%)

    @property
    def out_cal(self) -> Path:
        return CUSTOM_DIR / f"out/SA58300A_custom_{self.label}.dr"

    @property
    def diff_md(self) -> Path:
        return CUSTOM_DIR / self.diff_name

    @property
    def compare_html(self) -> Path:
        return CUSTOM_DIR / f"compare_{self.label}.html"


VARIANTS = {
    "v1": Variant(
        "v1", "DIFF.md", eval_unified_pedal_demand,
        25, "Shorten in-gear fuel-cut delay (0.90 s -> 0.25 s) to reduce slow rev drop & narrow A/C off-vs-on difference",
        [102, 94, 86, 78, 72, 68, 66, 64],
        "Scale cold reserve multiplier down (2.0x->1.6x at -30 C, 1.0x warm unchanged) to offset the +25% map; "
        "only exact at -30 C, the reserve is still +8% at 0 C, +14% at 20 C, +21% at 40 C (fixed in v2)"),
    "v2": Variant(
        "v2", "DIFF_v2.md", eval_pedal_demand_v2,
        45, "Halve in-gear fuel-cut delay (0.90 s -> 0.45 s), the value GM uses in the 2010-2011 Z16XER files (VA/VD/VF/XA)",
        [102, 92, 82, 72, 63, 56, 54, 64],
        "Stock weight / 1.25 up to 60 C, so the +25% reserve map gives the stock cold idle reserve; 1.0x at 90 C keeps the warm gain",
        sport_demand=eval_pedal_demand_v2_sport,
        # Zone 2 (the pushed -> pulling change-over) stays a real ramp: a 0 there would bring the jolt back.
        # Tip-in Z1 = 3 so (3 * 255) >> 8 = 2 (true 20 ms ramp after 0d1538's truncating u8 multiply).
        sport_passes={0x92454: (3, [3] * 5), 0x92460: (6, [6] * 5), 0x9246C: (6, [6] * 5),
                      0x92490: (6, [6] * 5), 0x92484: (8, [8] * 5), 0x92478: (10, [10] * 5)},
        same_everywhere=True,
        fc_exit_warm_rpm32=40,  # 1280 rpm in all gears, A/C on and off (entry ~1568-1664 rpm)
        oil_idle_floor=(700, 700, 700, 780, 960, 1100),
        idle_i_diseng_min=-320,  # -10.0 Nm: cuts stock -40 Nm wind-up by 75% while keeping margin for cold A/C (-5.9 Nm observed)
        tipin_z1_passes=3),
    "v3": Variant(
        "v3", "DIFF_v3.md", eval_pedal_demand_v3,
        45, "Halve in-gear fuel-cut delay (0.90 s -> 0.45 s), the value GM uses in the 2010-2011 Z16XER files (VA/VD/VF/XA)",
        [102, 92, 82, 72, 63, 56, 54, 64],
        "Stock weight / 1.25 up to 60 C, so the +25% reserve map gives the stock cold idle reserve; 1.0x at 90 C keeps the warm gain",
        sport_demand=eval_pedal_demand_v3_sport,
        normal_passes={
            0x922D8: (3, [3] * 5),   # tip-in Z1: 20 ms effective after >>8 trunc
            0x922E4: (10, [10] * 5), # tip-in Z2: 90 ms effective, gentler lash crossing than v2 (70 ms)
            0x922F0: (12, [12] * 5), # tip-in Z3: 110 ms effective
            0x92380: (10, [10] * 5), # tip-out Z3: 100 ms fast unload above +10 Nm
            0x92374: (16, [16] * 5), # tip-out Z2: 160 ms cushioned zero-crossing (~107 Nm/s vs v2 423-448 Nm/s)
            0x92368: (10, [10] * 5), # tip-out Z1: 100 ms clean transition below -8 Nm
        },
        sport_passes={
            0x92454: (3, [3] * 5),
            0x92460: (7, [7] * 5),
            0x9246C: (6, [6] * 5),
            0x92490: (6, [6] * 5),
            0x92484: (12, [12] * 5),
            0x92478: (8, [8] * 5),
        },
        same_everywhere=True,
        fc_exit_warm_rpm32=38,  # 1216 rpm uniform across all gears & neutral, A/C off (+114 rpm below E740=1330 rpm)
        fc_exit_warm_ac_rpm32=40,  # 1280 rpm uniform across all gears & neutral, A/C on (50 C & 80 C flat; +120 rpm below E740=1400 rpm)
        flatten_fc_exit_ac_50c=True,
        oil_idle_floor=(700, 700, 700, 780, 960, 1100),
        idle_i_diseng_min=-320,
        tipin_z1_passes=3,
        gap_fac=(255, 255, 224, 160, 112, 80, 80, 112, 160, 224, 255, 255),
        idle_tipin_by_rpm=(20, 40, 120, 120, 120, 120, 120, 120),
        idle_tipout_by_rpm=(40, 60, 80, 90, 90, 90, 90, 90),
        z_out_lo_nm=-8.0,
        z_out_hi_nm=10.0,
        antistall_pt1=8,  # tau = 1.28 s at 40 ms (4x slower than v2, 2.7x faster than stock)
        fc_reentry_mode2=(0x5089, 0x4040),  # Z16XER-native SA58300A masks: 5/8 -> 7/8 -> 8/8 firing
        fc_rpm_offset_rows=(800, 800, 700, 600, 550, 550),  # uniform across all gears/neutral using stock Z16XER 3rd-5th values
        ignpath_blend_dn_flare=6554,  # 100 ms linear sweep (vs 10 ms instant cliff)
        ignpath_blend_dn_idle=819,    # 800 ms gentle idle-entry spark blend (vs 500 ms)
        strict_no_gear_specific=True),
    "v4": Variant(
        "v4", "DIFF_v4.md", eval_pedal_demand_v4,
        45, "Halve in-gear fuel-cut delay (0.90 s -> 0.45 s), the value GM uses in the 2010-2011 Z16XER files (VA/VD/VF/XA)",
        [102, 92, 82, 72, 63, 56, 54, 64],
        "Stock weight / 1.25 up to 60 C, so the +25% reserve map gives the stock cold idle reserve; 1.0x at 90 C keeps the warm gain",
        sport_demand=eval_pedal_demand_v4_sport,
        normal_passes={
            0x922D8: (9, [9] * 5),   # tip-in Z1: 80 ms effective after >>8 trunc (4x smoother fuel-cut exit than v3's 20 ms)
            0x922E4: (14, [14] * 5), # tip-in Z2: 130 ms effective lash take-up (gentler than v3's 90 ms)
            0x922F0: (12, [12] * 5), # tip-in Z3: 110 ms effective (crisp positive acceleration)
            0x92380: (8, [8] * 5),   # tip-out Z3: 80 ms fast unload above +10 Nm (cuts clutch-in rev flare)
            0x92374: (18, [18] * 5), # tip-out Z2: 180 ms cushioned zero-crossing (+10..-8 Nm, ~100 Nm/s)
            0x92368: (21, [21] * 5), # tip-out Z1: 210 ms smooth roll into engine braking (-8..-25 Nm, 2.1x smoother than v3's 100 ms slam)
        },
        sport_passes={
            0x92454: (6, [6] * 5),
            0x92460: (10, [10] * 5),
            0x9246C: (8, [8] * 5),
            0x92490: (6, [6] * 5),
            0x92484: (14, [14] * 5),
            0x92478: (16, [16] * 5),
        },
        same_everywhere=True,
        fc_exit_warm_rpm32=38,  # 1216 rpm uniform across all gears & neutral, A/C off (+114 rpm below E740=1330 rpm)
        fc_exit_warm_ac_rpm32=40,  # 1280 rpm uniform across all gears & neutral, A/C on (50 C & 80 C flat; +120 rpm below E740=1400 rpm)
        flatten_fc_exit_ac_50c=True,
        oil_idle_floor=(700, 700, 700, 780, 960, 1100),
        idle_i_diseng_min=-320,
        tipin_z1_passes=9,
        gap_fac=(255, 255, 224, 160, 112, 80, 80, 112, 160, 224, 255, 255),
        idle_tipin_by_rpm=(20, 40, 120, 120, 120, 120, 120, 120),
        idle_tipout_by_rpm=(35, 50, 65, 75, 75, 75, 75, 75),
        z_out_lo_nm=-8.0,
        z_out_hi_nm=10.0,
        antistall_pt1=14,  # tau = 0.73 s at 40 ms (1.75x quicker catch than v3, 2.3x calmer than v2)
        fc_reentry_mode2=(0x2069, 0x5089, 0x4040),  # Z16XER-native 3-stage return: 4/8 -> 5/8 -> 7/8 -> 8/8 firing
        fc_rpm_offset_rows=(800, 800, 700, 600, 550, 550),
        ignpath_blend_dn_flare=13107,  # ~50 ms sweep (5x softer than stock 10 ms, half of v3's 100 ms to cut upshift flare)
        ignpath_blend_dn_idle=1092,    # ~600 ms sweep (gentler than stock 500 ms, tighter than v3's 800 ms)
        strict_no_gear_specific=True,
        verify_neutral_stability=True),
}
VARIANTS["v5"] = replace(
    VARIANTS["v4"], label="v5", diff_name="DIFF_v5.md",
    pedal_demand=eval_pedal_demand_v5, sport_demand=eval_pedal_demand_v5_sport,
    normal_passes=VARIANTS["v4"].normal_passes | {
        # Z1 (0x922D8) stays 9: shortening it brings back v3's kick out of fuel cut and gains no time (v5_study/jumpy.py)
        0x922E4: (10, [10] * 5),  # tip-in Z2: 90 ms effective lash take-up (v4 130 ms)
        0x922F0: (24, [24] * 5),  # tip-in Z3: 230 ms effective (v4 110 ms), so torque no longer rushes in after the slow part
    },
    sport_passes=VARIANTS["v4"].sport_passes | {
        0x92460: (8, [8] * 5),    # tip-in Z2: 70 ms effective (v4 90 ms)
        0x9246C: (20, [20] * 5),  # tip-in Z3: 190 ms effective (v4 70 ms)
    },
    tipin_ped_fac_z12=(255, 255, 170, 90),   # zones 1+2 170 ms on a light press, about 60 ms at 60% pedal
    tipin_ped_fac_z3=(255, 255, 255, 128),   # zone 3 back to v2's and v4's 12 passes at 60% pedal, for downshift blips (tools/calsim, blip.*)
    reserve_kmh=(11, 13),        # covers rolling starts in 1st (stock and v1-v4: 3 / 7)
    reserve_from_nm=36,          # none while just holding revs in neutral: there it swings the exhaust cam and drags the revs down (2026-12-23)
    reserve_fade=(1311, 1311),   # 1 s in and out (stock 0.4 s in, 4 s out)
    ignpath_blend_dn_reserve=1311,  # 0.5 s (stock 1.8 s): spark holds the reserve back as fast as it builds
    fc_reentry_cancel_grad=-25,  # about -800 rpm/s (stock -62 = -2000, hardly ever reached), v5_study/clutch_cut.py
    starter_keyoff=200,          # 2 s: slowest recorded start 0.55 s to 896 rpm; short, because it also pushes a car left in gear
    starter_lockout=200,         # 2 s, GM's own value in TD/TH/TM58103A
    cruise_tap=(10 * 128, 35 * 128))  # 10 km/h per click (owner, 2026-12-22; 5 before), three clicks ahead even if the car lags a little (stock 2 and 20)

VARIANTS["v6"] = replace(
    VARIANTS["v4"], label="v6", diff_name="DIFF_v6.md",       # from v4, not v5
    pedal_demand=eval_pedal_demand_v6, sport_demand=eval_pedal_demand_v6_sport,
    normal_passes=VARIANTS["v4"].normal_passes | {
        0x922E4: (30, [30] * 5),  # tip-in Z2: 290 ms across the driveline slack (v4 130 ms), about 60 Nm/s
        0x922F0: (60, [60] * 5),  # tip-in Z3: 590 ms for the whole zone (v4 110 ms), at most about 160 Nm/s
    },
    sport_passes=VARIANTS["v4"].sport_passes | {
        0x92460: (22, [22] * 5),  # tip-in Z2: 210 ms (v4 90 ms)
        0x9246C: (45, [45] * 5),  # tip-in Z3: 440 ms (v4 70 ms)
    },
    passes_at_800={0x922F0: 30, 0x9246C: 22},
    tipin_ped_fac_fast=((120, 45), (200, 40)),
    **{k: getattr(VARIANTS["v5"], k) for k in ("fc_reentry_cancel_grad", "starter_keyoff", "starter_lockout", "cruise_tap")})

VARIANTS["v7"] = replace(
    VARIANTS["v6"], label="v7", diff_name="DIFF_v7.md",       # reasons and simulations: traces/drives/2026-12-24_0229_v6/findings.md
    pedal_demand=eval_pedal_demand_v7, sport_demand=eval_pedal_demand_v7_sport,
    no_gear_passes={0x922E4: 14, 0x922F0: 12, 0x92460: 10, 0x9246C: 8},   # v4's quick ramps while no gear is seen (zone 1 is the same in v4 and v6)
    gap_fac=(255,) * 12,         # also the last few Nm at full speed: the revs settle about twice as fast in neutral
    idle_i_eng=(-5222, -3564, -2358, -1410, -944, -498, 380, 780, 1050, 1250, 1250, 1250),   # twice as quick above the target, below as v6
    reserve_kmh=(11, 13),        # rolling starts get the reserve too
    reserve_fade=(720, 328))     # in over 1.8 s, as fast as spark takes over (stock 0.4 s gave a 25 Nm bump slowing down in 2nd: v6_study/slowing.py). Out as stock: v5's quick fade-out made the revs swing in neutral

VARIANTS["v8"] = replace(
    VARIANTS["v4"], label="v8", diff_name="DIFF_v8.md",
    pedal_demand=eval_pedal_demand_v8_moving,
    sport_demand=eval_pedal_demand_v8_sport_moving,
    standstill_demand=eval_pedal_demand_v8_standstill,
    sport_standstill_demand=eval_pedal_demand_v8_sport_standstill,
    standstill_launch_assist=True,
    fc_delay=60,
    fc_delay_reason="Balanced 0.60 s fuel-cut delay (between GM 2010 VA/XA 0.45 s and 2007 SA 0.90 s): keeps brief traffic lift-offs on smooth combustion without a delayed >1 s braking drop on long coasts",
    z_in_lo_nm=-5.0,
    z_in_hi_nm=5.0,
    z_out_lo_nm=-8.0,
    z_out_hi_nm=2.0,
    normal_passes=VARIANTS["v4"].normal_passes | {
        0x922D8: (12, [12] * 5),  # tip-in Z1 (<-5 Nm): RPM-shaped via passes_by_rpm (8..12..8 across 800..4000 rpm, all gears equal)
        0x922E4: (18, [18] * 5),  # tip-in Z2 (-5..+5 Nm = 10 Nm narrow slack band): RPM-shaped via passes_by_rpm (12..18..12, all gears equal)
        0x922F0: (16, [16] * 5),  # tip-in Z3 (>+5 Nm, already on power): 150 ms eff crisp drive
        0x92380: (6, [6] * 5),    # tip-out Z3 (>+2 Nm): fast 60 ms unload kills forward push & upshift rev-flare immediately (<=+5 Nm in 50 ms)
        0x92374: (50, [50] * 5),  # tip-out Z2 (+2..-8 Nm = 10 Nm narrow slack band): cushions zero-crossing into engine braking (-33..52% bounce)
        0x92368: (35, [35] * 5),  # tip-out Z1 (<-8 Nm): smooth roll into overrun once gear teeth are seated (L2 verified 0/12 across 8 WOT cases)
    },
    sport_passes=VARIANTS["v4"].sport_passes | {
        0x92454: (9, [9] * 5),    # Sport tip-in Z1: RPM-shaped via passes_by_rpm (6..9..6)
        0x92460: (14, [14] * 5),  # Sport tip-in Z2 (-5..+5 Nm): RPM-shaped via passes_by_rpm (10..14..10)
        0x9246C: (12, [12] * 5),  # Sport tip-in Z3: 110 ms eff
        0x92490: (6, [6] * 5),    # Sport tip-out Z3 (>+2 Nm): same immediate 60 ms unload
        0x92484: (38, [38] * 5),  # Sport tip-out Z2 (+2..-8 Nm): punchier cushioned zero-crossing
        0x92478: (26, [26] * 5),  # Sport tip-out Z1 (<-8 Nm): crisp roll into engine braking
    },
    passes_at_800={0x922F0: 12, 0x9246C: 10},
    passes_by_rpm={
        0x922D8: (8, 10, 12, 12, 12, 10, 8, 8),     # Normal Z1 across [800, 992, 1216, 1504, 2016, 2400, 3008, 4000] rpm
        0x922E4: (12, 15, 18, 18, 18, 14, 12, 12),  # Normal Z2: peak 180 ms in 1216-2016 rpm city traffic, crisp at 800 & 3008-4000 rpm
        0x92454: (6, 8, 9, 9, 9, 8, 6, 6),          # Sport Z1 (stays >= 1 effective pass even at 60% pedal fac 45/256)
        0x92460: (10, 12, 14, 14, 14, 11, 10, 10),  # Sport Z2
    },
    no_gear_passes={0x922D8: 6, 0x922E4: 10, 0x922F0: 8, 0x92454: 6, 0x92460: 8, 0x9246C: 7},
    gap_fac=(255, 255, 224, 180, 140, 112, 112, 140, 180, 224, 255, 255),
    tipin_ped_fac_fast=None,
    tipin_ped_fac_z12=(255, 220, 180, 120),   # smooth 1.00 / 0.86 / 0.70 / 0.47x across all RPMs (no 14->30% cliff or 800->2016 rpm step)
    tipin_ped_fac_z3=(255, 220, 180, 100),    # smooth 1.00 / 0.86 / 0.70 / 0.39x across all RPMs for crisp downshift blips at every RPM
    antistall_pt1=32,             # tau = 0.32 s at 40 ms: eliminates the 1.5 s delayed floor-sink jump-then-drop at standstill
    antistall_lo_ratio=6963,      # 0.85x idle target (~663 rpm warm) instant unfiltered stall catch
    idle_i_eng=(-5222, -3564, -2358, -1410, -944, -498, 380, 780, 1050, 1250, 1250, 1250),
    reserve_kmh=(7, 9),           # covers standstill + rolling 1st starts (<=6.9 km/h), tight 2 km/h hysteresis, transitions cleanly at ~1100 rpm in 1st
    reserve_fade=(720, 1638),     # 1.8 s smooth fade-in (matches spark hand-over), 0.8 s fade-out into Moving (eliminates 1st-gear pull fade)
    fc_reentry_cancel_grad=-25,   # cancel staged return on fast rpm drop (-800 rpm/s, clutch-in braking safety)
    alt_filt=(6554, 328),         # GM 2011 Z16XER XA58301A alternator-load filter (tau 0.1 s down vs 3.3 s stock)
    idle_res_scale=1.0,           # Stock m_idle_reserve (6.0-10.0 Nm) & smooth stock m_idle_reserve_cool (saves ~8-14% warm idle fuel, no 60->90 C jump)
    ac_pullaway_end_kmh=15,       # Keep hard >40% standstill launch A/C-free cleanly through 1st gear (re-engages +1 s after 15 km/h, around 1st->2nd shift)
    ac_rpm32_max=110,             # 3520 rpm max to engage a stopped A/C clutch (cuts peak shock 48.5x -> 17x; already-running A/C stays on; >130 km/h switch-on needs brief clutch dip)
    cruise_tap=(10 * 128, 35 * 128),
    starter_keyoff=None,          # stock on calibration-only file (no clutch-in check on stock program; saved for custom program)
    starter_lockout=None)

VARIANTS["v9"] = replace(
    VARIANTS["v8"], label="v9", diff_name="DIFF_v9.md",
    fc_delay_g0=0,
    fc_delay_reason="Keep v8's 0.60 s fuel-cut delay in gears 1-6 for smooth in-gear lift-offs, but restore stock 0 s in col 0 (no gear / clutch in) so upshifts drop revs cleanly without hang",
    normal_passes=VARIANTS["v8"].normal_passes | {
        0x922D8: (10, [10] * 5),  # tip-in Z1: RPM-shaped via passes_by_rpm (8..10..8 across 800..4000 rpm, all gears equal)
        0x922E4: (15, [15] * 5),  # tip-in Z2 (-5..+5 Nm): RPM-shaped via passes_by_rpm (11..15..11, crisper out of fuel cut)
    },
    sport_passes=VARIANTS["v8"].sport_passes | {
        0x92454: (8, [8] * 5),    # Sport tip-in Z1: RPM-shaped via passes_by_rpm (6..8..6)
        0x92460: (12, [12] * 5),  # Sport tip-in Z2: RPM-shaped via passes_by_rpm (9..12..9)
    },
    passes_by_rpm={
        0x922D8: (8, 9, 10, 10, 10, 9, 8, 8),        # Normal Z1 across [800, 992, 1216, 1504, 2016, 2400, 3008, 4000] rpm
        0x922E4: (11, 13, 15, 15, 15, 12, 11, 11),   # Normal Z2: gentler than v2/v4, ~17% crisper than v8 to clear fuel-cut pause
        0x92454: (6, 7, 8, 8, 8, 7, 6, 6),           # Sport Z1 (stays >= 2 effective passes even at 60% pedal fac 120/256)
        0x92460: (9, 10, 12, 12, 12, 10, 9, 9),      # Sport Z2
    },
    no_gear_passes={
        # Tip-in g0 (same as v8: quick response when no gear is engaged)
        0x922D8: 6, 0x922E4: 10, 0x922F0: 8,
        0x92454: 6, 0x92460: 8, 0x9246C: 7,
        # Tip-out g0 (restored to stock-fast so clutch-in upshifts never hang; gears 1-5 stay 100% identical to v8!)
        0x92380: 0, 0x92374: 0, 0x92368: 5,
        0x92490: 0, 0x92484: 0, 0x92478: 5,
        0x923D4: 0,
    },
    # Keep v8's 112/255 m_tip_gap_factor dip (flattening to 255 only saved 15-35 ms on v8's light-from-cut presses and 0 ms on the manifold-fill plateau while risking steady-foot & lift-off smoothness)
    fc_reentry_mode2=(0x4040,),   # stock 1-step 7/8 return (eliminates v4-v8's 9.4 Nm multi-step drop-back stutter & oscillation in 3rd-gear coast-down)
    ignpath_blend_dn_flare=None,  # stock 65535 (10 ms instant flare spark retard on clutch-in; fixes v8's 6x upshift rev flare)
    # Cruise control smoothing: eliminate tick-0 0->73.5% feed-forward slam on Resume/Tap+ while keeping stock m_cru_ff_pos (zero target overshoot) and 3%/100ms slew (zero steep-hill/crest penalty)
    cruise_ramp_tapup_t=(0, 56, 136, 212, 255),
    cruise_ramp_resume_t=(0, 48, 112, 155, 145),
    cruise_demand_rate=983,       # 3.0%/100 ms (stock 1638 = 5.0%): cuts Tap+ kick 56% and Resume kick 59% with identical 5-8% hill dip & crest recovery
    cruise_i_init_scale=0.60,     # uniform 0.60x on 10x4 engagement integral seed: cuts Resume-from-fuel-cut slam 59% (smoother than factory stock)
    # Fix stock Z16XER out-of-order cylinder-cut mask table 0x7194A (stock skipped 0,1,4,5,1,3,3,7,8 -> deep ESP cuts surged UP from 4/8 to 7/8 firing!)
    # Monotonic 0..8 skipped with balanced rotating masks (keeps Z16XER's 0x00, 0x10, 0x69, 0x6E, 0xFE, 0xFF; no cylinder permanently cut)
    fc_cyl_masks=(0x00, 0x10, 0x42, 0x92, 0x69, 0x6E, 0xBD, 0xFE, 0xFF),
)

VARIANTS["v10"] = replace(
    VARIANTS["v9"], label="v10", diff_name="DIFF_v10.md",
    standstill_demand=eval_pedal_demand_v10_standstill,
    sport_standstill_demand=eval_pedal_demand_v10_sport_standstill,
    # Keep v7-v9's 2x faster subtracting side above target (cuts idle-crawl overshoot), restore positive adding side to stock
    # (removes v2's +52% boost that drove 2nd-gear idle-crawl torque swing: cuts swing 28-37% and rpm swing 44% with zero uphill dip loss).
    idle_i_eng=(-5222, -3564, -2358, -1410, -944, -498, 250, 558, 770, 1045, 1045, 1045),
)

VARIANTS["v10_stock_tstat"] = replace(
    VARIANTS["v10"], label="v10_stock_tstat", diff_name="DIFF_v10_stock_tstat.md",
    custom_cooling=False,
    overheat_protection="off",
    custom_ols=False,
    oil_idle_floor=(700, 700, 700, 700, 900, 1000),  # stock 0x7D02C
)

# v11: surgical 95 RON knock prevention + knock-adaptation persistence on top of v10 (from 2026-12-30_0238_v10 95 RON vs LPG drive).
# RPM axis (0x743F8, 16): [512, 800, 992, 1248, 1504, 1792, 2016, 2304, 2496, 3008, 3808, 4192, 4800, 5408, 6016, 6496]
# Load axis (0x74409, 12): [9, 15, 20, 25, 31, 38, 44, 57, 70, 84, 96, 114]
# Counts subtracted equally from all 4 cam corner base maps (0x76164/224/2E4/3A4); 1 count = 0.375 deg (4 = -1.50 deg, 6 = -2.25 deg).
# Idle (<=992 rpm), light cruise (load<=25), >=4192 rpm, all m_ign_opt_* (L2 reference), and knock sensor thresholds stay 100% stock.
V11_IGN_BASE_RETARD: dict[int, dict[int, int]] = {
    3:  {4: 3, 5: 4, 6: 4, 7: 6, 8: 6, 9: 6, 10: 4},  # 1248 rpm
    4:  {4: 4, 5: 4, 6: 4, 7: 6, 8: 6, 9: 6, 10: 4},  # 1504 rpm
    5:  {4: 4, 5: 4, 6: 4, 7: 6, 8: 6, 9: 6, 10: 4},  # 1792 rpm
    6:  {4: 4, 5: 4, 6: 4, 7: 6, 8: 6, 9: 6, 10: 4},  # 2016 rpm
    7:  {4: 4, 5: 4, 6: 4, 7: 6, 8: 6, 9: 6, 10: 4},  # 2304 rpm
    8:  {4: 2, 5: 3, 6: 4, 7: 6, 8: 6, 9: 6, 10: 4},  # 2496 rpm (medium load tapered)
    9:  {                  7: 4, 8: 6, 9: 6, 10: 4},  # 3008 rpm (high load only; load<=44 had 0/23 knock)
    10: {                        8: 3, 9: 3, 10: 2},  # 3808 rpm (high-load taper; >=4192 rpm had 0/48 knock)
}

VARIANTS["v11"] = replace(
    VARIANTS["v10"], label="v11", diff_name="DIFF_v11.md",
    knk_adapt_decay=0,
    knk_cell_adapt_adv=(6, 6, 4, 3, 2, 2),
    ign_base_retard_counts=V11_IGN_BASE_RETARD,
    va_ign_temp_base_w=True,
)

VARIANTS["v11_stock_tstat"] = replace(
    VARIANTS["v11"], label="v11_stock_tstat", diff_name="DIFF_v11_stock_tstat.md",
    custom_cooling=False,
    overheat_protection="stock_tstat",
    custom_ols=True,
)

# v12: Ford SIM29 (1.6 Ti-VCT) cross-ECU calibration refinements on top of v11 (after 2026-12-30_1733_v11 confirmed 0/1947 knock on 95 RON):
# 1. Rolling idle floor (0x91F6A: speed axis 0x74485 + target 0x7D038): stays 780 rpm up to 7 km/h (parked & 1st-gear crawl untouched),
#    lifts gently to 820 rpm @ 10 km/h and 840 rpm @ 15+ km/h so rolling clutch-in stops catch +56 rpm higher and glide cleanly to 780 rpm.
# 2. Low-RPM warm exhaust VVT trim (0x7560D, rows 0-3 = 512..1248 rpm only; rows 4-15 = 1504..6600 rpm 100% stock):
#    caps retard to <=10.1 deg (raw>=144) at 512-800 rpm, <=15.0 deg (raw>=131) at 992 rpm, <=27.0 deg (raw>=99) at 1248 rpm.
#    Cuts low-RPM tip-in exhaust cam swing (800 rpm: 27.4->0 deg, 992 rpm: 39->15 deg, 1248 rpm: 39->27 deg) while 0ba6f6 auto-retards base spark.
# Note: 0x7513F (m_cam_fl_pedal_thr) stays stock 243 (95.3%): C166 VE/spark simulation proved Opel's 2D part-load VVT map gives +1.2..+2.3% higher VE
# and -0.75..-1.12 deg safer spark below 4000 rpm than the 1D full-load curve (which only gains VE at >=4800 rpm).
V12_EX_VVT_MIN_RAW: dict[int, int] = {
    0: 144,  # 512 rpm:  <= 10.1 deg retard (matches Opel idle/cold maps)
    1: 144,  # 800 rpm:  <= 10.1 deg retard (eliminates 27.4 deg tip-in swing)
    2: 131,  # 992 rpm:  <= 15.0 deg retard (matches Ford 7M51BBC 15.4 deg @ 1000 rpm)
    3: 99,   # 1248 rpm: <= 27.0 deg retard (smooth ramp into stock 39 deg @ 1504+ rpm)
}

VARIANTS["v12"] = replace(
    VARIANTS["v11"], label="v12", diff_name="DIFF_v12.md",
    rolling_idle_kmh=(0, 7, 10, 15, 30, 100),
    rolling_idle_rpm=(780, 780, 820, 840, 840, 840),
    ex_vvt_min_raw_by_row=V12_EX_VVT_MIN_RAW,
)

VARIANTS["v12_stock_tstat"] = replace(
    VARIANTS["v12"], label="v12_stock_tstat", diff_name="DIFF_v12_stock_tstat.md",
    custom_cooling=False,
    overheat_protection="stock_tstat",
    custom_ols=True,
)

# v13: Surgical safety & factory-bugfix polish on top of v12 (every pedal, ramp, idle, VVT, cooling, and 95 RON base-spark
# setting stays byte-for-byte identical to v12):
# 1. Hot-IAT spark-retard load-axis fix (0x743F0 + 0x76CBC from GM 2010 Euro-4 VA58301A): v11/v12 copied VA58301A's 0x765CC
#    weights onto SA58300A's old load axis [26,37,48,61,68,110], shifting every column +1 step too high and zeroing hot-IAT
#    retard up to load 26 (and weakening load 37 — directly matching the 47.2 C IAT load-37 knock logged on 2026-12-30_1836_v12).
#    Copying VA58301A's matched load axis [13,26,37,48,61,68] + matching 0x76CBC aligns all 4 maps on 0x743F0 (both cold/positive
#    maps 0x765FC & 0x76CEC are flat 128 across every cell, so cold timing is 100% unchanged).
# 2. Overrun fuel-cut ramp tags (0x71976=0x1040, 0x71980=0x3089, 0x71986=0x506E): align the 3 upper-nibble pattern tags with
#    v9-v12's reordered monotonic 0x7194A skip masks so the exhaust/cat temp model sees true skip fractions (1, 3, 5 of 8).
# 3. GM 2010 Euro-4 fast-fall fuel-cut rescue (0x70275=36 = 1152 rpm, 0x709ED=-19 = -608 rpm/s, vs stock 992 rpm / -512 rpm/s):
#    cancels/inhibits fuel cut 160 rpm earlier during rapid clutch-in RPM plunges.
# 4. GM 2010 Euro-4 rear-O2 catalyst-aging trim cutoff (0x7011A=24 vs stock 64): stops rear-O2 delay trim learning earlier
#    on aged catalysts so tired cats cannot bias long-term fuel trims (same Euro-4 Z16XER architecture as SA58300A).
VARIANTS["v13"] = replace(
    VARIANTS["v12"], label="v13", diff_name="DIFF_v13.md",
    va_ign_temp_axis_and_opt_w=True,
    fc_reentry_tags_aligned=True,
    fc_fastfall=(36, -19),
    lam_dly_cat_age_max=24,
)

VARIANTS["v13_stock_tstat"] = replace(
    VARIANTS["v13"], label="v13_stock_tstat", diff_name="DIFF_v13_stock_tstat.md",
    custom_cooling=False,
    overheat_protection="stock_tstat",
    custom_ols=True,
)


def build_pedal_map_for_desc(prog: bytes, stock: bytes, desc_addr: int, demand: Callable[[float, float, dict], float]) -> tuple[int, list[int], list[int], list[list[int]]]:
    """Sample eval_unified_pedal_demand onto a descriptor's exact (rpm_ax, ped_ax)."""
    da, rpm_ax, ped_ax = read_pedal_desc(prog, stock, desc_addr)
    ped_pct = [p * 100.0 / 255.0 for p in ped_ax]
    l2 = sv.extract_l2_pedal_map(stock)

    # First evaluate raw continuous surface
    grid_f: list[list[float]] = []
    for rpm in rpm_ax:
        eff_rpm = 400.0 if rpm == 0 else float(rpm)
        row = [demand(eff_rpm, p, l2) for p in ped_pct]
        row[0] = 0.0
        row[-1] = 100.0
        grid_f.append(row)

    # Enforce strict monotonicity along pedal (rising) and RPM (non-increasing for rpm >= 400)
    # so zero dents are mathematically possible anywhere on the surface.
    for r in range(1, len(rpm_ax)):
        for c in range(1, len(ped_ax) - 1):
            if grid_f[r][c] > grid_f[r - 1][c]:
                grid_f[r][c] = grid_f[r - 1][c]
    for r in range(len(rpm_ax)):
        for c in range(1, len(ped_ax)):
            if grid_f[r][c] < grid_f[r][c - 1]:
                grid_f[r][c] = grid_f[r][c - 1]
        grid_f[r][0] = 0.0
        grid_f[r][-1] = 100.0

    grid_u16 = [[min(65535, max(0, int(round(v * 65535.0 / 100.0)))) for v in row] for row in grid_f]
    return da, rpm_ax, ped_ax, grid_u16


def apply_all_edits(p: CalPatcher, prog: bytes, var: Variant):
    stock = p.stock

    # =========================================================================
    # GROUP 1: Pedal ADC deadzones + unified mechanical-feel pedal maps
    # Complaints: E1, E2, E3, E9, E14, E15, E17, E18
    # =========================================================================
    g1 = "1. Pedal Deadzones & Unified Mechanical-Feel Pedal Map"
    p.set_u8(g1, "E2, E3, E4", 0x703F8, 10, "c_ped1_bot_dead",
             "Halve P1 bottom deadzone (235->218 ADC, keeping +18 ADC / 88 mV margin above measured 200 ADC rest)",
             lambda v: f"{v} ADC (zero={52*4+v} ADC)")
    p.set_u8(g1, "E2, E3, E4", 0x703F9, 7, "c_ped2_bot_dead",
             "Halve P2 bottom deadzone (129->111 ADC, aligned with P1/2, +11 ADC margin above measured 100 ADC rest)",
             lambda v: f"{v} ADC (zero={26*4+v} ADC)")
    p.set_u8(g1, "E3, E18", 0x703F6, 172, "c_ped1_top_dead",
             "Reclaim wasted top deadzone (707->748 ADC, keeping 20 ADC margin below measured 768 ADC physical stop)",
             lambda v: f"{v} ADC (full={230*4-v} ADC)")
    p.set_u8(g1, "E3, E18", 0x703F7, 88, "c_ped2_top_dead",
             "Reclaim wasted P2 top deadzone (352->372 ADC, keeping 10 ADC margin below measured 382 ADC stop)",
             lambda v: f"{v} ADC (full={115*4-v} ADC)")

    # Level-2 monitor pedal mirrors (0x73A00-0x73ADD, protected by 0x73EDC) kept in lockstep
    p.set_u16(g1, "E2, E3 (L2 mirror)", 0x73A6A, 217, "c_mon_app1_offset",
              "Keep Level-2 monitor APP1 zero offset aligned with main pedal zero (218 ADC)",
              lambda v: f"{v} ADC")
    p.set_u16(g1, "E2, E3 (L2 mirror)", 0x73A6C, 109, "c_mon_app2_offset",
              "Keep Level-2 monitor APP2 zero offset aligned with main P2 zero (217/2 = 109 ADC)",
              lambda v: f"{v} ADC")
    p.set_u8(g1, "E3, E18 (L2 mirror)", 0x73A53, 123, "c_mon_app1_gain",
             "Rescale Level-2 monitor APP1 gain for wider 530 ADC active span ((748-217)*123/256 = 255)",
             lambda v: f"{v} (/256)")
    p.set_u8(g1, "E3, E18 (L2 mirror)", 0x73A54, 123, "c_mon_app2_gain",
             "Rescale Level-2 monitor APP2 gain to match APP1 (verified max |mon_p1-mon_p2| <= 5 vs 75 tol)",
             lambda v: f"{v} (/128)")

    # Sample the surface onto EACH of the 4 manual maps' OWN descriptor axes
    for daddr, nm in MANUAL_PEDAL_DESCS:
        is_sport = "sport" in nm
        is_stand = "standstill" in nm
        if is_sport:
            fn = (var.sport_standstill_demand if is_stand and var.sport_standstill_demand else var.sport_demand) or var.pedal_demand
        else:
            fn = (var.standstill_demand if is_stand and var.standstill_demand else var.pedal_demand)
        own_sport = is_sport and var.sport_demand is not None
        own_stand = is_stand and (var.sport_standstill_demand is not None if is_sport else var.standstill_demand is not None)
        da, rpm_ax, ped_ax, grid = build_pedal_map_for_desc(prog, stock, daddr, fn)
        flat = [v for row in grid for v in row]
        ax_note = "0x74260 (Normal)" if ped_ax[11] == 128 else ("0x74271 (Sport, own curve)" if own_sport else "0x74271 (Sport, resampled to match Normal)")
        kind_s = "Standstill governor (matches moving <=1000 rpm, tapers >=1200 rpm)" if own_stand else ("Sport: shorter pedal, same torque with less travel" if own_sport else "Unified mechanical-feel curve")
        p.set_u16_array(
            g1, "E1, E2, E3, E9, E17, E18", da, flat, nm,
            f"{kind_s}, sampled onto exact descriptor axes ({rpm_ax[0]}..{rpm_ax[-1]} rpm x {ax_note})",
            f"stock 16x16 map (see {var.diff_name})", f"{'standstill governor' if own_stand else ('Sport' if own_sport else 'unified')} {var.label} 16x16 map ({ax_note})"
        )

    # =========================================================================
    # GROUP 2: Load-change damping (FUN_0d1538, 10 ms) — Normal AND Sport matched!
    # Complaints: E1, E4, E11, E12, E13, E14, E15
    # =========================================================================
    g2 = "2. Load-Change Damping (Tip-In, Lift-Off & Downshift Blips — Normal & Sport)"

    for daddr, nm in [
        (0x92344, "m_tipin_ped_fac_man_1"),
        (0x92350, "m_tipin_ped_fac_man_2"),
        (0x9235C, "m_tipin_ped_fac_man_3"),
    ]:
        da = far_ptr(prog, daddr)
        old_vals = list(stock[da - CAL_BASE:da - CAL_BASE + 16])
        if var.tipin_ped_fac_fast is not None:
            assert [v * 32 for v in stock[far_ptr(prog, daddr + 8) - CAL_BASE + 1:][:4]] == [800, 2016, 3008, 4000], "pedal factor rpm axis moved"
            q30, q60 = var.tipin_ped_fac_fast[daddr == 0x9235C]
            p.set_bytes(g2, "E4, E14, E15", da, [255] * 8 + [255, q30, q30, q30, 255, q60, q60, q60], nm,
                        "Shorten the tip-in at a firm pedal from 2016 rpm up only, so a downshift blip gets through in time; a hard press at low rpm keeps the full, gentle ramp "
                        "(that is where the one-two is worst). All gears alike",
                        f"{old_vals[:4]}..{old_vals[-4:]}", f"at 800 rpm x 1.00; from 2016 rpm x 1.00 / 1.00 / {q30 / 256:.2f} / {q60 / 256:.2f} at 0 / 14 / 30 / 60% pedal")
            continue
        f = var.tipin_ped_fac_z3 if daddr == 0x9235C else var.tipin_ped_fac_z12
        if f != (255,) * 4:
            why = ("Smoothly shorten tip-in zone 3 with pedal depth across all RPMs so brisk presses and downshift blips respond cleanly without a cliff. " if daddr == 0x9235C else
                   "Smoothly shorten tip-in zones 1 and 2 with pedal depth across all RPMs (no 14->30% cliff or 800->2016 rpm jump) so city driving stays cushioned while deeper presses and blips stay responsive. ")
            p.set_bytes(g2, "E14, E15", da, [v for v in f for _ in range(4)], nm,
                        why + "All rpm and all gears alike",
                        f"{old_vals[:4]}..{old_vals[-4:]}", "x " + " / ".join(f"{v / 256:.2f}" for v in f) + " at 0 / 14 / 30 / 60% pedal")
            continue
        p.set_bytes(g2, "E4, E15", da, [255] * 16, nm,
                    "Remove pedal-position slowdown (stock 0.90x at low pedal vs 0.18x at high pedal made small inputs 5x slower)",
                    f"{old_vals[:4]}..{old_vals[-4:]}", "flat 255 (1.00x)")

    rate_da = far_ptr(prog, 0x92444)
    old_rate = list(stock[rate_da - CAL_BASE:rate_da - CAL_BASE + 12])
    p.set_bytes(g2, "E4, E15", rate_da, [255] * 12, "m_tipin_rate_fac",
                "Remove target-rate penalty (stock 121/255 = 47% speed on slow steady presses)",
                str(old_rate), "flat 255 (1.00x)")

    gap_da = far_ptr(prog, 0x9244C)
    old_gap = list(stock[gap_da - CAL_BASE:gap_da - CAL_BASE + 12])
    new_gap = list(var.gap_fac)
    gap_why = "No slowing down near the target: the last few Nm arrive as fast as the rest" if set(new_gap) == {255} else (
        "Keep >=10 Nm steps near full speed while halving +-2..5 Nm oscillation ripples (still 5.3x faster than stock's 15)"
        if new_gap[5] < 160 else
        "Remove 15/255 (6% speed) creep on small torque gaps while keeping subtle final rounding"
    )
    p.set_bytes(g2, "E4, E15", gap_da, new_gap, "m_tipin_gap_fac", gap_why,
                str(old_gap), str(new_gap))

    if var.z_in_lo_nm is not None:
        raw_ilo = 0x8000 + round(var.z_in_lo_nm * 32.0)
        old_zilo = [round((struct.unpack_from("<H", stock, 0xDF6A + 2 * i)[0] - 0x8000) / 32.0, 2) for i in range(8)]
        p.set_u16_array(g2, "E1, E4, E14, E15", 0x7DF6A, [raw_ilo] * 8, "m_damp_tipin_z_lo",
                        f"Set tip-in Zone 1/2 boundary flat at {var.z_in_lo_nm:+.1f} Nm (stock -6..-25 Nm) to start zero-crossing lash cushioning right below zero torque",
                        str(old_zilo) + " Nm", f"[{var.z_in_lo_nm:+.1f}] * 8 Nm")
    if var.z_in_hi_nm is not None:
        raw_ihi = 0x8000 + round(var.z_in_hi_nm * 32.0)
        old_zihi = [round((struct.unpack_from("<H", stock, 0xDF7A + 2 * i)[0] - 0x8000) / 32.0, 2) for i in range(8)]
        p.set_u16_array(g2, "E1, E4, E14, E15", 0x7DF7A, [raw_ihi] * 8, "m_damp_tipin_z_hi",
                        f"Narrow tip-in Zone 2/3 boundary to {var.z_in_hi_nm:+.1f} Nm (stock +24..+8 Nm = 30 Nm wide at 800 rpm) so Zone 2 dedicates a smooth 10 Nm cushion strictly across driveline backlash while Zone 3 stays crisp",
                        str(old_zihi) + " Nm", f"[{var.z_in_hi_nm:+.1f}] * 8 Nm")
    if var.z_out_lo_nm is not None:
        raw_lo = 0x8000 + round(var.z_out_lo_nm * 32.0)
        old_zlo = [round((struct.unpack_from("<H", stock, 0xDF4A + 2 * i)[0] - 0x8000) / 32.0, 2) for i in range(8)]
        p.set_u16_array(g2, "E11, E12", 0x7DF4A, [raw_lo] * 8, "m_damp_tipout_z_lo",
                        f"Raise lift-off Zone 1/2 boundary to {var.z_out_lo_nm:+.1f} Nm (stock -35..-40 Nm sits below engine drag, so Zone 1 never ran) to isolate zero-crossing cushioning in Zone 2",
                        str(old_zlo) + " Nm", f"[{var.z_out_lo_nm:+.1f}] * 8 Nm")
    if var.z_out_hi_nm is not None:
        raw_hi = 0x8000 + round(var.z_out_hi_nm * 32.0)
        old_zhi = [round((struct.unpack_from("<H", stock, 0xDF5A + 2 * i)[0] - 0x8000) / 32.0, 2) for i in range(8)]
        p.set_u16_array(g2, "E11, E12", 0x7DF5A, [raw_hi] * 8, "m_damp_tipout_z_hi",
                        f"Set lift-off Zone 2/3 boundary flat at {var.z_out_hi_nm:+.1f} Nm so Zone 2 always spans an 18 Nm band across zero torque at every rpm",
                        str(old_zhi) + " Nm", f"[{var.z_out_hi_nm:+.1f}] * 8 Nm")

    def make_damp_8x8(g0: int, g1_5: list[int]) -> list[int]:
        assert len(g1_5) == 5
        return ([g0, g0, g0] + g1_5) * 8

    for daddr, nm, g0, g1_5, why, comp in [
        (0x922D8, "m_tipin_z1_man",       1, [var.tipin_z1_passes] * 5,
         f"Fast overrun->lash recovery ({((var.tipin_z1_passes * 255) >> 8) * 10} ms effective after >>8 trunc; raw={var.tipin_z1_passes}, stock 50-100 ms)", "E1, E4, E14, E15"),
        (0x922E4, "m_tipin_z2_man",       1, [8, 8, 8, 8, 8],
         "Crisp, clunk-free lash crossing on tip-in (80 ms uniform; stock 180-250 ms)", "E1, E4, E14, E15"),
        (0x922F0, "m_tipin_z3_man",       1, [12, 12, 12, 12, 12],
         "Direct mechanical-like positive torque ramp (120 ms uniform; stock 820-1200 ms)", "E1, E4, E14, E15"),
        (0x92454, "m_sport_tipin_z1",     1, [2, 2, 2, 2, 2],
         "Match Sport tip-in Z1 to Normal (unified behavior)", "E1, E4, E17"),
        (0x92460, "m_sport_tipin_z2",     1, [8, 8, 8, 8, 8],
         "Match Sport tip-in Z2 to Normal (unified behavior)", "E1, E4, E17"),
        (0x9246C, "m_sport_tipin_z3",     1, [12, 12, 12, 12, 12],
         "Match Sport tip-in Z3 to Normal (unified behavior)", "E1, E4, E17"),
        (0x923F8, "m_idle_tipin_man",     0, [8, 8, 8, 8, 8],
         "Remove 1000 ms lag when accelerating out of idle state (80 ms uniform)", "E1, E4, E14, E15"),
        (0x92380, "m_tipout_z3_man",      0, [12, 12, 10, 8, 8],
         "Eliminate single-pass 10 ms cliff drop on lift-off (80-120 ms smooth ease-off, inspired by Z18XER WA58300A)", "E11, E12"),
        (0x92374, "m_tipout_z2_man",      0, [12, 12, 12, 10, 10],
         "Smooth lash unload on lift-off (100-120 ms vs stock 250-300 ms)", "E11, E12, E13"),
        (0x92368, "m_tipout_z1_man",      2, [15, 15, 15, 15, 15],
         "Cut slow overhang into overrun (150 ms vs stock 500-1000 ms)", "E13, A1"),
        (0x92490, "m_sport_tipout_z3",    0, [12, 12, 10, 8, 8],
         "Match Sport tip-out Z3 to Normal (removes lift-off jolt in Sport too)", "E11, E17"),
        (0x92484, "m_sport_tipout_z2",    0, [12, 12, 12, 10, 10],
         "Match Sport tip-out Z2 to Normal (unified behavior)", "E11, E17"),
        (0x92478, "m_sport_tipout_z1",    2, [15, 15, 15, 15, 15],
         "Match Sport tip-out Z1 to Normal (unified behavior)", "E13, E17"),
        (0x923D4, "m_idle_tipout_man",    0, [25, 25, 25, 25, 25],
         "Cut slow heavy-flywheel decay below fuel-cut (250 ms vs stock 1500-2500 ms)", "E13"),
    ]:
        da = far_ptr(prog, daddr)
        old_vals = list(stock[da - CAL_BASE:da - CAL_BASE + 64])
        if daddr == 0x923F8 and var.idle_tipin_by_rpm is not None:
            new_vals = [v for v in var.idle_tipin_by_rpm for _ in range(8)]
            why = "Uniform across neutral & all gears: fast 200 ms at 800 rpm for stall catch, 1200 ms at 1216+ rpm to soften fuel-return step & damp idle-coast rocking"
            after_s = f"by rpm={list(var.idle_tipin_by_rpm)} (all 8 cols uniform)"
        elif daddr == 0x923D4 and var.idle_tipout_by_rpm is not None:
            new_vals = [v for v in var.idle_tipout_by_rpm for _ in range(8)]
            head_s = "/".join(str(v) for v in var.idle_tipout_by_rpm[:4])
            if var.no_gear_passes and daddr in var.no_gear_passes:
                n0 = var.no_gear_passes[daddr]
                for k in range(8):
                    new_vals[8 * k:8 * k + 3] = [n0] * 3
                why = f"All gears alike: {head_s} passes in gear to soften the idle-entry cliff; {n0} passes when no gear is seen (clutch in) so upshifts drop cleanly"
                after_s = f"g0={n0}, g1..5 by rpm={list(var.idle_tipout_by_rpm)}"
            else:
                why = f"Uniform across neutral & all gears: {head_s} passes to soften the idle-entry cliff while avoiding throttle hang, neutral blip overshoot, and cold idle-branch L2 debounce"
                after_s = f"by rpm={list(var.idle_tipout_by_rpm)} (all 8 cols uniform)"
        else:
            if var.normal_passes and daddr in var.normal_passes:
                g0, g1_5 = var.normal_passes[daddr]
                eff_ms = (((g1_5[0] * 255) >> 8) if daddr in (0x922D8, 0x922E4, 0x922F0) else g1_5[0]) * 10
                why = f"Uniform across neutral & gears 1-5: {eff_ms} ms effective ({g1_5[0]} raw passes), zero gear dependence"
            elif var.sport_passes and daddr in var.sport_passes:
                g0, g1_5 = var.sport_passes[daddr]
                eff_ms = (((g1_5[0] * 255) >> 8) if daddr in (0x92454, 0x92460, 0x9246C) else g1_5[0]) * 10
                why = f"Sport ramp, {eff_ms} ms effective ({g1_5[0]} raw passes): no slower than Normal, still a ramp"
            elif var.same_everywhere and daddr not in (0x923F8, 0x923D4):   # idle-state ramps stay instant in neutral
                g0 = g1_5[0]
                why += "; neutral same as 1st gear"
            new_vals = make_damp_8x8(g0, g1_5)
            after_s = f"g0={g0}, g1..5={g1_5} (uniform)"
            if var.passes_by_rpm and daddr in var.passes_by_rpm:
                rvals = var.passes_by_rpm[daddr]
                assert len(rvals) == 8, f"passes_by_rpm[{daddr:#x}] must have 8 RPM rows"
                for k, rv in enumerate(rvals):
                    new_vals[8 * k:8 * k + 8] = [rv] * 8
                why += f"; RPM-shaped across 800..4000 rpm ({list(rvals)}), identical across all gears"
                after_s = f"g0={g0}, g1..5 by rpm={list(rvals)}"
            if var.passes_at_800 and daddr in var.passes_at_800:
                n800 = var.passes_at_800[daddr]
                new_vals[:8] = [n800] * 8
                why += f"; {n800} raw passes at 800 rpm and below, so torque is there in time when the clutch bites in a first-gear start"
                after_s += f", 800 rpm row {n800}"
            if var.no_gear_passes and daddr in var.no_gear_passes:
                n0 = var.no_gear_passes[daddr]
                for k in range(8):
                    new_vals[8 * k:8 * k + 3] = [n0] * 3
                why = why.replace("Uniform across neutral & gears 1-5", "All gears alike").replace(", zero gear dependence", "") + (
                    f"; {n0} raw passes while the ECU sees no gear (v4's ramp), so a stab or a start responds at once: without a gear there is no driveline to swing")
                after_s = after_s.replace(f"g0={g0}", f"g0={n0}").replace("(uniform)", "(all gears alike)")
        p.set_bytes(g2, comp, da, new_vals, nm, why,
                    f"g0={old_vals[0]}, g1..5={old_vals[3:8]}..{old_vals[59:64]}",
                    after_s)

    # =========================================================================
    # GROUP 3: Idle Control, Clutch Crawl (E21), Anti-Stall (E5/E6) & Cold Idle (E8)
    # Warm idle tables stay stock (780 rpm A/C off / 850 rpm A/C on); the oil floor in group 5 lifts idle above ~110 C oil (v1) / 120 C oil (v2).
    # =========================================================================
    g3 = "3. Idle Control, Clutch Crawl, Anti-Stall & Cold Idle (Warm Idle Tables Stock)"

    as_tau = 0.04 * 256 / max(var.antistall_pt1, 1)
    as_why = (
        f"Balanced part-load anti-stall filter (tau ~{as_tau:.2f} s vs stock ~3.4 s, v2 ~0.32 s) — cuts oscillation pumping & fixed-pedal sag while keeping instant catch below 624 rpm"
        if var.antistall_pt1 != 32 else
        "10x faster part-load anti-stall filter (tau ~0.32 s vs stock ~3.4 s) — aims to reduce rpm sag on slight pedal (v2 still reached 582 rpm on 2026-12-19)"
    )
    p.set_u8(g3, "E5, E6, E21", 0x7012B, var.antistall_pt1, "c_antistall_pt1", as_why,
             lambda v: f"{v}/256 (tau~{0.04*256/max(v,1):.2f}s)")
    p.set_u8(g3, "E5, E6 (L2 mirror)", 0x73A23, var.antistall_pt1, "c_mon_antistall_pt1",
             "Level-2 mirror of c_antistall_pt1 (must match 0x7012B)", lambda v: f"{v}/256")
    p.set_u16(g3, "E5, E6, E21", 0x70696, var.antistall_lo_ratio, "c_antistall_lo_ratio",
              f"Raise unfiltered anti-stall catch from 0.60x (~470 rpm) to {var.antistall_lo_ratio/8192:.2f}x (~{round(780*var.antistall_lo_ratio/8192)} rpm warm) of idle target",
              lambda v: f"{v} ({v/8192:.2f}x target)")
    p.set_u16(g3, "E5, E6 (L2 mirror)", 0x73A68, var.antistall_lo_ratio, "c_mon_antistall_lo_ratio",
              "Level-2 mirror of c_antistall_lo_ratio (must match 0x70696)", lambda v: f"{v} ({v/8192:.2f}x target)")

    p.set_s16(g3, "E6, E21", 0x70984, var.idle_i_diseng_min, "c_idle_i_diseng_min",
              f"Limit disengaged idle-I negative wind-up (-40 Nm -> {var.idle_i_diseng_min/32:.1f} Nm) so coasting no longer leaves an idle torque deficit while preserving cold-A/C margin",
              lambda v: f"{v} ({v/32:.1f} Nm)")
    p.set_s16(g3, "E21, E6", 0x709BC, 1024, "c_idle_i_eng_max",
              "Raise engaged idle-I ceiling (25 -> 32 Nm, well inside L2 60 Nm cap) for steady rolling idle-crawl in 1st/2nd on slight slopes or slow 2nd gear (standstill <2 km/h uses the separate 50 Nm disengaged ceiling)",
              lambda v: f"{v} ({v/32:.1f} Nm)")

    old_eng_i = [struct.unpack_from("<H", stock, 0xDC92 + 2 * i)[0] - 0x8000 for i in range(12)]
    # Not used at the clutch bite: below 2 km/h the ECU sees no gear and takes m_idle_i (v1 to v6 gave the wrong reason here).
    # The side above the target is the slow one: traces/drives/2026-12-24_0229_v6/findings.md, "Is m_idle_i_eng the right shape?"
    new_eng_i_s = list(var.idle_i_eng)
    p.set_u16_array(g3, "E21, E6", 0x7DC92, [v + 0x8000 for v in new_eng_i_s], "m_idle_i_gain_engaged",
                    "Rolling at idle in gear with the foot off: quicker help when the revs sag, for example uphill" +
                    ("; twice as quick at taking torque away when they are too high, so they stop drifting up" if new_eng_i_s[0] < -2611 else ""),
                    str(old_eng_i), str(new_eng_i_s))

    old_pre = list(stock[0x8102:0x810A])
    new_pre = [255, 243, 224, 192, 154, 112, 80, 64]
    p.set_bytes(g3, "E6, E21", 0x78102, new_pre, "m_idle_preload_ect_wt",
                "Restore 25% falling-rpm I-preload when warm (stock 0 at >=60 C) to catch clutch-in rev drops smoothly",
                str(old_pre), str(new_pre))

    if var.idle_res_scale != 1.0:
        # +25% warm idle spark reserve (7.5-12.5 Nm), with the cold coolant weight (0x780FA) scaled down to offset it when cold
        old_res = [struct.unpack_from("<H", stock, 0xDB62 + 2 * i)[0] for i in range(64)]
        new_res = [min(420, int(round(v * var.idle_res_scale))) for v in old_res]
        p.set_u16_array(g3, "E19, E21, E6", 0x7DB62, new_res, "m_idle_tq_reserve",
                        "Raise warm instant spark-path idle reserve (+25%, 6-10 -> 7.5-12.5 Nm) to absorb clutch & fan load with zero lag",
                        f"min={min(old_res)} ({min(old_res)/32:.1f} Nm), max={max(old_res)} ({max(old_res)/32:.1f} Nm)",
                        f"min={min(new_res)} ({min(new_res)/32:.1f} Nm), max={max(new_res)} ({max(new_res)/32:.1f} Nm)")

        old_res_wt = list(stock[0x80FA:0x8102])  # [-30, -20, -10, 0, 20, 40, 60, 90 C]: [128, 115, 102, 90, 79, 70, 67, 64]
        new_res_wt = var.reserve_ect_wt
        p.set_bytes(g3, "E8, E21", 0x780FA, new_res_wt, "m_idle_res_ect_wt",
                    var.reserve_ect_reason,
                    str(old_res_wt), str(new_res_wt))

    p.set_u8(g3, "E8, E19, A2", 0x7029B, 4, "c_idle_target_rate",
             "Double idle target ramp rate (50 -> 100 rpm/s) so A/C and load idle raises arrive promptly",
             lambda v: f"{v} ({v*25} rpm/s)")

    # Cold-only idle target raise; 80 C warm column stays EXACT STOCK (780 rpm A/C off, 850 rpm A/C on)!
    old_idle_base = [struct.unpack_from("<H", stock, 0xD014 + 2 * i)[0] for i in range(6)]
    new_idle_base = [1200, 1200, 1180, 1080, 900, 780]
    p.set_u16_array(g3, "E8", 0x7D014, new_idle_base, "m_idle_target_man_base",
                    "Healthier cold idle only (1180-1200 <=0 C, 1080 @ 25 C summer start); 80 C warm stays stock 780 rpm",
                    str(old_idle_base), str(new_idle_base))

    old_idle_ac = [struct.unpack_from("<H", stock, 0xCFDC + 2 * i)[0] for i in range(6)]
    new_idle_ac = [1200, 1200, 1180, 1080, 920, 850]
    p.set_u16_array(g3, "E8", 0x7CFDC, new_idle_ac, "m_idle_target_man_ac",
                    "Match cold A/C idle; 80 C warm A/C idle stays stock 850 rpm",
                    str(old_idle_ac), str(new_idle_ac))

    if var.rolling_idle_kmh is not None or var.rolling_idle_rpm is not None:
        assert var.rolling_idle_kmh is not None and var.rolling_idle_rpm is not None
        assert len(var.rolling_idle_kmh) == 6 and len(var.rolling_idle_rpm) == 6
        assert stock[0x4484] == 6, "Expected axis length byte 6 at 0x74484"
        old_ri_kmh = list(stock[0x4485:0x4485 + 6])
        old_ri_rpm = [struct.unpack_from("<H", stock, 0xD038 + 2 * i)[0] for i in range(6)]
        p.set_bytes(g3, "E6, rolling coast catch", 0x74485, list(var.rolling_idle_kmh), "ax_idle_vss_floor_kmh",
                    "Exclusive speed axis for rolling idle floor 0x91F6A (0x74484 length byte=6 untouched; 0 other PROG refs): keeps 0-7 km/h strictly at stock 780 rpm for parked & 1st-gear traffic crawl",
                    f"{old_ri_kmh} km/h", f"{list(var.rolling_idle_kmh)} km/h")
        p.set_u16_array(g3, "E6, rolling coast catch", 0x7D038, list(var.rolling_idle_rpm), "m_idle_vss_floor_rpm",
                        "Ford SIM29-style gentle rolling idle floor (780 rpm <=7 km/h, 820 @ 10 km/h, 840 @ 15+ km/h; glides back to 780 in 0.6 s at stops via 100 rpm/s slew): lifts rolling clutch-in catch +53 rpm and cures coast-out-of-cut sag",
                        f"{old_ri_rpm} rpm (inactive)", f"{list(var.rolling_idle_rpm)} rpm")

    # =========================================================================
    # GROUP 4: Overrun Fuel Cut & Smooth Re-Entry (E13, E16)
    # =========================================================================
    g4 = "4. Overrun Fuel Cut & Smooth Re-Entry"

    m2_words = var.fc_reentry_mode2
    if m2_words != (0x4040,):
        if m2_words == (0x2088, 0x1040):
            step_descs = [
                "GM Z18XER WA58300A progressive step 1: 2/8 cylinders cut (0x88) for 8 segments before 1/8 cut",
                "GM Z18XER WA58300A progressive step 2: 1/8 cylinders cut (0x40) for 8 segments before full fuel",
            ]
        elif m2_words == (0x5089, 0x4040):
            step_descs = [
                "Z16XER-native SA58300A mask-table step 1 (0x7194A[5]=0x089): 3/8 skipped (5/8 firing) for 8 segments; replaces v1/v2 WA-convention 0x2088",
                "Z16XER-native SA58300A mask-table step 2 (0x7194A[4]=0x040): 1/8 skipped (7/8 firing) for 8 segments; replaces v1/v2 WA-convention 0x1040",
            ]
        else:
            step_descs = [
                f"Z16XER-native SA58300A mask-table step {i+1} ({w:#06x}, index {w>>12} mask {w&0xFF:#04x}): {8-bin(w&0xFF).count('1')}/8 firing for 8 segments"
                for i, w in enumerate(m2_words)
            ]
        for st_i, (word, why_s) in enumerate(zip(m2_words, step_descs)):
            p.set_u16(g4, "E16", 0x71976 + 6 * st_i, word, f"m_fc_reentry_step{st_i} (CC02=2,s={st_i})", why_s, lambda v: f"{v:#06x}")

    if var.fc_reentry_tags_aligned:
        # Align upper-nibble pattern indices of the 3 active overrun ramp words with monotonic 0x7194A masks (low-byte skip masks 100% unchanged)
        p.set_u16(g4, "E16, cat temp model", 0x71976, 0x1040, "m_fc_reentry_step0 (exit, 1/8 cut)",
                  "Align overrun fuel-cut exit tag with monotonic 0x7194A (tag 4 -> 1 for 1/8 skipped mask 0x40; injector mask unchanged)",
                  lambda v: f"{v:#06x}")
        p.set_u16(g4, "E16, cat temp model", 0x71980, 0x3089, "m_fc_entry_step2 (enter, 3/8 cut)",
                  "Align overrun fuel-cut entry step 1 tag with monotonic 0x7194A (tag 5 -> 3 for 3/8 skipped mask 0x89; injector mask unchanged)",
                  lambda v: f"{v:#06x}")
        p.set_u16(g4, "E16, cat temp model", 0x71986, 0x506E, "m_fc_entry_step3 (enter, 5/8 cut)",
                  "Align overrun fuel-cut entry step 2 tag with monotonic 0x7194A (tag 3 -> 5 for 5/8 skipped mask 0x6E; injector mask unchanged)",
                  lambda v: f"{v:#06x}")

    if var.fc_fastfall is not None:
        ff_rpm32, ff_grad = var.fc_fastfall
        p.set_u8(g4, "E16, clutch-in plunge", 0x70275, ff_rpm32, "c_fc_fastfall_rpm32",
                 "GM 2010 Euro-4 VA58301A fast-fall fuel-cut rescue ceiling (1152 rpm vs stock 992 rpm): inhibits/exits overrun fuel cut 160 rpm earlier during rapid clutch-in drops",
                 lambda v: f"{v} ({v * 32} rpm)")
        p.set_u8(g4, "E16, clutch-in plunge", 0x709ED, ff_grad & 0xFF, "c_fc_fastfall_grad",
                 "GM 2010 Euro-4 VA58301A fast-fall fuel-cut rescue gradient (-608 rpm/s vs stock -512 rpm/s)",
                 lambda v: f"{v - 256 if v > 127 else v} (s8, {(v - 256 if v > 127 else v) * 32} rpm/s)")

    if var.fc_reentry_cancel_grad is not None:
        p.set_u8(g4, "E16, near-stall with the clutch pressed", 0x709F0, var.fc_reentry_cancel_grad & 0xFF, "c_cut_ramp2_grad_thr",
                 "End the staged fuel return when rpm falls quickly. Pressing the clutch during a fuel cut or braking in gear can trigger this",
                 lambda v: f"{v - 256 if v > 127 else v} (s8, about {(v - 256 if v > 127 else v) * 32} rpm/s)")

    if var.fc_cyl_masks is not None:
        assert len(var.fc_cyl_masks) == 9 and var.fc_cyl_masks[0] == 0x00 and var.fc_cyl_masks[8] == 0xFF
        assert [bin(m & 0xFF).count("1") for m in var.fc_cyl_masks] == list(range(9))
        old_m = [struct.unpack_from("<H", stock, 0x194A + 2 * i)[0] for i in range(9)]
        p.set_u16_array(
            g4, "ESP / soft rev limiter", 0x7194A, list(var.fc_cyl_masks), "m_fc_cyl_masks",
            "Fix stock Z16XER out-of-order injection-skip mask table (stock skipped 0,1,4,5,1,3,3,7,8 of 8 so deep ESP cuts jumped UP from 4/8 to 7/8 firing); balanced rotating masks ordered 0..8 skipped",
            " ".join(f"{v:#04x}" for v in old_m) + " (skipped 0,1,4,5,1,3,3,7,8)",
            " ".join(f"{v:#04x}" for v in var.fc_cyl_masks) + " (skipped 0..8 balanced)",
        )

    if var.fc_rpm_offset_rows is not None:
        ect_labels = ["-30C", "-15C", "0C", "25C", "50C", "80C"]
        for r_i, val in enumerate(var.fc_rpm_offset_rows):
            r_addr = 0x7CE68 + r_i * 7 * 2
            old_r = [struct.unpack_from("<H", stock, r_addr - CAL_BASE + 2 * c)[0] for c in range(7)]
            if old_r != [val] * 7:
                p.set_u16_array(
                    g4, "E13, E16, A1", r_addr, [val] * 7,
                    f"m_fuelcut_rpm_offset_{ect_labels[r_i]}",
                    f"Uniform fuel-cut threshold offset ({val} rpm above idle target in every gear & neutral; warm E740={780+val} A/C off / {850+val} A/C on)",
                    str(old_r) + " rpm", f"{val} rpm in all 7 cols"
                )

    if var.same_everywhere:
        # One value for every gear. The 50 C rows are flattened >= warm rows so return rpm never rises as the engine warms.
        fc_noac = var.fc_exit_warm_rpm32
        fc_ac = var.fc_exit_warm_ac_rpm32 if var.fc_exit_warm_ac_rpm32 is not None else fc_noac
        fc_edits = [
            (0x770F5 + 4 * 7, "m_fc_exit_no_ac_50C", fc_noac),
            (0x770F5 + 5 * 7, "m_fc_exit_no_ac_80C", fc_noac),
        ]
        if var.flatten_fc_exit_ac_50c:
            fc_edits.append((0x77073 + 4 * 7, "m_fc_exit_ac_50C", fc_ac))
        fc_edits.append((0x77073 + 5 * 7, "m_fc_exit_ac_80C", fc_ac))
        for addr, nm, val in fc_edits:
            old_row = [stock[addr - CAL_BASE + i] for i in range(7)]
            rpm_val = val * 32
            if fc_ac == fc_noac and not var.flatten_fc_exit_ac_50c:
                fc_why = f"Fuel returns at {rpm_val} rpm in every gear, A/C on or off (entry ~{rpm_val + 288}-{rpm_val + 384} rpm)"
            else:
                fc_why = f"Fuel returns flat across all gears at 50 C & 80 C: {fc_noac * 32} rpm (A/C off) / {fc_ac * 32} rpm (A/C on)"
            p.set_bytes(g4, "E13, E16, A1", addr, [val] * 7, nm, fc_why,
                        str([v * 32 for v in old_row]), f"{rpm_val} rpm in all gears")
    else:
        fc_warm_addr = 0x770F5 + 5 * 7
        old_fc_warm = [stock[fc_warm_addr - CAL_BASE + i] for i in range(7)]
        new_fc_warm = [39, 38, 37, 36, 36, 36, 37]  # [1248, 1216, 1184, 1152, 1152, 1152, 1184] rpm
        p.set_bytes(g4, "E16, E6", fc_warm_addr, new_fc_warm, "m_fc_exit_no_ac_80C",
                    "Slightly higher warm fuel-cut resume rpm (+64..+128 rpm) for smoother re-entry and extra idle/LPG margin",
                    str([v * 32 for v in old_fc_warm]), str([v * 32 for v in new_fc_warm]))

    fcd_g0 = var.fc_delay_g0 if var.fc_delay_g0 is not None else (var.fc_delay if var.same_everywhere else 0)
    new_fcd = [fcd_g0 if c == 0 else var.fc_delay for _ in range(8) for c in range(7)]
    fcd_after = f"g0..6={var.fc_delay} ({var.fc_delay / 100:.2f} s)" if fcd_g0 == var.fc_delay else f"g0={fcd_g0} ({fcd_g0 / 100:.2f} s), g1..6={var.fc_delay} ({var.fc_delay / 100:.2f} s)"
    p.set_u16_array(g4, "E13, A1", 0x7D600, new_fcd, "m_fc_delay_man",
                    var.fc_delay_reason,
                    "g0=0, g1..6=90 (0.90 s)", fcd_after)

    if var.ignpath_blend_dn_flare is not None or var.ignpath_blend_dn_idle is not None:
        g4b = "4b. Spark-Path Lift-Off Blend Softening (Base Timing, Knock & Floors 100% Stock)"
        if var.ignpath_blend_dn_flare is not None:
            flare_ms = 655350 / max(var.ignpath_blend_dn_flare, 1)
            p.set_u16(
                g4b, "E11, E12 (fast clutch-in)", 0x70596, var.ignpath_blend_dn_flare,
                "c_ignpath_blend_dn_flare",
                f"Soften clutch-switch flare spark-cut blend from instant 10 ms to ~{flare_ms:.0f} ms across clutch-switch-to-plate-separation travel; soft revlim 6496 + independent hard fuel cut 6796 rpm stay untouched",
                lambda v: f"{v} ({655350/max(v,1):.0f} ms sweep)"
            )
        if var.ignpath_blend_dn_idle is not None:
            idle_ms = 655350 / max(var.ignpath_blend_dn_idle, 1)
            p.set_u16(
                g4b, "E11, E12, E13", 0x70598, var.ignpath_blend_dn_idle,
                "c_ignpath_blend_dn_idle",
                f"Gentle idle-entry spark-path blend (~{idle_ms:.0f} ms vs stock 500 ms) to reduce idle-entry spark cliff shock; safely between SA (1311) and WA (393)",
                lambda v: f"{v} ({655350/max(v,1):.0f} ms sweep)"
            )

    if var.ignpath_blend_dn_reserve is not None:
        p.set_u16(
            "4b. Spark-Path Lift-Off Blend Softening (Base Timing, Knock & Floors 100% Stock)", "E9, rolling starts", 0x70594,
            var.ignpath_blend_dn_reserve, "c_ignpath_blend_dn",
            "Hand spark to the filtered request as fast as the air reserve builds, so the extra air does not become torque first; also in fuel cut, "
            "so a pick-up after a short cut starts like one after a long cut",
            lambda v: f"{v} ({655350/max(v,1):.0f} ms sweep)")
    if var.reserve_kmh is not None:
        g4c = "4c. Air Reserve When Setting Off (Same Reserve Map, Wider Speed Window)"
        lo_kmh, hi_kmh = var.reserve_kmh
        p.set_u8(g4c, "E9, rolling starts", 0x7045E, lo_kmh, "c_ped_standstill_kmh",
                 "Bring the setting-off air reserve in below this speed, so rolling starts in 1st have it too (Standstill and Moving pedal maps are identical, so nothing else changes)",
                 lambda v: f"{v} km/h")
        p.set_u8(g4c, "E9, rolling starts", 0x7045D, hi_kmh, "c_ped_moving_kmh",
                 "Take the reserve away above this speed; between the two limits it holds", lambda v: f"{v} km/h")
        if var.reserve_fade is not None:
            p.set_u16(g4c, "E9, rolling starts", 0x705A8, var.reserve_fade[0], "c_pedal_standstill_step",
                      "Bring the reserve in gradually, so slowing down on a light pedal gives no sudden extra air", lambda v: f"{v} ({65535/v*0.02:.1f} s)")
            if var.reserve_fade[1] != 328:      # stock
                p.set_u16(g4c, "E9, rolling starts", 0x705AA, var.reserve_fade[1], "c_ped_moving_ramp",
                          "Take the reserve away sooner once moving (less retarded driving)", lambda v: f"{v} ({65535/v*0.02:.1f} s)")

        if var.reserve_from_nm is not None:
            p.set_u16_array(g4c, "revs do not hold in neutral", 0x74806, [round(var.reserve_from_nm * 32)], "ax_tq_standstill_addon_tq[1]",
                            "Move the point where the reserve is complete up, together with the zeros below",
                            "10 Nm", f"{var.reserve_from_nm:g} Nm")
            for row, rpm_v in ((2, 1216), (3, 1504), (4, 2016)):
                a = 0x7DBF2 + 2 * (8 * row + 1)
                p.set_u16_array(g4c, "revs do not hold in neutral", a, [0x8000], f"m_tq_standstill_addon_data[{rpm_v} rpm]",
                                "No reserve while revs are only being held: it raised the air per stroke, the exhaust cam then retarded by 30 degrees, and the revs sagged",
                                f"{(struct.unpack_from('<H', stock, a - CAL_BASE)[0] - 0x8000) / 32:.1f} Nm", "0 Nm")

    # =========================================================================
    # GROUP 5: Cooling Fan (T1), Overheat Protection (T2) & Oil Life System (T3)
    # Split cleanly into:
    #   - custom_cooling: 96 C lower-opening thermostat fan/afterrun (stock 105 C fans when False)
    #   - overheat_protection: "96c", "stock_tstat" (conservative overheat guard for stock 105 C stat), or "off"
    #   - custom_ols: 7,500 km / 180-day Oil Life System
    # =========================================================================
    ect_fmt = lambda v: f"{v} ({v*0.75-48:.2f} C)"
    if var.custom_cooling:
        g5 = "5. Cooling Fan (96 C Thermostat), Overheat Protection & Oil Life System"

        old_fan_up = [struct.unpack_from("<H", stock, 0x132E + 2 * i)[0] for i in range(5)]
        new_fan_up = [779, 789, 816, 832, 848]  # S1 ON 99.9 C, S2 ON 105.0 C
        p.set_u16_array(g5, "T1, T2", 0x7132E, new_fan_up, "ax_fan_ect_up",
                        "Lower fan ON thresholds for 96 C thermostat: Stage 1 ON at 99.9 C (was 110.1 C), Stage 2 ON at 105.0 C (was 111.9 C)",
                        str([round(x * 0.1875 - 48, 1) for x in old_fan_up]) + " C",
                        str([round(x * 0.1875 - 48, 1) for x in new_fan_up]) + " C")

        old_fan_dn = [struct.unpack_from("<H", stock, 0x133A + 2 * i)[0] for i in range(5)]
        new_fan_dn = [757, 773, 800, 816, 832]  # S1 OFF 96.9 C, S2->S1 102.0 C
        p.set_u16_array(g5, "T1, T2", 0x7133A, new_fan_dn, "ax_fan_ect_down",
                        "Matching 3.0 C fan hysteresis: Stage 1 OFF below 96.9 C (above 96 C cruise), Stage 2 -> S1 below 102.0 C",
                        str([round(x * 0.1875 - 48, 1) for x in old_fan_dn]) + " C",
                        str([round(x * 0.1875 - 48, 1) for x in new_fan_dn]) + " C")

        p.set_u8(g5, "T1, T2", 0x70362, 204, "c_fan_afterrun_on_ect",
                 "Enable key-off fan afterrun above 105.0 C (was 120.0 C) to prevent hot shutdown heat-soak", ect_fmt)
        p.set_u8(g5, "T1, T2", 0x70361, 195, "c_fan_afterrun_off_ect",
                 "Stop key-off fan afterrun once coolant cools below 98.25 C (was 102.0 C)", ect_fmt)
        p.set_u8(g5, "T1, T2", 0x7038B, 195, "c_fan_afterrun_ect_stop",
                 "Match afterrun coolant stop gate to 98.25 C (was 102.0 C)", ect_fmt)
        p.set_u8(g5, "T1, T2", 0x703D1, 150, "c_fan_afterrun_oil_stop",
                 "Lower afterrun oil-temp stop gate from 120 C to 110 C", lambda v: f"{v} ({v-40} C)")

        # Update 0x90E4C (0x783D0, 5x5 u16, 100 ms ticks) row 3 (ECT = 105.0 C, Oil = 110/115 C) from 0 -> 600 (60 s)
        # so key-off afterrun at >= 105 C actually gets up to 60 s (instead of only 10 s), while staying gentle on weak battery M2
        ar_row3_addr = 0x783D0 + 3 * 5 * 2
        old_ar_r3 = [struct.unpack_from("<H", stock, ar_row3_addr - CAL_BASE + 2 * i)[0] for i in range(5)]
        new_ar_r3 = [600, 600, 1200, 1200, 1200]
        p.set_u16_array(g5, "T1, T2", ar_row3_addr, new_ar_r3, "m_fan_afterrun_dur_105C",
                        "Allow up to 60 s key-off fan afterrun at >= 105 C ECT (was 0 s unless oil >= 120 C); stops early at 98.25 C & gentle on battery",
                        str([v // 10 for v in old_ar_r3]) + " s", str([v // 10 for v in new_ar_r3]) + " s")

    if var.overheat_protection != "off":
        g5 = ("5. Cooling Fan (96 C Thermostat), Overheat Protection & Oil Life System"
              if var.custom_cooling else "5. Overheat Protection (Stock 105 C Thermostat) & Oil Life System")
        if var.overheat_protection == "96c":
            thst_open, thst_why = 205, "Force map-thermostat heater to 100% wide-open at 105.75 C (was 117.75 C; clears <100.5 C) — zero normal wear, +12 C earlier overheat protection"
            ac_cut, ac_why = 853, "Cut A/C compressor heat load early at 111.9 C (was 122.1 C) — protects cooling margin and alerts driver immediately"
            ac_hyst_why = "3.9 C hysteresis for A/C overheat cutout (re-enables at 108.0 C)"
        elif var.overheat_protection == "stock_tstat":
            thst_open, thst_why = 213, "Force map-thermostat heater to 100% wide-open at 111.75 C (was 117.75 C; right at stock Stage 2 fan) — zero normal 105 C wear, +6 C earlier overheat rescue"
            ac_cut, ac_why = 870, "Cut A/C compressor heat load earlier at 115.1 C (was 122.1 C; above stock Stage 2 fan) — dumps heat load 7 C earlier without interrupting normal A/C"
            ac_hyst_why = "3.9 C hysteresis for A/C overheat cutout (re-enables at 111.2 C)"
        else:
            raise ValueError(f"unknown overheat_protection {var.overheat_protection!r}")

        p.set_u8(g5, "T1, T2", 0x7036B, thst_open, "c_thst_overheat_open_ect", thst_why, ect_fmt)
        p.set_u16(g5, "T2", 0x70786, ac_cut, "c_ac_overheat_ect_q2", ac_why, lambda v: f"{v} ({v*0.1875-48:.2f} C)")
        p.set_u8(g5, "T2", 0x70372, 21, "c_ac_overheat_ect_hyst", ac_hyst_why, lambda v: f"{v} ({v*0.1875:.2f} C)")

        old_oil_idle = [struct.unpack_from("<H", stock, 0xD02C + 2 * i)[0] for i in range(6)]
        new_oil_idle = list(var.oil_idle_floor)
        oil_why = (
            f"Keep warm idle strictly <=780 rpm through 120 C modelled oil ({new_oil_idle[3]} rpm), then boost circulation to {new_oil_idle[4]} rpm @ 130 C / {new_oil_idle[5]} rpm @ 140 C"
            if new_oil_idle[3] <= 780 else
            "Boost idle coolant/oil circulation earlier when modelled oil reaches 120 C (920 rpm) / 130 C (1020 rpm); lifts the 780 rpm idle from ~110 C oil (stock ~124 C)"
        )
        p.set_u16_array(g5, "T2", 0x7D02C, new_oil_idle, "m_idle_oil_temp_floor",
                        oil_why,
                        str(old_oil_idle), str(new_oil_idle))

        p.set_u8(g5, "T2, T3", 0x704B4, 1, "c_ols_overheat_en",
                 "Enable automatic InSP oil-change warning if engine ever overheats past threshold for 3 s",
                 lambda v: f"{v} ({'enabled' if v else 'disabled'})")
        p.set_u8(g5, "T2, T3", 0x702A8, 223, "c_ols_overheat_ect",
                 "Trip OLS overheat oil-change warning at 119.25 C (for 3 s; stock 141.75 C disabled)", ect_fmt)

    if var.custom_ols:
        g5 = ("5. Cooling Fan (96 C Thermostat), Overheat Protection & Oil Life System"
              if var.custom_cooling else "5. Overheat Protection (Stock 105 C Thermostat) & Oil Life System")
        # Oil Life System -> balanced 7,500 km / 6 months (180 days) with idling/severe-duty scaling
        p.set_u16(g5, "T3", 0x7074E, 180, "c_ols_days_max",
                  "Set oil-life calendar limit to 180 days / 6 months (stock 720 days / 24 months)", lambda v: f"{v} days")
        p.set_u16(g5, "T3", 0x706CE, 11500, "c_ols_weighted_rev_max",
                  "Balanced oil-temp weighted rev limit (23M weighted revs: ~6000-6800 km mixed, 7500 km highway, earlier under heavy idling)", lambda v: f"{v} (x2000 revs)")
        p.set_u16(g5, "T3", 0x7056A, 7500, "c_ols_dist_max_km",
                  "Set oil-life maximum distance to 7,500 km (stock 35,000 km)", lambda v: f"{v} km")
        p.set_u16(g5, "T3", 0x7056C, 6000, "c_ols_dist_early_zero_km",
                  "Low-mileage cutoff threshold: triggers if <1,500 km driven by day 140 (7500 - 6000 = 1500 km)", lambda v: f"{v} km")
        p.set_u16(g5, "T3", 0x70568, 75, "c_ols_ipc_disp_scale",
                  "Set IPC InSP 100% display scale to 7,500 km (75 x 100 km; stock 350 = 35,000 km)", lambda v: f"{v} ({v*100} km)")
        p.set_u16(g5, "T3", 0x70558, 1050, "c_ols_cold_trips_max",
                  "Scale cold-start trip limit to 1/4 of stock (4200 -> 1050)", lambda v: f"{v} trips")
        p.set_u16(g5, "T3", 0x70556, 180, "c_ols_short_cold_trips_max",
                  "Scale un-warmed short-trip limit to ~1/4 of stock (730 -> 180)", lambda v: f"{v} trips")
        p.set_u16(g5, "T3", 0x70774, 140, "c_ols_days_cb2e_zero",
                  "Low-mileage condensation guard at 140 days (~4.6 mo) if <1,500 km driven; invisible under normal 7,500 km/6 mo driving",
                  lambda v: f"{v} days")

    # =========================================================================
    # GROUP 6: Clutch-Friendly Stop-and-Go A/C (Option B)
    # All A/C cutout timers (0x70714/716/33B/33C/2D2/2D3) and alternator/fan
    # load filters (0x7054C/54E/5F6) stay 100% STOCK!
    # =========================================================================
    g6 = "6. Clutch-Friendly Stop-and-Go A/C (Option B — Timers & Alternator/Fan Load Stock)"

    # Standstill (<2 km/h) pull-away cutout tables 0x771EB (ON) & 0x771DB (OFF), indices 0..5 (0..992 rpm)
    old_ac_on = [round(stock[0x71EB + i] * 100.0 / 255.0, 1) for i in range(6)]
    p.set_bytes(g6, "A4 (clutch-friendly)", 0x771EB, [102] * 6, "m_ac_pullaway_ped_on_0_992rpm",
                "Raise standstill (<2 km/h) A/C cutout threshold at 0-992 rpm from 5.1% -> 40.0% pedal so normal traffic launches keep clutch continuously engaged (fewer OFF->ON clutch slams + colder stop-and-go A/C)",
                f"{old_ac_on}%", "[40.0, 40.0, 40.0, 40.0, 40.0, 40.0]%")

    old_ac_off = [round(stock[0x71DB + i] * 100.0 / 255.0, 1) for i in range(6)]
    p.set_bytes(g6, "A4 (clutch-friendly)", 0x771DB, [23] * 6, "m_ac_pullaway_ped_off_0_992rpm",
                "Match standstill A/C release hysteresis at 0-992 rpm (1.2% -> 9.0%, matching the 1216 rpm cell) when a heavy >40% launch does drop A/C",
                f"{old_ac_off}%", "[9.0, 9.0, 9.0, 9.0, 9.0, 9.0]%")

    if var.ac_pullaway_end_kmh is not None:
        p.set_u8(g6, "A4 (clutch-friendly)", 0x7044E, var.ac_pullaway_end_kmh, "c_ac_pullaway_end_kmh",
                 "Keep a hard >40% standstill launch A/C-free until clearing 1st gear (15 km/h + 1.0 s relay delay) instead of slamming the clutch back in right after 3 km/h",
                 lambda v: f"{v} km/h")

    if var.ac_rpm32_max is not None:
        p.set_u8(g6, "A4 (clutch-friendly)", 0x7026A, var.ac_rpm32_max, "c_ac_rpm32_max",
                 "Lower max engagement RPM for a stopped A/C clutch (5920 -> 3520 rpm) to cut peak clutch slip shock ~3x; already-running A/C stays ON to redline (switching A/C ON above ~130 km/h in 5th needs a brief clutch dip or slowing below 130 km/h)",
                 lambda v: f"{v} ({v * 32} rpm)")

    if var.alt_filt is not None:
        p.set_u16(g6, "E19, electrical load dip", 0x7054C, var.alt_filt[0], "c_tq_alt_filt_dn",
                  "GM 2011 Z16XER (XA58301A) fast alternator-load down-filter (tau ~0.1 s vs 3.3 s stock) so voltage dips from fan/defroster/steering are compensated immediately",
                  lambda v: f"{v} (/65536 per 10 ms)")
        p.set_u16(g6, "E19, electrical load dip", 0x7054E, var.alt_filt[1], "c_tq_alt_filt_up",
                  "GM 2011 Z16XER (XA58301A) alternator-load up-filter (tau ~2.0 s vs 3.3 s stock)",
                  lambda v: f"{v} (/65536 per 10 ms)")

    # =========================================================================
    # GROUP 7: Convenience (owner's wishes, 2026-12-22)
    # =========================================================================
    g7 = "7. Starter & Cruise Buttons"
    ticks = lambda v: f"{v} ({v / 100:g} s)"
    if var.starter_keyoff is not None:
        p.set_u16(g7, "M4, one-touch start", 0x7075A, var.starter_keyoff, "c_starter_keyoff_abort",
                  "Keep cranking this long after the key is let go. The starter still drops by itself at 896 rpm (608 when warm), at ignition off and after 30 s", ticks)
    if var.starter_lockout is not None:
        p.set_u8(g7, "M4", 0x7033D, var.starter_lockout, "c_starter_recrank_lockout",
                 "Longer wait after a start that failed, so the starter does not engage into an engine that is still turning", ticks)
    if var.cruise_tap is not None:
        kmh = lambda v: f"{v} ({v / 128:g} km/h)"
        p.set_u16(g7, "cruise buttons", 0x708AA, var.cruise_tap[0], "c_cru_tap_step", "Speed step for each short press of the cruise buttons", kmh)
        p.set_u16(g7, "cruise buttons", 0x70894, var.cruise_tap[1], "c_cru_tap_delta_max",
                  "Furthest a click may put the target from the real speed, so three quick clicks are all taken", kmh)
    if var.cruise_ramp_tapup_t is not None:
        assert len(var.cruise_ramp_tapup_t) == 5
        old = list(stock[0x75210 - CAL_BASE:0x75210 - CAL_BASE + 5])
        new = list(var.cruise_ramp_tapup_t)
        p.set_bytes(g7, "cruise smoothing", 0x75210, new, "m_cru_ramp_tapup_t",
                    "Start tap+/accel speed ramp smoothly from 0 instead of 50% on tick 1 so cruise eases into acceleration (stock m_cru_ff_pos kept for zero arrival overshoot)",
                    f"{old} (0..5s scale /255)", f"{new} (0..5s scale /255)")
    if var.cruise_ramp_resume_t is not None:
        assert len(var.cruise_ramp_resume_t) == 5
        old = list(stock[0x77200 - CAL_BASE:0x77200 - CAL_BASE + 5])
        new = list(var.cruise_ramp_resume_t)
        p.set_bytes(g7, "cruise smoothing", 0x77200, new, "m_cru_ramp_resume_t",
                    "Start Resume speed ramp smoothly from 0 instead of 70% on tick 1 so resuming from coast/fuel cut does not fire a full feed-forward spike on the engagement tick",
                    f"{old} (0..5s scale /255)", f"{new} (0..5s scale /255)")
    if var.cruise_demand_rate is not None:
        p.set_u16(g7, "cruise smoothing", 0x705C6, var.cruise_demand_rate, "c_cru_demand_rate",
                  "Limit cruise torque-demand slew to 3.0%/100 ms (stock 5.0%/100 ms): smooths Tap+ and back-on-gas transitions with zero steep-hill or crest penalty",
                  lambda v: f"{v} ({v / 327.68:.1f}%/100ms)")
    if var.cruise_i_init_scale is not None:
        i_addr = far_ptr(prog, 0x90CC6)
        assert i_addr == 0x75F8A
        raw_i = list(stock[i_addr - CAL_BASE:i_addr - CAL_BASE + 40])
        new_i = [max(1, min(255, round(v * var.cruise_i_init_scale))) for v in raw_i]
        p.set_bytes(g7, "cruise smoothing", i_addr, new_i, "m_cru_i_init_man",
                    f"Scale cruise engagement integral seed uniformly by {var.cruise_i_init_scale:.2f}x (preserving physical speed/aero-drag ratio) to soften the first tick when resuming or setting from fuel cut",
                    f"min={min(raw_i)} max={max(raw_i)} ({min(raw_i)/1.28:.0f}..{max(raw_i)/1.28:.0f}% demand)",
                    f"min={min(new_i)} max={max(new_i)} ({min(new_i)/1.28:.0f}..{max(new_i)/1.28:.0f}% demand)")

    # =========================================================================
    # GROUP 8: 95 RON Knock Prevention & Adaptation Persistence (M8)
    # All edits strictly RETARD or preserve learned retard (never advance timing).
    # Knock sensor thresholds, -12 deg max retard, m_ign_opt_* (L2 reference),
    # warm transient retard (0x76DAC), exhaust VVT, and fueling stay 100% stock.
    # =========================================================================
    if (var.knk_adapt_decay is not None or var.knk_cell_adapt_adv is not None
            or var.ign_base_retard_counts is not None or var.va_ign_temp_base_w):
        g8 = "8. 95 RON Knock Prevention & Adaptation Persistence (M8)"
        if var.knk_adapt_decay is not None:
            p.set_u8(g8, "M8, 95 RON knock", 0x701BF, var.knk_adapt_decay, "c_knk_adapt_decay",
                     "Keep learned 60-cell per-cylinder knock retard across key-off NVM saves (stock 3 = +1.125 deg wiped per key-off, erasing 19/21 learned 95 RON cells); still unlearns cleanly on 98 RON/LPG",
                     lambda v: f"{v} (+{v * 0.375:.3f} deg/save)")
        if var.knk_cell_adapt_adv is not None:
            assert len(var.knk_cell_adapt_adv) == 6
            old_adv = [struct.unpack_from("<H", stock, 0xC884 + 2 * i)[0] for i in range(6)]
            new_adv = list(var.knk_cell_adapt_adv)
            p.set_u16_array(g8, "M8, 95 RON knock", 0x7C884, new_adv, "m_knk_cell_adapt",
                            "Calm low-rpm knock-adaptation advance recovery ([512,832,2112,3488,4992,6016] rpm): stock [34,34,...] erased ~0.375 deg/s at 1500 rpm between pulls; [6,6,...] holds 95 RON learning while still recovering cleanly on 98 RON/LPG",
                            f"{old_adv} (/256 per firing)", f"{new_adv} (/256 per firing)")
        if var.ign_base_retard_counts is not None:
            base_maps = [
                (0x76164, "m_ign_base_cam00"),
                (0x76224, "m_ign_base_cam01"),
                (0x762E4, "m_ign_base_cam10"),
                (0x763A4, "m_ign_base_cam11"),
            ]
            max_cnt = max(cnt for cols in var.ign_base_retard_counts.values() for cnt in cols.values())
            n_cells = sum(len(cols) for cols in var.ign_base_retard_counts.values())
            for addr, name in base_maps:
                raw = list(stock[addr - CAL_BASE:addr - CAL_BASE + 192])
                mod_m = list(raw)
                for r_idx, cols in var.ign_base_retard_counts.items():
                    for c_idx, cnt in cols.items():
                        assert 0 <= r_idx < 16 and 0 <= c_idx < 12 and cnt >= 0
                        idx = r_idx * 12 + c_idx
                        assert mod_m[idx] >= cnt + 20, f"{name}[{r_idx},{c_idx}] raw {mod_m[idx]} too close to floor"
                        mod_m[idx] -= cnt
                p.set_bytes(g8, "M8, 95 RON knock", addr, mod_m, name,
                            f"Surgical -{max_cnt * 0.375:.2f} deg max base-spark trim across {n_cells}/192 cells (1248-3808 rpm, medium/high load) matched identically across all 4 cam corner maps from 2026-12-30_0238_v10 95 RON knock logs; idle, light cruise <=25, >=4192 rpm, and m_ign_opt_* 100% stock",
                            "stock SA58300A (16x12 u8)", f"{n_cells} cells retarded -0.75..-2.25 deg (0 advance anywhere)")
        if var.va_ign_temp_base_w:
            va_path = SIMTEC_DIR / "sps/VA58301A.dr"
            va_bytes = va_path.read_bytes()
            va_w = list(va_bytes[0x65CC:0x65CC + 48])
            old_w = list(stock[0x65CC:0x65CC + 48])
            if var.va_ign_temp_axis_and_opt_w:
                va_ax = list(va_bytes[0x43F0:0x43F7])
                old_ax = list(stock[0x43F0:0x43F7])
                p.set_bytes(g8, "M8, hot-IAT knock", 0x743F0, va_ax, "ax_ign_temp_load",
                            "Adopt GM 2010 Euro-4 Z16XER (VA58301A) shared load axis for hot-IAT/ECT spark weight maps: drops unreachable 110 load col and shifts left to [13,26,37,48,61,68] so 0x765CC aligns to its true load breakpoints (cold/pos maps 0x765FC/0x76CEC are flat 128 -> zero cold-timing change)",
                            f"SA58300A {old_ax[1:]}", f"VA58301A {va_ax[1:]}")
            p.set_bytes(g8, "M8, hot-IAT knock", 0x765CC, va_w, "m_ign_temp_base_w",
                        "Adopt GM 2010 Euro-4 Z16XER (VA58301A) hot-IAT negative spark weight map (8x6 u8): zeroes hot retard only at idle/vacuum (load 13) while strengthening >32 C IAT retard at load 37-68",
                        f"SA58300A 8x6 (col0={old_w[0::6]})", f"VA58301A 8x6 (col0={va_w[0::6]})")
            if var.va_ign_temp_axis_and_opt_w:
                va_opt_w = list(va_bytes[0x6CBC:0x6CBC + 48])
                old_opt_w = list(stock[0x6CBC:0x6CBC + 48])
                p.set_bytes(g8, "M8, hot-IAT knock", 0x76CBC, va_opt_w, "m_ign_temp_w_opt_neg",
                            "Adopt GM 2010 Euro-4 Z16XER (VA58301A) matching opt-neg temperature weight map on shared load axis 0x743F0 (keeps v_ign_corr_cool aligned with v_ign_corr_iat; outside L2 checksum)",
                            f"SA58300A 8x6 (col0={old_opt_w[0::6]})", f"VA58301A 8x6 (col0={va_opt_w[0::6]})")
        if var.lam_dly_cat_age_max is not None:
            p.set_u8(g8, "Fuel trim hygiene", 0x7011A, var.lam_dly_cat_age_max, "c_lam_dly_adapt_cat_age_max",
                     "GM 2010 Euro-4 VA58301A catalyst-aging limit for rear-O2 switching-delay trim learning (24 vs stock 64): stops aged cats from skewing long-term fuel trims",
                     lambda v: f"{v}")

    # =========================================================================
    # GROUP 9: Low-RPM Warm Exhaust VVT Trim & Full-Load VVT Threshold (Ford SIM29-inspired)
    # Only trims rows 0-3 (512..1248 rpm) toward park (less internal EGR) so tip-in cam swing
    # drops sharply while 0ba6f6 auto-retards base spark. Rows 4-15 (1504..6600 rpm), warm idle
    # VVT (0x755C5), cold VVT, intake VVT, and VVT slew stay 100% stock.
    # =========================================================================
    if var.ex_vvt_min_raw_by_row is not None or var.cam_fl_pedal_thr is not None:
        g9 = "9. Low-RPM Warm Exhaust VVT Trim & Full-Load VVT Threshold"
        if var.ex_vvt_min_raw_by_row is not None:
            ex_addr = 0x7560D
            raw_ex = list(stock[ex_addr - CAL_BASE:ex_addr - CAL_BASE + 192])
            mod_ex = list(raw_ex)
            n_changed = 0
            for r_idx, min_raw in var.ex_vvt_min_raw_by_row.items():
                assert 0 <= r_idx <= 3, f"Low-RPM VVT trim restricted to rows 0..3 (<=1248 rpm), got row {r_idx}"
                assert 0 <= min_raw <= 171, f"Exhaust VVT raw must be <= park (171), got {min_raw}"
                for c_idx in range(12):
                    idx = r_idx * 12 + c_idx
                    if mod_ex[idx] < min_raw:
                        mod_ex[idx] = min_raw
                        n_changed += 1
            caps_str = ", ".join(f"r{r}<={(171 - v) * 0.375:.1f} deg" for r, v in sorted(var.ex_vvt_min_raw_by_row.items()))
            p.set_bytes(g9, "E1, E5, low-rpm response", ex_addr, mod_ex, "m_cam_ex_base_warm",
                        f"Cap warm part-load exhaust VVT retard strictly in 512-1248 rpm ({caps_str}; rows 4-15 / 1504-6600 rpm, idle 0x755C5, cold, intake & KTEO 100% stock): slashes low-RPM tip-in cam swing (800 rpm 27.4->0 deg, 992 rpm 39->15 deg, 1248 rpm 39->27 deg) while 0ba6f6 auto-retards base spark",
                        "stock SA58300A (38-39 deg retard @ 800-1248 rpm)", f"{n_changed}/192 cells capped toward park ({caps_str})")
        if var.cam_fl_pedal_thr is not None:
            assert 200 <= var.cam_fl_pedal_thr <= 243
            old_thr = list(stock[0x513F:0x513F + 16])
            new_thr = [var.cam_fl_pedal_thr] * 16
            p.set_bytes(g9, "WOT VVT alignment", 0x7513F, new_thr, "m_cam_fl_pedal_thr",
                        f"Lower full-load 1D VVT pedal threshold from 95.3% (243) to {var.cam_fl_pedal_thr * 100 / 255:.1f}% ({var.cam_fl_pedal_thr}, matching Ford 7M51BBC) so 1D WOT VVT engages cleanly where the pedal map already commands full load",
                        f"flat {old_thr[0]} ({old_thr[0] * 100 / 255:.1f}%)",
                        f"flat {new_thr[0]} ({new_thr[0] * 100 / 255:.1f}%)")


# ---------------------------------------------------------------------------
# Offline 10 ms Load-Change Damping Simulator (approximate moving-state FUN_0d1538 math,
# including rate_fac * gap_fac on BOTH tip-in and tip-out!)
# ---------------------------------------------------------------------------
def simulate_damping(cal_bytes: bytes, rpm: int, gear: int, profile: list[tuple[int, float]], sport: bool = False) -> list[dict]:
    dt = sv.extract_damping_tables(cal_bytes)
    if sport:
        for key, daddr in [("tipin_z1", 0x92454), ("tipin_z2", 0x92460), ("tipin_z3", 0x9246C),
                           ("tipout_z1", 0x92478), ("tipout_z2", 0x92484), ("tipout_z3", 0x92490)]:
            _, xa, ya, data = sv.load_cal_map(cal_bytes, "b2", daddr)
            dt[key] = {"x": xa, "y": ya, "z": data}
    ped_map = sv.extract_pedal_map(cal_bytes, 0x92220 if sport else 0x921CC)  # manual moving (0x7C200 / 0x7B300)

    def b2_lookup(tbl: dict, x_val: float, y_val: float) -> float:
        return interp2d(tbl["x"], tbl["y"], tbl["z"], x_val, y_val)

    def bw1_lookup(tbl: dict, x_val: float) -> float:
        return interp1d(tbl["x"], tbl["v"], x_val)

    def wb1_lookup(tbl: dict, r: float) -> float:
        return interp1d(tbl["rpm"], tbl["v"], r)

    tq_min = -800.0
    tq_max = 4000.0
    z_in_lo = wb1_lookup(dt["z_in_lo"], rpm)
    z_in_hi = wb1_lookup(dt["z_in_hi"], rpm)
    z_out_lo = wb1_lookup(dt["z_out_lo"], rpm)
    z_out_hi = wb1_lookup(dt["z_out_hi"], rpm)
    min_w = float(struct.unpack_from("<H", cal_bytes, 0x808)[0])
    rate_decay = cal_bytes[0x3E0] / 256.0

    def target_for_ped(ped_pct: float) -> float:
        dem = interp2d(ped_map["rpm"], ped_map["ped_pct"], ped_map["z"], rpm, ped_pct) / 100.0
        return tq_min + (tq_max - tq_min) * dem

    filt = target_for_ped(profile[0][1])
    prev_tgt = filt
    prev_avg = filt
    rate_acc = 0.0
    out = []
    prof_idx = 0

    for step in range(profile[-1][0] + 1):
        while prof_idx + 1 < len(profile) and step >= profile[prof_idx + 1][0]:
            prof_idx += 1
        cur_ped = profile[prof_idx][1]
        tgt = target_for_ped(cur_ped)
        avg = 0.5 * (tgt + prev_tgt)
        prev_tgt = tgt
        rate_acc = (rate_acc - prev_avg + avg) * rate_decay
        prev_avg = avg
        gap = avg - filt
        rf = bw1_lookup(dt["rate_fac"], rate_acc)
        gf = bw1_lookup(dt["gap_fac"], gap)
        rg = (rf * gf) / 65536.0

        if abs(gap) > 1e-3:
            if gap > 0:
                # 0d187a and 0d19aa can enter the next zone immediately.
                for zone, lower, upper in ((1, tq_min, z_in_lo), (2, z_in_lo, z_in_hi),
                                           (3, z_in_hi, tq_max)):
                    if filt >= avg:
                        break
                    if filt >= upper and zone != 3:
                        continue
                    n = b2_lookup(dt[f"tipin_z{zone}"], rpm / 32.0, gear)
                    pf = b2_lookup(dt[f"ped_fac{zone}"], cur_ped * 2.55, rpm / 32.0) / 256.0
                    n_eff = n * pf
                    if n_eff < 1.0:
                        filt = min(avg, upper) if zone == 1 else avg
                    else:
                        step_sz = min(max(upper - lower, min_w) / n_eff, gap) * rg
                        filt = min(avg, upper, filt + max(step_sz, 1.0))
                    if filt < upper:
                        break
            else:
                agap = -gap
                if filt > z_out_hi:
                    n = b2_lookup(dt["tipout_z3"], rpm / 32.0, gear)
                    if n < 1.0:
                        filt = max(avg, z_out_hi)
                    else:
                        zw = max(tq_max - z_out_hi, min_w)
                        step_sz = min(zw / n, agap) * rg
                        filt = max(avg, z_out_hi, filt - max(step_sz, 1.0))
                # 0d1c62 and 0d1d74 re-test the updated request in the same
                # pass. Keep the original gap factors and stop at the target.
                if z_out_lo < filt <= z_out_hi and filt > avg:
                    n = b2_lookup(dt["tipout_z2"], rpm / 32.0, gear)
                    if n < 1.0:
                        filt = avg  # 0d1d6c bypasses the lower clamp for N=0
                    else:
                        zw = max(z_out_hi - z_out_lo, min_w)
                        step_sz = min(zw / n, agap) * rg
                        filt = max(avg, z_out_lo, filt - max(step_sz, 1.0))
                if filt <= z_out_lo and filt > avg:
                    n = b2_lookup(dt["tipout_z1"], rpm / 32.0, gear)
                    if n < 1.0:
                        filt = avg
                    else:
                        zw = max(z_out_lo - tq_min, min_w)
                        step_sz = min(zw / n, agap) * rg
                        filt = max(avg, filt - max(step_sz, 1.0))

        out.append({"t_ms": step * 10, "ped": cur_ped, "tgt_nm": round(tgt / 32.0, 2), "filt_nm": round(filt / 32.0, 2)})
    return out


# ---------------------------------------------------------------------------
# Automated Safety & Guardrail Verification
# ---------------------------------------------------------------------------
def verify_safety(prog: bytes, stock: bytes, mod: bytes, edits: list[EditRecord], var: Variant) -> list[str]:
    checks: list[str] = []

    # 1. Exact size & both checksums
    assert len(mod) == len(stock) == 0xEFF0, "Calibration size mismatch"
    kind, crc_stored, crc_calc, _, _ = simtec_cks.check(mod)
    assert kind == "calibration" and crc_stored == crc_calc, f"Main CRC mismatch: {crc_stored:#x} vs {crc_calc:#x}"
    l2_stored, l2_calc, _, _ = simtec_cks.l2_sum(mod)
    assert l2_stored == l2_calc, f"Level-2 sum mismatch: {l2_stored:#x} vs {l2_calc:#x}"
    checks.append(f"PASS: Main CRC-16 = `{crc_calc:#06x}` and Level-2 sum = `{l2_calc:#010x}` both verified.")

    # 2. Exact allowlist check: EVERY changed byte in the 61,424 B file must belong to an explicit EditRecord or checksum
    allowed = set(range(0x73EDC, 0x73EE0)) | set(range(0x73EE0, 0x73EE2))
    for e in edits:
        allowed.update(range(e.addr, e.addr + e.length))
    diff_addrs = [CAL_BASE + i for i in range(len(stock)) if stock[i] != mod[i]]
    unexpected = [a for a in diff_addrs if a not in allowed]
    assert not unexpected, f"UNEXPECTED MODIFIED BYTES outside EditRecords: {[hex(a) for a in unexpected[:10]]}"
    untouched_note = (
        "optimum spark maps (L2 ref), knock thresholds/-12 deg max retard, warm transient spark retard (0x76DAC), exhaust VVT >=1504 rpm & idle/cold/intake VVT, fueling, rev limiter 100% untouched"
        if var.ex_vvt_min_raw_by_row is not None else (
            "optimum spark maps (L2 ref), knock thresholds/-12 deg max retard, warm transient spark retard (0x76DAC), exhaust VVT, fueling, rev limiter 100% untouched"
            if var.ign_base_retard_counts is not None else (
                "base/optimum spark maps, knock, VVT, fueling, rev limiter 100% untouched"
                if var.alt_filt is not None else (
                    "base/optimum spark maps, knock, VVT, fueling, rev limiter, alternator/fan load filters 100% untouched"
                    if (var.ignpath_blend_dn_flare is not None or var.ignpath_blend_dn_idle is not None) else
                    "VVT, fueling, spark, knock, rev limiter, alternator/fan load filters 100% untouched"
                )
            )
        )
    )
    checks.append(f"PASS: Exact allowlist verified — all `{len(diff_addrs)}` modified bytes belong strictly to explicit edits + checksums ({untouched_note}).")

    # 3. Zero overlap with ALL 36 Level-3 External Watchdog Q/A ranges
    for a in diff_addrs:
        for lo, hi, desc in L3_FORBIDDEN_RANGES:
            assert not (lo <= a <= hi), f"SAFETY VIOLATION: modified byte {a:#x} overlaps L3 Q/A ({desc}: {lo:#x}..{hi:#x})"
    checks.append(f"PASS: Zero overlap with all {len(L3_FORBIDDEN_RANGES)} Level-3 Watchdog Q/A protected ranges (scalars, 7 shared maps, 23 vector arrays).")

    # 4. All 4 manual pedal maps verified on their OWN descriptor axes:
    #    - 0% col = 0, 100% col = 100
    #    - strictly monotonic along pedal AND non-increasing along RPM (zero dents!)
    #    - Normal Standstill == Normal Moving, Sport Standstill == Sport Moving
    #    - Normal and Sport surfaces agree within <= 0.6% across a fine (rpm, ped) grid!
    #    - Strictly <= Level-2 monitor ceiling 0x7E75C across fine grid (1200..6750 rpm x 1..99% ped)
    l2 = sv.extract_l2_pedal_map(mod)
    pmaps = {}
    for daddr, nm in MANUAL_PEDAL_DESCS:
        pm = sv.extract_pedal_map(mod, daddr)
        pmaps[nm] = pm
        z = pm["z"]
        rpms = pm["rpm"]
        for r_i, rpm in enumerate(rpms):
            assert z[r_i][0] == 0.0, f"{nm}: non-zero 0% pedal at rpm={rpm}"
            assert abs(z[r_i][-1] - 100.0) < 0.05, f"{nm}: 100% pedal != 100 at rpm={rpm}"
            for c_i in range(1, 16):
                assert z[r_i][c_i] >= z[r_i][c_i - 1] - 0.02, f"{nm}: non-monotonic pedal at rpm={rpm}, c={c_i}"
            if r_i > 0:
                for c_i in range(1, 15):
                    assert z[r_i][c_i] <= z[r_i - 1][c_i] + 0.02, f"{nm}: RPM dent at rpm={rpm}, c={c_i}: {z[r_i][c_i]} > {z[r_i-1][c_i]}"

    if var.standstill_demand is None:
        assert mod[0xAD00:0xAF00] == mod[0xB300:0xB500], "Normal Standstill != Normal Moving"
        assert mod[0xBB00:0xBD00] == mod[0xC200:0xC400], "Sport Standstill != Sport Moving"
    elif not var.standstill_launch_assist:
        for st_nm, mv_nm in (("m_pedal_man_normal_standstill", "m_pedal_man_normal_moving"),
                             ("m_pedal_man_sport_standstill", "m_pedal_man_sport_moving")):
            st_p, mv_p = pmaps[st_nm], pmaps[mv_nm]
            for r_i, rpm in enumerate(st_p["rpm"]):
                for c_i in range(16):
                    if rpm <= 1000:
                        assert abs(st_p["z"][r_i][c_i] - mv_p["z"][r_i][c_i]) < 0.05, (
                            f"{st_nm} != {mv_nm} at low rpm={rpm}, c={c_i}: {st_p['z'][r_i][c_i]} vs {mv_p['z'][r_i][c_i]}"
                        )
                    else:
                        assert st_p["z"][r_i][c_i] <= mv_p["z"][r_i][c_i] + 0.05, (
                            f"{st_nm} > {mv_nm} at rpm={rpm}, c={c_i}"
                        )
    if var.standstill_demand is not None or var.verify_neutral_stability:
        # Verify neutral governor stability: strictly decreasing net target torque across 1000..3200 rpm at light pedal
        n_st = pmaps["m_pedal_man_normal_standstill"]
        gov_rpms = [1000, 1200, 1600, 2000, 2400, 3200]
        for ped in (2.4, 5.1, 7.5, 10.2, 12.5, 14.9):
            tqs = []
            for r in gov_rpms:
                tq_min = interp1d([800, 1000, 1200, 1600, 2000, 2400, 3200], [-10, -16, -19, -22, -23, -24, -26], r)
                tq_max = interp1d([800, 1000, 1200, 1600, 2000, 2400, 3200], [100, 108, 118, 128, 138, 145, 150], r)
                dem = interp2d(n_st["rpm"], n_st["ped_pct"], n_st["z"], r, ped) / 100.0
                tqs.append(tq_min + (tq_max - tq_min) * dem)
            assert all(tqs[i + 1] < tqs[i] for i in range(len(tqs) - 1)), f"Neutral governor non-decreasing at ped={ped}%: {tqs}"
        if var.reserve_kmh is not None:
            # Same loss and maximum torque figures, at the pedal that holds each rpm in neutral: more rpm must mean less torque, Normal and Sport
            def net_nm(pm: dict, r: float, ped: float) -> float:
                ax = [800, 1000, 1200, 1600, 2000, 2400, 3200]
                lo, hi = interp1d(ax, [-10, -16, -19, -22, -23, -24, -26], r), interp1d(ax, [100, 108, 118, 128, 138, 145, 150], r)
                return lo + (hi - lo) * interp2d(pm["rpm"], pm["ped_pct"], pm["z"], r, ped) / 100.0
            holds = []
            hold_maps = (("Normal", "m_pedal_man_normal_standstill"), ("Sport", "m_pedal_man_sport_standstill")) if var.standstill_demand is not None else (("Normal", "m_pedal_man_normal_moving"), ("Sport", "m_pedal_man_sport_moving"))
            for lbl, nm in hold_maps:
                steep = []
                for r in range(1200, 3001, 100):
                    ped = next(q / 20.0 for q in range(1, 2000) if net_nm(pmaps[nm], r, q / 20.0) > 0.0)
                    steep.append(((net_nm(pmaps[nm], r + 200, ped) - net_nm(pmaps[nm], r - 200, ped)) / 0.4, r, ped))
                assert max(steep)[0] < 0.0, f"{lbl} does not steady itself in neutral: {max(steep)}"
                holds.append(f"{lbl} at most `{max(steep)[0]:+.1f} Nm/1000 rpm` ({max(steep)[1]} rpm, {max(steep)[2]:.1f}% pedal)")
            checks.append(f"PASS: Neutral hold 1200..3000 rpm: torque falls as rpm rises at the balancing pedal: {', '.join(holds)}.")

    max_l2_excess = -999.0
    max_ns_diff = 0.0
    norm_pm = pmaps["m_pedal_man_normal_moving"]
    sport_pm = pmaps["m_pedal_man_sport_moving"]
    n_pts = 0
    for rpm in range(400, 6751, 50):
        for ped in range(1, 100):
            vn = interp2d(norm_pm["rpm"], norm_pm["ped_pct"], norm_pm["z"], rpm, ped)
            vs = interp2d(sport_pm["rpm"], sport_pm["ped_pct"], sport_pm["z"], rpm, ped)
            max_ns_diff = max(max_ns_diff, abs(vn - vs))
            if rpm >= 1200:
                l2_v = interp2d(l2["rpm"], l2["ped_pct"], l2["z"], rpm, ped)
                max_l2_excess = max(max_l2_excess, vn - l2_v, vs - l2_v)
                assert vn <= l2_v and vs <= l2_v, f"Pedal exceeds L2 monitor at rpm={rpm}, ped={ped}%: N={vn:.1f}, S={vs:.1f}, L2={l2_v:.1f}"
                n_pts += 1
    if var.sport_demand is None:
        assert max_ns_diff <= 1.2, f"Normal vs Sport interpolation diff too large: {max_ns_diff:.2f}%"
        ns_note = f"Normal vs Sport max diff `{max_ns_diff:.2f}%`"
    else:
        ns_note = f"Sport asks for up to `{max_ns_diff:.0f}%` more than Normal"
    checks.append(f"PASS: All 4 pedal maps verified on exact own descriptor axes — zero RPM dents, {ns_note}, max vs L2 monitor across `{n_pts}` grid points = `{max_l2_excess:+.2f}%` (strictly below ceiling).")

    # 5. Sport tip-in & tip-out damping match Normal byte-for-byte
    damp_pairs = [(0x922D8, 0x92454), (0x922E4, 0x92460), (0x922F0, 0x9246C),
                     (0x92368, 0x92478), (0x92374, 0x92484), (0x92380, 0x92490)]
    for n_d, s_d in damp_pairs:
        na, sa = far_ptr(prog, n_d) - CAL_BASE, far_ptr(prog, s_d) - CAL_BASE
        nv, sp = mod[na:na + 64], mod[sa:sa + 64]
        if var.sport_passes is None:
            assert nv == sp, f"Sport damping {s_d:#x} != Normal {n_d:#x}"
        else:
            # never slower than Normal, never 0 or 1 in gear (= instant jump), and neutral (columns 0-2) = 1st gear unless in no_gear_passes
            is_tipin = n_d in (0x922D8, 0x922E4, 0x922F0)
            min_raw = 3 if is_tipin else 2  # tip-in multiplies by 255>>8 (truncating), so raw>=3 guarantees >=2 effective passes (20 ms)
            n0_n, n0_s = (var.no_gear_passes or {}).get(n_d), (var.no_gear_passes or {}).get(s_d)
            assert all(sp[i] <= nv[i] for i in range(64)), f"Sport ramp {s_d:#x} slower than Normal"
            assert all(sp[8 * k + c] >= min_raw for k in range(8) for c in range(3 if (not is_tipin and n0_s is not None) else 0, 8)), f"Sport ramp {s_d:#x} out of bounds (min {min_raw})"
            for t, d in ((nv, n_d), (sp, s_d)):
                n0 = (var.no_gear_passes or {}).get(d)
                assert all(t[8 * k + c] == (t[8 * k + 3] if n0 is None else n0) for k in range(8) for c in range(3)), f"Neutral ramp at {d:#x}"
                if n0 is not None:
                    assert n0 <= min(t[3:8]), f"No-gear ramp slower than gear at {d:#x}"
                    if is_tipin:      # with the smallest pedal factor it must not become 0 (= jump)
                        fa = far_ptr(prog, {0x922D8: 0x92344, 0x92454: 0x92344, 0x922E4: 0x92350, 0x92460: 0x92350, 0x922F0: 0x9235C, 0x9246C: 0x9235C}[d]) - CAL_BASE
                        assert (n0 * min(mod[fa:fa + 16])) >> 8 >= 1, f"No-gear ramp at {d:#x}"
    checks.append("PASS: Sport tip-in AND tip-out damping maps (all 6) match Normal byte-for-byte." if var.sport_passes is None else
                  "PASS: All 12 ramps (Normal and Sport): neutral = 1st gear, >=20 ms effective (even after tip-in >>8 truncation), Sport never slower than Normal." if not var.no_gear_passes else
                  "PASS: All 12 ramps (Normal and Sport): never a jump, Sport never slower than Normal; neutral = 1st gear except tip-in zones 2 and 3, which are quicker while the ECU sees no gear: "
                  + ", ".join(f"{d:#x} {n}" for d, n in var.no_gear_passes.items()) + " passes.")

    # 6. Real car pedal sweep L2 correlation test
    if PEDAL_SWEEP.exists():
        rows = [json.loads(line) for line in PEDAL_SWEEP.read_text().splitlines() if line.strip()]
        o1, o2 = struct.unpack_from("<HH", mod, 0x3A6A)
        g1, g2 = mod[0x3A53], mod[0x3A54]
        rest_p1 = min(r["p1"] for r in rows)
        rest_p2 = min(r["p2"] for r in rows)
        main_z1 = mod[0x3F4] * 4 + mod[0x3F8]
        main_z2 = mod[0x3F5] * 4 + mod[0x3F9]
        assert main_z1 >= rest_p1 + 15 and main_z2 >= rest_p2 + 8
        max_diff = max(abs(min(255, (max(0, r["p1"] - o1) * g1) >> 8) - min(255, (max(0, r["p2"] - o2) * g2) >> 7)) for r in rows)
        assert max_diff < 20
        checks.append(f"PASS: Real car pedal sweep ({len(rows)} samples): rest P1={rest_p1}/P2={rest_p2} vs zero {main_z1}/{main_z2} ADC; max L2 |mon_p1-mon_p2| = `{max_diff}` (fault tol >= 75).")

    # 7. Anti-stall L2 mirrors & idle targets <= L2 cap (and warm idle == stock 780/850!)
    assert mod[0x012B] == mod[0x3A23] and mod[0x0696:0x0698] == mod[0x3A68:0x3A6A] and mod[0x0694:0x0696] == mod[0x3A66:0x3A68]
    l2_cap = min(mod[0xE8E2 + i] * 32 for i in range(5))
    idle_ect_ax = [mod[0x0EF7 + i] * 0.75 - 48.0 for i in range(mod[0x0EF6])]
    cat_ect_ax = [mod[0x4480 + i] * 0.75 - 48.0 for i in range(mod[0x447F])]
    cat_bump = list(struct.unpack_from("<4H", mod, 0xCFF4))  # 0x91F5A: 4 x u16 [0, 0, 50, 50] rpm
    base_idle = [struct.unpack_from("<H", mod, 0xD014 + 2 * i)[0] for i in range(6)]
    ac_idle = [struct.unpack_from("<H", mod, 0xCFDC + 2 * i)[0] for i in range(6)]
    assert base_idle[5] == 780 and ac_idle[5] == 850, "Warm idle must stay stock 780/850 rpm!"
    peak_idle = (0.0, 0.0, "")
    for t_q4 in range(-120, 361):  # -30.0 .. +90.0 C in 0.25 C steps
        t = t_q4 / 4.0
        bump = interp1d(cat_ect_ax, cat_bump, t) if 17.25 <= t < 39.75 else 0.0
        for lbl, tbl in (("base", base_idle), ("A/C", ac_idle)):
            val = interp1d(idle_ect_ax, tbl, t) + bump
            if val > peak_idle[0]:
                peak_idle = (val, t, lbl)
    assert peak_idle[0] <= l2_cap, f"Cold idle + cat bump exceeds L2 cap {l2_cap}: {peak_idle}"
    oil_note = "no oil-floor lift below 120 C oil" if var.oil_idle_floor[3] <= 780 else "the oil floor lifts idle above ~110 C oil"
    checks.append(f"PASS: Anti-stall mirrors match; warm idle tables stay exact stock (`780`/`850 rpm`; {oil_note}); peak cold idle + cat bump = `{peak_idle[0]:.0f} rpm` at `{peak_idle[1]:.2f} C` ({peak_idle[2]}, < `{l2_cap} rpm` L2 cap).")

    # 8. Simulated WOT->0% lift-off unloads positive torque fast (well inside L2's 280 ms hold) and settles within 1.0 s
    sim_out = simulate_damping(mod, rpm=2500, gear=2, profile=[(0, 90.0), (5, 0.0), (150, 0.0)])
    final_nm = sim_out[-1]["tgt_nm"]
    t_pos = next((pt["t_ms"] - 50 for pt in sim_out if pt["t_ms"] >= 50 and pt["filt_nm"] <= 5.0), None)
    t_settle = next((pt["t_ms"] - 50 for pt in sim_out if pt["t_ms"] >= 50 and abs(pt["filt_nm"] - final_nm) <= 2.0), None)
    assert t_pos is not None and t_pos <= 200, f"Tip-out positive-torque unload too slow for L2 monitor: {t_pos} ms"
    assert t_settle is not None and t_settle <= 1000, f"Tip-out full settle too slow: {t_settle} ms"
    checks.append(f"PASS: Modelled 0d1538 90%->0% lift-off (2500 rpm, 2nd gear) drops <=+5 Nm in `{t_pos} ms` (L2 hold 280 ms) and settles to overrun in `{t_settle} ms`.")

    if var.label != "v1":
        checks += verify_v2(stock, mod, pmaps, l2, var)

    # 9. Fan hysteresis & spark-retard-only sanity
    f_up = [struct.unpack_from("<H", mod, 0x132E + 2 * i)[0] * 0.1875 - 48 for i in range(5)]
    f_dn = [struct.unpack_from("<H", mod, 0x133A + 2 * i)[0] * 0.1875 - 48 for i in range(5)]
    if var.custom_cooling:
        assert f_up[1] > f_dn[1] > 96.0 and f_up[2] > f_dn[2] > f_up[1]
        checks.append(f"PASS: Fan hysteresis valid — S1 ON `{f_up[1]:.1f} C` / OFF `{f_dn[1]:.1f} C` (>96 C stat), S2 ON `{f_up[2]:.1f} C` / OFF `{f_dn[2]:.1f} C`.")
    elif var.overheat_protection == "stock_tstat":
        assert mod[0x132E:0x1344] == stock[0x132E:0x1344] and mod[0x362] == stock[0x362]
        assert mod[0x36B] == 213 and struct.unpack_from("<H", mod, 0x786)[0] == 870
        checks.append(f"PASS: Stock 105 C fan curves preserved (S1 ON `{f_up[1]:.1f} C` / OFF `{f_dn[1]:.1f} C`) with conservative overheat guard (tstat force-open `111.75 C`, A/C cut `115.1 C`, OLS overheat `119.25 C`) and 7,500 km OLS.")
    else:
        assert mod[0x132E:0x1344] == stock[0x132E:0x1344] and mod[0x36B] == stock[0x36B] and mod[0x362] == stock[0x362]
        checks.append(f"PASS: Stock 105 C thermostat cooling & Oil Life System 100% preserved — S1 ON `{f_up[1]:.1f} C` / OFF `{f_dn[1]:.1f} C`, S2 ON `{f_up[2]:.1f} C` / OFF `{f_dn[2]:.1f} C`.")

    if var.ign_base_retard_counts is not None:
        for base_off in (0x6164, 0x6224, 0x62E4, 0x63A4):
            for i in range(192):
                assert mod[base_off + i] <= stock[base_off + i], f"SPARK SAFETY VIOLATION: advanced timing at 0x{CAL_BASE + base_off + i:05X}"
        assert mod[0x6814:0x6BD4] == stock[0x6814:0x6BD4], "m_ign_opt_* must remain 100% stock"
        checks.append("PASS: Base spark edits strictly retard-only (zero advance in any cell of all 4 cam corner maps); all 5 m_ign_opt_* maps 100% stock.")

    if var.rolling_idle_kmh is not None:
        assert mod[0x4484] == 6, "Rolling idle axis length byte 0x74484 must stay 6"
        ri_kmh = list(mod[0x4485:0x4485 + 6])
        ri_rpm = [struct.unpack_from("<H", mod, 0xD038 + 2 * i)[0] for i in range(6)]
        assert ri_kmh == sorted(ri_kmh) and ri_kmh[0] == 0 and ri_kmh[1] >= 7
        assert ri_rpm[0] <= 780 and ri_rpm[1] <= 780 and max(ri_rpm) <= l2_cap and ri_rpm == sorted(ri_rpm)
        checks.append(f"PASS: Rolling idle floor verified (`{ri_kmh}` km/h -> `{ri_rpm}` rpm; strictly <=780 rpm up to `{ri_kmh[1]} km/h`, max `{max(ri_rpm)}` < `{l2_cap}` L2 cap).")

    if var.ex_vvt_min_raw_by_row is not None:
        # Rows 4..15 (1504..6600 rpm) must be 100% stock; rows 0..3 strictly stock <= mod <= 171 (park)
        assert mod[0x560D + 4 * 12:0x560D + 16 * 12] == stock[0x560D + 4 * 12:0x560D + 16 * 12], "Exhaust VVT rows 4..15 must remain 100% stock"
        for i in range(4 * 12):
            assert stock[0x560D + i] <= mod[0x560D + i] <= 171, f"Exhaust VVT safety violation at row {i // 12} col {i % 12}"
        # Warm idle VVT (0x755C5), cold VVT (0x75285/0x75345), intake VVT (0x756CD), slew maps (0x74B70/0x74BD0) 100% stock
        assert mod[0x55C5:0x560D] == stock[0x55C5:0x560D], "Idle VVT maps must remain 100% stock"
        assert mod[0x5285:0x5405] == stock[0x5285:0x5405], "Cold VVT maps must remain 100% stock"
        assert mod[0x56CD:0x56CD + 192] == stock[0x56CD:0x56CD + 192], "Warm intake VVT map must remain 100% stock"
        assert mod[0x4B70:0x4C30] == stock[0x4B70:0x4C30], "VVT slew maps must remain 100% stock"
        checks.append("PASS: Warm exhaust VVT trim strictly in 512-1248 rpm moving toward park only (rows 4-15 >=1504 rpm, idle, cold, intake & slew 100% stock).")

    if var.cam_fl_pedal_thr is not None:
        thr = list(mod[0x513F:0x513F + 16])
        assert thr == [var.cam_fl_pedal_thr] * 16 and 200 <= thr[0] <= 243
        checks.append(f"PASS: Full-load 1D VVT pedal threshold = `{thr[0]}` (`{thr[0] * 100 / 255:.1f}%` pedal, flat across all 16 RPM cells).")

    return checks


def verify_v2(stock: bytes, mod: bytes, pmaps: dict, l2: dict, var: Variant) -> list[str]:
    """Extra checks added with v2."""
    out: list[str] = []

    # Pedal path in raw ADC counts: main scaling (0cddb0) + map vs monitor scaling (0a560c) + monitor map, every count and rpm
    z1, f1 = mod[0x3F4] * 4 + mod[0x3F8], mod[0x3F1] * 4 - mod[0x3F6]
    o1, g1 = struct.unpack_from("<H", mod, 0x3A6A)[0], mod[0x3A53]
    worst = (-999.0, 0, 0)
    for rpm in range(600, 6751, 50):
        for adc in range(200, 769):
            main = min(255, (max(0, adc - z1) << 8) // (f1 - z1))
            mon = min(255, (max(0, adc - o1) * g1) >> 8)
            lim = interp2d(l2["rpm"], l2["ped_pct"], l2["z"], rpm, mon * 100.0 / 255.0)
            for pm in pmaps.values():
                worst = max(worst, (interp2d(pm["rpm"], pm["ped_pct"], pm["z"], rpm, main * 100.0 / 255.0) - lim, rpm, adc))
    # The monitor itself tolerates 25/128 = 19.5% (0x73ACE); allow only rounding of the two scalings here.
    assert worst[0] <= 1.0, f"Pedal above L2 monitor in ADC domain: {worst}"
    out.append(f"PASS: Pedal sensor counts 200..768 x 600..6750 rpm, integer scaling on both sides: request vs L2 monitor map "
               f"worst `{worst[0]:+.2f}%` at {worst[1]} rpm / {worst[2]} ADC (monitor tolerance 19.5%).")

    # Cold idle reserve = stock (0bc00a: map * weight * 4 / 256), warm reserve up by at most 25%
    ect = [-30.0, -20.25, -9.75, 0.0, 20.25, 39.75, 60.0, 90.0]
    def ratio(t: float) -> float:
        m = [struct.unpack_from("<H", c, 0xDB62)[0] * interp1d(ect, list(c[0x80FA:0x8102]), t) for c in (stock, mod)]
        return m[1] / m[0]
    cold = [ratio(t) for t in range(-30, 61)]
    assert 0.98 <= min(cold) and max(cold) <= 1.02, f"Cold idle reserve not stock: {min(cold):.3f}..{max(cold):.3f}"
    out.append(f"PASS: Idle torque reserve vs stock: `{min(cold):.2f}x..{max(cold):.2f}x` from -30 to 60 C, "
               f"`{ratio(80):.2f}x` at 80 C, `{ratio(90):.2f}x` at 90 C.")

    # Sport never asks for less than Normal (beyond table rounding)
    n_pm, s_pm = pmaps["m_pedal_man_normal_moving"], pmaps["m_pedal_man_sport_moving"]
    low = min(interp2d(s_pm["rpm"], s_pm["ped_pct"], s_pm["z"], rpm, ped) - interp2d(n_pm["rpm"], n_pm["ped_pct"], n_pm["z"], rpm, ped)
              for rpm in range(600, 6751, 50) for ped in range(1, 100))
    assert low >= -1.0, f"Sport below Normal by {low:.2f}%"
    out.append(f"PASS: Sport never asks for less than Normal (worst `{low:+.2f}%`).")

    # Pedal curve smoothness (no flat-then-surge L2-ceiling knee across 1200..6000 rpm, 2..55% pedal)
    knee_summary = []
    smooth_maps = [("Normal", n_pm), ("Sport", s_pm)]
    if var.standstill_demand is not None:
        smooth_maps.append(("Normal standstill", sv.extract_pedal_map(mod, 0x921D8)))
        smooth_maps.append(("Sport standstill", sv.extract_pedal_map(mod, 0x9222C)))
    for lbl, pm in smooth_maps:
        worst_6k = (0.0, 0, "")
        worst_all = (0.0, 0, "")
        pa = pm["ped_pct"]
        for r_i, rpm in enumerate(pm["rpm"]):
            if rpm < 1200:
                continue
            slopes = [(pa[c - 1], pa[c], (pm["z"][r_i][c] - pm["z"][r_i][c - 1]) / (pa[c] - pa[c - 1]))
                      for c in range(2, len(pa) - 1) if pa[c] <= 55.0]
            for k in range(1, len(slopes)):
                if slopes[k - 1][2] > 0.1:
                    rec = (slopes[k][2] / slopes[k - 1][2], rpm, f"{slopes[k - 1][0]:.0f}-{slopes[k - 1][1]:.0f}%->{slopes[k][0]:.0f}-{slopes[k][1]:.0f}%")
                    worst_all = max(worst_all, rec)
                    if rpm <= 6000:
                        worst_6k = max(worst_6k, rec)
        assert worst_6k[0] <= 1.65, f"{lbl} pedal has sharp knee <=6000 rpm: {worst_6k}"
        assert worst_all[0] <= 1.90, f"{lbl} pedal has sharp knee at 6800 rpm: {worst_all}"
        knee_summary.append(f"{lbl} `{worst_6k[0]:.2f}x` @ {worst_6k[1]} rpm")
    out.append(f"PASS: Pedal curve smoothness (max upward slope jump 1200..6000 rpm, 2..55% pedal, limit 1.65x): {', '.join(knee_summary)}.")

    # Lift-off must unload positive torque well inside the L2 280 ms hold everywhere, not only at 2500 rpm in 2nd
    for sport in (False, True):
        slow_pos = (0, 0, 0)
        slow_all = (0, 0, 0)
        for rpm in (1000, 1500, 2500, 4000, 6000):
            for gear in range(0, 6):
                sim = simulate_damping(mod, rpm, gear, [(0, 99.0), (5, 0.0), (150, 0.0)], sport)
                tp = next((q["t_ms"] - 50 for q in sim if q["t_ms"] >= 50 and q["filt_nm"] <= 5.0), 9999)
                ta = next((q["t_ms"] - 50 for q in sim if q["t_ms"] >= 50 and abs(q["filt_nm"] - sim[-1]["tgt_nm"]) <= 2.0), 9999)
                slow_pos = max(slow_pos, (tp, rpm, gear))
                slow_all = max(slow_all, (ta, rpm, gear))
        assert slow_pos[0] <= 200, f"Tip-out positive-torque unload too slow (sport={sport}): {slow_pos}"
        assert slow_all[0] <= 1000, f"Tip-out full settle too slow (sport={sport}): {slow_all}"
        out.append(f"PASS: {'Sport' if sport else 'Normal'} full-pedal lift-off simulated at 1000..6000 rpm in neutral and gears 1-5: "
                   f"slowest <=+5 Nm `{slow_pos[0]} ms` (L2 hold 280 ms), full overrun `{slow_all[0]} ms`.")

    # Stock standstill air-prefill reserve 0x701AA stays stock (128): verified spark-retarded in 0ab596 + 0d1ed4 (0x704D1 = 1),
    # so it adds zero steady flywheel torque; pedal curve keeps gentle first touch and wide low-RPM modulation.
    assert mod[0x1AA] == stock[0x1AA] == 128 and mod[0x4D1] == 1
    st_pm = sv.extract_pedal_map(stock, 0x921D8)
    for rpm in (700.0, 800.0, 900.0, 1000.0):
        was = interp2d(st_pm["rpm"], st_pm["ped_pct"], st_pm["z"], rpm, 1.0)
        now = max(interp2d(pm["rpm"], pm["ped_pct"], pm["z"], rpm, 1.0) for pm in pmaps.values())
        assert now <= 14.0 and now < was, f"First touch too strong at {rpm:.0f} rpm: {now:.1f}% vs stock standstill {was:.1f}%"
        if rpm == 800.0:
            note = f"{now:.1f}% (stock standstill map {was:.1f}%)"
    out.append(f"PASS: Stock standstill air-prefill reserve preserved (`0x701AA = 128`, spark-retarded via `0x704D1 = 1`); first touch (1% pedal, 800 rpm) asks for `{note}`.")

    # Same fuel cut in neutral and in gear, with and without A/C
    fc_noac = var.fc_exit_warm_rpm32
    fc_ac = var.fc_exit_warm_ac_rpm32 if var.fc_exit_warm_ac_rpm32 is not None else fc_noac
    fc_noac_rpm = fc_noac * 32
    fc_ac_rpm = fc_ac * 32
    fcd_g0 = var.fc_delay_g0 if var.fc_delay_g0 is not None else var.fc_delay
    assert all(struct.unpack_from("<H", mod, 0xD600 + 2 * (r * 7 + c))[0] == (fcd_g0 if c == 0 else var.fc_delay)
               for r in range(8) for c in range(7))
    for base, expected_val, lbl in ((0x70F5, fc_noac, "A/C off"), (0x7073, fc_ac, "A/C on")):
        rows = [[mod[base + 7 * t + g] for t in range(6)] for g in range(7)]
        assert all(row[5] == expected_val and row == sorted(row, reverse=True) for row in rows), (
            f"Fuel-return rpm ({lbl}) must be {expected_val * 32} warm and not rise with coolant"
        )
    fcd_desc = f"`{var.fc_delay / 100:.2f} s` in neutral and every gear" if fcd_g0 == var.fc_delay else f"`{fcd_g0 / 100:.2f} s` in neutral / `{var.fc_delay / 100:.2f} s` in gears 1-6"
    if fc_ac == fc_noac:
        out.append(f"PASS: Fuel-cut delay {fcd_desc}; warm fuel return at `{fc_noac_rpm} rpm` in every gear, A/C on or off (entry ~{fc_noac_rpm + 288}-{fc_noac_rpm + 384} rpm).")
    else:
        out.append(f"PASS: Fuel-cut delay {fcd_desc}; warm fuel return at `{fc_noac_rpm} rpm` A/C off / `{fc_ac_rpm} rpm` A/C on in every gear (50 C & 80 C flat).")

    # Warm oil-temp idle floor stays <= 780 rpm through 120 C modelled oil
    oil_floor = [struct.unpack_from("<H", mod, 0xD02C + 2 * i)[0] for i in range(6)]
    assert oil_floor[3] <= 780 and oil_floor == sorted(oil_floor), f"Unexpected oil idle floor: {oil_floor}"
    out.append(f"PASS: Oil-temp idle floor `{oil_floor}` keeps warm idle strictly <= `780 rpm` up to `120 C` modelled oil.")

    # Fuel-cut re-entry: staged when coasting back (mode 2), at once on pedal (mode 3, stock)
    mode = lambda c, m: [struct.unpack_from("<H", c, 0x1972 + 2 * m + 6 * st)[0] for st in range(4)]
    if var.fc_reentry_tags_aligned:
        exp_m1 = [0x0000, 0x0000, 0x3089, 0x506E]
        exp_m2 = [0x1040, 0x0000, 0x0000, 0x0000]
        assert mode(mod, 1) == exp_m1 and mode(mod, 2) == exp_m2 and mode(mod, 3) == [0] * 4
        assert [w & 0xFF for w in mode(mod, 1)] == [w & 0xFF for w in mode(stock, 1)]
        assert [w & 0xFF for w in mode(mod, 2)] == [w & 0xFF for w in mode(stock, 2)]
    else:
        exp_m2 = list(var.fc_reentry_mode2) + [0] * (4 - len(var.fc_reentry_mode2))
        assert mode(mod, 2) == exp_m2 and mode(mod, 1) == mode(stock, 1) and mode(mod, 3) == mode(stock, 3) == [0] * 4
    if var.fc_reentry_mode2 == (0x2088, 0x1040):
        m2_desc = "6/8, 7/8, all"
    elif var.fc_reentry_mode2 == (0x5089, 0x4040):
        m2_desc = "5/8, 7/8, all (Z16XER-native 0x5089/0x4040)"
    else:
        m2_desc = ", ".join(f"{8 - bin(w & 0xFF).count('1')}/8" for w in var.fc_reentry_mode2) + ", all (Z16XER-native)"
    grad = struct.unpack_from("b", mod, 0x9F0)[0]
    assert grad == (-62 if var.fc_reentry_cancel_grad is None else var.fc_reentry_cancel_grad) and -62 <= grad <= -16
    out.append(f"PASS: Fuel return while coasting is staged ({m2_desc}), at once when rpm falls by {-grad * 32} rpm/s or more; cut-in ramp and return on pedal are stock.")

    # Approximate 40 ms Level-2 mon_perm_tq (filtered request proxy, fixed 50 Nm tolerance) (0a8634/0a58c2) debounce check across WOT -> 0% lift-offs (rpm x gear x Normal/Sport)
    worst_l2_deb = (0, "", 0, 0)
    for sport in (False, True):
        for rpm in (1000, 1500, 2500, 4000, 6000):
            for gear in range(0, 6):
                sim = simulate_damping(mod, rpm, gear, [(0, 99.0), (5, 0.0), (200, 0.0)], sport)
                u0 = max(0.0, sim[4]["filt_nm"])
                perm_u_prev = u0
                y_hi = u0
                hold = 7
                deb = 0
                for step in range(5, len(sim)):
                    if (step - 5) % 4 == 0:
                        if hold > 0:
                            hold -= 1
                        else:
                            y_hi = (2671.0 * perm_u_prev + 13713.0 * y_hi) / 16384.0
                        perm_u_prev = 0.0
                        act = max(0.0, sim[step]["filt_nm"])
                        deb = min(12, deb + 1) if (act - y_hi > 50.0) else max(0, deb - 1)
                        if deb > worst_l2_deb[0]:
                            worst_l2_deb = (deb, "Sport" if sport else "Normal", rpm, gear)
    assert worst_l2_deb[0] == 0, f"Level-2 mon_perm_tq debounce non-zero on lift-off: {worst_l2_deb}"
    out.append("PASS: Approximate 40 ms Level-2 mon_perm_tq (filtered request proxy, fixed 50 Nm tolerance) (0a8634/0a58c2) debounce over 99%->0% lift-offs (1000..6000 rpm, neutral & gears 1-5, Normal & Sport): max `0/12`.")

    if var.tipin_ped_fac_z12 != (255,) * 4 or var.tipin_ped_fac_z3 != (255,) * 4:
        prog, eff = STOCK_PROG.read_bytes(), {}
        for sp, descs in (("Normal", (0x922D8, 0x922E4, 0x922F0)), ("Sport", (0x92454, 0x92460, 0x9246C))):
            for z, (rd, fd) in enumerate(zip(descs, (0x92344, 0x92350, 0x9235C)), 1):
                f = var.tipin_ped_fac_z3 if z == 3 else var.tipin_ped_fac_z12
                assert f[0] == 255 and f[1] >= 200 and all(a >= b for a, b in zip(f, f[1:])), "Light presses must stay smooth and monotonic"
                fa = far_ptr(prog, fd) - CAL_BASE
                assert list(mod[fa:fa + 16]) == [v for v in f for _ in range(4)], f"Pedal factor {fd:#x}"
                ra = far_ptr(prog, rd) - CAL_BASE
                min_ramp = min(mod[ra:ra + 64])
                eff[sp, z] = [(min_ramp * v) >> 8 for v in f]
                assert min(eff[sp, z]) >= 2, f"{sp} zone {z} falls below 20 ms at high pedal: {eff[sp, z]}"
                if z == 3 and var.label == "v5":
                    v2_passes = 12          # Normal zone 3 in v2, v3 and v4
                    assert sp == "Sport" or eff[sp, z][-1] >= v2_passes, f"Zone 3 quicker than v2 and v4 at high pedal: {eff[sp, z]}"
        out.append("PASS: Tip-in zones 1 / 2 / 3 shorten smoothly with pedal, equal at every rpm, never under 20 ms (min cell): " + "; ".join(
            f"{sp} " + ", ".join("/".join(str(10 * v) for v in t) for t in zip(eff[sp, 1], eff[sp, 2], eff[sp, 3])) + " ms" for sp in ("Normal", "Sport")) + " at 0, 14, 30, 60% pedal.")

    if var.reserve_kmh is not None:
        lo_kmh, hi_kmh = mod[0x045E], mod[0x045D]
        assert (lo_kmh, hi_kmh) == var.reserve_kmh and 0 < lo_kmh < hi_kmh <= 15, f"Reserve speed limits: {lo_kmh}/{hi_kmh}"
        fade_in, fade_out = struct.unpack_from("<HH", mod, 0x05A8)
        dn_res = struct.unpack_from("<H", mod, 0x0594)[0]
        # 0d0814 steps every 20 ms, 0d1ed4 every 10 ms: spark must take over at least as fast as the extra air comes in
        assert 2 * dn_res >= fade_in and mod[0x04D1] == 1, f"Spark hand-over {dn_res}/10 ms slower than reserve fade-in {fade_in}/20 ms"
        res_new, res_old = struct.unpack_from("<64H", mod, 0xDBF2), struct.unpack_from("<64H", stock, 0xDBF2)
        assert all(n == o or (var.reserve_from_nm is not None and n == 0x8000 and i in (17, 25, 33)) for i, (n, o) in enumerate(zip(res_new, res_old))), "Reserve is only taken away at light load"
        ax_nm = struct.unpack_from("<8H", mod, 0x4804)
        assert mod[0x01AA] == stock[0x01AA] and all(a < b for a, b in zip(ax_nm, ax_nm[1:])), "Reserve gain stock, axis rising"
        size = "map and gain stock" if var.reserve_from_nm is None else f"gain stock, no reserve below `{var.reserve_from_nm:g} Nm` from 1216 rpm up, full size from 50 Nm"
        out.append(f"PASS: Air reserve {size}; active below `{lo_kmh} km/h`, off above `{hi_kmh} km/h`, fades `{65535 / fade_in * 0.02:.1f} s` in / "
                   f"`{65535 / fade_out * 0.02:.1f} s` out; spark hand-over `{65535 / dn_res * 0.01:.1f} s`, never slower than the reserve builds.")

    if var.strict_no_gear_specific:
        prog_b = STOCK_PROG.read_bytes()
        for daddr in (0x922D8, 0x922E4, 0x922F0, 0x92368, 0x92374, 0x92380,
                      0x92454, 0x92460, 0x9246C, 0x92478, 0x92484, 0x92490,
                      0x923F8, 0x923D4):
            da = far_ptr(prog_b, daddr) - CAL_BASE
            for r in range(8):
                row = list(mod[da + 8 * r + (3 if daddr in (var.no_gear_passes or {}) else 0):da + 8 * (r + 1)])
                assert len(set(row)) == 1, f"Gear-specific damping row at desc {daddr:#x} row {r}: {row}"
        for r in range(6):
            row = [struct.unpack_from("<H", mod, 0xCE68 + 2 * (r * 7 + c))[0] for c in range(7)]
            assert len(set(row)) == 1, f"Gear-specific m_fuelcut_rpm_offset row {r}: {row}"
        for base, name in ((0x70F5, "m_fc_exit_no_ac"), (0x7073, "m_fc_exit_ac")):
            for r, temp in ((4, "50C"), (5, "80C")):
                row = list(mod[base + 7 * r:base + 7 * (r + 1)])
                assert len(set(row)) == 1, f"Gear-specific {name}_{temp} row: {row}"
        z_lo = [(struct.unpack_from("<H", mod, 0xDF4A + 2 * i)[0] - 0x8000) / 32.0 for i in range(8)]
        z_hi = [(struct.unpack_from("<H", mod, 0xDF5A + 2 * i)[0] - 0x8000) / 32.0 for i in range(8)]
        assert all(lo < 0.0 < hi for lo, hi in zip(z_lo, z_hi)), f"Invalid zero-crossing band: lo={z_lo}, hi={z_hi}"
        out.append(f"PASS: Strict non-gear-specific check — all 14 damping maps ({'8 cols' if not var.no_gear_passes else 'all gears'} equal), all 6 fuel-cut offset rows (7 cols equal), and 50 C/80 C fuel-return rows A/C off & on (7 cols equal) are uniform across {'neutral & ' if not var.no_gear_passes else ''}all gears; Zone 2 spans `{z_lo[0]:+.1f}..{z_hi[0]:+.1f} Nm` across zero torque.")

        # Upgraded Level-2 mon_perm_tq (0a8634/0a58c2) check using real m_mon_tq_tol (0x73ACE) + air-charge lag
        tol_rpm_ax = [mod[0x3A91 + i] * 32.0 for i in range(mod[0x3A90])]
        tol_perm_ax = [mod[0x3A96 + i] * 2.0 for i in range(mod[0x3A95])]
        tol_grid = [[mod[0x3ACE + r * len(tol_perm_ax) + c] * 2.0 for c in range(len(tol_perm_ax))]
                    for r in range(len(tol_rpm_ax))]

        def real_tol_nm(rpm_v: float, perm_nm: float) -> float:
            return interp2d(tol_rpm_ax, tol_perm_ax, tol_grid, rpm_v, perm_nm)

        # (1) 3-zone branch + conservative 150 ms air-charge lag, zero spark retard, zero floor
        loss_nm = 18.0
        alpha_3z = 1.0 - math.exp(-10.0 / 150.0)
        worst_3z = (0, -999.0, "", 0, 0)
        for sport in (False, True):
            for rpm in (1000, 1500, 2500, 4000, 6000):
                for gear in range(0, 6):
                    sim = simulate_damping(mod, rpm, gear, [(0, 99.0), (5, 0.0), (250, 0.0)], sport)
                    u0 = max(0.0, sim[4]["filt_nm"] + loss_nm)
                    air_ind = u0
                    perm_u_prev = u0
                    y_hi = u0
                    hold = 7
                    deb = 0
                    for step in range(5, len(sim)):
                        req_ind = max(0.0, sim[step]["filt_nm"] + loss_nm)
                        air_ind += alpha_3z * (req_ind - air_ind)
                        if (step - 5) % 4 == 0:
                            if hold > 0:
                                hold -= 1
                            else:
                                y_hi = (2671.0 * perm_u_prev + 13713.0 * y_hi) / 16384.0
                            perm_u_prev = 0.0
                            exc = max(0.0, air_ind - y_hi)
                            margin_exc = exc - real_tol_nm(rpm, y_hi)
                            deb = min(12, deb + 1) if margin_exc > 0.0 else max(0, deb - 1)
                            if (deb, margin_exc) > (worst_3z[0], worst_3z[1]):
                                worst_3z = (deb, margin_exc, "Sport" if sport else "Normal", rpm, gear)
        assert worst_3z[0] == 0, f"Level-2 3-zone air-lag debounce non-zero: {worst_3z}"
        out.append(
            f"PASS: Level-2 3-zone check with `m_mon_tq_tol` (`0x73ACE`) + 150 ms air lag (no spark retard, zero floor): "
            f"max `{worst_3z[0]}/12`, worst `(excess-tol)` = `{worst_3z[1]:+.1f} Nm` ({worst_3z[2]} {worst_3z[3]} rpm g{worst_3z[4]})."
        )

        # (2) Idle branch (m_tipout_idle 0x7771A) + 80 ms air-charge lag, zero spark retard
        dt = sv.extract_damping_tables(mod)
        _, xa_id, ya_id, data_id = sv.load_cal_map(mod, "b2", 0x923D4)
        alpha_id = 1.0 - math.exp(-10.0 / 80.0)
        rate_decay = mod[0x3E0] / 256.0
        tq_min_id, tq_max_id = -loss_nm * 32.0, 115.0 * 32.0
        span_id = tq_max_id - tq_min_id
        worst_id = (0, -999.0, 0, 0, 0)
        slowest_id_ms = 0
        for ect_c, rpm, floor_nm in ((80, 1300, 14.0), (50, 1350, 16.0), (25, 1600, 20.0), (0, 1800, 26.0)):
            for gear in (0, 2):
                n_passes = interp2d(xa_id, ya_id, data_id, rpm / 32.0, gear)
                filt = tq_max_id
                prev_tgt = tq_max_id
                prev_avg = tq_max_id
                rate_acc = 0.0
                air_ind = filt / 32.0 + loss_nm
                u0 = air_ind
                perm_u_prev = u0
                y_hi = u0
                hold = 7
                deb = 0
                t_zero = None
                for step in range(300):
                    tgt = tq_min_id
                    avg = 0.5 * (tgt + prev_tgt)
                    prev_tgt = tgt
                    rate_acc = (rate_acc - prev_avg + avg) * rate_decay
                    prev_avg = avg
                    gap = avg - filt
                    rf = interp1d(dt["rate_fac"]["x"], dt["rate_fac"]["v"], rate_acc)
                    gf = interp1d(dt["gap_fac"]["x"], dt["gap_fac"]["v"], gap)
                    rg = (rf * gf) / 65536.0
                    if gap < 0.0:
                        if n_passes < 1.0:
                            filt = avg
                        else:
                            step_sz = min(span_id / n_passes, -gap) * rg
                            filt = max(avg, filt - max(step_sz, 1.0))
                    req_ind = max(0.0, filt / 32.0 + loss_nm)
                    air_ind += alpha_id * (req_ind - air_ind)
                    if t_zero is None and (air_ind - loss_nm) <= 0.0:
                        t_zero = step * 10
                    if step % 4 == 0:
                        if hold > 0:
                            hold -= 1
                        else:
                            y_hi = (2671.0 * perm_u_prev + 13713.0 * y_hi) / 16384.0
                        perm_u_prev = floor_nm
                        exc = max(0.0, air_ind - y_hi)
                        margin_exc = exc - real_tol_nm(rpm, y_hi)
                        deb = min(12, deb + 1) if margin_exc > 0.0 else max(0, deb - 1)
                        if (deb, margin_exc) > (worst_id[0], worst_id[1]):
                            worst_id = (deb, margin_exc, ect_c, rpm, gear)
                slowest_id_ms = max(slowest_id_ms, t_zero if t_zero is not None else 9999)
        assert worst_id[0] == 0, f"Level-2 idle-branch air-lag debounce non-zero: {worst_id}"
        out.append(
            f"PASS: Level-2 idle-branch check (`m_tipout_idle` + real `m_mon_tq_tol`, 80 ms air lag, no spark retard, 0-80 C, g0 & g2): "
            f"slowest `<=0 Nm` = `{slowest_id_ms} ms`, max `{worst_id[0]}/12`, worst `(excess-tol)` = `{worst_id[1]:+.1f} Nm` "
            f"({worst_id[2]} C / {worst_id[3]} rpm g{worst_id[4]})."
        )
    return out


# ---------------------------------------------------------------------------
# Generate the DIFF and compare files
# ---------------------------------------------------------------------------
def write_diff_md(prog: bytes, stock: bytes, mod: bytes, edits: list[EditRecord], checks: list[str], var: Variant):
    diff_offsets = [i for i in range(len(stock)) if stock[i] != mod[i]]
    ranges: list[tuple[int, int]] = []
    for off in diff_offsets:
        if ranges and off == ranges[-1][1] + 1:
            ranges[-1] = (ranges[-1][0], off)
        else:
            ranges.append((off, off))

    lines: list[str] = [
        f"# Stock vs Custom {var.label} Calibration Diff (`SA58300A.dr` → `SA58300A_custom_{var.label}.dr`)",
        "",
        "Auto-generated by `ecu/simtec75/custom/build.py`. Compare files directly with:",
        "```bash",
        f"cmp -l ecu/simtec75/custom/stock/SA58300A.dr ecu/simtec75/custom/out/SA58300A_custom_{var.label}.dr",
        f"python3 -m tools.simtec_cks verify ecu/simtec75/custom/out/SA58300A_custom_{var.label}.dr",
        "```",
        "",
        "## File & Checksum Summary",
        "",
        f"- **Stock file:** `stock/SA58300A.dr` (SHA-256 `{hashlib.sha256(stock).hexdigest()[:16]}…`, 61,424 bytes)",
        f"- **Custom {var.label} file:** `out/SA58300A_custom_{var.label}.dr` (SHA-256 `{hashlib.sha256(mod).hexdigest()[:16]}…`, 61,424 bytes)",
        f"- **Total modified bytes:** `{len(diff_offsets)}` bytes across `{len(ranges)}` contiguous ranges (including checksum bytes at `0x73EDC..0x73EE1`)",
        "",
        "## Automated Safety Verification",
        "",
    ]
    for c in checks:
        lines.append(f"- {c}")

    lines += ["", "## Structured Parameter Diff by Group", ""]
    groups = list(dict.fromkeys(e.group for e in edits))
    for g in groups:
        lines += [f"### {g}", "", f"| Address | Size | Parameter | Complaints | Stock | Custom {var.label} | Reason |", "|---|---:|---|---|---|---|---|"]
        for e in edits:
            if e.group == g:
                lines.append(f"| `{e.addr:#07x}` | {e.length} B | `{e.name}` | {e.complaints} | {e.before_summary} | {e.after_summary} | {e.reason} |")
        lines.append("")

    # Pedal map tables using EXACT descriptor axes (Normal 0x74260)
    pm = sv.extract_pedal_map(mod, 0x921CC)
    l2 = sv.extract_l2_pedal_map(mod)
    cols = [0, 1, 2, 3, 5, 7, 8, 9, 10, 11, 12, 13, 14, 15]
    # Also fix compare_html subtitle when A/C on != A/C off, and show standstill curve if distinct
    lines += [
        f"## Manual Pedal Map — Normal Moving (`0x7B300`, exact 16-bit RPM axis × `0x74260`)"
        if var.standstill_demand is not None else
        "## Unified Manual Pedal Map — Normal (`0x7AD00` = `0x7B300`, exact 16-bit RPM axis × `0x74260`)",
        "*(Standstill `0x7AD00` matches Moving `<=1000 rpm` and tapers smoothly `>=1200 rpm` as a neutral speed governor; Sport has its own curves below.)*"
        if var.standstill_demand is not None else
        ("*(Sport `0x7BB00` = `0x7C200` is resampled onto its own `0x74271` pedal axis so Normal and Sport match everywhere.)*"
         if var.sport_demand is None else "*(Sport has its own curve, see the next table.)*"),
        "",
        "| RPM \\ Pedal % | " + " | ".join(f"{pm['ped_pct'][c]:.1f}%" for c in cols) + " |",
        "|---|" + "|".join(["---:"] * len(cols)) + "|",
    ]
    for r_i, rpm in enumerate(pm["rpm"]):
        lines.append(f"| **{rpm}** | " + " | ".join(f"{pm['z'][r_i][c]:.1f}" for c in cols) + " |")

    if var.standstill_demand is not None:
        st_pm = sv.extract_pedal_map(mod, 0x921D8)
        lines += ["", "## Standstill Governor Pedal Map — Normal (`0x7AD00`, `0x74260` pedal axis)", "",
                  "| RPM \\ Pedal % | " + " | ".join(f"{st_pm['ped_pct'][c]:.1f}%" for c in cols) + " |",
                  "|---|" + "|".join(["---:"] * len(cols)) + "|"]
        for r_i, rpm in enumerate(st_pm["rpm"]):
            lines.append(f"| **{rpm}** | " + " | ".join(f"{st_pm['z'][r_i][c]:.1f}" for c in cols) + " |")

    if var.sport_demand is not None:
        sp = sv.extract_pedal_map(mod, 0x92220)
        lines += ["", "## Sport Pedal Map (`0x7BB00` = `0x7C200`, `0x74271` pedal axis)", "",
                  "| RPM \\ Pedal % | " + " | ".join(f"{x:.1f}%" for x in sp["ped_pct"]) + " |",
                  "|---|" + "|".join(["---:"] * len(sp["ped_pct"])) + "|"]
        lines += [f"| **{rpm}** | " + " | ".join(f"{v:.1f}" for v in row) + " |" for rpm, row in zip(sp["rpm"], sp["z"])]

    lines += [
        "",
        "### Pedal Map Headroom vs Level-2 Monitor (`0x7E75C`, negative = safely below ceiling)",
        "",
        "| RPM \\ Pedal % | " + " | ".join(f"{pm['ped_pct'][c]:.1f}%" for c in cols[1:-1]) + " |",
        "|---|" + "|".join(["---:"] * (len(cols) - 2)) + "|",
    ]
    for r_i, rpm in enumerate(pm["rpm"]):
        if rpm >= 1200:
            diffs = []
            for c in cols[1:-1]:
                l2_v = interp2d(l2["rpm"], l2["ped_pct"], l2["z"], rpm, pm["ped_pct"][c])
                diffs.append(f"{pm['z'][r_i][c] - l2_v:+.1f}")
            lines.append(f"| **{rpm}** | " + " | ".join(diffs) + " |")

    lines += ["", "## Raw Contiguous Changed Address Ranges", "", f"| Cal Address Range | Length | Stock (first 8 B) | Custom {var.label} (first 8 B) |", "|---|---:|---|---|"]
    for lo, hi in ranges:
        ln = hi - lo + 1
        s_hex = " ".join(f"{b:02x}" for b in stock[lo:min(hi + 1, lo + 8)]) + (" …" if ln > 8 else "")
        m_hex = " ".join(f"{b:02x}" for b in mod[lo:min(hi + 1, lo + 8)]) + (" …" if ln > 8 else "")
        lines.append(f"| `{CAL_BASE + lo:#07x}–{CAL_BASE + hi:#07x}` | {ln} B | `{s_hex}` | `{m_hex}` |")

    var.diff_md.write_text("\n".join(lines) + "\n")


def write_compare_html(stock: bytes, mod: bytes, var: Variant):
    has_sport = var.sport_demand is not None

    def phys_curve(cal_b: bytes, map_desc: int, rpm: int) -> list[dict]:
        pm = sv.extract_pedal_map(cal_b, map_desc)
        z1 = cal_b[0x3F4] * 4 + cal_b[0x3F8]
        f1 = cal_b[0x3F1] * 4 - cal_b[0x3F6]
        pts = []
        for i in range(101):
            adc = 200.0 + (768.0 - 200.0) * (i / 100.0)
            ped = max(0.0, min(100.0, (adc - z1) * 100.0 / (f1 - z1)))
            dem = interp2d(pm["rpm"], pm["ped_pct"], pm["z"], rpm, ped)
            pts.append({"x": i, "y": round(dem, 2)})
        return pts

    l2 = sv.extract_l2_pedal_map(mod)
    def l2_phys(rpm: int) -> list[dict]:
        o1 = struct.unpack_from("<H", mod, 0x3A6A)[0]
        g1 = mod[0x3A53]
        pts = []
        for i in range(101):
            adc = 200.0 + (768.0 - 200.0) * (i / 100.0)
            mp = min(255.0, max(0.0, (adc - o1) * g1 / 256.0)) * 100.0 / 255.0
            dem = interp2d(l2["rpm"], l2["ped_pct"], l2["z"], rpm, mp)
            pts.append({"x": i, "y": round(dem, 2)})
        return pts

    prof_small = [(0, 0.0), (5, 15.0), (100, 15.0)]
    prof_blip = [(0, 0.0), (5, 40.0), (23, 0.0), (80, 0.0)]
    prof_lift = [(0, 60.0), (5, 0.0), (100, 0.0)]

    def pedal_set(rpm: int) -> dict:
        d = {
            "stock_stand": phys_curve(stock, 0x921D8, rpm),
            "stock_move": phys_curve(stock, 0x921CC, rpm),
            "custom": phys_curve(mod, 0x921CC, rpm),
            "l2": l2_phys(rpm),
        }
        if var.standstill_demand is not None:
            d["custom_stand"] = phys_curve(mod, 0x921D8, rpm)
        if has_sport:
            d["custom_sport"] = phys_curve(mod, 0x92220, rpm)
        return d

    def sim_set(rpm: int, gear: int, prof: list[tuple[int, float]]) -> dict:
        d = {
            "stock": simulate_damping(stock, rpm, gear, prof, sport=False),
            "custom": simulate_damping(mod, rpm, gear, prof, sport=False),
        }
        if has_sport:
            d["custom_sport"] = simulate_damping(mod, rpm, gear, prof, sport=True)
        return d

    def fan_thresholds(cal_b: bytes) -> dict:
        up = [round(struct.unpack_from("<H", cal_b, 0x132E + 2 * i)[0] * 0.1875 - 48.0, 1) for i in range(5)]
        dn = [round(struct.unpack_from("<H", cal_b, 0x133A + 2 * i)[0] * 0.1875 - 48.0, 1) for i in range(5)]
        return {
            "s1_on": up[1], "s1_off": dn[1],
            "s2_on": up[2], "s2_off": dn[2],
            "thst_open": round(cal_b[0x36B] * 0.75 - 48.0, 1),
            "afterrun": round(cal_b[0x362] * 0.75 - 48.0, 1),
            "ac_cut": round(struct.unpack_from("<H", cal_b, 0x786)[0] * 0.1875 - 48.0, 1),
            "ols_warn": round(cal_b[0x2A8] * 0.75 - 48.0, 1) if cal_b[0x4B4] else None,
        }

    oil_ax = [mod[0x4474 + i] - 40 for i in range(6)]
    data = {
        "label": var.label,
        "has_sport": has_sport,
        "pedal_800": pedal_set(800),
        "pedal_2000": pedal_set(2000),
        "pedal_5000": pedal_set(5000),
        "sim_small": sim_set(1500, 2, prof_small),
        "sim_blip": sim_set(2000, 2, prof_blip),
        "sim_lift": sim_set(2500, 2, prof_lift),
        "cold_idle": {
            "ect": [-30, -15, 0, 25, 50, 80],
            "stock": [struct.unpack_from("<H", stock, 0xD014 + 2 * i)[0] for i in range(6)],
            "custom": [struct.unpack_from("<H", mod, 0xD014 + 2 * i)[0] for i in range(6)],
            "custom_ac": [struct.unpack_from("<H", mod, 0xCFDC + 2 * i)[0] for i in range(6)],
        },
        "oil_idle": {
            "oil": oil_ax[2:],  # [105, 120, 130, 140] C
            "stock": [struct.unpack_from("<H", stock, 0xD02C + 2 * i)[0] for i in range(2, 6)],
            "custom": [struct.unpack_from("<H", mod, 0xD02C + 2 * i)[0] for i in range(2, 6)],
        },
        "fc_exit": {
            "gears": ["N", "1st", "2nd", "3rd", "4th", "5th"],
            "stock_noac": [stock[0x70F5 + 5 * 7 + g] * 32 for g in range(6)],
            "stock_ac": [stock[0x7073 + 5 * 7 + g] * 32 for g in range(6)],
            "custom_noac": [mod[0x70F5 + 5 * 7 + g] * 32 for g in range(6)],
            "custom_ac": [mod[0x7073 + 5 * 7 + g] * 32 for g in range(6)],
        },
        "cooling": {
            "stock": {**fan_thresholds(stock), "stat": 105.0},
            "custom": {**fan_thresholds(mod), "stat": 96.0 if var.custom_cooling else 105.0},
        },
    }

    html = f"""<!doctype html>
<html lang="en"><head><meta charset="utf-8"><title>Simtec 75 Custom {var.label} vs Stock</title>
<style>
  :root {{
    --bg-card: var(--card, #161b22);
    --bg-plot: var(--code-background, #0d1117);
    --fg: var(--foreground, #e6edf3);
    --fg-muted: var(--muted-foreground, #8b949e);
    --bd: var(--border, #30363d);
    --rad: var(--radius, 8px);
    --c-red: var(--destructive, #f85149);
    --c-amber: var(--warning, #d29922);
    --c-green: var(--success, #3fb950);
    --c-blue: var(--info, #58a6ff);
    --c-purple: #c084fc;
  }}
  html, body {{ margin:0; padding:0; font-family: var(--font-sans, system-ui, -apple-system, sans-serif); color: var(--fg); }}
  .grid {{ display:grid; grid-template-columns:repeat(auto-fit, minmax(320px, 1fr)); gap:12px; }}
  .card {{ background: var(--bg-card); border:1px solid var(--bd); border-radius: var(--rad); padding:14px 16px; }}
  .card h2 {{ font-size:13px; font-weight:600; margin:0 0 2px; color: var(--fg); }}
  .card .sub {{ font-size:11px; color: var(--fg-muted); margin:0 0 8px; }}
  svg {{ width:100%; height:200px; display:block; background: var(--bg-plot); border-radius:6px; }}
  .leg {{ display:flex; flex-wrap:wrap; gap:10px; font-size:11px; color: var(--fg-muted); margin-top:7px; }}
  .dot {{ display:inline-block; width:9px; height:9px; border-radius:2px; margin-right:4px; vertical-align:middle; }}
</style></head><body>
<div class="grid" id="grid"></div>
<script>
const D = {json.dumps(data)};
const L = D.label;
const cs = getComputedStyle(document.documentElement);
const C = {{
  red: cs.getPropertyValue('--c-red').trim() || '#f85149',
  amber: cs.getPropertyValue('--c-amber').trim() || '#d29922',
  green: cs.getPropertyValue('--c-green').trim() || '#3fb950',
  blue: cs.getPropertyValue('--c-blue').trim() || '#58a6ff',
  purple: cs.getPropertyValue('--c-purple').trim() || '#bc8cff',
  muted: cs.getPropertyValue('--fg-muted').trim() || '#8b949e',
  grid: cs.getPropertyValue('--bd').trim() || '#21262d',
}};

function makeChart(title, sub, xlabel, ylabel, xmin, xmax, ymin, ymax, series, xticks) {{
  const W=460, H=210, ml=46, mr=14, mt=12, mb=30;
  const sx = x => ml + (x - xmin) / (xmax - xmin) * (W - ml - mr);
  const sy = y => H - mb - (y - ymin) / (ymax - ymin) * (H - mt - mb);
  let g = '';
  for (let i=0;i<=5;i++) {{
    const yv = ymin + (ymax-ymin)*i/5, yp = sy(yv);
    g += `<line x1="${{ml}}" y1="${{yp}}" x2="${{W-mr}}" y2="${{yp}}" stroke="${{C.grid}}" stroke-opacity="0.5"/>`;
    g += `<text x="${{ml-6}}" y="${{yp+3.5}}" text-anchor="end" fill="${{C.muted}}" font-size="10">${{Math.round(yv)}}</text>`;
  }}
  const xlist = xticks || Array.from({{length:6}}, (_,i) => [xmin + (xmax-xmin)*i/5, String(Math.round(xmin + (xmax-xmin)*i/5))]);
  for (const [xv, xl] of xlist) {{
    const xp = sx(xv);
    g += `<line x1="${{xp}}" y1="${{mt}}" x2="${{xp}}" y2="${{H-mb}}" stroke="${{C.grid}}" stroke-opacity="0.5"/>`;
    g += `<text x="${{xp}}" y="${{H-mb+13}}" text-anchor="middle" fill="${{C.muted}}" font-size="10">${{xl}}</text>`;
  }}
  let paths = '';
  for (const s of series) {{
    if (!s || !s.pts) continue;
    const d = s.pts.map((p,i)=>(i?'L':'M')+sx(p.x).toFixed(1)+','+sy(p.y).toFixed(1)).join(' ');
    paths += `<path d="${{d}}" fill="none" stroke="${{s.color}}" stroke-width="${{s.w||2}}" ${{s.dash?`stroke-dasharray="${{s.dash}}"`:''}}/>`;
    if (s.dots) {{
      for (const p of s.pts) paths += `<circle cx="${{sx(p.x).toFixed(1)}}" cy="${{sy(p.y).toFixed(1)}}" r="3" fill="${{s.color}}"/>`;
    }}
  }}
  const leg = series.filter(Boolean).map(s=>`<span><i class="dot" style="background:${{s.color}}"></i>${{s.name}}</span>`).join('');
  return `<div class="card"><h2>${{title}}</h2><p class="sub">${{sub}}</p>
    <svg viewBox="0 0 ${{W}} ${{H}}">${{g}}${{paths}}
      <text x="${{(ml+W-mr)/2}}" y="${{H-4}}" text-anchor="middle" fill="${{C.muted}}" font-size="10">${{xlabel}}</text>
      <text x="11" y="${{(mt+H-mb)/2}}" text-anchor="middle" fill="${{C.muted}}" font-size="10" transform="rotate(-90,11,${{(mt+H-mb)/2}})">${{ylabel}}</text>
    </svg><div class="leg">${{leg}}</div></div>`;
}}

function makeCoolingChart() {{
  const W=460, H=210, ml=52, mr=26, mt=16, mb=30;
  const tmin=90, tmax=125;
  const sx = t => ml + (t - tmin) / (tmax - tmin) * (W - ml - mr);
  let g = '';
  for (let t=90; t<=125; t+=5) {{
    const x = sx(t);
    g += `<line x1="${{x}}" y1="${{mt}}" x2="${{x}}" y2="${{H-mb}}" stroke="${{C.grid}}" stroke-opacity="0.5"/>`;
    g += `<text x="${{x}}" y="${{H-mb+13}}" text-anchor="middle" fill="${{C.muted}}" font-size="10">${{t}}°</text>`;
  }}
  const rows = [
    {{name: 'Stock', y: 60, d: D.cooling.stock, col: C.red}},
    {{name: L,       y: 132, d: D.cooling.custom, col: C.green}},
  ];
  let body = '';
  for (const r of rows) {{
    body += `<text x="${{ml-8}}" y="${{r.y+4}}" text-anchor="end" fill="${{r.col}}" font-size="11" font-weight="600">${{r.name}}</text>`;
    body += `<line x1="${{ml}}" y1="${{r.y}}" x2="${{W-mr}}" y2="${{r.y}}" stroke="${{C.grid}}" stroke-width="2"/>`;
    // Fan S1 band (OFF -> ON)
    body += `<rect x="${{sx(r.d.s1_off)}}" y="${{r.y-12}}" width="${{sx(r.d.s1_on)-sx(r.d.s1_off)}}" height="24" rx="3" fill="${{C.blue}}" fill-opacity="0.35" stroke="${{C.blue}}" stroke-width="1.2"/>`;
    body += `<text x="${{(sx(r.d.s1_off)+sx(r.d.s1_on))/2}}" y="${{r.y-16}}" text-anchor="middle" fill="${{C.blue}}" font-size="9">S1 ${{r.d.s1_off}}–${{r.d.s1_on}}</text>`;
    // Fan S2 band (OFF -> ON)
    body += `<rect x="${{sx(r.d.s2_off)}}" y="${{r.y-12}}" width="${{sx(r.d.s2_on)-sx(r.d.s2_off)}}" height="24" rx="3" fill="${{C.amber}}" fill-opacity="0.35" stroke="${{C.amber}}" stroke-width="1.2"/>`;
    body += `<text x="${{(sx(r.d.s2_off)+sx(r.d.s2_on))/2}}" y="${{r.y+23}}" text-anchor="middle" fill="${{C.amber}}" font-size="9">S2 ${{r.d.s2_off}}–${{r.d.s2_on}}</text>`;
    // Thermostat marker
    body += `<line x1="${{sx(r.d.stat)}}" y1="${{r.y-16}}" x2="${{sx(r.d.stat)}}" y2="${{r.y+16}}" stroke="${{C.green}}" stroke-width="2" stroke-dasharray="2,2"/>`;
    body += `<text x="${{sx(r.d.stat)}}" y="${{r.y+28}}" text-anchor="middle" fill="${{C.green}}" font-size="9">Stat ${{r.d.stat}}°</text>`;
    // Overheat markers
    const marks = [
      {{t: r.d.thst_open, lbl: 'Thst', dy: -26, c: C.purple}},
      {{t: r.d.ac_cut, lbl: 'A/C cut', dy: -16, c: C.red}},
      r.d.ols_warn ? {{t: r.d.ols_warn, lbl: 'OLS', dy: 23, c: C.red}} : null,
    ].filter(Boolean);
    for (const m of marks) {{
      body += `<circle cx="${{sx(m.t)}}" cy="${{r.y}}" r="3.5" fill="${{m.c}}"/>`;
      body += `<text x="${{sx(m.t)}}" y="${{r.y+m.dy}}" text-anchor="middle" fill="${{m.c}}" font-size="9">${{m.lbl}} ${{m.t}}°</text>`;
    }}
  }}
  const leg = [
    [C.green, 'Thermostat opening'],
    [C.blue, 'Fan Stage 1 (OFF–ON)'],
    [C.amber, 'Fan Stage 2 (OFF–ON)'],
    [C.purple, 'Map-stat force-open'],
    [C.red, 'A/C cut / OLS overheat'],
  ].map(([c,n])=>`<span><i class="dot" style="background:${{c}}"></i>${{n}}</span>`).join('');
  const csub = D.cooling.custom.stat === 105
    ? `Stock 105 °C map thermostat, fan thresholds, afterrun, and Oil Life System 100% preserved`
    : `Stock (105 °C stat, S1 OFF +3.6 °C above stat) vs ${{L}} (96 °C stat, S1 OFF +0.9 °C above stat)`;
  return `<div class="card"><h2>Cooling Fan, Thermostat &amp; Overheat Ladder</h2>
    <p class="sub">${{csub}}</p>
    <svg viewBox="0 0 ${{W}} ${{H}}">${{g}}${{body}}
      <text x="${{(ml+W-mr)/2}}" y="${{H-4}}" text-anchor="middle" fill="${{C.muted}}" font-size="10">Coolant Temperature (°C)</text>
    </svg><div class="leg">${{leg}}</div></div>`;
}}

const grid = document.getElementById('grid');
const normLbl = D.has_sport ? `${{L}} Normal` : `${{L}} (all modes)`;
const simPts = (arr, maxT, key) => arr.filter(p=>p.t_ms<=maxT).map(p=>({{x:p.t_ms, y:p[key]}}));

grid.innerHTML = [
  makeChart('Pedal Curve @ 800 RPM (Pull-Away / Slow Roll)',
    "One curve at all speeds: stronger than Stock Moving without Stock Standstill's binary jump",
    'Physical Pedal Travel (%)', 'Torque Demand (%)', 0, 100, 0, 115, [
    {{name:'Stock Standstill (<3 km/h)', color:C.red, pts:D.pedal_800.stock_stand}},
    {{name:'Stock Moving (>7 km/h)', color:C.amber, pts:D.pedal_800.stock_move}},
    {{name:normLbl, color:C.green, w:2.6, pts:D.pedal_800.custom}},
    D.has_sport ? {{name:`${{L}} Sport`, color:C.blue, w:2.2, pts:D.pedal_800.custom_sport}} : null,
    {{name:'L2 Safety Ceiling', color:C.muted, dash:'4,4', pts:D.pedal_800.l2}},
  ]),
  makeChart('Pedal Curve @ 2000 RPM (Everyday Driving)',
    D.pedal_2000.custom_stand
      ? "Uses ~80% of physical pedal travel; standstill governor tapers smoothly for steady neutral hold"
      : "One curve at all speeds (~80% pedal travel); gentle light-pedal RPM taper keeps neutral 2000 rpm steady",
    'Physical Pedal Travel (%)', 'Torque Demand (%)', 0, 100, 0, 115, [
    {{name:'Stock Standstill', color:C.red, pts:D.pedal_2000.stock_stand}},
    {{name:'Stock Moving', color:C.amber, pts:D.pedal_2000.stock_move}},
    {{name:normLbl, color:C.green, w:2.6, pts:D.pedal_2000.custom}},
    D.pedal_2000.custom_stand ? {{name:`${{L}} Standstill (gov)`, color:C.purple, w:2.0, dash:'5,3', pts:D.pedal_2000.custom_stand}} : null,
    D.has_sport ? {{name:`${{L}} Sport`, color:C.blue, w:2.2, pts:D.pedal_2000.custom_sport}} : null,
    {{name:'L2 Safety Ceiling', color:C.muted, dash:'4,4', pts:D.pedal_2000.l2}},
  ]),
  makeChart('Pedal Curve @ 5000 RPM (High RPM vs. Safety Ceiling)',
    'Both Normal and Sport taper smoothly under the L2 safety ceiling with no flat-then-surge knee',
    'Physical Pedal Travel (%)', 'Torque Demand (%)', 0, 100, 0, 115, [
    {{name:'Stock Moving', color:C.amber, pts:D.pedal_5000.stock_move}},
    {{name:normLbl, color:C.green, w:2.6, pts:D.pedal_5000.custom}},
    D.has_sport ? {{name:`${{L}} Sport`, color:C.blue, w:2.2, pts:D.pedal_5000.custom_sport}} : null,
    {{name:'L2 Safety Ceiling', color:C.muted, dash:'4,4', pts:D.pedal_5000.l2}},
  ]),
  makeChart('Small Tip-In (0 → 15% pedal, 1500 RPM, 2nd)',
    'Removes low-pedal slowdown creep so gentle inputs respond cleanly',
    'Time (ms)', 'Torque (Nm)', 0, 800, -30, 50, [
    {{name:'Stock (laggy creep)', color:C.red, w:2.2, pts:simPts(D.sim_small.stock, 800, 'filt_nm')}},
    {{name:`${{L}} Normal`, color:C.green, w:2.6, pts:simPts(D.sim_small.custom, 800, 'filt_nm')}},
    D.has_sport ? {{name:`${{L}} Sport`, color:C.blue, w:2.2, pts:simPts(D.sim_small.custom_sport, 800, 'filt_nm')}} : null,
    {{name:`${{L}} Normal target`, color:C.muted, dash:'3,3', w:1.2, pts:simPts(D.sim_small.custom, 800, 'tgt_nm')}},
  ]),
  makeChart('Downshift Blip (0 → 40% for 180 ms, 2000 RPM, 2nd)',
    'Quick throttle blips now reach target instead of getting swallowed by in-gear damping',
    'Time (ms)', 'Torque (Nm)', 0, 700, -30, 115, [
    {{name:'Stock (swallowed)', color:C.red, w:2.2, pts:simPts(D.sim_blip.stock, 700, 'filt_nm')}},
    {{name:`${{L}} Normal`, color:C.green, w:2.6, pts:simPts(D.sim_blip.custom, 700, 'filt_nm')}},
    D.has_sport ? {{name:`${{L}} Sport`, color:C.blue, w:2.2, pts:simPts(D.sim_blip.custom_sport, 700, 'filt_nm')}} : null,
    {{name:`${{L}} Normal target`, color:C.muted, dash:'3,3', w:1.2, pts:simPts(D.sim_blip.custom, 700, 'tgt_nm')}},
  ]),
  makeChart('Lift-Off (60% → 0% pedal, 2500 RPM, 2nd)',
    "Eliminates stock's 10 ms cliff drop (earthquake) and long heavy-flywheel overhang",
    'Time (ms)', 'Torque (Nm)', 0, 900, -30, 130, [
    {{name:'Stock (10 ms cliff + long tail)', color:C.red, w:2.2, pts:simPts(D.sim_lift.stock, 900, 'filt_nm')}},
    {{name:`${{L}} Normal (smooth ease)`, color:C.green, w:2.6, pts:simPts(D.sim_lift.custom, 900, 'filt_nm')}},
    D.has_sport ? {{name:`${{L}} Sport (quicker ease)`, color:C.blue, w:2.2, pts:simPts(D.sim_lift.custom_sport, 900, 'filt_nm')}} : null,
  ]),
  makeChart('Cold Idle Targets (Warm Stays Stock 780 / 850)',
    'Higher cold idle only; stays safely under the 1216 rpm L2 monitor cap even with +50 rpm cat bump',
    'Coolant Temp (°C)', 'Target RPM', -30, 85, 700, 1250, [
    {{name:'Stock Base (780 warm)', color:C.red, dots:true, pts:D.cold_idle.ect.map((t,i)=>({{x:t,y:D.cold_idle.stock[i]}}))}},
    {{name:`${{L}} Base (780 warm)`, color:C.green, w:2.6, dots:true, pts:D.cold_idle.ect.map((t,i)=>({{x:t,y:D.cold_idle.custom[i]}}))}},
    {{name:`${{L}} A/C On (850 warm)`, color:C.blue, w:2, dots:true, pts:D.cold_idle.ect.map((t,i)=>({{x:t,y:D.cold_idle.custom_ac[i]}}))}},
    {{name:'L2 Cap (1216)', color:C.muted, dash:'4,4', pts:[{{x:-30,y:1216}},{{x:85,y:1216}}]}},
  ]),
  makeChart('Hot Oil-Temp Idle Floor (105–140 °C Modelled Oil)',
    'No idle lift below 120 °C oil; boosts circulation only when oil gets genuinely hot',
    'Modelled Oil Temp (°C)', 'Idle Floor (RPM)', 105, 140, 680, 1150, [
    {{name:'Stock Oil Floor', color:C.red, dots:true, pts:D.oil_idle.oil.map((t,i)=>({{x:t,y:D.oil_idle.stock[i]}}))}},
    {{name:`${{L}} Oil Floor`, color:C.green, w:2.6, dots:true, pts:D.oil_idle.oil.map((t,i)=>({{x:t,y:D.oil_idle.custom[i]}}))}},
    {{name:'Warm Idle (780)', color:C.muted, dash:'4,4', pts:[{{x:105,y:780}},{{x:140,y:780}}]}},
  ], [105, 110, 115, 120, 125, 130, 135, 140].map(t=>[t, `${{t}}°`])),
  makeChart('Warm Fuel-Cut Return RPM by Gear (A/C Off vs. On)',
    D.fc_exit.custom_noac[0] === D.fc_exit.custom_ac[0]
      ? `Same ${{D.fc_exit.custom_noac[0]}} rpm return in every gear with A/C on or off`
      : `Flat in every gear: ${{D.fc_exit.custom_noac[0]}} rpm (A/C off) / ${{D.fc_exit.custom_ac[0]}} rpm (A/C on)`,
    'Gear', 'Return RPM', 0, 5, 950, 1500, [
    {{name:'Stock A/C Off', color:C.amber, dots:true, pts:D.fc_exit.stock_noac.map((v,i)=>({{x:i,y:v}}))}},
    {{name:'Stock A/C On', color:C.red, dots:true, pts:D.fc_exit.stock_ac.map((v,i)=>({{x:i,y:v}}))}},
    {{name: D.fc_exit.custom_noac[0] === D.fc_exit.custom_ac[0] ? `${{L}} A/C Off & On` : `${{L}} A/C Off`, color:C.green, w:2.6, dots:true, pts:D.fc_exit.custom_noac.map((v,i)=>({{x:i,y:v}}))}},
    D.fc_exit.custom_noac[0] !== D.fc_exit.custom_ac[0] ? {{name:`${{L}} A/C On`, color:C.blue, w:2.2, dots:true, pts:D.fc_exit.custom_ac.map((v,i)=>({{x:i,y:v}}))}} : null,
  ], D.fc_exit.gears.map((g,i)=>[i, g])),
  makeCoolingChart(),
].join('');
</script></body></html>
"""
    var.compare_html.write_text(html)


def build(var: Variant, stock: bytes, prog: bytes):
    patcher = CalPatcher(stock)
    apply_all_edits(patcher, prog, var)

    mod = simtec_cks.fix_bytes(bytes(patcher.buf))
    checks = verify_safety(prog, stock, mod, patcher.edits, var)

    var.out_cal.parent.mkdir(parents=True, exist_ok=True)
    var.out_cal.write_bytes(mod)
    write_diff_md(prog, stock, mod, patcher.edits, checks, var)
    write_compare_html(stock, mod, var)

    print(f"Built {var.out_cal.relative_to(ROOT)} ({len(mod)} bytes)")
    print(f"Wrote {var.diff_md.relative_to(ROOT)} and {var.compare_html.relative_to(ROOT)}")
    print("Safety verification:")
    for c in checks:
        print(f"  {c}")
    print(f"Flash command for exactly this build: python3 -m tools.simtec_flash flash -p /dev/ttyUSB0 "
          f"--image {var.out_cal.relative_to(ROOT)} --sha {hashlib.sha256(mod).hexdigest()[:8]}")
    print(f"Next, is it better than what is on the car: python3 -m tools.calsim check {var.label} --against vON_THE_CAR (docs/CALSIM.md)")
    print()


def main():
    names = sys.argv[1:] or list(VARIANTS)
    unknown = [n for n in names if n not in VARIANTS]
    if unknown:
        sys.exit(f"unknown variant {', '.join(unknown)}; choose from {', '.join(VARIANTS)}")
    stock = STOCK_CAL.read_bytes()
    prog = STOCK_PROG.read_bytes()
    assert stock == SPS_CAL.read_bytes(), "stock/SA58300A.dr does not match ecu/simtec75/sps/SA58300A.dr!"
    for n in names:
        build(VARIANTS[n], stock, prog)


if __name__ == "__main__":
    main()
