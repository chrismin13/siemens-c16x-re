#!/usr/bin/env python3
"""Compare Siemens Simtec C166 ECU firmware across models and generations (2000–2011).

Reads directly from the archived GlobalTIS SPS snapshots under sps/*/blobs/.

    python3 ecu/simtec75/re/scripts/simtec_compare.py inventory       # all 28 C166 Simtec programs & memory maps
    python3 ecu/simtec75/re/scripts/simtec_compare.py diff-75         # exact O7581 -> O7583 function diff + 75.1 CAN/tasks
    python3 ecu/simtec75/re/scripts/simtec_compare.py cals-75         # all 16 Simtec 75 calibrations (75.1 + 75.5)
    python3 ecu/simtec75/re/scripts/simtec_compare.py thermal-window  # cold-start catalyst heating window 2002 -> 2011
    python3 ecu/simtec75/re/scripts/simtec_compare.py lineage         # pairwise C166 opcode-sequence similarity
"""
import argparse
import csv
import gzip
import hashlib
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
SPS = ROOT / "sps"
RE = ROOT / "ecu" / "simtec75" / "re"

# Exact Infineon C166 4-byte opcodes
FOUR_BYTE_OPS = {
    0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x0A,
    0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x1A,
    0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x2A,
    0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x3A,
    0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x4A,
    0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x5A,
    0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x6A,
    0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x7A,
    0x82, 0x84, 0x86, 0x8A,
    0x92, 0x94, 0x96, 0x9A,
    0xA2, 0xA4, 0xA6, 0xAA,
    0xB2, 0xB4, 0xB6, 0xBA,
    0xC2, 0xC4, 0xC5, 0xC6, 0xCA,
    0xD2, 0xD4, 0xD5, 0xD6, 0xD7, 0xDA,
    0xE2, 0xE4, 0xE6, 0xE7, 0xEA,
    0xF2, 0xF3, 0xF4, 0xF6, 0xF7, 0xFA,
}

