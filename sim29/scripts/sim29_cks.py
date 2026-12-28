#!/usr/bin/env python3
"""Verify or recompute Ford SIM29 checksums on any 512 KB .bin image (CPU 0x80000..0xFFFFF).

Verified across all 6 factory dumps (7M51AZB, 7M51BBB, 7M51BBC, 7M51BGA, 7U1LBA, 8U1LAB):
1. Main Program CRC-16/ARC (poly 0xA001): record at 0x90010, seed word at *(u32*)0x90224,
   lookup table at *(u32*)0x9022C (0x90C9E in 7M51BBC).
2. Main Calibration CRC-16/ARC (poly 0xA001): record at *(u32*)0x90240 (0xFF7F0),
   seed word at *(u32*)0x90244 (0xF0040).
3. Level-2 Monitor Program additive LE16 sum: stored u32 at 0x90280, seed at 0x90284 (0xA5A5A5A5),
   range count byte at 0x90288, inclusive (start32, end32) ranges starting at 0x90290.
4. Level-2 Monitor Calibration additive LE16 sum: stored u32 at 0xF3FFC, seed at 0x9028A (0xA5A5A5A5),
   range count byte at 0x9028E, inclusive ranges right after program ranges.

Usage:
    python3 sim29/scripts/sim29_cks.py verify sim29/dumps/*.bin
    python3 sim29/scripts/sim29_cks.py fix my_edited.bin
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

BASE = 0x80000
L2_CAL_REC = 0xF3FFC

_CRC_TAB = []
for _i in range(256):
    _c = _i
    for _ in range(8):
        _c = ((_c >> 1) ^ 0xA001) if (_c & 1) else (_c >> 1)
    _CRC_TAB.append(_c)


def crc16_arc(data: bytes, seed: int) -> int:
    r = seed & 0xFFFF
    tab = _CRC_TAB
    for x in data:
        r = ((r >> 8) ^ tab[(x ^ r) & 0xFF]) & 0xFFFF
    return r


def _u16(buf: bytes, cpu: int) -> int:
    return struct.unpack_from("<H", buf, cpu - BASE)[0]


def _u32(buf: bytes, cpu: int) -> int:
    return struct.unpack_from("<I", buf, cpu - BASE)[0]


def check_crc_record(buf: bytes, rec_cpu: int, seed_cpu: int):
    exp = _u16(buf, rec_cpu)
    n = _u16(buf, rec_cpu + 2)
    seed = _u16(buf, seed_cpu)
    ranges = []
    data = bytearray()
    for i in range(n):
        s = _u32(buf, rec_cpu + 4 + 8 * i)
        e = _u32(buf, rec_cpu + 8 + 8 * i)
        ranges.append((s, e))
        data += buf[s - BASE : e - BASE + 1]
    got = crc16_arc(data, seed)
    return exp, got, seed, ranges


def check_l2(buf: bytes):
    exp_p = _u32(buf, 0x90280)
    seed_p = _u32(buf, 0x90284)
    n_p = buf[0x90288 - BASE]
    seed_c = _u32(buf, 0x9028A)
    n_c = buf[0x9028E - BASE]

    r_p, r_c = [], []
    sp = seed_p
    for i in range(n_p):
        s = _u32(buf, 0x90290 + 8 * i)
        e = _u32(buf, 0x90294 + 8 * i)
        r_p.append((s, e))
        for off in range(s - BASE, e - BASE + 1, 2):
            sp = (sp + struct.unpack_from("<H", buf, off)[0]) & 0xFFFFFFFF

    sc = seed_c
    for i in range(n_c):
        s = _u32(buf, 0x90290 + 8 * (n_p + i))
        e = _u32(buf, 0x90294 + 8 * (n_p + i))
        r_c.append((s, e))
        for off in range(s - BASE, e - BASE + 1, 2):
            sc = (sc + struct.unpack_from("<H", buf, off)[0]) & 0xFFFFFFFF

    exp_c = _u32(buf, L2_CAL_REC)
    return (exp_p, sp, r_p), (exp_c, sc, r_c)


def verify_file(path: Path) -> bool:
    buf = path.read_bytes()
    if len(buf) != 0x80000:
        print(f"{path.name}: unexpected size {len(buf)} (expected 524288)")
        return False
    p_seed_ptr = _u32(buf, 0x90224)
    c_rec_ptr = _u32(buf, 0x90240)
    c_seed_ptr = _u32(buf, 0x90244)
    pe, pg, ps, _ = check_crc_record(buf, 0x90010, p_seed_ptr)
    ce, cg, cs, _ = check_crc_record(buf, c_rec_ptr, c_seed_ptr)
    (lpe, lpg, _), (lce, lcg, _) = check_l2(buf)
    ok = (pe == pg) and (ce == cg) and (lpe == lpg)
    print(
        f"{path.name:14s} "
        f"PROG:{'OK' if pe==pg else 'BAD'}(0x{pg:04x}/seed 0x{ps:04x}) "
        f"CAL:{'OK' if ce==cg else 'BAD'}(0x{cg:04x}/seed 0x{cs:04x}) "
        f"L2P:{'OK' if lpe==lpg else 'BAD'}(0x{lpg:08x}) "
        f"L2C@F3FFC:{'OK' if lce==lcg else 'MISMATCH'}(0x{lcg:08x} vs 0x{lce:08x})"
    )
    return ok


def fix_file(path: Path) -> None:
    buf = bytearray(path.read_bytes())
    if len(buf) != 0x80000:
        raise SystemExit(f"{path}: expected 524288 bytes, got {len(buf)}")
    # Update L2 sums first (L2 cal @ F3FFC is inside cal CRC range!)
    (_, lpg, _), (_, lcg, _) = check_l2(buf)
    struct.pack_into("<I", buf, 0x90280 - BASE, lpg)
    struct.pack_into("<I", buf, L2_CAL_REC - BASE, lcg)
    # Then update main CRCs
    p_seed_ptr = _u32(buf, 0x90224)
    c_rec_ptr = _u32(buf, 0x90240)
    c_seed_ptr = _u32(buf, 0x90244)
    _, pg, _, _ = check_crc_record(buf, 0x90010, p_seed_ptr)
    _, cg, _, _ = check_crc_record(buf, c_rec_ptr, c_seed_ptr)
    struct.pack_into("<H", buf, 0x90010 - BASE, pg)
    struct.pack_into("<H", buf, c_rec_ptr - BASE, cg)
    path.write_bytes(buf)
    verify_file(path)


def main() -> None:
    if len(sys.argv) < 3 or sys.argv[1] not in ("verify", "fix"):
        raise SystemExit(__doc__)
    cmd = sys.argv[1]
    ok = True
    for arg in sys.argv[2:]:
        p = Path(arg)
        if cmd == "verify":
            ok &= verify_file(p)
        else:
            fix_file(p)
    if cmd == "verify" and not ok:
        sys.exit(1)


if __name__ == "__main__":
    main()
