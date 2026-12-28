# Simtec 75 (O758301C + SA58300A) reverse-engineering workspace

The goal is to name and understand as much of the engine ECU firmware as possible. That gives the knowledge needed
before any calibration edit is ever made (see `docs/ECU_SIMTEC75.md`). It also gives a complete map of what such an
edit would and would not touch. The analysis here is read-only; actually flashing the ECU is a separate, cautious step
(owner reopened the write path on 2026-12-12 — see `docs/ECU_SIMTEC75.md` §6). The checksum fix-up (`tools/simtec_cks`)
and the `$27` seed→key (`tools/simtec_seedkey`, GM variant `0x0A`, see `notes/15_boot.md`) are both solved;
still needed are a verified backup, a C167 BSL bench-recovery path, and explicit go-ahead.
The immobiliser (storage, the HS-CAN `0x480`/`0x488`/`0x490` protocol, the Car Pass check and the `$AE 6E` reset, what
a spare ECU needs, and what the dealer tools contain) is in `notes/16_immobiliser.md`, rewritten 2026-12-12 after a
verification pass. `python3 -m tools.simtec_immo` decodes the adaptive-NVM slot of any full dump (the slot CRC validates and the stored 4-digit Car Pass is in ASCII reading order).

## Layout

| Path | What |
|---|---|
| `SUMMARY.md` | Start here: which note is authoritative for each subsystem, execution rates, what causes the driveability complaints, monitor and checksum rules, and facts that change how an edit is judged. |
| `functions.tsv` | Inventory of every function Ghidra knows: entry, name, bytes, instructions, callees, callers, data refs (`addr:R/W/D`). Regenerate with `ghidra_scripts/Inventory.java`. |
| `decomp/<entry>.c` | Decompiled C plus disassembly for every function, dumped from the master project with the current names (`DumpAll.java`). `grep -l e4be decomp/*.c` finds every user of a RAM address. |
| `symbols/NN_<area>.tsv` | Names, one file per worker or area. Columns: `kind addr name comment confidence`. `kind` is `func`, `ram`, `cal`, `map` or `prog`. `confidence` is `high`, `med` or `low`. `cal`/`map` names feed the map pack: rerun `python3 -m tools.simtec_mappack build` after changing them. |
| `cal_fixes.tsv` | Hand-checked corrections to `cal_map.tsv` and the automatic axis inputs (readers, axis signals, items that aren't real). Read by the map pack. |
| `work_units/NN.tsv` | Units found by the 2026-12-24 wave, already merged into `tools/simtec_mappack/units_data.py`. Kept for their sources. |
| `CLARITY_WAVE_BRIEF.md` | How the 2026-12-24 wave worked (symbols 35 to 44, notes 40 to 48). |
| `PROOF_WAVE_BRIEF.md` | How the 2026-12-25 wave worked (symbols 45 to 55, notes 49 to 58, target lists in `work_units/packages/`): every medium or low row proven or marked with what is missing. Reuse this one for a next wave. |
| `scripts/check_wave.py` | Checks a symbol file (format, names, claims without proof); `--list` shows every row that is still not `high`; `--unique` checks that every address has one row and every name is used once. |
| `notes/NN_<area>.md` | Write-up per area: what each function does, subsystem, calibration it reads, findings, open questions. |
| `ghidra_scripts/` | Copies of the Ghidra scripts (master copies are in `~/Code/ghidra/simtec75/scripts`). |
| `ghq.sh <worker> <Script.java> args` | Runs a script read-only on a private copy of the Ghidra project (several workers can run at once). |

The master Ghidra project is `~/Code/ghidra/simtec75/proj`. A backup from before the 2026-12-06 task-table seeding is in
`proj.bak-2026-12-06`. Only the coordinator writes to it, with `ApplySymbols.java symbols/*.tsv`, and then re-dumps
`decomp/` and `functions.tsv`.

**Do not apply `symbols/15_boot.tsv` to it.** Those addresses belong to the Z18XER boot-block project (`proj_z18`) and create about 70
bogus functions here. A backup from before the 2026-12-17 emissions-audit renames (`notes/17_emissions_audit.md`) is in `proj.bak-2026-12-17`,
one from before the fuel pump / load renames (`notes/18_pump_fan_alternator.md`) in `proj.bak-2026-12-17b`, and one from before the
cam adaptation / fuel trim renames in `proj.bak-2026-12-17c`, and one from before the injector/coil name swap
(`notes/19_inj_ign_outputs.md`) in `proj.bak-2026-12-19`, and one from before the 2026-12-20 gap-analysis wave
(`notes/27_fuel_transient.md`–`39_sys_io_dpid.md`) in `proj.bak-2026-12-20`, and one from before the 2026-12-24 clarity wave in `proj.bak-2026-12-24`, one from before the 2026-12-25 proof wave in `proj.bak-2026-12-25`, and one from before the renames of the same day in `proj.bak-2026-12-25b`. To refresh only a few functions: `DumpAll.java <outdir> <entry> <entry> ...` (the Flatpak Ghidra cannot see `/tmp`: use a folder under `~/Code/ghidra/simtec75/work/`).

**A wrong name gets renamed, not explained in its comment** (owner, 2026-12-25). Never write "in spite of the name" or "the name is
misleading": change the name in `symbols/`, the notes, `decomp/` and the Ghidra project. `scripts/rename_wrong_names_2026-12-25.py`
did this for 91 names and lists old and new; add to its map and run it again with `--write`, then `ApplySymbols.java` and `DumpAll.java`.

## Memory map (see docs/ECU_SIMTEC75.md §2)

- Calibration `SA58300A.dr` file offset 0 = `0x70000` (`0xEFF0` bytes). Code addresses it through DPP0 = `0x1C`, so a
  16-bit `0x0538` in code is calibration `0x70538`. The doc's "cal 0x538" means file offset `0x538`.
- The split-map and axis calls take `(offset, page)`: page `0x1C` = `0x70000`, `0x1D` = `0x74000`, `0x1E` = `0x78000`, `0x1F` = `0x7C000`.
  So `lib_split2d_u8(0x2c7c,0x1d)` reads `0x76C7C`, not `0x72C7C`.
- **Temperatures:** coolant, intake and ambient are raw × 0.75 − 48 °C; modelled oil (`0xCB19`) and cam solenoid (`0xC1E1`) are raw − 40 °C.
- Program `O758301C.BIN` file offset 0 = **`0x90010`**. DPP2 = `0x24` maps `0x8000–0xBFFF` to `0x90000–0x93FFF`, so map descriptors
  appear in code as 16-bit `0x8xxx/0x9xxx` values that point into `0x92xxx`.
- RAM: `0xC000–0xFFFF` (DPP3 = 3; `0xF000+` includes SFRs and bit-addressable flags `0xFD00–0xFDFF`).
- Map descriptors are far pointers `(offset16, page16)`, with phys = page×0x4000 + (offset & 0x3FFF). Layout is
  `(data, x axis[, y axis])`; read them with `python3 -m tools.simtec_maps`.
- Code pointers in tables are `(offset16, segment16)`, phys = segment<<16 | offset. The scheduler task table is `0x92DC8–0x93164`.
  There are smaller tables at `0x901F0`, `0x90410` and `0x90BDE`.

## Naming conventions

Functions are lower_snake with a subsystem prefix:

| Prefix | Subsystem |
|---|---|
| `sys_` | OS, scheduler, startup, watchdog |
| `lib_` | math and map interpolation library |
| `io_` | ADC, ports, PWM drivers |
| `can_` | CAN driver and messages |
| `diag_` | GMLAN/KWP diagnostic services |
| `obd_` | OBD monitors, DTC handling |
| `nvm_` | EEPROM, flash |
| `crk_` | crank/cam sync and rpm |
| `air_` | air mass, load, MAP/MAF model |
| `thr_` | electronic throttle |
| `tq_` | torque structure |
| `idle_` | idle |
| `fuel_` | fuel and injection |
| `lam_` | lambda |
| `ign_` | ignition |
| `knk_` | knock |
| `cam_` | variable valve timing |
| `cat_` | catalyst |
| `cool_` | cooling and fan |
| `ac_` | air conditioning |
| `imm_` | immobiliser |
| `cru_` | cruise control |
| `evap_` | evaporative emissions |
| `misf_` | misfire |
| `drv_` | drivetrain: gear, clutch, speed |
| `sens_` | generic sensor processing |

RAM variables are `v_<name>`, calibration scalars `c_<name>`, and maps `m_<name>`. A map name goes on the descriptor
address `0x92xxx`; the data address gets the same name with a `_data` suffix. Use `low` confidence rather than leaving
something unnamed, and leave a placeholder (`FUN_…`) when there's no idea at all.

**Say what isn't known.** The map pack and the browser pages read these markers from the comment, so put them at its end:

- `; inferred: <what the code doesn't prove>` and `; unknown: <what is open, and what would settle it>`;
- `[unused]`: nothing reads it (checked for direct, pointer, indexed and block-copy reads);
- `[bytes]`: a run of separate bytes, `[s8]` / `[s16]`: signed data.

`high` = reader and effect both read in the disassembly. `med` = role proven, a detail not. `low` = role not settled.

**One address, one statement** (owner, 2026-12-26). When something turns out wrong or a row gets better, fix it where it stands:

- `symbols/`: every address has exactly one row across all files (a map header and its data are two addresses). Edit that row, in whatever
  file it is; don't add a second one. `python3 scripts/check_wave.py --unique` checks it. `15_boot.tsv` stands apart, it describes the boot block.
- `notes/`: correct the wrong sentence itself, in every note that has it (`grep` the address). No "Corrected" banner and no was/is table; git
  keeps the history. Then check that the row for the subsystem in `SUMMARY.md` §1 still points to the right note.