# (tag, family, db, prog_file, sample_cal, cal_page_base, models, engines)
PROGRAMS = [
    ("O1026", "Simtec 71",   "2011",    "O102601C.BIN", "Ldc2601a.dr", 0x22, "Omega-B",               "Z22XE"),
    ("O1084", "Simtec 71",   "2011",    "O108401C.BIN", "M3c8400a.dr", 0x22, "Astra-G",               "Z18XE"),
    ("O10D1", "Simtec 71",   "2011",    "O10D101C.BIN", "MLCD101A.dr", 0x22, "Astra-G/Corsa-C/Vectra-B/Zafira/Omega-B", "Z18XE/Z22XE"),
    ("O10D2", "Simtec 71",   "2011",    "O10D201C.BIN", "M5HD200A.dr", 0x22, "Astra-G/Corsa-C/Meriva/Zafira",           "Z18XE"),
    ("O4051", "Simtec 71.1", "2011",    "O405101c.bin", "M5Q5102A.dr", 0x22, "Astra-G/Corsa-C/Meriva/Tigra-B/Zafira",   "Z18XE"),
    ("O15F2", "Simtec 71.5", "2011",    "O15f201c.bin", "R2CF200A.dr", 0x3C, "Vectra-C/Signum",       "Z18XE"),
    ("O4543", "Simtec 71.6", "2011",    "O454301C.BIN", "RBP4300A.dr", 0x3C, "Vectra-C/Signum",       "Z18XE/Z18XEL"),
    ("O4550", "Simtec 71.6", "2011",    "O455001c.bin", "RFP5000A.dr", 0x3C, "Vectra-C/Signum",       "Z18XE/Z18XEL"),
    ("O4660", "Simtec 71.6", "2011",    "O466001c.bin", "F6C6000A.dr", 0x3C, "Astra-H",               "Z18XE"),
    ("O20P2", "Simtec 81",   "2011",    "O20p201c.bin", "A7CP220A.dr", 0x3C, "Vectra-C/Signum",       "Z22YH"),
    ("O3072", "Simtec 81.1", "2011",    "O307201C.BIN", "A8C7220A.DR", 0x3C, "Vectra-C/Signum",       "Z22YH"),
    ("O30C1", "Simtec 81.1", "2011",    "O30C101C.BIN", "B8CC140A.dr", 0x3C, "Vectra-C/Signum",       "Z22YH"),
    ("O3290", "Simtec 81.1", "2011",    "O329001C.BIN", "U8C9V40A.dr", 0x3C, "Zafira-B",              "Z22YH"),
    ("O32A1", "Simtec 81.1", "2011",    "O32A101C.BIN", "V8AA110A.dr", 0x3C, "Astra-H/Zafira-B",      "Z22YH"),
    ("O6561", "Simtec 75.1", "2011",    "O656101C.BIN", "RM56101A.dr", 0x3C, "Astra-H/Zafira-B",      "Z18XER"),
    ("O6761", "Simtec 75.1", "2011",    "O676101C.BIN", "RZ56101A.dr", 0x3C, "Vectra-C/Signum",       "Z18XER"),
    ("O7581", "Simtec 75.5", "2011",    "O758101C.BIN", "TM58103A.dr", 0x1C, "Astra-H/Zafira-B",      "Z18XER/Z16XER"),
    ("O7583", "Simtec 75.5", "2011",    "O758301C.BIN", "SA58300A.dr", 0x1C, "Astra-H/Zafira-B",      "Z16XER/A16XER/Z18XER/A18XER"),
    ("O95B2", "Simtec 76.1", "ga-2011", "25181281.bin", "25182005.bin", 0x38, "Cruze/Lacetti",        "F16D4/F18D4"),
    ("O95C0", "Simtec 76.1", "ga-2011", "09071986.bin", "09004275.bin", 0x38, "Cruze",                "F18D4"),
    ("O95C1", "Simtec 76.1", "ga-2011", "24101733.bin", "24101736.bin", 0x38, "Cruze",                "F16D4"),
    ("O95E0", "Simtec 76.1", "ga-2010", "25183208.bin", "25184219.bin", 0x38, "Lacetti",              "F16D4/F18D4"),
    ("O95E3", "Simtec 76.1", "ga-2011", "25184174.bin", "25184429.bin", 0x38, "Cruze/Orlando/Lacetti","F16D4/F18D4"),
    ("O95E6", "Simtec 76.1", "ga-2011", "25185856.bin", "25185858.bin", 0x38, "Cruze",                "F18D4"),
    ("O95G4", "Simtec 76.1", "ga-2011", "25186183.bin", "25186185.bin", 0x38, "Cruze",                "F16D4/F18D4"),
    ("O96C1", "Simtec 76.2", "da-2011", "24100629.bin", "24104197.bin", 0x38, "Epica",                "X20D1/X25D1"),
    ("O96E1", "Simtec 76.2", "da-2011", "24103361.bin", "24103503.bin", 0x38, "Epica",                "X20D1/X25D1"),
    ("O96E2", "Simtec 76.2", "da-2011", "24104282.bin", "24104092.bin", 0x38, "Epica",                "X20D1/X25D1"),
]

_MOD_CACHE = {}


def load_blob(db: str, filename: str) -> bytes:
    if db not in _MOD_CACHE:
        idx = {}
        with open(SPS / db / "index" / "modules.tsv") as f:
            for r in csv.DictReader(f, delimiter="\t"):
                idx.setdefault(r["MODULENAME"].lower(), r["BLOB_PATH"])
        _MOD_CACHE[db] = idx
    bp = _MOD_CACHE[db].get(filename.lower())
    if not bp:
        raise FileNotFoundError(f"{db}/{filename}")
    return gzip.decompress((SPS / db / bp).read_bytes())


def prog_base_and_code_kb(p: bytes):
    _, nr = struct.unpack_from("<HH", p, 0)
    rngs = [struct.unpack_from("<II", p, 4 + 8 * i) for i in range(nr)]
    base = (rngs[0][0] & 0xFFFF0000) + 0x10
    kb = sum(b - a for a, b in rngs) / 1024.0
    return base, kb, rngs


def find_cal_base(c: bytes):
    for m in re.finditer(rb"OK", c):
        pos = m.start()
        if (pos & 0xFF) != 0xFE:
            continue
        ro = pos - 0x1E
        if ro < 0:
            continue
        _, nr = struct.unpack_from("<HH", c, ro)
        if 1 <= nr <= 8:
            r0 = struct.unpack_from("<II", c, ro + 4)
            if r0[1] > r0[0] and (r0[0] & 0xFFF) == 0:
                return r0[0], ro
    return None, None


