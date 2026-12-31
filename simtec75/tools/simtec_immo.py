#!/usr/bin/env python3
"""Decode the Simtec 75 adaptive-NVM (EEPROM-emulation) slots, including the immobiliser block.

The adaptive block lives in the two 8 KB flash sectors at flash offsets 0x4000 (sector A) and 0x6000
(sector B); each sector holds four 2 KB slots, so eight slots form a ring. Every slot is
  +0x000 dword  write counter            +0x004 10B  block id ("O7A8001C00")
  +0x00E word   write error (0 = ok)     +0x010     0x55A bytes of data
  +0x7D6 word   sector state             +0x7DA word length (0x56A)
  +0x7DC dword  complemented counter     +0x7E2 word CRC-16/ARC (seed 0x000F) over +0..+0x569
Loaded by nvm_app_restore_all -> nvm_blk_find(0x92DCE); the newest slot whose counter/complement
pair and CRC are good wins (see ecu/simtec75/re/notes/13_0dc.md §4).

The immobiliser group (nvm_load_imm, 0x0DCFB4) is stored at data offset +0x00..+0x9D and is
voted on load. Small scalar fields are stored three times as whole words/longs incremented by
1 and 2; byte arrays are stored three times as (v, v+1, v+2) per byte. Any vote failure resets
the immo data and clears its DTCs.

    python3 -m simtec75.tools.simtec_immo simtec75/forum_z18_o7581/simtec75_512.bin
    python3 -m simtec75.tools.simtec_immo dump.bin --hex        # also print the raw immo bytes

Read-only. It never needs the car: it takes any 512 KB full-flash dump (BSL read), or the
16 KB adaptation window alone (flash 0x4000-0x7FFF).
"""
import struct
import sys
from pathlib import Path

PROG = Path(__file__).resolve().parent.parent / "sps/O758301C.BIN"
SECTORS = (0x4000, 0x6000)
SLOTS_PER_SECTOR = 4
SLOT_SIZE = 0x800
DATA_LEN = 0x55A
SLOT_CRC_SEED = 0x000F
SLOT_CRC_END = 0x56A
SLOT_LENGTH = 0x56A


def crc16(data: bytes, seed: int = SLOT_CRC_SEED, tab=None) -> int:
    tab = tab or struct.unpack_from("<256H", PROG.read_bytes(), 0x93722 - 0x90010)
    r = seed
    for x in data:
        r = ((r >> 8) ^ tab[(x ^ r) & 0xFF]) & 0xFFFF
    return r


class Slot:
    def __init__(self, img: bytes, base: int):
        self.base = base
        w = lambda off: struct.unpack_from("<H", img, base + off)[0]
        self.counter = struct.unpack_from("<I", img, base)[0]
        self.counter_cpl = struct.unpack_from("<I", img, base + 0x7DC)[0]
        self.id = img[base + 4 : base + 0xE]
        self.write_err = w(0x0E)
        self.state = w(0x7D6)
        self.length = w(0x7DA)
        self.crc_stored = w(0x7E2)
        self.crc_ok = self.crc_stored == crc16(img[base : base + SLOT_CRC_END])
        self.counter_ok = self.counter_cpl == (self.counter ^ 0xFFFFFFFF)
        self.data = img[base + 0x10 : base + 0x10 + DATA_LEN]

    @property
    def valid(self) -> bool:
        ident = self.id.rstrip(b"\x00")
        return (
            self.counter not in (0, 0xFFFFFFFF)
            and self.counter_ok
            and self.crc_ok
            and self.length == SLOT_LENGTH
            and bool(ident)
            and all(32 <= c < 127 for c in ident)
        )

    def __repr__(self):
        flags = "".join(
            [("C" if self.counter_ok else "c"), ("R" if self.crc_ok else "r")]
        )
        return (
            f"slot {self.base:#06x} counter={self.counter:#010x} cpl={self.counter_cpl:#010x} "
            f"id={self.id.decode('latin1')!r} err={self.write_err:#06x} state={self.state:#06x} "
            f"len={self.length:#06x} crc={self.crc_stored:#06x} [{flags}]"
        )


