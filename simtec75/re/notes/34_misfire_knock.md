# 34 — Misfire Detection and Knock Control (Package W9)

Status: **verified against disassembly** (`O758301C` + `SA58300A`, custom v2 `SA58300A_custom_v2.dr`).
Outputs: [29_misfire_knock.tsv](../symbols/29_misfire_knock.tsv) and this note.

## 1. What this package covers

- **Misfire evaluation & fault reporting** (`0c6a36–0c7292`, 14 functions): [0c6a36](../decomp/0c6a36.c) `misf_nvm_default`, [0c6a40](../decomp/0c6a40.c) `misf_engstop_init`, [0c6a56](../decomp/0c6a56.c) `misf_drivecycle_init`, [0c6ae4](../decomp/0c6ae4.c) `misf_flt_clear_cb`, [0c6b3a](../decomp/0c6b3a.c) `misf_eval_cycle`, [0c713a](../decomp/0c713a.c) `misf_crk_adapt_chk`, [0c7154](../decomp/0c7154.c) `misf_crk_adapt_diag`, [0c7184](../decomp/0c7184.c) `misf_tmr7_stub`, [0c7186](../decomp/0c7186.c) `misf_cat_recov_tmr_cb`, [0c71b2](../decomp/0c71b2.c) `misf_peak_update`, [0c71d8](../decomp/0c71d8.c) `misf_peak_reset`, [0c71e2](../decomp/0c71e2.c) `misf_lowload_confirm`, [0c722e](../decomp/0c722e.c) `misf_cat_cut_recov_sm`, [0c7292](../decomp/0c7292.c) `misf_report_cyl_flt`.
- **Misfire roughness, wheel adaptation, inhibits & rough road** (`0cab6c–0cb38c`, 17 functions): [0cab6c](../decomp/0cab6c.c) `misf_adapt_reset`, [0cab8a](../decomp/0cab8a.c) `misf_init`, [0cab9e](../decomp/0cab9e.c) `misf_seg_task`, [0cac2e](../decomp/0cac2e.c) `misf_temp_factor_calc`, [0cac50](../decomp/0cac50.c) `misf_inhibit_timer_10ms`, [0caca2](../decomp/0caca2.c) `misf_adapt_delay_100ms`, [0cacae](../decomp/0cacae.c) `misf_pwrdown_counts_save`, [0cad16](../decomp/0cad16.c) `misf_peak_clear`, [0cad2a](../decomp/0cad2a.c) `misf_muldiv_s16`, [0cad34](../decomp/0cad34.c) `misf_stub_ret0`, [0cad38](../decomp/0cad38.c) `misf_fifo_shift_u16`, [0cad46](../decomp/0cad46.c) `misf_wheel_adapt_enable`, [0cadf4](../decomp/0cadf4.c) `misf_wheel_adapt_update`, [0caebe](../decomp/0caebe.c) `misf_inhibit_check`, [0cb126](../decomp/0cb126.c) `misf_roughness_calc`, [0cb346](../decomp/0cb346.c) `misf_cat_damage_weight`, [0cb38c](../decomp/0cb38c.c) `misf_rough_road_task`.
- **OBD misfire monitor completion hooks** (`0c92e2–0c9322`, 3 functions): [0c92e2](../decomp/0c92e2.c) `obd_misf_cat_mon_done`, [0c9302](../decomp/0c9302.c) `obd_misf_emiss1_mon_done`, [0c9322](../decomp/0c9322.c) `obd_misf_emiss2_mon_done`.
- **Knock control** (`0c1d5a`, `0c1de4`, `0c293a`): [0c1d5a](../decomp/0c1d5a.c) `knk_ctrl_init`, [0c1de4](../decomp/0c1de4.c) `knk_ctrl_task`, [0c293a](../decomp/0c293a.c) `knk_tq_grad_trans_chk`. Referenced alongside: [0a1e7e](../decomp/0a1e7e.c) `knk_isr_cc12_window` (SPI frame `0xCD78`), `0bfce0–0bff20` (knock diagnostics/adaptation enable, already named in `08_0be.tsv`), [0d0ca6](../decomp/0d0ca6.c) `knk_retard_copy_signed`, and [0dc0f0](../decomp/0dc0f0.c) `ign_cyl_angle_final_lo` (interface from [notes/28_spark_path.md](28_spark_path.md)).
- **Level-3 watchdog Q/A note:** `0c7344–0c799c` sits between `0c7292` and `0c7a32`. It is already named and documented in [notes/09_0c4.md](09_0c4.md); nothing was renamed. Its only touchpoint with this package is the shared axis warning (`level3-axis`) on `m_rough_road_thr` (`0x7E49C` / descriptor `0x91FA8`) — do not edit that axis.
- **Open question from [notes/09_0c4.md](09_0c4.md) closed:** `0xE45C` (read by `misf_lowload_confirm` `0c71e2`) is **`v_cat_temp_scaled`** (`4 * v_cat_temp + 0x842`, written by `0ce92a`).

