#!/usr/bin/env python3
"""Side-by-side comparison of the driveability tables (docs/ECU_SIMTEC75.md §5-§5e) across all ten calibrations.

    python3 ecu/simtec75/re/scripts/drv_compare.py [item ...]      # default: all items, grouped output

Descriptor maps are read through the program's descriptor (O758101C.BIN for the T* files, same descriptor address).
Split-axis maps and scalars are read at the SA58300A address, so they are only shown for the O7583 files
(SA, SD, VA, VD, VF, XA, WA); the T* rows say "n/a (O7581 layout)".
Variants with values identical to SA58300A are listed as "= SA".
"""
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from cal_variants import CAL, VARIANTS, prog_of, read_map  # noqa: E402

BASE = 0x70000

# (key, kind, address, lib or spec, title)
ITEMS = [
    # pedal -> driver demand (u16, 65535 = 100 %), rows rpm, columns pedal
    ("ped_man_ss", "desc", 0x921D8, "lib_map2d_u16_x16y8", "Manual normal standstill (cal 0xAD00)"),
    ("ped_man_mv", "desc", 0x921CC, "lib_map2d_u16_x16y8", "Manual normal moving (cal 0xB300)"),
    ("ped_man_sp_ss", "desc", 0x9222C, "lib_map2d_u16_x16y8", "Manual Sport standstill (cal 0xBB00)"),
    ("ped_man_sp_mv", "desc", 0x92220, "lib_map2d_u16_x16y8", "Manual Sport moving (cal 0xC200)"),
    ("ped_ez_ss", "desc", 0x921F0, "lib_map2d_u16_x16y8", "Easytronic normal standstill (cal 0xAF00)"),
    ("ped_ez_mv", "desc", 0x921E4, "lib_map2d_u16_x16y8", "Easytronic normal moving (cal 0xB500)"),
    ("ped_ez_sp_ss", "desc", 0x92244, "lib_map2d_u16_x16y8", "Easytronic Sport standstill (cal 0xBD00)"),
    ("ped_ez_sp_mv", "desc", 0x92238, "lib_map2d_u16_x16y8", "Easytronic Sport moving (cal 0xC400)"),
    ("ped_at_ss", "desc", 0x92208, "lib_map2d_u16_x16y8", "Automatic normal standstill (cal 0xB100)"),
    ("ped_at_mv", "desc", 0x921FC, "lib_map2d_u16_x16y8", "Automatic normal moving (cal 0xB700)"),
    ("ped_at_sp_ss", "desc", 0x9225C, "lib_map2d_u16_x16y8", "Automatic Sport standstill (cal 0xC000)"),
    ("ped_at_sp_mv", "desc", 0x92250, "lib_map2d_u16_x16y8", "Automatic Sport moving (cal 0xC600)"),
    ("ped_b900", "desc", 0x92214, "lib_map2d_u16_x16y8", "13th pedal map (cal 0xB900)"),
    # load-change damping, 0d1538 (passes per zone; rows rpm/32, cols gear)
    ("tip_in_z1", "desc", 0x922D8, "lib_map2d_u8_x8y8", "Manual tip-in zone 1 overrun->lash (0xA2D8)"),
    ("tip_in_z2", "desc", 0x922E4, "lib_map2d_u8_x8y8", "Manual tip-in zone 2 lash (0xA2E4)"),
    ("tip_in_z3", "desc", 0x922F0, "lib_map2d_u8_x8y8", "Manual tip-in zone 3 lash->full (0xA2F0)"),
    ("tip_in_sp_z1", "desc", 0x92454, "lib_map2d_u8_x8y8", "Manual Sport tip-in zone 1 (0xA454)"),
    ("tip_in_sp_z2", "desc", 0x92460, "lib_map2d_u8_x8y8", "Manual Sport tip-in zone 2 (0xA460)"),
    ("tip_in_sp_z3", "desc", 0x9246C, "lib_map2d_u8_x8y8", "Manual Sport tip-in zone 3 (0xA46C)"),
    ("tip_out_z1", "desc", 0x92368, "lib_map2d_u8_x8y8", "Manual tip-out zone 1 lash->overrun (0xA368)"),
    ("tip_out_z2", "desc", 0x92374, "lib_map2d_u8_x8y8", "Manual tip-out zone 2 lash (0xA374)"),
    ("tip_out_z3", "desc", 0x92380, "lib_map2d_u8_x8y8", "Manual tip-out zone 3 full->lash (0xA380)"),
    ("tip_idle_in", "desc", 0x923F8, "lib_map2d_u8_x8y8", "Idle-state tip-in (0xA3F8)"),
    ("tip_idle_out", "desc", 0x923D4, "lib_map2d_u8_x8y8", "Idle-state tip-out (0xA3D4)"),
    ("tip_pedfac_1", "desc", 0x92344, "lib_map2d_u8_x8y8", "Tip-in pedal factor (0xA344)"),
    ("tip_pedfac_2", "desc", 0x92350, "lib_map2d_u8_x8y8", "Tip-in pedal factor (0xA350)"),
    ("tip_pedfac_3", "desc", 0x9235C, "lib_map2d_u8_x8y8", "Tip-in pedal factor (0xA35C)"),
    ("tip_rate", "desc", 0x92444, "lib_map1d_u8_x16", "Rate factor vs target rate 0xCB90 (0xA444)"),
    ("tip_gap", "desc", 0x9244C, "lib_map1d_u8_x16", "Gap factor vs gap (0xA44C)"),
    ("zone_in_lo", "desc", 0x9241C, "lib_map1d_u16_x8", "Zone threshold tip-in 0xE5AE (0xA41C)"),
    ("zone_in_hi", "desc", 0x92424, "lib_map1d_u16_x8", "Zone threshold tip-in 0xE5B0 (0xA424)"),
    ("zone_out_lo", "desc", 0x9242C, "lib_map1d_u16_x8", "Zone threshold tip-out 0xE5B2 (0xA42C)"),
    ("zone_out_hi", "desc", 0x92434, "lib_map1d_u16_x8", "Zone threshold tip-out 0xE5B4 (0xA434)"),
    # anti-stall / idle
    ("antistall", "desc", 0x92274, "lib_map1d_u16_x16", "Part-load anti-stall add-on vs rpm/idle target (0xA274)"),
    ("idle_exit", "split1", 0x7ACE4, ("u16", 0x7404C, "u8"), "Idle-control exit threshold vs rpm (cal 0xACE4)"),
    ("fc_thresh", "split2", 0x7CE68, ("u16", 0x70EF6, "u8", 0x70EB3, "u8"), "Fuel-cut rpm offset over idle target (cal 0xCE68), rows coolant, cols gear"),
    ("idle_D014", "split1", 0x7D014, ("u16", 0x70EF6, "u8"), "Idle target base (cal 0xD014)"),
    ("idle_CFDC", "split1", 0x7CFDC, ("u16", 0x70EF6, "u8"), "Idle target when 0xC741 = 1 (cal 0xCFDC)"),
    ("idle_CFC4", "split1", 0x7CFC4, ("u16", 0x70EF6, "u8"), "Idle target, FD72 bit 5 (cal 0xCFC4)"),
    ("idle_CFFC", "split1", 0x7CFFC, ("u16", 0x70EF6, "u8"), "Idle target, FD72 bit 5 (cal 0xCFFC)"),
    # scalars (O7583 only)
    ("c_12B", "u8", 0x7012B, None, "anti-stall filter factor (/256)"),
    ("c_696", "u16", 0x70696, None, "anti-stall unfiltered below rpm/target (/8192)"),
    ("c_45D", "u8", 0x7045D, None, "moving map above (km/h)"),
    ("c_45E", "u8", 0x7045E, None, "standstill map below (km/h)"),
    ("c_48C", "u8", 0x7048C, None, "clutch pressed -> gear 0"),
    ("c_47F", "u8", 0x7047F, None, "clutch switch OR software detector"),
    ("c_3E2", "u8", 0x703E2, None, "clutch-flare detector enable"),
    ("c_29B", "u8", 0x7029B, None, "idle target rate limit"),
    ("c_5BC", "u16", 0x705BC, None, "idle-exit hysteresis"),
    ("c_808", "u16", 0x70808, None, "min zone width for damping step"),
    ("c_3E0", "u8", 0x703E0, None, "target-rate integrator decay"),
    ("c_538", "u16", 0x70538, None, "gear-ratio filter"),
    ("c_44A", "u8", 0x7044A, None, "drivetrain-engaged min speed (km/h)"),
    ("c_246", "u8", 0x70246, None, "engaged kept above rpm/32"),
    ("c_303", "u8", 0x70303, None, "engaged after N passes, pedal pressed"),
    ("c_304", "u8", 0x70304, None, "engaged after N passes, overrun"),
    ("c_42F", "u8", 0x7042F, None, "software clutch detector min speed"),
]


