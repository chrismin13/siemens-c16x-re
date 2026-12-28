# 38 — OBD/DTC diagnostics, O2/catalyst/heater/trim monitors & EVAP purge (gap package W8)

Symbols: [33_obd_diag_evap.tsv](../symbols/33_obd_diag_evap.tsv). Read-only analysis of `O758301C` / stock `SA58300A`.
**Custom v2 (`SA58300A_custom_v2.dr`) is byte-identical to stock on every W8 calibration item** (fault records `0x72346–0x7308D`,
EVAP maps/scalars, O2/catalyst/heater/trim monitor limits, and auxiliary OBD thresholds).
Closed-loop PI, LTFT adaptation, and fuel-air ratio belong to W7 ([33_lambda_ctrl.md](33_lambda_ctrl.md));
`cat_temp_model_task` (`0ce92a`) belongs to W5 ([31_temps_losses.md](31_temps_losses.md)).

## 1. What the package covers

| Area | Scope |
|---|---|
| Catalyst & O2/heater/trim diagnostics | [0c34a8](../decomp/0c34a8.c), [0c3510](../decomp/0c3510.c), [0c35e6](../decomp/0c35e6.c), [0c3652](../decomp/0c3652.c), [0c36f8](../decomp/0c36f8.c), [0c378c](../decomp/0c378c.c), [0c386a](../decomp/0c386a.c), [0c38fa](../decomp/0c38fa.c), [0c391c](../decomp/0c391c.c), [0c393e](../decomp/0c393e.c), [0c3960](../decomp/0c3960.c), [0c39ac](../decomp/0c39ac.c), [0c407a](../decomp/0c407a.c), [0c4336](../decomp/0c4336.c), [0c43c4](../decomp/0c43c4.c), [0c441c](../decomp/0c441c.c), [0c98f2](../decomp/0c98f2.c), [0c9966](../decomp/0c9966.c), [0c9af0](../decomp/0c9af0.c), [0c9eb0](../decomp/0c9eb0.c), [0ca036](../decomp/0ca036.c), [0ca096](../decomp/0ca096.c), [0ca0c8](../decomp/0ca0c8.c), [0ca42e](../decomp/0ca42e.c), [0ca774](../decomp/0ca774.c), [0ca8f0](../decomp/0ca8f0.c), [0ced34](../decomp/0ced34.c), [0d2ae2](../decomp/0d2ae2.c), [0d7c02](../decomp/0d7c02.c), [0d7cd6](../decomp/0d7cd6.c), [0d81c4](../decomp/0d81c4.c), [0d8298](../decomp/0d8298.c), [0d877c](../decomp/0d877c.c), [0d87f6](../decomp/0d87f6.c), [0d882a](../decomp/0d882a.c), [0d8ab6](../decomp/0d8ab6.c), [0d8b38](../decomp/0d8b38.c), [0d8b66](../decomp/0d8b66.c), [0d8dc8](../decomp/0d8dc8.c), [0d8e72](../decomp/0d8e72.c) |
| EVAP / canister purge | `0aba92`–`0acb40` (18 functions: [0aba92](../decomp/0aba92.c), [0abc5e](../decomp/0abc5e.c), [0ac076](../decomp/0ac076.c), [0ac172](../decomp/0ac172.c), [0ac250](../decomp/0ac250.c), [0ac2bc](../decomp/0ac2bc.c), [0ac2fe](../decomp/0ac2fe.c), [0ac34a](../decomp/0ac34a.c), [0ac448](../decomp/0ac448.c), [0ac646](../decomp/0ac646.c), [0ac728](../decomp/0ac728.c), [0ac880](../decomp/0ac880.c), [0aca7c](../decomp/0aca7c.c), [0acb40](../decomp/0acb40.c), etc.), plus [0b2d0e](../decomp/0b2d0e.c) and [0b2e60](../decomp/0b2e60.c) |
| OBD / DTC & Mode 06–09 | [0b6b68](../decomp/0b6b68.c), [0b6f98](../decomp/0b6f98.c), [0b7248](../decomp/0b7248.c), 85 × 40-byte fault records `0x72346–0x7308D`, [0b4d16](../decomp/0b4d16.c), [0b4d50](../decomp/0b4d50.c), [0b5eae](../decomp/0b5eae.c), [0b6924](../decomp/0b6924.c), [0c8e44](../decomp/0c8e44.c), [0ce1d8](../decomp/0ce1d8.c), [0da954](../decomp/0da954.c), [0dace2](../decomp/0dace2.c), [0db6f0](../decomp/0db6f0.c), [0db852](../decomp/0db852.c), [0dba2c](../decomp/0dba2c.c), and [0ae302](../decomp/0ae302.c)–[0ae526](../decomp/0ae526.c) |

