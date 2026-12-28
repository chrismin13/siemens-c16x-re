"""Element types of calibration data: u8, s8, u16, s16 (little-endian). One place for width, sign and range."""
from __future__ import annotations


def width(dt: str) -> int:
    return 2 if dt.endswith("16") else 1


def signed(dt: str) -> bool:
    return dt.startswith("s")


def rng(dt: str) -> tuple[int, int]:
    bits = 8 * width(dt)
    return (-(1 << (bits - 1)), (1 << (bits - 1)) - 1) if signed(dt) else (0, (1 << bits) - 1)


def read(blob: bytes, off: int, dt: str, n: int = 1) -> list[int]:
    w = width(dt)
    return [int.from_bytes(blob[off + k * w:off + (k + 1) * w], "little", signed=signed(dt)) for k in range(n)]


def to_raw(v: int, dt: str) -> int:
    """Unsigned storage value (what CalPatcher set_u8/set_u16 take)."""
    return v & ((1 << (8 * width(dt))) - 1)
