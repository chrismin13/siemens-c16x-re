#!/usr/bin/env python3
"""Compare every calibration in ecu/simtec75/sps/ against SA58300A, attributing differences to cal_map.tsv entries.

    python3 ecu/simtec75/re/scripts/cal_variants.py diff [VARIANT ...]     # O7583 files: byte diff -> cal_map rows
    python3 ecu/simtec75/re/scripts/cal_variants.py tdesc [VARIANT ...]    # O7581 files: descriptor-wise comparison
    python3 ecu/simtec75/re/scripts/cal_variants.py summary                # one line per variant
    python3 ecu/simtec75/re/scripts/cal_variants.py map <desc hex> [files] # print one descriptor map for all variants

O7583 calibrations (SD, VA, VD, VF, WA, XA) share SA's layout, so a byte diff is meaningful. The O7581 files
(TD, TH, TM) have the same 923 descriptor far pointers at the same program addresses in O758101C.BIN, but the
targets are shifted (by -7..-64 bytes and more), so they are compared map by map through the descriptors.
"""
import bisect
import collections
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
RE = HERE.parent
SPS = RE.parent / "sps"
BASE = 0x70000
VARIANTS = ["SA58300A", "SD58300A", "VA58301A", "VD58301A", "VF58301A", "XA58301A", "WA58300A", "TD58103A",
            "TH58103A", "TM58103A"]
CAL = {v: (SPS / f"{v}.dr").read_bytes() for v in VARIANTS}
PROG = {"O7583": (SPS / "O758301C.BIN").read_bytes(), "O7581": (SPS / "O758101C.BIN").read_bytes()}
LIBTYPE = {  # lib name -> (data w, x w, y w)
    "lib_map1d_u8_x8": ("u8", "u8", None), "lib_map1d_u8_x16": ("u8", "u16", None),
    "lib_map1d_u16_x8": ("u16", "u8", None), "lib_map1d_u16_x16": ("u16", "u16", None),
    "lib_map2d_u8_x8y8": ("u8", "u8", "u8"), "lib_map2d_u8_x8y16": ("u8", "u8", "u16"),
    "lib_map2d_u8_x16y8": ("u8", "u16", "u8"), "lib_map2d_u8_x16y16": ("u8", "u16", "u16"),
    "lib_map2d_u16_x8y8": ("u16", "u8", "u8"), "lib_map2d_u16_x8y16": ("u16", "u8", "u16"),
    "lib_map2d_u16_x16y8": ("u16", "u16", "u8"), "lib_map2d_u16_x16y16": ("u16", "u16", "u16"),
    "lib_step1d_u8_x8": ("u8", "u8", None), "lib_step1d_u8_x16": ("u8", "u16", None),
    "lib_step1d_u16_x8": ("u16", "u8", None), "lib_step2d_u8_x8y8": ("u8", "u8", "u8"),
    "lib_step2d_u8_x8y16": ("u8", "u8", "u16"), "lib_step2d_u16_x8y8": ("u16", "u8", "u8"),
    "lib_step2d_u16_x16y16": ("u16", "u16", "u16"),
}


def prog_of(v):
    return "O7581" if v.startswith("T") else "O7583"


def pw(prog, a):
    return struct.unpack_from("<H", PROG[prog], a - 0x90010)[0]


def far(prog, a):
    return pw(prog, a + 2) * 0x4000 + (pw(prog, a) & 0x3FFF)


def load_map():
    rows = []
    for ln in (RE / "cal_map.tsv").read_text().splitlines()[1:]:
        p = ln.split("\t")
        p += [""] * (8 - len(p))
        rows.append(dict(start=int(p[0], 16), end=int(p[1], 16), kind=p[2], desc=p[3], lib=p[4], dims=p[5],
                         readers=p[6], note=p[7]))
    rows.sort(key=lambda r: (r["start"], -r["end"]))
    owner = [None] * len(CAL["SA58300A"])
    for r in rows:  # first row that claims a byte owns it (rows were already resolved by priority)
        for a in range(r["start"], r["end"] + 1):
            if owner[a - BASE] is None:
                owner[a - BASE] = r
    return rows, owner


