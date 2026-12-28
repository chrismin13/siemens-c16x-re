#!/usr/bin/env python3
"""Verify (or recompute) the Simtec 75 checksums of a calibration (.dr, 0x70000) or program (O7583, 0x90010).

Algorithms:
1. Main CRC-16 (FUN_09ad0e / FUN_09b032 in O758301C): reflected CRC-16 with the program's table at 0x93722
   (poly 0xA001, CRC-16/ARC table), over a list of inclusive address ranges, starting from a 16-bit seed.
   - Program: record at 0x90010 = <crc16> <n> n×(<start32> <end32>); seed = word at the far pointer in 0x90440 (→ 0x90052).
   - Calibration: record at 0x73EE0, same layout; seed = word at 0x7000C (far pointer at 0x90464).
2. Level-2 monitor calibration additive checksum (FUN_09aada, task 0x57, table 0x901F0):
   32-bit sum of LE16 words over inclusive ranges 0x73A00–0x73ADD and 0x7E5EE–0x7E9BB starting from
   seed 0xA5A5A5A5, stored as LE32 at cal 0x73EDC (outside the main CRC ranges). Mismatch triggers
   WDM error 8 -> 7 software resets -> heavy reaction (all injectors off).

Verified on O758301C and all ten O758x .dr files from GlobalTIS SPS.

    python3 -m simtec75.tools.simtec_cks verify simtec75/sps/SA58300A.dr
    python3 -m simtec75.tools.simtec_cks fix my_edited.dr  # rewrites both stored checksums in place
"""
import struct
import sys
from pathlib import Path

PROG = Path(__file__).resolve().parent.parent / "sps/O758301C.BIN"

L2_SEED = 0xA5A5A5A5
L2_REC_ADDR = 0x73EDC
L2_RANGES = ((0x73A00, 0x73ADD), (0x7E5EE, 0x7E9BB))


def _table():
    p = PROG.read_bytes()
    return struct.unpack_from("<256H", p, 0x93722 - 0x90010)


def crc16(data: bytes, seed: int, tab=None) -> int:
    tab = tab or _table()
    r = seed
    for x in data:
        r = ((r >> 8) ^ tab[(x ^ r) & 0xFF]) & 0xFFFF
    return r


def l2_sum(blob: bytes, base: int = 0x70000):
    """Return (stored_u32, computed_u32, ranges, record_offset_in_file) for calibration Level-2 checksum."""
    rec_off = L2_REC_ADDR - base
    stored = struct.unpack_from("<I", blob, rec_off)[0]
    s = L2_SEED
    for a, b in L2_RANGES:
        start = a - base
        end = b - base + 1  # inclusive end byte
        for off in range(start, end, 2):
            s = (s + struct.unpack_from("<H", blob, off)[0]) & 0xFFFFFFFF
    return stored, s, L2_RANGES, rec_off


def _record(img: bytes, base: int, rec: int):
    w = lambda a: struct.unpack_from("<H", img, a - base)[0]
    exp, n = w(rec), w(rec + 2)
    rng = [(w(rec + 4 + 8 * i) | w(rec + 6 + 8 * i) << 16, w(rec + 8 + 8 * i) | w(rec + 10 + 8 * i) << 16) for i in range(n)]
    return exp, rng


def check(blob: bytes):
    """Return (kind, stored, computed, ranges, record_offset_in_file)."""
    if len(blob) == 0xEFF0 and blob[:1].isalpha():
        base, rec, seed_at, kind = 0x70000, 0x73EE0, 0x7000C, "calibration"
    else:
        base, rec, seed_at, kind = 0x90010, 0x90010, 0x90052, "program"
    exp, rng = _record(blob, base, rec)
    seed = blob[seed_at - base] | blob[seed_at - base + 1] << 8
    tab = _table()
    v = seed
    for a, b in rng:
        v = crc16(blob[a - base:b - base + 1], v, tab)
    return kind, exp, v, rng, rec - base


def fix_bytes(blob: bytes) -> bytes:
    """Return a copy of blob with main CRC-16 (and Level-2 sum for calibrations) updated."""
    out = bytearray(blob)
    kind, exp, v, _, off = check(bytes(out))
    if exp != v:
        struct.pack_into("<H", out, off, v)
    if kind == "calibration":
        l2_exp, l2_val, _, l2_off = l2_sum(bytes(out))
        if l2_exp != l2_val:
            struct.pack_into("<I", out, l2_off, l2_val)
    return bytes(out)


def main():
    if len(sys.argv) != 3 or sys.argv[1] not in ("verify", "fix"):
        print(__doc__)
        sys.exit(2)
    path = Path(sys.argv[2])
    blob = bytearray(path.read_bytes())
    kind, exp, v, rng, off = check(bytes(blob))
    ok = (exp == v)
    print(f"{path.name}: {kind}, ranges {', '.join(f'{a:#07x}-{b:#07x}' for a, b in rng)}, stored {exp:#06x}, computed {v:#06x}"
          f" -> {'OK' if exp == v else 'MISMATCH'}")
    changed = False
    if sys.argv[1] == "fix" and exp != v:
        struct.pack_into("<H", blob, off, v)
        print(f"  wrote main CRC {v:#06x} at file offset {off:#x}")
        changed = True
    if kind == "calibration":
        l2_exp, l2_val, l2_rng, l2_off = l2_sum(bytes(blob))
        l2_ok = (l2_exp == l2_val)
        ok = ok and l2_ok
        print(f"{path.name}: level-2 sum, ranges {', '.join(f'{a:#07x}-{b:#07x}' for a, b in l2_rng)}, "
              f"stored {l2_exp:#010x}, computed {l2_val:#010x} -> {'OK' if l2_ok else 'MISMATCH'}")
        if sys.argv[1] == "fix" and not l2_ok:
            struct.pack_into("<I", blob, l2_off, l2_val)
            print(f"  wrote level-2 sum {l2_val:#010x} at file offset {l2_off:#x}")
            changed = True
    if changed:
        path.write_bytes(blob)
    sys.exit(0 if (ok or sys.argv[1] == "fix") else 1)


if __name__ == "__main__":
    main()
