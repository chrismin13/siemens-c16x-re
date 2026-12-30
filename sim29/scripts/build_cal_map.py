#!/usr/bin/env python3
"""Build sim29/re/cal_map.tsv: a complete structural map of the Ford SIM29 7M51BBC calibration (0xF0000-0xFFFFF).

Usage:
    python3 sim29/scripts/build_cal_map.py [out.tsv] [--json out.json]
"""
from __future__ import annotations

import collections
import json
import re
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
SIM29 = HERE.parent
RE = SIM29 / "re"
IMG = (SIM29 / "dumps/7M51BBC.bin").read_bytes()
PROG = IMG[0x10000:0x70000]  # CPU 0x90000..0xEFFFF
CAL = IMG[0x70000:0x80000]   # CPU 0xF0000..0xFFFFF
BASE, END = 0xF0000, 0x100000
PBASE, PDESC_END = 0x90000, 0x94000

sys.path.insert(0, str(HERE))
import cal_xref  # noqa: E402
from cal_xref import AXIS_FUNCS, DESC_FUNCS, LIBNAME, SPLIT_FUNCS  # noqa: E402

IMMUSE = collections.defaultdict(set)


def pw(a: int) -> int:
    return struct.unpack_from("<H", PROG, a - PBASE)[0]


def far(off: int, page: int) -> int:
    return page * 0x4000 + (off & 0x3FFF)


def isptr(a: int) -> bool:
    return PBASE <= a < PDESC_END - 2 and 0x3C <= pw(a + 2) <= 0x3F and pw(a) < 0x4000


def ptr(a: int) -> int:
    return far(pw(a), pw(a + 2))


def cb(a: int) -> int:
    return CAL[a - BASE]


def cw(a: int) -> int:
    return struct.unpack_from("<H", CAL, a - BASE)[0]


def incal(a: int) -> bool:
    return BASE <= a < END


def axis_len(a: int, w: str) -> int:
    return cb(a) if w == "u8" else cw(a)


def axis_size(a: int, w: str) -> int:
    n = axis_len(a, w)
    return (1 + n) if w == "u8" else (2 + 2 * n)


def axis_ok(a: int, w: str) -> bool:
    if not incal(a) or a + 2 > END:
        return False
    n = axis_len(a, w)
    if not 2 <= n <= 64 or a + axis_size(a, w) > END:
        return False
    if w == "u8":
        v = [cb(a + 1 + i) for i in range(n)]
    else:
        v = [cw(a + 2 + 2 * i) for i in range(n)]
    return all(v[i] <= v[i + 1] for i in range(n - 1)) and v[0] != v[-1]


def wsize(w: str) -> int:
    return 1 if w == "u8" else 2


IMMRE = re.compile(r"^#0x([0-9a-f]+)$")
TABRE = re.compile(r"^\[r(\d+)\+#0x([4567][0-9a-f]{3})\]$")


def writer(ins, i: int, reg: str, lookback: int = 30):
    for j in range(i - 1, max(-1, i - lookback), -1):
        at, mn, ops, lab = ins[j]
        if mn in ("calls", "rets", "ret"):
            return None
        if ops and ops[0].lower() == reg:
            if mn == "mov" and len(ops) == 2:
                m = IMMRE.match(ops[1])
                if m:
                    return ("imm", int(m.group(1), 16))
                m = TABRE.match(ops[1])
                if m:
                    return ("tab", 0x90000 + (int(m.group(2), 16) & 0x3FFF))
            return ("other", f"{mn} {','.join(ops)}")
    return None


