# Simtec 75 custom calibration v5

> **On the car since 2026-12-23 20:27. The owner calls it undrivable ([drive](../../../traces/drives/2026-12-23_2036_v5/findings.md)): do not flash it again.** Target: `O758301C` + `SA58300A`, 2007 Opel Astra-H `Z16XER` manual (petrol & LPG).
> **There is one v5: `out/SA58300A_custom_v5.dr`, SHA-256 `09f06a61…`.** It was rebuilt several times on 2026-12-22 and twice on 2026-12-23; earlier builds are only in the git history. It runs on the stock
> program that is on the car. The files in [../program](../program) are a different project and the flasher refuses them.
> **New in this build: a flick of the key cranks for up to 2 s. Never flick the key with a gear in and the clutch up: the starter pushes the car. Ignition off stops it.**
> The original pedal studies used stock, v2 and v3 recordings, before the first [v4 drive](../../../traces/drives/2026-12-23_1814_v4/findings.md) (2026-12-23). That drive supports changes 1 and 2.
> **Rebuilt 2026-12-23 with row 9:** a proposed fix for v4's near-stall with the clutch pressed.
> **Rebuilt again the same evening with row 10 and a steeper light-pedal map (row 2)**, after the [parked test on v4](../../../traces/drives/2026-12-23_1929_v4/findings.md): the revs sagged from 2050 to 1370 with the foot still.
> The model predicts a similar drop for the build before (`7786e999…`). Fuel return, ramps, blips, starter and cruise are unchanged from it.
> **Parked test on v5, 2026-12-23 20:30: row 10 has a side effect.** The slide is gone, but below about 1600 rpm the revs swing by 300 to 600 rpm with the foot still, because without the reserve every correction waits for the air. [Findings and remedy](../../../traces/drives/2026-12-23_2030_v5/findings.md). The section "Holding revs in neutral" below predicted steady revs and was wrong about that.
> **Review, 2026-12-23** (before the flash). I recommend waiting to flash. In the starter simulation with the clutch up and the engine stopped, a 0.2 s key turn gave 0.2 s of cranking on v4 and 2.01 s on v5. Keep the v4 starter setting until a clutch check is available.
> [Braking in gear](#fuel-return-with-the-clutch-pressed-row-9) can also trigger row 9. [The latest replay](#known-trade-offs-against-v4) includes v4 and shows a longer wait for engine braking after lifting off.

| File | What it is |
|---|---|
| `out/SA58300A_custom_v5.dr` | The calibration, both checksums fixed (CRC `0x894f`, Level-2 sum `0xa65b848a`, SHA-256 `09f06a612afab3a6…`) |
| `DIFF_v5.md` | Generated parameter and byte diff against stock, plus the automated checks |
| `compare_v5.html` | Stock vs v5 charts (Normal and Sport) |
| [DESIGN_v5.md](DESIGN_v5.md) | Why, with the measurements; scripts in `v5_study/` |

Build and check: `python3 ecu/simtec75/custom/build.py v5`

## Why

The owner likes v4's pedal response overall, with three complaints ([OWNER_COMPLAINTS.md](../../../docs/OWNER_COMPLAINTS.md)):

1. The revs drop when setting off in 1st while still rolling, much less from a standstill. The setting-off air reserve was off above 3 to 7 km/h.
2. Getting back on the gas can hardly be done smoothly. v4 moved the start of drive to 9 to 11% pedal, then torque arrived quickly.
3. Added 2026-12-23: with the foot still in neutral the revs do not stay where they are ("This did not happen on stock").

## What changed from v4

Everything not listed is identical to v4, including idle, the idle reserve, launch lift, anti-stall, lift-off ramps, fuel return patterns, fan, A/C,
fuelling, base spark, knock and limiters.

| # | Item | v4 | **v5** | Expected effect |
|---|---|---:|---:|---|
| 1 | Air reserve on below / off above (`0x7045E` / `0x7045D`) | 3 / 7 km/h | **11 / 13 km/h** | Rolling starts get the same help as standing ones |
| 1 | Reserve fade in / out (`0x705A8` / `0x705AA`) | 0.4 / 4 s | **1 / 1 s** | No sudden extra air when slowing on a light pedal, gone sooner once moving |
| 1 | Spark hand-over (`0x70594`) | 1.8 s | **0.5 s** | Spark holds the extra air back as it builds |
| 2 | Pedal maps, all four, 1200 rpm and up below 20% pedal | 0.95 / 0.80 / 0.70x at 1200 / 1600 / 2000 rpm | **1.13 / 1.27 / 0.98x, 0.72x at 4000** | Drive begins at 7 to 8% pedal again. The request rises when the revs sag, so they are caught |
| 3 | Tip-in ramps Normal, zones 1 / 2 / 3 (`0x922D8/E4/F0`) | 80 / 130 / 110 ms | **80 / 90 / 230 ms** | Drive starts sooner, then builds instead of rushing in |
| 3 | Tip-in ramps Sport (`0x92454/60/6C`) | 50 / 90 / 70 ms | **50 / 70 / 190 ms** | The same in Sport |
| 4 | Pedal factor of tip-in zones 1 and 2 (`0x92344` / `0x92350`, shared by Normal and Sport) at 0 / 14 / 30 / 60% pedal | 1 / 1 / 1 / 1 | **1 / 1 / 0.66 / 0.35** | A sharp downshift blip gets through engine drag sooner: zones 1 + 2 take 170 ms on a light press, 110 at 30%, 60 at 60% (Sport 120, 80, 40) |
| 5 | Pedal factor of tip-in zone 3 (`0x9235C`, shared) at 0 / 14 / 30 / 60% pedal | 1 / 1 / 1 / 1 | **1 / 1 / 1 / 0.5** | A full-pedal blip builds torque as quickly as v2: zone 3 takes 230 ms up to 30% pedal and 120 ms from 60% (12 passes, the value of v2 and v4). Sport 190 and 100 ms |
| 6 | One-touch start (`0x7075A`) | 0.01 s | **2 s** | Flick the key and let go: the starter keeps turning until the engine runs |
| 7 | Wait after a start that failed (`0x7033D`) | 1 s | **2 s** | More time for the engine to stop before another attempt |
| 8 | Cruise buttons, step per click / furthest from the real speed (`0x708AA` / `0x70894`) | 2 / 20 km/h | **10 / 35 km/h** | 10 km/h per click, by the ECU's (real) speed |
| 9 | Staged fuel return ends at once when the revs fall this fast (`0x709F0`, signed) | −62 (2000 rpm/s) | **−25 (800 rpm/s)** | Smaller simulated rev dip with the clutch pressed. Braking in gear can also bring all injections back early |
| 10 | Reserve at light load from 1216 rpm up (`0x74806`, `0x7DC14/24/34`) | full (10 to 19 Nm) from 10 Nm requested | **none below 36 Nm, full from 50 Nm** | Steadier revs in the neutral simulation. At lower rpm the reserve also shrinks under light load |

One value for every gear and for neutral. Rows 1 to 5, 9 and 10 are derived from this car's own recordings.

### Starter and cruise buttons (rows 6 to 8, the owner's wishes of 2026-12-22)

- **Start:** checked by running the real starter routine (`0ce35c`) in the emulator. Key let go after 0.2 s: v4 stops cranking at 0.2 s, v5 goes on until the engine
  runs, or until 2 s after cranking began. Key held: the same as before. The starter still drops by itself at 896 rpm (608 when warm) and never cranks a running engine.
  Three recorded starts needed 0.30 to 0.55 s to 896 rpm, so 2 s leaves room for a cold one. Not longer, because of the warning above: nothing on a manual checks the clutch or neutral. Program p2 adds a clutch check.
- **Wait:** 2 s is GM's own value in three sibling calibrations (`TD/TH/TM58103A`). Whether it cures the grinding (M4) is open. A key that stays held cranks again when the wait is over.
- **Cruise:** 10 km/h per click at the owner's request, until program p2 is on the car: there clicks are 2 km/h again and a held button jumps in tens (p2's build sets that by itself). 83 goes to 93 and 73, not to 90 and 80: landing on multiples of 10 needs the program change ([../program/README.md](../program/README.md)). A held button and SET work as before.
  The speedometer reads higher than the ECU speed. Clicks that would put the target more than 35 km/h above or below the real speed are ignored, so three quick clicks count and a fourth only once the car has caught up; minimum 25 km/h as before.
