# Ford SIM29 (`7M51BBC`) Map Pack

Generated from [`../re/cal_map.tsv`](../re/cal_map.tsv), [`../re/symbols/*.tsv`](../re/symbols/), and all 6 verified factory `.bin` dumps using [`../scripts/build_mappack.py`](../scripts/build_mappack.py).

## Files

- **`sim29_7M51BBC.xdf`** — TunerPro RT 1.60 definition for any **512 KB Ford SIM29 `.bin`** image (calibration at file offsets `0x70000–0x7FFFF` = CPU `0xF0000–0xFFFFF`, 2,808 items across 29 categories, XML-verified, every description ≤ 1,000 ASCII chars for TunerPro RT compatibility).
- **`sim29_7M51BBC.json`** — Machine-readable catalog with CPU addresses, file offsets, dimensions, axes, reader functions, subsystem categories, Level-2/Level-3 safety flags, and cross-variant diff tags (`8U1LAB` Morgan 4/4, `7M51BGA` MY2008.25, `7M51AZB`, `7U1LBA` Caterham, `7M51BBB`).

## Safety & Checksums

- **DO NOT EDIT (`DO NOT EDIT (Level-3 WDM)` category):** Level-3 watchdog Q/A self-test arrays, expected answers (`0xF57BC–0xF57CF`), and 6 decoy maps (`0xF753A`, `0xF9230`, `0xF9470`, `0xF9D80`, `0xFE95E`, `0xFECCE`). Editing any of these causes WDM resets and permanent injector cutoff.
- **Level-2 Torque Monitor (`0xF3F00–0xF3F62`, `0xFF542–0xFF7DE`):** Covered by the additive Level-2 calibration checksum at **`0xF3FFC`** (`file 0x73FFC`).
- **Always recompute all checksums after editing:**
  ```bash
  python3 sim29/scripts/sim29_cks.py fix my_edited.bin
  python3 sim29/scripts/sim29_cks.py verify my_edited.bin
  ```
- **Rebuild map pack after symbol/cal edits:**
  ```bash
  python3 sim29/scripts/build_cal_map.py sim29/re/cal_map.tsv --json sim29/re/cal_map.json
  python3 sim29/scripts/build_mappack.py
  ```
