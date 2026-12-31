#!/usr/bin/env python3
"""Instruction & conditional-branch coverage report for custom Simtec 75 patches (`p3`).

Runs the full `tools.simtec_emu.test_emu` suite with `c166.c` instruction/branch tracking
enabled (zero extra bytes in the ECU binary) and maps every executed instruction and
conditional branch (taken vs not-taken) back to its patch, label, and assembly line.

Usage:
    python3 ecu/simtec75/program/coverage.py           # summary table + gaps
    python3 ecu/simtec75/program/coverage.py --detail  # list every uncovered branch/line
"""
from __future__ import annotations

import argparse
import re
import sys
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parent
SIMTEC = HERE.parent
REPO = SIMTEC.parent
CWD = Path.cwd()
for p in (str(HERE), str(CWD), str(REPO), str(SIMTEC / "tools")):
    if p not in sys.path:
        sys.path.insert(0, p)

import build  # noqa: E402
from patches import PATCHES  # noqa: E402
try:
    from tools.simtec_emu import cpu as emu_cpu  # noqa: E402
    TEST_MOD = "tools.simtec_emu.test_emu"
except ImportError:
    from simtec_emu import cpu as emu_cpu  # noqa: E402
    TEST_MOD = "simtec_emu.test_emu"


def _instruction_map(listing):
    """Return per-patch list of (addr, line_no, label, op, is_cond_branch, raw_line)."""
    syms = build.names()
    by_name = {p.name: p for p in PATCHES}
    out = {}
    for name, _hooks, at, code, labels in listing:
        p = by_name[name]
        # Walk lines in exact same order as assemble() to map each instruction to its address
        parsed = []
        cur_label = name
        for line_no, raw in enumerate(p.source.splitlines(), 1):
            s = raw.split(";")[0].strip().lower()
            m = re.match(r"(\w+):\s*(.*)", s)
            if m:
                cur_label = m[1]
                s = m[2]
            if s:
                op, _, rest = s.partition(" ")
                args = [a.strip() for a in rest.split(",")] if rest else []
                is_cond = (op == "jmp" and args[0] != "uc") or op in ("jb", "jnb")
                parsed.append((line_no, cur_label, op, is_cond, raw.strip()))

        # Compute exact byte offset of each instruction using opcode lengths from assembled bytes
        rows = []
        ofs = 0
        for line_no, lbl, op, is_cond, raw in parsed:
            addr = at + ofs
            b0 = code[ofs]
            if op in ("push", "pop", "rets", "neg", "mulu", "mul", "divu", "shl", "shr", "ashr"):
                ilen = 2
            elif op == "jmp":
                ilen = 2
            elif op in ("jb", "jnb", "bset", "bclr", "calls"):
                ilen = 4 if op != "bset" and op != "bclr" else 2
            else:
                # Use C166 opcode length table from the emulator library
                ilen = emu_cpu.library().oplen(b0)
            rows.append((addr, line_no, lbl, op, is_cond, raw))
            ofs += ilen
        assert ofs == len(code), f"{name}: offset mismatch {ofs} != {len(code)}"
        out[name] = rows
        for k, v in labels.items():
            if k.startswith("pub_"):
                syms[k] = v
    return out


def run_coverage(detail: bool = False) -> dict:
    emu_cpu.enable_coverage(reset=True)
    _, listing = build.program()
    imap = _instruction_map(listing)

    loader = unittest.TestLoader()
    suite = loader.loadTestsFromName(TEST_MOD)
    runner = unittest.TextTestRunner(verbosity=1, stream=sys.stderr)
    result = runner.run(suite)
    if not result.wasSuccessful():
        raise SystemExit(1)

    cov = emu_cpu.collect_coverage()
    base = emu_cpu.COV_BASE

    tot_i = hit_i = tot_b = full_b = part_b = 0
    print(f"\n{'Patch':20s} {'Instr':>11s} {'%':>6s}  {'Branches (both ways)':>22s} {'%':>6s}")
    print("-" * 72)
    gaps = []
    for name, _hooks, _at, _code, _labels in listing:
        rows = imap[name]
        pi = len(rows)
        hi = sum(1 for a, *_ in rows if cov[a - base] & 4)
        b_rows = [r for r in rows if r[4]]
        pb = len(b_rows)
        fb = 0
        for a, line_no, lbl, op, _is_cond, raw in b_rows:
            f = cov[a - base]
            taken, fall = bool(f & 8), bool(f & 16)
            if taken and fall:
                fb += 1
            else:
                if taken or fall:
                    part_b += 1
                state = "only-taken" if taken else ("only-fallthrough" if fall else "never-hit")
                gaps.append((name, line_no, lbl, state, raw))
        tot_i += pi
        hit_i += hi
        tot_b += pb
        full_b += fb
        ipct = 100.0 * hi / pi if pi else 100.0
        bpct = 100.0 * fb / pb if pb else 100.0
        print(f"{name:20s} {hi:5d}/{pi:<5d} {ipct:5.1f}%  {fb:8d}/{pb:<13d} {bpct:5.1f}%")

    print("-" * 72)
    ipct = 100.0 * hit_i / tot_i if tot_i else 100.0
    bpct = 100.0 * full_b / tot_b if tot_b else 100.0
    print(f"{'TOTAL':20s} {hit_i:5d}/{tot_i:<5d} {ipct:5.1f}%  {full_b:8d}/{tot_b:<13d} {bpct:5.1f}%")
    print(f"One-sided branches: {part_b}, never-hit branches: {len(gaps) - part_b}")
    if detail and gaps:
        print("\nBranches not yet covered both ways:")
        for name, line_no, lbl, state, raw in gaps:
            print(f"  {name}:{line_no} ({lbl}) [{state}]: {raw}")
    return {"instr_hit": hit_i, "instr_total": tot_i, "branch_full": full_b, "branch_total": tot_b, "gaps": gaps}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--detail", action="store_true", help="print every branch not yet covered both ways")
    args = ap.parse_args()
    run_coverage(detail=args.detail)


if __name__ == "__main__":
    main()
