# AGENTS.md — siemens-c16x-re

Shared reverse-engineering monorepo for **Siemens VDO C166/C167** engine ECUs (**Opel Simtec 75** and **Ford SIM29**).

## Hard Rules

- **Zero PII ever:** Never commit vehicle VINs, Car Pass / immobiliser codes, per-ECU `$27` seed/key pairs, personal vehicle logs, or personal ECU backups here. Keep personal/car-specific notes in the private vehicle repo (`../EHUConnect`).
- **No duplication:** Put shared C166/C167 Ghidra scripts in `common/ghidra_scripts/` (symlinked into `<ecu>/re/ghidra_scripts`) and cross-ECU tooling/notes in `common/` or `compare/`.
- **Evidence in TSVs, not only prose:** Put RE findings in `<ecu>/re/symbols/*.tsv` (one row per address: `kind addr name comment confidence`) and prove claims against disassembly. Rename wrong names rather than excusing them in comments.
- **No agent auto-memory:** Put lasting RE facts and workflow notes in this repo, never in an agent's private memory directory.
- **Custom ECU program safety (`simtec75/program/`):** Follow [simtec75/custom/INVARIANTS.md §5](simtec75/custom/INVARIANTS.md) on every edit (MISRA/EGAS-style saturating math, zero-div guards, live-knob clamping, limp-mode stand-down, zero odd-word ops, and full `tools.simtec_emu.test_emu` + `simulate_idle.py stress` pass before building or flashing).

## Key Starting Points

- **Simtec 75 (complete):** `simtec75/re/SUMMARY.md` · `simtec75/re/README.md` · `simtec75/custom/README.md` · `simtec75/docs/FLASHING.md` · `simtec75/mappack/` · `simtec75/forum_z18_o7581/` · `simtec75/tools/` (`simtec_flash`, `ecu_log`, `simtec_cks`, `simtec_seedkey`, `simtec_maps`, `simtec_immo`, `dpid_decode`, `sps_utl`, `simtec_vis`)
- **Ford SIM29 (complete):** `sim29/re/SUMMARY.md` · `sim29/README.md` · `sim29/mappack/` · `sim29/scripts/` (`sim29_cks.py`, `sim29_maps.py`, `cal_variants.py`, `build_cal_map.py`, `build_mappack.py`, `check_wave.py`) · `sim29/dumps/README.md`
- **Shared Siemens C16x platform:** `common/platform/README.md`
- **Cross-ECU comparison:** `compare/SIMTEC75_VS_SIM29.md` · `compare/README.md` · `python3 compare/scripts/match_structural.py`
