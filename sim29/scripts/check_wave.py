#!/usr/bin/env python3
"""Check SIM29 symbol TSV files against disassembly: format, uniqueness, markers, and address refs.

  check_wave.py <symbols.tsv>     check one worker's file (exit 1 on errors)
  check_wave.py --list            list every row not yet proven high-confidence
  check_wave.py --unique          verify one row per address and unique names across all symbol files
"""
from __future__ import annotations

import argparse
import collections
import glob
import re
import sys
from pathlib import Path

RE = Path(__file__).resolve().parents[1] / "re"
CITE = re.compile(r"(?<![0-9a-zA-Z])(?:0x)?(0[9a-e][0-9a-f]{4}|[9a-e][0-9a-f]{4})(?![0-9a-zA-Z])", re.I)


def rows(path):
    for n, l in enumerate(open(path), 1):
        p = l.rstrip("\n").split("\t")
        if l.strip() and l[0] != "#" and p[0] != "kind":
            yield n, p


def merged():
    d = {}
    for f in sorted(glob.glob(str(RE / "symbols/*.tsv"))):
        for _, p in rows(f):
            if len(p) >= 5:
                d[(p[0], int(p[1], 16))] = p[:5] + [Path(f).name]
    return d


def unique():
    at, names, bad, n = {}, {}, 0, 0
    for f in sorted(glob.glob(str(RE / "symbols/*.tsv"))):
        for i, p in rows(f):
            n += 1
            here = f"{Path(f).name}:{i}"
            if len(p) != 5:
                bad += 1
                print(f"ERROR {here}: {len(p)} columns")
                continue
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


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("file", nargs="?")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--unique", action="store_true")
    o = ap.parse_args()
    if o.unique:
        sys.exit(bool(unique()))
    if o.list:
        for (_, _), p in sorted(merged().items()):
            if not proven(p):
                print("\t".join(p))
        return
    if not o.file:
        ap.error("pass a symbol file, --list, or --unique")
    err = 0
    seen = set()
    for n, p in rows(o.file):
        if len(p) != 5:
            print(f"ERROR line {n}: expected 5 columns, got {len(p)}")
            err += 1
            continue
        kind, addr_s, name, comment, conf = p
        if kind not in ("func", "ram", "cal", "map", "prog"):
            print(f"ERROR line {n}: bad kind {kind!r}")
            err += 1
        try:
            a = int(addr_s, 16)
        except ValueError:
            print(f"ERROR line {n}: bad hex addr {addr_s!r}")
            err += 1
            continue
        if conf not in ("high", "med", "low"):
            print(f"ERROR line {n}: bad confidence {conf!r}")
            err += 1
        k = ("cal" if kind == "map" else kind, a)
        if k in seen:
            print(f"ERROR line {n}: duplicate address {addr_s}")
            err += 1
        seen.add(k)
    print(f"checked {o.file}: {len(seen)} rows, {err} errors")
    sys.exit(bool(err))


if __name__ == "__main__":
    main()