### Firing-order indexing (verified from fault table `0x90E90`)

Both misfire and knock per-cylinder arrays (`0xE3D0`, `0xE3F8`, `0xE3E0`, `0xE3D8`, `0xE0E8`, `0xE0F0`, `0xCA5A..0xCA5D`, `0xD686..0xD69E`, `0xC96A`) are indexed in **firing order `1-3-4-2`**, not physical cylinder order:

| Slot index | Fault id (misfire) | `t_fault_paths` offset | Misfire DTC | Fault id (knock) | Knock DTC | Physical cylinder |
|---:|---:|---:|---|---:|---|---:|
| `0` | `0x26` | `+0` | P0301 | `0x22` | P1326 | **1** |
| `1` | `0x27` | `+2` | P0303 | `0x24` | P1328 | **3** |
| `2` | `0x28` | `+3` | P0304 | `0x25` | P1329 | **4** |
| `3` | `0x29` | `+1` | P0302 | `0x23` | P1327 | **2** |

---

## 2. How it works

### 2.1 Misfire pipeline & roughness calculation (`0xE3A2`)

Every 180° crank segment, [0cab9e](../decomp/0cab9e.c) (`misf_seg_task`) copies `v_seg_cyl_prev` (`0xCADF`) → `v_misf_cyl_idx` (`0xCB0C`), pops the delayed `rpm` (`0xE3E8[slot]` → `0xE39E`) and `air_charge_pred` (`0xE3F0[slot]` → `0xE3A0`), and executes:
`misf_inhibit_check` → `misf_roughness_calc` → `misf_cat_damage_weight` → `misf_eval_cycle` → (on slot 0) `misf_crk_adapt_chk` / `misf_wheel_adapt_enable` / `misf_wheel_adapt_update` / `misf_crk_adapt_diag`.

**Exact roughness formula in [0cb126](../decomp/0cb126.c) (`0cb12c..0cb24c`):**

1. **Crank-wheel correction (`0cb12c..0cb14e`):**
   - `T_raw = v_tooth_period_x120` (`0xF744`), 180° segment period in T5 ticks (`1.333 µs/tick`; `rpm = 22.5e6 / T_raw`, so warm idle 780 rpm ≈ `28846` ticks, 1000 rpm = `22500` ticks).
   - `wheel_corr[slot]` (`0xE3D0[slot]`, s16; slot 0 is fixed `0`, slots 1–3 are adapted relative to slot 0 in [0cadf4](../decomp/0cadf4.c)):
     `T_corr = sat_u16(T_raw + (lib_mul_s16_u16_shr16(-wheel_corr[slot], T_raw) >> 6))`
     `= T_raw - (wheel_corr[slot] * T_raw) / 2^22`.
   - In [0cadf4](../decomp/0cadf4.c), `lib_shl6_sat_s16` (`0a4db0`) and `lib_div_s16_u16_rnd_l` (`0a444a`, which computes `(a << 16) / b`) store `(e / T_0) * 2^22`, clamped to `±(0x70532 << 6) = ±32640` (`±0.778%` relative tooth error). The `2^22` cancels cleanly.
   - Wheel adaptation (`0cad46`) runs only on slot 0 in overrun fuel cut (`0xFDBE.5 == 1`), all 4 cylinders unfuelled (`0xCB05 == 0x0F`), `1888 < rpm < 4000`, `|0xE3A8| < 76`. Each event subtracts `round((510*4) * 655 / 0xBFBA) = 27` from `0xE3CE` (init `510 << 4 = 8160` in `0cab6c`), so `0xFD64.0` (wheel adapted) sets after **303** qualifying fuel-cut cycles.

