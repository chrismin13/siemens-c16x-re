# Simtec 75 custom calibration v6

> **On the car on 2026-12-24. [First drive](../../../traces/drives/2026-12-24_0229_v6/findings.md): better than v5; standing starts as simulated, rolling starts and short blips not.** Next: [v7](CHANGES_v7.md), which replaced it the same day. Target: `O758301C` + `SA58300A`, 2007 Astra-H `Z16XER` manual, petrol and LPG.
> File `out/SA58300A_custom_v6.dr`, SHA-256 `5fddeaf0…`, CRC `0xb0ea`. Diff and automated checks: [DIFF_v6.md](DIFF_v6.md), charts: `compare_v6.html`.
> **As on v5: a flick of the key cranks for up to 2 s, also with a gear in and the clutch up (the car moves). Flick it in neutral only. Ignition off stops it.**

**Based on v4, not on v5.** v5's pedal map, its reserve changes (rows 1 and 10, the cause of the swinging revs) and its ramps are gone.

## What it is for

1. **The one-two:** the car accelerates, hesitates, then accelerates harder. The engine swings against the driveshafts, worst when the press starts with the foot off
   ([v6 study](v6_study/README.md), [test drive](../../../traces/drives/2026-12-23_2352_v5/findings.md)).
2. **"Power is gone" when setting off in 1st.** A different cause: with a light foot the request hardly rises when the clutch pulls the revs down.
   On 2026-12-23 at 23:53 the pedal stayed at 9 % and the revs fell from 1526 to 690.

## What changed from v4

| # | Item | v4 | **v6** | Why |
|---|---|---:|---:|---|
| 1 | Tip-in through the slack, zone 2 Normal / Sport (`0x922E4` / `0x92460`) | 14 / 10 passes | **30 / 22** | About 60 Nm/s across the slack instead of about 140 |
| 2 | Tip-in above it, zone 3 Normal / Sport (`0x922F0` / `0x9246C`) | 12 / 8 | **60 / 45**, at 800 rpm and below 30 / 22 | Torque builds at up to about 160 Nm/s. Quicker at 800 rpm, so torque is there when the clutch bites |
| 3 | Pedal factor of those ramps (`0x92344` / `0x92350` / `0x9235C`), from 2016 rpm up only, at 30 / 60 % pedal | 1 / 1 | **zones 1+2: 0.47 / 0.18, zone 3: 0.78 / 0.16** | Keeps downshift blips quick. At 800 rpm the factor stays 1; in between it changes gradually |
| 4 | All four pedal maps, light pedal: extra share of the torque range at 800 / 1000 / 1200 / 1600 / 2000 / 2400–2800 rpm | – | **+20 / +14 / +7 / +2.5 / −0.5 / −1.5 %** | The engine pushes back when the revs sag. Full from 7.5 to 12.5 % pedal, 30 % of it at 2.4 %, gone at 40 % |
| 5 | Staged fuel return ends at once when the revs fall this fast (`0x709F0`) | −62 | **−25** | v5's row 9: v4 nearly stalled with the clutch pressed during a fuel cut |
| 6 | One-touch start, wait after a failed start, cruise 10 km/h per click | stock | **as v5** | Owner's wishes, unchanged from what is on the car |

Rows 1 to 4 have the same values in every gear and in neutral. Row 4 at 9 % pedal, 1000 rpm: about 45 Nm instead of 27 (stock standing still: 60).

## Simulated results

Real firmware with a simulated intake, engine, clutch and elastic driveline (`tools/simtec_emu/driveloop.py`), the recorded foot, and in starts the recorded clutch.

| | stock | v2 | v4 | v5 | **v6** |
|---|---:|---:|---:|---:|---:|
| 36 pickups from below zero torque: sag in the middle, m/s², median | 0.62 | 0.74 | 0.67 | 0.78 | **0.51** |
| same, worst fifth starts at | 0.78 | 1.04 | 1.01 | 1.07 | **0.59** |
| the two hardest presses of the 23:52 drive (54:58, 56:17) | 1.6, 1.8 | 1.6, 1.7 | 1.5, 1.7 | 1.5, 1.7 | **0.8, 0.6** |
| same pickups: until the car pulls, ms | 425 | 320 | 380 | 358 | **420** |
| 31 pickups from already on the gas: sag, median / worst fifth | 0.19 / 0.51 | 0.19 / 0.62 | 0.14 / 0.57 | 0.18 / 0.47 | **0.21 / 0.42** |
| 164 first-gear starts: lowest rpm, median (corrected after the first drive, see below) | 770 | 803 | 773 | 789 | **833** |
| same, fell below 700 rpm | 34 | 39 | 57 | 53 | **34** |
| the 23:53 start (recorded: 690 on v5) | 959 | – | 685 | 693 | **951** |