## 2. How it works

### 2.1 Key Question 1: EVAP / canister purge, airflow, idle & fuel trims

- **Enable & phase cycling** ([0ac2bc](../decomp/0ac2bc.c), [0ac2fe](../decomp/0ac2fe.c), [0ac34a](../decomp/0ac34a.c)):
  Purge enables (`0xFD26.7 = 1`) after run time `0xE742 > 0xD06A` (`60 s` if start coolant `< 20.25 °C`, `30 s` if `>= 20.25 °C`, `0x7198C`) and coolant `0xCB55 >= 0x70379` (`147` = **62.25 °C**).
  `evap_ctrl_phase` cycles between purge (`0xD05E = 1`: `1200` passes, `2`: `4000` passes) and purge-pause (`0xD05E = 3`: `350` passes, or earlier when canister load `0xD02A < 0x70528 = 164` after `400` passes) so LTFT can learn cleanly (`0xFD28.4`/`.5` required by `0c2b8a`).
- **Purge IS allowed at idle!** Earlier comments misread `0xFD4C.1` in [0ac448](../decomp/0ac448.c) (`0ac4d6`) as "idle". Disassembly of [0baece](../decomp/0baece.c) (`0bb0c4–0bb0d6`) shows **`0xFD4C.1` is set when `0xCD26 != 0 || 0xC92F != 0` (cylinder/injector cut)**, NOT idle.
  In `SA58300A`, the 8×8 release maps at `608 rpm` / lowest load (`9`) are all non-zero: `0x71AAC` (`0xD064`, limit on the petrol vapour, 1/4096 kg/h) = `161`, `0x71CBC` (`0xD066` max ratio) = `3277` (5 %; 65536 = 100 %), and `0x7D258` (state-2 target ratio) = `133`.
  Vacuum gate: `0xD060 = v_air_p_amb - v_air_p_man` (`~120.6 LSB/kPa` from axis `0x712E4`: `603 = 5 kPa`, `9648 = 80 kPa`) must exceed **`0x70948 = 362` (3.0 kPa)** (`482 = 4.0 kPa` in state 1 and for load probe).
  STFT gate: `0xF464` must lie within `[0x70966 = -13107 (-20.0%), 0x71ED2 = +13107 (+20.0%)]`.
- **Direct coupling to BOTH airflow/throttle and fuel:**
  1. **Air path (`0xD072` `v_evap_purge_flow_reach`):** [0ac728](../decomp/0ac728.c) converts target flow `0xD07C` through baro/IAT corrections and `0x78780` (`flow × dp`) into valve duty `0xD07E` + reachable flow `0xD072`. Three air-model functions consume `0xD072` directly with **full gain `255` (`0x7018A`, `0x7018B`)**:
     - `air_manifold_pres_step` ([0c5480](../decomp/0c5480.c), `0c55ae`): **adds** `(0xD072 * 255 >> 8) >> 12` to the manifold inflow ODE.
     - `air_cyl_charge_step` ([0c566e](../decomp/0c566e.c), `0c56aa`): **subtracts** `(0xD072 * 255 >> 8) >> 8` from cylinder mass flow to compute throttle mass flow.
     - `air_charge_to_throttle` ([0c577a](../decomp/0c577a.c), `0c5864`): **subtracts** `(0xD072 * 255 >> 8) >> 8` from `v_air_flow_sp` — **closing the throttle plate** to compensate for expected purge air.
  2. **Fuel path (`0xD176` `v_purge_per_stroke`):** [0b2d0e](../decomp/0b2d0e.c) computes vapour flow `0xD178`/`0xD17A` (rate-limited by [0b2e60](../decomp/0b2e60.c), maps `0x7C878`/`0x7C86C`) and fuel ticks `0xD176` (`0x705E2 = 4348`), which `0d5f32` (`0d6230`) **subtracts directly** from injector pulse ticks (and `0da504` `0da516` accounts for in commanded ratio).
  3. **STFT feedforward jump (`0xD024`):** on rising edge of `0xFD26.0`, [0c30ae](../decomp/0c30ae.c) (`0c334e–0c3382`) adds `0xD024` (capped at `0x70922 = 3277 = 5.0%`) directly to STFT `+0x40`.
