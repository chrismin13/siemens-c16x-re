# Idle load timers, brake-booster model, engaged detection leftovers (package 38, 2026-12-24)

Rows: [symbols/38_idle_drivetrain.tsv](../symbols/38_idle_drivetrain.tsv), units: `work_units/38.tsv`. Everything was
read in the disassembly; nothing was tried on the car. Stock values.

## Brake-booster model (`0af50c`, `0af5b2`, `0afb92`)

The car has no booster vacuum sensor, so the ECU estimates the pressure (`0xD10E`):

1. At ECU start it is set to the manifold pressure (`0x702C9` = 1).
2. It follows the manifold pressure down (`0x70127`, about 0.85 s) and never up (check valve).
3. Each braking moves it towards outside pressure. A full application costs 39 % of the gap (`0x7016E`). How "full" it was
   comes from the peak deceleration (10 m/s² = full, `0x70564`), or from fixed shares at walking pace or above 20 Nm.
4. Deceleration is corrected for road slope: wheel power (`0x70165`) minus drag (`0x77205`), divided by car weight
   (`0x70206`), gives an expected acceleration. The filtered difference to the real one is `0xD114`.

**The only effect on this car:** with the A/C on and the estimate above the limit map `0x90BAC` (about 50 kPa), `0ae5f2`
(`0aeb98`..`0aebc6`) switches the compressor off for 4 s (`0x702D1`) so the engine can pull vacuum. The second user, ending
the catalyst warm-up (`0aef42`), can't trigger (`0x708E4` = +32767). The value saved at switch-off (`0xD110`) isn't read
back in stock. The model touches neither torque, fuel nor engaged detection.

Scales: the code fixes only the ratio of weight, efficiency and drag. With torque, rpm and km/h put in, the formulas close
to 0.1 % with the drag map in 10 N and the weight in 10 kg. That gives 480 N at 100 km/h and 2050 kg, so both are marked
as inferred. No unit for them (N, kg, kPa per m/s²) exists in `units_data.py`; the comments carry them.

## Idle load timers (`0bbd96`)

- `FD4C.10` (a sensor fault is present) stops idle learning in `0bb568`. That's the live part.
- The three timers only make `FD4C.12`, "8 s since dropping to idle". Its one reader (`0b052c`) combines it with the A/C and
  fan delay flags into `FD2E.0`, bit 0 of byte 6 of HS-CAN `0x301`. It doesn't act on the engine.
- 3 s + 5 s and 8 s alternate from one idle entry to the next because `FD4C.13` toggles. The total is the same.

## Engaged detection

- The alternative logic in `0b505e` (`0x7048D`, `0x704C0`, `0x70245`, `0x70644`, `0x709EE`, map `0x90D76`) is off as a
  block. It would judge from cylinder filling and rpm gradient instead of the oscillation signal.
- `0xE5FE` is 1/64 rpm (`0d23ee` subtracts `0xE5FE >> 6` from the rpm error; the filter's real DC gain is 57). The limit map
  `0x7CF64` is therefore 80, 70, 60 and 50 rpm at 5, 20, 40 and 120 km/h.

## Smaller facts

| Item | What it is |
|---|---|
| `0x701D9` | 29 pulses per wheel turn, unused here (speed comes over CAN) |
| `0x70331` | 10 ms ticks (slot 4 of the table at `0x92DDC`), 0.1 s |
| `0x70776` `c_temp_sens_open_dly` | 60 s wait before the cold open-circuit test of coolant and intake sensors (callback `0cf6d4`) |
| `0x77CA6` `m_ase_start_val_hotsoak` | after-start enrichment for a hot-soak restart: `FDC4.1` is set in `0d5234` above 110 °C coolant and 56 °C intake air |
| `0x70788` `c_flare_cat_temp_max` | 1100 °C modelled catalyst temperature |
| `0d978e` `eng_first_tooth_init` | runs at the first crank tooth of a start (`0dfb04`) |
| `0x70702`, `0x70708` | switch on without a break for 5 s **between 10 and 90 km/h**, stored when 90 is then passed |
| `0x70490` | automatic (`0xCBBA` = 2) |
| `0xC934` bit 1 | `FD30.3` |
| `0x77052` `m_idle_ovr_filt`, `0x77056` | filter weight and gain of the overshoot reduction. The gain is all 0, so the feature is off |
| `0d451c` | 1 s task |
| Idle reserve A/C curve `0x7DB52` | needs `FD30.8` from CAN `0x382` (gearbox), so it is never used on this car |

Listing trap: in `0bbd96` the `bxor …,0xfd1e.0` is really the constant `ONES` (`0xFF1E.0`, bytes `7a 8f 26 0d`), so the flag
toggles.

## Still open

- **Who reads bit 0 of byte 6 in CAN `0x301`.** No recording in the repo contains `0x301`. A passive HS-CAN capture at idle,
  with the bit changing 8 s after the pedal is released, would show it; the receiver needs another module's firmware.
- **A/C pressure scale** (`0x700DE`, `0x700DF`, `0xC74D`). `0aeff6` maps ADC 13..243 to 5..170 linearly, so the unit depends
  on the sensor. The sensor's data sheet or a gauge reading next to the logged value would settle it.
- **`0xC81D` bits** match the GMLAN status byte (`0x01`, `0x04`, `0x20`), which the code doesn't name.
- **`0xE4F4`** has no static writer. An indirect write wasn't ruled out; reading it with `$23` before a start would show it.
