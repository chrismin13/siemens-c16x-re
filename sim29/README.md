# Ford 1.6 Ti-VCT Sigma — Siemens SIM29 Workspace

Reverse-engineering workspace for the **Ford Focus Mk2 / C-Max / Caterham / Morgan 1.6L Duratec Ti-VCT Sigma** (`HXDA`/`HXDB`, 115 PS, dual VVT) running **Siemens VDO SIM29** (Infineon SAK-C167, 512 KB `AM29F400BB`).

## Layout

- [`dumps/`](dumps/README.md) — 6 verified factory dumps (`.PHF` originals + decoded 512 KB `.bin` images + [`phf_to_bin.py`](dumps/phf_to_bin.py) + `SHA256SUMS.txt`).
  - Primary analysis target: **`7M51BBC.bin`** (`7M51-12A650-BBC`, `MASK F19J00`, 2008-03-17, Focus Mk2 1.6 Ti-VCT 115 PS, 2 O2 sensors).
  - Calibration-diff companions: **`8U1LAB.bin`** (Morgan 4/4, 0 program byte diffs vs `7M51BBC`, 1,144 cal byte diffs), **`7M51BGA.bin`** (MY2008.25 Focus, 18 program diffs, 1,911 cal diffs), **`7U1LBA.bin`** (Caterham MY2007 vs `7M51AZB`, 592 cal diffs).
- `re/` — Ghidra RE workspace (shares `../../common/ghidra_scripts` via symlink):
  - `symbols/` — TSV symbol tables (`kind addr name comment confidence`)
  - `notes/` — subsystem write-ups
  - `decomp/` — decompiled C + disassembly dumps from Ghidra
  - `ghq.sh` — parallel read-only Ghidra script runner (project at `~/Code/ghidra/sim29/proj`)

## Memory Map (`7M51BBC.bin`)

| Flash offset | CPU address | Size | Contents |
|---|---|---|---|
| `0x00000–0x0FFFF` | `0x80000–0x8FFFF` | 64 KB | Primary bootloader (`0xFF` in service updates; not needed for engine-control RE) |
| `0x10000–0x6FFFF` | `0x90000–0xEFFFF` | 384 KB | Application program (`0x90010` CRC block table, `0x90200+` vectors/pointers) |
| `0x70000–0x7F7FC` | `0xF0000–0xFF7FC` | 62 KB | Calibration block (checksum at `0xFF7F0`) |
| `0x7F800–0x7FFEF` | `0xFF800–0xFFFEF` | 2 KB | Per-car VID block (`0xFF` in service updates) |
