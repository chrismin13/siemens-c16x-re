# Gap wave brief (2026-12-20): finishing the Simtec 75 picture

Every function in O758301C has a name, but 411 are low confidence and 1,582 of the 2,740 calibration items in the map
pack have no name (`python3 -m tools.simtec_mappack stats`). This wave closes those gaps one work package at a time.
Each worker gets one package (its task message says which). Accuracy and completeness matter more than speed.

You are reverse-engineering the Siemens Simtec 75 engine ECU: C167/C166 CPU, Tasking C, program O758301C, calibration
SA58300A, 2007 Opel Astra-H Z16XER 1.6 16V, manual gearbox, cruise control retrofitted, Zavoli LPG conversion (gas
injectors driven from the petrol injector pulses; petrol only during warm-up). The car currently runs calibration
custom v2 (`ecu/simtec75/custom/out/SA58300A_custom_v2.dr`, changes in `ecu/simtec75/custom/CHANGES_v2.md`). The work
is read-only: nothing is flashed.

## Rules

- Do the work yourself. Do not start subagents. Do not commit to git. Edit only your two output files.
- **Ghidra:** the decompiled C plus full disassembly of every function is already in `ecu/simtec75/re/decomp/<entry>.c`,
  and `functions.tsv` has callers, callees and data refs. Use those first (`grep -l 'e6b4' ecu/simtec75/re/decomp/*.c`).
  Only run Ghidra when you need something the dumps lack, and always through the shared lock, because the machine has
  little RAM and several workers run at once:
  `flock ~/Code/ghidra/simtec75/work/ghq.lock ecu/simtec75/re/ghq.sh <your-worker-id> <Script.java> args`
  (scripts: `RefsTo.java <hex>[-<hex>]`, `Callers.java <hex>`, `Dis.java <start> <end>`, `Dec.java <hex>`, `Grep.java`).
- **Trust the disassembly over the C.** The decompiler gets C166 argument passing and bit-field instructions wrong
  (e.g. in `0d997c`). Check every claim that matters against the listing at the bottom of each decomp file.
- **Addresses:** read `ecu/simtec75/re/README.md` "Memory map". A 16-bit operand used through DPP0 is calibration
  `0x70000 + x`. Map/axis calls take `(offset, page)`, and page `0x1C/0x1D/0x1E/0x1F` = `0x70000/0x74000/0x78000/0x7C000`
  (so `lib_split2d_u8(0x2c7c,0x1d)` reads `0x76C7C`). `0x8xxx/0x9xxx` constants passed to map functions are descriptors
  at `0x90000 + (x & 0x3FFF)`. `DAT_07xxxx` in the C is a near pointer to RAM/SFR, not calibration.
- **Map values:** `python3 -m tools.simtec_mappack show <addr>` (from the repo root) prints any calibration item with its
  axes, readers and whether GM's seven Z16XER/Z18XER files differ. `python3 -m tools.simtec_maps` dumps descriptors.
  Compare stock (`ecu/simtec75/sps/SA58300A.dr`) and v2 when it matters. Z18XER files are for comparison only.
- **Confidence:** `high` only when the code proves it (writer and use both read). `med` when the role is clear but a
  detail (scale, polarity, unit) is inferred. `low` when it is a guess. Say in the comment what is verified and what
  is inferred. Never invent a meaning to fill a gap; an honest `low` with "unknown: …" beats a confident wrong name.
- **Existing names:** names already in `ecu/simtec75/re/symbols/*.tsv` stay unless you can show they are wrong. If one
  is wrong or weaker than what you found, correct that row in the file it is in, and every note that repeats the wrong
  statement. Every address has one row (`scripts/check_wave.py --unique`). List what you changed in your final reply.
- **Drive data** (optional but valuable when your package touches driveability): sessions in `traces/drives/`,
  especially `2026-12-19_1725_v2` and `2026-12-19_1842_v2` (read `findings.md`, `transcript.md`; `ecu.log` holds the
  passive HS-CAN frames and any `$23`/DPID reads). `python3 -m tools.drivelog signals <session> --at HH:MM:SS` shows
  what the car was doing. Fuel: LPG was on in the 17:25 drive except 18:05:48–18:29:05 (petrol). **The owner reports
  that the driveability complaints are much the same on LPG and on petrol**, so a mechanism has to explain them on
  both fuels before an LPG-specific explanation is worth anything. Say which fuel any observation came from.
- The owner wants one behaviour in every gear and in neutral (AGENTS.md); report gear-dependent code as a fact, never
  propose per-gear changes. Do not propose calibration values; describe what the code does and what each item controls.

## Context to read first

1. `ecu/simtec75/re/README.md` (layout, memory map, naming conventions and prefixes).
2. `ecu/simtec75/re/notes/01_lib.md` (math/map library, C166 calling conventions, fixed-point scales).
3. `ecu/simtec75/re/SUMMARY.md` (§1 which note covers what; §2 execution rates).
4. The existing notes named in your package, and `docs/ECU_SIMTEC75.md` where your package touches the torque path.
5. `docs/OWNER_COMPLAINTS.md` (what the owner feels; no causes).

## Deliverables (only these two files; names are in your task message)

1. `ecu/simtec75/re/symbols/<NN>_<area>.tsv`, header `kind\taddr\tname\tcomment\tconfidence`. Hex without `0x`:
   functions 6 digits (`0d0814`), RAM 5 digits (`0e4be`), calibration and map descriptors 5 digits physical
   (`70538`, `921a4`). Map names go on the descriptor (`0x92xxx`) and the data address gets the same name with
   `_data`; for maps read by direct `(offset,page)` calls with no descriptor, name the data address. One line per comment.
   Every function in your package and every calibration item it reads gets a row (use `low` rather than skip).
2. `ecu/simtec75/re/notes/<MM>_<area>.md`, in this order: what the package covers; how it works (with the decomp
   file links like `[0d4786](../decomp/0d4786.c)` and disassembly addresses for the key steps); per-function table;
   calibration items read with key values (stock and v2 if different, and whether GM varied them); what it means for
   the owner's complaints and for a calibration change (interactions, Level-2/Level-3/checksum implications);
   open questions with what would settle each (a code path, a `$23` read, a drive test).

Write both files early (after the first few functions) and keep rewriting them, so partial work survives a cut-off.
If they already exist from an interrupted run, read them and continue.

## Final reply

10–20 lines: what you established (with confidence), corrections to existing names, the items you could not resolve
and why, and how many rows are still `low`. Say plainly if a part was beyond what you could verify; the coordinator
reruns those parts with a stronger model.
