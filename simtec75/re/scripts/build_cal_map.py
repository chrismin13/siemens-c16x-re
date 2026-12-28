#!/usr/bin/env python3
"""Build ecu/simtec75/re/cal_map.tsv: a structural map of the SA58300A calibration (0x70000-0x7EFEF).

    python3 ecu/simtec75/re/scripts/build_cal_map.py [out.tsv] [--json out.json]

Sources (all static, nothing is run on the ECU):
  1. Map descriptors: every 16-bit immediate 0x8000-0xBFFF in the disassembly (decomp/*.c) that points at a far
     pointer (offset16, page 0x1C-0x1F) in the program's descriptor area 0x90010-0x93FFF. The lib_map*/lib_step*
     function each descriptor is passed to (backward scan from the CALLS for the R12 writer) gives its type: data
     width, axis widths, 1D/2D. Descriptors never passed to a lib function are typed from their structure.
  2. Split-axis calls (lib_axis_set_*/lib_axis_idx_* + lib_split*): R12/R13 = (offset, page) immediates, or a far
     pointer loaded from a program table `mov r12,[rX+#T]; mov r13,[rX+#T+2]`.
  3. Every remaining far pointer into the calibration found in 0x90010-0x93FFF (pointer tables: VVT maps, DID
     table, per-mode tables) with an extent up to the next known item.
  4. Direct / indexed scalar reads from scripts/cal_xref.py (DPP0 = 0x1C, or EXTP #page).
  5. Header ID strings (DID table at 0x9132C), the checksum record, and 0xFF filler.
Overlaps are resolved by priority (header/checksum > map > axis > scalar > table > ptr-target > unknown); a scalar read
inside a map is added to the map's readers as a direct read.
"""
import collections
import json
import re
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
RE = HERE.parent
SPS = RE.parent / "sps"
PROG = (SPS / "O758301C.BIN").read_bytes()
CAL = (SPS / "SA58300A.dr").read_bytes()
BASE, END = 0x70000, 0x70000 + len(CAL)
sys.path.insert(0, str(HERE))
import cal_xref  # noqa: E402
from cal_xref import AXIS_FUNCS, DESC_FUNCS, LIBNAME, SPLIT_FUNCS  # noqa: E402

PBASE, PDESC_END = 0x90010, 0x94000
IMMUSE = collections.defaultdict(set)  # program address -> functions that load it as an immediate (or are passed it)


def pw(a):
    return struct.unpack_from("<H", PROG, a - PBASE)[0]


def far(off, page):
    return page * 0x4000 + (off & 0x3FFF)


def isptr(a):
    return PBASE <= a < PDESC_END - 2 and 0x1C <= pw(a + 2) <= 0x1F and pw(a) < 0x4000


def ptr(a):
    return far(pw(a), pw(a + 2))


def cb(a):
    return CAL[a - BASE]


def cw(a):
    return struct.unpack_from("<H", CAL, a - BASE)[0]


def incal(a):
    return BASE <= a < END


def axis_len(a, w):
    return cb(a) if w == "u8" else cw(a)


def axis_size(a, w):
    n = axis_len(a, w)
    return (1 + n) if w == "u8" else (2 + 2 * n)


def axis_ok(a, w):
    """Plausible axis: count 2..64 and non-decreasing points that fit in the calibration."""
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


def wsize(w):
    return 1 if w == "u8" else 2


IMMRE = re.compile(r"^#0x([0-9a-f]+)$")
TABRE = re.compile(r"^\[r(\d+)\+#0x([89ab][0-9a-f]{3})\]$")