2. **Segment-period FIFO (`0cb242`, `0cad38`):**
   Before pushing `T_corr = T[n]`, `0xE3AC[8]` holds `[T[n-8], T[n-7], T[n-6], T[n-5], T[n-4], T[n-3], T[n-2], T[n-1]]` at `0xE3AC, AE, B0, B2, B4, B6, B8, BA`.

3. **Three terms combined into `0xE3A2` (`0cb152..0cb23e`):**
   - **Fast step term:** `0xE3A6 = sat_s16((T[n-4] - T[n-3]) << 2)` = `4 * (T[n-4] - T[n-3])` (strongly **negative** when cylinder `n-3` decelerates during combustion).
   - **720° trend / acceleration cancellation:** `0xE3A8 = sat_s16(T[n-6] - T[n-2])` (same cylinder index, one full 720° cycle apart).
   - **Positive-only 4-segment second difference (filtered into `0xE3C4`):**
     `d2 = int32(T[n-8]) - 2*int32(T[n-4]) + int32(T[n])`.
     If `d2 > 0`: `x = ((u16(d2) * (m_d2_gain(rpm) << 3)) >> 8) >> 1`; else `x = 0`.
     Manual gain `0x7317F` = `[64, 19, 6, 0]` at `[992, 2016, 3008, 4000]` rpm (largest at idle!).
     `0xE3C4 = lib_lerp_u16(0xE3C4, x, m_d2_pt1(rpm) << 8)` with `0x73159` = flat `102/256 ≈ 0.398` per segment.
   - **Final roughness value:** **`0xE3A2 = sat_s16(sat_s16(0xE3A6 - 0xE3A8) + 0xE3C4)`**.

4. **Threshold comparison (`0cb250..0cb33a`):**
   - **`0xE3A2` and `0xE3C4` are ALWAYS updated every segment**, even when `0xFD62.15 == 1` (inhibited).
   - When `0xFD62.15 == 0` (enabled):
     - Base threshold from `0x7395C` (manual) / `0x738E4` (auto), **stored as u16 but compared as signed negative s16** (`-3000..-4838` at 700 rpm idle load, `-1125..-2250` at 1000 rpm, `-19` at 6200 rpm).
     - Multiplied by `0xCB01 / 128` (`0x733C1`: `1.60` at `-30 °C`, `1.00` at `≥ 0 °C`).
     - If `0xFD64.0 == 0` (wheel not yet adapted): subtracts `(T_corr * 0xE3CE) >> 16`, making the negative threshold **more negative (less sensitive)** until learned.
     - If `0xCB0A != 0x0F` (not all 4 cylinders injected last cycle): multiplied by `0x732A5 / 256` (`117..255`).
     - Stored in `0xE3A4` (set to `0x8000` when inhibited).
     - **Misfire flagged when `s16(0xE3A2) < s16(0xE3A4)`** (`0cb30a..0cb30e`): sets bit `0xCB0D` in `0xCB00` and increments **`0xE3F8[slot]`**.

### 2.2 Reading misfire / roughness over `$23` (petrol vs LPG idle)

Because `$23` reads are sparse and unsynchronised with 180° crank segments (38.5 ms @ 780 rpm), reading `0xE3A2` alone misses events and aliases across cylinders. There is **no per-cylinder accumulated roughness sum or RMS** in the firmware — only instantaneous `0xE3A2`, PT1-filtered `0xE3C4`, and threshold-crossing counters. Best `$23` targets for an objective warm-idle petrol vs LPG comparison:

| RAM | Type | Role / why read it |
|---|---|---|
| `0xE3F8..0xE3FF` | 4× u16 | **Primary metric:** cumulative drive-cycle misfire counts (firing order `1-3-4-2`), never reset while driving |
| `0xE3E0..0xE3E7` | 4× u16 | NVM-persisted lifetime misfire totals (added from `0xE3F8` at key-off in `0cacae`) |
| `0xE3C4` | u16 | PT1-filtered positive 4-seg 2nd-diff term (`k = 102/256`, strongest at ≤ 1000 rpm) — best filtered idle ripple proxy |
| `0xE3A2` / `0xE3A4` | s16 / s16 | Instantaneous roughness and active threshold (`0x8000` = currently inhibited!) |
| `0xE3C6` / `0xE3C8` | u32 | Total enabled misfire evaluation segments — proves whether warm idle clears min-load `0x71C50` |
| `0xE3D0..0xE3D7`, `0xE3CE` | 4× s16, u16 | Wheel-error corrections (`0xE3D0 = 0`) and remaining learning countdown (`0` = adapted) |
| `0xE0E8..0xE0EF`, `0xE0F0..0xE0F7` | 4× u16 each | Active 200-rev weighted cat sums and 1000-rev emission counts |
| `0xE10A`/`0E10C`/`0E10E`/`0E110` | u16 | Peak 200-rev and 1000-rev counts (drive-cycle and NVM; also exposed via GM PIDs in `0cc570`) |