def elem_width(r):
    d = r["dims"]
    if r["kind"] == "axis":
        return 2 if "u16" in d else 1
    if r["kind"] in ("map2d", "map1d"):
        head = d.split("(")[0]
        return 2 if "u16" in head else 1
    if r["kind"] in ("scalar", "table"):
        return 2 if "u16" in d else 1
    return 1


def val(cal, a, w):
    return cal[a - BASE] if w == 1 else struct.unpack_from("<H", cal, a - BASE)[0]


def label(r):
    if r is None:
        return "?"
    s = f"{r['start']:05x}-{r['end']:05x} {r['kind']}"
    if r["desc"]:
        s += f" desc {r['desc']}"
    if r["lib"]:
        s += f" {r['lib']}"
    if r["dims"]:
        s += f" [{r['dims']}]"
    return s


def diff(v, rows, owner, out=sys.stdout, top=None):
    sa, cv = CAL["SA58300A"], CAL[v]
    by = collections.OrderedDict()
    for i, (a, b) in enumerate(zip(sa, cv)):
        if a != b:
            r = owner[i]
            by.setdefault(id(r) if r else ("gap", i), [r, []])[1].append(BASE + i)
    res = []
    for key, (r, addrs) in by.items():
        w = elem_width(r) if r else 1
        if r is not None and r["kind"] in ("map2d", "map1d", "axis", "table", "scalar"):
            # element aligned to the row start
            elems = sorted({r["start"] + ((a - r["start"]) // w) * w for a in addrs})
        else:
            elems = sorted(set(addrs))
            w = 1
        deltas = [(e, val(sa, e, w), val(cv, e, w)) for e in elems]
        mx = max(abs(y - x) for _, x, y in deltas)
        nel = ((r["end"] - r["start"] + 1) // w) if r else 1
        res.append(dict(row=r, n=len(deltas), nel=nel, maxd=mx, deltas=deltas, w=w))
    return res


def fmt_deltas(d, k=6):
    s = ", ".join(f"{e:05x}:{x}->{y}" for e, x, y in d["deltas"][:k])
    if len(d["deltas"]) > k:
        s += f", ... (+{len(d['deltas']) - k})"
    return s


def cmd_diff(vs):
    rows, owner = load_map()
    for v in vs:
        if prog_of(v) != "O7583":
            print(f"## {v}: O7581 layout, use 'tdesc'")
            continue
        res = diff(v, rows, owner)
        nb = sum(a != b for a, b in zip(CAL["SA58300A"], CAL[v]))
        kinds = collections.Counter((d["row"]["kind"] if d["row"] else "gap") for d in res)
        print(f"## {v}: {nb} bytes differ in {len(res)} items {dict(kinds)}")
        for d in res:
            print(f"{label(d['row'])}\t{d['n']}/{d['nel']} el\tmax|d| {d['maxd']}\t{fmt_deltas(d)}\t"
                  f"{d['row']['readers'] if d['row'] else ''}")


def desc_info(prog, d, lib):
    dw, xw, yw = LIBTYPE[lib]
    p = [far(prog, d + 4 * i) for i in range(3 if yw else 2)]
    return p, dw, xw, yw


def read_axis(cal, a, w):
    if w == "u8":
        n = cal[a - BASE]
        return [cal[a - BASE + 1 + i] for i in range(n)]
    n = struct.unpack_from("<H", cal, a - BASE)[0]
    return list(struct.unpack_from(f"<{n}H", cal, a - BASE + 2))


def read_map(v, d, lib):
    prog = prog_of(v)
    cal = CAL[v]
    p, dw, xw, yw = desc_info(prog, d, lib)
    xs = read_axis(cal, p[1], xw)
    ys = read_axis(cal, p[2], yw) if yw else [None]
    n = len(xs) * len(ys)
    if dw == "u8":
        data = list(cal[p[0] - BASE:p[0] - BASE + n])
    else:
        data = list(struct.unpack_from(f"<{n}H", cal, p[0] - BASE))
    return dict(addr=p[0], x=xs, y=ys, data=data, xa=p[1], ya=p[2] if yw else None)


def descriptors():
    import json
    out = []
    for ln in (RE / "cal_map.tsv").read_text().splitlines()[1:]:
        p = ln.split("\t")
        if p[2] in ("map2d", "map1d") and p[3] and p[4] in LIBTYPE:
            for d in p[3].split(","):
                if not d.startswith("ptr"):
                    out.append((int(d, 16), p[4], p[6]))
    return sorted(set(out))


def cmd_tdesc(vs):
    ds = descriptors()
    for v in vs:
        same = shape = diffv = 0
        lines = []
        for d, lib, rd in ds:
            a = read_map("SA58300A", d, lib)
            try:
                b = read_map(v, d, lib)
            except Exception as e:  # noqa: BLE001
                lines.append(f"{d:05x}\t{lib}\tERR {e}")
                continue
            if a["x"] != b["x"] or a["y"] != b["y"] or len(a["data"]) != len(b["data"]):
                shape += 1
                lines.append(f"{d:05x}\t{lib}\tAXES/SHAPE differ: x {a['x'][:6]}.. vs {b['x'][:6]}.. "
                             f"y {a['y'][:6]} vs {b['y'][:6]} (SA @{a['addr']:05x}, {v} @{b['addr']:05x})\t{rd}")
            elif a["data"] != b["data"]:
                diffv += 1
                md = max(abs(x - y) for x, y in zip(a["data"], b["data"]))
                nd = sum(x != y for x, y in zip(a["data"], b["data"]))
                lines.append(f"{d:05x}\t{lib}\tdata differs {nd}/{len(a['data'])} max|d| {md} "
                             f"(SA @{a['addr']:05x}, {v} @{b['addr']:05x})\t{rd}")
            else:
                same += 1
        print(f"## {v} (O7581): {len(ds)} descriptor maps: {same} identical, {diffv} same axes/different data, "
              f"{shape} different axes")
        print("\n".join(lines))


def cmd_summary():
    rows, owner = load_map()
    for v in VARIANTS[1:]:
        nb = sum(a != b for a, b in zip(CAL["SA58300A"], CAL[v]))
        if prog_of(v) == "O7583":
            res = diff(v, rows, owner)
            k = collections.Counter((d["row"]["kind"] if d["row"] else "gap") for d in res)
            print(f"{v}\t{nb} bytes\t{len(res)} items\t{dict(k)}")
        else:
            print(f"{v}\t{nb} bytes (O7581 layout)")


def cmd_map(d, lib, vs):
    for v in vs:
        m = read_map(v, d, lib)
        print(f"## {v} desc {d:05x} data @{m['addr']:05x} x @{m['xa']:05x} {m['x']}  y {m['y']}")
        ny = len(m["y"])
        for i, x in enumerate(m["x"]):
            print(f"{x:>6} " + " ".join(f"{z:>5}" for z in m["data"][i * ny:(i + 1) * ny]))


if __name__ == "__main__":
    c = sys.argv[1] if len(sys.argv) > 1 else "summary"
    if c == "diff":
        cmd_diff(sys.argv[2:] or VARIANTS[1:7])
    elif c == "tdesc":
        cmd_tdesc(sys.argv[2:] or VARIANTS[7:])
    elif c == "summary":
        cmd_summary()
    elif c == "map":
        d = int(sys.argv[2], 16)
        lib = sys.argv[3]
        cmd_map(d, lib, sys.argv[4:] or VARIANTS)
