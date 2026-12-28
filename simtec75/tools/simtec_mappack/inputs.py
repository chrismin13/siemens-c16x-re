"""Find the input variable of every map axis in the O758301C disassembly (ecu/simtec75/re/decomp/*.c).

The descriptor map functions take x in R13/RL13 and y in R14/RL14; the split-axis functions take x in R14/RL14. For each
call we walk back to the instruction that last wrote that register and follow register-to-register moves, so the result
is a RAM address (`0xcada`), a function result (`ret:0d0814`), a constant (`#0x40`) or `?`.
"""
from __future__ import annotations

import re
import sys
from collections import defaultdict
from pathlib import Path

def _find_re() -> Path:
    p = Path(__file__).parent
    for anc in (p, *p.parents):
        if (anc / "ecu/simtec75/re").is_dir():
            return anc / "ecu/simtec75/re"
        if (anc / "simtec75/re").is_dir():
            return anc / "simtec75/re"
    return Path(__file__).resolve().parents[2] / "re"


RE = _find_re()
ROOT = RE.parents[1] if RE.parent.name == "simtec75" and RE.parents[1].name == "ecu" else RE.parent
sys.path.insert(0, str(RE / "scripts"))
import cal_xref  # noqa: E402
from cal_xref import AXIS_FUNCS, DESC_FUNCS, SPLIT_FUNCS  # noqa: E402

REG = re.compile(r"^r[lh]?(\d+)$")
MEMOP = re.compile(r"^0x([0-9a-f]{3,5})$")
IMMOP = re.compile(r"^#(0x[0-9a-f]+|\d+)$")


def _reg(op: str):
    m = REG.match(op.strip().lower())
    return int(m.group(1)) if m else None


def _far(off, page):
    return page * 0x4000 + (off & 0x3FFF)


def source(ins, i: int, reg: int, depth: int = 0, lookback: int = 40):
    """Describe what register `reg` holds just before instruction i."""
    if depth > 4:
        return "?"
    for j in range(i - 1, max(-1, i - lookback), -1):
        at, mn, ops, lab = ins[j]
        if mn == "calls":
            if reg in (4, 5):
                tgt = ops[0].replace("0x", "")[-6:].zfill(6) if ops else "?"
                return f"ret:{tgt}"
            continue  # library calls preserve R13/R14 only by convention; keep walking (good enough for loads)
        if mn in ("rets", "ret", "reti"):
            return "?"
        if not ops or _reg(ops[0]) != reg:
            continue
        if mn in ("mov", "movb", "movbz", "movbs") and len(ops) == 2:
            src = ops[1].strip().lower()
            m = MEMOP.match(src)
            if m:
                a = int(m.group(1), 16)
                return f"0x{a:04x}" if a >= 0x4000 else f"cal:{0x70000 + a:05x}"
            m = IMMOP.match(src)
            if m:
                return "#" + m.group(1)
            r = _reg(src)
            if r is not None:
                return source(ins, j, r, depth + 1)
            return f"expr:{mn} {src}"
        if mn in ("shr", "shl", "ashr", "add", "sub", "addb", "subb", "and", "or", "mul", "div", "neg", "cpl"):
            base = source(ins, j, reg, depth + 1)
            return f"{base}~{mn} {','.join(ops[1:])}"
        return f"expr:{mn} {','.join(ops)}"
    return "?"


def scan():
    """Return {descriptor: [(caller, x_src, y_src)]} and {(axis phys, which): [(caller, x_src)]}."""
    desc = defaultdict(list)
    split = defaultdict(list)
    for p in sorted((RE / "decomp").glob("*.c")):
        name, entry, ins = cal_xref.parse(p)
        for i, (at, mn, ops, lab) in enumerate(ins):
            if mn != "calls" or not ops:
                continue
            tgt = ops[0].replace("0x", "")[-6:].zfill(6)
            if tgt in DESC_FUNCS:
                r12 = source(ins, i, 12)
                if not r12.startswith("#"):
                    continue
                v = int(r12[1:], 0)
                if not 0x8000 <= v < 0xC000:
                    continue
                d = 0x90000 + (v & 0x3FFF)
                y = source(ins, i, 14) if DESC_FUNCS[tgt][3] else None
                desc[d].append((entry, source(ins, i, 13), y))
            elif tgt in AXIS_FUNCS:
                o, pg = source(ins, i, 12), source(ins, i, 13)
                if o.startswith("#") and pg.startswith("#"):
                    phys = _far(int(o[1:], 0), int(pg[1:], 0))
                    split[phys].append((entry, source(ins, i, 14)))
    return desc, split


if __name__ == "__main__":
    import collections
    d, s = scan()
    c = collections.Counter()
    for v in list(d.values()):
        for _, x, y in v:
            c[x] += 1
            if y:
                c[y] += 1
    for v in s.values():
        for _, x in v:
            c[x] += 1
    print(len(d), "descriptors,", len(s), "split axes")
    for k, n in c.most_common(70):
        print(f"{n:4} {k}")