### 2.3 Misfire inhibits, rough road, and windows

- **Inhibit check (`0caebe`):** sets `0xFD62.15` (disable) unless: `0xFD64.2 == 0` (no load-step `0xE3CA` timer, no rough-road `0xFD64.4`, no spark-angle spread timer `0xCB02`, `runtime >= 5.0 s` `0x706F0=50`), `544 <= rpm <= 6208` (`0x70288=17`, `0x70270=194`), `0xCB03 == 0`, cylinder bit clear in `0xCB05` (no skipped/cut injection in its last 2 events), no crank/cam/MAP/inj/overrun/torque-interv faults, and `v_air_charge_pred >= m_misf_min_load_m(rpm, ECT)` (`0x71C50`: `3208` at `736 rpm / 100 °C`, `4246` at `70 °C`; baro offset `0x71BD8` all zero).
- **Firmware quirk / bug check in `0caebe` (`0caf32..0caf42`):** diffs `0xCB0E[i]` against `0xCB0D[i]` = `0xCB0E[i-1]` (for `i=0`, `0xCB0E` vs `0xCB11`). Because `0xCB0E..0xCB11` stores `0xCD2E..0xCD31` (**final spark-angle complements `~final_i`**, NOT injection angles), `0xCB02` actually inhibits misfire for `12` segments (`0x701C6`) when inter-cylinder spark spread exceeds `69` counts (`25.875 °CA`, `0x701C7`).
- **Transient inhibit timer (`0cac50`, 10 ms):** reloads `0xE3CA` to `50` (500 ms, `0x707D6`) when 4-sample throttle delta `0xC1F5 > 0x738B3(0xC1F6)` (`17..81`), or `50` (500 ms, `0x704FA`) on A/C clutch edge `0xFD9A.0`. Load step `|0xD6E2| > 0x71B50(load)` reloads `30` (300 ms, `0x70602`) in `0caebe`.
- **Rough road (`0cb38c`, 10 ms):** active below `6208 rpm` (`0x7027D`) and `5 < speed < 220 km/h` (`0x70456`/`0x70444`). Filters relative wheel-speed/VSS-period jerk (`0x708B2 = 65280/65536`, nearly unfiltered) against `m_rough_road_thr` (`0x7E49C`: `7209` at ≤ 10 km/h down to `1442` at 120 km/h). Exceeding it sets `0xFD64.4` for `100` × 10 ms = `1.0 s` (`0x70159`).
- **Windows (`0c6b3a`):**
  - `misf_cat_damage_weight` (`0cb346`) reads `0x7308E` (**all `50 = 0x32` everywhere**), so `0xCAFF >= 0x32` passes whenever a misfire bit is set.
  - **1000-rev emission window (2000 segs):** first window uses `0x7065A/C = 3000` (suppressed!); subsequent windows use `0x7065E/60 = 70` (3.5%, per-cyl `0x70662 = 40`) → P0301–P0304 sym 2/3.
  - **200-rev cat-damage window (400 segs):** adds `m_misf_cat_weight` (`0x7702E`: `31` at idle .. `100` high load/rpm) to `0xE0E8[slot]`. Trips when sum `> 3070` (`0x70658`, per-cyl `0x70656 = 140`) → flashing MIL (sym 1) and cuts up to `2` cylinders (`0x70211`) via `0xCA93`. `misf_lowload_confirm` (`0c71e2`) **always returns true** in `SA58300A` (`0x70295 = 0` so `0xE100` never increments, and `0x75088` is all `2`).
  - **Cut recovery (`0c722e` / `0c7186`):** 5-state machine `0xCA94` driven when `0xFD58.14` (`0xCA93 != 0`) is set; requires sustained fuel cut (`0xFDBE.5`, timer `0xF644` reloaded with `0x70748 = 1000` in 100 ms bank + `0xCA92 = 255` in `0c7186`).