def scan_code():
    descs = collections.defaultdict(lambda: {"funcs": set(), "callers": set()})
    split = []
    tabuse = collections.defaultdict(set)
    imm_starts = set()
    for p in sorted((RE / "decomp").glob("*.c")):
        name, entry, ins = cal_xref.parse(p)
        axes = {}
        for i, (at, mn, ops, lab) in enumerate(ins):
            for op in ops:
                m = IMMRE.match(op)
                if m:
                    v = int(m.group(1), 16)
                    if 0x4000 <= v < 0x8000:
                        a = 0x90000 + (v & 0x3FFF)
                        if isptr(a):
                            imm_starts.add(a)
                        nxt = next(
                            (ins[j][2][0] for j in range(i + 1, min(i + 4, len(ins)))
                             if ins[j][1] == "calls" and ins[j][2]),
                            None,
                        )
                        if nxt and not isptr(a):
                            callee = nxt.replace("0x", "")[-6:].zfill(6)
                            if not ("09738a" <= callee < "099120"):
                                IMMUSE[a] |= {entry, callee}
            if mn != "calls" or not ops:
                continue
            tgt = ops[0].replace("0x", "")[-6:].zfill(6)
            if tgt in DESC_FUNCS:
                w = writer(ins, i, "r12")
                if w and w[0] == "imm" and 0x4000 <= w[1] < 0x8000:
                    d = 0x90000 + (w[1] & 0x3FFF)
                    descs[d]["funcs"].add(tgt)
                    descs[d]["callers"].add(entry)
            elif tgt in AXIS_FUNCS or tgt in SPLIT_FUNCS:
                w12, w13 = writer(ins, i, "r12"), writer(ins, i, "r13")
                rec = dict(func=tgt, caller=entry, at=at)
                if w12 and w13 and w12[0] == "imm" and w13[0] == "imm" and 0x3C <= w13[1] <= 0x3F:
                    rec["phys"] = far(w12[1], w13[1])
                elif w12 and w12[0] == "tab":
                    rec["tab"] = w12[1]
                    tabuse[w12[1]].add((entry, tgt))
                if tgt in AXIS_FUNCS:
                    which, wd = AXIS_FUNCS[tgt]
                    rec.update(kind="axis", which=which, w=wd)
                    if "phys" in rec:
                        axes[which] = (rec["phys"], wd)
                else:
                    dims, wd = SPLIT_FUNCS[tgt]
                    rec.update(kind="data", dims=dims, w=wd, A=axes.get("A"), B=axes.get("B") if dims == 2 else None)
                split.append(rec)
    return descs, split, tabuse, imm_starts


class Entry:
    def __init__(self, start: int, end: int, kind: str):
        self.start, self.end, self.kind = start, end, kind
        self.desc, self.lib, self.readers, self.notes = set(), set(), set(), set()
        self.dims = ""


HEADER = [
    (0xF0000, 0xF000F, "cal ID '7M51BBC F19J0000'"),
    (0xF0010, 0xF003F, "3x compat ID '111F1981J0000000'"),
    (0xF0040, 0xF004F, "CRC seed 'J0' (0x304A) + '10133312AA  '"),
    (0xF0050, 0xF00CF, "in-cal VID metadata block (parsed by 0db280..0db590)"),
    (0xF00D6, 0xF00F5, "'7M51BBC .HEX*...' build/part metadata"),
]

# Fixed tables discovered by Wave 1 disassembly (high-priority structural tables)
MANUAL_TABLES = [
    (0xF0150, 0xF0A3D, "table", "127x18 B", "obd_fault_report", "127-entry OBD-II fault-record table (via ROM 0x92316, 18 B/id: 6x u16 DTC + 4x u8 env + mil_class + rsv)"),
    (0xF0A3E, 0xF0A4E, "axis", "17 u8", "obd_fault_report", "OBD nibble axis 1 (17 B)"),
    (0xF0A4F, 0xF0A5F, "axis", "17 u8", "obd_fault_report", "OBD nibble axis 2 (17 B)"),
    (0xF0CBE, 0xF0CCD, "table", "16 u8", "obd_fault_report", "OBD fault class bitmask (wrench/limp/MIL/OBD-II)"),
    (0xF0CCE, 0xF0D0D, "table", "16x4 u8", "obd_fault_report", "OBD fault class params {inc_step, mil_thresh, heal_dec, evict_prio}"),
    (0xF0D0E, 0xF0D25, "table", "12 u16", "obd_fault_report", "Misfire DTC table (firing order 1-3-4-2: P0301/303/304/302/300)"),
    (0xF0D26, 0xF0F25, "table", "256 u16", "io_maf_lin_init", "MAF sensor 256-point u16 linearization curve (383/512 B diff in Caterham 7U1LBA)"),
    (0xF57BC, 0xF57CF, "table", "10 u16", "sys_wdm_l3_task", "DO NOT EDIT: Level-3 WDM Q/A 10 expected answers"),
]


