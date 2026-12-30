#!/usr/bin/env python3
"""Collect every calibration access in the Ford SIM29 (7M51BBC) disassembly (sim29/re/decomp/*.c).

Addressing:
  - DPP0 = 0x3C -> 16-bit 0x0000..0x3FFF = cal 0xF0000..0xF3FFF
  - DPP1 = 0x24 -> 16-bit 0x4000..0x7FFF = prog page 0 0x90000..0x93FFF (map descriptors)
  - DPP2 = 0x3F -> 16-bit 0x8000..0xBFFF = cal page 3 / VID overlay 0xFC000..0xFFFFF
  - EXTP #page, #n -> next n instructions use page*0x4000 + (addr & 0x3FFF), pages 0x3C..0x3F.
"""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

RE = Path(__file__).resolve().parents[1] / "re"
DEC = RE / "decomp"

DESC_FUNCS = {
    "0979ca": ("map1d", "u8", "u8", None),
    "098116": ("map1d", "u8", "u16", None),
    "09808a": ("map1d", "u16", "u8", None),
    "097dbc": ("map1d", "u16", "u16", None),
    "0978a6": ("map2d", "u8", "u8", "u8"),
    "097a54": ("map2d", "u8", "u8", "u16"),
    "097f66": ("map2d", "u8", "u16", "u8"),
    "0981a0": ("map2d", "u8", "u16", "u16"),
    "097e3e": ("map2d", "u16", "u8", "u8"),
    "097b7c": ("map2d", "u16", "u8", "u16"),
    "097c9a": ("map2d", "u16", "u16", "u8"),
    "09778e": ("map2d", "u16", "u16", "u16"),
    "09836c": ("step1d", "u8", "u8", None),
    "0982c8": ("step1d", "u16", "u16", None),
    "0982fc": ("step1d", "u8", "u16", None),
    "098332": ("step1d", "u16", "u8", None),
    "0983a4": ("step2d", "u8", "u8", "u8"),
    "098410": ("step2d", "u16", "u8", "u8"),
}
AXIS_FUNCS = {
    "0973ea": ("A", "u8"),
    "09738c": ("B", "u8"),
    "09749e": ("A", "u16"),
    "097440": ("B", "u16"),
    "097756": ("A", "u8"),
    "0976e2": ("B", "u8"),
}
SPLIT_FUNCS = {
    "0975ec": (1, "u8"),
    "0975b4": (1, "u16"),
    "097624": (2, "u8"),
    "0974f2": (2, "u16"),
    "097722": (1, "u8"),
    "097748": (1, "u16"),
    "09772e": (2, "u8"),
}
LIBNAME = {
    "0979ca": "lib_map1d_u8_x8",
    "098116": "lib_map1d_u8_x16",
    "09808a": "lib_map1d_u16_x8",
    "097dbc": "lib_map1d_u16_x16",
    "0978a6": "lib_map2d_u8_x8y8",
    "097a54": "lib_map2d_u8_x8y16",
    "097f66": "lib_map2d_u8_x16y8",
    "0981a0": "lib_map2d_u8_x16y16",
    "097e3e": "lib_map2d_u16_x8y8",
    "097b7c": "lib_map2d_u16_x8y16",
    "097c9a": "lib_map2d_u16_x16y8",
    "09778e": "lib_map2d_u16_x16y16",
    "09836c": "lib_step1d_u8_x8",
    "0982c8": "lib_step1d_u16_x16",
    "0982fc": "lib_step1d_u8_x16",
    "098332": "lib_step1d_u16_x8",
    "0983a4": "lib_step2d_u8_x8y8",
    "098410": "lib_step2d_u16_x8y8",
    "0973ea": "lib_axis_set_a_u8",
    "09738c": "lib_axis_set_b_u8",
    "09749e": "lib_axis_set_a_u16",
    "097440": "lib_axis_set_b_u16",
    "097756": "lib_axis_idx_a_u8",
    "0976e2": "lib_axis_idx_b_u8",
    "0975ec": "lib_split1d_u8",
    "0975b4": "lib_split1d_u16",
    "097624": "lib_split2d_u8",
    "0974f2": "lib_split2d_u16",
    "097722": "lib_split1d_step_u8",
    "097748": "lib_split1d_step_u16",
    "09772e": "lib_split2d_step_u8",
}

LINE = re.compile(r"^([0-9a-f]{6})  (\w+: )?(\S+)\s*(.*)$")
NAME = re.compile(r"^// (\S+) @ ([0-9a-f]{6})")
IMM = re.compile(r"^#0x([0-9a-f]+)$|^#(\d+)$")
MEM = re.compile(r"^0x([0-9a-f]+)$")
IDX = re.compile(r"^\[r(\d+)\+#0x([0-9a-f]+)\]$")


def imm(op: str):
    m = IMM.match(op.strip())
    if not m:
        return None
    return int(m.group(1), 16) if m.group(1) else int(m.group(2))


def far(off: int, page: int) -> int:
    return page * 0x4000 + (off & 0x3FFF)


def parse(path: Path):
    txt = path.read_text(errors="replace").splitlines()
    name = entry = None
    ins = []
    in_dis = False
    for ln in txt:
        m = NAME.match(ln)
        if m and name is None:
            name, entry = m.group(1), m.group(2)
        if ln.startswith("/* ---- disassembly"):
            in_dis = True
            continue
        if not in_dis:
            continue
        m = LINE.match(ln)
        if m:
            ops = [o.strip() for o in m.group(4).split(",")] if m.group(4) else []
            ins.append((m.group(1), m.group(3), ops, bool(m.group(2))))
    return name, entry, ins


