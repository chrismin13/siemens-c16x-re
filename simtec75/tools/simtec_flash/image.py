"""Calibration image checks, mirroring what the boot loader and the application check (15_boot.md, 13_0dc.md §5.3).

An image is the 61,424-byte (`0xEFF0`) calibration file for `0x70000-0x7EFEF`. The flasher refuses an image unless:
- the size is exact;
- the main CRC-16 record (cal `0x73EE0`) matches: the boot loader writes the start marker only if it does;
- the Level-2 additive sum (cal `0x73EDC`) matches: otherwise the application resets 7 times and cuts the injectors;
- the program-compatibility string `0x70008..0x7000D` equals the program's `0x90056..0x9005B` (`O75830`):
  otherwise the application never fires the injectors (sys_cal_id_check);
- the three copies of the ID block at `0x70010` are identical and match the program's ID block `0x90068` at the
  positions the boot loader compares (mask `0xFCE0`: bytes 0-5 and 8-10): otherwise it refuses the verify step;
- a calibration made for the changed program (ecu/simtec75/program, items from cal `0x77CB0`) meets the stock program: its tip-in
  ramps are tuned for the other program.
"""
import hashlib
from pathlib import Path

from .. import simtec_cks

CAL_BASE = 0x70000
CAL_LEN = 0xEFF0
CAL_MARKER_ADDR = 0x7EFF0
CAL_MARKER = bytes.fromhex("42244890")    # words 0x2442, 0x9048 (nvm_cal_valid)
PROG_MARKER = bytes.fromhex("90482442")   # words 0x4890, 0x4224 at 0x90000 (nvm_program_valid)
SIMTEC_DIR = Path(__file__).resolve().parents[2]
ROOT = Path.cwd() if (Path.cwd() / "ecu/simtec75").is_dir() else SIMTEC_DIR.parent
STOCK_PROGRAM = SIMTEC_DIR / "sps/O758301C.BIN"   # file offset 0 = 0x90010
STOCK_CAL = SIMTEC_DIR / "sps/SA58300A.dr"
CUSTOM_OUT = SIMTEC_DIR / "custom/out"


class ImageError(Exception):
    pass


def sha256(b: bytes) -> str:
    return hashlib.sha256(b).hexdigest()


MIN_SHA = 8       # shortest --sha that is accepted, hex digits


def check_sha(img: bytes, expected: str | None) -> str | None:
    """Is this the intended image? expected = its SHA-256 or the first MIN_SHA or more digits. None = OK (or not asked)."""
    if expected is None:
        return None
    want, have = expected.strip().lower(), sha256(img)
    if not MIN_SHA <= len(want) <= 64 or set(want) - set("0123456789abcdef"):
        return f"--sha {expected!r}: give {MIN_SHA} to 64 hex digits of the image's SHA-256"
    if not have.startswith(want):
        return (f"this is not the image you meant: its SHA-256 starts with {have[:max(16, len(want))]}, --sha says {want}. "
                f"If a newer build was pushed, run `git pull` and try again")
    return None


def masked_equal(a: bytes, b: bytes, mask: int, n: int) -> bool:
    """nvm_compare_copies: compare n bytes, byte i only if bit (15 - i) of mask is set."""
    return all(a[i] == b[i] for i in range(n) if mask & (0x8000 >> i))


def program_id_block(prog_head: bytes) -> bytes:
    """ID block at 0x90068 (12 bytes, first of three copies) from bytes read starting at 0x90010."""
    return prog_head[0x90068 - 0x90010:0x90068 - 0x90010 + 12]


def check_image(img: bytes, prog_head: bytes | None = None) -> list[str]:
    """Return a list of problems (empty = OK). prog_head = the car's program bytes from 0x90010 (at least 0x64 bytes);
    defaults to the stock O758301C."""
    problems = []
    if len(img) != CAL_LEN:
        return [f"size is {len(img)} bytes, must be {CAL_LEN} ({CAL_LEN:#x})"]
    if prog_head is None:
        prog_head = STOCK_PROGRAM.read_bytes()[:0x100]
    kind, stored, computed, _, _ = simtec_cks.check(img)
    if kind != "calibration":
        problems.append("not recognised as a calibration")
    elif stored != computed:
        problems.append(f"main CRC mismatch: stored {stored:#06x}, computed {computed:#06x} (run tools.simtec_cks fix)")
    l2s, l2c, _, _ = simtec_cks.l2_sum(img)
    if l2s != l2c:
        problems.append(f"Level-2 sum mismatch: stored {l2s:#010x}, computed {l2c:#010x} (run tools.simtec_cks fix)")
    prog_compat = prog_head[0x90056 - 0x90010:0x9005C - 0x90010]
    if img[0x08:0x0E] != prog_compat:
        problems.append(f"program compatibility {img[0x08:0x0E]!r} != program {prog_compat!r}")
    ids = [img[0x10 + 16 * i:0x20 + 16 * i] for i in range(3)]
    if not (ids[0] == ids[1] == ids[2]):
        problems.append("the three ID-block copies at 0x70010 differ")
    if not masked_equal(program_id_block(prog_head), ids[0], 0xFCE0, 12):
        problems.append(f"ID block {ids[0]!r} does not match program ID {program_id_block(prog_head)!r}")
    if img.count(0xFF) == len(img):
        problems.append("image is blank")
    elif img[0x7CB0:0x8000].count(0xFF) != 0x350 and img[0x08:0x0E] == b"O75830" and prog_head[:2] == STOCK_PROGRAM.read_bytes()[:2]:
        problems.append("made for the changed program (ecu/simtec75/program), but the car has the stock program: use ecu/simtec75/custom/out")
    return problems


def diff_summary(a: bytes, b: bytes, limit: int = 8) -> tuple[int, str]:
    """Number of differing bytes and a short list of differing address ranges."""
    ranges, start, n = [], None, 0
    for i in range(min(len(a), len(b))):
        if a[i] != b[i]:
            n += 1
            if start is None:
                start = i
        elif start is not None:
            ranges.append((start, i - 1))
            start = None
    if start is not None:
        ranges.append((start, len(a) - 1))
    txt = ", ".join(f"{CAL_BASE + s:#07x}" + (f"-{CAL_BASE + e:#07x}" if e > s else "") for s, e in ranges[:limit])
    if len(ranges) > limit:
        txt += f", ... ({len(ranges)} ranges)"
    return n, txt


def load(path) -> bytes:
    b = Path(path).read_bytes()
    if len(b) != CAL_LEN:
        raise ImageError(f"{path}: {len(b)} bytes, a calibration image is {CAL_LEN}")
    return b