- **Overheat warning:** not possible with the calibration. The red lamp's temperature looks like a setting of the clocks ([IPC_CONFIG.md](../../../docs/IPC_CONFIG.md)); a chime is in program p2. Since v2 this calibration does have the fan on at 100 and 105 °C, the thermostat forced open at 106 °C and the A/C off at 112 °C.

### Fuel return with the clutch pressed (row 9)

On v4 the revs fell below 720 rpm in 9 of 19 clutch presses during a fuel cut ("the engine almost died there", [drive](../../../traces/drives/2026-12-23_1814_v4/findings.md)),
because the three-step return runs at half fuel while the revs fall. [`v5_study/clutch_cut.py`](v5_study/clutch_cut.py) runs the real firmware injection by injection
with a simulated engine. With 10 Nm more drag than the ECU assumes it gives what the car did (v4 recorded 644 to 720 in those nine):

| Lowest rpm, clutch pressed at 1230 to 1650 rpm | stock | v2 | v3 | v4 | v5 before | **v5** |
|---|---:|---:|---:|---:|---:|---:|
| Petrol, +10 Nm drag | 738–744 | 745–751 | 724–750 | 689–709 | 676–710 | **747–751** |
| LPG (8% less torque), +10 Nm drag | 732–740 | 740–746 | 702–722 | 647–691 | 660–696 | **742–746** |
| Seconds until the ECU stops skipping injections, clutch / in 3rd at 900 N | 0.7–1.0 / 0.9 | 0.9–1.1 / 0.8 | 0.5 / 0.85 | 0.45 / 0.85 | 0.45 / 0.85 | **0.02–0.05 / 0.85–0.86** |

