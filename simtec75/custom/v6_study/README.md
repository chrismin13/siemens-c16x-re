# What makes the "one-two" in a pickup · 2026-12-23

The owner's main complaint: the car briefly accelerates, hesitates, then accelerates much harder. This study looked for causes the
earlier versions had missed, using all 21 recorded drives, the phone's accelerometer and the real ECU code in the emulator.
**Outcome: [v6](../CHANGES_v6.md), and [v7](../CHANGES_v7.md), on the car since 2026-12-24.** `slowing.py`: the air reserve coming in while slowing down. `mixture.py`: revs wandering in neutral with the torque ripple recorded on LPG. `ripple.py`: does the ECU feed or damp a shake. `newstarts.py`: the starts of one drive through several versions. Near idle, first-gear starts and the ramp values, listed as open below, were done afterwards with `lab6.py`.

## Result

**The hesitation is the engine swinging against the driveshafts, and no version has changed it.** In pickups out of overrun (foot off,
then on), 71 aligned on the moment the ECU's torque turns positive, the measured acceleration rises at 1.6 m/s³, stalls at 0.2 between
0.30 and 0.45 s (90 % range −0.5 to 1.0), then rises at 1.7 again. Engine speed shows the same swing in 2nd: 1615 → 1573 → 1628 rpm.
A spring-and-slack driveline fed with the recorded torque gives the pause in 2nd (2.6 / 0.5 / 1.7), and also with a perfectly straight torque
ramp, so the pause does not need a dip in engine torque.

| Rpm swing in the 1.2 s after a pickup, 2nd and 3rd, median | stock | v2 | v3 | v4 | v5 |
|---|---:|---:|---:|---:|---:|
| out of overrun | 93 | 107 | 95 | 100 | 104 |
| already pulling (> 5 Nm) | 36 | 39 | 54 | 61 | 84 (n 8, all 2nd) |

- Starting out of overrun, so through the slack, gives the larger swing in every version, which fits "I just have to already be on the power a bit".
- The swing grows with how steeply torque builds (r = 0.76): about 80–90 rpm below 120 Nm/s, 153 above 200 Nm/s. This fits "very slow
  and progressive makes it disappear". Steep builds are also firmer presses, so part of this is size.
- The rise from version to version when already pulling is +7.5 ± 3.4 rpm per version after correcting for gear, rpm, size and build rate.
  Weak evidence.
- Shuffle frequencies were already known (`docs/ECU_SIMTEC75.md` §5). New is the link to the one-two and that no version reduced it.

**The ECU's own damper is practically off there** (normal pickups; for hard presses see the test drive below)**.** Its real code (`0d2758`, `0d23ee`) run over the drives agrees in sign with the logged
`E5FA` reads 96–99 % of the time. In pickups out of overrun:

- it only wakes when engine speed is 55–65 rpm off its model in 2nd to 5th (`0x7E546`/`0x7E566`; 1st: −10/+80), so after most of the first swing;
- its strength is faded by torque (`0x7AC1C`: 0.01 at 10 Nm indicated, 0.36 at 80 Nm), so the median strongest cut is about 4 Nm;
- it can only take torque away, because there is normally no spark reserve to add from.

In a closed loop with the driveline model, stock and "off" give the same swing.

## Test drive of 2026-12-23, 23:52: confirmed, and two corrections

The [test drive](../../../../traces/drives/2026-12-23_2352_v5/findings.md) shows the swing in single pickups that the owner called a one-two (2.6 → 0.4 → 2.3 m/s²), and shows
that **the start matters more than the build rate**: equally steep presses from slightly above zero torque were called great or fine. This corrects two points below:

1. **Limiting the torque build alone is not enough from zero torque.** The engine still falls through the slack. The driveline model fitted to ten of these presses
   (`hardfit.py`: J 0.32, 3.0 Hz, damping 0.12, about 0.8–1 rad slack at the engine; rpm within 12–32 except one at 62, acceleration within 0.23–0.37 m/s² except one at 0.59) gives this trough
   depth in m/s², median (`hardshape.py`, mean of three fits):

| Torque shape | 5 presses from zero | 5 already on the gas | 50 Nm later by, from zero / on gas |
|---|---:|---:|---:|
| as recorded | 0.77 | 0.47 | – |
| max 200 Nm/s | 0.58 | 0.15 | 110 / 10 ms |
| max 100 Nm/s | 0.55 | 0.02 | 350 / 30 ms |
| slack (−5 to 10 Nm) at 60 Nm/s, then free | 0.99 | 0.61 | 50 / 0 ms |
| slack (−5 to 15 Nm) at 100 Nm/s, then max 300 | 0.53 | 0.24 | 110 / 0 ms |
| **slack (−5 to 10 Nm) at 60 Nm/s, then max 200** | **0.39** | **0.15** | **240 / 10 ms** |
| same press, but starting at +15 Nm | 0.50 | 0.47 | 0 ms |

   One of the three fits has almost no slack: there a build limit alone (100 or 200 Nm/s) already does the job, so how much the slack step adds depends on the slack. The model reads too shallow for the worst presses (1.3 against 2.0 measured).
2. **The damper is not idle in hard presses.** It cuts up to 33 Nm there and takes about 15 % off. "Practically off" holds for normal pickups only.

So V6 needs both: a gentle pass through the slack **and** a limited build after it. An earlier wake-up of the damper was not re-tested on these presses.

## What the levers would do (model, 2nd / 3rd gear, not a prediction of feel)

Sag = largest drop in acceleration during the pickup, m/s².

