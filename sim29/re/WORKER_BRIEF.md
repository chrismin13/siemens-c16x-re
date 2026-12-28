# Worker brief: reverse-engineering one address range of the Ford SIM29 (`7M51BBC`) program

You are reverse-engineering the **Ford 1.6L Duratec Ti-VCT (Sigma)** Siemens VDO **SIM29** ECU firmware:
Infineon SAK-C167 (C166 core), Tasking C, `7M51BBC.bin` (`7M51-12A650-BBC`, `MASK F19J00`, 2008-03-17, Focus Mk2 / C-Max 115 PS manual, dual VVT, 2 O2 sensors).
Reference sibling: Opel Astra-H `Z16XER` Siemens VDO **Simtec 75** (`simtec75/re/SUMMARY.md`, `simtec75/re/symbols/*.tsv`).

Do the work yourself. Do not start subagents, do not commit to git, and do not edit files other than your assigned output files.

## Read first
1. `sim29/README.md` and `sim29/dumps/README.md`: memory map and 6 factory variants (`7M51BBC`, `8U1LAB` Morgan 4/4, `7M51BGA`, `7M51AZB`, `7U1LBA` Caterham, `7M51BBB`).
2. `sim29/re/notes/01_lib.md` and `sim29/re/symbols/01_lib.tsv`: the math/map lookup library (already named in `decomp/`).
3. `sim29/re/notes/02_sys.md` and `sim29/re/symbols/02_sys.tsv`: OS, scheduler, task table, soft timers, vectors, CAN IDs.
4. `compare/sim29_s75_matches.tsv`: structural matches against already-named Simtec 75 functions (verify every match against disassembly before trusting!).

## Memory map & C166 conventions (`7M51BBC.bin`)
- **Flash `0x00000..0x7FFFF` → CPU `0x80000..0xFFFFF`**:
  - `0x80000..0x8FFFF`: bootloader (`0xFF` in service updates).
  - `0x90000..0xEFFFF`: application program (384 KB). `0x90000..0x93FFF` is program page 0 (CRC headers, L2 checksum table, CAN IDs, scheduler tables, map descriptors).
  - `0xF0000..0xFFFFF`: calibration (64 KB; VID at `0xFF800..0xFFFEF`, main cal CRC at `0xFF7F0`, L2 cal sum at `0xF3FFC`).
- **Default DPP registers:**
  - `DPP0 = 0x3C` → 16-bit `0x0000..0x3FFF` = calibration `0xF0000..0xF3FFF`.
  - `DPP1 = 0x24` → 16-bit `0x4000..0x7FFF` = program page 0 `0x90000..0x93FFF` (map descriptors passed as `R12 = 0x4xxx..0x7xxx` → physical `0x90000 + (x & 0x3FFF)`).
  - `DPP2 = 0x02` (or `0x01`/`0x17` external RAM — check disassembly for `EXTP`/`DPP2`).
  - `DPP3 = 0x03` → 16-bit `0xC000..0xFFFF` = RAM `0x0C000..0x0EFFF` + SFRs `0x0F000..0x0FFFF` (bit-addressable `0xFD00..0xFDFF`).
- **Split-map calls:** take `(offset14, page)` in `R12, R13`: page `0x3C` = `0xF0000`, `0x3D` = `0xF4000`, `0x3E` = `0xF8000`, `0x3F` = `0xFC000`. Physical = `page * 0x4000 + (offset & 0x3FFF)`.
- **Tasking C166 calling convention:** args in `R12..R15` (and stack), return in `R4` (32-bit in `R4:R5`). Always verify the disassembly at the bottom of `sim29/re/decomp/<entry>.c`, as Ghidra's C166 decompiler sometimes misses register args or DPP pages.
- **Temperatures:** coolant, intake, ambient are typically raw × 0.75 − 48 °C (verify from axis values).

## Tools
- `sim29/re/decomp/<entry>.c`: decompiled C + full disassembly for every function.
- `sim29/re/functions.tsv`: callers, callees, data refs (`addr:R/W/D`) for every function.
- `python3 sim29/scripts/sim29_maps.py <kind> <desc_or_addr>`: dump any map descriptor or split map from `7M51BBC.bin` (or `--bin sim29/dumps/8U1LAB.bin` to compare Morgan vs Focus!).
- `python3 sim29/scripts/cal_variants.py`: see which calibration bytes differ across Focus, Morgan 4/4, Caterham, and MY2008.25!
- `sim29/re/ghq.sh <worker-id> <Script.java> args`: read-only Ghidra query (`RefsTo.java`, `Callers.java`, `Dis.java`, `Dec.java`).
- Cross-check homologous routines in `simtec75/re/decomp/` and `simtec75/re/notes/` when `compare/sim29_s75_matches.tsv` shows a match!

## Naming conventions (identical to Simtec 75)
Lower_snake with subsystem prefix:
`sys_`, `lib_`, `io_`, `can_`, `diag_`, `obd_`, `nvm_`, `crk_`, `air_`, `thr_`, `tq_`, `idle_`, `fuel_`, `lam_`, `ign_`, `knk_`, `cam_`, `cat_`, `cool_`, `ac_`, `imm_`, `cru_`, `evap_`, `misf_`, `drv_`, `sens_`, `mon_`.
RAM variables: `v_<name>`, cal scalars: `c_<name>`, maps: `m_<name>` (descriptor at `9xxxx`; data at `fxxxx` gets `_data` suffix).
Markers at end of comment: `; inferred: ...`, `; unknown: ...`, `[unused]`, `[s8]`, `[s16]`.
Confidence: `high` (reader/writer & effect proven in disassembly), `med` (role proven, detail open), `low` (tentative).

## Deliverables (only these two files)
1. `sim29/re/symbols/<NN>_<range>.tsv`: header `kind\taddr\tname\tcomment\tconfidence`.
   - `func`: 6 hex digits (`0df3e2`), `ram`: 5 hex digits (`0e4be`), `cal`/`map`: 5 hex digits physical (`f0538` or `921a4`).
   - Every function in your range gets a row. One row per address, unique names.
   - Verify with `python3 sim29/scripts/check_wave.py sim29/re/symbols/<NN>_<range>.tsv`.
2. `sim29/re/notes/<NN>_<range>.md`:
   - Modules found (address spans, purpose)
   - Per-function table (addr, name, 1-line description, key RAM/cal, Simtec 75 counterpart if matched)
   - Key calibration items & dumped values (especially Focus vs Morgan/Caterham differences, and comparisons to Simtec 75 `Z16XER`)
   - Safety/monitoring/driveability highlights & open questions.
