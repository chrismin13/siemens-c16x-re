#!/usr/bin/env python3
"""GM / TIS2000 Security Access ($27) seed -> key for the Simtec 75 family (Z16XER "DH", Z18XER forum dump).

Recovered 2026-12-12 by reversing `cosids/bin/DllSecurity.dll` from the OP-COM XP image (the component TIS2000's
"Security Access (Enable Programming)" uses). The DLL export
    long CSecurity::SetSeedAndGetKey(unsigned short seed, unsigned short variant, unsigned short *key)
is a table-driven opcode VM: `variant` picks a 13-byte row (row = variant low byte; variant high byte == 3 selects a
second table) holding four 3-byte micro-ops [opcode][operand:BE16] applied to a running 16-bit value seeded with `seed`.

Variant 0x0A is the Simtec 75 algorithm, found by brute-forcing `variant` against the Z18XER forum dump's known stored pair
910C -> B3CE and confirmed unique. Its row decodes to:
    v = (seed + 0x42C4) & 0xFFFF      # op 0x14  add
    v = (v    - 0xB6BC) & 0xFFFF      # op 0x98  sub
    v = rol16(v, 5)                   # op 0x4c  rotate-left 5 (thresh 2^15, mod 2^16)
    key = (swap(v) + 0x302C) & 0xFFFF # op 0x7e  byteswap then add 0x302C

This pure-Python VM is byte-exact identical to the DLL over all 65536 seeds (verified with Unicorn; see --emulate).

    python3 -m simtec75.tools.simtec_seedkey 0x910C            # forum dump: -> B3CE
    python3 -m simtec75.tools.simtec_seedkey 910C --variant 0x0A
    python3 -m simtec75.tools.simtec_seedkey --find-variant 0x910C 0xB3CE --dll /path/DllSecurity.dll
    python3 -m simtec75.tools.simtec_seedkey 0x910C --emulate /path/DllSecurity.dll   # re-verify against the real DLL

Only two tries per lockout window -- verify the whole flow before sending it to an ECU.
"""
import argparse
import struct
import sys

M = 0xFFFF

# Verified Simtec 75 algorithm (DllSecurity.dll table A/B row 0x0A). 13 bytes: four [opcode][BE16] + 1 trailing byte.
ROW_0A = bytes.fromhex("1442c498b6bc4c052e7e302c3d")

# op 0x4c float constants from the DLL .rdata (pow base/exponents): threshold = 2**15, modulus = 2**16.
THRESH = 1 << 15
MOD = 1 << 16


def swap(v):
    return ((v & 0xFF) << 8) | ((v >> 8) & 0xFF)


def rol16(v, n):
    n &= 15
    return ((v << n) | (v >> (16 - n))) & M


def run_row(row, seed):
    """Faithful pure-Python VM for one 13-byte opcode row (4 micro-ops at offsets 0,3,6,9)."""
    v = seed & M
    for k in (0, 3, 6, 9):
        opc = row[k]
        b0, b1 = row[k + 1], row[k + 2]
        be = (b0 << 8) | b1          # operand, big-endian as stored
        sw = (b1 << 8) | b0          # byteswapped operand
        if opc == 0x14:              # add
            v = (v + be) & M
        elif opc == 0x98:            # sub
            v = (v - be) & M
        elif opc == 0x52:            # or
            v = (v | be) & M
        elif opc == 0x37:            # and
            v = (v & be) & M
        elif opc == 0x05:            # byteswap value
            v = swap(v)
        elif opc == 0x75:            # add byteswapped operand
            v = (v + sw) & M
        elif opc == 0xF8:            # sub byteswapped operand
            v = (v - sw) & M
        elif opc == 0x6B:            # rotate-right by operand low byte
            for _ in range(b1):
                v = ((v >> 1) | ((v & 1) << 15)) & M
        elif opc == 0x2A:            # ones' complement, +1 (negate) if operand[0] < operand[1]
            v = (~v) & M
            if b0 < b1:
                v = (v + 1) & M
        elif opc == 0x4C:            # rotate-left by operand[0] (thresh 2^15, mod 2^16)
            for _ in range(b0):
                v = (2 * v) & M if v < THRESH else ((2 * v + 1) - MOD) & M
        elif opc == 0x7E:            # byteswap value, then add operand (or byteswapped operand if hi < lo)
            v = swap(v)
            v = (v + (be if b0 >= b1 else sw)) & M
        # else: unknown opcode -> NOP (matches the DLL's switch default)
    return v


def keygen(seed, variant=0x0A, dll=None):
    """Compute the key. Default uses the embedded verified Simtec 75 row (variant 0x0A).
    Pass dll= to read the row for an arbitrary variant straight from DllSecurity.dll's tables."""
    if dll is None and (variant & 0xFF) == 0x0A:
        return run_row(ROW_0A, seed)
    if dll is None:
        raise SystemExit("non-0x0A variant needs --dll to read its opcode row from DllSecurity.dll")
    row = _row_from_dll(dll, variant)
    return run_row(row, seed)


def _row_from_dll(dll_path, variant):
    """Read the 13-byte opcode row for `variant` from DllSecurity.dll .data (no pefile dependency)."""
    import pefile  # optional; only for arbitrary variants / verification
    pe = pefile.PE(dll_path)
    base = pe.OPTIONAL_HEADER.ImageBase
    tbl = 0x10003D11 if ((variant >> 8) & 0xFF) == 3 else 0x10003011
    rbase = tbl + (variant & 0xFF) * 0x0D
    return pe.get_data(rbase - base, 0x0D)


