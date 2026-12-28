# Simtec 75 calibration v5: design

> **Built 2026-12-22, not flashed: [CHANGES_v5.md](CHANGES_v5.md).** v4 is on the car (owner's report); the first v4 drive was recorded on 2026-12-23 ([findings](../../../traces/drives/2026-12-23_1814_v4/findings.md)).
> Two things differ from the first design: tip-in zone 1 stays at v4's `9`, and the light-pedal factor is gone by 20% pedal instead of 25%
> (see [Changed while building](#changed-while-building)). A third was added after two reviews, for downshift blips: tip-in zones 1 and 2 shorten above 14% pedal
> and zone 3 above 30% ([CHANGES_v5.md](CHANGES_v5.md), rows 4 and 5). The tables in Finding 2 are from the first design; the built image is in CHANGES_v5.md.
> Everything about v4 and v5 below comes from replaying stock, v2 and v3 recordings, not from measuring them on the car.

## What the owner reports on v4

Pedal response is good overall. Two things are not ([OWNER_COMPLAINTS.md, "V4 on the car"](../../../docs/OWNER_COMPLAINTS.md)):

1. Setting off in 1st while still rolling, the revs drop. From a standstill this is much milder or absent.
2. Getting back on the gas can hardly be done smoothly, also at higher rpm. The owner remembers v2 as smooth.

v4's direction is right (one behaviour everywhere, soft lift-off, slow fuel return). Its light-pedal rpm taper went too far.

## Finding 1: a rolling start has no air reserve

v4 made the standstill and moving pedal maps identical, but **the speed switch `E4C4` is still live**. It also scales the air
reserve `E596` (`0d211c`): 14–21 Nm of extra air held back by spark, so torque can rise at once when the clutch bites. Below 3 km/h the
reserve comes in, above 7 km/h it goes, in between it keeps its last state. Slowing from traffic and picking 1st again at
4–10 km/h therefore means no reserve. (`CHANGES_v4.md` called `E4C4` neutralised. That was wrong and is corrected.)

`E4C4` replayed from road speed matches 95% of 1,152 reads within 1 point. In the v2 and v3 rpm drops while setting off, matched
for pedal (±4 points) and starting rpm (±200):

| Medians, 21 rolling starts | Reserve off | Matched starts, reserve on |
|---|---:|---:|
| Torque short of the request, second half of the drop | 6.5 Nm | 2.0 Nm |
| Largest shortfall | 11.5 Nm | 4.0 Nm (reserve on is better in 20 of 21) |

- The recorded drops themselves were *not* larger when rolling (246 against 381 rpm): those starts also slip the clutch for less time.
  So the reserve explains slower catching, and is not proven to be all of what is felt.
- Below about 6 km/h, 1st gear with the clutch fully up turns the engine under 780 rpm. Some slip will always be needed there.
- The anti-stall filter (`0x7012B`) was the other suspect. Replay matches its reads (median error 0.000), but v2, v3 and v4
  differ by only 2–3 Nm in these drops. Leave it at `14`.

### How large the drop is at each speed (model, 2026-12-22)

[`v5_study/roll.html`](v5_study/roll.html) shows it interactively. Built from the v2/v3 recordings, no v4 drive yet:

- Engine inertia about 0.21 kg·m² (noisy fit). Request smoothing 0.12 s fitted on 95 starts with the reserve. With the reserve modelled,
  their torque replays with a median RMSE of 0.9 Nm; without it 2.5 Nm.
- Air delay comes from only 16 starts without the reserve and is loosely determined (RMSE about 4 Nm).
- Whole starts replayed from their own pedal and clutch load: median error in the rpm drop 37 rpm (83 with reserve), 39 rpm (12 without).
- Taking the reserve away from recorded starts that had it lowers the lowest rpm by 73 (median), 51 to 139 (quartiles).

Lowest rpm, v4 pedal map, assumed foot and clutch:

| Foot | Setting | 0 km/h | 2 | 3 | 4 | 6 | 8 |
|---|---|---:|---:|---:|---:|---:|---:|
| Gas and clutch together | v4, slowed from traffic | 906 | 938 | **771** | **706** | 819 | 1000 |
| | No reserve | 706 | 706 | 706 | 706 | 819 | 1000 |
| | v5 limits (also v4 after a full stop) | 906 | 938 | 938 | 938 | 938 | 1000 |
| Revs first, 12.4% pedal | v4, slowed from traffic | 846 | 869 | 845 | 905 | 1042 | 1188 |
| | No reserve | 749 | 796 | 845 | 905 | 1042 | 1188 |
| | v5 limits | 846 | 869 | 897 | 938 | 1052 | 1188 |

- v4 has a step at 3 km/h and two behaviours at the same speed, depending on whether the car stopped first. The owner described this on
  **stock** as E9 in [OWNER_COMPLAINTS.md](../../../docs/OWNER_COMPLAINTS.md).
- No reserve is even across 0 to 4 km/h, at the low level.
- The step is large only when gas and clutch come together. Across the other plausible delay, inertia and smoothing values the 4 km/h
  figure is 656 to 837 rpm without the reserve and 907 to 963 with it, so the order is firm and the size is not.
- Filter `0x7012B` at 20 instead of 14 would add about 5 to 20 rpm when setting off from rest. Left alone.

### What the reserves cost (`v5_study/fuel.py`)

There are two. `E596` (this one) needs a pressed pedal and rpm below 2496. It read zero in all 201 idle samples of the 2026-12-07 archive.
`D3E0` is the idle reserve, active only in the idle state. **Change 1 does not touch idle.**

243 minutes and 76 km of mostly slow driving, weighted with the ECU's consumption counter. Upper limits: all mapped reserve admitted, all
of it wasted.

| | Active time | Share of all fuel | Exhaust gas while active, ECU model |
|---|---:|---:|---:|
| `E596`, v4 limits | 9.3% | at most 3.0% | +12 to 24 °C, about 425 °C (max 573 °C) |
| `E596`, v5 limits | 12.2% | at most 4.0% | +12 to 24 °C, about 435 °C (max 573 °C) |

**Correction:** an earlier version of this table gave +190 to +300 K. That was an upper bound with every missing joule leaving in the gas,
not an estimate. The ECU's own exhaust model (`0ce92a`, retard map `0x920AA`) gives the figures above (`heat.py`). It is a model, not a
measurement. The same drives reach 820 °C in it under hard acceleration.

**Idle:** v2 to v4 raised the warm idle reserve (`0x7DB62`) by 25%, 6.1 to about 7.6 Nm. At warm 780 rpm and about 22 Nm the counter
reads 7.2/s on stock and 7.7 to 8.2/s on v2/v3, so **about 8 to 14% more idle fuel**. The reserve alone predicts about 5%; the rest is
unexplained, and there is only one stock evening to compare with. Warm idle was 13.6% of all fuel, so this is 1 to 2% overall.
The owner now praises rolling on idle in 1st and 2nd (stock complaint E21), and the idle reserve may contribute. Keep it in v5; trying the
stock map is a separate test.

### Could the reserve do more? (2026-12-22, `options.py`, `unified.py`)

The factory throttle control has no manifold-filling term (note 29 §2.4): it opens to the steady position for the request and waits. No
calibration value adds one. The reserve is the only calibration lever that gets air in early. Today it is off in normal driving.

Recorded tip-ins from overrun below 2900 rpm, v5 pedal map and ramps, median time until the engine pulls. Range = two air delays (fitted
480/0, faster 200/40 ms at 1000 rpm). v4 as built, with its own map and ramps: 420 to 530 ms.

| Reserve | Extra fuel, at most | Until it pulls | Rolling starts |
|---|---:|---:|---|
| v4 limits | 3.0% | 360 to 470 ms | step at 3 km/h |
| v5, 11/13 km/h | 3.9% | 360 to 470 ms | even |
| v5, 11/13 km/h, half the Nm | 2.3% | 360 to 470 ms | even, up to about 30 rpm lower, 140 with the slower air fit |
| Today's map at every speed | 11.4% | not worth it | even |
| **One map C, every speed, light torque only** | **4.8%** | **250 to 375 ms** | even, up to about 20 rpm lower, 120 with the slower air fit |

Map C: about 10 Nm up to 1500 rpm, 7 to 8 Nm at 2000 to 2500 rpm, only at light torque, zero by 3000 rpm. It needs no speed switch. It can also be limited by speed (`speed.py`): up to 25/30 km/h
it costs at most 3.4% and pulls after 400 ms, up to 35/40 4.1% and 380 ms, up to 50/55 4.6% and 375 ms (no limit: 4.8%, 375 ms). The speed
switch fades over time once a limit is crossed, not in proportion to speed. Of 133 recorded tip-ins (all above 13 km/h by selection), 58%
were below 35 km/h and 84% below 50. **Not in v5 yet:**

- In normal driving spark follows the air (`E5A4` = 1). Extra air then becomes torque until `0x70594` has handed over, so a pickup could
  kick. The simulation assumes the hand-over is finished.
- Modelled jerk is slightly higher: 4.4 against 4.2 with 400/0 air delay, 4.8 against 4.7 with 200/40.
- Level 2 has not been checked with a reserve at speed.

### Other causes, not covered by the reserve

- **v4 itself:** pedal map and tip-in ramps cost about 80 to 100 ms against v2 (Finding 2). v2's map and filter also hold about 50 to 75 rpm more
  when setting off from rest (`styles.py`).
- **Cam timing** (in neutral it is what makes held revs collapse, 2026-12-23): warm light load at 1000 to 2500 rpm runs 39° exhaust retard. On a larger press both cams must swing back, 0.3 to 0.6 s at
  1000 rpm (note 30 §4.2). Stock in every version. Test by logging cam positions in presses before changing it.
- **Fuel trim:** long-term trim reads +10.2 to +11.7% on petrol and LPG; its limit is +12%. The ECU's torque figure cannot show a lean
  hesitation. Find the cause (see the "Fuel & leak" dashboard page) before judging small tip-in changes. An air leak is
  one candidate and is not confirmed ([note 33](../re/notes/33_lambda_ctrl.md), Q3).
- **Beyond the ECU's estimate:** too few clean presses to compare LPG with petrol (5 to 8 each).

## Finding 2: v4 moved the start of drive deeper into the pedal

The throttle only starts opening once the request reaches about zero net torque; below that the ECU works with spark. Pedal
position where the steady request crosses zero:

| rpm | Stock (moving) | v2 | v3 | v4 | **v5 candidate** |
|---:|---:|---:|---:|---:|---:|
| 1200 | 3.0% | 2.7% | 3.5% | 3.4% | **3.0%** |
| 1600 | 6.5% | 7.6% | 7.7% | 9.3% | **6.8%** |
| 2000 | 6.0% | 6.7% | 6.8% | 9.2% | **6.9%** |
| 2400 | 6.4% | 6.5% | 6.6% | 9.8% | **7.3%** |
| 2800 | 7.5% | 6.7% | 6.8% | 10.7% | **7.9%** |
| 3200 | 8.9% | 6.9% | 7.0% | 11.3% | **8.4%** |

v4 also lengthened the first two tip-in zones to 80 and 130 ms, then goes about seven times faster above roughly +13 Nm. The
intake adds about 0.2 s of its own. Result: wait, press further, then it arrives at once.

133 recorded v2/v3 tip-ins, same foot movement through each version (ramp replay checked against `E58A` reads: median error 0.1 Nm;
then a fitted intake lag and a simple driveline with slack):

| Medians | v2 | v3 | v4 | **v5 candidate** |
|---|---:|---:|---:|---:|
| ≥1900 rpm: time until the engine pulls | 480 ms | 500 ms | 585 ms | **520 ms** |
| ≥1900 rpm: pedal at that moment | 11.4% | 11.8% | 15.1% | **11.8%** |
| ≥1900 rpm: presses that never reach drive | 0% | 0% | 11% | **0%** |
| Firm (≥40% pedal): time until the engine pulls | 190 ms | 210 ms | 300 ms | **230 ms** |
| Firm: modelled jerk | 12.3 | 11.9 | 12.9 | **9.1** |

For light presses the modelled jerk of v4 is *lower* than v2 with the same foot. The replay cannot show the driver pressing further
because nothing happens, which is the proposed reason it feels worse. v5 should match v2 on light presses and beat it on firm ones.

### Why v4 had the taper, and how v5 keeps its benefit

v3 hunted at a held 2000 rpm in neutral because the start of drive moved to *less* pedal as rpm rose (7.7% at 1600, 6.6% at 2400), so
more rpm meant more torque. It only has to rise gently with rpm. v5 raises the low end slightly and tapers mildly. Slope at the balancing
pedal, Nm per 1000 rpm (negative steadies itself):

| rpm | v3 | v4 | **v5 candidate** |
|---:|---:|---:|---:|
| 1800 | +7.5 | +1.1 | **−1.1** |
| 2000 | +4.5 | −1.7 | **−2.3** |
| 2400 | −0.3 | −5.0 | **−4.0** |

## Proposed changes from v4

| # | Item | v4 | **v5** | Purpose |
|---|---|---:|---:|---|
| 1 | Reserve speed limits `0x7045E` / `0x7045D` | 3 / 7 km/h | **11 / 13 km/h** | Reserve ready for 47 of 48 recorded rolling starts (v4: 21) |
| 1 | Reserve fade in `0x705A8` / out `0x705AA` | 3277 / 328 (0.4 / 4 s) | **1311 / 1311 (1 / 1 s)** | No sudden extra air when slowing on a light pedal; gone sooner after setting off |
| 1 | Spark hand-over `0x70594` | 360 (1.8 s) | **1311 (0.5 s)** | Spark holds the reserve back as it builds. Also makes a tip-in after a short fuel cut like one after a long cut |
| 2 | Pedal maps, all four | taper 0.70 at 2000 rpm | **light-pedal factor `1.00 1.02 1.08 1.15 0.98 0.89 0.85 0.82 0.75`** at `1000 1200 1400 1600 2000 2400 2800 3200 4000` rpm, full to 8% pedal, gone by 20% (**since 2026-12-23** `1.00 1.13 1.27 0.98 0.86 0.81 0.77 0.72` at `1000 1200 1600 2000 2400 2800 3200 4000`) | Drive begins at 7–8% pedal again. It was *not* steady in neutral: see CHANGES_v5, "Holding revs in neutral" |
| 3 | Tip-in passes, Normal Z1 / Z2 / Z3 | 9 / 14 / 12 | **9 / 10 / 24** (80 / 90 / 230 ms) | Less waiting, no rush at the end |
| 3 | Tip-in passes, Sport Z1 / Z2 / Z3 | 6 / 10 / 8 | **6 / 8 / 20** (50 / 70 / 190 ms) | The same in Sport |

- One value for every gear, neutral included, and no dependence on how far the pedal is pressed. A pedal-dependent third zone was tried
  and gave nothing over the flat `24`.
- Unchanged: launch lift below 1000 rpm, anti-stall, lift-off ramps, fuel return, idle, fan, A/C, fuelling, base spark, knock, limiters. The
  owner has not commented on v4's lift-off or fuel return, so there is no reason yet to touch them.
- Sport uses the same light-pedal factor on its own curve (`sport.py`): drive begins at 5.0% pedal at 2000 rpm (v4 6.7%).

Changes 1 and 2+3 answer different complaints. They can go in one flash because one acts below 13 km/h with the clutch and the other on
pedal pick-up while driving. If only one flash is wanted first, 2+3 is the better supported for tip-in and 1 for rolling starts.

## Changed while building

- **Zone 1 stays at `9`.** The first design had `4`. `jumpy.py` replays the 90 recorded tip-ins that start in fuel cut, with the spark hand-over:
  `4` gave a first 50 ms step of 9.9 Nm against 7.5 Nm with `9` (v3 10.3, v4 7.9), and the engine pulled no sooner (485 ms both). v3's short
  zone 1 is what the owner called "extremely jumpy". The cost of keeping `9` is about 40 ms on firm presses (270 against 230 ms, v4 300).
- **Pedal factor gone by 20%, not 25%.** The existing neutral check in `build.py` failed at 12.5 and 14.9% pedal between 1200 and 1600 rpm
  (torque up to 0.7 Nm higher at the higher rpm). Fading sooner passes it and leaves the pedal where drive begins unchanged.
- New checks in `build.py`: neutral slope at the balancing pedal in Normal and Sport, reserve limits, and spark never slower than the reserve builds.

## Costs and open points


- **Reserve burns fuel and heats the exhaust**, on both fuels, because spark is retarded while it is held. It would cover 12.4% of the
  recorded driving against 9.7% now. Stock already does this at crawling speed after a stop.
- `E4C4` (searched in all decompiled functions) is read only by the pedal lookup and the reserve, and the first no longer matters with equal maps. `0x70594` also applies during
  fuel cut and cold catalyst heating: check a cold start.
- The Level-2 monitor sees the same reserve as in a standing start today. The Normal candidate map stays under its pedal ceiling (closest
  0.33 points). All `build.py` checks pass on the built image.
- The simulation is for ranking versions. Its jerk numbers are not measurements. The intake lag (0.18 s) was the slowest value tried in the
  fit. With 0.12 s v4's firm-press jerk drops below v2's (10.9 against 12.3); v5 stays lowest at 0.12, 0.18 and 0.22 s.

## Before flashing

One v4 recording of 15 to 20 minutes with one command: [CHECK_DRIVE.md](../../../docs/CHECK_DRIVE.md). It should show `E596` at zero in the rolling starts and drive beginning at 9–11% pedal. If the rolling drop also happens with the reserve
present, change 1 is not the cure. The same drive on v5 is the comparison.