def _vote_bytes(data: bytes, off: int, n: int):
    """n bytes stored as (v, v+1, v+2); returns (values, ok)."""
    vals, ok = [], True
    for i in range(n):
        a, b, c = data[off + 3 * i : off + 3 * i + 3]
        b = (b - 1) & 0xFF
        c = (c - 2) & 0xFF
        if a == b or a == c:
            v = a
        elif b == c:
            v = b
        else:
            v = c
            ok = False
        vals.append(v)
    return vals, ok


def _vote_scalar(data: bytes, off: int, size: int):
    """2/4-byte scalar stored as three copies incremented by 1 and 2 (little-endian)."""
    w = lambda o: int.from_bytes(data[o : o + size], "little")
    a, b, c = w(off), (w(off + size) - 1) & ((1 << (8 * size)) - 1), (w(off + 2 * size) - 2) & ((1 << (8 * size)) - 1)
    if a == b or a == c:
        return a, True
    if b == c:
        return b, True
    return c, False


def decode_immo(data: bytes):
    """Decode the immobiliser group from the slot data (offsets +0x00..+0x9D)."""
    out = {}
    bad = []
    for name, off, n, rev in (("secret16", 0x00, 16, True), ("secret_a", 0x30, 12, True), ("secret_b", 0x54, 12, True)):
        vals, ok = _vote_bytes(data, off, n)
        if rev:
            vals = vals[::-1]  # nvm_load_imm stores them byte-reversed into 0xCCAD/0xCC81/0xCC8D
        out[name] = bytes(vals)
        if not ok:
            bad.append(name)
    for name, off, size in (("counter", 0x78, 2), ("code32", 0x7E, 4)):
        v, ok = _vote_scalar(data, off, size)
        out[name] = v
        if not ok:
            bad.append(name)
    for name, off in (("cca2", 0x8A), ("cca1", 0x8B), ("cc80", 0x8C), ("state", 0x8D), ("attempts", 0x8E)):
        out[name] = data[off]
    # nvm_load_imm: 0xCCF2 = stored | 3, then bit0 is dropped on any secret vote failure and both
    # bits 0/1 are dropped whenever a code is stored (32-bit value != 0xFFFFFFFF). Bits 0/1 set =
    # "no code / relearn": the 0x488 $3B 63 learn is only accepted in that state.
    flags = struct.unpack_from("<H", data, 0x90)[0] | 3
    if bad:
        flags &= ~1
    if out["code32"] != 0xFFFFFFFF:
        flags &= ~3
    out["flags"] = flags
    out["lcg1"] = struct.unpack_from("<I", data, 0x92)[0]
    out["lcg2"] = struct.unpack_from("<I", data, 0x96)[0]
    vals, ok = _vote_bytes(data, 0x9A, 1)
    out["cca3"] = vals[0]
    out["cca3_cpl_ok"] = (vals[0] ^ data[0x9D]) == 0xFF
    if not ok or not out["cca3_cpl_ok"]:
        bad.append("cca3")
    out["bad_votes"] = bad
    return out


def code_text(v: int) -> str:
    """The code as it goes on the wire.

    imm_diag_write_check compares request bytes [0..1] (big-endian) with the word 0xCCF0 and
    bytes [2..3] with 0xCCEE, and imm_tx_490 sends 0xCCF0 hi/lo then 0xCCEE hi/lo. So the wire
    order is the reverse of the little-endian memory order. GM testers send PINs as ASCII in
    reading order (e.g. "1234" is sent as 31 32 33 34), so the wire order is
    the Car Pass as printed on the card.
    """
    if v == 0xFFFFFFFF:
        return "none stored (0xFFFFFFFF: virgin or reset by $AE 6E)"
    mem = v.to_bytes(4, "little")
    wire = v.to_bytes(4, "big")
    if all(0x30 <= x <= 0x39 for x in wire):
        return f"{wire.decode()}  (wire {wire.hex(' ')}, memory {mem.hex(' ')})"
    return f"not 4 ASCII digits (wire {wire.hex(' ')}, memory {mem.hex(' ')})"


def vin(data: bytes):
    """VIN sits at data +0xA6, NUL? Actually 17 chars, followed by 0xFF."""
    s = data[0xA6 : 0xA6 + 17]
    return s.decode("latin1") if all(32 <= c < 127 for c in s) else None


