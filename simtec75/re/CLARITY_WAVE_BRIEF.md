# Clarity wave brief (2026-12-24): describe what we still don't understand

The map pack now marks every calibration item as known, partly clear, unclear or not used
(`python3 -m tools.simtec_mappack open --partly --cat <category>`), in the browser pages and in TunerPro. At the start
144 items were unclear and 625 partly clear, and about 220 functions and 115 RAM variables had only a low-confidence
name. Each worker takes one package and settles as many as it can. **An honest "unknown: ..." is a good result. An
invented meaning is the worst one**: the owner decides from these texts what may be changed on a car he drives.

Read `GAP_WAVE_BRIEF.md` in this folder first. Its *Rules*, *Context* and address conventions all apply (no subagents,
no git, disassembly over decompiled C, Ghidra only through the lock), except where this file says otherwise. What the
older notes say about the car's calibration version is out of date (it runs custom v7), which doesn't matter here:
describe the program, and quote stock values.

## What to do for every target

1. Read the function(s) that read it, in the **disassembly**, and follow the result to where it takes effect. For maps
   also check what feeds each axis.
2. Settle: what it does, when it applies, unit and scale, direction (what a bigger number does), and whether it matters
   on this car (manual gearbox, no MAF, no automatic or Easytronic, Z16XER, A/C with the ECU's own relay). If the code
   can never use it on this car, say so in the comment ("dormant here: ...").
3. Write one row in your symbols file. Do the unclear ones first, then the partly clear ones, then functions and RAM.

A `partly clear` item with confidence `med` and no stated reason is the usual case. Check it. Then either raise it to
`high`, or keep `med` and say exactly what isn't proven.

## Row format

`kind<TAB>addr<TAB>name<TAB>comment<TAB>confidence`, same rules as the gap brief. **Your row replaces the old one**: keep the useful facts
of the old comment. The coordinator deletes the replaced row when merging (`scripts/check_wave.py --unique` lists it), so every address keeps
one row. The comment is shown to the owner, so
write plain English first ("How long the fan keeps running after ..."), then addresses and stock value.

Markers, read by the tools. Put them at the end of the comment:

- `; inferred: <what you concluded but the code doesn't prove>`
- `; unknown: <what is still open, and what would settle it>`
- `[unused]` anywhere: **nothing** reads the byte. Only after checking direct operands, pointer/descriptor tables,
  indexed reads with a base below it, block copies and the checksum loops (being covered by a checksum isn't "used").

Confidence: `high` = reader and effect both read in the disassembly, so no `inferred:`/`unknown:` belongs on it.
`med` = role proven, some detail not: needs a marker. `low` = role itself not settled: needs `unknown:`.
Keep "[s8]"/"[s16]" tags when the item has one, and add them where the code shows signed use.

Keep existing names. Other files use them (`grep -rl <name> tools ecu/simtec75/custom ecu/simtec75/explain`). Rename only
when a name says nothing (`c_coil_diag_701d4`) or is wrong. A wrong name is always renamed, everywhere it is used
(`scripts/rename_wrong_names_2026-12-25.py`); don't keep it and explain it in the comment. List renames, and wrong sentences you found in
older notes, in your final reply: they get corrected in place, not listed in a note.
Names must stay unique.

## Units

For targets shown as raw, and for the raw items listed for your package: work out the unit if the code settles it.
Write `ecu/simtec75/re/work_units/<NN>.tsv` with `name<TAB>unit<TAB>equation of X<TAB>source`, for example
`c_foo<TAB>s<TAB>X*0.01<TAB>10 ms task 0x81, 0ab526`. Use unit names that are already in `tools/simtec_mappack/units_data.py`. Don't edit
that file. Numbers that have no physical unit (step counts, shift counts, selectors) get `count`, `factor`, `mask`,
`enum` or `flag`. Leave it out if you can't tell.

## Deliverables

1. `ecu/simtec75/re/symbols/<NN>_<area>.tsv`
2. `ecu/simtec75/re/notes/<MM>_<area>.md`: short. How the parts you worked out fit together (with the evidence), what is
   still open and what would settle it. No table repeating the TSV.
3. `ecu/simtec75/re/work_units/<NN>.tsv`

Save early and often. Validate at the end: every row has five columns, no duplicate names, every med/low has a marker.
Final reply, at most 15 lines: how many targets you settled, how many remain and why, corrections that matter for the
owner or for calibrations already made (v1 to v7), and anything you'd want someone else to check.
