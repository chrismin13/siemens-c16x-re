#!/usr/bin/env python3
"""Structural / mnemonic-skeleton matcher between Simtec 75 and Ford SIM29 decomp/*.c listings.

Normalizes every C166 disassembly instruction to (mnemonic, operand-shape) — masking out RAM/cal/code
addresses while keeping registers, small constants (0..31), shift counts, and bit indices — then
computes n-gram TF-IDF / Jaccard similarity plus length ratio to find homologous functions across
sibling Siemens VDO C166/C167 ECUs.

Usage:
    python3 compare/scripts/match_structural.py [--min-score 0.45] [--min-insns 8] [--out matches.tsv]
"""
from __future__ import annotations

import argparse
import collections
import glob
import math
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
S75_DECOMP = ROOT / "simtec75/re/decomp"
S29_DECOMP = ROOT / "sim29/re/decomp"

INSN_RE = re.compile(r"^[0-9a-f]{6}  (?:[A-Za-z0-9_]+: )?([a-zA-Z0-9_]+)(?:\s+(.*))?$")
HEADER_RE = re.compile(r"^// (\S+) @ ([0-9a-f]+)")


def norm_operand(op: str) -> str:
    op = op.strip()
    if not op:
        return ""
    u = op.upper()
    # Registers R0..R15, RL0..RH7, DPP0..3, MDL/MDH/PSW/ZEROS/ONES
    if re.fullmatch(r"R(?:[0-9]|1[0-5])|R[LH][0-7]|DPP[0-3]|MD[LH]|PSW|SP|CP|ZEROS|ONES", u):
        return u
    # Indirect register [R4], [R4+], [-R4], [R4+#0x12]
    m = re.fullmatch(r"\[(-?R(?:[0-9]|1[0-5])\+?)(?:\+#(0x[0-9a-f]+|\d+))?\]", op, re.I)
    if m:
        if m.group(2):
            v = int(m.group(2), 0)
            return f"[{m.group(1).upper()}+#{v if v <= 32 else 'BIG'}]"
        return f"[{m.group(1).upper()}]"
    # Immediate #0x... or #123
    m = re.fullmatch(r"#(0x[0-9a-f]+|\d+)", op, re.I)
    if m:
        v = int(m.group(1), 0)
        if v <= 32 or v in (0xFF, 0x100, 0x7FFF, 0x8000, 0xFFFF):
            return f"#{v}"
        return "#IMM"
    # Bit operand: addr.bit
    m = re.search(r"\.(\d+)$", op)
    if m:
        return f"MEM.{m.group(1)}"
    # Condition codes
    if op.startswith("cc_"):
        return op
    # Code/data/SFR labels
    if op.startswith(("0x", "DAT_", "FUN_", "LAB_", "v_", "c_", "m_", "lib_", "io_", "sys_", "tq_", "air_", "cam_", "ign_", "fuel_", "idle_", "obd_", "can_", "diag_", "drv_", "cru_", "lam_", "knk_", "misf_", "mon_", "nvm_", "cool_", "ac_", "evap_", "cat_", "crk_", "thr_", "sens_", "imm_")):
        return "SYM"
    if re.fullmatch(r"[0-9a-f]{4,6}", op, re.I):
        return "ADDR"
    return "X"


def load_decomp_dir(d: Path, min_insns: int = 6):
    funcs = {}
    for p in sorted(glob.glob(str(d / "*.c"))):
        name = Path(p).stem
        entry = name
        tokens = []
        in_dis = False
        with open(p, errors="replace") as f:
            first = f.readline()
            mh = HEADER_RE.match(first)
            if mh:
                name = mh.group(1)
            for line in f:
                if line.startswith("/* ---- disassembly"):
                    in_dis = True
                    continue
                if not in_dis:
                    continue
                if line.startswith("*/"):
                    break
                m = INSN_RE.match(line.rstrip("\n"))
                if not m:
                    continue
                mnem = m.group(1).upper()
                ops = m.group(2) or ""
                if mnem in ("CALLS", "CALLR", "CALLA"):
                    tokens.append(mnem)
                elif mnem.startswith("JMP"):
                    parts = [x.strip() for x in ops.split(",") if x.strip()]
                    cc = parts[0] if parts and parts[0].startswith("cc_") else ""
                    tokens.append(f"{mnem}:{cc}" if cc else mnem)
                else:
                    nops = ",".join(norm_operand(x) for x in ops.split(",")) if ops else ""
                    tokens.append(f"{mnem} {nops}".strip())
        if len(tokens) >= min_insns:
            funcs[entry] = (name, tokens)
    return funcs