- In the original third-gear study, −16 gives the same result as −25. −35 does too, except with little engine drag, where it no longer triggers. In the [recorded falls](../../../traces/drives/2026-12-23_1814_v4/findings.md), 18 of 18 v4 clutch presses reached −25. Of 50 moving in-gear cases across v2 to v4, 3 reached it within four injection events. All three were braking in 2nd.
- **The trigger is falling rpm.** In `clutch_cut.py`, use `GEAR = 2` and `coast(name, car, 0, brake=3800)` with 10 Nm extra drag and the clutch up. The ECU ended staging after 20 ms on both simulated fuels. Both took 620 ms with just the old threshold restored (`v5+709F0=-62`). From 100 to 150 ms after cut ended, mean net torque (`true_nm - drag()`) went from −34.0 to −17.0 Nm on petrol and −34.1 to −18.5 Nm on LPG. The engine still slowed the car, but less. These are brief model results under braking. Actual wheel torque and how the change feels are unknown.
- The ECU command comes before combustion. In 3rd with 10 Nm extra drag on simulated petrol and the clutch pressed at 1400 rpm, the command cleared at 20 ms and the first firing followed at 80 ms. The rpm minima already include [that delay](../../../tools/simtec_emu/engineloop.py).
- **What to notice:** with the clutch pressed all fuel comes back in one step. The engine is not connected to the wheels then, so it should not be felt.
- Level-2 counters stay at 0 in all runs. `0x709F0` is read only here and is not in a Level-3 range.

## Expected behaviour (`v5_study/built.py`, values read from the built image)

| Normal, medians of recorded foot movements | v2 | v3 | v4 | **v5** |
|---|---:|---:|---:|---:|
| 1900 rpm and up: time until the engine pulls | 480 ms | 500 ms | 585 ms | **520 ms** |
| 1900 rpm and up: pedal at that moment | 11.4% | 11.8% | 15.1% | **11.8%** |
| 1900 rpm and up: presses that never reach drive | 0% | 0% | 11% | **0%** |
| Firm press (40% and up): time until it pulls | 190 ms | 210 ms | 300 ms | **250 ms** |
| Firm press: modelled jerk | 12.3 | 11.9 | 12.9 | **12.0** |
| Out of fuel cut: first 50 ms step | 10.7 Nm | 10.3 Nm | 7.9 Nm | **7.5 Nm** |