def cb(cal, a):
    return cal[a - BASE]


def cw(cal, a):
    return struct.unpack_from("<H", cal, a - BASE)[0]


def axis(cal, a, w):
    if w == "u8":
        return [cb(cal, a + 1 + i) for i in range(cb(cal, a))]
    return [cw(cal, a + 2 + 2 * i) for i in range(cw(cal, a))]


def read(v, it):
    key, kind, addr, spec, title = it
    cal = CAL[v]
    if kind == "desc":
        m = read_map(v, addr, spec)
        return m
    if prog_of(v) != "O7583":
        return None
    if kind in ("u8", "u16"):
        return dict(x=[None], y=[None], data=[cb(cal, addr) if kind == "u8" else cw(cal, addr)], addr=addr)
    if kind == "split1":
        dw, A, aw = spec
        xs = axis(cal, A, aw)
        data = [cb(cal, addr + i) if dw == "u8" else cw(cal, addr + 2 * i) for i in range(len(xs))]
        return dict(x=xs, y=[None], data=data, addr=addr)
    if kind == "split2":
        dw, A, aw, B, bw = spec
        xs, ys = axis(cal, A, aw), axis(cal, B, bw)
        n = len(xs) * len(ys)
        data = [cb(cal, addr + i) if dw == "u8" else cw(cal, addr + 2 * i) for i in range(n)]
        return dict(x=xs, y=ys, data=data, addr=addr)


