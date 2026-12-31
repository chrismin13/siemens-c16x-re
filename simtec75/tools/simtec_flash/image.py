"""Calibration and program image checks, mirroring what the boot loader and application check (15_boot.md, 13_0dc.md §5.3).

Calibration image: 61,424 bytes (`0xEFF0`) for `0x70000-0x7EFEF`.
Program image:     393,200 bytes (`0x5FFF0`) for `0x90010-0xEFFFF`.

The flasher refuses an image unless:
- the size is exact;
- the main CRC-16 record (`0x73EE0` for calibration, `0x90010` for program) matches;
- for a calibration: the Level-2 additive sum (`0x73EDC`) matches;
- the calibration's program-compatibility string `0x70008..0x7000D` equals the program's `0x90056..0x9005B`;
- the three copies of the ID block (`0x70010` / `0x90068`) are identical and match under the boot loader's mask `0xFCE0`;
- a calibration made for the changed program (ecu/simtec75/program, items from cal `0x77CB0`) is not paired with the
  stock `O758301C` program.
"""
import hashlib
from pathlib import Path

from .. import simtec_cks

CAL_BASE = 0x70000
CAL_LEN = 0xEFF0
CAL_MARKER_ADDR = 0x7EFF0
CAL_MARKER = bytes.fromhex("42244890")    # words 0x2442, 0x9048 (nvm_cal_valid)

PROG_BASE = 0x90010
PROG_LEN = 0x5FFF0                        # 393,200 B: 0x90010-0xEFFFF
PROG_MARKER_ADDR = 0x90000
PROG_MARKER = bytes.fromhex("90482442")   # words 0x4890, 0x4224 at 0x90000 (nvm_program_valid)
PROG_FLAG_ADDR = 0x9004C                  # $3B 1E (1 B): 0x00 written by SPS, 0xFF in .BIN file
PROG_VARIANT_ADDR = 0x90110               # $3B FB (2 B): <variant><~variant>, e.g. 16 E9 (Z16XER) / 18 E7 (Z18XER)
VALID_VARIANTS = {0x16, 0x18, 0x20, 0x22} # sys_variant_check (0d3eea)
ROUTE_D_ROW = bytes.fromhex("00800800ffff08000603")  # $23 window table row 2: 0x088000-0x08FFFF mask 06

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


def program_id(prog_from_90010: bytes) -> str:
    """8-byte ASCII program ID at 0x9004E (e.g. 'O758301C', 'O758101C') from bytes starting at 0x90010."""
    return prog_from_90010[0x9004E - PROG_BASE:0x90056 - PROG_BASE].decode("latin1")


def program_compat(prog_from_90010: bytes) -> bytes:
    """6-byte compatibility tag at 0x90056 (e.g. b'O75830', b'O75810') from bytes starting at 0x90010."""
    return prog_from_90010[0x90056 - PROG_BASE:0x9005C - PROG_BASE]


def program_id_block(prog_head: bytes) -> bytes:
    """ID block at 0x90068 (12 bytes, first of three copies) from bytes read starting at 0x90010."""
    return prog_head[0x90068 - PROG_BASE:0x90068 - PROG_BASE + 12]


def cal_variant(cal: bytes) -> int | None:
    """Engine variant byte expected by sys_variant_check (0d3eea), derived from cal 0x7007F/0x70080 (e.g. 0x16, 0x18)."""
    if len(cal) < 0x81:
        return None
    v = ((cal[0x7F] & 0x0F) << 4) | (cal[0x80] & 0x0F)
    return v if v in VALID_VARIANTS else None


def variant_pair(variant: int) -> bytes:
    """2-byte $3B FB payload (<variant>, <~variant>) written to 0x90110-0x90111."""
    if variant not in VALID_VARIANTS:
        raise ImageError(f"unsupported engine variant {variant:#04x}; expected one of {sorted(hex(v) for v in VALID_VARIANTS)}")
    return bytes([variant, (~variant) & 0xFF])


def prog_variant(prog_from_90010: bytes) -> int | None:
    """Variant byte stored at 0x90110-0x90111 in bytes starting at 0x90010: None if blank (FF FF), -1 if invalid."""
    off = PROG_VARIANT_ADDR - PROG_BASE
    if len(prog_from_90010) < off + 2:
        return None
    b0, b1 = prog_from_90010[off], prog_from_90010[off + 1]
    if b0 == 0xFF and b1 == 0xFF:
        return None
    if b0 in VALID_VARIANTS and b1 == ((~b0) & 0xFF):
        return b0
    return -1


def parse_variant(text: str) -> int:
    """Parse a CLI variant string like '16', '0x16', 'z16xer', '18', 'z18xer' into 0x16/0x18/0x20/0x22."""
    s = text.strip().lower()
    aliases = {"z16xer": 0x16, "1.6": 0x16, "z18xer": 0x18, "1.8": 0x18, "2.0": 0x20, "2.2": 0x22}
    if s in aliases:
        return aliases[s]
    try:
        v = int(s, 16)
    except ValueError as e:
        raise ImageError(f"invalid engine variant {text!r} (use 16/z16xer, 18/z18xer, 20, or 22)") from e
    if v not in VALID_VARIANTS:
        raise ImageError(f"unsupported engine variant {v:#04x} (use 16/z16xer, 18/z18xer, 20, or 22)")
    return v


