# Simtec 75 custom calibration v7

> **On the car since 2026-12-24. [First drive](../../../traces/drives/2026-12-24_1532_v7/findings.md): starts as simulated, also rolling; the revs wander with a still foot in neutral (the simulation had missed that), and the car shakes in 2nd.** Target: `O758301C` + `SA58300A`, 2007 Astra-H `Z16XER` manual, petrol and LPG.
> File `out/SA58300A_custom_v7.dr`, SHA-256 `f2cecd12…`, CRC `0x1fb4`. Diff and automated checks: [DIFF_v7.md](DIFF_v7.md), charts: `compare_v7.html`.
> **As on v5 and v6: a flick of the key cranks for up to 2 s, also with a gear in and the clutch up (the car moves). Flick it in neutral only. Ignition off stops it.**

**Based on v6; everything not listed here is v6.** 204 bytes differ, checksum included.

## What it is for

The two things that were bad on [v6's first drive](../../../traces/drives/2026-12-24_0229_v6/findings.md), and one wish of the owner:

1. **Setting off while still rolling at 3 to 8 km/h.**
2. **Short stabs of the pedal with the clutch pressed** did almost nothing.
3. **"If my foot rests on it then I want light throttle simple as that."** The lightest touch gave less than idle.

## What changed from v6

| # | Item | v6 | **v7** | Why |
|---|---|---:|---:|---|
| 1 | Air reserve comes in below / goes above (`0x7045E` / `0x7045D`) | 3 / 7 km/h | **11 / 13** | Rolling starts had no reserve, so torque came about a third of a second late |
| 2 | Reserve fade-in (`0x705A8`) | 0.4 s | **1.8 s** | With row 1 the reserve also comes in while slowing down in 2nd. Air in 0.4 s against spark in 1.8 s (`0x70594`, stock) gave an unasked 25 Nm for a moment. Now they match. Fade-out stays stock: v5's quicker one made the revs swing in neutral |
| 3 | First pedal step, 0.4 % column of all four pedal maps, at 400 / 600 / 800 / 1000 / 1200 rpm | 3.1 / 3.1 / 2.6 / 2.0 / 1.4 % | **14 / 11 / 5.5 / 1.5 / 0.5 %** | Idle control stops at any pedal above 0, so the map has to hold the engine there. From 1600 rpm up the column drops too, from at most 1.2 to 0.5 %, because the request may not rise with rpm |
| 4 | Tip-in zones 2 / 3 **only while the ECU sees no gear** (columns 0 to 2), Normal (`0x922E4` / `0x922F0`) and Sport (`0x92460` / `0x9246C`) | 30 / 60 and 22 / 45 passes | **14 / 12 and 10 / 8** (v4's) | Without a gear there is no driveline to swing. The one exception to "same in every gear and in neutral", agreed with the owner on 2026-12-24. All gears stay alike |
| 5 | Idle control in gear, foot off, revs above the target (`0x7DC92`) | −15.9 … −1.5 Nm/s | **doubled** | It took torque away much slower than it adds it. Below the target as v6 |
| 6 | Slowing down near the target (`0x7603E`) | 0.31 to 1.0 | **1.0 flat** | The dip delayed the small corrections that hold the revs at a light foot |

## Simulated results

Real firmware with a simulated intake, engine, clutch and elastic driveline, the recorded foot and clutch. All on the built file.

| | v4 | v6 | **v7** |
|---|---:|---:|---:|
| 164 first-gear starts: lowest rpm, median | – | 833 | **863** |
| same, below 700 / below 650 rpm | – / 38 | 33 / 25 | **20 / 18** |
| same, against v6 by more than 60 rpm: worse / better | – | – | **2 / 44** |
| calsim, rolling start, gas and clutch together: lowest rpm | – | 870 | **972** (as from standstill) |
| Full stab of 0.2 s from idle, clutch down: revs gained | 965 | 287 | **965** |
| 40 % stab of 0.3 s from 1500 rpm | 1517 | 971 | **1602** |
| Lightest touch, neutral, petrol / LPG: revs settle at (idle 785) | – | 683 / 773 | **793 / 862** |
| Rolling in neutral, foot still at 2.7 %: revs swing by | 77 | 207 | **126** |
| 36 pickups from below zero torque: sag in the middle, m/s², median / worst fifth | 0.67 / 1.01 | 0.51 / 0.59 | **0.51 / 0.58** |
| same: until the car pulls, ms | 380 | 420 | **410** |
| Slowing down in 2nd at 6 / 8 % pedal: unasked rise in torque, Nm (`v6_study/slowing.py`) | – | 6.5 / 6.1 | **8.7 / 9.9** (with stock fade-in 23.6 / 25.2) |

- Neutral parked, foot still: steady at every pedal tried, petrol and LPG (widest swing 57 rpm, v6 51). **On the car 110 to 180 rpm on LPG:** the simulated engine ran too evenly, see `v6_study/mixture.py`. Clutch pressed in a fuel cut: as v6.
- Level-2 monitor counter 0 of 12 in every run that reads it.
- `calsim check v7 --against v6`: nothing worse, 13 items better in Normal and 10 in Sport.

## What gets worse than v6, and why that is accepted

| Measure | v6 → v7 | Reason |
|---|---|---|
| `neutral.spread` (`calsim check` prints FAIL) | 450 → 450 rpm (Sport 420) | Not new: the same table as v6. The real firmware in the loop shows one resting speed (`neutral_hold.py`) |
| Getting on the gas at 3 to 13 km/h (scorecard): jerk, worst tenth; torque above the request, worst tenth | 11.3 → 12.6; 2.7 → 4.6 Nm | Row 1: the reserve makes torque arrive at once there. That is what the rolling starts lacked |
| Lifting off at 3 to 13 km/h: largest drop in 50 ms; jerk, worst tenth | 6.0 → 8.3 Nm; 11.4 → 13.2 | Rows 1 and 6. 23 recorded cases only. **Watch on the drive** |
| Pickups with the clutch switch pressed (foot on the clutch pedal): sag, worst fifth | 0.59 → 0.81 m/s² | Row 4: with the switch pressed the ECU loses the gear more often and takes the quick ramp. The three hardest presses are then near v4 (1.1 to 1.6). With the foot off the clutch pedal nothing changes |
| Two starts at 6 and 7 % pedal: lowest rpm | 717 → 640, 839 → 762 | 44 others gain more than 60 |
| Slowest pedal press, 0 to 5 % in 5 s: largest step in the request | 3.5 → 6.5 Nm | Row 3. Stock has 23.6 |

## Limits

- The driveline is fitted to one evening in 2nd gear and carried over to the other gears.
- In a start the recorded clutch is replayed. A real left foot reacts to the new engine behaviour.
- Starts with almost no gas gain little.
- The change from quick to gentle ramp as the ECU recognises the gear is simulated, not driven.
- Sport was checked with calsim and the build checks, not in the driveline simulation.

## Flash and first drive

```bash
git pull
python3 -m tools.simtec_flash flash -p /dev/ttyUSB0 --image ecu/simtec75/custom/out/SA58300A_custom_v7.dr --sha f2cecd12
```

It backs up the car's calibration first. Ignition on for 30 s without touching the pedal, start, idle for a minute. To go back, flash `out/SA58300A_custom_v6.dr` the same way (`--sha 5fddeaf0`).

Record with `--profile v7` ([check drive](../../../docs/CHECK_DRIVE.md)), warm:

1. **Parked:** rest your foot as lightly as you can. The revs stay near idle or a little above, not below. Then hold about 1200, 1500 and 2000 rpm, 20 s each.
2. **Parked:** a few short stabs from idle and from 1500 rpm. They answer at once.
3. **Set off in 1st** from standstill five times, then five times while rolling at 3 to 8 km/h.
4. **Slow down in 2nd with a light foot** from 20 to 8 km/h. No push from the engine by itself.
5. **Creep in traffic at 5 to 13 km/h,** on and off the gas. No nodding.
6. **2nd gear from 1000 to 1200 rpm, foot off, then press.** As v6. Once with the left foot resting on the clutch pedal: that one may be rougher.
7. **Roll in 2nd with both feet off.** The revs settle and do not drift up.
8. **Downshift 3rd to 2nd** with a blip.
9. **Sport last.**

If something is wrong: 1 → rows 3 and 6; 2, 8 or the clutch-pedal press in 6 → row 4; 3 → rows 1 and 4; 4 → rows 1 and 2; 5 → rows 1 and 6; 7 → row 5.

How the values were found: [v6 findings](../../../traces/drives/2026-12-24_0229_v6/findings.md) and the scripts in [`v6_study`](v6_study/README.md).
