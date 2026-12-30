# Ford 1.6 Ti-VCT Sigma — Siemens SIM29 Reference Dumps

Factory ECU dumps for the **Ford 1.6L Duratec Ti-VCT (Sigma)** (`HXDA`/`HXDB`/`SIDA`, 115 PS, dual VVT) running the **Siemens VDO SIM29** ECU, downloaded as a reference to compare against the Opel Astra-H `Z16XER` **Siemens VDO Simtec 75** (`O758301C` / `SA58300A`).

## Why SIM29 Is the Direct Twin of Simtec 75

| Attribute | Opel Astra-H `Z16XER` (2007) | Ford Focus Mk2 `HXDA/HXDB` (2004–2010) |
|---|---|---|
| Engine | 1598 cc, 79.0 × 81.5 mm, 10.8:1, NA dual-VVT | 1596 cc, 79.0 × 81.4 mm, 11.0:1, NA dual-VVT |
| Output | 115 PS @ 6000 rpm, 155 Nm @ 4000 rpm | 115 PS @ 6000 rpm, 155 Nm @ 4150 rpm |
| ECU | Siemens VDO **Simtec 75** | Siemens VDO **SIM29** |
| CPU | Infineon C166/C167 core | Infineon SAK-C167 (C166 core) |
| Flash | 512 KB (`AM29F400BB`) | 512 KB (`AM29F400BB`) |
| Program size | 384 KB (`0x80000–0xDFFFF`) | 384 KB (flash `0x10000–0x6FFFF` / CPU `0x90000–0xEFFFF`) |
| Calibration | 60 KB (`0x70000–0x7EFFF`) | 64 KB (flash `0x70000–0x7FFFF` / CPU `0xF0000–0xFFFFF`) |
| O2 sensors | 2 (single bank) | 2 (single bank on 2006+ `7M51*` / `7U1L*` / `8U1L*`) |

*(Later Ford 1.6 Ti-VCT models moved to Siemens **EMS2101/EMS2102** [still C167, 1 MB flash, Fiesta Mk7 120 PS] and then Continental **EMS2204** [TriCore TC1738, Focus Mk3].)*

## Source & Files Included

Downloaded on 2026-12-28 from the public ELMConfig / Ford Focus Mk2 calibration mirror at `http://tune-space.com/index.php?p=ford_focus2` (the original `civil.iffc.ru` links on `wiki.ucdsys.org` redirect away, while `tune-space.com/download_file.php?filename=<ID>` serves the original `.zip` archives directly).

All 6 files below are **2-O2-sensor (single-bank)** manual-transmission calibrations, decoded from `.PHF` to raw 512 KB `.bin` with [`phf_to_bin.py`](phf_to_bin.py) (every Intel HEX record checksum verified):

| File | Ford PN | Mask | Date | Application | Format |
|---|---|---|---|---|---|
| `7M51AZB` | `7M51-12A650-AZB` | `F19H10` | 2007-04-12 | Focus Mk2 / C-Max 1.6 Ti-VCT 115 PS (4-1) | `.PHF` + `.bin` |
| `7M51BBB` | `7M51-12A650-BBB` | `F19I00` | — | Focus Mk2 / C-Max 1.6 Ti-VCT 115 PS (raw BIN w/o VID) | `.bin` |
| `7M51BBC` | `7M51-12A650-BBC` | `F19J00` | 2008-03-17 | Focus Mk2 / C-Max 1.6 Ti-VCT 115 PS (mech. thermostat) | `.PHF` + `.bin` |
| `7M51BGA` | `7M51-12A650-BGA` | `F19K00` | 2008-05-23 | Focus Mk2.5 MY2008.25 1.6 Ti-VCT 115 PS | `.PHF` + `.bin` |
| `7U1LBA` | `7U1L-12A650-BA` | `F19H00` | 2007-04-18 | **Caterham** MY2007 1.6 Ti-VCT 115 PS | `.PHF` + `.bin` |
| `8U1LAB` | `8U1L-12A650-AB` | `F19J00` | 2010-12-02 | **Morgan 4/4** 1.6 Ti-VCT 112 PS (MT75) | `.PHF` + `.bin` |

### Alignment & Cross-Variant Checks

- **`7M51BBB.bin` (raw flash dump) vs `7M51BBC.bin` (decoded `.PHF`):** 65,518 / 65,536 calibration bytes match identically; only the ID strings (`BBB`/`I` → `BBC`/`J`), 16-bit cal checksum at `0x7F7F0`, and the bootloader's 4-byte programming-complete markers (`90 48 24 42` at `0x10000`, `42 24 48 90` at `0x7FFF0`) differ. This confirms exact address alignment of `phf_to_bin.py`.
- **`7M51BBC` (Focus) vs `8U1LAB` (Morgan 4/4):** **393,216 / 393,216 identical program bytes** (`MASK F19J00`), differing in 1,144 calibration bytes.
- **`7M51BBC` vs `7M51BGA` (MY2008.25 Focus):** 18 program bytes differ, 1,911 calibration bytes differ.
- **`7M51AZB` (Focus) vs `7U1LBA` (Caterham):** 6,127 program bytes differ, 592 calibration bytes differ.

## Overlap with Simtec 75 (`O758301C.BIN`)

Full disassembly reverse engineering of `7M51BBC.bin` ([`../re/SUMMARY.md`](../re/SUMMARY.md)) and structural matching (`compare/scripts/match_structural.py`) confirm both ECUs descend from the same Siemens VDO C166/C167 Tasking-C codebase:

- **Math & map-lookup library (`0xA3002–0xA4EF6` ↔ `0x9738C–0x9911C`):** 78 of 133 functions match instruction-for-instruction (`1.000`).
- **Safety, watchdog & OS core:** Exact clones of `sys_wdm_answer_0..3` (`0e79a0–0e7dcc`), `sys_time32_read` (`0x96634` ↔ `0xE8890`), `sys_rstcnt_*` (`0x99B34/5C` ↔ `0xE794C/74`), Level-2 additive checksum (`0x73EDC` ↔ `0xF3FFC`), and Level-3 WDM Q/A self-test (`0c7344` ↔ `0cc5ba`).
- **Full cross-ECU comparison:** See [`../../compare/SIMTEC75_VS_SIM29.md`](../../compare/SIMTEC75_VS_SIM29.md).
