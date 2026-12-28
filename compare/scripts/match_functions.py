#!/usr/bin/env python3
"""Match named Simtec 75 functions against Ford SIM29 machine code.

Usage:
    python3 compare/scripts/match_functions.py [--sim29 sim29/dumps/7M51BBC.bin] [--min-hits 2]
"""

from __future__ import annotations

import argparse
import glob
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
S75_PROG = ROOT / "simtec75/sps/O758301C.BIN"
S75_SYMS = ROOT / "simtec75/re/symbols"
DEFAULT_SIM29 = ROOT / "sim29/dumps/7M51BBC.bin"


def load_s75_funcs() -> list[tuple[int, str]]:
    funcs: list[tuple[int, str]] = []
    for p in sorted(glob.glob(str(S75_SYMS / "*.tsv"))):
        if "15_boot" in p:
            continue
        with open(p) as f:
            for line in f:
                parts = line.rstrip("\n").split("\t")
                if len(parts) < 3 or parts[0] != "func":
                    continue
                try:
                    addr = int(parts[1], 16)
                except ValueError:
                    continue
                if 0x80000 <= addr < 0xE0000:
                    funcs.append((addr, parts[2]))
    return sorted(set(funcs))


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--sim29", type=Path, default=DEFAULT_SIM29)
    ap.add_argument("--chunk", type=int, default=16, help="Exact match chunk size in bytes")
    ap.add_argument("--min-hits", type=int, default=2)
    args = ap.parse_args()

    s75 = S75_PROG.read_bytes()
    s29_full = args.sim29.read_bytes()
    s29 = s29_full[0x10000:0x70000]
    funcs = load_s75_funcs()

    k = args.chunk
    s29_idx: dict[bytes, int] = {}
    for i in range(0, len(s29) - k, 2):
        c = s29[i : i + k]
        if len(set(c)) > 2 and c not in s29_idx:
            s29_idx[c] = 0x90000 + i

    matches: list[tuple[int, int, int, str, int]] = []
    for idx, (addr, name) in enumerate(funcs):
        end = funcs[idx + 1][0] if idx + 1 < len(funcs) else 0xE0000
        end = min(end, addr + 0x2000)
        off0, off1 = addr - 0x80000, end - 0x80000
        hits = 0
        first_s29 = 0
        for o in range(off0, max(off0, off1 - k), 2):
            c = s75[o : o + k]
            if c in s29_idx:
                hits += 1
                if not first_s29:
                    first_s29 = s29_idx[c]
        if hits >= args.min_hits:
            matches.append((hits, end - addr, addr, name, first_s29))

    matches.sort(reverse=True)
    print(f"Simtec 75 ({len(funcs)} funcs) vs {args.sim29.name}: {len(matches)} matches (>={args.min_hits} x {k}B)")
    for hits, sz, addr, name, s29_addr in matches:
        print(f"  S75 0x{addr:05X} (sz={sz:4d}, hits={hits:4d})  {name:35s} -> SIM29 ~0x{s29_addr:05X}")


if __name__ == "__main__":
    main()