def writer(ins, i, reg, lookback=30):
    """Walk back from instruction i for the last writer of reg; stop at another CALLS. Returns (kind, value)."""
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
    split = []  # dicts
    tabuse = collections.defaultdict(set)  # program table address -> {(caller, func)}
    imm_starts = set()
    for p in sorted((RE / "decomp").glob("*.c")):
        name, entry, ins = cal_xref.parse(p)
        axes = {}
        for i, (at, mn, ops, lab) in enumerate(ins):
            for op in ops:
                m = IMMRE.match(op)
                if m:
                    v = int(m.group(1), 16)
                    if 0x8000 <= v < 0xC000:
                        a = 0x90000 + (v & 0x3FFF)
                        if isptr(a):
                            imm_starts.add(a)
                        # program-table (struct) base passed to a function: remember who uses it
                        nxt = next((ins[j][2][0] for j in range(i + 1, min(i + 4, len(ins)))
                                    if ins[j][1] == "calls" and ins[j][2]), None)
                        if nxt and not isptr(a):
                            callee = nxt.replace("0x", "")[-6:].zfill(6)
                            if not "0a3000" <= callee < "0a5800":  # not a lib call with a constant
                                IMMUSE[a] |= {entry, callee}
            if mn != "calls" or not ops:
                continue
            tgt = ops[0].replace("0x", "")[-6:].zfill(6)
            if tgt in DESC_FUNCS:
                w = writer(ins, i, "r12")
                if w and w[0] == "imm" and 0x8000 <= w[1] < 0xC000:
                    d = 0x90000 + (w[1] & 0x3FFF)
                    descs[d]["funcs"].add(tgt)
                    descs[d]["callers"].add(entry)
            elif tgt in AXIS_FUNCS or tgt in SPLIT_FUNCS:
                w12, w13 = writer(ins, i, "r12"), writer(ins, i, "r13")
                rec = dict(func=tgt, caller=entry, at=at)
                if w12 and w13 and w12[0] == "imm" and w13[0] == "imm" and 0x1C <= w13[1] <= 0x1F:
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
    def __init__(self, start, end, kind):
        self.start, self.end, self.kind = start, end, kind
        self.desc, self.lib, self.readers, self.notes = set(), set(), set(), set()
        self.dims = ""


