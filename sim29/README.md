# Ford 1.6 Ti-VCT Sigma — Siemens SIM29 Workspace

Complete reverse-engineering workspace for the **Ford Focus Mk2 / C-Max / Caterham / Morgan 4/4 1.6L Duratec Ti-VCT Sigma** (`HXDA`/`HXDB`, 115 PS, dual Ti-VCT) running **Siemens VDO SIM29** (Infineon SAK-C167, 512 KB `AM29F400BB`).

**Status: Complete** — all **1,982 functions** (**1,953 high / 29 med / 0 low** confidence; 4,274 total symbol rows, 0 duplicates/errors), **97.3% calibration attribution** (395/395 proven map descriptors, 0 inferred), 4-checksum verifier/fixer, TunerPro `.xdf`/`.json` map pack, and full cross-ECU comparison with Opel Simtec 75 (`Z16XER`).

## Layout

- [`re/SUMMARY.md`](re/SUMMARY.md) — **Start here**: authoritative subsystem index, clock/scheduler rates, checksum/Level-2/Level-3 DO-NOT-EDIT rules, and 6-variant highlights.
- [`dumps/`](dumps/README.md) — 6 verified factory dumps (`.PHF` originals + decoded 512 KB `.bin` images + [`phf_to_bin.py`](dumps/phf_to_bin.py) + `SHA256SUMS.txt`).
  - Primary analysis target: **`7M51BBC.bin`** (`7M51-12A650-BBC`, `MASK F19J00`, 2008-03-17, Focus Mk2 1.6 Ti-VCT 115 PS, 2 O2 sensors).
  - Calibration-diff companions: **`8U1LAB.bin`** (Morgan 4/4, 0 program byte diffs vs `7M51BBC`, 1,144 cal byte diffs), **`7M51BGA.bin`** (MY2008.25 Focus 1 kHz TB swap, 18 program diffs, 1,911 cal diffs), **`7U1LBA.bin`** (Caterham MY2007 cable-throttle vs `7M51AZB`, 592 cal diffs), **`7M51BBB.bin`**.
- [`mappack/`](mappack/README.md) — Generated TunerPro 1.60 [`sim29_7M51BBC.xdf`](mappack/sim29_7M51BBC.xdf) and [`sim29_7M51BBC.json`](mappack/sim29_7M51BBC.json) (2,808 items, 29 categories, Level-3 WDM items segregated under `DO NOT EDIT`).
- [`scripts/`](scripts/) — Standalone SIM29 analysis & map-pack tools:
  - [`sim29_cks.py`](scripts/sim29_cks.py) — verify/fix all 4 checksums (Main Prog CRC-16, Main Cal CRC-16, L2 Prog sum `0x90280`, L2 Cal sum `0xF3FFC`).
  - [`sim29_maps.py`](scripts/sim29_maps.py) — render any descriptor or split map from any 512 KB SIM29 `.bin`.
  - [`cal_variants.py`](scripts/cal_variants.py) — diff contiguous calibration clusters across Focus/Morgan/Caterham/MY2008.25.
  - [`cal_xref.py`](scripts/cal_xref.py) & [`build_cal_map.py`](scripts/build_cal_map.py) — generate `re/cal_map.tsv` & `re/cal_map.json`.
  - [`build_mappack.py`](scripts/build_mappack.py) — generate `mappack/sim29_7M51BBC.{json,xdf}`.
  - [`check_wave.py`](scripts/check_wave.py) — validate TSV format & global uniqueness (`--unique`).
  - [`rebuild_master.sh`](scripts/rebuild_master.sh) — apply `re/symbols/*.tsv` to `~/Code/ghidra/sim29/proj` and re-dump `re/decomp/` + `re/functions.tsv`.
- `re/` — Ghidra RE workspace (`SUMMARY.md`, `symbols/01_lib.tsv..14_0d8.tsv`, `notes/01_lib.md..15_cal_variants.md`, `cal_map.tsv`, `functions.tsv`, `decomp/`, `ghq.sh`).

## Memory Map (`7M51BBC.bin`)

| Flash offset | CPU address | DPP | Size | Contents |
|---|---|---|---|---|
| `0x00000–0x0FFFF` | `0x80000–0x8FFFF` | — | 64 KB | Primary bootloader (`0xFF` in service updates) |
| `0x10000–0x6FFFF` | `0x90000–0xEFFFF` | `DPP1=0x24` (`0x90000–0x93FFF`) | 384 KB | Application program (`0x90010` CRC table, `0x90280` L2 sums, `0x90736–0x909AE` scheduler, `0x90F7E–0x93FF4` map descriptors) |
| `0x70000–0x7F7FC` | `0xF0000–0xFF7FC` | `DPP0=0x3C` (`0xF0000–0xF3FFF`), `DPP2=0x3F` (`0xFC000–0xFFFFF`) | 62 KB | Calibration block (L2 cal sum at `0xF3FFC`, main CRC-16 at `0xFF7F0`) |
| `0x7F800–0x7FFEF` | `0xFF800–0xFFFEF` | `DPP2=0x3F` (CS2 RAM-overlaid) | 2 KB | Per-car Ford VID block (1,814 B copied by `099c20`) |
