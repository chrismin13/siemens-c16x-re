# Simtec 75 `$27` seed→key — source material

`DllSecurity.dll` is the GM/TIS2000 Security-Access DLL that computes the seed→key used by
*Security Access (Enable Programming)*. The seed→key algorithm (Simtec 75 = variant `0x0A`) was
reversed out of it; see `../notes/15_boot.md` and the tool `tools/simtec_seedkey.py`.

## Provenance
- Analysed from GM TIS2000's `cosids/bin/DllSecurity.dll` (the proprietary DLL binary is not redistributed in this repository).
- PE32 i386 DLL, 13824 bytes, COM/ActiveX in-proc server.
- Export of interest: `?SetSeedAndGetKey@CSecurity@@QAEJGGPAG@Z`
  = `long CSecurity::SetSeedAndGetKey(unsigned short seed, unsigned short variant, unsigned short *key)`.

## What it is
A table-driven opcode VM. `variant` picks a 13-byte row (row = `variant & 0xFF`; `variant>>8 == 3`
selects a second table) of four 3-byte micro-ops `[opcode][operand:BE16]` applied to a running
16-bit value seeded with `seed`. The internal worker is at RVA `0x10e2`; the exported wrapper at
`0x1589` just adds an SEH frame and a null-pointer check.

## Reproduce / verify
```
# pure-python closed form (no deps) — example seed:
python3 -m tools.simtec_seedkey 0x1234

# re-derive a variant from a known (seed, key) pair (needs unicorn + pefile + local DllSecurity.dll):
python3 -m tools.simtec_seedkey --find-variant <SEED> <KEY> --dll /path/to/DllSecurity.dll

# re-run the real DLL under Unicorn and compare to the pure-python result:
python3 -m tools.simtec_seedkey 0x1234 --emulate /path/to/DllSecurity.dll
```
The pure-python VM is byte-exact identical to the DLL over all 65536 seeds (variant `0x0A`).