def main():
    args = [a for a in sys.argv[1:]]
    jpath = None
    if "--json" in args:
        k = args.index("--json")
        jpath = args[k + 1]
        del args[k:k + 2]
    out_path = Path(args[0]) if args else RE / "cal_map.tsv"

    descs, split, tabuse, imm_starts = scan_code()
    xr_scalars = cal_xref_scalars()
    ents = {}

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

    # ---- 1. descriptors -------------------------------------------------------------------------------------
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
            # structural inference: count pointers, test axis widths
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
        if dw is None:  # width unknown: decide from room up to the next pointer target later; assume u8 for now
            dw = "u8?"
        size = nx * ny * (2 if dw == "u16" else 1)
        if npt == 3:
            dims = f"{nx}x{ny} {dw.rstrip('?')} (x {xw} @{xa:05x}, y {yw} @{p[2]:05x})"
        else:
            dims = f"{nx} {dw.rstrip('?')} (x {xw} @{xa:05x})"
        kd = "map2d" if npt == 3 else "map1d"
        notes = []
        if fn and DESC_FUNCS[fn][0].startswith("step"):
            notes.append("step (no interpolation)")
        if inferred:
            notes.append("type inferred from structure (no lib call found); data width guessed u8")
        if len(fns) > 1:
            notes.append("also read by " + ",".join(LIBNAME[f] for f in fns[1:]))
        callers = sorted(info["callers"]) or [None]
        for c in callers:
            add(data, data + size - 1, kd, f"{d:05x}", LIBNAME.get(fn), dims, c, "; ".join(notes) or None)
            add(xa, xa + axis_size(xa, xw) - 1, "axis", f"{d:05x}", None, f"{nx} {xw}", c, None)
            if npt == 3:
                add(p[2], p[2] + axis_size(p[2], yw) - 1, "axis", f"{d:05x}", None, f"{ny} {yw}", c, None)
        desc_out.append(dict(desc=d, func=fn, lib=LIBNAME.get(fn), data=data, x=xa, xw=xw, y=p[2] if npt == 3 else None,
                             yw=yw, nx=nx, ny=ny, dw=dw, callers=sorted(info["callers"]), inferred=inferred))

    # ---- 2. split-axis protocol -------------------------------------------------------------------------------
    for s in split:
        if s["kind"] == "axis":
            if "phys" in s and incal(s["phys"]):
                a, w = s["phys"], s["w"]
                add(a, a + axis_size(a, w) - 1, "axis", None, LIBNAME[s["func"]], f"{axis_len(a, w)} {w}", s["caller"],
                    "split axis " + s["which"])
            continue
        if "phys" not in s:
            continue
        a, w = s["phys"], s["w"]
        if not incal(a):
            continue
        A, B = s.get("A"), s.get("B")
        if A is None or (s["dims"] == 2 and B is None):
            add(a, a + wsize(w) - 1, "map?", None, LIBNAME[s["func"]], "", s["caller"],
                "split data, axis set elsewhere (size unknown)")
            continue
        na = axis_len(A[0], A[1])
        nb = axis_len(B[0], B[1]) if B else 1
        kd = "map2d" if s["dims"] == 2 else "map1d"
        dims = f"{na}x{nb} {w} (A @{A[0]:05x}, B @{B[0]:05x})" if B else f"{na} {w} (A @{A[0]:05x})"
        note = "split, step" if "step" in LIBNAME[s["func"]] else "split"
        add(a, a + na * nb * wsize(w) - 1, kd, None, LIBNAME[s["func"]], dims, s["caller"], note)

    # ---- 3. orphan far pointers in the program's table area -------------------------------------------------
    orphans = []
    a = PBASE
    while a < PDESC_END - 2:
        if isptr(a) and a not in used_ptrs:
            orphans.append(a)
            a += 4
        else:
            a += 2
    # attribute table users: a table use at T covers T, T+stride... we only know the base, so match the nearest base <= ptr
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
        if 0x9132C <= o < 0x91488:
            continue  # DID table (0x912D8): handled in the header section
        dims = ""
        if 0x91E08 <= o < 0x91EA8:  # VVT setpoint table: 20 modes x 2 outputs, A = load axis, B = rpm axis by mode % 4
            i, bank = (o - 0x91E08) // 8, (o - 0x91E08) % 8 // 4
            bax = [0x71498, 0x714E6, 0x714D0, 0x714BA][i % 4]
            dims = f"{cw(bax)}x{cb(0x70DE4)} u16 (A u8 @70de4, B u16 @{bax:05x}) mode {i} out {'e0be' if bank == 0 else 'e0c0'}"
            dims = f"{cb(0x70DE4)}x{cw(bax)} u16 (A u8 @70de4 = 0xd534, B u16 @{bax:05x} = rpm) mode {i}, -> " + \
                ("0xe0be" if bank == 0 else "0xe0c0")
            add(t, t + 2 * cw(bax) * cb(0x70DE4) - 1, "map2d", tag, "lib_split2d_u16", dims, "0c5e78",
                "split; via far-pointer table 0x91E08 indexed by mode 0xCA87 = 4*0xCA86 + 2*FD56.7 + FD56.4")
            continue
        add(t, t, "ptrtarget", tag, ",".join(sorted({LIBNAME.get(f, f) for _, f in users})) or None, dims,
            ",".join(sorted({c for c, _ in users})) or None, "data via program pointer table; extent to next item")

    # ---- 4. scalars and indexed tables ----------------------------------------------------------------------
    for s in xr_scalars:
        a = s["phys"]
        if s["caller"] == "09099c":
            continue  # startup code writing through DPP0 before it is set to 0x1C: not calibration
        if s["mode"] == "direct":
            add(a, a + s["width"] - 1, "scalar", None, None, f"u{8 * s['width']}", s["caller"], None)
        else:
            if s.get("extp") is None and (a - BASE < 0x100 or "0a3000" <= s["caller"] < "0a5800"):
                continue  # small displacement = struct offset through a pointer register
            add(a, a + s["width"] - 1, "table", None, None, f"u{8 * s['width']}[]", s["caller"], "indexed base")

    # ---- 4b. fault (DTC) records: near pointers (DPP0) in the fault path table 0x90E90, 8 bytes per id ----------
    recs = collections.defaultdict(list)
    for fid in range(0x77):
        recs[0x70000 + pw(0x90E90 + 8 * fid)].append(fid)
    for a, ids in sorted(recs.items()):
        add(a, a + 39, "table", None, None, "40 bytes", "obd_fault_report*",
            "fault record for id " + ",".join(f"{i:02x}" for i in ids) +
            " (+0/+1 DTC, +2 debounce step, +3 limit, +5 symptom mask, +7 drive cycles, +0F.. per-symptom flags)")
    for a, b, k, n in MANUAL:
        add(a, b, k, None, None, "", None, n)

    # ---- 5. header / checksum -------------------------------------------------------------------------------
    for st, en, note in HEADER:
        add(st, en, "header", note=note)
    add(0x73EDC, 0x73EDF, "checksum", note="4 bytes before the CRC record (not covered by the CRC; differs per file)")
    add(0x73EE0, 0x73EF3, "checksum", note="CRC record: crc16, n=2, ranges 70000-73ADF, 74000-7E9BD")
    add(0x73EFE, 0x73EFF, "checksum", note="'OK' marker (valid-calibration flag)")

    # ---- resolve -------------------------------------------------------------------------------------------
    pri = {"header": 0, "checksum": 0, "map2d": 1, "map1d": 2, "axis": 3, "scalar": 4, "table": 5, "ptrtarget": 6,
           "map?": 7, "unknown": 8}
    owner = [None] * len(CAL)
    for e in sorted(ents.values(), key=lambda e: (pri[e.kind], e.start)):
        for x in range(e.start, e.end + 1):
            if owner[x - BASE] is None:
                owner[x - BASE] = e
            elif e.kind in ("scalar", "table") and owner[x - BASE].kind in ("map2d", "map1d", "axis"):
                o = owner[x - BASE]
                o.readers |= {r + "(direct)" for r in e.readers}
    # u8? data width guess: if the u8 extent is immediately followed by unowned non-FF bytes of the same length, u16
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
                    e.notes = {"type inferred from structure; data width guessed u16 (room for it)"}
    # extend table / ptrtarget / map? entries up to the next owned byte (bounded)
    for e in sorted(ents.values(), key=lambda e: e.start):
        if e.kind in ("table", "ptrtarget", "map?") and owner[e.start - BASE] is e:
            lim = 0x400 if e.kind != "table" else 0x100
            x = e.end + 1
            while x < END and owner[x - BASE] is None and x - e.start < lim and not all(
                    v == 0xFF for v in CAL[x - BASE:x - BASE + 8]):
                owner[x - BASE] = e
                x += 1
            e.end = x - 1
            if e.kind == "table":
                e.notes.add("extent guessed up to next known item")

    # gaps: FF runs (>= 4 bytes) are filler, the rest unknown
    gaps = []
    x = BASE
    while x < END:
        if owner[x - BASE] is None:
            y = x
            while y + 1 < END and owner[y + 1 - BASE] is None:
                y += 1
            # split [x, y] into FF runs and others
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
    hidden = [e for e in ents.values() if e not in rows]

    # names from symbols/*.tsv: map rows by descriptor, cal rows by start address
    names = {}
    for f in sorted((RE / "symbols").glob("*.tsv")):
        if "15_boot" in f.name:  # addresses of the boot block, not of this calibration
            continue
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

    allrows = [fmt(e) for e in rows]
    # axes shared by several descriptors are one row; scalar duplicates of the same address with other widths: keep
    allrows += [(a, b, k, "", "", "", "", "0xFF padding" if k == "filler" else "") for a, b, k in gaps]
    with open(out_path, "w") as f:
        f.write("start\tend\tkind\tdescriptor\tlib_func\tdims\treaders\tnote\n")
        for r in sorted(allrows, key=lambda r: (r[0], pri.get(r[2], 9), -r[1])):
            f.write(f"{r[0]:05x}\t{r[1]:05x}\t" + "\t".join(str(v) for v in r[2:]) + "\n")

    tot = len(CAL)
    by = collections.Counter(o.kind for o in owner if o is not None)
    ff = sum(b - a + 1 for a, b, k in gaps if k == "filler")
    unk = sum(b - a + 1 for a, b, k in gaps if k == "unknown")
    known = sum(by.values())
    print(f"bytes {tot}: attributed {known} ({100 * known / tot:.1f}%), FF filler {ff} ({100 * ff / tot:.1f}%), "
          f"unknown {unk} ({100 * unk / tot:.1f}%)")
    print("by kind:", dict(sorted(by.items())))
    print(f"descriptors {len(desc_out)} ({sum(d['inferred'] for d in desc_out)} inferred), orphan ptrs {len(orphans)}, "
          f"rows {len(allrows)}")
    if jpath:
        json.dump(dict(descriptors=desc_out, orphans=[dict(at=o, target=ptr(o)) for o in orphans],
                       tabuse={hex(k): sorted(v) for k, v in tabuse.items()},
                       stats=dict(total=tot, known=known, filler=ff, unknown=unk, by=by)), open(jpath, "w"), indent=0)


