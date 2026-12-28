# siemens-c16x-re

Reverse-engineering monorepo for **Siemens VDO Infineon C166/C167** automotive engine control units, focused on understanding and comparing sibling dual-VVT naturally aspirated 1.6L platforms:

- **Opel / GM Simtec 75 (`simtec75/`)** — Astra-H `Z16XER` (115 PS, 155 Nm, 1598 cc, `O758301C` + `SA58300A` + GlobalTIS SPS calibrations, 1,643 named functions, complete TunerPro XDF & JSON map pack).
- **Ford SIM29 (`sim29/`)** — Focus Mk2 / C-Max / Caterham / Morgan `1.6 Ti-VCT Sigma` (`HXDA`/`HXDB`, 115 PS, 155 Nm, 1596 cc, 6 verified factory `.PHF`/`.bin` dumps).

## Repository Layout

| Path | Purpose |
|---|---|
| [`common/ghidra_scripts/`](common/ghidra_scripts/) | Shared headless Ghidra Java scripts for C166/C167 analysis (`ApplySymbols`, `DumpAll`, `Inventory`, `Dec`, `Dis`, `Callers`, `RefsTo`, `Grep`, `Stats`) |
| [`common/platform/README.md`](common/platform/README.md) | Shared Siemens VDO C16x hardware, bootloader marker, CRC-16, and driver-ASIC notes |
| [`simtec75/re/`](simtec75/re/README.md) | Complete Simtec 75 reverse-engineering workspace (`SUMMARY.md`, `notes/`, `symbols/`, `decomp/`, `cal_map.tsv`, `functions.tsv`) |
| [`simtec75/sps/`](simtec75/sps/) | Stock factory GM GlobalTIS Simtec 75 binaries (`O758301C.BIN`, `O758101C.BIN`, 10 `.dr` calibrations) |
| [`simtec75/mappack/`](simtec75/mappack/) | Generated Simtec 75 `O7583` map pack (`simtec75_O7583.json`, `simtec75_O7583.xdf`) |
| [`sim29/`](sim29/README.md) | Ford 1.6 Ti-VCT SIM29 factory dumps (`dumps/`, `.PHF` decoder) and RE workspace (`re/`) |
| [`compare/`](compare/README.md) | Cross-ECU code & calibration comparisons (`Simtec 75` vs `SIM29`) |

## Policy: Zero PII / Zero Proprietary Dealer Binaries

This repository is kept **strictly free of personally identifiable information** (no vehicle VINs, no Car Pass / immobiliser codes, no per-ECU `$27` seed/key pairs, no private drive logs or personal backups) and free of proprietary dealer binaries (such as `DllSecurity.dll`).