def find_task_table(p: bytes, base: int):
    seg_lo = (base >> 16)
    seg_hi = seg_lo + 0x0D
    best = (0, 0)
    scan_end = min(0x8000 if len(p) > 0x80000 else 0x4000, len(p) - 4)
    for phase in (0, 2):
        cur, st = 0, 0
        for o in range(0x400 + phase, scan_end, 4):
            o16, s16 = struct.unpack_from("<HH", p, o)
            if seg_lo <= s16 <= seg_hi and (o16 & 1) == 0:
                if cur == 0:
                    st = base + o
                cur += 1
            else:
                if cur > best[1]:
                    best = (st, cur)
                cur = 0
        if cur > best[1]:
            best = (st, cur)
    return best


def extract_op_sigs(p: bytes, base: int) -> set:
    end_a = base + len(p)
    entries = set()
    for i in range(0x4000, len(p) - 4, 2):
        if p[i] == 0xDA:
            a = (p[i + 1] << 16) | struct.unpack_from("<H", p, i + 2)[0]
            if base + 0x4000 <= a < end_a and (a & 1) == 0:
                entries.add(a)
    entries = sorted(entries)
    sigs = set()
    for idx, a in enumerate(entries):
        nxt = entries[idx + 1] if idx + 1 < len(entries) else end_a
        off = a - base
        lim = min(nxt - base, len(p) - 2, off + 2048)
        ops = []
        q = off
        while q < lim:
            op = p[q]
            ops.append(op)
            if op == 0xDB and p[q + 1] == 0x00:
                break
            q += 4 if op in FOUR_BYTE_OPS else 2
        if len(ops) >= 6:
            sigs.add(hashlib.md5(bytes(ops)).hexdigest())
    return sigs


def cmd_inventory(_args):
    hdr = f"{'Tag':6} {'Family':11} {'Date':10} {'ProgBase':8} {'CodeKB':6} {'CalBase':8} {'CalSz':7} {'CRC@':6} {'Tasks':5} {'Engines':20} Models"
    print(hdr)
    print("-" * len(hdr))
    for tag, fam, db, pfn, cfn, _pg, models, engs in PROGRAMS:
        p = load_blob(db, pfn)
        c = load_blob(db, cfn)
        base, kb, _ = prog_base_and_code_kb(p)
        cbase, ccro = find_cal_base(c)
        _, ntasks = find_task_table(p, base)
        dt_m = re.search(rb"\b\d{2}\.\d{2}\.\d{4}\b", p)
        dt = dt_m.group(0).decode("latin1") if dt_m else ""
        cb_s = f"0x{cbase:05x}" if cbase is not None else "?"
        cr_s = f"0x{ccro:04x}" if ccro is not None else "?"
        print(f"{tag:6} {fam:11} {dt:10} 0x{base:06x} {kb:6.1f} {cb_s:8} 0x{len(c):05x} {cr_s:6} {ntasks:5d} {engs:20} {models}")