- **Light presses have slightly more modelled jerk than v4** (3.4 against 2.9), about the same as v2 and v3, because the same foot now asks for more torque.
- **Sport is clearly stronger on light pedal than in v4**: drive begins at 5.0% pedal at 2000 rpm (v4 6.7%), and light presses pull about 130 ms sooner.
- Rolling start, gas and clutch together, lowest rpm in the model at 3 / 4 / 6 km/h: v4 771 / 706 / 819, **v5 933 / 933 / 933** in the latest Normal replay. This assumes the reserve has finished fading in below 11 km/h. It takes a second to build. Starting the same 6 km/h simulation with only 30% of the reserve enabled (`w = 0.7` in `clutch_start`) gave 878 rpm.
- Fuel: the setting-off reserve costs at most about 4% of all fuel in slow traffic driving, v4 at most 3%.

## Holding revs in neutral (row 10 and row 2, 2026-12-23)

> The table below is about where the revs rest. In the car they do not settle there below about 1600 rpm: see the note at the top.

"Again, it doesn't. It doesn't stay at a certain point. I'm not moving my foot right now." In the [parked test](../../../traces/drives/2026-12-23_1929_v4/findings.md) on v4 the revs went from 2050 to 1370 rpm
at a still 9.4% pedal on petrol, and from 1900 to 1400 at 8.6% on LPG. v3 had done the same on 21 December.

**Why:** the revs sag a little → the setting-off reserve grows from 7 to 19 Nm → more air per stroke makes the ECU retard the exhaust cam from 5 to 36° → that costs up to 8 Nm on
petrol (about 3 to 4 on LPG) which the ECU's torque figure does not show → the revs sag more. The cam map is stock. The reserve map was stock through the previous v5 build. Stock hides it while standing, because its standstill pedal
map asks for about 17 Nm more at 1600 rpm than at 2000. v1 to v4 replaced that map with the moving one (it was also what sent the revs to 1100 at a touch, complaint E2), and it rises by only 1 to 2 Nm.

**Speeds the revs settle at, by pedal held still** (`python3 -m tools.calsim hold`, and the real firmware with the measured cam loss in [`v5_study/neutral_hold.py`](v5_study/neutral_hold.py)):

| Parked | stock | v2 | v4 | v5 before | **v5** |
|---|---:|---:|---:|---:|---:|
| Gap between two resting speeds of one pedal position | 140 rpm | 850 | 900 | 960 | **0** |
| Revs lost to 2 Nm more load, worst pedal | 260 rpm | 910 | 950 | 1040 | **270** |
| Same, rolling in neutral above 13 km/h | 740 rpm | 840 | 540 | 410 | **270** |
| Real firmware, petrol, fixed pedal within each version, from above / from idle | 1921 / 1916 | – | 2345 / 1504 | 2394 / 1503 | **2229 / 2223** |

- The petrol examples use different pedal positions (9% for v4, 6.5% for v5). Compare the gap within each pair. The model was fitted to warm readings around 1100 to 2400 rpm. At 10% on simulated LPG from idle, v5 passed the script’s 3600 rpm stop. That is outside the measured range and does not establish where the real engine would settle.
- Both changes are needed: the reserve alone leaves 410 rpm lost to 2 Nm, the map alone two resting speeds 640 rpm apart.
- It holds if the cam costs 30% more than measured. At 50% more there are again two resting speeds 350 rpm apart (stock 280).
- Between about 1500 and 2000 rpm the pedal stays sensitive: 1% of pedal moves the revs by about 400 rpm (stock about the same). Slow drift by 100 rpm or so remains normal.
- **Driving:** against the build before, `calsim check` finds nothing worse in 214 presses, 400 lift-offs and 74 blips; light presses pull 40 ms sooner. Setting off in the real firmware is the same or better
  (up to 50 rpm higher) except at a bare 5% pedal with the revs held first: about 25 rpm lower.
- Not done: moving the exhaust cam map itself. It would remove the cause, but it also changes fuel use, exhaust gas and knock, which the simulation cannot show.

## Downshift blips (2026-12-22)

