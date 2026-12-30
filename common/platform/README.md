# Shared Siemens VDO C166/C167 ECU Platform Notes

Common hardware, flash, bootloader, and low-level firmware traits verified across **Opel Simtec 75** (`O758301C`) and **Ford SIM29** (`7M51BBC` / `7M51BBB` / `7M51BGA` / `7U1LBA` / `8U1LAB`).

## 1. Hardware & Flash Memory Layout

Both ECUs use an **Infineon C166/C167** 16-bit microcontroller paired with a **512 KB `AM29F400BB`** external flash chip:

| Region | Simtec 75 (`O758301C` + `SA58300A`) | Ford SIM29 (`7M51BBC` / `F19J00`) |
|---|---|---|
| Primary bootloader | Flash `0x00000–0x0FFFF` (64 KB, CPU `0x00000`/`0x80000`) | Flash `0x00000–0x0FFFF` (64 KB, CPU `0x80000–0x8FFFF`) |
| Application program | 384 KB (`0x80000–0xDFFFF` in Ghidra / `0x90010` header) | 384 KB (flash `0x10000–0x6FFFF`, CPU `0x90000–0xEFFFF`) |
| Calibration block | 60 KB (`0x70000–0x7EFEF`) | 64 KB (flash `0x70000–0x7FFFF`, CPU `0xF0000–0xFFFFF`; VID at `0x7F800–0x7FFEF`) |

## 2. Identical Bootloader Presence Markers & CRC-16 Block Table

- **Programming-complete markers:** Both ECUs write the exact same 4-byte sentinel pair when flashing finishes:
  - Program start (`flash 0x10000` / `0x90000`): `90 48 24 42`
  - Calibration end (`0x7EFF0` in Simtec 75, `0x7FFF0` in SIM29): `42 24 48 90`
- **Program CRC-16 block record at `0x90010`:** Both store `<crc16_le> <range_count_le16> <n × (start32_le, end32_le)>` at `0x90010`:
  - Simtec 75 `O758301C`: 6 ranges.
  - SIM29 `7M51BBC`: 7 ranges (`0x090200–0x090257`, `0x090290–0x09FFFF`, `0x0A0000–0x0AFFFF`, `0x0B0000–0x0BFFFF`, `0x0C0000–0x0CFFFF`, `0x0D0000–0x0DF799`, `0x0E3026–0x0EFFFF`).

## 3. Shared Codebase & Structural Matches

Full disassembly reverse engineering of both ECUs (**1,643** functions in Simtec 75; **1,982** in Ford SIM29) and structural 3-gram matching (`python3 compare/scripts/match_structural.py`) confirm they descend from the same Siemens VDO C166/C167 Tasking-C codebase:

- **Math & map-lookup library (`0xA3002–0xA4EF6` ↔ `0x9738C–0x9911C`):** **78 of 133** functions match instruction-for-instruction (`1.000`), differing only in `DPP0` restore (`0x1C` vs `0x3C`) and split-axis scratch RAM (`0xCC45–47`/`0xE780–82` vs `0xF411–13`/`0xF718–1A`).
- **Safety, watchdog & OS core:** Exact clones of `sys_wdm_answer_0..3` (`0e79a0–0e7dcc`), `sys_time32_read` (`0x96634` ↔ `0xE8890`), `sys_rstcnt_*` (`0x99B34/5C` ↔ `0xE794C/74`), Level-2 ROM additive checksum (`0xA5A5A5A5` seed, `0x73EDC` ↔ `0xF3FFC`), and Level-3 WDM Q/A self-test (`0c7344` ↔ `0cc5ba`).
- **Engine control & calibration comparison:** See [`../../compare/SIMTEC75_VS_SIM29.md`](../../compare/SIMTEC75_VS_SIM29.md) for the complete side-by-side comparison of pedal maps, damping, dual-VVT, MAF vs MAP air charge, spark, idle/anti-stall, and monitors.