def decode_window(img: bytes) -> dict:
    """Decode either a bare 16 KB adaptation window (0x4000-0x7FFF) or a full >=32 KB flash image."""
    if len(img) == 0x4000:
        img = b"\xff" * 0x4000 + img
    if len(img) < 0x8000:
        raise ValueError(f"need 16 KB adaptation window or >=32 KB image, got {len(img)} B")
    slots = [Slot(img, s + i * SLOT_SIZE) for s in SECTORS for i in range(SLOTS_PER_SECTOR)]
    valid = [s for s in slots if s.valid]
    if not valid:
        return {"valid": False, "virgin": True, "code": None, "vin": None, "attempts": None}
    newest = max(valid, key=lambda s: s.counter)
    imm = decode_immo(newest.data)
    code32 = imm["code32"]
    wire = code32.to_bytes(4, "big")
    pin = wire.decode() if code32 != 0xFFFFFFFF and all(0x30 <= x <= 0x39 for x in wire) else None
    return {
        "valid": True,
        "slot": newest.base,
        "counter": newest.counter,
        "virgin": code32 == 0xFFFFFFFF,
        "code": pin,
        "code32": code32,
        "vin": vin(newest.data),
        "attempts": imm["attempts"],
        "flags": imm["flags"],
        "bad_votes": imm["bad_votes"],
        "immo": imm,
    }


def main(argv):
    if len(argv) < 2:
        print(__doc__)
        return 2
    img = Path(argv[1]).read_bytes()
    show_hex = "--hex" in argv

    if len(img) == 0x4000:
        # bare adaptation window (flash 0x4000-0x7FFF, the two 8 KB sectors)
        img = b"\xff" * 0x4000 + img
    if len(img) < 0x8000:
        print("need a full-flash dump (>= 0x8000 bytes) or the 16 KB adaptation window")
        return 2

    slots = [Slot(img, s + i * SLOT_SIZE) for s in SECTORS for i in range(SLOTS_PER_SECTOR)]
    print(f"{argv[1]}  ({len(img):#x} bytes)")
    for s in slots:
        print("  " + repr(s))

    valid = [s for s in slots if s.valid]
    if not valid:
        print("\nno valid slot (virgin / erased adaptation block)")
        return 1
    newest = max(valid, key=lambda s: s.counter)
    print(f"\nactive slot: {newest.base:#06x} (counter {newest.counter:#x})")

    imm = decode_immo(newest.data)
    print("\nimmobiliser group (nvm_load_imm, data offsets +0x00..+0x9D):")
    print(f"  secret16      {imm['secret16'].hex(' ')}")
    print(f"  secret_a      {imm['secret_a'].hex(' ')}")
    print(f"  secret_b      {imm['secret_b'].hex(' ')}")
    print(f"  counter 0xCCEC = {imm['counter']:#06x} ({imm['counter']})")
    print(f"  code    0xCCEE = {imm['code32']:#010x}  ->  {code_text(imm['code32'])}")
    print(
        f"  state: 0xCCA2={imm['cca2']:#04x} 0xCCA1={imm['cca1']:#04x} 0xCC80={imm['cc80']:#04x} "
        f"v_imm_state={imm['state']:#04x} attempts={imm['attempts']:#04x} 0xCCF2={imm['flags']:#06x}"
    )
    print(f"  LCG states 0xCCF8={imm['lcg1']:#010x} 0xCCFC={imm['lcg2']:#010x}")
    print(f"  release 0xCCA3={imm['cca3']:#04x} (complement ok: {imm['cca3_cpl_ok']})")
    v = vin(newest.data)
    print(f"  VIN (data +0xA6) = {v or '(none)'}")
    if imm["bad_votes"]:
        print(f"  !! vote failures: {', '.join(imm['bad_votes'])} -> immo data resets at start")
    if show_hex:
        print("\nraw immo bytes (+0x00..+0xA0):")
        for off in range(0, 0xA0, 16):
            r = newest.data[off : off + 16]
            print(f"  +{off:03x}  {r.hex(' ')}  |{''.join(chr(c) if 32 <= c < 127 else '.' for c in r)}|")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