The owner, asked about v4: "downshifts are a but worse indeed compared to v2". The recordings hold 50 sharp downshift blips (8 stock, 21 v2, 21 v3): full
pedal within about 50 ms, held about 0.4 s, and **starting about 0.1 s before the clutch**. Replayed with `calsim` (`blip.*`, medians):

| | stock | v2 | v3 | v4 | v5 first | v5 row 4 only | **v5 now** |
|---|---:|---:|---:|---:|---:|---:|---:|
| Normal: until the engine pulls, ms | 120 | 160 | 180 | 260 | 240 | 170 | **170** |
| Normal: revs the torque can add | 1417 | 1326 | 1177 | 728 | 640 | 840 | **1063** |
| Normal: same, weakest 20% | 951 | 966 | 817 | 412 | 366 | 491 | **714** |
| Sport: revs the torque can add | 1638 | 1493 | 1496 | 1192 | 929 | 995 | **1182** |
| Normal: firm press jerk, median / roughest 10% | 9.9 / 13.7 | 15.3 / 22.2 | 15.2 / 21.8 | 14.2 / 23.8 | 9.5 / 15.1 | 10.5 / 15.8 | **12.1 / 20.5** |
| Sport: same | 11.7 / 18.6 | 18.5 / 29.7 | 18.7 / 29.2 | 18.6 / 25.4 | 11.8 / 17.1 | 12.9 / 19.1 | **14.5 / 23.5** |

- **About 80% of v2 (v4: 55%), stronger than v4 in 44 of 50 blips in Normal and 34 of 50 in Sport.** Not back to v2, on purpose: more costs the firm presses.
- **Cost: most of v5's extra smoothness on firm presses.** Of 30 firm presses 21 are still smoother than on v4 and 6 rougher (Sport 18 and 10). With a softer driveline
  in the model (`built.py`, 3 Hz) the median is slightly rougher than v4, 11.7 against 10.9. Treat firm presses as "like v2 and v4", not better.
- A quick jab to 60% pedal that settles at 15% overshoots by 37 Nm in the model (row 4 only 20, v4 4, v2 39).
- Presses under 30% pedal are the same as with row 4 only, under 14% the same as in the first build.
- Tried and left out: starting the shortening of zone 3 at 14% (`255/255/200/140`, same blips, rougher firm presses) and going lower at 60% (`90`: 1156 rpm,
  but roughest 10% back to 23.7).
- **Open gap:** the owner also found v2's downshifts better than stock's. The model rates stock's full-pedal blips slightly above v2, so blip strength is not the whole story.

## Whole-car review (2026-12-22): blip correction added, reserve limits kept

> Written for the build with row 4 only (`e265d3cc…`). With row 5 this replay gives: firm press jerk 11.8 (v4 12.4, v2 12.3), driving, roughest 10% 12.4
> (v4 13.2, v2 12.8), everything below 30% pedal unchanged. An independent review of the same build is in [REVIEW_v5.md](REVIEW_v5.md).

Every recorded foot movement (about 1,030 presses and lift-offs from the stock, v2 and v3 drives) replayed through each version with
[`scorecard.py`](scorecard.py), including what the v5 study left out: gas with the clutch down, and pedal work below 14 km/h.
Lower jerk is smoother. Ranking only, no v4 or v5 drive exists. A second run with a faster intake (`--air 200,0`) gives the same order, except
that single figures 5% apart can swap.

| Medians | v2 | v4 | v5 as first built | **v5, row 4 only** |
|---|---:|---:|---:|---:|
| Driving, back on the gas: time until it pulls | 350 ms | 420 | 370 | **370** |
| same, roughest 10%: jerk | 12.8 | 13.2 | 10.9 | **10.9** |
| Firm press: jerk / time to 90% | 12.3 / 610 ms | 12.4 / 650 | 9.8 / 680 | **10.8 / 650** |
| Lift-off while driving: jerk | 5.7 | 4.1 | 4.8 | **4.9** |
| On the gas at 3 to 13 km/h, roughest 10%: jerk | 13.4 | 13.9 | 15.4 | **15.4** |
| Neutral blip at 2000 rpm, 50% pedal held 0.3 s: revs gained | +1050 | +480 | +430 | **+810** |
| same, held 0.15 s | +385 | none | none | **+170** |