### 2.4 Knock control (`0c1d5a`, `0c1de4`, `0c293a`, `0a1e7e`)

- **Windows & knock-chip SPI frame (`0a1e7e`, `0c1de4`):**
  - `knk_isr_cc12_window` toggles P2.12 from `0xCDE3[slot]` to `0xCDE7[slot]` (default `19..26 + 30×slot` = 42 °CA; calibrated maps `0x91D1E..0x91D72` give `1..3` to `6..8` above base `17 + 30×slot`, i.e. **30–36 °CA window**).
  - At window start, sends 5-byte SPI frame `0xCD78..0xCD7C`: `[0x46, 0xCDEB[slot], 0xCDF7[slot], 0xCDF3[slot], 0xCDEF[slot]]`:
    - `0xCD79 = 0xE0` (constant)
    - `0xCD7A` = bandpass word from `0x91D7E..0x91D96` (flat `55`)
    - `0xCD7B = 0xC0 | map_0x74E1D..0x74EDD` (`14..18`, likely gain/attenuator)
    - `0xCD7C = 0x80 | map_0x76064..0x76124` (`0..45`, likely integrator/filter config)
  - Note: in `0c1de4`, `v_seg_cyl_cur == 0..3` writes `0xCDEB..` at `+2, +3, +0, +1` (staged 2 slots ahead).
  - At window end, stores injected ADC result `<< 6` into `0xF95A[0x93550[v_knk_cyl]]`.
- **Enable & low-rpm / low-load exclusion:**
  - `0xFDAE.15` is **cleared** when `v_knk_load_hyst < m_knk_en_load_thr(rpm, ECT)` (`0x77006`: **`28..32`** warm 90–105 °C, **`49..65`** cold `-9.75 °C`) or crank/stop (`0xFDBE.0/.1`). **Warm idle (load typically 12–20 < 28) is excluded from knock control.**
  - When `0xFDAE.15 == 0` (`0c23f8..0c241e`): `0xCA67 = 4`, `dyn_ret = 0x8000`, and `v_knk_retard_cyl` adds **`0x705DE = 32192` (`0x7DC0`)** clamped to `0x8000` — **instantly resets any normal knock retard to `0x80` (0°)** on the first disabled firing.
  - Knock diagnostics (`0bfce0`) require `rpm > 2496` (`0x7028A = 78`) and `load > 10380` (`0x7063C`, hi ≈ 40.5).
- **Noise floor & threshold (`0c2848..0c2926`):**
  - Noise floor `0xD686[slot]` PT1-tracks `0xF95A[slot]` with `0x702A1 = 7/256` normal, `0x702A2 = 36/256` during transient (`0xFDAE.8` rpm grad `0x75098`, `0xFDAE.9` spark-torque grad `0c293a`/`0x751B9`, or `0xCA70` hold `24..12` firings from `0x74C43`). Frozen for up to 2 events on knock (`0xFDAE.10`). Floored at `0x702A4 = 10` (high byte).
  - `thr_cyl = (max(nf_hi, 10) * (((base - 32) * m_noise(nf_hi) * m_ret(ret)) + 32)) >> 5` (per-slot `base` = `0x74C70/B0/F0/D30`, `57..81`; `m_noise` `0x74C68`, `38..18`; `m_ret` `0x74C60`, `41..29`, higher threshold when already retarded). Multiplied by `0x701B1/32 = 1.1875×` during transients; capped at `0x701E1 = 205`.
- **Retard step, spread limit, recovery:**
  - Normal knock (`integ_hi >= thr_cyl`): `m_knk_step_normal` (`0x74E09`: `6..7` = `2.25..2.625 °CA`).
  - Heavy knock (`integ_hi > 2 * thr_cyl`): `m_knk_step_heavy` (`0x74E0C`: `9..11` = `3.375..4.125 °CA`).
  - Max spread around 4-cyl dynamic average `0xCA5F`: `±24` (`±9.0 °CA`, `0x701CB`).
  - No knock: recovers by `m_knk_recover_fast` (`0x7C890`: `[51, 26, 13, 10, 9, 7] / 256` counts/firing at `512..6016 rpm`).
  - Max total retard: `m_knk_max_retard` (`0x7E51E` / `0x91DAE`: flat `224` = `-32` = **`-12.0 °CA`**).