def cal_xref_scalars():
    import io
    import contextlib
    buf = io.StringIO()
    old = sys.argv
    sys.argv = ["cal_xref"]
    try:
        with contextlib.redirect_stdout(buf):
            cal_xref.main()
    finally:
        sys.argv = old
    return json.loads(buf.getvalue())["scalars"]


# Items found by hand (pointer set up in RAM, or other indirect access)
MANUAL = [
    (0x7174A, 0x71949, "table", "256 x u16 rising curve (0..); far pointer stored in RAM 0xF69A/0xF69C by FUN_0943e2 "
                                "at startup; reader not found statically"),
]


# Header fields (file offsets 0x00-0x97); DID numbers from the identification table at 0x912D8 (DID, len, far ptr).
HEADER = [
    (0x70000, 0x70007, "cal ID 'SA58300A' (DID 0x74, 8 bytes)"),
    (0x70008, 0x70012, "program ID 'O7583000111' (O7583, 3 x '0', '111')"),
    (0x70013, 0x7003F, "3 x 'O750083000000111' (program/boot block compatibility IDs)"),
    (0x70040, 0x7004B, "'CAO75830.DAT' calibration file name"),
    (0x7004C, 0x7004F, "FF"),
    (0x70050, 0x70053, "DID 0xC1 (4 bytes): 00 00 03 00"),
    (0x70054, 0x7005F, "DID 0xC3 (12 bytes): '6577935870  '"),
    (0x70060, 0x70068, "FF"),
    (0x70069, 0x7006A, "DID 0x9A (2 bytes): 0F 81"),
    (0x7006B, 0x7006C, "DID 0x95 (2 bytes): 03 00"),
    (0x7006D, 0x70070, "DID 0xCB (4 bytes): 03 4F C4 E2 = 55559394 (end-model part number)"),
    (0x70071, 0x70072, "DID 0xDB (2 bytes): 'DH' broadcast code"),
    (0x70073, 0x7007D, "'55559394 DH' (part number + broadcast code, text)"),
    (0x7007E, 0x70083, "DID 0x97 (6 bytes): 'Z16XER' engine"),
    (0x70084, 0x70089, "DID 0x96 (6 bytes): 'S07004'"),
    (0x7008A, 0x70093, "DID 0x75 (10 bytes): '3300A_3.00'"),
    (0x70094, 0x70097, "'D+' + 00 00 (end of ID strings)"),
]


if __name__ == "__main__":
    main()
