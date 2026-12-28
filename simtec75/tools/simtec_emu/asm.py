"""Just enough C166 assembler for the program patches in ecu/simtec75/program. Every result is checked against Ghidra's disassembler (test_emu.py)."""
import re

CC = dict(UC=0, NET=1, Z=2, EQ=2, NZ=3, NE=3, V=4, NV=5, N=6, NN=7, C=8, ULT=8, NC=9, UGE=9, SGT=10, SLE=11, SLT=12, SGE=13, UGT=14, ULE=15)
ALU = {"add": 0x0, "sub": 0x2, "cmp": 0x4, "xor": 0x5, "and": 0x6, "or": 0x7}
BYTES = [f"{h}{n}" for n in range(8) for h in ("rl", "rh")]          # rl0 rh0 rl1 ... in register-number order


def _word(v):
    return bytes((v & 0xFF, v >> 8 & 0xFF))


def assemble(text: str, base: int, names: dict | None = None):
    """Machine code and labels for the source text placed at base. `name` stands for a value from names or a label.

    mov rN,rM | rN,#v | rN,[addr] | [addr],rN | push rN | pop rN (both on the user stack [r0]) | movb rlN,[addr] | movbz rN,[addr] | movbz rN,rlM
    mov rN,[rM] | [rM],rN | movb rlN,[rM] | [rM],rlN | rlN,#v | rlN,rlM | [addr],rlN | mov/movb [addr],zeros
    add/sub/cmp/and/or/xor rN,rM | rN,#v | rN,[addr] | cmpb rlN,#v | shl/shr/ashr rN,#n | neg rN | mulu/mul rN,rM | divu rN
    jmp cc,label | jb/jnb addr.bit,label | bset/bclr addr.bit | calls addr | rets
    """
    names, labels, lines = dict(names or {}), {}, []
    for raw in text.splitlines():
        s = raw.split(";")[0].strip().lower()
        m = re.match(r"(\w+):\s*(.*)", s)
        if m:
            lines.append(("label", m[1]))
            s = m[2]
        if s:
            op, _, rest = s.partition(" ")
            lines.append((op, [a.strip() for a in rest.split(",")] if rest else []))
    low = {k.lower(): v for k, v in names.items()}

    final = False

    def value(t):
        t = t.strip("[]#")
        if t in low:
            return low[t]
        if t in labels:
            return labels[t]
        if not final and re.fullmatch(r"[a-z_]\w*", t):
            return 0               # a label further down
        return int(t, 16) if t.startswith("0x") else int(t)

    reg = lambda t: int(t[1:]) if re.fullmatch(r"r\d+", t) else None

    def quad(t):
        v = value(t)
        if not 0xFD00 <= v < 0xFE00 or v & 1:
            raise ValueError(f"not bit-addressable: {t}")
        return (v - 0xFD00) // 2

    def one(op, a, pc, final):
        if op == "push":
            return bytes((0x88, reg(a[0]) << 4))
        if op == "pop":
            return bytes((0x98, reg(a[0]) << 4))
        if op == "rets":
            return b"\xDB\x00"
        if op == "calls":
            v = value(a[0])
            return bytes((0xDA, v >> 16)) + _word(v)
        if op == "neg":
            return bytes((0x81, reg(a[0]) << 4))
        if op in ("mulu", "mul"):
            return bytes((0x1B if op == "mulu" else 0x0B, reg(a[0]) << 4 | reg(a[1])))
        if op == "divu":
            return bytes((0x5B, reg(a[0]) << 4 | reg(a[0])))
        if op in ("bset", "bclr"):
            adr, bit = a[0].split(".")
            return bytes((int(bit) << 4 | (0xF if op == "bset" else 0xE), quad(adr)))
        if op in ("shl", "shr", "ashr"):
            return bytes(({"shl": 0x5C, "shr": 0x7C, "ashr": 0xBC}[op], value(a[1]) << 4 | reg(a[0])))
        if op in ("jmp", "jb", "jnb"):
            n = 2 if op == "jmp" else 4
            d = (value(a[1]) - pc - n) // 2 if final else 0
            if not -128 <= d < 128:
                raise ValueError(f"jump too far: {op} {a}")
            if op == "jmp":
                return bytes((CC[a[0].upper()] << 4 | 0xD, d & 0xFF))
            adr, bit = a[0].split(".")
            return bytes((0x8A if op == "jb" else 0x9A, quad(adr), d & 0xFF, int(bit) << 4))
        if op in ("mov", "movb") and a[1] == "zeros":
            return bytes((0xF6 if op == "mov" else 0xF7, 0x8E)) + _word(value(a[0]))
        if op in ("mov", "movb") and (m := [reg(t.strip("[]")) if t.startswith("[") else None for t in a]) != [None, None]:
            store = m[0] is not None                     # indirect
            n = a[1] if store else a[0]
            n = reg(n) if op == "mov" else BYTES.index(n)
            return bytes(({"mov": 0xB8, "movb": 0xB9}[op] - (0 if store else 0x10), n << 4 | m[0 if store else 1]))
        if op == "movb" and a[0].startswith("["):
            return bytes((0xF7, 0xF0 | BYTES.index(a[1]))) + _word(value(a[0]))
        if op == "movb" and a[1].startswith("#"):
            return bytes((0xE7, 0xF0 | BYTES.index(a[0]), value(a[1]) & 0xFF, 0))
        if op == "movb" and a[1] in BYTES:
            return bytes((0xF1, BYTES.index(a[0]) << 4 | BYTES.index(a[1])))
        if op == "movb" and a[0] in BYTES:
            return bytes((0xF3, 0xF0 | BYTES.index(a[0]))) + _word(value(a[1]))
        if op == "movbz":
            return bytes((0xC0, BYTES.index(a[1]) << 4 | reg(a[0]))) if a[1] in BYTES else bytes((0xC2, 0xF0 | reg(a[0]))) + _word(value(a[1]))
        if op == "cmpb":
            return bytes((0x47, 0xF0 | BYTES.index(a[0]), value(a[1]) & 0xFF, 0))
        if op == "mov":
            if a[0].startswith("["):
                return bytes((0xF6, 0xF0 | reg(a[1]))) + _word(value(a[0]))
            if a[1].startswith("["):
                return bytes((0xF2, 0xF0 | reg(a[0]))) + _word(value(a[1]))
            return bytes((0xE6, 0xF0 | reg(a[0]))) + _word(value(a[1])) if a[1].startswith("#") else bytes((0xF0, reg(a[0]) << 4 | reg(a[1])))
        if op in ALU:
            h = ALU[op] << 4
            if a[1].startswith("["):
                return bytes((h | 2, 0xF0 | reg(a[0]))) + _word(value(a[1]))
            if a[1].startswith("#"):
                return bytes((h | 6, 0xF0 | reg(a[0]))) + _word(value(a[1]))
            return bytes((h, reg(a[0]) << 4 | reg(a[1])))
        raise ValueError(f"unknown instruction: {op} {a}")

    for final in (False, True):
        out = b""
        for op, a in lines:
            if op == "label":
                labels[a] = base + len(out)
            else:
                out += one(op, a, base + len(out), final)
    return out, labels