- **60-cell adaptation (`0xC96A..0xCA59`) & global adaptation (`0xCA75`):**
  - 4 firing-order slots × 60 cells (`10 rpm` `0x70CEF` = `800..5792 rpm` × `6 load` `0x70CE8` = `37, 46, 55, 64, 73, 83`). Neutral = `0x80`; decays `+3` (`0x701BF`) toward `0x80` on each NVM save.
  - Adaptation enabled (`0xFDAE.13`) only when `0x702CE=1`, `0xFDAE.15=1`, **not idle (`0xFDBE.2 == 0`)**, not transient (`0xFDAE.8/.9`), **`0xFDC4.0 == 0` (cold-start cat mode, not clutch — see `17_emissions_audit.md`)**, no limp/faults, 3 s post-start (`0x70310 = 30`), and `load >= m_knk_adapt_load_min` (`0x7506D`: **`34..37`** < 4500 rpm, **`50`** ≥ 4500 rpm).
  - Advance recovery (`dyn_ret_hi > 0x701C2 = 127`): adds `m_knk_cell_adapt` (`0x7C884`: `[34, 34, 4, 3, 2, 2] / 256` counts/firing).
  - Retard learning (when `event_mask` set and `dyn_ret < (0x80 + 0x709E3 - step_norm) * 256`, `0x709E3=3`): subtracts `recover_fast * gain` (`0x701BD = 255/256 ≈ 1.0×`, or `(0x701BE = 255) << 2 / 256 ≈ 3.98×` once deeper than `0x701C1 = 1` count below trigger). Clamped by `m_knk_adapt_clamp_rpm` (`0x74DF7`: `[117, 112, 107, 96, 96, 96]` = `-4.125°` @ 1216 rpm to **`-12.0°` @ ≥ 3008 rpm**).
  - Cell-switch slew rate: `0x701C0 = 32` (`32 × 64 / 256 = 8` counts = `3.0 °CA/firing`).
  - Cross-cylinder copy (`0x701CF=1`, dst `0x701D0=0`, `0x701D1=3`) is **disabled** (`0x701CD = 255`, `0x701CE = 255`).
  - Global octane adaptation (`0xCA75`, thresholds `0x701C4/C5 = 117/123`, min `0x701C3 = 114`, timers `0x7055C/E = 2000`) is **disabled** (`0x75063` all `255`).
- **Interface to spark path (coordinating with [notes/28_spark_path.md](28_spark_path.md)):**
  - `0d0ca6` (`knk_retard_copy_signed`) copies `0xCB7A..0xCB7E = [0xCA60, 0xCA5A..0xCA5D] - 0x80`.
  - `0dc0f0` (`ign_cyl_angle_final_lo`) adds `0xCB7B..0xCB7E` to base angle `0xC906` before clamping to `[0xC1B9, max(0xC927, 0xC1B9)]` (when static trims `0x7009C..0x700A0` are 0).
  - `0dc484` reads `0xCB7A` for base spark efficiency `0xE766` and filtered `0xCC22` (`0x7012C = 255`).
  - `0bac5c` calls `0c293a` (`knk_tq_grad_trans_chk`) setting `0xFDAE.9` when `0xD370 >> 8 > m_knk_tq_grad_thr(rpm)` (`2..3`).
  - In `0ce860` (segment task `0x8C`), `knk_ctrl_task` (`0c1de4`) runs immediately before `ign_trans_retard` (`0bab48`).

### 2.5 Interactions with fuel cut return, idle, and torque reserve

- **Fuel cut return:** `misf_inhibit_check` keeps `0xCB05` set for 2 events after any skipped/cut injection (`v_inj_evt_flags`), preventing false misfires on fuel-cut return. During fuel cut, knock load is below `0x77006`, so `0x705DE` resets knock retard to `0°`; on return under load, `0xCA67 = 4` skips 4 firings before knock detection resumes.
- **Idle:** knock control (`load < 28`) and knock adaptation (`0xFDBE.2 == 1`) are both disabled at warm idle. Misfire detection depends on `0xD6DE` vs `0x71C50`, but `0xE3A2` and `0xE3C4` always run. Note cold-start cat mode (`0xFDC4.0 == 1`) modifies knock max retard via `0xE504` and blocks knock adaptation.
- **Torque reserve:** `0xCB7A` lowers `0xE766` (base spark efficiency), reducing torque-cap intervention in `0bac98`. `0bae42`/`0bae8a` feed `0xD380` into `0ab596` (`tq_air_req_reserve`), though `0x767E4` is flat `255` (inert). Positive torque-request ramps (`0xD370 >> 8 > 2..3`) trigger `0xFDAE.9`, raising the knock threshold `×1.1875` during tip-ins.

