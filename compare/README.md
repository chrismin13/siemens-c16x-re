# Cross-ECU Comparisons: Opel Simtec 75 vs Ford SIM29

Both engines are ~1.6L naturally aspirated 115 PS / 155 Nm dual-VVT four-cylinders controlled by sibling **Siemens VDO C166/C167** 512 KB ECUs. Comparing them lets us see how Ford (Focus Mk2, Caterham, Morgan) vs Opel/GM (Astra-H Z16XER) implemented and calibrated:

- Pedal-to-torque mapping & standstill/moving transitions
- Load-change damping (tip-in / tip-out / backlash / rev hang)
- Dual-VVT cam targets (intake/exhaust overlap & internal EGR below 2000 rpm)
- Spark advance & transient knock retard
- Idle control (cold start, anti-stall floor, disengaged I-term wind-up)
- Fuel-cut delay, re-entry, and wall-film transient fueling

## Tools

- [`scripts/match_functions.py`](scripts/match_functions.py) — matches named Simtec 75 functions (`simtec75/re/symbols/*.tsv` + `O758301C.BIN`) against SIM29 (`sim29/dumps/7M51BBC.bin`) by exact machine-code blocks.