def find_variant(seed, key, dll=None):
    """Return every variant (row) whose f(seed) == key. With --dll, scans both full 256-row tables."""
    hits = []
    if dll is None:
        if run_row(ROW_0A, seed) == (key & M):
            hits.append(0x0A)
        return hits
    for hi in (0x00, 0x03):
        for lo in range(0x100):
            variant = (hi << 8) | lo
            if run_row(_row_from_dll(dll, variant), seed) == (key & M):
                hits.append(variant)
    return hits


def emulate_dll(dll_path, seed, variant):
    """Run the real DLL under Unicorn (worker @ RVA 0x10e2, hooking pow/_ftol). Ground-truth cross-check."""
    import pefile
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE, UcError
    from unicorn.x86_const import (UC_X86_REG_ESP, UC_X86_REG_ECX, UC_X86_REG_EIP,
                                   UC_X86_REG_EAX, UC_X86_REG_EDX)
    IB = 0x10000000
    pe = pefile.PE(dll_path)
    mu = Uc(UC_ARCH_X86, UC_MODE_32)
    mu.mem_map(IB, 0x80000)
    mu.mem_write(IB, pe.header)
    for s in pe.sections:
        mu.mem_write(IB + s.VirtualAddress, s.get_data())
    STACK, SCRATCH, KEYBUF, RET = 0x200000, 0x400000, 0x500000, 0xDEAD0000
    mu.mem_map(STACK, 0x100000)
    mu.mem_map(SCRATCH, 0x1000)
    mu.mem_map(KEYBUF, 0x1000)
    mu.mem_map(RET & ~0xFFF, 0x1000)
    POW, FTOL = IB + 0x15E0, IB + 0x15F0
    st = {"fp": 0.0}

    def hook(uc, addr, size, user):
        if addr == POW:
            esp = uc.reg_read(UC_X86_REG_ESP)
            ret = struct.unpack("<I", uc.mem_read(esp, 4))[0]
            x = struct.unpack("<d", uc.mem_read(esp + 4, 8))[0]
            y = struct.unpack("<d", uc.mem_read(esp + 12, 8))[0]
            st["fp"] = float(x) ** float(y)
            uc.reg_write(UC_X86_REG_ESP, esp + 4)
            uc.reg_write(UC_X86_REG_EIP, ret)
        elif addr == FTOL:
            esp = uc.reg_read(UC_X86_REG_ESP)
            ret = struct.unpack("<I", uc.mem_read(esp, 4))[0]
            v = int(st["fp"])
            uc.reg_write(UC_X86_REG_EAX, v & 0xFFFFFFFF)
            uc.reg_write(UC_X86_REG_EDX, (v >> 32) & 0xFFFFFFFF)
            uc.reg_write(UC_X86_REG_ESP, esp + 4)
            uc.reg_write(UC_X86_REG_EIP, ret)

    mu.hook_add(UC_HOOK_CODE, hook, begin=IB, end=IB + 0x80000)
    esp = STACK + 0x80000
    mu.mem_write(KEYBUF, b"\x00\x00")
    for val in (variant & M, KEYBUF, seed & M, RET):   # variant, keyptr, seed, ret (pushed right-to-left)
        esp -= 4
        mu.mem_write(esp, struct.pack("<I", val))
    mu.reg_write(UC_X86_REG_ESP, esp)
    mu.reg_write(UC_X86_REG_ECX, SCRATCH)
    try:
        mu.emu_start(IB + 0x10E2, RET)
    except UcError:
        if mu.reg_read(UC_X86_REG_EIP) != RET:
            raise
    return struct.unpack("<H", mu.mem_read(KEYBUF, 2))[0]


def main(argv=None):
    ap = argparse.ArgumentParser(description="Simtec 75 GM/TIS2000 security-access seed->key.")
    ap.add_argument("seed", nargs="?", help="16-bit seed, e.g. 0x910C or 910C")
    ap.add_argument("--variant", default="0x0A", help="algorithm/variant selector (default 0x0A = Simtec 75)")
    ap.add_argument("--dll", help="path to DllSecurity.dll (for arbitrary variants / verification)")
    ap.add_argument("--find-variant", nargs=2, metavar=("SEED", "KEY"),
                    help="find which variant(s) map SEED->KEY (needs --dll to scan all)")
    ap.add_argument("--emulate", metavar="DLL", help="compute via the real DLL under Unicorn and compare")
    args = ap.parse_args(argv)

    def h(x):
        return int(x, 16) if isinstance(x, str) and not x.lower().startswith("0x") else int(x, 0)

    if args.find_variant:
        s, k = h(args.find_variant[0]), h(args.find_variant[1])
        hits = find_variant(s, k, dll=args.dll)
        print("variant(s) mapping %04X -> %04X: %s" % (s, k, [hex(v) for v in hits] or "none"))
        return

    if args.seed is None:
        ap.error("seed required (or use --find-variant)")
    seed = h(args.seed)
    variant = h(args.variant)
    key = keygen(seed, variant, dll=args.dll)
    print("seed %04X  variant %04X  ->  key %04X   (bytes %02X %02X)" %
          (seed, variant, key, key >> 8, key & 0xFF))
    if args.emulate:
        ek = emulate_dll(args.emulate, seed, variant)
        ok = "OK" if ek == key else "MISMATCH"
        print("  DLL emulation: %04X  [%s]" % (ek, ok))


if __name__ == "__main__":
    main()