- **Petrol vs LPG implication:** Because the Zavoli controller mirrors petrol injector pulses, subtracting `0xD176` shortens LPG pulses too — which matches real petrol vapour entering the intake manifold on *either* fuel. However, if the purge solenoid **leaks/sticks** or drifts from `0x78780`, **both petrol and LPG** suffer the exact same unmetered-air / throttle-compensation error (`0xD072`) at idle and during tip-in/lift-off! A leaky purge valve could also contribute to the `+12%` LTFT on **both** fuels (check via `$23` on `0xD070`/`0xD026`/`0xD02A`, or pinching/unplugging the purge hose during a quick idle log).

### 2.2 Key Question 2: How monitors judge the +12% LTFT — P0170, P0171, P0420 (and O2/heater swap!)

- **There is NO P0171 or P0172 DTC in `O758301C`/`SA58300A`.** The only `P017x` DTC is **`P0170`** (`id=0x74`, record `0x72896`).
- **Why +12% LTFT alone does NOT set P0170 or P0169:**
  - **`P0170`** (`lam_fuel_trim_diag`, [0c36f8](../decomp/0c36f8.c)): requires closed loop (`0xFDB6.0`), coolant `0xCB55 > 0x70383` (`177` = **84.75 °C**), no O2/purge/MAF inhibit (`!0xFDA4.2`, `!0xFD9E.4/.5`, `!0xFDAA.14`), AND **`0xFDB6.4` + `0xFDB6.15`**.
    From `0c30ae` (`0c3386–0c3432`): `0xFDB6.4` sets only after **STFT+LTFT stays clamped at the ±25.0% rail for `0x701E5 * 10 = 2000` passes (20.0 s)**. Then `0xFDB6.15` sets only after another **`0x701E4 * 10 = 1000` passes (10.0 s)** while **`v_evap_state == 1 && v_evap_substate == 0`**.
    Then *(polarity verified 2026-12-27 from `0c2a00`/`0c30ae` `0c33c2–0c33f4`, fault record `0x72896`, and TIS2000 `6273`)*:
    - lower/negative clamp (`0xFDB6.2`, `STFT <= -25%`, pulling max fuel for rich exhaust) + front O2 `+0x6A < 0x70882` (`410` = 2.00 V, not shorted high) → **`P0170` sym 1 (`code 0x12`, ECN `017012` — O2 Sensor Rich Exhaust)**;
    - upper/positive clamp (`0xFDB6.3`, `STFT >= +25% - LTFT`, adding max fuel for lean exhaust) + front O2 `+0x6A > 0x70884` (`4` = 20 mV, not shorted low) → **`P0170` sym 2 (`code 0x11`, ECN `017011` — O2 Sensor Lean Exhaust)**.
    *Bottom line:* at **+12% LTFT** (clamped at `±12.0%` by `0x70960/0x7095E` in W7), STFT still has **+13.0% headroom** before hitting the `+25.0%` rail. It must hit `+25%` combined for **30 s** in `evap_state == 1` above 84.75 °C to trip `P0170-11`.
    *Real-car confirmation (2026-12-27):* across 16 RAM-logged drives (Dec 23–26), `0xFDB6.3` (`+25%` lean clamp) fired **15 times on LPG** (`1515_v8`, `1608_v9`, `1822_v10`) during `63–85 °C` warm-up and **0 times on steady petrol**, explaining the car's `ECN 017011` code (details in [33_lambda_ctrl.md](33_lambda_ctrl.md) §5 Q3).
  - **`P0169`** (`lam_trim_mon`, [0c9eb0](../decomp/0c9eb0.c) → [0c3960](../decomp/0c3960.c), `id=0x75`, record `0x72756`): compares `(STFT + LTFT) / 2` (+ rear O2 shift `+0x20` when `rpm32 > 39` = 1248 rpm and `load_hi > 46`) against **`0x70928 = +5897` (+9.0% avg = +18% sum)** for `16250` passes (162.5 s) and **`0x7092A = -6554` (-10.0% avg = -20% sum)** for `13000` passes (130.0 s), only when `evap_state` is `0`, `1`, or `4` with `0xD02A <= 1638`. **However, fault record `0x72756` has all symptom bytes = `00`, so P0169 is completely disabled in all seven O7583 calibrations.**
