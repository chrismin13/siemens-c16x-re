#!/usr/bin/env python3
"""Check symbol rows against the disassembly: format, markers, and that the code a row cites really touches its address.

  check_wave.py <symbols.tsv> [--targets work_units/packages/NN.txt]   check one worker's file (exit 1 on errors)
  check_wave.py --list                                                 every row that is not proven yet (all symbol files merged)
  check_wave.py --unique                                               one row per address and unique names over all symbol files (exit 1 if not)
"""
import argparse, collections, glob, re, sys
from pathlib import Path

RE = Path(__file__).resolve().parents[1]
CITE = re.compile(r"(?<![0-9a-zA-Z])(?:0x)?(0[0-9a-f]{5}|9[0-9a-f]{4})(?![0-9a-zA-Z])", re.I)


def rows(path):
    for n, l in enumerate(open(path), 1):
        p = l.rstrip("\n").split("\t")
        if l.strip() and l[0] != "#" and p[0] != "kind":
            yield n, p


def merged():
    d = {}
    for f in sorted(glob.glob(str(RE / "symbols/*.tsv"))):
        if "15_boot" in f:
            continue
        for _, p in rows(f):
            if len(p) >= 5:
                d[(p[0], int(p[1], 16))] = p[:5] + [Path(f).name]
    return d


def unique():
    """One address, one row: errors for every second row, and for a name on two addresses. 15_boot is another image."""
    at, names, bad, n = {}, {}, 0, 0
    for f in sorted(glob.glob(str(RE / "symbols/*.tsv"))):
        if "15_boot" in f:
            continue
        for i, p in rows(f):
            n += 1
            here = f"{Path(f).name}:{i}"
            if len(p) != 5:
                bad += 1
                print(f"ERROR {here}: {len(p)} columns")
                continue
            # map and cal share the calibration's addresses, so one of the two is enough
            k = ("cal" if p[0] == "map" else p[0], int(p[1], 16))
            if k in at:
                bad += 1
                print(f"ERROR {here} {p[1]} {p[2]}: already described in {at[k]}")
            at.setdefault(k, here)
            if names.setdefault(p[2], k) != k:
                bad += 1
                print(f"ERROR {here} {p[1]} {p[2]}: name already used at {names[p[2]][1]:05x}")
    print(f"{n} rows, {bad} errors")
    return bad


def proven(p):
    return p[4] == "high" and not re.search(r"; (unknown|inferred):", p[3])


def listing():
    """All instructions as (address, operand text, function entry)."""
    out = {}
    for f in glob.glob(str(RE / "decomp/*.c")):
        on = False
        for l in open(f, errors="replace"):
            if l.startswith("/* ---- disassembly"):
                on = True
            elif on and re.match(r"[0-9a-f]{6}  ", l):
                out[int(l[:6], 16)] = (l[8:].strip(), int(Path(f).stem, 16))
    return out


def operands(kind, a):
    """How the disassembly can write this address."""
    s = {f"0x{a:x}"}
    if kind != "ram" and a >= 0x70000:
        off = a & 0x3FFF
        s |= {f"0x{off:x}"} if a < 0x80000 else {f"0x{off | 0x8000:x}", f"0x{off:x}"}
        if off < 10:
            s.add(str(off))
    if 0xF000 <= a < 0xFE00:  # bit instructions print the word address
        s.add(f"0x{a & ~1:x}")
    return s


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("file", nargs="?")
    ap.add_argument("--targets")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--unique", action="store_true")
    o = ap.parse_args()
    if o.unique:
        sys.exit(bool(unique()))
    if o.list:
        for (k, a), p in sorted(merged().items()):
            if not proven(p):
                print("\t".join(p))
        return
    code = listing()
    entries = {f for _, f in code.values()}
    byfn = collections.defaultdict(str)
    for t, f in code.values():
        byfn[f] += t + "\n"
    err = warn = high = 0
    names, seen = collections.Counter(), set()
    others = {(k): p for k, p in merged().items() if p[5] != Path(o.file).name}
    taken = {p[2]: k for k, p in others.items()}

    def say(kind, n, p, msg):
        nonlocal err, warn
        err += kind == "ERROR"
        warn += kind == "warn"
        print(f"{kind} line {n} {p[1] if len(p) > 1 else ''} {p[2] if len(p) > 2 else ''}: {msg}")

    for n, p in rows(o.file):
        if len(p) != 5:
            say("ERROR", n, p, f"{len(p)} columns")
            continue
        kind, a, name, com, conf = p[0], int(p[1], 16), p[2], p[3], p[4]
        seen.add((kind, a))
        names[name] += 1
        if names[name] > 1 or (name in taken and taken[name][1] != a):
            say("ERROR", n, p, "name already used")
        marked = re.search(r"; (unknown|inferred): \S", com)
        if conf not in ("high", "med", "low"):
            say("ERROR", n, p, "confidence")
        elif conf == "high" and marked:
            say("ERROR", n, p, "high with an open point")
        elif conf == "med" and not marked or conf == "low" and "; unknown: " not in com:
            say("ERROR", n, p, "no marker says what is open")
        if conf != "high":
            continue
        high += 1
        cites = {int(m, 16) for m in CITE.findall(com)}
        real = {c for c in cites if c in code and c != a}
        if kind == "func":
            if a not in entries:
                say("ERROR", n, p, "not a function entry")
            continue
        if not real:
            say("ERROR", n, p, "high, but cites no code address")
            continue
        ops = operands(kind, a)
        pat = re.compile("|".join(re.escape(x) + r"(?![0-9a-f])" for x in ops))
        hit = any(pat.search(code[c][0]) or pat.search(byfn[code[c][1]]) for c in real)
        if not hit and not re.search(r"\b(via|through|pointer|indexed|index|table|block|base|array|copy|copied)\b", com, re.I):
            say("ERROR", n, p, "none of the cited code touches this address; cite the right code, or say how it is reached (via pointer 0x..., indexed from 0x...)")
        elif not hit:
            say("warn", n, p, "reached indirectly, coordinator will look")
    if o.targets:
        want = {(q[0], int(q[1], 16)) for q in (l.split("\t") for l in open(o.targets) if l.strip() and l[0] != "#")}
        # done: a row in this file or another one; map and cal share the calibration's addresses, so either will do
        done = seen | set(others)
        done |= {({"map": "cal", "cal": "map"}[k], a) for k, a in done if k in ("map", "cal")}
        for k in sorted(want - done):
            err += 1
            print(f"ERROR missing target {k[0]} {k[1]:06x}")
    print(f"{len(seen)} rows, {high} high, {err} errors, {warn} warnings")
    sys.exit(bool(err))


if __name__ == "__main__":
    main()