def width_of(mn: str) -> int:
    return 1 if (mn.endswith("b") or mn in ("movbz", "movbs") or mn.startswith("movb")) and mn not in ("sub", "jb", "jnb") else 2


def collect():
    out = {"maps": [], "split": [], "scalars": [], "unres": [], "imm_desc": []}
    for p in sorted(DEC.glob("*.c")):
        name, entry, ins = parse(p)
        regs = {}
        axes = {}
        extp = None
        for at, mn, ops, lab in ins:
            if lab:
                regs = {}
            page = None
            if extp:
                page, rem = extp
                extp = (page, rem - 1) if rem > 1 else None
            if mn in ("extp", "extpr") and len(ops) == 2:
                pg = ops[0]
                n = imm(ops[1]) or 1
                try:
                    pgv = int(pg, 16) if pg.startswith("0x") else (imm(pg) if pg.startswith("#") else None)
                except ValueError:
                    pgv = None
                extp = (pgv, n) if pgv is not None else ("reg", n)
                continue
            for k, op in enumerate(ops):
                m = MEM.match(op)
                if m and "." not in op:
                    a = int(m.group(1), 16)
                    if page is not None and page != "reg":
                        phys = far(a, page)
                    elif page is None and a < 0x4000:
                        phys = 0xF0000 + a
                    elif page is None and 0x8000 <= a < 0xC000:
                        phys = 0xFC000 + (a & 0x3FFF)
                    else:
                        phys = None
                    if phys is not None and 0xF0000 <= phys < 0x100000:
                        rw = "W" if (k == 0 and mn.startswith("mov") and len(ops) == 2) else "R"
                        out["scalars"].append(
                            dict(phys=phys, width=width_of(mn), mode="direct", rw=rw, caller=entry,
                                 cname=name, at=at, ins=f"{mn} {','.join(ops)}", extp=page)
                        )
                m = IDX.match(op)
                if m:
                    a = int(m.group(2), 16)
                    phys = None
                    if page not in (None, "reg"):
                        phys = far(a, page)
                    elif page is None and a < 0x4000:
                        phys = 0xF0000 + a
                    if phys is not None and 0xF0000 <= phys < 0x100000:
                        out["scalars"].append(
                            dict(phys=phys, width=width_of(mn), mode="indexed", rw="R", caller=entry,
                                 cname=name, at=at, ins=f"{mn} {','.join(ops)}", extp=page)
                        )
            if mn == "calls" and ops:
                tgt = ops[0].replace("0x", "")[-6:].zfill(6)
                if tgt in DESC_FUNCS:
                    v = regs.get("r12")
                    if v and v[0] is not None and 0x4000 <= v[0] < 0x8000:
                        out["maps"].append(
                            dict(desc=0x90000 + (v[0] & 0x3FFF), func=tgt, caller=entry, cname=name, at=at,
                                 x=regs.get("r13", (None, None))[1], y=regs.get("r14", (None, None))[1])
                        )
                    else:
                        out["unres"].append(dict(func=tgt, caller=entry, cname=name, at=at, r12=v[1] if v else None))
                elif tgt in AXIS_FUNCS or tgt in SPLIT_FUNCS:
                    o, pg = regs.get("r12"), regs.get("r13")
                    if o and pg and o[0] is not None and pg[0] is not None:
                        phys = far(o[0], pg[0])
                        if tgt in AXIS_FUNCS:
                            which, w = AXIS_FUNCS[tgt]
                            axes[which] = (phys, w)
                            out["split"].append(
                                dict(kind="axis", phys=phys, w=w, which=which, func=tgt, caller=entry,
                                     cname=name, at=at, x=regs.get("r14", (None, None))[1])
                            )
                        else:
                            dims, w = SPLIT_FUNCS[tgt]
                            out["split"].append(
                                dict(kind="data", phys=phys, w=w, dims=dims, func=tgt, caller=entry,
                                     cname=name, at=at, A=axes.get("A"), B=axes.get("B") if dims == 2 else None)
                            )
                    else:
                        out["unres"].append(
                            dict(func=tgt, caller=entry, cname=name, at=at,
                                 r12=o[1] if o else None, r13=pg[1] if pg else None)
                        )
                regs = {}
                continue
            if mn in ("rets", "ret", "reti") or (mn.startswith("jmp") and "cc_UC" in ",".join(ops)):
                regs = {}
            if mn in ("mov", "movbz", "movb", "movbs") and len(ops) == 2:
                dst, src = ops
                d = dst.lower()
                if d.startswith("rl") or d.startswith("rh"):
                    d = "r" + d[2:]
                if re.match(r"^r\d+$", d):
                    v = imm(src)
                    regs[d] = (v, src)
                    if v is not None and 0x4000 <= v < 0x8000:
                        out["imm_desc"].append(dict(v=v, reg=d, caller=entry, at=at))
            elif ops and re.match(r"^r\d+$", ops[0].lower()):
                regs.pop(ops[0].lower(), None)
    return out


if __name__ == "__main__":
    out = collect()
    if len(sys.argv) > 2 and sys.argv[1] == "-o":
        json.dump(out, open(sys.argv[2], "w"), indent=0)
    else:
        print(json.dumps({k: len(v) for k, v in out.items()}, indent=2))