def main():
    args = list(sys.argv[1:])
    jpath = None
    if "--json" in args:
        k = args.index("--json")
        jpath = args[k + 1]
        del args[k : k + 2]
    out_path = Path(args[0]) if args else RE / "cal_map.tsv"

    descs, split, tabuse, imm_starts = scan_code()
    xr = cal_xref.collect()
    xr_scalars = xr["scalars"]
    ents: dict[tuple[int, int, str], Entry] = {}

    def add(start, end, kind, desc=None, lib=None, dims="", reader=None, note=None):
        if not (BASE <= start <= end < END):
            return None
        k = (start, end, kind)
        e = ents.get(k)
        if e is None:
            e = ents[k] = Entry(start, end, kind)
        if desc:
            e.desc.add(desc)
        if lib:
            e.lib.add(lib)
        if dims and not e.dims:
            e.dims = dims
        if reader:
            e.readers.add(reader)
        if note:
            e.notes.add(note)
        return e

    # 1. Descriptors
    starts = sorted(set(imm_starts) | set(descs))
    used_ptrs = set()
    desc_out = []
    for k, d in enumerate(starts):
        nxt = starts[k + 1] if k + 1 < len(starts) else None
        info = descs.get(d, {"funcs": set(), "callers": set()})
        fns = sorted(info["funcs"])
        if fns:
            fn = fns[0]
            kind, dw, xw, yw = DESC_FUNCS[fn]
            npt = 3 if yw else 2
            inferred = False
        else:
            npt = 0
            while npt < 3 and isptr(d + 4 * npt) and (nxt is None or d + 4 * npt < nxt):
                npt += 1
            if npt < 2:
                continue
            xa = ptr(d + 4)
            xw = "u8" if axis_ok(xa, "u8") else ("u16" if axis_ok(xa, "u16") else None)
            yw = None
            if npt == 3:
                ya = ptr(d + 8)
                yw = "u8" if axis_ok(ya, "u8") else ("u16" if axis_ok(ya, "u16") else None)
                if yw is None:
                    npt = 2
            if xw is None:
                continue
            dw, kind, fn, inferred = None, ("map2d" if npt == 3 else "map1d"), None, True
        p = [ptr(d + 4 * i) for i in range(npt)]
        for i in range(npt):
            used_ptrs.add(d + 4 * i)
        data, xa = p[0], p[1]
        nx = axis_len(xa, xw)
        ny = axis_len(p[2], yw) if npt == 3 else 1
        if dw is None:
            dw = "u8?"
        size = nx * ny * (2 if dw == "u16" else 1)
        dims = f"{nx}x{ny} {dw.rstrip('?')} (x {xw} @{xa:05x}, y {yw} @{p[2]:05x})" if npt == 3 else f"{nx} {dw.rstrip('?')} (x {xw} @{xa:05x})"
        kd = "map2d" if npt == 3 else "map1d"
        notes = []
        if fn and DESC_FUNCS[fn][0].startswith("step"):
            notes.append("step (no interpolation)")
        if inferred:
            notes.append("type inferred from structure; data width guessed u8")
        if len(fns) > 1:
            notes.append("also read by " + ",".join(LIBNAME[f] for f in fns[1:]))
        callers = sorted(info["callers"]) or [None]
        for c in callers:
            add(data, data + size - 1, kd, f"{d:05x}", LIBNAME.get(fn), dims, c, "; ".join(notes) or None)
            add(xa, xa + axis_size(xa, xw) - 1, "axis", f"{d:05x}", None, f"{nx} {xw}", c, None)
            if npt == 3:
                add(p[2], p[2] + axis_size(p[2], yw) - 1, "axis", f"{d:05x}", None, f"{ny} {yw}", c, None)
        desc_out.append(
            dict(desc=d, func=fn, lib=LIBNAME.get(fn), data=data, x=xa, xw=xw, y=p[2] if npt == 3 else None,
                 yw=yw, nx=nx, ny=ny, dw=dw, callers=sorted(info["callers"]), inferred=inferred)
        )

    # 2. Split-axis protocol
    for s in split:
        if s["kind"] == "axis":
            if "phys" in s and incal(s["phys"]):
                a, w = s["phys"], s["w"]
                add(a, a + axis_size(a, w) - 1, "axis", None, LIBNAME[s["func"]], f"{axis_len(a, w)} {w}", s["caller"],
                    "split axis " + s["which"])
            continue
        if "phys" not in s or not incal(s["phys"]):
            continue
        a, w = s["phys"], s["w"]
        A, B = s.get("A"), s.get("B")
        if A is None or (s["dims"] == 2 and B is None):
            add(a, a + wsize(w) - 1, "map?", None, LIBNAME[s["func"]], "", s["caller"], "split data, axis set elsewhere")
            continue
        na = axis_len(A[0], A[1])
        nb = axis_len(B[0], B[1]) if B else 1
        kd = "map2d" if s["dims"] == 2 else "map1d"
        dims = f"{na}x{nb} {w} (A @{A[0]:05x}, B @{B[0]:05x})" if B else f"{na} {w} (A @{A[0]:05x})"
        note = "split, step" if "step" in LIBNAME[s["func"]] else "split"
        add(a, a + na * nb * wsize(w) - 1, kd, None, LIBNAME[s["func"]], dims, s["caller"], note)

    # 3. Orphan far pointers in 0x90000..0x93FFF
    orphans = []
    a = PBASE
    while a < PDESC_END - 2:
        if isptr(a) and a not in used_ptrs:
            orphans.append(a)
            a += 4
        else:
            a += 2
    tbases = sorted(tabuse)
    for o in orphans:
        t = ptr(o)
        users = set()
        for tb in tbases:
            if tb <= o < tb + 0xA0 and (o - tb) % 4 == 0:
                users |= tabuse[tb]
        bases = [b for b in IMMUSE if b <= o and o - b < 0x50]
        if bases and not users:
            b = max(bases)
            users = {(c, f"struct@{b:05x}") for c in IMMUSE[b]}
        tag = f"ptr@{o:05x}"
        add(t, t, "ptrtarget", tag, ",".join(sorted({LIBNAME.get(f, f) for _, f in users})) or None, "",
            ",".join(sorted({c for c, _ in users})) or None, "data via program pointer table; extent to next item")

    # 4. Scalars and indexed tables (skip spurious 0xF0100..0xF014F struct-offset misreads from [r12+#0x1xx])
    for s in xr_scalars:
        a = s["phys"]
        if 0xF0150 <= a <= 0xF0A3D:
            continue  # inside 127-entry OBD fault-record table
        if s["mode"] == "direct":
            add(a, a + s["width"] - 1, "scalar", None, None, f"u{8 * s['width']}", s["caller"], None)
        else:
            if s.get("extp") is None and (a - BASE < 0x150 or "09738a" <= s["caller"] < "099120"):
                continue
            add(a, a + s["width"] - 1, "table", None, None, f"u{8 * s['width']}[]", s["caller"], "indexed base")

    # 4b. Verified structural tables (OBD fault records, MAF linearization curve, Level-3 WDM answers)
    for st, en, kd, dm, rdr, nt in MANUAL_TABLES:
        add(st, en, kd, None, None, dm, rdr, nt)

    # 5. Header / checksums / VID
    for st, en, note in HEADER:
        add(st, en, "header", note=note)
    add(0xF3FFC, 0xF3FFF, "checksum", note="Level-2 monitor cal additive checksum (u32 LE, seed 0xA5A5A5A5)")
    add(0xFF7F0, 0xFF7FB, "checksum", note="Main cal CRC-16/ARC record: crc16, n=1, range 0xF00F6..0xFF7EF")
    add(0xFF800, 0xFFFEF, "header", note="Ford 2 KB per-car VID block (0xFF in service PHF; RAM-overlaid by 099c20)")
    add(0xFFFF0, 0xFFFF3, "checksum", note="Bootloader programming-complete marker (42 24 48 90 in live flash)")

    pri = {"header": 0, "checksum": 0, "map2d": 1, "map1d": 2, "axis": 3, "scalar": 4, "table": 5, "ptrtarget": 6, "map?": 7, "unknown": 8}
    owner = [None] * len(CAL)
    for e in sorted(ents.values(), key=lambda e: (pri[e.kind], e.start)):
        for x in range(e.start, e.end + 1):
            if owner[x - BASE] is None:
                owner[x - BASE] = e
            elif e.kind in ("scalar", "table") and owner[x - BASE].kind in ("map2d", "map1d", "axis"):
                owner[x - BASE].readers |= {r + "(direct)" for r in e.readers}

    for d in desc_out:
        if d["dw"] == "u8?":
            n = d["nx"] * d["ny"]
            tail = range(d["data"] + n, d["data"] + 2 * n)
            if all(incal(x) and owner[x - BASE] is None for x in tail):
                d["dw"] = "u16?"
                e = ents.get((d["data"], d["data"] + n - 1, "map2d" if d["y"] else "map1d"))
                if e:
                    for x in tail:
                        owner[x - BASE] = e
                    e.end = d["data"] + 2 * n - 1
                    e.dims = e.dims.replace(" u8 ", " u16? ")
                    e.notes = {"type inferred from structure; data width guessed u16"}

    for e in sorted(ents.values(), key=lambda e: e.start):
        if e.kind in ("table", "ptrtarget", "map?") and owner[e.start - BASE] is e:
            lim = 0x400 if e.kind != "table" else 0x100
            x = e.end + 1
            while x < END and owner[x - BASE] is None and x - e.start < lim and not all(v == 0xFF for v in CAL[x - BASE : x - BASE + 8]):
                owner[x - BASE] = e
                x += 1
            e.end = x - 1
            if e.kind == "table":
                e.notes.add("extent guessed up to next known item")

    gaps = []
    x = BASE
    while x < END:
        if owner[x - BASE] is None:
            y = x
            while y + 1 < END and owner[y + 1 - BASE] is None:
                y += 1
            i = x
            while i <= y:
                j = i
                ff = CAL[i - BASE] == 0xFF
                while j + 1 <= y and (CAL[j + 1 - BASE] == 0xFF) == ff:
                    j += 1
                k = "filler" if ff and j - i + 1 >= 4 else "unknown"
                if gaps and gaps[-1][2] == k == "unknown" and gaps[-1][1] == i - 1:
                    gaps[-1] = (gaps[-1][0], j, k)
                else:
                    gaps.append((i, j, k))
                i = j + 1
            x = y + 1
        else:
            x += 1

    rows = [e for e in ents.values() if any(owner[x - BASE] is e for x in range(e.start, e.end + 1))]
    names = {}
    for f in sorted((RE / "symbols").glob("*.tsv")):
        for ln in f.read_text().splitlines()[1:]:
            q = ln.split("\t")
            if len(q) >= 3 and q[0] in ("map", "cal"):
                names[(q[0], q[1].lower())] = q[2]

    def fmt(e):
        nm = [names[("map", d)] for d in sorted(e.desc) if ("map", d) in names]
        if ("cal", f"{e.start:05x}") in names:
            nm.append(names[("cal", f"{e.start:05x}")])
        notes = sorted(n for n in e.notes if n)
        if nm:
            notes = ["name=" + ",".join(dict.fromkeys(nm))] + notes
        return (e.start, e.end, e.kind, ",".join(sorted(e.desc)), ",".join(sorted(e.lib)), e.dims,
                ",".join(sorted(e.readers)), "; ".join(notes))

    allrows = [fmt(e) for e in rows] + [(a, b, k, "", "", "", "", "0xFF padding" if k == "filler" else "") for a, b, k in gaps]
    with open(out_path, "w") as f:
        f.write("start\tend\tkind\tdescriptor\tlib_func\tdims\treaders\tnote\n")
        for r in sorted(allrows, key=lambda r: (r[0], pri.get(r[2], 9), -r[1])):
            f.write(f"{r[0]:05x}\t{r[1]:05x}\t" + "\t".join(str(v) for v in r[2:]) + "\n")

    tot = len(CAL)
    by = collections.Counter(o.kind for o in owner if o is not None)
    ff = sum(b - a + 1 for a, b, k in gaps if k == "filler")
    unk = sum(b - a + 1 for a, b, k in gaps if k == "unknown")
    known = sum(by.values())
    print(f"SIM29 cal bytes {tot}: attributed {known} ({100 * known / tot:.1f}%), FF filler {ff} ({100 * ff / tot:.1f}%), unknown {unk} ({100 * unk / tot:.1f}%)")
    print("by kind:", dict(sorted(by.items())))
    print(f"descriptors {len(desc_out)} ({sum(d['inferred'] for d in desc_out)} inferred), orphan ptrs {len(orphans)}, rows {len(allrows)}")
    if jpath:
        json.dump(
            dict(descriptors=desc_out, orphans=[dict(at=o, target=ptr(o)) for o in orphans],
                 tabuse={hex(k): sorted(v) for k, v in tabuse.items()},
                 stats=dict(total=tot, known=known, filler=ff, unknown=unk, by=by)),
            open(jpath, "w"),
            indent=0,
        )


if __name__ == "__main__":
    main()
