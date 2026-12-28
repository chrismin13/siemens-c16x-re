# Package W5: temperature models, loss torque, and cooling

Reverse-engineering note covering temperature sensing/models, exhaust/catalyst temperature, the full loss-torque chain (including idle torque adaptation), thermostat/fan cooling, the oil-level monitor, and two misfire-roughness blend routines. All findings were verified against the disassembly in `ecu/simtec75/re/decomp/*.c`, calibration binaries (`SA58300A.dr` stock, `SA58300A_custom_v2.dr` v2, and the other SPS `.dr` files), and vehicle traces (`snap_keyon.log`, `snap_warm_idle.log`, `2026-12-19_0049_v2`, `2026-12-19_0059_v2`, and `2026-12-19_1725_v2`). Companion symbol file: [26_temps_losses.tsv](../symbols/26_temps_losses.tsv) (191 rows: 33 `func`, 18 `ram`, 127 `cal`, 13 `map`; 0 missing unnamed mappack items).

> **Note:** Fuel in `2026-12-19_1725_v2` was LPG except `18:05:48–18:29:05` (petrol). All mechanisms below (thermal models, loss torque, idle adaptation, anti-stall floor, thermostat, `0cf418` phase latency) run identically on LPG and petrol.

## 1. What the package covers

- **Modelled oil temperature (`0xCB19`):** `0cf966`, `0cf9a8`
- **5-phase temperature/lookup task (`0x1C`, 100 ms):** `0cf418`
- **Temperature sensors & substitute:** `0ced5a`, `0cee90`, `0cef58`, `0cf76e`, `0ce65c`, `0ce8cc`, `0d4712` (`fuel_tc_thresh_init`)
- **Exhaust & catalyst temperature model (`0xE458`/`0xE45A`):** `0ce92a`
- **Loss torque chain (`0xE646`/`0xE648`) & idle adaptation (`0xD384..`):** `0d379a`, `0d35e8`, `0d376c`, `0d0c38`, `0d3634`, `0d35fe`, `0bb220`, `0bb506`, `0bb568`
- **Cooling (thermostat, rationality, fan):** `0b5574`, `0b559c`, `0a9af2`, `0a9b12`, `0b5cc4`, `0a9d2c`, `0a9d5c`, `0b663c`
- **Cold-start misfire-roughness blend (not cooling):** `0a9e84` `misf_rough_blend_model`, `0b5dbc` `misf_warmup_blend`
- **Oil-level monitor:** `0c3c64`, `0c3f88`, `0c3fb8`

## 2. How it works

### 2.1 Modelled oil temperature (`0cf966`, `0cf9a8`) — Key Question 1

- **Units:** `v_oil_temp 0xCB19`, `v_oil_temp_peak 0xCB1A`, `v_oil_temp_max_run 0xCB69` are `raw − 40 °C` (1 K/bit); `v_oil_temp_q8 0xE488` is `(°C + 40) × 256`. Coolant, IAT, and ambient (`0xCB55`, `0xCB4F`, `0xCB44`) are `raw × 0.75 − 48 °C`; `0cf9a8` converts them via `× 0xC000 >> 16 − 8` (`0cf9b4–0cf9c4`, `0cf9d4–0cf9e4`).
- **Init ([0cf966](../decomp/0cf966.c)):** called at `sys_app_init`. Sets `0xCB19 = 0xCB1A = 0xCB69 = m_oil_init_temp(ECT, IAT)` (`0x73873`, axes `0x70BCC`/`0x70BD5`) and `0xE488 = raw << 8`.
- **Update ([0cf9a8](../decomp/0cf9a8.c)):** scheduler task `0x6C` (1 s Q3 app, table entry `0x930A8`), **with no engine-running guard — it runs continuously with ignition on, even at rpm = 0 (KOEO)**:
  1. `0xCB67 = max(0, oil − amb)` (`0cf9c8–0cf9d0`), `0xCB68 = clamp_s8(oil − ECT) + 128` (`0cf9e8–0cf9f4`).
  2. Combustion heating (`0cf9f8–0cfa52`): `heat = (m_oil_heat_rate(rpm32, pred_load_hi 0xD6DF) − 0x8000) × m_oil_heat_scale(oil) / 32`. `0x71F0E` is `0.0 K/s` at load 0, up to `+0.359 K/s` at 6400 rpm / load 86; scale `0x73142` is `[0.91, 1.22, 1.38, 1.50, 1.69]` at `[-30, 0, 20, 50, 100 °C]`.
  3. Ambient cooling (`0cfa54–0cfa8c`): `cool = m_oil_cool_amb(0xCB67, speed) − 0x8000` (`0x71F8E`). Has a sharp step from `0.0 K/s` at `damb = 0` to **`−0.059 K/s` (0 km/h) / `−0.102 K/s` (≥50 km/h) at `damb = 1`**, reaching `−0.312 K/s` at `damb = 110, 180 km/h`.
  4. Coolant exchange (`0cfa8e–0cfab6`): `exch = m_oil_cool_ect(0xCB68) − 0x8000` (`0x71FEE`). `+2.09 K/s` at `−35 K`, `+0.082` at `−26 K`, `+0.027` at `−12 K`, `+0.008` at `0 K`, `−0.051` at `+24 K`, `−0.301` at `+60 K`. **Hardware distinction:** MY2007 `Z16XER` (`SA58300A`/`SD58300A`, including this car) has **no oil-to-coolant heat exchanger** (passive block conduction only); 2008+ `Z16XER` (`VA/VD/VF/XA58301A`) and `Z18XER` (`WA58300A`) have the oil-to-coolant heat exchanger and calibrate `0x71FEE` 3–7× stronger (`+0.270 K/s` at `−26 K`, `+0.199` at `−10/−12 K`, `−0.160` at `+12/+24 K`, `−0.590` at `+60 K`).
  5. Integrates `0xE488 = sat_u16(0xE488 + heat + cool + exch)` (in `1/256 K/s`), copies high byte to `0xCB19`, updates peak `0xCB69`/`0xCB1A`.