def cmd_diff_75(_args):
    p81 = load_blob("2011", "O758101C.BIN")
    p83 = load_blob("2011", "O758301C.BIN")
    base = 0x90010

    funcs = []
    with open(RE / "functions.tsv") as f:
        for r in csv.DictReader(f, delimiter="\t"):
            e = int(r["entry"], 16)
            if e >= 0x94000:
                funcs.append([e, int(r["bytes"]), r["name"]])
    funcs.sort()
    for i in range(len(funcs)):
        if funcs[i][1] <= 4 and i + 1 < len(funcs):
            funcs[i][1] = min(funcs[i + 1][0] - funcs[i][0], 2048)

    def norm_slice(data, off, sz):
        out, q, end = [], off, min(off + sz, len(data) - 1)
        while q < end:
            op, b1 = data[q], data[q + 1]
            if op in FOUR_BYTE_OPS and q + 4 <= end:
                out.append((op, 0 if op in (0xDA, 0xFA, 0xCA, 0xEA) else b1))
                q += 4
            else:
                out.append((op, 0 if (op & 0x0F) == 0x0D else b1))
                q += 2
        return out

    def find_anywhere(n83):
        if len(n83) < 4:
            return None
        op0 = n83[0][0]
        for off in range(0x4000, len(p81) - len(n83) * 2, 2):
            if p81[off] == op0:
                q, ok = off, True
                for op, b1 in n83:
                    if q + 2 > len(p81) or p81[q] != op:
                        ok = False
                        break
                    if op in FOUR_BYTE_OPS:
                        if (0 if op in (0xDA, 0xFA, 0xCA, 0xEA) else p81[q + 1]) != b1:
                            ok = False
                            break
                        q += 4
                    else:
                        if (0 if (op & 0x0F) == 0x0D else p81[q + 1]) != b1:
                            ok = False
                            break
                        q += 2
                if ok:
                    return off
        return None

    cur_delta, same, changed = 0, 0, []
    for entry, sz, name in funcs:
        off83 = entry - base
        n83 = norm_slice(p83, off83, sz)
        if not n83:
            continue
        found = None
        off81 = off83 + cur_delta
        if 0 <= off81 and off81 + sz <= len(p81) and norm_slice(p81, off81, sz) == n83:
            found = off81
        else:
            for d in range(-0x800, 0x802, 2):
                cand = off83 + cur_delta + d
                if 0 <= cand and cand + sz <= len(p81) and norm_slice(p81, cand, sz) == n83:
                    found = cand
                    cur_delta = found - off83
                    break
        if found is None and sz >= 16:
            found = find_anywhere(n83)
        if found is not None:
            same += 1
        else:
            changed.append((entry, sz, name))

    print(f"O758101C (2006-08-07) -> O758301C (2008-05-20): {same} identical, {len(changed)} structurally changed")
    for entry, sz, name in changed:
        print(f"  0x{entry:06X} ({sz:4d}B)  {name}")


def cmd_cals_75(_args):
    cals = [
        ("75.1 O6561", "RM56101A.dr", 0x484A),
        ("75.1 O6561", "RD56101A.dr", 0x484A),
        ("75.1 O6561", "RH56100A.dr", 0x484A),
        ("75.1 O6761", "RZ56101A.dr", 0x484A),
        ("75.1 O6761", "RE56101A.dr", 0x484A),
        ("75.1 O6761", "RG56100A.dr", 0x484A),
        ("75.5 O7581", "TM58103A.dr", 0x8316),
        ("75.5 O7581", "TD58103A.dr", 0x8316),
        ("75.5 O7581", "TH58103A.dr", 0x8316),
        ("75.5 O7583", "SA58300A.dr", 0x8356),
        ("75.5 O7583", "SD58300A.dr", 0x8356),
        ("75.5 O7583", "VA58301A.dr", 0x8356),
        ("75.5 O7583", "VD58301A.dr", 0x8356),
        ("75.5 O7583", "VF58301A.dr", 0x8356),
        ("75.5 O7583", "XA58301A.dr", 0x8356),
        ("75.5 O7583", "WA58300A.dr", 0x8356),
    ]
    print(f"{'Prog':10} {'File':12} {'PN':8} {'BC':3} {'Eng':6} {'Fam':6} {'CatHeat(0.1s) @[-15.8,-9.8,0,17.3,30,39.8,45,50.3]C'}")
    for prog, fn, csh in cals:
        d = load_blob("2011", fn)
        pn = struct.unpack_from(">I", d, 0x6D)[0]
        bc = d[0x71:0x73].decode("latin1").strip() or "--"
        eng = d[0x7E:0x84].decode("latin1").strip()
        fam = d[0x84:0x8A].decode("latin1").strip() or "------"
        dur = struct.unpack_from("<8H", d, csh)
        print(f"{prog:10} {fn:12} {pn:8d} {bc:3} {eng:6} {fam:6} {list(dur)}")