- **The starts were first published too well** (median 894, 22 below 700, light foot 814): the simulation gave every start the standstill air reserve, also those already rolling, and looked for the lowest revs only after the highest peak. Both fixed in `lab6.py`.
- **Pickups already on the gas do not improve in the median** (0.14 on v4, 0.21 on v6), only the worst ones do.
- **Neutral, foot still, parked:** steady at every pedal tried, petrol and LPG, also with a livelier engine than fitted (widest swing 51 and 79 rpm in the standard test; an extra run at more pedals, on the build before the 800 rpm row, had one cell at 181).
  v4 jumped about 1000 rpm between 9.5 and 10 % pedal; v6 moves up more evenly.
- **Rolling in neutral above 7 km/h** at 3 % pedal the revs swing by up to 210 rpm (v4: up to 240, at 4 to 5 %). With the harsh engine it is large in both versions. Not solved.
- **Clutch pressed in a fuel cut:** lowest rpm as v5 (742 and up; v4 647).
- Steady light pedal in 1st to 3rd: no more surging than v4. Level-2 monitor counter 0 in every run.

## What gets worse than v4, and why that is accepted (`calsim check`)

| Measure | v4 → v6 | Reason |
|---|---|---|
| Firm press: until it pulls; pedal at that moment | 280 → 325 ms; 24 → 28 % (Sport 210 → 265 ms) | The price of row 1. The owner prefers a predictable pull and does not mind pressing further |
| 1900 rpm and up: until it pulls; pedal | 640 → 735 ms; 13.3 → 14.8 % (Sport 455 → 510 ms) | Rows 1 and 4, light presses |
| Sport, out of fuel cut: until it pulls | 440 → 470 ms | Row 1 |
| Downshift blips: revs the torque can add, median / weakest fifth | 632 → 548 / 388 → 251 rpm (Sport 1090 → 804 / 761 → 426) | Only blips below 1500 rpm lose: 712 → 321 there, against 519 → 661 at 1500 to 2000 and 691 → 1217 at 2000 to 2600. A full-pedal press at low rpm is exactly where the one-two is worst, and the ECU settings used here cannot tell the two apart. **Driven: a short stab from idle feels dead** (0.2 s: +965 → +287 rpm). The ramps have separate columns for "no gear", which could tell them apart |

Against v5 the check lists 23 items as worse, nearly all of them speed of response: v5 starts pulling sooner at a lighter pedal and blips higher. v5 is not a target.
`neutral.spread` in calsim still predicts two resting speeds 450 rpm apart (v4 900). The real firmware in the loop shows one.

## Limits

- The driveline is fitted to one evening in 2nd gear and carried over to the other gears.
- In a start the recorded clutch is replayed. A real left foot reacts to the new engine behaviour.
- Before the correction: **starts with almost no gas (under 8 % pedal) gain little**, about 15 to 30 rpm. A stall-prone release without gas stays one.
- Before the correction above, in 7 of 150 starts the simulated lowest revs were over 60 rpm lower than on v4 (53 over 60 higher), mostly with 18 to 38 % pedal, where the slower ramp counts. All 7 stayed above 950 rpm.
- With the engine idling the first touch of the pedal raises the revs more than on v4 (3 %: 1458 against 1293 rpm at the peak; v5 1422, stock 1461).
- Sport was checked with calsim and the build checks, not in the driveline simulation.

## Flash and first drive

```bash
git pull
python3 -m tools.simtec_flash flash -p /dev/ttyUSB0 --image ecu/simtec75/custom/out/SA58300A_custom_v6.dr --sha 5fddeaf0
```

It backs up the car's calibration first. Ignition on for 30 s without touching the pedal, start, idle for a minute. To go back, flash `out/SA58300A_custom_v4.dr` the same way (`--sha 9cd0d275`).

Record with `--profile v6`, warm:

1. **Parked:** foot still at about 1200, 1500 and 2000 rpm, 20 s each. The revs stay put. Then one light touch from idle: no unwanted jump.
2. **Set off in 1st** five times with your normal light foot, also while rolling at walking pace. The revs should settle near 900 to 1000 and the car keep pulling.
3. **2nd gear from 1000 to 1200 rpm, foot off, then press:** gentle, medium, hard. Then the same already slightly on the gas. One pull, no pause; it starts slightly later than v5.
4. **Creep in 1st and 2nd at a light pedal:** no nodding, not too eager.
5. **Downshift 3rd to 2nd** with your usual blip at 2000 rpm and above, then once near 1300 rpm, where it is weaker than on v4.
6. **Press the clutch while braking without gas** at 1300 to 1500 rpm: the revs settle at idle.
7. **Sport last.**

If something is wrong: 1, 2 or 4 → row 4; 3 → rows 1 and 2; 5 → row 3; 6 → row 5.

Study script: [`v6_study/lab6.py`](v6_study/lab6.py) (`cases` once, then version names or `v6+z3=48,…`).
