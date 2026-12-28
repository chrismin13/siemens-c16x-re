#!/usr/bin/env python3
"""Collect every calibration access in the O758301C disassembly (decomp/*.c).

Output: JSON (stdout or -o file) with
  maps:    descriptor uses {desc, func(lib), caller, at, args}
  split:   split-axis/data uses {kind, phys, func, caller, at, axes}
  scalars: direct/indexed cal reads {phys, width, mode, caller, at, ins}
  unres:   lib map calls whose descriptor / far pointer could not be resolved statically

Addressing (see notes/01_lib.md): a 16-bit data address 0x0000-0x3FFF goes through DPP0 = 0x1C (cal 0x70000);
EXTP #page,#n makes the next n instructions use page*0x4000 + (addr & 0x3FFF).
"""
import json
import re
import sys
from pathlib import Path

RE = Path(__file__).resolve().parent.parent
DEC = RE / "decomp"

DESC_FUNCS = {
    "0a349a": ("map1d", "u8", "u8", None), "0a3524": ("map1d", "u8", "u16", None),
    "0a35ae": ("map1d", "u16", "u8", None), "0a363a": ("map1d", "u16", "u16", None),
    "0a36bc": ("map2d", "u8", "u8", "u8"), "0a37e4": ("map2d", "u8", "u8", "u16"),
    "0a390e": ("map2d", "u8", "u16", "u8"), "0a3a34": ("map2d", "u8", "u16", "u16"),
    "0a3b5c": ("map2d", "u16", "u8", "u8"), "0a3c84": ("map2d", "u16", "u8", "u16"),
    "0a3da2": ("map2d", "u16", "u16", "u8"), "0a3ec4": ("map2d", "u16", "u16", "u16"),
    "0a3fdc": ("step1d", "u8", "u8", None), "0a4014": ("step1d", "u8", "u16", None),
    "0a404a": ("step1d", "u16", "u8", None), "0a4084": ("step2d", "u8", "u8", "u8"),
    "0a40f0": ("step2d", "u8", "u8", "u16"), "0a415c": ("step2d", "u16", "u8", "u8"),
    "0a41cc": ("step2d", "u16", "u16", "u16"),
}
AXIS_FUNCS = {  # name, which axis, axis width, interpolating
    "0a3002": ("A", "u8"), "0a3058": ("B", "u8"), "0a30b6": ("A", "u16"), "0a310a": ("B", "u16"),
    "0a33a8": ("A", "u8"), "0a3420": ("A", "u16"), "0a33e0": ("B", "u8"), "0a3458": ("B", "u16"),
}
SPLIT_FUNCS = {  # dims, data width
    "0a3168": (1, "u8"), "0a31a0": (1, "u16"), "0a31d8": (2, "u8"), "0a3296": (2, "u16"),
    "0a3358": (1, "u8"), "0a3364": (1, "u16"), "0a3372": (2, "u8"), "0a338c": (2, "u16"),
}
LIBNAME = {
    "0a349a": "lib_map1d_u8_x8", "0a3524": "lib_map1d_u8_x16", "0a35ae": "lib_map1d_u16_x8",
    "0a363a": "lib_map1d_u16_x16", "0a36bc": "lib_map2d_u8_x8y8", "0a37e4": "lib_map2d_u8_x8y16",
    "0a390e": "lib_map2d_u8_x16y8", "0a3a34": "lib_map2d_u8_x16y16", "0a3b5c": "lib_map2d_u16_x8y8",
    "0a3c84": "lib_map2d_u16_x8y16", "0a3da2": "lib_map2d_u16_x16y8", "0a3ec4": "lib_map2d_u16_x16y16",
    "0a3fdc": "lib_step1d_u8_x8", "0a4014": "lib_step1d_u8_x16", "0a404a": "lib_step1d_u16_x8",
    "0a4084": "lib_step2d_u8_x8y8", "0a40f0": "lib_step2d_u8_x8y16", "0a415c": "lib_step2d_u16_x8y8",
    "0a41cc": "lib_step2d_u16_x16y16", "0a3002": "lib_axis_set_a_u8", "0a3058": "lib_axis_set_b_u8",
    "0a30b6": "lib_axis_set_a_u16", "0a310a": "lib_axis_set_b_u16", "0a33a8": "lib_axis_idx_a_u8",
    "0a3420": "lib_axis_idx_a_u16", "0a33e0": "lib_axis_idx_b_u8", "0a3458": "lib_axis_idx_b_u16",
    "0a3168": "lib_split1d_u8", "0a31a0": "lib_split1d_u16", "0a31d8": "lib_split2d_u8",
    "0a3296": "lib_split2d_u16", "0a3358": "lib_split1d_step_u8", "0a3364": "lib_split1d_step_u16",
    "0a3372": "lib_split2d_step_u8", "0a338c": "lib_split2d_step_u16",
}

LINE = re.compile(r"^([0-9a-f]{6})  (\w+: )?(\S+)\s*(.*)$")
NAME = re.compile(r"^// (\S+) @ ([0-9a-f]{6})")
IMM = re.compile(r"^#0x([0-9a-f]+)$|^#(\d+)$")
MEM = re.compile(r"^0x([0-9a-f]+)$")
IDX = re.compile(r"^\[r(\d+)\+#0x([0-9a-f]+)\]$")


def imm(op):
    m = IMM.match(op.strip())
    if not m:
        return None
    return int(m.group(1), 16) if m.group(1) else int(m.group(2))