- **`P0420` catalyst efficiency** (`lam_cat_mon_sm`, [0c9af0](../decomp/0c9af0.c) → [0c38fa](../decomp/0c38fa.c), `id=0x76`, record `0x7254e`):
  Requires closed loop (`0xFDB6.0`), steady check (`0xFDBA.12` from [0c9966](../decomp/0c9966.c)), speed `0..150 km/h` (`0x70448/0x7043E`), load inside `0x71B74..0x71B68`, coolant `> 0x70378` (`164` = **75.0 °C**), rear O2 valid (`+0x96.0`), and scaled cat temp **`0xE45D` in `143..233` (`~539..899 °C`)**. (Scaling proven from `0ce92a` `0ced12–0ced1c`: `0xE45C = (0xE45A << 2) + 0x842`, where `0xE45A` is `°C × 16`, so `0xE45D` = `4 °C/LSB − 33 °C`.)
  Evap inhibit (`0x70473`) is **`0` (disabled)** in `SA58300A`.
  After **`0x706E2 = 80` valid samples** (`90` in WA), if mean metric `0xF5BE` > **`0x7011B = 58`** (`48` in Euro-5 `XA` and Z18XER `WA`), it sets `0xFD62.0` and reports `P0420` sym 1 (`code 0x5A`).
- **Front/rear O2 & heater diagnostics:**
  Four independent cross-references prove `0c441c` (`0xD6C8`/`0xD6CA`/`0xF72A`) is the **B1S1 FRONT** heater and `0c407a` (`0xF56E`/`0xF570`/`0xF72C`) is the **B1S2 REAR** heater:
  1. `0ca774` (`P0030` = B1S1 front heater) takes `param_3 = 0xD6C8`, checks `+0x68.0` (front O2 ready), reads `+0x10C` (`0xF56C`).
  2. `0da954` (`P0135` = B1S1 front heater circuit) checks `0xD6C8` and `0xD6CA`.
  3. `0c3510`, `0c35e6`, `0c3652`, `0d8298` (all **front** O2 `P0130` checks) require `0xD6C8 == 4`.
  4. `0ca8f0` (`P0036` = B1S2 rear heater), `0dace2` (`P0141` = B1S2 rear heater circuit), `0c378c`, `0c386a`, `0d7cd6` (all **rear** O2 `P0136` checks) require `0xF56E == 4`, and `0d7cd6` writes `0xF52A` (rear heater PI feedback in `0c407a` vs `0x706BE = 4096`).
- **Other O2 fault paths & internal-impedance (`Ri`) measurement ([0d7cd6](../decomp/0d7cd6.c), [0d8298](../decomp/0d8298.c), [0a1ac8](../decomp/0a1ac8.c)):**
  - `0d7cd6` (rear) and `0d8298` (front) measure the Nernst cell internal resistance `Ri` (`+0xCA = 0xF52A` rear, `+0xF0 = 0xF550` front) by waiting for a quiet lean-side window (`+0x98` within `±200 mV` rear / `±150 mV` front of lean envelope `0x70874..7087A`, falling/flat slope `0x708F4..708FA`, ripple `< 0x7056E/70570`), then triggering a 1 ms `sys_tick_isr` pulse state machine (`0a1c86–0a1d1c`, table `0x936E2`/`0x936EE`): **`4 ms`** test-load pulse (`0x702E2`/`0x702E3`) followed by **`20 ms`** ADC recovery freeze (`0x702E0`/`0x702E1`), `1.00 s` cooldown (`0x706FA`/`0x706FC`).
  - Raw `Ri` from `(0xF694 - 0xF692)` is outlier-filtered (`0x7049E`/`0x7049F = 0` = enabled) in ceramic-temperature space via `0x7E45C`/`0x7E46C` (`14400..4752 = 900..297 °C` in `1/16 °C`, bands `-22.3%` / `+14.1%` from `0x70183..70186`, time-expansion `51/256` from `0x70135..70138`).
  - Accepted `Ri` is mapped through descriptors **`0x927B6`** (`0x7D1E8`, rear) and **`0x927BE`** (`0x7D208`, front) (`4915..2048`) into `+0xE6` (`0xF546`) / `+0x10C` (`0xF56C`), which `P0036`/`P0030` (`0ca8f0`/`0ca774`) compare against `2304..32000` (`< 2304` when `Ri > ~52 kΩ`, i.e., heater failed/cold). `P0136` sym 3 (`0c378c` `0c3812`) also requires rear `Ri > 60000` (`0x706BA`). Front O2 readiness (`0d8dc8` `0d8e64`) disables its `Ri` check (`0x706C8 = 0`) and triggers purely on voltage leaving `200..801 mV` (`0x7083E`/`0x70844`; `WA: 254..698 mV`), or `103..752 mV` (`0x7083C`/`0x70842`) above `650 °C` (`0x707B6 = 10400`) on fault retry.
  - `lam_mon_steady_check` ([0c9966](../decomp/0c9966.c)): PT1 filters `v_rpm` (`0x70668 = 524`, tol `60 rpm` `0x7067A`) and `v_air_charge_pred` (`0x705FA = 524`, tol `1887` `0x70608`), integrates air mass past `720` (`0x7060E`), and integrates throttle-angle delta `0xC1F5` (from `thr_dyn_detect` [0acf94](../decomp/0acf94.c)) into `+0x174` — but its throttle-jitter hysteresis gate `0x707DE`/`0x707DC` is `0`/`0` (`0 >= 0` sets `0xFDBA.12` unconditionally).
  - `P0130` `0x69` (`0c3510`): stuck high `> 410` (2.00 V) sym 1, stuck low `< 4` (20 mV) while clamped sym 2, mid-stuck `80..96` (391..469 mV) for `200` passes sym 3.
  - `P0130` `0x6A` (`0c3652`, 1 s): swing `< 79` (`82` WA) or stuck at init `41`/`143` after `300 s` → sym 4.
  - `P0130` `0x6D` (`0c35e6`): FC lean check `> 61` (298 mV) → **sym 5** (not sym 4 as `08_0be.tsv` stated).
  - `P0134` `0x6B` (`0ca0c8` → `0c393e`): slow switch period vs `0x70428/0x70429` (`64` SA/VA, `45` XA/WA), monotonicity hysteresis `200 mV` (`0x7086E = 41`) → sym 4.
  - `P0134` `0x6C` (`0ca42e` → `0c391c`): inactivity/oscillation vs `0x70426/0x70427` (`125`) → sym 3.
  - `P0136` `0x6F` (`0c378c`) / `0x70` (`0c386a`): rear O2 range/mid-stuck (`600 °C` override `0x707A8 = 40512`) / FC lean (`> 61` = 298 mV, `760 °C` override `0x707AA = 50752`).