- **Not overfitted where it was feared.** The light-pedal map goes back to within about 5 Nm of v2 (v4 was up to 12 Nm below it). v4 was the outlier.
- **Blips: improved, not back to v2.** In v5 as first built, zones 1 and 2 took 170 ms (v4 210) to get through engine drag, so a short blip was over before
  the engine was asked to pull. The owner praised v2's downshifts. Row 4 above shortens them for firmer presses only. Presses under 14% pedal are unchanged.
  - **Corrected:** this review first said the change would rarely matter, because only 20 of 328 clutch-down presses were sharp. That count left out blips given
    before the clutch, which is how the owner downshifts, and most of the 328 are upshifts. See "Downshift blips" above.
  - Cost: firm presses in gear, jerk 9.8 to 10.8 here (`calsim`: 9.4 to 9.9), still below v2 and v4.
- **Reserve range: keep `11 / 13` for the first v5 flash** (this review first recommended `8 / 10`; withdrawn the same day).
  - That advice came from three typical feet with the reserve assumed fully in. Replaying 34 recorded rolling starts with their real approach speed:
    8/10 and 11/13 do the same below 8 km/h. Above it 11/13 keeps 42 and 81 rpm more in two starts, but no start there falls below about 940 rpm.
  - Of the 12 starts v4 leaves without reserve, v5 raises the lowest rpm by 1 to 442 (median 54), and those below 750 rpm go from 4 to 2. It helps, it is not a full cure.
  - 11/13 is rougher than 8/10 only from 8 km/h up: worst 10% jerk 13.7 against 12.0 there (v2 12.4, v4 11.4). At 3 to 7 km/h both are equally rougher than v4 (median 11.9 against 8.4).
    2nd gear is hardly affected (median 5.5 in all).
  - The rolling rev drop is a real complaint, the roughness only a prediction. If slow driving in 1st feels jerky on v5, `8 / 10` is the first thing to try.
- Light presses are about 20% rougher than on v4 and the same as v2, because the same foot asks for more.
- Not covered: idle, fuel return, cold start, A/C (all unchanged from v4) and Sport's ramps in this replay. The model's reserve was checked
  against recordings at standstill (about 4 Nm), but only one recorded press at 3 to 13 km/h had it.

Repeat: `python3 ecu/simtec75/custom/scorecard.py v2 v4 v5+PF=255/255/255/255 v5` (about 10 s, model check with `--check`; `v5+PF=255/255/255/255` is v5 as first built, `v5+PF3=255/255/255/255` the build with row 4 only).

### Known trade-offs against v4

On 2026-12-23 the [simulator](../../../docs/CALSIM.md) at `4afaf169` replayed 214 presses, 400 lift-offs and 74 downshift blips from 12 sessions.
Run `python3 -m tools.calsim check v5 --against v4` with and without `--sport`. Five measures got worse in each mode. The groups overlap.
Jerk estimates how abruptly acceleration changes. The model measures the wait for engine braking until torque falls below −10 Nm.

| Measure | v4 | v5 | v2 |
|---|---:|---:|---:|
| Normal: jerk on light presses / from 1900 rpm / out of fuel cut | 2.8 / 3.2 / 3.7 | **3.5 / 3.6 / 4.4** | 3.4 / 3.7 / 4.2 |
| Normal: lift-off, jerk / until engine braking | 2.8 / 780 ms | **3.2 / 870 ms** | 3.5 / 830 ms |
| Sport: jerk on light / brisk presses | 3.7 / 5.1 | **4.1 / 6.0** | 4.2 / 5.8 |
| Sport: biggest 50 ms step out of fuel cut | 9.3 Nm | **10.8 Nm** | 11.8 Nm |
| Sport: lift-off, biggest 50 ms fall / until engine braking | 3.4 Nm / 870 ms | **4.4 Nm / 930 ms** | 5.4 Nm / 900 ms |