def ngrams(tokens: list[str], n: int = 4) -> collections.Counter:
    if len(tokens) < n:
        return collections.Counter([tuple(tokens)])
    return collections.Counter(tuple(tokens[i : i + n]) for i in range(len(tokens) - n + 1))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--min-insns", type=int, default=8)
    ap.add_argument("--min-score", type=float, default=0.45)
    ap.add_argument("--ngram", type=int, default=4)
    ap.add_argument("--out", type=Path, default=None)
    args = ap.parse_args()

    s75 = load_decomp_dir(S75_DECOMP, args.min_insns)
    s29 = load_decomp_dir(S29_DECOMP, args.min_insns)
    print(f"Loaded S75: {len(s75)} funcs, SIM29: {len(s29)} funcs (min_insns={args.min_insns})")

    # Build IDF weights over combined corpus
    df = collections.Counter()
    s75_ng = {}
    for k, (_, toks) in s75.items():
        g = ngrams(toks, args.ngram)
        s75_ng[k] = g
        for ng in g:
            df[ng] += 1
    s29_ng = {}
    for k, (_, toks) in s29.items():
        g = ngrams(toks, args.ngram)
        s29_ng[k] = g
        for ng in g:
            df[ng] += 1

    N = len(s75) + len(s29)
    idf = {ng: math.log((N + 1) / (c + 1)) + 1.0 for ng, c in df.items()}

    # Precompute weighted vectors & norms for S75 + inverted index (skip ultra-common ngrams)
    max_df = max(25, int(N * 0.08))
    inv = collections.defaultdict(list)
    s75_norm = {}
    s75_vec = {}
    for k, g in s75_ng.items():
        vec = {ng: (1.0 + math.log(cnt)) * idf[ng] for ng, cnt in g.items()}
        norm = math.sqrt(sum(v * v for v in vec.values())) or 1.0
        s75_vec[k] = vec
        s75_norm[k] = norm
        for ng, w in vec.items():
            if df[ng] <= max_df:
                inv[ng].append((k, w))

    rows = []
    for k29, (n29, t29) in sorted(s29.items()):
        g29 = s29_ng[k29]
        vec29 = {ng: (1.0 + math.log(cnt)) * idf[ng] for ng, cnt in g29.items()}
        norm29 = math.sqrt(sum(v * v for v in vec29.values())) or 1.0
        dots = collections.defaultdict(float)
        for ng, w29 in vec29.items():
            if df[ng] <= max_df:
                for k75, w75 in inv.get(ng, ()):
                    dots[k75] += w29 * w75
        best_score = 0.0
        best_k75 = None
        for k75, dot in dots.items():
            len_ratio = min(len(t29), len(s75[k75][1])) / max(len(t29), len(s75[k75][1]))
            if len_ratio < 0.5:
                continue
            cos = dot / (norm29 * s75_norm[k75])
            score = cos * (0.7 + 0.3 * len_ratio)
            if score > best_score:
                best_score = score
                best_k75 = k75
        if best_k75 and best_score >= args.min_score:
            n75, t75 = s75[best_k75]
            rows.append((best_score, k29, len(t29), best_k75, len(t75), n75))

    rows.sort(reverse=True)
    print(f"Found {len(rows)} structural matches >= {args.min_score:.2f} (exact >=0.80: {sum(1 for r in rows if r[0]>=0.80)}, strong >=0.65: {sum(1 for r in rows if r[0]>=0.65)})")
    if args.out:
        with open(args.out, "w") as f:
            f.write("score\tsim29_addr\tsim29_insns\ts75_addr\ts75_insns\ts75_name\n")
            for sc, k29, l29, k75, l75, n75 in rows:
                f.write(f"{sc:.4f}\t{k29}\t{l29}\t{k75}\t{l75}\t{n75}\n")
        print(f"Wrote {args.out}")
    else:
        for sc, k29, l29, k75, l75, n75 in rows[:60]:
            print(f"  {sc:.3f}  SIM29 {k29} ({l29:3d})  <->  S75 {k75} ({l75:3d})  {n75}")


if __name__ == "__main__":
    main()