| | sag 2nd | sag 3rd | reaches 20 Nm later by (median) |
|---|---:|---:|---:|
| as recorded | 0.25 | 0.24 | – |
| damper wakes at 25 rpm, no torque fade, no reserve | about −10 % | about −10 % | 0 ms |
| same with 6 Nm spark reserve | 0.17 | 0.16 | 0 ms |
| torque build limited to 100 Nm/s | 0.11 | 0.22 | 10 ms |
| both | 0.09 | 0.15 | 10 ms |
| limited to 50 Nm/s | 0.10 | 0.21 | 280 / 95 ms |
| slow only through the slack, then free | 0.26 | 0.18 | 0 ms |

Slowing only the slack crossing does not help in 2nd. Limiting the whole build does. The limits were applied to the recorded torque
directly; which ramp values would produce them has not been worked out.

## Also found

- **The exhaust camshaft moves in the middle of the pickup.** In overrun it is parked. As load passes about 18 Nm net it swings to 35–39°
  retard within 0.2–0.3 s (stock map `0x7560D`). At the same manifold pressure that costs 8–10 Nm; in replayed pickups it takes about 3 Nm
  (up to 5) at 0.6–0.8 s. Real, about 15 % of the torque at that moment in light pickups, but removing it does not remove the sag. Not a first choice.
- **Filling the intake is the largest delay, not the ramps.** Out of overrun, ramps cost about 8 Nm in the first 0.1 s and 1–3 Nm after
  that; filling costs 15–20 Nm from 0.2 to 1.0 s in every version. Time constant out of overrun / already pulling: 310/180 ms at
  800–1300 rpm, 220/165 ms at 1800–2400 rpm.
- **Near idle, rising torque reaches the crank 120–160 ms after the ECU's estimate**, falling torque within 30 ms (parked blips, engine
  inertia 0.19–0.21 kg·m²). Relevant for revs that disappear; not solved here.

## Ruled out

- **A hidden loss of torque** (mixture, misfire, wrong estimate): real torque from the accelerometer matches the ECU's within about 3 Nm
  (median, 201 pickups, 2nd to 4th), petrol and LPG.
- **The throttle plate offset** (this car's plate stands about 3 % further open than the map): real and constant, but over whole drives the
  ECU's correction keeps up. A replay that restarts the correction before each pickup makes it look 140 ms slow; that is an artefact of
  `tools/simtec_emu/replay.py`.
- **Dips of 0.4–0.9 m/s² in single pickups**: steady driving shows the same values. That is road and phone vibration; only averages are usable.

## Limits

- The driveline values (2nd 2.5–3.2 Hz, 3rd 4.0–4.3 Hz, low damping) are loosely fitted and in 3rd the shape fits less well.
- The owner's good and bad pickups do not separate on rpm swing (14 bad, 6 good could be matched, p = 0.44). Too few to confirm or refute.
- Near idle was not simulated. The anti-jerk is locked out in idle closed loop, but a reserve reaches into that range, where v5 already swings.

## Closing the loop (2026-12-24, `lab6.py`)

68 recorded pickups and 150 first-gear starts replayed through the real firmware with an elastic driveline (`tools/simtec_emu/driveloop.py`). On the version that was on the car
the starts come back within 57 rpm rms (median); the 23:53 start falls to 693 rpm (recorded 690).

- Ramps: both parts are needed, as the labelled presses said. Slack alone (zone 2 at 30) or build alone (zone 3 at 48) helps less than both. More than 30 passes in the slack gives nothing.
- A pedal factor that ignores rpm undoes it: hard presses are at 77 to 100 % pedal after 0.3 s, like blips. The factor maps also have an rpm axis, so only presses from 2016 rpm up are quick.
- Setting off: neither ramps, the anti-stall ratio (`0x70696`), nor its filter changed the lowest rpm. **A steeper pedal map below 1600 rpm did** (light foot 701 → 863 in the 18 starts used for tuning).
  Stock has that slope in its standstill map; v2 to v5 had dropped it.
- **Corrected after the first v6 drive:** the simulation gave rolling starts the standstill air reserve, which they do not have. A wider reserve window was therefore wrongly called useless; it helps rolling starts a little
  ([findings](../../../../traces/drives/2026-12-24_0229_v6/findings.md)). `lab6.py` now takes the state from the speed before the start. `lab6.py blip …` compares short presses with the clutch down.
- Lower anti-jerk thresholds, equal in all gears, take a little more off (0.48 → 0.41 at 15 rpm). Left out: small, and noise at that threshold was not studied.

## Still open

A `calsim` refit for hard presses near 1000 rpm. Revs swinging at 3 to 5 % pedal while rolling in neutral.

## Scripts

One-off analysis, needs numpy, scipy and about 1 GB of cache. Run from an empty work folder with `EHU=<repo>` and
`PYTHONPATH=<repo>/ecu/simtec75/custom/v6_study`: `load.py`, `t1.py`, `tau.py`, `dl.py`, then
`nf.py` (noise, averages), `win.py` + `winc.py` (what flattens the torque), `drv.py` + `alt.py` + `altc.py` (whole drives, cams),
`ajr.py` (anti-jerk code), `cl.py` and `shp.py` (closed loop), `lab.py`, `lab2.py`, `trend.py` (rpm swing),
`labelled.py`, `labelled_old.py`, `hardfit.py`, `hardshape.py`, `chart2.py` (test drive of 23:52; run `load.py` first).
`lab6.py` (closed loop with driveline, needs the caches of `load.py` and `tau.py`), `l6chart.py` + `chart3.py` (chart3.html).
