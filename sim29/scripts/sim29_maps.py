#!/usr/bin/env python3
"""Read Ford SIM29 (7M51BBC.bin) map descriptors and split maps and render calibration data.

Memory map: 512 KB image mapped at CPU 0x80000..0xFFFFF:
  - Program:     0x90000..0xEFFFF (file offset 0x10000..0x6FFFF)
  - Calibration: 0xF0000..0xFFFFF (file offset 0x70000..0x7FFFF)
  - DPP0 = 0x3C -> 0xF0000..0xF3FFF (cal page 0)
  - DPP1 = 0x24 -> 0x90000..0x93FFF (prog page 0: map descriptors passed as 0x4xxx..0x7xxx)

Usage:
    python3 sim29/scripts/sim29_maps.py [--bin sim29/dumps/7M51BBC.bin] <kind> <desc_or_addr> [...]
    kinds:
      b2   2D u8 data, u8 axes (descriptor: data, x, y)
      w2   2D u16 data, u16 x / u8 y (descriptor: data, x, y)
      w2bb 2D u16 data, u8 x / u8 y (descriptor: data, x, y)
      wb1  1D u16 data, u8 axis (descriptor: data, x)
      ww1  1D u16 data, u16 axis (descriptor: data, x)
      bw1  1D u8 data, u16 axis (descriptor: data, x)
      bb1  1D u8 data, u8 axis (descriptor: data, x)
      axis_b  u8 axis at physical addr (0xFxxxx)
      axis_w  u16 axis at physical addr (0xFxxxx)
      split_b2 <data_phys> <x_phys> <y_phys>
      split_w2 <data_phys> <x_phys> <y_phys>
"""
from __future__ import annotations

import argparse
import struct
from pathlib import Path

BASE = 0x80000
DEFAULT_BIN = Path(__file__).resolve().parent.parent / "dumps/7M51BBC.bin"


class Sim29Image:
    def __init__(self, path: Path = DEFAULT_BIN):
        self.path = path
        self.buf = path.read_bytes()

    def rd(self, phys: int, n: int) -> bytes:
        off = phys - BASE
        if off < 0 or off + n > len(self.buf):
            raise ValueError(f"address {phys:#x} outside image")
        return self.buf[off : off + n]

    @staticmethod
    def far(off: int, page: int) -> int:
        return page * 0x4000 + (off & 0x3FFF)

    def desc(self, v: int, n: int) -> list[int]:
        # Accept either DPP1 16-bit (0x4xxx..0x7xxx) or physical (0x90000..0x93FFF)
        phys = v if v >= 0x90000 else (0x90000 + (v & 0x3FFF))
        w = struct.unpack(f"<{2 * n}H", self.rd(phys, 4 * n))
        return [self.far(w[2 * i], w[2 * i + 1]) for i in range(n)]

    def axis_b(self, a: int) -> list[int]:
        n = self.rd(a, 1)[0]
        return list(self.rd(a + 1, n))

    def axis_w(self, a: int) -> list[int]:
        n = struct.unpack("<H", self.rd(a, 2))[0]
        return list(struct.unpack(f"<{n}H", self.rd(a + 2, 2 * n)))

    def load(self, kind: str, v: int):
        if kind == "b2":
            d, x, y = self.desc(v, 3)
            xa, ya = self.axis_b(x), self.axis_b(y)
            data = [list(self.rd(d + i * len(ya), len(ya))) for i in range(len(xa))]
            return d, xa, ya, data
        if kind == "w2":
            d, x, y = self.desc(v, 3)
            xa, ya = self.axis_w(x), self.axis_b(y)
            data = [
                list(struct.unpack(f"<{len(ya)}H", self.rd(d + 2 * i * len(ya), 2 * len(ya))))
                for i in range(len(xa))
            ]
            return d, xa, ya, data
        if kind == "w2bb":
            d, x, y = self.desc(v, 3)
            xa, ya = self.axis_b(x), self.axis_b(y)
            data = [
                list(struct.unpack(f"<{len(ya)}H", self.rd(d + 2 * i * len(ya), 2 * len(ya))))
                for i in range(len(xa))
            ]
            return d, xa, ya, data
        d, x = self.desc(v, 2)
        if kind == "wb1":
            xa = self.axis_b(x)
            return d, xa, None, list(struct.unpack(f"<{len(xa)}H", self.rd(d, 2 * len(xa))))
        if kind == "ww1":
            xa = self.axis_w(x)
            return d, xa, None, list(struct.unpack(f"<{len(xa)}H", self.rd(d, 2 * len(xa))))
        if kind == "bw1":
            xa = self.axis_w(x)
            return d, xa, None, list(self.rd(d, len(xa)))
        if kind == "bb1":
            xa = self.axis_b(x)
            return d, xa, None, list(self.rd(d, len(xa)))
        raise ValueError(f"unknown kind {kind}")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--bin", type=Path, default=DEFAULT_BIN)
    ap.add_argument("kind")
    ap.add_argument("addrs", nargs="+")
    args = ap.parse_args()
    img = Sim29Image(args.bin)

    if args.kind == "axis_b":
        for a in args.addrs:
            p = int(a, 16)
            print(f"axis_b {p:#07x}:", img.axis_b(p))
        return
    if args.kind == "axis_w":
        for a in args.addrs:
            p = int(a, 16)
            print(f"axis_w {p:#07x}:", img.axis_w(p))
        return
    if args.kind in ("split_b2", "split_w2"):
        d, x, y = [int(a, 16) for a in args.addrs[:3]]
        xa = img.axis_b(x) if args.kind == "split_b2" else img.axis_w(x)
        ya = img.axis_b(y)
        print(f"{args.kind} data={d:#07x} x={x:#07x}({len(xa)}) y={y:#07x}({len(ya)})")
        print("  cols y:", ya)
        for i, xv in enumerate(xa):
            if args.kind == "split_b2":
                row = list(img.rd(d + i * len(ya), len(ya)))
            else:
                row = list(struct.unpack(f"<{len(ya)}H", img.rd(d + 2 * i * len(ya), 2 * len(ya))))
            print(f"  {xv:6d}:", " ".join(f"{c:5d}" for c in row))
        return

    for a in args.addrs:
        v = int(a, 16)
        d, xa, ya, data = img.load(args.kind, v)
        phys_desc = v if v >= 0x90000 else (0x90000 + (v & 0x3FFF))
        print(f"desc {phys_desc:#07x} (DPP1 {0x4000+(phys_desc&0x3fff):#06x}) -> data {d:#07x} (cal {d-0xF0000:#06x}) kind={args.kind}")
        if ya is None:
            print("  x:", xa)
            print("  v:", data)
        else:
            print("  rows x \\ cols y:", ya)
            for xv, row in zip(xa, data):
                print(f"  {xv:6d}:", " ".join(f"{c:5d}" for c in row))
        print()


if __name__ == "__main__":
    main()