def far(off, page):
    return page * 0x4000 + (off & 0x3FFF)


def parse(path):
    txt = path.read_text(errors="replace").splitlines()
    name = entry = None
    ins = []
    for ln in txt:
        m = NAME.match(ln)
        if m and name is None:
            name, entry = m.group(1), m.group(2)
        m = LINE.match(ln)
        if m:
            ops = [o.strip() for o in m.group(4).split(",")] if m.group(4) else []
            ins.append((m.group(1), m.group(3), ops, bool(m.group(2))))
    return name, entry, ins


def width_of(mn):
    return 1 if (mn.endswith("b") or mn in ("movbz", "movbs") or mn.startswith("movb")) and mn not in ("sub", "jb", "jnb") else 2


def main():
    out = {"maps": [], "split": [], "scalars": [], "unres": [], "imm_desc": []}
    for p in sorted(DEC.glob("*.c")):
        name, entry, ins = parse(p)
        regs = {}  # reg -> (value or None, addr)
        axes = {}  # 'A'/'B' -> (phys, w)
        extp = None  # (page, remaining)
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
            # memory operands
            for k, op in enumerate(ops):
                m = MEM.match(op)
                if m and "." not in op:
                    a = int(m.group(1), 16)
                    if page is not None and page != "reg":
                        phys = far(a, page)
                    elif page is None and a < 0x4000:
                        phys = 0x70000 + a
                    else:
                        phys = None
                    if phys is not None and 0x70000 <= phys < 0x80000:
                        rw = "W" if (k == 0 and mn.startswith("mov") and len(ops) == 2) else "R"
                        out["scalars"].append(dict(phys=phys, width=width_of(mn), mode="direct", rw=rw, caller=entry,
                                                   cname=name, at=at, ins=f"{mn} {','.join(ops)}",
                                                   extp=page if page is not None else None))
                m = IDX.match(op)
                if m:
                    a = int(m.group(2), 16)
                    phys = None
                    if page not in (None, "reg"):
                        phys = far(a, page)
                    elif page is None and a < 0x4000:
                        phys = 0x70000 + a
                    if phys is not None and 0x70000 <= phys < 0x80000:
                        out["scalars"].append(dict(phys=phys, width=width_of(mn), mode="indexed", rw="R", caller=entry,
                                                   cname=name, at=at, ins=f"{mn} {','.join(ops)}", extp=page))
            # immediate descriptors appearing anywhere (for unresolved / table use)
            if mn.startswith("mov") and len(ops) == 2 and ops[0] in ("r12", "r13", "r14", "r15") or mn == "mov":
                pass
            if mn == "calls" and ops:
                tgt = ops[0].replace("0x", "")[-6:].zfill(6)
                if tgt in DESC_FUNCS:
                    v = regs.get("r12")
                    if v and v[0] is not None and 0x8000 <= v[0] < 0xC000:
                        out["maps"].append(dict(desc=0x90000 + (v[0] & 0x3FFF), func=tgt, caller=entry, cname=name, at=at,
                                                x=regs.get("r13", (None, None))[1], y=regs.get("r14", (None, None))[1]))
                    else:
                        out["unres"].append(dict(func=tgt, caller=entry, cname=name, at=at, r12=v[1] if v else None))
                elif tgt in AXIS_FUNCS or tgt in SPLIT_FUNCS:
                    o, pg = regs.get("r12"), regs.get("r13")
                    if o and pg and o[0] is not None and pg[0] is not None:
                        phys = far(o[0], pg[0])
                        if tgt in AXIS_FUNCS:
                            which, w = AXIS_FUNCS[tgt]
                            axes[which] = (phys, w)
                            out["split"].append(dict(kind="axis", phys=phys, w=w, which=which, func=tgt, caller=entry,
                                                     cname=name, at=at, x=regs.get("r14", (None, None))[1]))
                        else:
                            dims, w = SPLIT_FUNCS[tgt]
                            out["split"].append(dict(kind="data", phys=phys, w=w, dims=dims, func=tgt, caller=entry,
                                                     cname=name, at=at, A=axes.get("A"), B=axes.get("B") if dims == 2 else None))
                    else:
                        out["unres"].append(dict(func=tgt, caller=entry, cname=name, at=at,
                                                 r12=o[1] if o else None, r13=pg[1] if pg else None))
                regs = {}
                continue
            if mn in ("rets", "ret", "reti") or mn.startswith("jmp"):
                if mn.startswith("jmp") and "cc_UC" not in ",".join(ops):
                    pass
                else:
                    regs = {}
            if mn in ("mov", "movbz", "movb", "movbs") and len(ops) == 2:
                dst, src = ops
                d = dst.lower()
                if d.startswith("rl") or d.startswith("rh"):
                    d = "r" + d[2:]
                if re.match(r"^r\d+$", d):
                    v = imm(src)
                    regs[d] = (v, src)
                    if v is not None and 0x8000 <= v < 0xC000:
                        out["imm_desc"].append(dict(v=v, reg=d, caller=entry, at=at))
            elif ops and re.match(r"^r\d+$", ops[0].lower()):
                regs.pop(ops[0].lower(), None)
    json.dump(out, open(sys.argv[2], "w") if len(sys.argv) > 2 and sys.argv[1] == "-o" else sys.stdout, indent=0)


if __name__ == "__main__":
    main()
