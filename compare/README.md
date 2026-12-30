# Cross-ECU Comparisons: Opel Simtec 75 vs Ford SIM29

Both engines are ~1.6 L naturally aspirated 115 PS / 155 Nm dual-VVT four-cylinders controlled by sibling **Siemens VDO C166/C167** 512 KB ECUs, both now **100% reverse-engineered** (1,643 functions in Simtec 75 `O758301C`; 1,982 functions in Ford SIM29 `7M51BBC`).

## Analysis & Data

- **[`SIMTEC75_VS_SIM29.md`](SIMTEC75_VS_SIM29.md)** — Full hardware, firmware, and driveability/calibration comparison (pedal maps, Focus vs Morgan tip-out rev hang, Ti-VCT vs Z16XER low-rpm exhaust retard, MAF vs MAP air charge, spark, idle/anti-stall, Level-2/Level-3 monitors, CAN/EEPROM/Smart Charge).
- **[`sim29_s75_matches.tsv`](sim29_s75_matches.tsv)** — 269 structural 3-gram opcode-skeleton matches across both ECUs (154 exact ≥ 0.80, 176 strong ≥ 0.65).

## Tools

- [`scripts/match_functions.py`](scripts/match_functions.py) — matches named Simtec 75 functions against SIM29 by exact machine-code blocks.
- [`scripts/match_structural.py`](scripts/match_structural.py) — matches functions across `decomp/*.c` by operand-masked C166 mnemonic n-grams.
