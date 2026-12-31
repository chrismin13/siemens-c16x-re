# Plain-language texts for the ECU settings

`python3 -m tools.simtec_mappack serve` shows them at <http://127.0.0.1:8770>.
`serve --phone` also opens it to other devices in the same Wi-Fi and prints the address.
The page only reads. It can't change a file or talk to the car.

Three things are kept apart, so a new calibration never means rewriting the explanations:

| What | Where | Rule |
|---|---|---|
| Numbers | the calibration files (`custom/out`, `sps`, `backups`, or a file opened in the browser) | never typed into a text |
| What a setting does | `topics/*.toml` | never mentions a version |
| Why one calibration has a value, how it drove | `calibrations/*.toml` | optional; one file per calibration |

## How the page works

What the owner asked for (2026-12-25): general explanations of what everything does, not about our tuning; **pictures before
text**; few boxes; used mostly on a phone; nothing hidden, so rare values are out of the way but can be found by looking.

There is **one list of places**: groups > topics > settings, then "Other numbers" for everything that only has a technical
note. The start page, the list, the search and next/previous all follow it. The bar on top always shows the way back
(house > topic > setting; tap the last one to jump to a neighbour) and which file the numbers come from.

**Comparing is not a separate section** (owner, 2026-12-25: finding the differences was confusing, and it hid under
"About"). "Compare" opens one sheet with the pairs you'd want most. After that a switch stays on top of every page:
**"54 differences | All"**. On "differences" the start page is the list of everything that changed, old → new, and all other
pages hide what's the same. On "All" the same pages get orange dots and counts. Don't add a second way to group things.

| File | What it holds |
|---|---|
| `drawing.toml` | the groups and the order of the topics |
| `parts.toml` | the place of every value without an explanation, by the program function that reads it, and under `[about]` one sentence for each of those groups |
| `links.toml` | which settings belong together and how; written once, shown on both |
| `words.toml` | words you can tap |
| `img/` | drawings of the parts, sources in its README. For this private repo only |

Which file is on the car comes from the active engine row in [APPLIED_MODIFICATIONS.md](../../../docs/APPLIED_MODIFICATIONS.md) (its SHA-256). Nothing to update here for that.