- **Direct verification on this car (`traces/2026-12-07_ecu/snap_keyon.log`):**
  - `CB55 = 118 (40.50 °C)`, `CB4F = 94 (22.50 °C)`, `CB44 = 72 (6.00 °C)` (from CAN `0xC786`; `CB45 = 69 = 3.75 °C`).
  - `m_oil_init_temp(118, 94) = 78.53 → 79 (39 °C)`, matching **`CB69 = CB1A = 79 (39 °C)`**.
  - **`CB19 = 65 (25 °C)`**, **`E488 = 16757 (25.46 °C)`**, `CB67 = 19 (25−6)`, `CB68 = 113 (25−40+128)` — matching a KOEO cooldown of **~183 s (~3 min)** from `39 °C` at `amb = 6 °C`!
  - `snap_warm_idle.log`: `CB19 = CB1A = 132 (92 °C)`.
- **What `0xCB19` read in `2026-12-19_1725_v2` at `17:36:33` (owner's question):**
  - **Direct `$23` reads of `0xCB19`:** **none** in `1725_v2/ecu.log` (the 3 grep hits for `0CB19` are coincidental bytes inside `110#`/`300#` CAN frames). Earlier `$23` samples exist only in `snap_keyon.log` (`25 °C`), `snap_warm_idle.log` (`92 °C`), `2026-12-19_0049_v2` (`95 °C` ×3), and `2026-12-19_0059_v2` (`98 °C` ×2).
  - **Simulation from `ecu.log` (starts `17:25:37` KOEO, `ECT = 43 °C`, `IAT = 31 °C`, crank at `17:36:20`, `ECT = 41 °C` at `17:35:58`, `40 °C` at `17:36:33`; moving IAT median = `20 °C`, min = `18 °C`):**
    - `m_oil_init_temp(43, 31)` = **`41.8 °C`**.
    - Because `0cf9a8` cooled the oil for ~10 min 43 s with engine off (`rpm = 0, load = 0`), the simulated oil temperature at **`17:36:33`** is:

| Assumed `amb` (`0xCB44`) | `init` | `17:30:00` | `17:36:09` | **`17:36:33`** | `17:40:00` | `17:50:00` | `18:00:00` | `18:15:00` |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 5 °C | 41.8 °C | 24.1 °C | 18.7 °C | **20.3 °C** | 45.7 °C | 80.5 °C | 86.7 °C | 84.9 °C |
| 10 °C | 41.8 °C | 25.0 °C | 19.8 °C | **21.4 °C** | 45.8 °C | 81.2 °C | 88.2 °C | 86.3 °C |
| 15 °C | 41.8 °C | 26.4 °C | 21.6 °C | **23.2 °C** | 45.9 °C | 82.2 °C | 90.7 °C | 89.2 °C |
| **20 °C** | 41.8 °C | 27.6 °C | 22.9 °C | **24.5 °C** | 46.1 °C | 83.1 °C | 92.9 °C | 91.8 °C |
| 25 °C | 41.8 °C | 28.6 °C | 25.0 °C | **26.7 °C** | 46.5 °C | 83.8 °C | 94.7 °C | 93.8 °C |
| 30 °C | 41.8 °C | 31.0 °C | 31.0 °C | **32.5 °C** | 50.1 °C | 85.5 °C | 97.6 °C | 96.6 °C |

    - **Cross-check from KOEO CAN `0x120` (`CFF2 = E646`):** `17:25:37` = `0x2BE` (`−24.50 Nm`, `b4 = 24`), `17:26:19` = `0x2BD` (`−24.75 Nm`), `17:32:25`..`17:35:55` toggled `0x2BC/0x2BD` (`−25.00/−24.75 Nm`, `b4 = 24` → `E646 ∈ [−24.97, −24.53] Nm`), then jumped to **`−28.50 Nm` (`b4 = 28`)** at `17:36:19.997` when `tq_loss_start_temp` added `−3.86 Nm`. Notice the KOEO drift from `17:25:37` to `17:35:55` is only `−0.3..−0.5 Nm` (not the `−1.45 Nm` expected if oil started at `41.8 °C` at `17:25:37`), suggesting ignition may already have been on ~2–3 min before logging began (so oil was already ~27–30 °C at `17:25:37`), and by `17:36:33` the model was in the **~20–27 °C** range (vs `40–41 °C` coolant).

### 2.2 Five-phase temperature & lookup task (`0cf418`) — Key Question 3

Task `0x1C` (`100 ms Q3 app`, [0cf418](../decomp/0cf418.c)) increments `0xCB60` mod 5 (`0cf418–0cf42c`, `0cf6c2–0cf6d2`), so **every case runs once per 500 ms**:

| Phase | Calls / outputs | Worst-case latency (from ECT/IAT/gear change) |
|---|---|---|
| **0** | `sens_ect_task` (`0cef58` → `0xCB55`, `0xCB5C`, P0115/P2182), `sens_ect_substitute_model` (`0cf76e` → `0xCB56`, updated every 20 calls = **10 s**), `misf_temp_factor_calc` (`0xCB01`), `v_runup_rpm32 0xCB4D`, `FD68.3`, OBD warmup flags `0xCAF1` | **500 ms** (substitute `0xCB56`: **10 s**) |
| **1** | Wall-film factors `v_film_resume_fac 0xE6FA` (`0x7842E`), `v_film_skip_fac 0xE6F8` (`0x7841E`) | **500 ms** (up to **1.0 s** after ECT step if phase 0 ran just after phase 1) |
| **2** | Idle targets `0xE18C..0xE196` (manual: `0xE18C` `0x7CFDC`, `0xE190` `0x7D014`, `0xE194` `0x7CFC4`, `0xE196` `0x7CFFC`; Easy/auto: `0x7CFD0/E8/08/20`), **fuel-cut exit rpm `0xCC05` (A/C) / `0xCC06` (no A/C)** (`0x77073/0x770F5` manual; `0x7709D/C7/11F/149` Easy/auto) | **500 ms** (up to **1.0 s** after ECT step). **Gear changes also wait up to 500 ms** before `0xCC05/0xCC06` updates |
| **3** | `v_inj_ang_ect_weight 0xCB59`, cat-start `0xCBE4`/`0xCBE3`, `v_knk_ect_scale 0xCA61`, `FD68.4` window (`75.0..125.25 °C`), `ign_coolant_ofs` (`0aa1b2`) | **500 ms** (up to **1.0 s** after ECT step) |
| **4** | `sens_iat_task` (`0cee90` → `0xCB4F`, P0110), `cool_thst_fault_flag` (`0b5d92`, if `FD76.0`) | **500 ms** |

Notice that `sens_ect_task` runs in phase 0 while phases 1–3 run *after* it (`0 → 1 → 2 → 3`), so within a single cycle an ECT change propagates to phase 1 in 100 ms, phase 2 in 200 ms, and phase 3 in 300 ms — **500 ms worst-case** from the physical ADC change (plus the 10 ms ADC filter `0xE47A`). A *gear* change feeding `0xCC05/0xCC06` sees the full **0–500 ms** jitter.

### 2.3 Temperature sensors & ECU NTC (`0ced5a`, `0cee90`, `0cef58`, `0cf76e`, `0ce65c`, `0ce8cc`)

- **Boot init ([0ced5a](../decomp/0ced5a.c)):** reads ECT ADC `0xF9B8` → `0xCB55` (fallback IAT, then `0x70396`), and ECT2 `0xF9B6` → `0xCB5C` (if `FD76.0`, fallback `ECT − 0x70357 + 0x40`; `0x70357 = 64` → `ECT2 = ECT + 0`).
- **IAT ([0cee90](../decomp/0cee90.c)):** `0xF994 >> 2` → map `0x92162` → `0xCB4F`; single-sample jump > `0x703AD = 5` (`3.75 K`) holds the previous value for one call; P0110 (id 6) debounced; fallback `0x703BA`/`0x703BB`.
- **ECT & ECT2 ([0cef58](../decomp/0cef58.c)):** filtered ADC `0xE47A` → `0x9211A` → `0xCB55`, P0115 (id 7: range, jump debounce `0x70153`, plausibility against `0xCB56 > 0x70397 = 49.5 °C` while `ECT < 0x70376 = 0 °C`). On `FD76.0`, ECT2 `0xF9B6` → `0x9212A` → `0xCB5C`, P2182 (id `0x67`, jump debounce `0x70152 = 6` → 3.5 s; plausibility start temp `0x7035A = 0` disables plausibility).
- **ECT substitute ([0cf76e](../decomp/0cf76e.c)):** updates `0xCB56` every 20 calls (10 s) via `0x92122(air_flow 0xD6E4)`, capped at `0x70398 = 110 °C`; warmup delays `0x7076C = 30` (15 s) and `0x7076E = 50` (25 s), fuel-cut cooldown delay `0x70770 = 120` (60 s).
- **Ambient ([0ce65c](../decomp/0ce65c.c)):** 1 s; `0xCB45` drops immediately when `IAT < 0xCB45`, rises to `IAT − 5` only after speed > `45 km/h` for `240 s` and `< 60 s` stationary (`0x70342 = 60`), clamped `[0x11, 0x7C]`. `0xCB44` prefers CAN `0xC786` when `FD32.7 && !FD32.8` (confirmed live in `snap_keyon.log`: `CB44 = 6.0 °C` vs `CB45 = 3.75 °C`).
- **ECU NTC ([0ce8cc](../decomp/0ce8cc.c)):** 1 s; `0xE454 = 0xCED8 << 2` → map `0x92076` (`data 0x77C50`, `x = [208..1023]`, `y = [251..11]` → **`raw × 0.75 − 48 °C`**) → `0xCB49`. `0xCED8` is written from `0xCD82` in `099b88.c`. **On this car (`snap_keyon.log`), `0xE454 = 1020` (`0xCED8 = 255`) → `0xCB49 = 37` (`−20.25 °C`)** — i.e. the NTC input is pulled high / unpopulated, and `0xCB49` has **no readers outside `0ce8cc`**.

### 2.4 Exhaust & catalyst temperature model (`0ce92a`)

Task `0x47` (100 ms Q3, [0ce92a](../decomp/0ce92a.c)) runs two coupled PT1 models plus O2 dew-point energy integration (`0xE462:0xE464`, releasing `FD66.11` front / `FD66.12` rear):
- **Scale confirmed from map ranges (`1/16 °C/bit`):** base exhaust temp `0x9209E(rpm32, pred_load_hi)` = `5760..16160` (`360..1010 °C`), spark-retard add `0x920AA` = `0..4000` (`0..+250 °C`), cat exotherm `0x920F6` = `800..2400` (`+50..+150 °C`). That matches `notes/12_0d6.md`'s cat-hot FC inhibit (`0x707B0 = 14080` → `880 °C`, hysteresis `0x707AE = 160` → `10 °C`).
- **PT1 time constants (100 ms tick, `τ = 0.1 / (k/65536)`):**
  - Exhaust `0xE458`: `0x70540 = 7` (`τ ≈ 936 s`, key-off/crank), `0x70542 = 262` (`τ ≈ 25 s`, `FDBE.4` cooling), `0x70544 = 1311` (`τ ≈ 5.0 s`, fuel-cut `FDBE.5` cooling); otherwise maps `0x920D2` (heating) / `0x920DE` (cooling).
  - Catalyst `0xE45A`: `0x70546 = 13` (`τ ≈ 504 s`, key-off/crank), `0x70548 = 66` (`τ ≈ 99 s`, `FDBE.4`), `0x7054A = 39` (`τ ≈ 168 s`, fuel-cut `FDBE.5`); otherwise maps `0x92102`/`0x9210E`.

### 2.5 Loss torque chain & idle torque adaptation — Key Question 2

Full assembly of `0xE646` (live, `v_tq_loss`) and `0xE648` (filtered fixed-Δp, `v_tq_loss_f`), all `Nm × 32`, **negative = drag**:

1. `0d379a` (`tq_loss_coolant`, init + `0d544c` slot 7): `0xE64A = map 0x9256C(ECT 0xCB55, oil 0xCB19) − 0x8000` (`−32..0 Nm`).
2. `0d35e8` (`tq_loss_start_temp`, at start `0d978e`): `0xE64C = map 0x92578(start ECT 0xCB57) − 0x8000` (`−22, −7, −4, 0 Nm` at `−30, 0, 39.75, 75 °C`).
3. `0d376c` (`tq_loss_start_decay`, 100 ms `0ce80c`): while `0xE64C != 0` and `FDC2.13`, subtracts `map 0x92580(0xCB57) − 0x8000` (`−0.22, −0.41, −0.50, −2.0 Nm` per 100 ms — both negative, so `0xE64C` ramps to 0 in `0.2–10 s`).
4. `0bb568`/`0bb220`/`0bb506` (idle torque adaptation):
   - Enable `FD4C.3` (100 ms): idle CL `FD4E.2`, ECT `168..211` (`78..110 °C`), `|idle err 0xE16C| < 75 rpm` for `35 × 100 ms` (`3.5 s`), no sensor fault, vehicle stopped, `!FD4C.11`, config stable (`0x7015B = 0`).
   - Learner `0bb220` (100 ms): updates 6 cells (`0xD384/86/88` A/C off, `0xD38C/8E/90` A/C on → PT1 `0xD38A` via `0x70133 = 41/256`) by `cell -= idle_I 0xD3B8 × gain` (`0x705B0 = 328`), clamped `±640/±800` (`±20/±25 Nm`); resets to `0x709AC = −320` (`−10 Nm`) on first start after programming (`0x3D00 == 0xFF`).
   - Rpm scaler `0bb506` (10 ms Q2): multiplies cells by `0x91AF0(rpm)` (`1.0` at `0..1250 rpm`, `0.867` at `1500`, `0.470` at `1750`, `0.301` at `2000`, `0.0` at `3000`) → `0xD392..0xD398`; `0xD39A = 0xD398` when A/C on (`FD70.8`) or `FD2A.5`, else 0.
5. `0d0c38` (`tq_loss_cam_calc`, cam phasing, not electrical loads): `0xE4EC = map 0x92288(rpm, MAP 0xD702) × (map 0x92294(cam_in 0xD41E, cam_ex 0xD552) − 0x8000) >> 15`. **Double-disabled in SA58300A and all SPS files:** `0x7C800` is all `0` and `0x7E112` is all `32768`.
6. `0d3634` (`tq_loss_model`, 10 ms Q2 `0ce720`):
   - `0xE658 = sat_u16(0xD700 − 0xD702)` (throttle Δp), `0xE650 = map 0x7DF8A(rpm, Δp) − 0x8000`.
   - `non_pump = 0xE64A + 0xE64C + 0xD39A + (0xD394 if auto+FD30.3 else 0xD392)`.
   - **`0xE64E = 0xE650 + non_pump`**.
   - **`0xE648` (`v_tq_loss_f`):** substitutes fixed Δp `c_tq_loss_dp_fixed = 8442` (`0x706B8`) into `0x7DF8A` (`0xE652`), adds `non_pump + 0xE4BC × (255/256) + 0xE4EC`, and PT1-filters with **`k = 2/256` (`0x70134`)** per 10 ms call (`τ ≈ 1.28 s`).
   - Floor `0xE656 = map 0x92588(rpm, ECT) − 0x8000` (`−207..−86 Nm`, never binds in normal driving).
7. `0d35fe` (`tq_loss_calc`, 10 ms Q2 `0ce772`): calls `0affe6` (`0xE4BC` = fan+alt+A/C load) and `0d0c38` (`0xE4EC` = 0); `0xE654 = 0xE64E + 0xE4BC + 0xE4EC`; **`0xE646 = max(0xE656, 0xE654)`**.

**Loss torque budget (SA58300A, Nm, before `idle_adapt` and `0xE4BC`):**

| Condition | `cool` (`0xE64A`) | `start` (`0xE64C`) | 800 rpm (Δp=8442) | 1200 rpm (Δp=4221) | 2000 rpm (Δp=4221) |
|---|---:|---:|---:|---:|---:|
| Cold 0 °C, oil 0 °C (at start) | −18.00 | −7.00 | **−46.25** | **−43.52** | **−41.89** |
| Cool 20 °C, oil 20 °C (at start) | −11.19 | −5.49 | **−37.93** | **−35.20** | **−33.57** |
| `17:36:33` (ECT 41, oil 24, start) | −7.76 | −3.86 | **−32.86** | **−30.13** | **−28.51** |
| Warming (ECT 60, oil 45, decayed) | −5.27 | 0.00 | **−26.52** | **−23.79** | **−22.16** |
| Warm (ECT 96, oil 90) | 0.00 | 0.00 | **−21.25** | **−18.52** | **−16.89** |

- **Pumping map `0x7DF8A` alone (Nm):** `800 rpm`: `−16.25` (Δp=0) to `−23.34` (Δp=12060); `1200 rpm`: `−15.47` to `−22.35`; `1600 rpm`: `−15.00` to `−21.41`; `2000 rpm`: `−14.17` to `−20.94`.
- **Cross-check on `2026-12-19_1725_v2`:** inverting `tq_min_nm = (−0xE648)·k + I` across 9 warm samples (`1466–2981 rpm`, `k = −0.92..−1.00`, `I = 0`) yields **`0xE648 = −20.2..−22.3 Nm` (median `−20.5 Nm`)**, matching `pump(dp=8442) = −21.25..−19.66 Nm` plus small `idle_adapt`/`0xE4BC`. Passive `0x120 b4` (`|0xE646|`) warm medians: `23 Nm` (800), `22 Nm` (1200), `21 Nm` (1600), `19 Nm` (2000).
- **How a loss error `ΔL` (Nm, negative = more drag) propagates:**
  - **Anti-stall floor `0xE4D6` ([0d0a98](../decomp/0d0a98.c)):** `floor = (−0xE648)·k + I`, where `k = 0x92274(rpm/idle)` = `+1.0` at 1.0×, `+0.75` at 1.2×, `+0.25` at 1.6×, `0.0` at 2.0×, `−1.0` at 4.0×. So `ΔE648 = −1 Nm` shifts the floor **`+1.0 Nm` at 800 rpm**, `0 Nm` at 1600 rpm, and **`−1.0 Nm` at ≥3200 rpm**. In fuel cut (`FDBE.5`), `0xE4D6 = 0xE646` (1:1).
  - **Max torque `0xE4CC` / CAN `0x120 E4D4`:** shift **`+1.0 × ΔE648`** directly.
  - **CAN `0x120` actual torque `0xCFF2` ([0ab526](../decomp/0ab526.c), [0b066e](../decomp/0b066e.c)):** shifts **`+1.0 × ΔE646`** directly; byte 4 is `floor(|0xE646|/32)`.

### 2.6 Cooling: thermostat, rationality, fan (`0b5574`, `0b559c`, `0a9af2`, `0a9b12`, `0b5cc4`, `0a9d2c`, `0a9d5c`, `0b663c`)

- **`0a9b12` (`cool_thst_mode_bounds`):** runs from `0d544c` slot 7 when `FD76.0`. Sets thermostat mode flags `FD20.2..6` (ECT `69.75..115.5 °C`, ECT2 `≤112.5 °C`, oil `40..127 °C`, IAT `≤75 °C`, baro `≥7839`, thst err `0xC7F9`, A/C pressure `≤135`) **and** computes active target bounds `0xC1AE` (min, `0x90920(0xC1B0) = 99.8..90.0 °C`) and `0xC1AF` (max = min of `0x90918(0xC1B0)` flat `105 °C`, `0x90928(0xC1B1)` `95.2..105 °C`, and **gear-specific** `0x90930(rpm32, gear)` — `95.2 °C` at `≥1504 rpm` in N, `90.0 °C` at `≥4608 rpm` in g1 and `≥4800 rpm` in all gears). `0x70197 = 0` disables knock filtering into `0xC1B1`.
- **`0b559c` (`cool_thst_ctrl`):** slot 7, `FD76.0`. State 2 dispatches `v_gear` through jump table `0x90E1A` (`0b57a6`) to pick one of **4 gear-specific load-vs-rpm target maps** (`0x90DAE` g0/1/8, `0x90DBA` g2, `0x90DC6` g3, `0x90DD2` g4–7; all `90.0..105.0 °C`) into `0xC7FD`, takes `min(0xC7FD, 0xC7FE)`, clamps to `[0xC1AE, 0xC1AF]`, applies hold delays `0x90DFE` (15) / `0x90E06` (25), then FF `0x90DDE` + P `0x90DEA` + I `0x90DF6` → PWM `0xD1C0` (`2.5..97.5%`).
- **`0b5cc4` (`cool_thst_diag`):** P0597 (id `0x68`) checks driver status bits `0xF968/6C/70` bit 14 inside duty window `[2949, 63898]` (`4.5..97.5%`) and `0xC1B2`.
- **`0a9d2c`/`0a9d5c` (cold-start rationality):** armed at start if start ECT in `(-9.75, 50.25) °C` and `IAT > -9.75 °C`; after run time > `0x9093C(start ECT)` (`120..300 s`), compares `0xCB55` vs `0xCB5C − 0x40` (tol `66`), sets `0xC1B3`.
- **`0b663c` (`cool_fan_output`):** steps fan stage `0xC805` toward request `0xC808` at one stage per `0x70309` s (A/T down-step delay `0x7030F = 255`), drives relays `FDCC/FDCA.11`, `FDD2/FDD0.6`, `FDCC/FDCA.13` or PWM `0xF728` (`FD76.9`). Fan/alt loads are in [18_pump_fan_alternator.md](18_pump_fan_alternator.md).

### 2.7 Oil-level monitor (`0c3c64`, `0c3f88`, `0c3fb8`)

Task `0x6E` (100 ms Q3, gated by `FD74.13`): requires `FD8A.11`, rpm `992..4000`, net torque `10..100 Nm` (`0x7097E/7C = 320/3200`), speed `10..150 km/h`, accel `±46` (`0x708B6/B4`), post-start delay `0xCA7C == 0` (init map `0x91DC2` is all 0), and **`0xCB19 ≥ 50 °C`** (`0x703CE = 90`). Runs 3 rolling windows (`1200 s`, `1200 s`, `6553.5 s`) counting low-switch durations (`18 s`, `40 s`, `210 s`) with limits `35`, `8`, `1` → `FD52.12` and status byte `0xCA78`.

### 2.8 Misfire-roughness blends (`0a9e84`, `0b5dbc`)

**Both are disabled in SA58300A.** `0a9e84` (`misf_rough_blend_model`, **not** coolant heat input) multiplies `rpm32³ × v_misf_roughness 0xE3A2` (and `0xE3A8`), high-pass filters per cylinder `0xCF62[i]`, takes max of 4, subtracts `0x7AAD0(load, rpm)`, and PT1s into `0xCF60`. `0b5dbc` (`misf_warmup_blend`) maps `0xCF60 → 0xC803 → 0xD1D4` (read by `0d4786`, `0d5f32`, `0d688e`). All SA58300A scalars (`0x7015F..0x70182`, `0x70271`, `0x70371`, `0x705F4`, `0x706F2`, `0x708FC`) and tables (`0x75C76`, `0x75D66`, `0x78978`) are `0`, and `0x7AAD0` is flat `32768`; `0x70371 = 0` (`−48 °C`) immediately latches `FD42.13` off.

## 3. Per-function table

| Addr | Name | Rate / Caller | Role | Conf |
|---|---|---|---|---|
| `0a9af2` | `cool_thst_diag_init` | init (`0dcd76`) | Initializes `FD20.3`, `0xC1B0`, `0xC1AE/AF = 0x40`, `0xC1B1 = 0x80` | high |
| `0a9b12` | `cool_thst_mode_bounds` | `0d544c` slot 7 (`FD76.0`) | sets `FD20.2..6` and target bounds `0xC1AE/AF` | high |
| `0a9d2c` | `cool_temp_rat_start` | `0d997c` (start) | Arms cold-start ECT/ECT2 rationality check (`FD20.7`) | high |
| `0a9d5c` | `cool_temp_rat_check` | `0d544c` slot 7 (`FD76.0`) | Evaluates ECT vs ECT2 after `0x9093C` delay → `0xC1B3` | high |
| `0a9e84` | `misf_rough_blend_model` | `0d5d38` | `rpm³ × 0xE3A2` blend → `0xCF60` (all cals 0) | high |
| `0b5574` | `cool_thst_init` | init (`0dcd76`) | Thermostat target/filter/delay/duty init | high |
| `0b559c` | `cool_thst_ctrl` | `0d544c` slot 7 (`FD76.0`) | Map-controlled thermostat heater PID + gear jump table `0x90E1A` | high |
| `0b5cc4` | `cool_thst_diag` | `0dace2` | P0597 heater driver stage diag within `4.5..97.5%` duty | high |
| `0b5dbc` | `misf_warmup_blend` | `0ce772` (10 ms) | `0xCF60 → 0xC803 → 0xD1D4` (disabled by `70371=0`) | high |
| `0b663c` | `cool_fan_output` | `0b623a` | Steps fan stage `0xC805`, drives relays or PWM `0xF728` | high |
| `0bb220` | `idle_tq_adapt` | `0ce80c` (100 ms) | Updates 6 learned idle torque cells `0xD384..D390` + `0xD38A` | high |
| `0bb506` | `idle_adapt_rpm_scale` | `0ce720` (10 ms) | Scales `0xD384..8A` by `0x91AF0(rpm)` → `0xD392..9A` | high |
| `0bb568` | `idle_adapt_enable` | `0ce80c` (100 ms) | Sets `FD4C.3` enable for `0bb220` | high |
| `0c3c64` | `sens_oil_lvl_monitor` | task `0x6E` (100 ms) | 3-window low oil-level switch monitor → `0xCA78` / `FD52.12` | high |
| `0c3f88` | `sens_oil_lvl_init` | init (`0dfd7c`) | Oil-level warm-up delay `0xCA7C` init | high |
| `0c3fb8` | `sens_oil_lvl_delay_cb` | 1 s timer `0xF67C` | Decrements `0xCA7C` once `0xCB19 ≥ 50 °C` | high |
| `0ce65c` | `sens_amb_temp_task_1s` | `0d5234` (1 s) | Ambient model `0xCB45` & CAN override `0xCB44` | high |
| `0ce8cc` | `sens_ecu_temp_calc` | `0d5234` (1 s) | `0xCED8<<2 → 0x92076 → 0xCB49` (pinned at `0xFF` on this car, unused) | high |
| `0ce92a` | `cat_temp_model_task` | task `0x47` (100 ms) | Exhaust/cat temp (`0xE458/5A`, `1/16 °C`) + O2 dew-point release | high |
| `0ced5a` | `sens_temp_boot_init` | init (`0dcd76`) | Initial ECT/ECT2 reads and fallbacks | high |
| `0cee90` | `sens_iat_task` | init & `0cf418` c4 | IAT read, jump hold, P0110, fallbacks | high |
| `0cef58` | `sens_ect_task` | `0cf418` c0 (500 ms) | ECT/ECT2 reads, P0115/P2182, substitute fallback | high |
| `0cf418` | `sens_temp_tables_task` | task `0x1C` (100 ms) | Mod-5 switch (`500 ms`/case) for sensors, idle, FC exit, fuel/ign/knk | high |
| `0cf76e` | `sens_ect_substitute_model` | `0cf418` c0 (500 ms) | ECT substitute `0xCB56` updated every 10 s | high |
| `0cf966` | `cool_oil_temp_init` | init (`0dcd76`) | Initializes `0xCB19/1A/69/E488` from `0x73873(ECT, IAT)` | high |
| `0cf9a8` | `cool_oil_temp_task_1s` | task `0x6C` (1 s) | Thermal model for `0xCB19` (runs KOEO too) | high |
| `0d0c38` | `tq_loss_cam_calc` | `0d35fe` (10 ms) | cam-phasing loss `0xE4EC` (double-disabled) | high |
| `0d35e8` | `tq_loss_start_temp` | `0d978e` (start) | `0xE64C = 0x92578(0xCB57) − 0x8000` | high |
| `0d35fe` | `tq_loss_calc` | `0ce772` (10 ms) | Assembles `0xE646 = max(0xE656, 0xE64E + 0xE4BC + 0xE4EC)` | high |
| `0d3634` | `tq_loss_model` | `0ce720` (10 ms) | `0xE64E`, fixed-Δp PT1 `0xE648`, floor `0xE656` | high |
| `0d376c` | `tq_loss_start_decay` | `0ce80c` (100 ms) | Ramps `0xE64C` to 0 by `0x92580(0xCB57)` when `FDC2.13` | high |
| `0d379a` | `tq_loss_coolant` | init & `0d544c` slot 7 | `0xE64A = 0x9256C(ECT, oil) − 0x8000` | high |
| `0d4712` | `fuel_tc_thresh_init` | init (`0dcd76`) | `0xE6D4 = 0x71E94(ECT)` | high |

## 4. Calibration items read (key values, v2 diffs, GM variation)

- **Oil model (identical in stock & v2):**
  - `0x71F0E` (heat), `0x71F8E` (amb cool), `0x71FEE` (ECT exchange), `0x73873` (init): **varied in 4 of 6 Z16XER SPS files** (`VA58301A`, `VD58301A`, `VF58301A`, `XA58301A`) and all 8 non-SA files.
  - `0x73142` (oil heat scale): identical across all Z16XER files; differs only in `TD/TH/TM`.
- **Loss torque (identical in stock & v2):**
  - `0x7DF8A` (pump/friction), `0x9256C`/`0x7E08A` (coolant/oil), `0x92578`/`0x7E144` (start): identical across all Z16XER files; differ in `TD/TH/TM/WA`.
  - `0x92580`/`0x7E10A` (start decay), `0x92588`/`0x7DDC2` (floor), `0x92288`/`0x7C800` (all 0), `0x92294`/`0x7E112` (all `32768`): identical across all SPS files.
  - Key scalars: `0x70134 = 2` (PT1 `k/256` for `0xE648`), `0x706B8 = 8442` (fixed Δp), `0x701AF = 255` (`0xE4BC` gain).
- **Changed in custom v2 (`0cf418` case 2):**
  - `0x7CFDC` (`m_idle_target_c741`): stock `[1000,1000,1000,900,850,850]` → v2 `[1200,1200,1180,1080,920,850]`.
  - `0x7D014` (`m_idle_target_base`): stock `[1000,1000,1000,900,800,780]` → v2 `[1200,1200,1180,1080,900,780]`.
  - `0x77073` (`m_fc_exit_rpm32_ac`): warm row lowered to `1280 rpm` flat across gears in v2.
  - `0x770F5` (`m_fc_exit_rpm32`): warm row raised to `1280 rpm` flat across gears in v2.
- **Other notable values (all identical in stock & v2):**
  - `0x70371 = 0`, `0x70271 = 0`, `0x7015F..0x70182 = 0`, `0x7AAD0 = 32768` (`0a9e84`/`0b5dbc` disabled).
  - `0x90930` (`0x75171`), `0x90DAE..0x90DD2` (`0x77C06..36`): thermostat target `90.0..105.0 °C` (gear-specific).
  - `0x704E8/EA/EC = 180/400/2100` (`18/40/210 s`), `0x70736/38/3A = 12000/12000/65535`, `0x70140/41/42 = 35/8/1`, `0x703CE = 90` (`50 °C`).
  - Full list of all 120 previously unnamed items + values is in [26_temps_losses.tsv](../symbols/26_temps_losses.tsv).

## 5. What it means for the owner's complaints and calibration changes

- **Anti-stall floor & cold/warm pull (E6, E8, E9, E19, E21):** `0xE648` directly drives both the anti-stall floor `0xE4D6 = (−0xE648)·k + I` and max torque `0xE4CC`. At cold start (e.g. `0 °C`, `−46 Nm`), the floor at 1.0× idle is ~`+25 Nm` higher than warm (`−21 Nm`), and `0xE648` is only PT1-filtered (`τ ≈ 1.28 s`), so sudden electrical/fan load steps (`0xE4BC`) take ~1.3 s to appear in `0xE648` even though they appear immediately in `0xE646`.
- **KOEO oil-model cooling quirk (T1/T2 context, cold-start friction):** sitting ignition-on cools `0xCB19` toward ambient (`−0.06..−0.10 K/s`), slightly increasing cold friction `0xE64A` (by ~`1.5 Nm` over 10 min from `42 → 23 °C` at `42 °C` ECT) and keeping `0xCB19 < 40 °C` longer after start (which also delays `FD20.3` thermostat map control and `0xCA78` oil-level monitoring at `50 °C`).
- **Fuel-cut exit & idle latency (E16, E1, E4):** `0cf418` case 2 updates `0xCC05/0xCC06` and `0xE18C..0xE196` only every **500 ms**, adding up to 0.5 s jitter after a gear change before the new fuel-cut exit rpm takes effect.
- **Gear-specific code (fact only):** `0b559c` (`0x90E1A` → `0x90DAE/DBA/DC6/DD2`) and `0a9b12` (`0x90930`) are gear-specific for thermostat target temperature (`90..105 °C`), and `0cf418` case 2 reads per-gear fuel-cut exit tables (`0x77073/0x770F5`). No per-gear changes are proposed.
- **Safety / checksums:** `0xE646`/`0xE648` are inside the Level-2 torque model (any edit to `0x7DF8A`/`0x9256C`/`0x92578` shifts `0xCFF2` and `0xE4CC`/`0xE4D4` 1:1 — always recompute checksums via `python3 -m tools.simtec_mappack check --fix`). Thermostat changes affect `P0597` (`0b5cc4`) and cold-start rationality (`0a9d5c`) only if target temperature deviates outside `0xC1AE/0xC1AF` or hits duty limits.

## 6. Open questions & `$23` RAM watch list — Key Question 4

- **Exact `0xE648` at 500–800 rpm closed throttle** (from `notes/11_tq.md`): zero `$23` reads exist in any trace; warm table prediction is `−21.25 Nm` (`−680`) at 800 rpm / `−21.28 Nm` at 608 rpm plus `0xD392`/`0xE4BC`.
- **`1725_v2` KOEO pre-start drift (`−0.5 Nm` vs `−1.45 Nm` simulated):** check whether ignition was already on ~2–3 min before `17:25:37` by logging `0xCB19`/`0xCB1A`/`0xE488`/`0xCB44` from key-on.
- **Actual `0xE45A` peak on LPG** (whether `FD7A.10` cat-hot FC inhibit ever triggers on LPG vs petrol).
- **Exact `0xD180` accel scaling** (`0x708B4/B6 = ±46`) and `0x700D4/D6` A/C pressure scaling (`med` confidence).

**RAM variables to log with `$23` on a drive:**

| Address | Len | Name | Scale | Why |
|---|---:|---|---|---|
| `0xCB19` | 1 B | `v_oil_temp` | `raw − 40 °C` | Actual modelled oil temp (also `0xCB1A` peak, `0xE488` Q8) |
| `0xCB44` | 1 B | `v_amb_temp` | `raw × 0.75 − 48 °C` | Confirms CAN ambient temp feeding `0cf9a8` (`0xCB45` model) |
| `0xE458` | 2 B | `v_exh_temp` | `raw / 16 °C` (u16) | Exhaust temp model |
| `0xE45A` | 2 B | `v_cat_temp` | `raw / 16 °C` (u16) | Cat temp model vs `14080` (`880 °C`) FC inhibit |
| `0xE646` | 2 B | `v_tq_loss` | `raw / 32 Nm` (s16) | Live total loss torque (vs `0x120 b4` floor) |
| `0xE648` | 2 B | `v_tq_loss_f` | `raw / 32 Nm` (s16) | Filtered fixed-Δp loss feeding anti-stall `0xE4D6` & `0xE4CC` |
| `0xE64A` | 2 B | `v_tq_loss_coolant` | `raw / 32 Nm` (s16) | Coolant/oil friction term |
| `0xE64C` | 2 B | `v_tq_loss_start` | `raw / 32 Nm` (s16) | Start friction add-on & decay |
| `0xE64E` | 2 B | `v_tq_loss_raw` | `raw / 32 Nm` (s16) | Pump + coolant + start + idle adapt (excl. `0xE4BC`) |
| `0xE4BC` | 2 B | `v_tq_load_sum` | `raw / 32 Nm` (s16) | Sum of fan + alternator + A/C loads |
| `0xD384` | 14 B | `v_idle_adapt_*` | `raw / 32 Nm` (7× s16) | Learned cells `0xD384..0xD390` (`0xD38A` = filtered A/C) |
| `0xD392` | 10 B | `v_idle_adapt_*_rpm` | `raw / 32 Nm` (5× s16) | Rpm-scaled idle-adapt terms fed into `0d3634` (`0xD39A` = A/C used) |
| `0xD1C0` | 2 B | `v_thst_duty` | `raw / 655.35 %` (u16) | Thermostat heater PWM duty (`0xC7FA` target, `0xC1AE/AF` bounds) |
| `0xCA78` | 1 B | `v_oil_lvl_status` | bitfield | Oil-level monitor counters/flags |
