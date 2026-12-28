# Simtec 75 custom calibration v2

> **Flashed to the car on 2026-12-18 22:17** ([APPLIED_MODIFICATIONS.md §7](../../../docs/APPLIED_MODIFICATIONS.md)); not driven yet when this was written. Same target as v1: `O758301C` + `SA58300A`, 2007 Astra-H `Z16XER` manual.

What the first long stock drive (2026-12-18) says about v2, including the risks to watch: [findings.md §7](../../../traces/drives/2026-12-18_2012_stock/findings.md).

v2 is v1 with seven changes. Everything else, with its reasons, is in [CHANGES.md](CHANGES.md).

| File | What it is |
|---|---|
| `out/SA58300A_custom_v2.dr` | The calibration, both checksums fixed (CRC `0x474d`, Level-2 sum `0xa65b968a`) |
| `DIFF_v2.md` | Every change against stock, and the results of the automatic checks |
| `compare_v2.html` | Charts, stock against v2 (Normal and Sport) |

Build and check: `python3 ecu/simtec75/custom/build.py v2`

The timing examples below are historical estimates from the original simulator. For the corrected zone transitions and current priorities see [v3 investigation](../../../docs/SIMTEC75_V3.md) and the regenerated DIFF_v2.

## What changed from v1

### 1. Pedal curve, normal mode (`0x7AD00`, `0x7B300`)

The same pedal position asks for nearly the same share of the available torque at any rpm. v1 faded with rpm and was weaker than
stock in the middle of the pedal above 2500 rpm, the range the owner says is fine.

Torque requested, % of what is available at that rpm, against real pedal travel:

| rpm | Travel | Stock, standstill map | Stock, moving map | v1 pedal curve | v2, always |
|---|---|---:|---:|---:|---:|
| 800 | 10% | 48 | 12 | 22 | **30** |
| 800 | 20% | 86 | 40 | 39 | **52** |
| 1000 | 10% | 32 | 12 | 18 | **22** |
| 1000 | 20% | 76 | 40 | 36 | **44** |
| 1500 | 10% | 9 | 11 | 14 | **15** |
| 1500 | 20% | 48 | 38 | 33 | **37** |
| 2000 | 20% | 28 | 35 | 33 | **36** |
| 2000 | 40% | 92 | 90 | 64 | **75** |
| 4000 | 20% | 2 | 20 | 26 | **32** |
| 4000 | 40% | 77 | 71 | 50 | **71** |
| 6000 | 40% | 64 | 56 | 39 | **63** |

- **Stock standstill air-prefill reserve (`0x922B8`, gain `0x701AA = 128`) stays stock.** Verified directly in `0ab596` + `0d1ed4` (`0x704D1 = 1` + `0xFD24.13 = 1` keeps `v_tq_ign_blend = 0` and caps air to `DAT_00d016`): it is a spark-retarded intake-air readiness buffer during standstill pull-aways, not steady extra flywheel torque. Leaving `0x701AA` stock preserves that launch air buffer without inflating the pedal curve at low rpm.
- Below 1600 rpm the request rises as the revs fall, so the engine pushes back gently when the clutch drags it down, sitting cleanly between stock's standstill and moving maps at every speed.
- All four maps (normal and Sport) stay strictly under the Level-2 monitor map and are automatically checked for smoothness (no flat-then-surge L2-ceiling knee up to 6000 rpm).

### 2. Sport mode (pedal `0x7BB00`, `0x7C200`; ramps `0x7788A`, `0x7798A`, `0x77A8A`, `0x7749A`, `0x7759A`, `0x7769A`)

In v1 Sport was a copy of normal. Now it is the same idea with a shorter pedal and quicker ramps. It gives no extra power: Sport can
only select the pedal maps, the load-change ramps and the anti-jerk table (left stock).

Torque requested, %, against real pedal travel:

