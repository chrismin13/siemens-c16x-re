# Proof wave brief (2026-12-24): turn medium and low confidence into proof

Every function, RAM variable and calibration item of O758301C has a name, but 889 rows are still `med`, `low` or carry an
open detail. The owner wants to know exactly what each one does. You get one package:
`ecu/simtec75/re/work_units/packages/<NN>_<area>.txt` (kind, addr, name, comment, confidence, file it came from).

**The aim is proof, not a better label.** Many old rows are right but were never checked, some are wrong. Assume nothing:
read the code for every row. A row that stays `med` with an exact open point is a good result. A row raised to `high`
without proof is the worst result, because calibration changes on a car that is driven rest on these texts. The
coordinator re-reads a sample of your `high` rows in the disassembly.

## Read first

`GAP_WAVE_BRIEF.md` (its *Rules*: no subagents, no git, disassembly over C, Ghidra only through the lock, address conventions),
then `README.md`, `notes/01_lib.md`, and the notes of your area. Newer notes (40 to 48) win over older ones. The car runs
calibration v7; describe the program and quote stock values.

## What counts as proof

- **Function:** you read its whole listing, its callers (or the table / callback pointer that starts it) and what its outputs do. The
  comment says what it does, when it runs, and what it changes.
- **RAM variable:** you read **every writer** and the main readers (`functions.tsv` data refs, `grep -l` in `decomp/`, and pointer, indexed and bit
  accesses). The comment says what it holds, unit and scale, who writes it, who uses it. For flag words: every bit that is
  used, with who sets, clears and tests it.
- **Calibration, map, axis (`ax_`):** reader and effect read, input signal and unit of each axis traced to its source.
- **Program data:** the reader and how each field is used.

If something can only be settled outside the program (chip data sheet, bench, recording), first use what we have:
recordings in `traces/` (raw CAN and `$23` reads), the emulator (`tools/simtec_emu`, run the real code with chosen inputs), the
stock and other SPS files, and the forum dump (a full read-out, so it also shows what is written after flashing). Only then leave
it `med`. You may look up public data sheets or standards on the web; name the source, and send no project details.

## Rows

Write every target of your package into `symbols/<NN>_<area>.tsv` (5 columns: kind, addr, name, comment, confidence), including those
you can't raise. Your row replaces the old one, so keep its useful facts; the coordinator deletes the old row when merging
(`check_wave.py --unique` lists it), so every address keeps one row. Plain English first, then addresses.

- **Cite the evidence:** the code addresses that prove it, 6 hex digits (`0d0ef2`). For anything reached through a pointer or
  index say so ("via pointer 0xE76E + 0x9E").
- `high`: everything stated is proven; no marker. `med`: ends with `; inferred: ...` or `; unknown: ...` naming the exact open point and what
  would settle it. `low`: role not settled, `; unknown: ...`.
- If you can prove the role but not a side detail, don't drop the detail silently to reach `high`. State the open detail and use `med`.
- Keep names unless wrong or empty. Before a rename: `grep -rl <name> tools ecu/simtec75/custom ecu/simtec75/explain ecu/simtec75/program`; if used
  there, keep it and say the truth in the comment. Names stay unique. Function names may be corrected freely, list them in your final reply.
- Found a wrong row outside your package, or a wrong sentence in an older note? Put it in your final reply with the evidence. The coordinator
  corrects it in place, in every file that has it.
- Units for calibration items the code settles: `work_units/<NN>.tsv` (name, unit, equation of X, source).

Check with `python3 ecu/simtec75/re/scripts/check_wave.py ecu/simtec75/re/symbols/<NN>_<area>.tsv --targets ecu/simtec75/re/work_units/packages/<NN>_<area>.txt`
until it shows 0 errors. The checker only proves the citation touches the address, not that your reading is right.

Write `notes/<MM>_<area>.md` (MM = NN + 4): how the parts fit, facts with evidence, what is still open and what would settle it. Short; no
table repeating the TSV. Save every 10 to 15 rows, so partial work survives. Other workers run at the same time: write only your own files.

Final reply, at most 15 lines plus the list of wrong rows and sentences: targets, raised to high, still open and why, anything that matters for
the car, for calibrations v1 to v7 or for program p2, and what you'd want checked.