def check_program(prog: bytes) -> list[str]:
    """Return a list of problems for a Simtec 75 program image (0x90010-0xEFFFF). Empty list = OK."""
    problems = []
    if len(prog) != PROG_LEN:
        return [f"size is {len(prog)} bytes, must be {PROG_LEN} ({PROG_LEN:#x})"]
    if prog.count(0xFF) == len(prog):
        return ["program image is blank"]
    kind, stored, computed, _, _ = simtec_cks.check(prog)
    if kind != "program":
        problems.append("not recognised as a program image")
    elif stored != computed:
        problems.append(f"program CRC mismatch: stored {stored:#06x}, computed {computed:#06x} (run tools.simtec_cks fix)")
    ids = [prog[0x90068 - PROG_BASE + 12 * i:0x90068 - PROG_BASE + 12 * (i + 1)] for i in range(3)]
    if not (ids[0] == ids[1] == ids[2]):
        problems.append("the three program ID-block copies at 0x90068 differ")
    pid = program_id(prog)
    if not all(32 <= ord(c) < 127 for c in pid):
        problems.append(f"program ID at 0x9004E is not ASCII: {prog[0x3E:0x46].hex()}")
    pv = prog_variant(prog)
    if pv == -1:
        off = PROG_VARIANT_ADDR - PROG_BASE
        problems.append(f"invalid engine-variant pair at 0x90110: {prog[off:off + 2].hex()}")
    return problems


def check_image(img: bytes, prog_head: bytes | None = None) -> list[str]:
    """Return a list of problems (empty = OK). prog_head = program bytes from 0x90010 (at least 0x7C bytes);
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
    prog_compat_bytes = program_compat(prog_head)
    if img[0x08:0x0E] != prog_compat_bytes:
        problems.append(f"program compatibility {img[0x08:0x0E]!r} != program {prog_compat_bytes!r}")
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


def check_pair(prog: bytes, cal: bytes, variant: int | None = None) -> list[str]:
    """Validate a program + calibration pair together, including engine-variant consistency."""
    problems = check_program(prog)
    problems += check_image(cal, prog[:0x100])
    cv = cal_variant(cal)
    if cv is None:
        problems.append(f"calibration 0x7007F/0x70080 ({cal[0x7F]:02X} {cal[0x80]:02X}) does not encode a known engine variant")
    elif variant is not None and variant != cv:
        problems.append(f"requested variant {variant:#04x} does not match calibration variant {cv:#04x}")
    pv = prog_variant(prog)
    want = variant if variant is not None else cv
    if pv not in (None, -1) and want is not None and pv != want:
        problems.append(f"program already has engine variant {pv:#04x} baked in at 0x90110, cannot overwrite with {want:#04x}")
    return problems


def make_route_d_program(prog: bytes) -> bytes:
    """Return a copy of `prog` with $23 boot-alias row widened from 0x088000 to 0x084000 (16_immobiliser.md Route D).
    Allows reading the adaptation/immobiliser sectors 0x084000-0x087FFF after $27 01/02, with program CRC updated."""
    problems = check_program(prog)
    if problems:
        raise ImageError("cannot patch program:\n  - " + "\n  - ".join(problems))
    idx = prog.find(ROUTE_D_ROW)
    if idx < 0:
        raise ImageError("$23 window table row (0x088000-0x08FFFF mask 06) not found in this program image")
    if prog.find(ROUTE_D_ROW, idx + 1) >= 0:
        raise ImageError("ambiguous: $23 window table row found more than once")
    out = bytearray(prog)
    out[idx + 1] = 0x40     # 0x00088000 -> 0x00084000 (little-endian u32)
    fixed = simtec_cks.fix_bytes(bytes(out))
    problems = check_program(fixed)
    if problems:
        raise ImageError("patched program failed verification:\n  - " + "\n  - ".join(problems))
    return fixed


def diff_summary(a: bytes, b: bytes, limit: int = 8, base: int = CAL_BASE) -> tuple[int, str]:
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
    txt = ", ".join(f"{base + s:#07x}" + (f"-{base + e:#07x}" if e > s else "") for s, e in ranges[:limit])
    if len(ranges) > limit:
        txt += f", ... ({len(ranges)} ranges)"
    return n, txt


def load(path) -> bytes:
    b = Path(path).read_bytes()
    if len(b) != CAL_LEN:
        raise ImageError(f"{path}: {len(b)} bytes, a calibration image is {CAL_LEN}")
    return b


def load_program(path) -> bytes:
    b = Path(path).read_bytes()
    if len(b) != PROG_LEN:
        raise ImageError(f"{path}: {len(b)} bytes, a program image is {PROG_LEN}")
    return b
