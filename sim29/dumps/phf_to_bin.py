#!/usr/bin/env python3
"""Decode Ford Siemens SIM29 .PHF flash files into raw 512 KB flash images.

Ford .PHF files for SIM29 consist of a NUL-delimited ASCII metadata header
terminated by '$', followed by binary-encoded Intel HEX records (start byte
0x3A, length, 16-bit addr, record type, payload, 8-bit two's-complement
checksum).  SIM29 maps its 512 KB AM29F400BB flash at CPU 0x80000..0xFFFFF:
  - 0x00000..0x0FFFF (CPU 0x80000..0x8FFFF): 64 KB bootloader (not in PHF)
  - 0x10000..0x6FFFF (CPU 0x90000..0xEFFFF): 384 KB application program
  - 0x70000..0x7FFFF (CPU 0xF0000..0xFFFFF): 64 KB calibration block
"""

from __future__ import annotations

import argparse
from pathlib import Path

FLASH_SIZE = 0x80000
CPU_BASE = 0x80000


def parse_phf(path: Path) -> tuple[dict[str, str], bytearray, list[tuple[int, int]]]:
    data = path.read_bytes()
    dollar = data.index(b"$")

    header: dict[str, str] = {}
    for item in data[:dollar].split(b"\x00"):
        if b">" in item:
            k, v = item.split(b">", 1)
            header[k.decode("latin1").strip()] = v.decode("latin1").strip()

    pos = dollar + 1
    while pos < len(data) and data[pos] != 0x3A:
        pos += 1

    ext_lin = 0
    ext_seg = 0
    segments: dict[int, bytes] = {}
    eof = False

    while pos < len(data):
        if data[pos] != 0x3A:
            raise ValueError(f"{path}: expected 0x3A at 0x{pos:X}, got 0x{data[pos]:02X}")
        length = data[pos + 1]
        addr = (data[pos + 2] << 8) | data[pos + 3]
        rtype = data[pos + 4]
        payload = data[pos + 5 : pos + 5 + length]
        cks = data[pos + 5 + length]
        if (sum(data[pos + 1 : pos + 5 + length]) + cks) & 0xFF != 0:
            raise ValueError(f"{path}: bad record checksum at 0x{pos:X}")
        pos += 6 + length

        if rtype == 0x00:
            segments[ext_lin + ext_seg + addr] = payload
        elif rtype == 0x01:
            eof = True
            break
        elif rtype == 0x02:
            ext_seg = ((payload[0] << 8) | payload[1]) << 4
        elif rtype == 0x04:
            ext_lin = ((payload[0] << 8) | payload[1]) << 16
        else:
            raise ValueError(f"{path}: unsupported record type 0x{rtype:02X}")

    if not eof:
        raise ValueError(f"{path}: missing EOF record")

    buf = bytearray([0xFF] * FLASH_SIZE)
    ranges: list[tuple[int, int]] = []
    for a in sorted(segments):
        p = segments[a]
        end = a + len(p)
        if ranges and ranges[-1][1] == a:
            ranges[-1] = (ranges[-1][0], end)
        else:
            ranges.append((a, end))
        off = a - CPU_BASE if a >= CPU_BASE else a
        if off < 0 or off + len(p) > FLASH_SIZE:
            raise ValueError(f"{path}: address 0x{a:X} outside 512 KB flash")
        buf[off : off + len(p)] = p

    return header, buf, ranges


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("phf", nargs="+", type=Path, help="Input .PHF file(s)")
    ap.add_argument("-o", "--out-dir", type=Path, default=None, help="Output directory (default: alongside input)")
    args = ap.parse_args()

    for phf_path in args.phf:
        header, buf, ranges = parse_phf(phf_path)
        out_dir = args.out_dir or phf_path.parent
        out_path = out_dir / (phf_path.stem + ".bin")
        out_path.write_bytes(buf)
        r_str = ", ".join(f"0x{a:05X}-0x{b:05X}" for a, b in ranges)
        print(
            f"{phf_path.name} -> {out_path.name} ({len(buf)} B) "
            f"[{header.get('PRODUCTION MODULE PART NUMBER', '?')} / {header.get('MASK NUMBER', '?')} / {r_str}]"
        )


if __name__ == "__main__":
    main()