def cmd_thermal_window(_args):
    cases = [
        ("2002 Simtec 71.5 O15F2 Vectra-C Z18XE", "2011", "R2CF200A.dr", 0x0B00, 0x4286),
        ("2004 Simtec 71.6 O4550 Vectra-C Z18XE", "2011", "RFP5000A.dr", 0x0855, 0x18BC),
        ("2004 Simtec 71.6 O4660 Astra-H  Z18XE", "2011", "F6C6000A.dr", 0x0B2E, 0x4420),
        ("2006 Simtec 75.1 O6561 Astra-H  Z18XER", "2011", "RM56101A.dr", 0x0A35, 0x484A),
        ("2007 Simtec 75.1 O6761 Vectra-C Z18XER (EU)", "2011", "RZ56101A.dr", 0x0C38, 0x484A),
        ("2007 Simtec 75.1 O6761 Vectra-C Z18XER (RG)", "2011", "RG56100A.dr", 0x0C38, 0x484A),
        ("2006 Simtec 75.5 O7581 Astra-H  Z18XER", "2011", "TM58103A.dr", 0x0D19, 0x8316),
        ("2008 Simtec 75.5 O7583 Astra-H  Z16XER (SA)", "2011", "SA58300A.dr", 0x0D40, 0x8356),
        ("2010 Simtec 75.5 O7583 Astra-H  Z16XER (VF)", "2011", "VF58301A.dr", 0x0D40, 0x8356),
        ("2011 Simtec 75.5 O7583 Astra-H  A16XER (XA)", "2011", "XA58301A.dr", 0x0D40, 0x8356),
        ("2009 Simtec 76.1 O95B2 Cruze    1.6L", "ga-2011", "25182005.bin", 0x1426, 0xF0E6),
        ("2009 Simtec 76.1 O95B2 Cruze    1.8L", "ga-2011", "25182009.bin", 0x1426, 0xF0E6),
        ("2010 Simtec 76.1 O95E3 Cruze    1.6L", "ga-2011", "25184429.bin", 0x149E, 0xF12E),
        ("2010 Simtec 76.1 O95E3 Cruze    1.8L", "ga-2011", "25184440.bin", 0x149E, 0xF12E),
        ("2011 Simtec 76.1 O95G4 Cruze    1.6L", "ga-2011", "25186185.bin", 0x14F2, 0xF134),
        ("2011 Simtec 76.1 O95G4 Cruze    1.8L", "ga-2011", "25186188.bin", 0x14F2, 0xF134),
    ]
    for label, db, fn, ax_off, tbl_off in cases:
        d = load_blob(db, fn)
        n = d[ax_off]
        ax = [round(0.75 * x - 48, 2) for x in d[ax_off + 1:ax_off + 1 + n]]
        dur = struct.unpack_from(f"<{n}H", d, tbl_off)
        active = [(ax[i], ax[i + 1] if i + 1 < n else None, dur[i] / 10.0) for i in range(n) if dur[i] > 0]
        if active:
            win = ", ".join(f"[{a}..<{b}C]: {s:.0f}s" for a, b, s in active)
        else:
            win = "DISABLED (all 0)"
        print(f"{label:45} | {win}")


def cmd_lineage(_args):
    by_tag = {t: (db, fn) for t, _, db, fn, *_ in PROGRAMS}
    cache = {}

    def get_sigs(tag):
        if tag not in cache:
            p = load_blob(*by_tag[tag])
            base, _, _ = prog_base_and_code_kb(p)
            cache[tag] = extract_op_sigs(p, base)
        return cache[tag]

    pairs = [
        ("O1084", "O10D1"), ("O10D1", "O10D2"), ("O10D2", "O4051"),
        ("O15F2", "O4543"), ("O4543", "O4550"), ("O4550", "O4660"),
        ("O20P2", "O3072"), ("O3072", "O30C1"), ("O30C1", "O3290"), ("O3290", "O32A1"),
        ("O6561", "O6761"), ("O6561", "O7581"), ("O7581", "O7583"),
        ("O7583", "O95B2"), ("O95B2", "O95C0"), ("O95C0", "O95C1"),
        ("O95B2", "O95E0"), ("O95E0", "O95E3"), ("O95E3", "O95E6"), ("O95E6", "O95G4"),
        ("O96C1", "O96E1"), ("O96E1", "O96E2"), ("O95G4", "O96E2"),
    ]
    for a, b in pairs:
        sa, sb = get_sigs(a), get_sigs(b)
        ov = len(sa & sb)
        pct = 100.0 * ov / max(1, min(len(sa), len(sb)))
        print(f"  {a:6} ({len(sa):4d}) -> {b:6} ({len(sb):4d}): {ov:4d} exact opcode-seq matches ({pct:5.1f}%)")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=["inventory", "diff-75", "cals-75", "thermal-window", "lineage"])
    args = ap.parse_args()
    globals()[f"cmd_{args.cmd.replace('-', '_')}"](args)


if __name__ == "__main__":
    main()
