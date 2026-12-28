# 44: Exhaust side (O2 sensors, catalyst, tank venting, misfire, knock chip): clarity wave, package 39

Rows are in `symbols/39_exhaust_side.tsv`, units in `work_units/39.tsv`. Stock values are SA58300A.

## How the parts fit together

- **Items around `0x7010C`–`0x7017E` have nothing to do with lambda.** In the lambda functions `[rN+#0x10C]`,
  `#0x118`, `#0x158`… are offsets in the lambda RAM block at `0xF460`. The real readers are the cam functions, through
  per-cam pointer blocks (`0x91BB4/0x91BBC`, `0x91C4A/0x91C58`): parked-position learning tolerance and tester-only cam
  test position. `0x7017C–E` is a three-step table indexed by attempt number. `0x70158` and `0x70160–64` have no reader.
- **Tank venting scale.** Purge air `0xD072/0xD074` is 1/8192 kg/h: `0c577a` takes `0xD072 >> 8` off a 1/32 kg/h flow.
  Purge share: `ratio × flow >> 8`, so 65536 = 100 %. The canister load `0xD02A` is 8192 = 1 kg vapour per kg purge air
  and vapour flow `0xD178` is 1/8192 kg/h. Cross-check: with these, `0x705DA` = 3730 is 14.57 × 256 (petrol's air-to-fuel
  ratio), and `0x705E2` gives 0.36 ms injector time per mg, about 170 g/min, a normal injector size.
- **Dead time** in `0ac076` is a second-order Padé filter; its constants (÷64, 16, 0xC000) give 512 counts = one 100 ms pass.
- **O2 "how slow is it" checks** compare measured time ÷ normal time × 64: `0ca42e` uses the time spent rich or lean,
  `0ca0c8` the time a single edge takes. The catalyst check `0c9af0` does the same with the rear sensor's voltage wander.
- **Knock threshold:** noise average × `f`/32, with `f = 32 + (base − 32) × m1/32 × m2/32`. Signal above it: normal step;
  above twice it: heavy step.
- **Knock chip bytes.** `0xE0` (channel), filter code without a prefix, `0xC0 | 14..18`, `0x80 | 0..45` and the first byte
  `0x46` fit the command set of the HIP9011/TPIC8101 family: channel select, band-pass, integrator time constant, gain and
  prescaler. The values fit too: the gain number rises with rpm (less gain on a louder engine). The match with
  the published command set is in [56](56_ignition_output.md); the exact part on the board is not known.
- **Soft timers:** `0xF66A`… is the 1 s bank, so `0xF678` counts seconds; `0xF644` is in the 100 ms bank.

## Smaller facts

| Item | What it is, and why |
|---|---|
| `0x71CBC`, `0x7D258` | 65536 = 100 %, so 5 % at idle; see the scale above |
| `0x71AAC` | limit on the petrol **vapour**, 1/4096 kg/h: compared with `0xD056` (`0abdee`) and divided by the canister load (`0abf42`) |
| `FDC4.1`, `FD7E.14` | engine stood hot: coolant > 110 °C and intake air > 56 °C (`0d5336`–`0d534a`). `nvm_store/load_clutch_learned` store this flag |
| `0x70724` `c_misf_low_fuel_hold` | misfire hold time with low fuel: `FD5E.15` is the low-fuel bit from `0b7a94` (< 5 l) |
| `0x707D8/DA` | set / clear (`0d76f2`) |
| `0x70426/27` | lean / rich half-period limits |
| `0x73169` `m_lam_rear_p_weight` | weight of the proportional rear trim by catalyst age |
| `0d822e` | writes `0xF56A`; `0xF56C` is cleared |
| `0xCC0D` `v_lam_cmd` | bigger = leaner |
| `0x738E4/7395C` columns | the stored per-cylinder copy `0xE3A0` of the charge `0xD6DE` (`0cb264`), same scale |

## Switched off with stock data

Catalyst clean-out fuel after a fuel cut (`0x71B5C` and `0x735CE` are 0), rear heater closed loop (`0x71B40` has no step),
rough-running help (`0x70371`, `0x70271` are 0), whole-engine knock learning (`0x75063` is 255 everywhere) and the
throttle-movement part of steady detection. The full-load switch of `0da620` needs 597 mg/stroke (`0x73297` = 110), more
than 0.4 l of air at normal density (about 480 mg), so it should never act without boost.

## Still open

- **Knock chip type:** read the marking on the spare Simtec 75 board. That settles the eight `m_knk_spi_*` maps.
- **O2 resistance scale** (`0x706BA–C8`, `0x7D1E8/7D208`): probably ohms, since the code multiplies by 5620, but the
  resistor value isn't proven. Look at the board, or log `0xF52A` with a known resistor in place of the sensor. No unit given.
- **Dew-point thresholds** (`0x7C89C/7C8FC`): heat weight × air mass. No physical unit, only relative.
- **`0x7D2E4`** (dead time against rpm): the filter constants in `0ac880` don't fit one time step, so no unit given.
- **`0x708FC`, `0x7AAD0`:** crank roughness × rpm³, raw. Dormant anyway.
- **`0x7010C`** is shown as one 16-bit number but is two bytes (exhaust, intake), as is `0x7017C`. No unit given, because
  one would be wrong for the pair; splitting them needs a change in the map pack's item list.
- Units new to `units_data.py`: `g` (air mass sums). `0x705D6` would be litres, X/655.36, and is left out.