| rpm | Travel | v2 normal | v2 Sport |
|---|---|---:|---:|
| 1000 | 10% | 22 | **28** |
| 1000 | 20% | 44 | **58** |
| 2500 | 10% | 14 | **20** |
| 2500 | 20% | 36 | **49** |
| 2500 | 30% | 57 | **72** |
| 2500 | 40% | 74 | **88** |
| 4000 | 40% | 71 | **79** |
| 6000 | 20% | 21 | **22** |
| 6000 | 40% | 63 | **69** |

Simulated time to 90% of the new torque, 2500 rpm, 2nd gear: pressing to 30% 110 -> 90 ms, pressing to 60% 160 -> 110 ms, lifting off
from 60% 170 -> 90 ms (normal -> Sport). The zone where the driveline changes from pushed to pulling keeps a ramp (60 ms on, 80 ms off).

It is also a second pedal setup to compare in the same flash. Switch it with `python3 -m tools.sport_mode` (`ui` has a blind test,
see [docs/SPORT_MODE.md](../../../docs/SPORT_MODE.md)). Sport lasts only while the request is sent; it fades in within about 0.13 s and the pedal
curve takes about 4 s to fade back. The OP-COM is on LS-CAN then, so the engine cannot be logged at the same time.

### 3. Fuel-cut delay (`0x7D600`): 0.45 s

Stock 0.90 s, v1 0.25 s. 0.45 s is what GM uses in the 2010-2011 Z16XER files (`VA`, `VD`, `VF`, `XA`). In the 2026-12-07 logs
0.25 s and 0.45 s would have cut on the same five short lifts.

The staged fuel return while coasting is unchanged from v1. Pressing the pedal during a cut still brings all cylinders back at once,
as stock. That can be staged too (mode 3 of the table at `0x71972`, all zero in the seven files with this layout), but it would skip
firings just when power is asked for. Only worth trying if a kick remains there after driving v2.

### 4. Cold idle spark reserve (`0x780FA`): stock again

v1's notes said cold idle kept the stock reserve. It did not: +8% at 0 °C, +14% at 20 °C, +21% at 40 °C. v2 is within 1% of stock
up to 60 °C. Warm idle keeps the gain: +17% at 80 °C, +25% at 90 °C.

### 5. The same in neutral, in gear, and with the A/C on or off

The ECU guesses whether the car is in gear, and during a shift it often guesses late. Stock behaves very differently in the two cases.

| | Stock | v2 |
|---|---|---|
| Press to 40%, time to 90% (simulated): neutral / 2nd | 10 / 490 ms | **130 / 130 ms** (Sport 100 / 100) |
| Lift from 40%: neutral / 2nd | 20 / 380 ms | **150 / 150 ms** (Sport 90 / 90) |
| Fuel-cut delay: neutral / in gear | 0 / 0.90 s | **0.45 / 0.45 s** |
| Fuel back when warm: A/C off / on | 1024-1184 / 1376-1440 rpm | **1280 / 1280 rpm**, all gears |

- Neutral uses the 1st-gear ramps. The separate idle-state ramps (`0x77B0A`, `0x7771A`) stay instant in neutral, so idle control gets no extra delay.
- Tip-in Zone 1 (`0x7784A`, Sport `0x7788A`) is set to `3` raw passes so `0d1538`'s truncating `× 255 >> 8` multiply produces a genuine `2`-pass (`20 ms`) ramp coming out of engine braking instead of collapsing to a single `10 ms` tick.
- Blips in neutral build up about 0.12 s later than in stock (0.09 s in Sport).
- Fuel cut now starts at about **1570–1665 rpm** when warm (return rpm `1280` + `288` to `384`), identical with A/C on or off — keeping city engine braking while still sitting `+96..+256 rpm` above stock A/C-off for smooth LPG / A/C re-entry.
- The fuel return without A/C at 50 °C coolant is also set to 1280 rpm, so it never rises as the engine warms.
- If the revs jump up after a quick lift with the clutch pressed, the program still skips the ramps and cuts at once (`0x703E2`). Left as it is.