The original Normal trade-off was to accept some roughness for earlier response. Sport needs particular attention to light presses. In Normal, 72 of 93 light presses gave positive torque within a second on v5, up from 53 on v4.
The [paired replay](../../../tools/calsim/paired.py) rated 57 of those 93 rougher and 5 smoother by more than 0.4 m/s³. How much of that difference the driver can feel is unknown.
That trade-off matters given the request for smoother pickups. The longer wait after lift-off also works against the [v4 feedback](../../../traces/drives/2026-12-23_1814_v4/findings.md#3-lift-offs).
The separate fuel-return study above covers braking with the pedal already up. In the latest Normal replay, the median revs a downshift blip could add rose from 602 to 1000 rpm.

## Checks

- Checksums OK. Every changed byte belongs to a listed edit; none touches the 36 Level-3 watchdog ranges.
- Pedal request stays under the Level-2 ceiling (closest 1.39 points on the 1% pedal grid from 1200 rpm).
  Level-2 torque monitor on lift-off: debounce `0/12`, same margins as v4.
- Neutral: see "Holding revs in neutral". **Corrected:** this list used to say the revs steady themselves because the request falls as rpm rises. That check trusts the ECU's torque
  figure, passed v4 and the earlier v5 too, and was not enough.
- Pedal curve is smoother than v4: largest slope jump 1.42x Normal, 1.37x Sport (limit 1.65x).
- Pedal factor: light presses keep the full ramp, equal at every rpm and gear, zone 3 in Normal never quicker than v2 and v4 (12 passes), no zone under 20 ms.
- Reserve gain is stock. The changed torque axis also affects the 736 and 960 rpm rows even though their cells did not change. At 960 rpm and 20 Nm indicated with the reserve fully enabled, the map gives 10.7 Nm instead of 19.2 Nm. Include a very light pull-away in the checks. The spark hand-over is never slower than the reserve builds.
- Flash from v4 to v5 simulated with this image: verified read-back, no violations; also recovers from a simulated power cut and a lost reply. 37 of 37 flasher tests pass.
- Cruise clicks run through the real routine (`0b440e`): steps, limits at 25 and 238 km/h, and the refusal beyond 35 km/h behave as described.
- v1 to v4 rebuild byte for byte.

**Not checked by simulation:** a cold start (`0x70594` also applies with the catalyst-heating reserve while driving) and how it feels.

## Before and after flashing

The learned fuel trims survived the flash (4.65% before and after). Judge v5 warm, and on the same fuel as the version it is compared with.

```bash
git pull
python3 -m tools.simtec_flash flash -p /dev/ttyUSB0 --image ecu/simtec75/custom/out/SA58300A_custom_v5.dr --sha 09f06a61
```

It backs up the calibration on the car first. Then ignition on for 30 s without touching the pedal, start, idle for a minute.
To go back, flash `out/SA58300A_custom_v4.dr` the same way.

First drive: the [check drive](../../../docs/CHECK_DRIVE.md) with `--profile v5`, the same one as on v4, plus:

1. **Cold start and pull away:** no hang, flare or stumble.
2. **Parked, foot still at about 1500, 2000 and 2500 rpm for 20 s each, petrol and LPG:** the revs stay within about 100 rpm and never slide from 2000 to 1400. Then the same blips as on v4: about 20% more revs expected.
3. **Rolling starts in 1st at 4 to 10 km/h**, then from a full stop: they should feel the same.
4. **Slow down to walking pace with a light foot on the gas:** no push as the reserve comes in below 11 km/h.
5. **Gentle pick-ups in 2nd and 3rd at 2000 to 3000 rpm**, also right after a short lift: starts sooner than v4, no kick.
6. **Rolling on idle in 1st and 2nd:** should still be as good as on v4.
7. **Downshift 3rd to 2nd with your usual sharp blip:** revs should come up sooner and higher than on v4, not quite as much as on v2.
8. **Sport:** try it last; light pedal is livelier than before.
9. **Brake towards a junction from 2nd or 3rd without gas and press the clutch at 1300 to 1500 rpm**, on petrol and on LPG: the revs should settle at idle without dipping.
10. **One-touch start, in neutral:** flick the key to start and let go. The engine should catch by itself. Then once warm.
11. **Cruise:** one click up and down, then a few quick ones. SET should still hold exactly the speed you are at.

If something is wrong, the likely cause: 4 or 3 → change 1; 2 → changes 2 and 10; 5 → changes 2 and 3; 9 → change 9; a firm press that kicks → change 5, then 4.
