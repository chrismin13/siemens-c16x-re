# siemens-c16x-re

Reverse-engineering monorepo for **Siemens VDO Infineon C166/C167** automotive engine control units, focused on understanding and comparing sibling dual-VVT naturally aspirated 1.6L platforms:

- **Opel / GM Simtec 75 (`simtec75/`)** — Astra-H `Z16XER` (115 PS, 155 Nm, 1598 cc, `O758301C` + `SA58300A` + GlobalTIS SPS calibrations, 1,643 named functions, complete TunerPro XDF & JSON map pack).
- **Ford SIM29 (`sim29/`)** — Focus Mk2 / C-Max / Caterham / Morgan `1.6 Ti-VCT Sigma` (`HXDA`/`HXDB`, 115 PS, 155 Nm, 1596 cc, 6 verified factory `.PHF`/`.bin` dumps, **1,982 named functions**, 97.3% cal attribution, 4-checksum fixer, complete TunerPro XDF & JSON map pack).

## Repository Layout

| Path | Purpose |
|---|---|
| [`common/ghidra_scripts/`](common/ghidra_scripts/) | Shared headless Ghidra Java scripts for C166/C167 analysis (`ApplySymbols`, `DumpAll`, `Inventory`, `Dec`, `Dis`, `Callers`, `RefsTo`, `Grep`, `Stats`) |
| [`common/opcom.py`](common/opcom.py) | Symlink to [`../opcom-linux`](../opcom-linux/) standalone Linux OP-COM USB V2 transport (`pip install -e ../opcom-linux` also supported) |
| [`common/platform/README.md`](common/platform/README.md) | Shared Siemens VDO C16x hardware, bootloader marker, CRC-16, and driver-ASIC notes |
| [`simtec75/re/`](simtec75/re/README.md) | Complete Simtec 75 reverse-engineering workspace (`SUMMARY.md`, `notes/`, `symbols/`, `decomp/`, `cal_map.tsv`, `functions.tsv`) |
| [`simtec75/sps/`](simtec75/sps/) | Stock factory GM GlobalTIS Simtec 75 binaries (`O758301C.BIN`, `O758101C.BIN`, 10 `.dr` calibrations) |
| [`simtec75/forum_z18_o7581/`](simtec75/forum_z18_o7581/README.md) | Public NefMoto full 512 KB Z18XER (`O7581`) dump supplying the 64 KB boot / flash kernel |
| [`simtec75/mappack/`](simtec75/mappack/) | Generated Simtec 75 `O7583` map pack (`simtec75_O7583.json`, `simtec75_O7583.xdf`) |
| [`simtec75/explain/`](simtec75/explain/README.md) | Plain-language calibration explanations, diagrams, and per-version drive notes |
| [`simtec75/program/`](simtec75/program/README.md) | Custom C166 program patches (`p2`, separate experimental track) and build script |
| [`simtec75/custom/`](simtec75/custom/README.md) | Road-tested `Z16XER` (`SA58300A`) driveability calibrations (`v1`–`v10` for 96 °C thermostat + **`v10_stock_tstat`** for factory 105 °C thermostat), deterministic builder (`build.py`), diffs, and charts |
| [`simtec75/tools/`](simtec75/tools/) | Complete Simtec 75 toolchain: `simtec_flash` (OBD flasher + bootloader simulator), `simtec_mappack` (JSON/XDF builder + browser viewer), `simtec_emu` (C166 CPU emulator & assembler), `ecu_log.py`, `simtec_cks.py`, `simtec_seedkey.py`, `simtec_maps.py`, `simtec_immo.py`, `dpid_decode.py`, `sps_utl.py`, `simtec_vis.py`, `keep_awake.py` |
| [`simtec75/docs/`](simtec75/docs/FLASHING.md) | Simtec 75 reading/logging/flashing guide ([`FLASHING.md`](simtec75/docs/FLASHING.md)) and bench wiring/BSL guide ([`BENCH.md`](simtec75/docs/BENCH.md)) |
| [`sim29/`](sim29/README.md) | Complete Ford 1.6 Ti-VCT SIM29 RE workspace (`SUMMARY.md`, `notes/`, `symbols/`, `cal_map.tsv`, `decomp/`), 6 factory dumps (`dumps/`), tools (`sim29_cks.py`, `sim29_maps.py`, `cal_variants.py`, `build_mappack.py`), and TunerPro `.xdf`/`.json` map pack (`mappack/`) |
| [`compare/`](compare/README.md) | Cross-ECU engineering & calibration comparison ([`SIMTEC75_VS_SIM29.md`](compare/SIMTEC75_VS_SIM29.md)) + byte & structural matchers |

## Related Repositories & Web Tools

| Project | Description | Links |
|---|---|---|
| **opcom-linux** | Zero-dep Linux OP-COM USB V2 driver, ISO-TP/KWP, `KeepAwake`, capture decoders | [GitHub](https://github.com/chrismin13/opcom-linux) |
| **opel-astra-h-re** | Opel Astra-H GID/CID Delta (V850 RE, custom BC, Doom, emulator, flasher) & CIM (`M:10.62` HCS12 RE) | [GitHub](https://github.com/chrismin13/opel-astra-h-re) |
| **gm-oem-archives** | GlobalTIS SPS, Tech2, and GlobalTIS archives + Python query/disassembly tools | [GitHub](https://github.com/chrismin13/gm-oem-archives) |
| **TIS2000 Web** | Interactive Opel/Vauxhall TIS2000 wiring diagrams, field remedies, REST API & MCP | [tis2000.chrismin13.com](https://tis2000.chrismin13.com) · [Tangled](https://tangled.org/chrismin13.com/tis2000) |
| **OpelEPC Web** | Interactive Opel EPC 4 parts catalog, REST API & MCP | [opelepc.chrismin13.com](https://opelepc.chrismin13.com) · [Tangled](https://tangled.org/chrismin13.com/opelepc) |

## Policy: Zero Owner PII / Zero Proprietary Dealer Binaries

This repository is kept **strictly free of owner personally identifiable information** (no owner vehicle VIN, no owner Car Pass / immobiliser code, no owner ECU `$27` seed/key pair, no private drive logs or personal backups) and free of proprietary dealer binaries (such as `DllSecurity.dll`). The third-party `simtec75/forum_z18_o7581/` dump is already public NefMoto research material.
