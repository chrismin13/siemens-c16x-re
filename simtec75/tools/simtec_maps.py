"""Read Simtec 75 (O758301C) map descriptors from the program and render the calibration data.

Memory map: calibration file offset 0 = 0x70000, program file offset 0 = 0x90010.
Descriptors are far pointers (offset16, page16): 1D = (data, x axis), 2D = (data, x axis, y axis).
Code passes descriptors as 16-bit DPP2 addresses (DPP2 = 0x24 -> 0x90000).

    python3 -m tools.simtec_maps <kind> <desc hex> [...]
kinds: b2 (2D byte data, byte axes, FUN_0a36bc), w2 (2D word data, word x / byte y, FUN_0a3da2),
       wb1 (1D word data, byte axis, FUN_0a35ae), bw1 (1D byte data, word axis, FUN_0a3524),
       bb1 (1D byte data, byte axis, FUN_0a3fdc)
"""
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent / "sps"
PROG = (ROOT / "O758301C.BIN").read_bytes()
CAL = (ROOT / "SA58300A.dr").read_bytes()


def rd(phys: int, n: int) -> bytes:
    if 0x70000 <= phys < 0x70000 + len(CAL):
        o = phys - 0x70000
        return CAL[o:o + n]
    if 0x90010 <= phys < 0x90010 + len(PROG):
        o = phys - 0x90010
        return PROG[o:o + n]
    raise ValueError(f"address {phys:#x} outside image")


def far(off: int, page: int) -> int:
    return page * 0x4000 + (off & 0x3FFF)


def desc(v: int, n: int):
    w = struct.unpack("<%dH" % (2 * n), rd(0x90000 + (v & 0x3FFF), 4 * n))
    return [far(w[2 * i], w[2 * i + 1]) for i in range(n)]


def axis_b(a):
    n = rd(a, 1)[0]
    return list(rd(a + 1, n))


def axis_w(a):
    n = struct.unpack("<H", rd(a, 2))[0]
    return list(struct.unpack("<%dH" % n, rd(a + 2, 2 * n)))


def load(kind: str, v: int):
    if kind == "b2":
        d, x, y = desc(v, 3)
        xa, ya = axis_b(x), axis_b(y)
        data = [list(rd(d + i * len(ya), len(ya))) for i in range(len(xa))]
        return d, xa, ya, data
    if kind == "w2":
        d, x, y = desc(v, 3)
        xa, ya = axis_w(x), axis_b(y)
        data = [list(struct.unpack("<%dH" % len(ya), rd(d + 2 * i * len(ya), 2 * len(ya)))) for i in range(len(xa))]
        return d, xa, ya, data
    d, x = desc(v, 2)
    if kind == "wb1":
        xa = axis_b(x)
        return d, xa, None, list(struct.unpack("<%dH" % len(xa), rd(d, 2 * len(xa))))
    if kind == "bw1":
        xa = axis_w(x)
        return d, xa, None, list(rd(d, len(xa)))
    if kind == "bb1":
        xa = axis_b(x)
        return d, xa, None, list(rd(d, len(xa)))
    raise ValueError(kind)


def show(kind: str, v: int):
    d, xa, ya, data = load(kind, v)
    print(f"desc {v:#06x} -> data {d:#07x} (cal {d - 0x70000:#06x})  kind {kind}")
    if ya is None:
        print("  x:", xa)
        print("  v:", data)
        return
    print("  rows x \\ cols y:", ya)
    for xv, row in zip(xa, data):
        print(f"  {xv:6d}:", " ".join(f"{c:5d}" for c in row))


if __name__ == "__main__":
    kind = sys.argv[1]
    for a in sys.argv[2:]:
        show(kind, int(a, 16))
        print()