---

## 3. Per-function table

See [29_misfire_knock.tsv](../symbols/29_misfire_knock.tsv) for all 37 functions covered (`0c6a36–0c7292`, `0cab6c–0cb38c`, `0c92e2–0c9322`, `0c1d5a`, `0c1de4`, `0c293a`) — all `high` confidence.

---

## 4. Calibration items read (stock = custom v2 everywhere)

Byte-for-byte comparison of `SA58300A.dr` vs `SA58300A_custom_v2.dr` confirms **no misfire or knock calibration items were changed in v2**.

- **Misfire (57 items, all named in `29_misfire_knock.tsv`):** `0x7065E/0x70660` (`c_misf_emiss_thresh_a/m` = `70`) differ across Z16XER variants; `0x7029A`, `0x7048A`, `0x70658`, `0x71B50..0x71C50`, `0x732A5`, `0x738E4`, `0x7395C`, `0x7702E` differ only in Z18XER (`WA`, comparison only); `0x7E49C` (`m_rough_road_thr`) shares a **Level-3 watchdog axis** (`DO NOT EDIT`). Note: the map pack shows `0x71C50` with a 6×4 baro axis, but `0caebe` (`0cb058..0cb0d0`) reads it as a **6×6 `(rpm, ECT)`** map matching `0x71C08`.
- **Knock (72 items; 31 previously unnamed now in `29_misfire_knock.tsv`):** `0x701BD/BE` (`255/255`), `0x701C0` (`32`), `0x701C1` (`1`, fast-adapt delta), `0x701C2` (`127`), `0x701C4/C5` (`117/123`), `0x701CD/CE` (`255/255`, xcyl copy off), `0x701CF/D0/D1` (`1/0/3`), `0x701FF/0x70267` (`4/3` hyst), `0x702A4` (`10`), `0x7055C/E` (`2000/2000`), `0x705DE` (`32192`, instant reset when disabled), `0x709E3` (`3`), `0x74C60` (`41..29`), `0x74C68` (`38..18`), `0x74C70/B0/F0/D30` (`57..81`), `0x74E1D/5D/9D/DD` (`14..18`), `0x76064/A4/E4/124` (`0..45`). Many differ only in `WA` (Z18XER).

---

## 5. What it means for the owner's complaints and calibration changes

- **Rough idle at 17:41:10 (`traces/drives/2026-12-19_1725_v2`, LPG on 17:39:02–18:05:48):** no `$23` misfire or knock data was captured in that drive. Knock control is **off at warm idle** (`load < 28`), so knock retard cannot cause rough idle. Misfire counting may or may not run at idle depending on `0xD6DE` vs `0x71C50` (`3208..4246`), but `0xE3A2` and `0xE3C4` always run.
- **Safety / Level-2 / Level-3:** do **not** edit `0x7E49C` (`m_rough_road_thr`) axis (Level-3 watchdog Q/A axis). No gear-specific maps exist inside misfire or knock control. Any calibration change requires `python3 -m tools.simtec_mappack check <bin> --fix`.

---

## 6. Open questions

1. **Is misfire detection enabled at warm idle, and does LPG actually increase `0xE3F8` or `0xE3C4` compared to petrol?** Settle with a paired warm-idle `$23` log on LPG vs petrol polling `0xE3A2`, `0xE3A4`, `0xE3C4`, `0xE3C6`, `0xE3F8..FF`, `0xE3D0..D7`, `0xE3CE`, `0xD6DE`, `0xCA5A..5D`, `0xCB7A`.
2. **Exact bit meanings of knock-chip SPI bytes `0xCD7B` (`0xC0 | 14..18`) and `0xCD7C` (`0x80 | 0..45`):** requires the knock IC datasheet (e.g. Bosch CC195/TPIC8101-class part identification on the spare Simtec 75 PCB).
3. **Exact tick rate of `0xF644` (`0x70748 = 1000`):** confirm whether `0xF644` decrements every 100 ms (100 s) or faster in the timer driver managing slot 16 (`0x92E84`).