### 2.3 Key Question 3: DTC 40-byte fault-record layout & Z16XER differences

The fault path table at **`0x90E90`** (`0..0x76`, 119 IDs, 8 bytes/entry: `{u16 rec_dpp0, u16 cb_off, u16 cb_seg, u16 dtc_lo_add}`) points to **85 distinct 40-byte records at `0x72346–0x7308D`**. Every byte decoded from [0b6b68](../decomp/0b6b68.c), [0b6f98](../decomp/0b6f98.c), [0b74aa](../decomp/0b74aa.c), [0b7720](../decomp/0b7720.c), [0b77d6](../decomp/0b77d6.c), [0b79fc](../decomp/0b79fc.c), [0b7bf4](../decomp/0b7bf4.c), [0c8c7a](../decomp/0c8c7a.c), [0ae3cc](../decomp/0ae3cc.c):

| Offset | Size | Meaning |
|---|---|---|
| `+0x00..+0x01` | 2 B | DTC base big-endian (`PCBU` top 2 bits); final DTC low byte = `rec[1] + tbl[6]` |
| `+0x02` | 1 B | Debounce increment/decrement step |
| `+0x03` | 1 B | Debounce fail limit (clamp min 1) |
| `+0x04` | 1 B | Secondary fault delay timer loaded into slot `+0x0A` (`0xD204`, decremented by `0b74d2`; `0b6b68` `0b6e32`); `0` in all 7 O7583 files |
| `+0x05` | 1 B | Symptom bitmask (`1 << (sym-1)`) triggering `0xFD46.13` snapshot into `0xC894` when `0xFD7E.8` set (`0b6b68` `0b6e3c`); `0` in all 7 O7583 files |
| `+0x06` | 1 B | Unused padding — verified never read anywhere in `O758301C` (`0` in all 7 O7583 files) |
| `+0x07` | 1 B | Drive-cycle count required before MIL when symptom flag `0x22` is set |
| `+0x08..+0x0F` | 8 B | Symptom sub-codes for symptoms `1..8` (`rec + 7 + sym`, stored in slot `+3`) |
| `+0x10..+0x17` | 8 B | Per-symptom flag bytes for symptoms `1..8`: `0x01`=enabled, `0x02`=immediate MIL, `0x04`=MIL sub-flag (`0b77d6`), `0x08`=2-trip/similar-conditions + aging_b (`40` cycles, `0x702CD`) + Mode `$07` pending, `0x10`=allow during `0xFDBE.6`, `0x20`=delayed MIL after `rec[7]` drive cycles, `0x80`=gradual decay when failing counter decrements |
| `+0x18..+0x1F` | 8 B | High bytes of the **8 freeze-frame DIDs/PIDs** captured by `obd_freeze_frame_fill` (`0b79fc`) |
| `+0x20..+0x27` | 8 B | Low bytes of the **8 freeze-frame DIDs/PIDs** (`(rec[0x18+i]<<8)|rec[0x20+i]`) |