def render(m, pct=False):
    ny = len(m["y"])
    f = (lambda z: f"{z * 100 / 65535:5.0f}") if pct else (lambda z: f"{z:5d}")
    lines = []
    if m["y"] != [None]:
        lines.append("   x\\y " + " ".join(f"{y:5d}" for y in m["y"]))
    for i, x in enumerate(m["x"]):
        xs = "" if x is None else f"{x:6d}"
        lines.append(f"{xs:>6} " + " ".join(f(z) for z in m["data"][i * ny:(i + 1) * ny]))
    return lines


def main():
    keys = sys.argv[1:]
    for it in ITEMS:
        if keys and it[0] not in keys:
            continue
        pct = it[0].startswith("ped_")
        print(f"### {it[0]}: {it[4]}" + (" (percent)" if pct else ""))
        ref = read("SA58300A", it)
        groups = []  # (signature, [variants], m)
        for v in VARIANTS:
            m = read(v, it)
            if m is None:
                groups.append((None, [v], None))
                continue
            sig = (tuple(m["x"]), tuple(m["y"]), tuple(m["data"]))
            for g in groups:
                if g[0] == sig:
                    g[1].append(v)
                    break
            else:
                groups.append((sig, [v], m))
        na = [v for s, vs, m in groups if s is None for v in vs]
        for s, vs, m in groups:
            if s is None:
                continue
            tag = ", ".join(vs)
            addr = f" @{m['addr']:05x}" if m.get("addr") else ""
            print(f"[{tag}]{addr}" + (" (same values as SA)" if "SA58300A" not in vs and s ==
                                     (tuple(ref['x']), tuple(ref['y']), tuple(ref['data'])) else ""))
            print("\n".join(render(m, pct)))
        if na:
            print(f"[{', '.join(na)}] n/a (O7581 layout, not a descriptor map)")
        print()


if __name__ == "__main__":
    main()