### 6. Oil-temperature idle floor (`0x7D02C`): no lift below 120 °C oil

v1 changed the `120 °C` oil cell from `700 → 920 rpm`, which interpolated linearly from `105 °C (700)` and began lifting the `780 rpm` warm idle as early as ~110.5 °C modelled oil. v2 sets `0x7D02C` to `[700, 700, 700, 780, 960, 1100]`, keeping warm idle strictly `≤ 780 rpm` through `120 °C` oil and boosting circulation only when oil climbs toward `130 °C` (`960 rpm`) and `140 °C` (`1100 rpm`).

### 7. Disengaged idle-I negative clamp (`0x70984`): `-10 Nm` (was `-8 Nm` in v1, `-40 Nm` stock)

In the 2026-12-07 cold-weather log, steady warm A/C-on idle needed `-5.9 Nm` of negative idle-I correction because A/C feedforward exceeded cold compressor drag. Relaxing the clamp from `-256` (`-8.0 Nm`) to `-320` (`-10.0 Nm`) still cuts stock's `-40 Nm` coasting wind-up by 75% while leaving comfortable headroom for cold A/C and the car's small idle air-trim offset.

## Decided to keep from v1

- **Pedal zero at 218 ADC** (stock 235), for the shortest dead zone. A foot resting lightly on the pedal now counts as gas, so no idle
  control and no fuel cut. In the 2026-12-07 logs this was about 14 s of the 268 s with the pedal at zero.
- **A/C stays on when pulling away** (up to 40% pedal), so the car behaves the same every time.
- **Fan thresholds.** Stage 1 goes off at 96.9 °C, just above the 96 °C thermostat, so in hot traffic it may run constantly or cycle.
  Test before flashing: A/C off, idle to about 100 °C, switch on fan stage 1 with a diagnostic tool and see whether the coolant
  gets below 96.9 °C and how fast it climbs back. The ECU code accepts the command with the engine running; whether the OP-COM menu offers
  it is not checked.

## Known side effects (also in v1)

- **Fuel-return staging (`0x71976`/`0x7197C`, from the official SPS Z18XER calibration `WA58300A`) skips 2 of 8, then 1 of 8
  injections, where stock skips 1 of 8.** (Before 2026-12-19 this line said the source was the forum dump and that the
  pattern skips sparks. Both were wrong: the skipped events are injections, `re/notes/19_inj_ign_outputs.md`.) A skipped
  cylinder gets no fuel for that cycle and the spark fires into air, so nothing unburnt reaches the catalyst and the other
  cylinders' mixture is unchanged. The count nibbles (2, 1) follow WA's convention, not the Z16XER mask-table index (only
  the catalyst model and diagnostics read them).

- **Fuel pump prime (M3):**
  - With the coolant at `105 °C` or more at ignition off, the fan after-run keeps the ECU awake for up to **60 s** instead of 10 s.
  - Because the after-run cutoff gates (`0x70361`/`0x7038B` = `98.25 °C`, `0x703D1` = `110 °C` oil) are also lower than stock (`102 °C` / `120 °C`), hot-weather shutdowns above **`99.75 °C` coolant with intake air above `30 °C`** no longer cut after-run short and instead trigger the stock hot-soak extension (`0d5234`, `0x7073C`) for up to **120 s** — even when the fan itself is off.
  - Turning the ignition back on within that awake window gives no 3 s pump prime (until the starter turns).
- **Catalyst heating:** it runs for about the first 70 s of starts between 17 and 40 °C with the A/C off. Because v1 and v2 idle higher
  when cold, its spark reserve at 20 °C is about 18.6 Nm instead of 24.5 Nm. The exhaust flow is higher, so the heat is estimated to be about the same.

## Later

Ideas that need a program change are in [PROGRAM_CHANGES.md](PROGRAM_CHANGES.md).

## Before flashing

A full ECU backup and a tested recovery path, as in [CHANGES.md](CHANGES.md) section 5.