**Z16XER / O7583 variations:**
- **Exactly 25 records differ**, and they split cleanly into **Pattern A (`SA`, `VA`, `XA`, and `WA`!)** vs **Pattern B (`SD`, `VD`, `VF` — files without a broadcast code)**. **Note:** `WA58300A` has **0 byte diffs** in `0x72346–0x7308D` (correcting `notes/14_cal_variants.md` §3.6, which counted diffs before `0x72346`).
- In Pattern B (`SD`/`VD`/`VF`):
  - **Disabled (`09→00`):** `P0420` (`0x7254e`), `P0030` (`0x72936`), `P0036` (`0x728e6`), `P0130` (`6a`/`6d`), `P0134` (`6b`/`6c`), `P0136` (`70`), `P0650` (`01→00`). (Plus `0x7041A`/`0x70419` raised `98→157` above max `147`, disabling both heater monitors in code too!)
  - **DTC-only (`09→01` / `1B→11`):** `P0135`, `P0136` (`6f`), `P0141`, `P0315`.
  - **1-trip/delayed MIL (`09→23` / `19→33`):** `P0170` (`09→23`, immediate MIL with `dc=0`!), `P0130` (`69`: `09→23`, `dc 0→3`), `P0443` (`19→33`, `dc 0→3`), `P0560` (`19→33`, `dc 0→3`), `P0340`/`P0105`/`P0115` (`19→33`, `dc=0`).
  - **Immediate MIL (`1B→13` / `49→03`):** `P0335`, `P0201`, `P0351`, `P0700`. `P0100` changes `dc 0→3` (disabled in both).
- **In our car (`SA58300A`, Pattern A):** `P0420`, `P0170`, `P0130`, `P0134`, `P0135`, `P0136`, `P0141`, `P0030`, `P0036` all use `0x09` (2-trip MIL via `0x08` + `0c8c7a`/`0c9860` + `0xE24E.3`).

### 2.4 Key Question 4: RAM addresses to log with `$23`

| Addr | Size | Name | Why log it |
|---|---|---|---|
| `0x0D01E` / `0x0D020` | 2+2 B | `v_evap_state` / `v_evap_substate` | Purge state (1 = arms P0170, 2/3/4 = active purge) |
| `0x0D024` | 2 B | `v_evap_purge_jump` | Feedforward STFT jump (up to +5.0% = `3277`) |
| `0x0D026` / `0x0D02A` | 2+2 B | `v_evap_purge_ratio` / `v_evap_can_load` | Commanded ratio & estimated canister fuel load |
| `0x0D060` / `0x0D070` | 2+2 B | `v_evap_dp_man` / `v_evap_valve_duty` | Vacuum (`120.6 LSB/kPa`) & final valve duty |
| `0x0D072` / `0x0D176` | 2+2 B | `v_evap_purge_flow_reach` / `v_purge_per_stroke` | Purge air subtracted from throttle SP & fuel subtracted from injector ticks |
| `0x0FD26` | 2 B | `v_evap_flags` | Enable/block/jump/probe bits |
| `0x0D6C8` / `0x0D6CA` | 2+1 B | `v_o2h_front_state` / `v_o2h_front_duty` | **Front** B1S1 heater state (`4`=normal) & duty |
| `0x0F56E` / `0x0F570` | 2+1 B | `v_o2h_rear_state` / `v_o2h_rear_duty` | **Rear** B1S2 heater state (`4`=PI) & duty |
| `0x0F52A` / `0x0F56C` | 2+2 B | `v_o2_rear_res` / `v_o2_front_res_diag` | Rear PI resistance (target `4096`) / front diag word |
| `0x0F492` / `0x0F494` | 2+2 B | `v_lam_clamp_tmr` / `v_lam_p0170_evap_tmr` | P0170 20 s clamp timer & 10 s arming timer |
| `0x0F5C2` / `0x0F5C4` | 2+2 B | `v_lam_trim_hi_cnt` / `v_lam_trim_lo_cnt` | `lam_trim_mon` counters (vs `16250`/`13000`) |
| `0x0F5D7` / `0x0F5BE` / `0x0F5E8` | 1+1+2 B | `v_cat_mon_state` / `v_cat_eff_metric` / `v_cat_mon_samples` | Live P0420 progress (fail if `> 58` after `80` samples) |
| `0x0FDB6` / `0x0FD62` / `0x0FD44` | 2+2+2 B | `v_lam_cl_flags` / `v_mon_flags_1` / `v_obd_mon_inhibit` | CL clamp/P0170 arm bits, monitor fail bits, inhibit bitmap |
| `0x0C81A` / `0x0D1FA` | 1+320 B | `v_flt_count` / `v_flt_tab` | Stored fault slots (10 × 32 B) |

