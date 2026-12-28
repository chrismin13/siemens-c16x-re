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

## 3. Shared Low-Level Machine Code (Byte-for-Byte Matches)

Direct 16-byte/32-byte machine-code matching (`python3 compare/scripts/match_functions.py`) finds **2,118 identical 32-byte blocks** across **32 named Simtec 75 functions**, proving shared Siemens VDO C166/C167 driver & diagnostic libraries:

- **SPI output-driver ASIC (`odrvA`):** `io_odrvA_frame` (`0x9466C` ↔ `0x98680`), `io_odrvA_init` (`0x94404` ↔ `0x9873A`), `io_odrvA_diag_decode` (`0x94DB4` ↔ `0x98F34`), `io_odrvA_cfg_check1` (`0x94E96` ↔ `0x9909C`)
- **ADC & crank capture:** `io_adc_init` (`0x94000` ↔ `0x979C8`), `io_adc_mux_step` (`0x94174` ↔ `0x98438`), `io_ubatt_eval` (`0x941FE` ↔ `0x984C2`), `crk_capture_init` (`0x942C8` ↔ `0x98540`), `crk_capture_stop` (`0x94396` ↔ `0x9859C`)
- **CAN / KWP diagnostic core:** `diag_response_build` (`0x8A566` ↔ `0xE7B22`), `diag_session_init` (`0x8A6D2` ↔ `0xE7C84`), `diag_session_reset` (`0x8A71A` ↔ `0xE7CCC`), `diag_block_xfer` (`0x8A802` ↔ `0xE7DB8`), `diag_svc_1a_boot` (`0x8A86A` ↔ `0xE7E1C`), `can_decode_id` (`0x8A460` ↔ `0xE7A22`)

Higher-level engine-control functions differ in immediate RAM/cal operands because SIM29 places calibration at `0xF0000–0xFFFFF` (vs Simtec 75 `0x70000–0x7FFFF`), so matching torque/VVT/spark/damping routines uses structural/control-flow matching and Ghidra analysis.