After any change: `python3 -m tools.simtec_mappack explain-check`. It finds mistakes (also names that aren't in the map
pack, a drawing that doesn't exist, a group without a sentence, a version mentioned in a general text), settings a version of
ours changed without an explanation, and changes without a reason. Reload the page to see a changed text; no restart needed.

## How to write

Like talking to a coworker who drives the car but doesn't know the ECU. Short sentences, "pull" and not "torque",
"revs" and not "engine speed setpoint". Say what you'd feel. If a drawing can say it, leave the text out. Say it when we aren't sure (`sure = "guess"`).
Take facts from the notes, the symbols or the recordings, not from memory.

Never type a calibration number into a sentence: it would be wrong for the other files. `{c_some_item}` in the texts of
`parts.toml` puts in the value of the file on screen.

## New calibration

Copy the newest file in `calibrations/`. `sha256` is the start of the SHA-256 of the 61,424-byte calibration,
`based_on` the note it was made from, `order` its place in the list, `series = true` puts it into the "all our versions" charts.
Under `[why]`, only the settings that changed need a line: `"topic/setting" = { why = "...", catch = "..." }`.
For the others the page takes the reason from the version that introduced the value.
For GM's own files (`gm_*.toml`) the `title` also stands in brackets behind the two letters when picking a file: engine code
and year first, then what makes it different, under about 50 characters. "Our versions" also shows `cars`, `different` (a list)
and `use` (what it's good for), and hangs it under `near`, the file it's closest to. The page counts the differences itself.
Quotes must be word for word; `source` is the file they are in (the test checks it).
Without a note, the calibration still shows up, just without the story.

## Explaining one more setting

Search it on the page, or `python3 -m tools.simtec_mappack find ...`. Then add to a topic:

```toml
[[setting]]
id = "short_name"             # used in links and in [why]; don't rename it later
title = "What people would call it"
items = ["m_some_map"]        # names from the map pack. Several: one tab or table row each
labels = ["..."]              # names for several items, same order
sport = ["m_some_map_sport"]  # optional: what replaces `items` when Sport is on, same order
say = "One sentence, the only text everybody sees."   # without it: the first sentence of `text`
text = """The rest. It sits under "More"."""
higher = "what you'd notice if the number goes up"
lower = "... goes down"
affects = "Where you'd notice it."
sure = "solid"                # solid = clear in the program or seen on the car, code = read in the program only, guess
```

Optional, for the drawing of the numbers:

| Key | Meaning |
|---|---|
| `along`, `at` | which axis runs along the chart (`"col"` or `"row"`), and where the marker starts |
| `pick` | where the slider for the other axis starts |
| `col`, `row` | `["name", "unit", "equation of X"]`: better axis than the map pack has. If it's a real scaling, put it in `tools/simtec_mappack/units.py` instead |
| `as_time` | the value is a step per pass of this many seconds: show the time it takes. Write `higher`/`lower` for the time |
| `step` | no in-between values |
| `onset`, `onset_name` | stage tables like the fan: show where each stage begins |
| `partner` | for a stage table: `["other item", "off"]`, the table where each stage goes off again |
| `travel` | pedal map: show real pedal travel, using the dead zones |
| `nochart` | don't draw it, the numbers are under Technical details |

`higher` and `lower` are about the number **as shown**. The page says "v7 is higher" next to them by itself.

A single value draws itself by its unit: a switch, a dial, a thermometer, or a bar you can play in real time.

A topic can also have `[[picture]]` (`file` in `img/`, `name`) and one `[scene]`, a moving drawing on top. `kind` picks
the drawing, the other keys name the settings it reads (copy them from the topic that uses it). A scene takes its numbers from
the calibration on screen, never from the text file; only things that aren't settings, like where the thermostat opens by
itself, are typed in.

| File in `tools/simtec_mappack/web/` | Kinds |
|---|---|
| `scenes.js` | `chart` (a big chart of one map), `bands` (what comes on where: cooling, A/C, revs; `art` is the drawing), `ramp` (getting on and off the gas; tested against our model of the ECU) |
| `scenes_drive.js` | `pedal`, `reserve` (setting off), `ladder` (idle), `catch` (stalling), `cruise` |
| `scenes_engine.js` | `air`, `cams`, `fuel`, `fuelcut`, `mixture`, `spark`, `knock`, `exhaust` |
| `scenes_around.js` | `starter`, `gears`, `oil`, `misfires`, `guard` (safety check) |

A new scene is `SCENE.name = (box, sc) => ...` in one of these; `explain-check` finds it there. A new file also goes into
`explain.html` and `STATIC` in `server.py`.

## Questions

The "I don't get this" button saves to `questions.json` here. To answer: improve the text if it was the text's fault,
and write a short answer into `answer`. The page shows it next to the explanation and under "Your questions".

## Changed ECU programs (Factory, p2, p3)

`programs.toml` holds the plain-language descriptions of every ECU program version (`stock`, `p2`, `p3`) and every
feature inside them, grouped by the same topics as `drawing.toml`. All switch states and tuning numbers are decoded live
from the actual program binaries (`O758301C*.BIN`) and their companion calibration files (`SA58300A_*_p*.dr`) by
`tools/simtec_mappack/programs.py`, so numbers never go stale.

`explain-check` verifies that every patch and every item in `ecu/simtec75/program/patches.py` is covered by a feature in
`programs.toml`, that every related link exists, and that no hex addresses appear in the plain-English text. The web view
shows them under **Program changes** (`#/program`) with side-by-side comparison (`Factory → p3`, `p2 → p3`, `Factory → p2`),
a local review checklist, and the same "I don't get this / leave feedback" button saved into `questions.json`.