### 2.5 Mode `$06/$07/$08/$09` dispatchers (all upgraded from `low` → `high`)

- [0ae302](../decomp/0ae302.c) (`obd_svc_06`): SAE Mode `$06`, 16-entry table at `0x90B28` (MIDs `00/01/02/20/21/40/41/42/60/80/A0..A5` → `0x0D6B4A..0x0D7496`).
- [0ae3cc](../decomp/0ae3cc.c) (`obd_svc_07`): SAE Mode `$07`, pending DTCs where `(symptom_flags & 0x09) == 0x09 && (v_flt_id_flags[id] & 0x04)`.
- [0ae45e](../decomp/0ae45e.c) (`obd_svc_08`): SAE Mode `$08`, 1-entry table at `0x90B8A` (TID `0x00` → `0x0D750C` only; no Mode 08 actuator tests).
- [0ae526](../decomp/0ae526.c) (`obd_svc_09`): SAE Mode `$09`, 4-entry table at `0x90B92` (InfoTypes `00/02/04/06` → VIN, CALID, CVN).

## 3. Per-function summary table

All 78 functions are listed in [33_obd_diag_evap.tsv](../symbols/33_obd_diag_evap.tsv) with `high` confidence. Summary of the main groups:

| Group | Key functions | Purpose |
|---|---|---|
| Catalyst & O2 diags | `0c3510`, `0c35e6`, `0c3652`, `0c36f8`, `0c378c`, `0c386a`, `0c38fa`–`0c3960`, `0c98f2`, `0c9966`, `0c9af0`, `0c9eb0`, `0ca036`, `0ca096`, `0ca0c8`, `0ca42e`, `0ced34`, `0d2ae2` | P0130/P0134/P0136/P0169/P0170/P0420 monitors, steady check, ambient offset, cold-start cat heating |
| O2 heaters & circuit tests | `0c407a` (rear), `0c4336`/`0c43c4`/`0c441c` (front), `0ca774` (P0030), `0ca8f0` (P0036), `0d7c02`, `0d7cd6`, `0d81c4`, `0d8298`, `0d877c`, `0d87f6`, `0d882a`, `0d8ab6`, `0d8b38`, `0d8b66`, `0d8dc8`, `0d8e72` | Front/rear heater PWM, heater resistance monitors, sensor circuit tests, ready timers |
| EVAP / canister purge | `0aba92`–`0acb40` (18 funcs), `0b2d0e`, `0b2e60` | Purge enable/phase/conditions/valve model/transport model/fuel-per-stroke `0xD176` |
| Fault reporting & aux OBD | `0b6b68`, `0b6f98`, `0b7248`, `0b4d16`, `0b4d50`, `0b5eae`, `0b6924`, `0c8e44`, `0ce1d8`, `0da954`, `0dace2`, `0db6f0`, `0db852`, `0dba2c`, `0ae302`–`0ae526` | 40-byte DTC engine, monitor inhibits, drive cycle, output-stage/battery/fuel/oil/starter diags, Modes `$06–$09` |

## 4. Key calibration items (stock `SA58300A` = v2; O7583 diffs)

