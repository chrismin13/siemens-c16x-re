#!/usr/bin/env python3
"""Compare Ford SIM29 factory calibration variants against 7M51BBC (and 7M51AZB vs 7U1LBA Caterham).

Highlights contiguous differing byte regions across Focus Mk2 (7M51BBC), Morgan 4/4 (8U1LAB),
Focus MY2008.25 (7M51BGA), Focus 2007 (7M51AZB), and Caterham (7U1LBA).
"""
from __future__ import annotations

import argparse
from pathlib import Path

DUMPS = Path(__file__).resolve().parent.parent / "dumps"
BASE = 0x80000


def diff_runs(a: bytes, b: bytes, start: int = 0x70000, end: int = 0x7F800, gap: int = 4):
    diffs = [off for off in range(start, end) if a[off] != b[off]]
    runs = []
    for off in diffs:
        if runs and off - runs[-1][1] <= gap:
            runs[-1][1] = off
            runs[-1][2] += 1
        else:
            runs.append([off, off, 1])
    return diffs, runs


def report(name_a: str, name_b: str, gap: int = 4, limit: int = 60):
    ba = (DUMPS / f"{name_a}.bin").read_bytes()
    bb = (DUMPS / f"{name_b}.bin").read_bytes()
    pdiffs = sum(1 for i in range(0x10000, 0x70000) if ba[i] != bb[i])
    cdiffs, runs = diff_runs(ba, bb, gap=gap)
    print(f"=== {name_a} vs {name_b}: prog diffs={pdiffs}, cal diffs={len(cdiffs)} across {len(runs)} clusters (gap<={gap}) ===")
    for s, e, cnt in runs[:limit]:
        span = e - s + 1
        sa = " ".join(f"{x:02x}" for x in ba[s : min(e + 1, s + 12)])
        sb = " ".join(f"{x:02x}" for x in bb[s : min(e + 1, s + 12)])
        tail = " ..." if span > 12 else ""
        print(f"  0x{s+BASE:05x}..0x{e+BASE:05x} (span={span:4d}, diff={cnt:4d}): {sa}{tail}  |  {sb}{tail}")
    if len(runs) > limit:
        print(f"  ... ({len(runs) - limit} more clusters)")
    print()


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--gap", type=int, default=4)
    ap.add_argument("--limit", type=int, default=80)
    args = ap.parse_args()
    report("7M51BBC", "8U1LAB", args.gap, args.limit)
    report("7M51BBC", "7M51BGA", args.gap, args.limit)
    report("7M51AZB", "7U1LBA", args.gap, args.limit)
    report("7M51BBC", "7M51AZB", args.gap, 40)


if __name__ == "__main__":
    main()