| Addr | Name | SA58300A (= v2) | Other O7583 diffs | Role |
|---|---|---|---|---|
| `0x7011B` | `c_cat_p0420_thr` | `58` | `XA=48, WA=48` | P0420 catalyst efficiency fail threshold |
| `0x7018A`/`B` | `c_air_purge_k_inflow`/`thr_sp` | `255` / `255` | — | Full (`1.0×`) purge air compensation in manifold & throttle SP |
| `0x70378`/`379`/`383` | `c_cat_mon/evap/p0170_ect_min` | `164`/`147`/`177` | — | 75.0 / 62.25 / 84.75 °C enable floors |
| `0x7039F`/`3A0` | `c_cat_mon_temp_max`/`min` | `233` / `143` | — | `0xE45D` window (~539..899 °C) |
| `0x70419`/`41A` | `c_htr_rear/front_mon_ubatt_min` | `98` / `98` | `SD/VD/VF=157` | Disables P0030/P0036 in Pattern B (`157 > max 147`) |
| `0x70428`/`429` | `c_o2_sw_thr2`/`thr1` | `64` / `64` | `XA=45, WA=45` | Front O2 slow-response thresholds (`P0134`) |
| `0x70473` | `c_cat_mon_evap_inh_en` | `0` | — | Purge does not pause cat monitor |
| `0x70526` | `c_evap_can_load_max` | `19661` | `WA=24576` | Max canister load `0xD02A` |
| `0x705E2` | `c_evap_flow_to_fuel_k` | `4348` | `WA=4883` | Vapour flow → fuel ticks (`0xD176`) |
| `0x706BE` | `c_o2h_rear_res_tgt` | `4096` | — | Rear heater PI resistance target |
| `0x706E2` | `c_cat_mon_cnt_min` | `80` | `WA=90` | Samples before P0420 decision |
| `0x706E4`/`6E6`/`7CE` | `c_evap_phase1/2/3_len` | `1200`/`4000`/`350` | — | Purge vs pause durations |
| `0x70922` | `c_evap_purge_jump_cap` | `3277` (5.0%) | `WA=2621` | Max purge-onset STFT jump `0xD024` |
| `0x70928`/`92A` | `c_lam_trim_hi`/`lo` | `+5897`/`-6554` | — | `lam_trim_mon` (+9% / -10% avg; P0169 disabled) |
| `0x70948`/`94A`/`94C` | `c_evap_dp_min*` | `362`/`482`/`482` | — | 3.0 / 4.0 / 4.0 kPa vacuum minimums |
| `0x72346–0x73066` | 85 × 40-byte DTC records | Pattern A | `SD/VD/VF` Pattern B (25 recs); `WA` = 0 diffs | DTC codes, debounce, MIL/2-trip flags, 8 freeze-frame PIDs |

All 85 fault records and ~340 scalars/axes/maps read by W8 functions are itemized in [33_obd_diag_evap.tsv](../symbols/33_obd_diag_evap.tsv).

## 5. What this means for the owner's complaints and calibration changes

- **Driveability (both petrol & LPG):** EVAP purge **is active at idle** and directly subtracts `0xD072` from the throttle-area setpoint (`0c577a`) while subtracting `0xD176` from injector ticks (`0d5f32`). Normally this is transparent on both fuels (even on LPG, because the petrol vapour goes into the manifold). A stuck-open or drifting purge valve would create unmetered air and throttle error identically on **petrol and LPG**, and could contribute to rough idle (E20) or the `+12%` LTFT.
- **No risk of P0170 from custom calibration alone (but LPG does trip `P0170-11`):** custom calibrations touch zero W8 items. On petrol, total trim stays well inside `+25%` (`+3–9%`). On LPG, the `+12%` LTFT ceiling leaves only `+13%` STFT headroom, and the Zavoli's `63–88 °C` warm-up lean wall (`+17–25%`) repeatedly hits `0xFDB6.3` right across the `84.75 °C` P0170-11 threshold. `P0169` is disabled by calibration (`0x72756 = 00`).
- **Level-2/Level-3/checksum:** Zero overlap with Level-3 watchdog Q/A or `0x7E500–0x7E9BF`. Any future edit in `0x70000–0x73EDF` or `0x74000–0x7E9BD` requires `python3 -m tools.simtec_mappack check <bin> --fix`.

## 6. Open questions

1. **Physical O2 heater pin check:** Confirm with a `$23` read on a cold start (or unplugging B1S1/B1S2 briefly with ignition off) that `0xD6CA`/`0xF72A` really drives the pre-cat heater connector and `0xF570`/`0xF72C` drives the post-cat connector (software matches P0030/P0036/P0135/P0141 100%).
2. **Is the purge valve contributing to idle/LTFT?** Log `0xD01E`, `0xD026`, `0xD02A`, `0xD070`, `0xD072`, `0xD176` via `$23` alongside `0xF464`/`0xF470`/`0xF47A` on both petrol and LPG, and test idle with the canister purge line temporarily clamped.
3. **Remaining `med`-confidence rows (53 rows, 0 `low`):** 46 split-map axes/tables whose exact physical unit is unverified plus 7 promoted scalars (`0x7056E`/`0x70570` Ri ripple base, `0x708F4..0x708FA` Ri slope factors with `0x3333` divisor, and `0x70191` delay-to-period scale in `0ca42e`) whose code role, formula, and polarity are verified from disassembly but whose underlying hardware/timebase scaling constant is inferred.
4. **Fault record `+0x04..+0x06`:** Verified across all `0x90E90` readers — `+0x04` (delay timer, `0b6e32`) and `+0x05` (snapshot symptom mask, `0b6e3c`) are read only by `0b6b68`, `+0x06` is never read anywhere in `O758301C`, and all three bytes are `0x00` in all 7 O7583 calibrations.
