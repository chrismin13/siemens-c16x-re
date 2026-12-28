# 30 — Variable Valve Timing (VVT / Dual Cam Phasers) — Package W4

Status: complete static reverse-engineering of **108 functions** and **222 calibration items** (60 previously named,
**162 newly named** in [`symbols/25_vvt.tsv`](../symbols/25_vvt.tsv), plus 10 `prog` descriptor blocks and 10 `ram`
entries). Confidence breakdown across all 350 TSV rows: **305 `high`, 45 `med`, 0 `low`** (all 75 previously `low`
rows were resolved line-by-line from disassembly).

Units and sign conventions (all verified from disassembly):
- **Cam angle**: `0.375 °CA / LSB` (`16` counts per 6° crank tooth).
  - **Intake** (`0xD40C` / param `0xD504`): park `c_cam_in_park` (`0x70104`) = **216**; max stroke `0x700E6` = **160** (**60.0 °CA**). **Smaller value = more advance.**
  - **Exhaust** (`0xD540` / param `0xD638`): park `c_cam_ex_park` (`0x70103`) = **171**; max stroke `0x700E5` = **120** (**45.0 °CA**). **Smaller value = more retard** (decoded inverted as `255 − raw` in `0bf938`).
- **Modelled oil temperature** (`0xCB19`): `°C = raw − 40`.
- **Coolant temperature** (`0xCB55`, start `0xCB57`): `°C = 0.75 × raw − 48`.
- **RPM**: `v_rpm` (`0xE15A`) = `1 rpm / LSB`; `v_rpm32` (`0xCADA`) = `32 rpm / LSB`.
- **Load (`v_cam_load`, `0xD402`)**: snapshot of `v_air_charge_sp` taken by `cam_load_fault_snap` (`0bf856`) in task `0x7B`.

---

## 1. What this package covers

- `0aa30a–0aa98c`: hold adaptation (`0aa30a/346/368`), drift measurement (`0aa456/464`), adaptation record management (`0aa728/738/7be`), rpm×oil maps (`0aa748`), default/alt-runner target calculation (`0aa932/950/96e/98c`, 8 previously unnamed maps).
- `0ab43a`: solenoid temperature map init (`cam_sol_temp_init`).
- `0b3198–0b336c`: crank-relative cam edge monitors P0340 (`0b3198`), P0365 (`0b32d2`), sync-lost check (`0b328e`), fault summary (`0b336c`).
- `0bc1b2–0be5d2`: init/start/stop (`0bc1b2/1e8/226`), enable state machine (`0bc236`), adaptation (`0bc4b0`), struct init/select/capture (`0bca82–0bd45a`), position controller (`0bd52a` with 22 previously unnamed items behind parameter blocks `0x91BCE`/`0x91BFC`), park target (`0be5d2`).
- `0be610–0bfcda`: cold-oil solenoid flush (`0be610/618`), solenoid stage diagnostics P0010/P0013 (`0be6ee–0be926`), park/tracking/slow-response/active-test diagnostics P0011/P0014 (`0be954–0bf6e0`, including 5 gap DTC-clear callbacks `0bf2e2–0bf32c`), angular velocity (`0bf702`), load snapshot (`0bf856`), CC13/CC14 edge decode & DPID angle tasks (`0bf876–0bf9ba`), valve overlap (`0bfa04`), edge jitter (`0bfa34`), flush enable (`0bfbde`), cam event dispatchers & enable (`0bfc0e/c74/cda`).
- `0c0000–0c1cdc`: 250 Hz solenoid PWM init/output/idle-hold/tables (`0c0000–0c0924`), VVT coordinators & tasks `0x77`–`0x7D` (`0c0a00–0c0db4`), cat-heat offsets (`0c0e54`), target offsets & slew rates (`0c0ec2`), target pipeline & PT1 (`0c15e0`), cold/warm blend (`0c1cdc`).

No calibration items read by W4 overlap the Level-2 ROM-test regions (`0x73A00–0x73ADE`, `0x7E5EE–0x7E9BC`).

---

## 2. How it works

### 2.1 Execution rates and event architecture

From [`notes/02_sys.md`](02_sys.md) and the task coordinators:
- **CC13 intake cam ISR (`0x9C612`)** → event 6 → [`0bfc0e`](../decomp/0bfc0e.c) decodes edge ([`0bf876`](../decomp/0bf876.c)) and enqueues tasks `0x7C` ([`0c0d56`](../decomp/0c0d56.c) intake control) and `0x7E` ([`0bf8f4`](../decomp/0bf8f4.c) intake DPID).
- **CC14 exhaust cam ISR (`0x9CA8E`)** → event 5 → [`0bfc74`](../decomp/0bfc74.c) decodes edge ([`0bf938`](../decomp/0bf938.c)) and enqueues tasks `0x7D` ([`0c0db4`](../decomp/0c0db4.c) exhaust control) and `0x7F` ([`0bf9ba`](../decomp/0bf9ba.c) exhaust DPID).
- **Task `0x7B`** ([`0c0c40`](../decomp/0c0c40.c)): runs on **segment queue Q2, segments 1 and 3 = once per crankshaft revolution (360° CA = `60/rpm` s)**. Divider map `0x91CC6` (`0x7514F`) is `1` up to `4512 rpm` and `4` at `5792 rpm`. Runs load snapshot, `cam_ctrl_state`, `cam_fullload_mode_chk`, default/alt targets (`0aa932/98c`), `cam_target_offsets_rates` (`0c0ec2`), `cam_target_schedule` (`0c15e0`), `cam_rpm_oil_maps` (`0aa748`), `cam_diag_enable_cond` (`0bf472`), `cam_ctrl_track_diag` (`0beaf2`), and acts as fallback queue for `0x7C`/`0x7D` if cam sensor fault `0xFD50.8` is set.
- **Task `0x77` (10 ms)**: [`0c0ba2`](../decomp/0c0ba2.c) increments `0xD67A` and calls `cam_pwm_idle_hold` (`0c070e`) for both banks.
- **Task `0x78` (100 ms)**: [`0c0bdc`](../decomp/0c0bdc.c) merges faults, clears transient scratch, runs `cam_flush_enable` (`0bfbde`, task `0x79`), `cam_park_pos_diag` (`0be9fa`), `cam_pwm_tables_upd` (`0c0924`).
- **Task `0x7A` (1 s)**: [`0c0b90`](../decomp/0c0b90.c) updates cold/warm blend (`0c1cdc`), park target (`0be5d2`), diag temp limits (`0bf636`).
- **Task `0x81` (10 ms)** → `0c0c3a` → `cam_flush_wave_step` (`0be618`).

### 2.2 Explicit proof: `0xD534` is intake cam, `0xD668` is exhaust cam (settles W3 VE axes)

The two phaser structs and their paired parameter blocks are statically bound at the entry of each control task:
- **Intake** ([`0c0d56`](../decomp/0c0d56.c)):
  - `0c0d5c`: `mov r12,#0xd504` / `mov 0xd674,r12` (`v_cam_param_ptr = 0xD504`)
  - `0c0d64`: `mov r13,#0xd40c` / `mov 0xd676,r13` (`v_cam_struct_ptr = 0xD40C`)
  - Calls `cam_ctrl_mode(0x9bb4)` (`0bcb90`), `cam_pos_ctrl(0x9bce)` (`0bd52a`), `cam_adapt(0x9b74)` (`0bc4b0`), `cam_pwm_output(0x9c8e)` (`0c02a2`). All four blocks carry intake park `0x70104` (**216**).
- **Exhaust** ([`0c0db4`](../decomp/0c0db4.c)):
  - `0c0dba`: `mov r12,#0xd638` / `mov 0xd674,r12` (`v_cam_param_ptr = 0xD638`)
  - `0c0dc2`: `mov r13,#0xd540` / `mov 0xd676,r13` (`v_cam_struct_ptr = 0xD540`)
  - Calls `cam_ctrl_mode(0x9bbc)` (`0bcb90`), `cam_pos_ctrl(0x9bfc)` (`0bd52a`), `cam_adapt(0x9b7c)` (`0bc4b0`), `cam_pwm_output(0x9c98)` (`0c02a2`). All four blocks carry exhaust park `0x70103` (**171**).

Inside [`cam_ctrl_mode` (`0bcb90`)](../decomp/0bcb90.c), `r8 = v_cam_struct_ptr` and `r9 = v_cam_param_ptr` (`0bcb9a–0bcb9e`). Three identical write sites copy `[r8+#0x12]` (the adapted/clamped measured cam angle: `0xD41E` for intake, `0xD552` for exhaust) directly into `[r9+#0x30]`:
- `0bcfce`: `movb [r9+#0x30], RL1`
- `0bd164`: `movb [r9+#0x30], RL6`
- `0bd396`: `movb [r9+#0x30], RL1`

And [`cam_struct_init_a` (`0bca82`)](../decomp/0bca82.c) seeds `[r13+#0x30]` to the bank's park constant at `0bcb0a` (`0x70104 = 216` for intake, `0x70103 = 171` for exhaust). By arithmetic:
- **`0xD504 + 0x30 = 0xD534` (`0xD40C + 0x128`) = intake cam actual angle** (copy of `0xD41E`).
- **`0xD638 + 0x30 = 0xD668` (`0xD540 + 0x128`) = exhaust cam actual angle** (copy of `0xD552`).

Cross-check with the VE model ([`0c5e78`](../decomp/0c5e78.c), `air_ve_vvt_vis_interp`):
- `0c5e7e–0c5ee4` compares `0xD668` against exhaust bin breakpoints `0x70105..0x70109` (`171, 144, 107, 80, 53` — exhaust park is 171).
- `0c5f3a` passes `0xD534` to intake axis `0x70DE4` (`64..213` — intake park is 216).

The VE model therefore reads **measured/adapted actual cam positions**, not targets. Because `0xD534`/`0xD668` update on every cam-edge task (`0x7C`/`0x7D`), the VE model does **not** wait on an extra timer — it lags only by the physical cam phaser motion plus the target slew/PT1 lag.

### 2.3 Target pipeline (`0c0ec2`, `0aa98c`, `0c15e0`, `0c1cdc`)

1. **Full-load & mode select** ([`0c15b6`](../decomp/0c15b6.c)): sets `0xFD50.12` when `v_pedal_pos` (`0xCB35`) exceeds `0x91D02` (`0x7513F`, flat **243 = 95.3% pedal** across all RPM). `v_cam_mode_sel` (`0xC969`) is read from `0x91D0A` (`0x74C30`, flat **0**).
2. **Runner-flap alternate target maps** ([`0aa98c`](../decomp/0aa98c.c)): when `0xFD7C.3 = 1` (intake flap A switched on by `air_runner_switch` `0d6a18`, map `0x92A646` / `0x751C7` ≥ 90% demand below 4576 rpm), `cam_target_calc` computes `0xD538` (intake) and `0xD66C` (exhaust) from the 8 alternate maps `0x7586D/754E5/7579D/75415` and `0x757AD/75425/7578D/75405`, blended with `0xD50F`/`0xD643`. `0c15e0` consumes `0xD538`/`0xD66C` at `0c1738–0c1756` whenever `0xFD7C.3 = 1` and not in idle.
3. **Offsets, cold lock & slew limits** ([`0c0ec2`](../decomp/0c0ec2.c)):
   - Cold lock: when `v_ect <= c_cam_cool_min` (`0x70360 = 77` = **9.8 °C**) OR `v_oil_temp <= c_cam_oil_min` (`0x703BF = 30` = **−10 °C**), map lookups are disabled and targets lock to `c_cam_in_cold_tgt` (`0x70110 = 117` = 37.1° adv) / `c_cam_ex_cold_tgt` (`0x7010F = 144` = 10.1° ret).
   - Overrun ramp: disabled in SA58300A (`0x7035F = 254` = 142.5 °C, `0x703C9 = 0` = −40 °C, `0x703CF = 183` = 143 °C).
   - Cat-heat offsets (`0c0e54`): `0x78640–0x78670` are all `160` (`160 − 160 = 0`), and `m_cam_catheat_scale` (`0x91CDE`) is all `0`.
   - Air-charge gradient (`0xD67E`): `lib_muldiv(0x7A2, v_cam_load − D682, v_cam_seg_dt)` (since `0x704A6 = 0`).
   - Slew-rate scaling (`0c13c0–0c14ba`):
     - `v_cam_seg_dt` (`0xD67C`, [`0c0c40 @ 0c0c58`](../decomp/0c0c40.c)) = `0x00394044 × c968 / v_rpm` (`3,751,940 / rpm` for `c968 = 1`).
     - Dividing by `0x3D11` (`15,633`) gives **`3,751,940 / 15,633 = 240.001 = 4 × 60`**, so `v_cam_seg_dt / 15633 = 4 × (60 / rpm) = 4 × dt_rev_s`.
     - Thus **1 LSB of `m_cam_*_slew_rate` (`0x74BD0`/`0x74B70`) = `4 counts/s` = `1.50 °CA/s`** (multiplied by `ect_fac × oil_fac / 65536`; warm = `255×255/65536 = 0.9922`).
     - Ratio factors `0x70189 = 8` (intake, `0c13e6`) and `0x70188 = 8` (exhaust, `0c14a4`, **not** `0x70187._1_1_` as the C decompiler shows) divide by `2048` after `<< 8`, so advance and retard slew limits are equal (`0x70522 = 0x70524 = 0`).
4. **Target schedule, clamping, PT1 & park snap** ([`0c15e0`](../decomp/0c15e0.c)):
   - Selects idle maps (`v_eng_flags.2`), `0xD538`/`0xD66C` (`0xFD7C.3`), full-load 1D (`0xFD50.12`), or part-load 2D (`0x756CD/75345`, `0x7560D/75285`).
   - Blends cold and warm maps using `0xD50E/0F`, `0xD642/43` (`0c1cdc`): **+32 (100% cold)** up to 50 °C, **+16 (50/50)** at 70 °C, **0 (100% warm)** at ≥ 80 °C.
   - Applies global offsets `0x708F0`/`0x708EE` (both `0`), slew limiter (`0xD52A/C`, `0xD65E/60`), stroke clamp (`[park − max_stroke, park]`), then **nonlinear error-dependent PT1 filter** (`0x7593F`/`0x75939` over error axis `0x70F02 = [0, 5, 7, 13, 17, 27]` → coeffs `[1, 1, 3, 57, 102, 255] / 256`).
   - Applies **park snap** (`0x70115`/`0x70114` = **8 counts = 3.0 °CA**): if `v_cam_*_tgt >= park − 8`, snaps to `park`.
   - Writes target-change latch `0xD510`/`0xD644` with hysteresis `0x70111 = 5` counts.

### 2.4 Position controller (`0bd52a`) & resolved parameter blocks (`0x91BCE`, `0x91BFC`)

The 46-byte parameter blocks passed to [`cam_pos_ctrl` (`0bd52a`)](../decomp/0bd52a.c) map cleanly onto both banks:

| Offset | Role | Intake (`0x91BCE`) | Exhaust (`0x91BFC`) | Shape / Axes |
|---|---|---|---|---|
| `+0x00` | Park position scalar | `0x70104` (216) | `0x70103` (171) | `u8` |
| `+0x02` | Park snap scalar | `0x70115` (8) | `0x70114` (8) | `u8` |
| `+0x04` | Diag park tolerance | `0x70113` (12) | `0x70112` (19) | `u8` |
| `+0x06` | Neg-err upper duty/step map | `0x7734A` (0..132) | `0x7731A` (0..192) | `8×6 u8`, `err(741DC) × rpm32(741E5)` |
| `+0x0A` | Neg-err base duty/step map | `0x773AA` (0..66) | `0x7737A` (0..96) | `8×6 u8`, `err(741DC) × rpm32(741E5)` |
| `+0x0E` | Pos-err upper duty/step map | `0x7728A` (0..166) | `0x7725A` (0..116) | `8×6 u8`, `err(741DC) × rpm32(741E5)` |
| `+0x12` | Pos-err base duty/step map | `0x772EA` (0..83) | `0x772BA` (0..58) | `8×6 u8`, `err(741DC) × rpm32(741E5)` |
| `+0x16` | Oil-temp gain factor (`128` = 0) | `0x75C70` (152..128) | `0x75C6A` (152..128) | `1×6 u8`, `oil(741C2)` |
| `+0x1A` | Park offset vs oil temp | `0x777A2` (all 0) | `0x7779A` (all 0) | `1×8 u8`, `oil(741C9)` |
| `+0x1E` | Hydraulic time-const / inv-slew A (`[r8+#0x56]`) | `0x7D480` (903..56) | `0x7D400` (1600..51) | **`8×8 u16`** (`rpm32(741B0) × oil(741B9)`) |
| `+0x22` | Hydraulic time-const / inv-slew B (`[r8+#0x56]`) | `0x7D380` (1024..60) | `0x7D300` (810..50) | **`8×8 u16`** (`rpm32(741B0) × oil(741B9)`) |
| `+0x26` | Min hold count threshold (`sVar8+0x5C`) | `0x77BCA` (all 1) | `0x77BAA` (all 1) | `4×8 u8`, `rpm32(74188) × oil(741C9)` |
| `+0x2A` | Park-seat duty offset (before `×0x75`) | `0x7724A` (all 0) | `0x7723A` (32..16) | `4×4 u8`, `sol_temp(741D2) × ubatt(741D7)` |

**Airtight proof of `0x7D300 / 0x7D380 / 0x7D400 / 0x7D480` (`8×8 u16`) and Smith predictor (`0bd52a`):**
- At `0bdb2e–0bdb86`, `0bd52a` sets axis A = `0x741B0` (8 `rpm32` points `[23..156]`) and axis B = `0x741B9` (8 `oil_temp` points `[10..170]`), then calls **`0x0a3296` (`lib_split2d_u16`)** (which shifts indices `<< 1` and performs 16-bit `mov r4,[r12]` / `mov r2,[r12+#0x2]` reads: `8 × 8 × 2 = 128 B` per map).
- The interpolated `u16` `[r8+#0x56]` serves **both** feedforward and the Smith-predictor reference model:
  1. **Feedforward (`0bdb8a–0bdb9a`):** `[r8+#0x40] = lib_muldiv_s16_u16_u16_trunc_sat([r8+#0x3A] << 6, [r8+#0x56], 0x1000)` (`0a4a12`, where `[r8+#0x3A]` is the clamped target step `±160`), added to the controller output at `0be0ce`. Larger values at cold oil (`903..1600` vs `50..60` hot) command stronger feedforward duty against viscous oil.
  2. **Reference-model slew step (`0bdc60–0bdc9a`):** `dt = ([r8+#4] − [r8+#0x26]) >> 2` (21.333 µs T1 ticks) is divided by `0x75` (`117` → 2.496 ms/LSB) via **`0x0a4528` (`lib_div_u32_u16_rnd_sat`)**, then **`0x0a4504` (`lib_div_shl16_rnd_sat`)** computes `[r8+#0x64] = round(dt_scaled × 65536 / [r8+#0x56])`, stepping the Q8.8 reference model `[r8+#0x62]` (~213 °CA/s at hot oil `[+0x56] ≈ 180` down to ~24 °CA/s at cold oil `[+0x56] = 1600`).
- **Dead-time ring (`0bdbac–0bdc5e`):** `cam_rpm_oil_maps` (`0aa748`) fills `0xD516/D517` (in: `0x7599A/75A1A`) and `0xD64A/D64B` (ex: `0x7595A/759DA`) with `8×8 u8` (`rpm32 741EC × oil 741C9`) **hydraulic dead-time in 10 ms/LSB** (`60 = 600 ms` cold/low-rpm → `1 = 10 ms` warm/high-rpm). `0bd52a` caps it at `50` (`0x32`), divides by elapsed time in 10 ms units (`0x753 = 1875` T1 ticks = `10.000 ms`, `0bdc00–0bdc14`), and indexes the 12-slot history ring `[r8+#0x70..0x7B]`.

The remaining parameter blocks and internal controller/adaptation constants resolved from disassembly:
- **`cam_adapt` (`0bc4b0`)**: blocks `0x91B74` (in: `70104, 70115, 76DE9`) / `0x91B7C` (ex: `70103, 70114, 76DE4`), where `76DE9/76DE4` = `[15, 7, 3, 7, 15]` vs `err+160` (`746C4` = `−13..+13`) set the sample-count threshold for hold-duty steps. Resets on `|tgt_step| > 700FA` (`2`) or signed error-time integral `|[+0x9C]| >= 70520` (`533 counts·10 ms = 2.00 °CA·s`, accumulated at `0bc692`); dwell window `[+0x90] = 91B84 × 75B42/75B3E` (`30%..100%` vs `|err|`); starts PT1 error filter after `7018E` (`205/256 = 80.1%`) of dwell; steps convergence stage through `7051A = [1365, 427, 171]` (Q7 counts = `4.0 / 1.25 / 0.50 °CA`).
- **`cam_drift_meas` (`0aa464`) & `cam_hold_adapt_learn` (`0aa368`)**: after ≥ `9098C` (`75951 = [6,12,16,22]`) edges in phase `+0x36==3`, maps drift speed via `90984` (`78322 = [0,164,328,655,983,1311]` = `0..2.00%` Q16 duty) → `+0xB2`; `0aa368` adds it to the solenoid-temp-binned hold duty clamped to `[705E6, 705E4] = [22938, 42598]` (**35.0%..65.0%** duty).
- **`cam_ctrl_mode` (`0bcb90`)**: blocks `0x91BB4` (in: `70104, 7010D, 75933`) / `0x91BBC` (ex: `70103, 7010C, 7592D`), where `75933/7592D` are the `1×6 u8` measured-angle PT1 coeffs (flat `255/256` ≈ bypass over `741A2`). Park end-stop learning requires `ECT > 70373 (15.0 °C)`, `oil > 703C6 (15 °C)`, `rpm < 7024B (8000 rpm)`, settles over `91BAC` (`7594B = [8..50]` edges) with PT1 weight `70131` (`102/256`), fine-offset gain `70129` (`97/256`), and offset clamp `±700F8` (`±32 = ±12.0 °CA`, also used by `0be9fa @ 0bea8a`; active-mode operating-range margin is `700F6 = 21 = 7.875 °CA`). Thermal re-adaptation arms when `|v_ect − 0xC942| >= 7035E` (`1 = 0.75 °C`), loads `0xF668 = 70332` (`30 = 3.0 s`, callback `0bd410`), and aborts if `|raw − prev2|/2 >= 7010E` (`5` ⇒ `10` counts). Slow drift tracking runs when `|prev − curr|/2 <= 700F2` (`2` ⇒ `4` counts) with gain `70128` (`13/256`).
- **`cam_ctrl_track_diag` (`0beaf2`)**: blocks `0x91C4A` (in: `70104, 700E6, 70119, 706EA, 70115, 74B48`) / `0x91C58` (ex: `70103, 700E5, 70118, 706E8, 70114, 74B24`). Both `74B48`/`74B24` are **`6×6 u8`** (`oil 741F5 × cam_tgt 74203/741FC`, flat `27 = 10.125 °CA`). Error-time integral (`|err| × v_seg_dt_4us / 1024`) compares against **`0x7815C` (intake)** and **`0x78150` (exhaust)** = `[19531, 9766, 6510, 6510, 6510, 13021]` = **`[30, 15, 10, 10, 10, 20] °CA·s`** over oil `741F5` (`[-20,-10,0,15,115,130] °C`). Fail-debounce reloads: `7013B = 10` (in P0011 sym 6), `7013A = 25` (ex P0014 sym 6), `7013D = 10` (ex P0014 sym 7); exhaust hysteresis latch `[+0xDC]` uses `700E7 = 131` (set) / `700E8 = 117` (clear); intake pass-swing scale `70174 = 128` (`<<2 / 256 = 2.0×` band).
- **`cam_pwm_output` (`0c02a2`)**: blocks `0x91C8E` (in: `70104, 70115, 701E0=0, 701DC=230, 709E8=0`) / `0x91C98` (ex: `70103, 70114, 701DF=230, 701DB=0, 709E7=0`), driving **`PW2` (intake)** and **`PW0` (exhaust)** at **250 Hz** (`0x7C83C`, alt `0x7C844 = 300 Hz`). Dither completion count `[r8+#0xC7]` (`0c041c–0c0430`, checked at `0c04e0`) = `m_cam_dither_per × (7017F << 4) / 256 + 7015C` = **`2.0 × per + 10`** passes.

### 2.5 Cold-oil flush & cold-start conditions

- **Cold-oil solenoid flush** ([`0bfbde`](../decomp/0bfbde.c), [`0be618`](../decomp/0be618.c)): enabled (`0xFD50.10`) when `v_oil_temp < 0x703C3` (**30 = −10 °C**), `v_rpm32 < 0x70249` (**16 = 512 rpm**), and `0x70412` (**98**) `<= v_ubatt < 0x7040B` (**157**). After `0x702F8 = 10` ticks (100 ms), drives waveform `0x91C2A` (`[230, 230, 230, 0, 0, 0]`, half-period `0x7014B = 4` ticks = 40 ms) for up to `0x7013F = 65` cycles.
- **Closed-loop enable** (`0bc1e8`, `0bc236`): after post-start delay `0xF666 = 75A5A(ECT, oil)` (**1.0..5.0 s** in 100 ms ticks, callback `0bc46e` sets `FD4E.6`) AND startup countdown `0xC941 = 702CB` (**32 crank revolutions**), requires `ubatt` in `[98, 157]` (`0x70416/40E`), oil temp `>= 0x703CD` (`0 = −40 °C`), and oil temp `< 91B6C` (`0x780F4 = 200 = 160 °C`, re-enable below `157 °C` with hysteresis `0x703C2 = 3 °C`).
- **Diagnostics enable** (`0bf472`, `0bf636`): oil temp window `0x703CB..0x703C4` = `[40, 180]` (**0..140 °C**); rpm window `0x770F1..0x7706F` = **736..6016 rpm** (`1248 rpm` min at 140 °C oil).
- **Cold target blend** (`0c1cdc`): 100% cold maps up to **50 °C** coolant, 50/50 at **70 °C**, 100% warm maps at **≥ 80 °C**.

---

## 3. Per-function table (108 functions)

All 108 functions are in [`symbols/25_vvt.tsv`](../symbols/25_vvt.tsv). Grouped summary:

| Range / Func | Name(s) | Role |
|---|---|---|
| `0aa30a, 0aa346, 0aa368` | `cam_hold_adapt_init/ptr/learn` | Hold-duty adaptation learning (thresholds `705E4/5E6`) |
| `0aa456, 0aa464` | `cam_drift_pos_init/meas` | Cam drift measurement (`90984/9098C`, `700F3/F4/24C/3C7`) |
| `0aa728, 0aa738, 0aa7be` | `cam_adapt_rec_clr/_b`, `cam_adapt_record_update` | Adaptation record latch (`0x70480` enable) |
| `0aa748` | `cam_rpm_oil_maps` | Four `8×8` rpm×oil maps (`7595A..75A1A`, identical) |
| `0aa932–0aa98c` | `cam_tgt_default*`, `cam_target_calc` | Alt-runner (`FD7C.3=1`) target calculation (`D538`/`D66C`) |
| `0ab43a` | `cam_sol_temp_init` | Solenoid temperature map init (`78090`, `90AA0`) |
| `0b3198, 0b32d2, 0b328e, 0b336c` | `cam_in/ex_monitor`, `cam_sync_lost_check`, `cam_fault_summary` | P0340/P0365 edge window monitors & sync check |
| `0bc1b2, 0bc1e8, 0bc226, 0bc236, 0bc46e` | `cam_init/start_init/stop_reset/ctrl_state/enable_timer_cb` | VVT startup, stop, enable state machine (`91B6C`) |
| `0bc472, 0bc48a, 0bc4b0` | `cam_adapt_reset_a/b`, `cam_adapt` | Adaptation loop (`91B74/B7C`, `91B84/B90/B9C/BA4`) |
| `0bca82–0bcb4a` | `cam_struct_init_a/b`, `cam_nop`, `cam_struct_stop` | Phaser struct init/stop (seeds `D534`/`D668` to park) |
| `0bcb90` | `cam_ctrl_mode` | Mode/position filter; writes `D534`/`D668` via `[r9+#0x30]` |
| `0bd410, 0bd414, 0bd45a` | `cam_flag_cb`, `cam_struct_select`, `cam_capture_init` | Struct selector & capture setup |
| `0bd52a` | `cam_pos_ctrl` | Closed-loop position controller (`91BCE`/`91BFC`) |
| `0be5d2` | `cam_park_target` | 1 s park target offset lookup (`7779A/777A2`, all 0) |
| `0be610, 0be618, 0be6ec` | `cam_flush_init/wave_step`, `cam_100ms_stub` | Cold-oil flush square-wave generator (`91C2A`) |
| `0be6ee–0be926` | `cam_sol_stage_diag`, `cam_*_sol_fault_rep`, `cam_fault_*` | Solenoid driver stage diag P0010/P0013 & fault merge |
| `0be954–0bf6e0` | `cam_diag_*`, `cam_park_pos_diag`, `cam_ctrl_track_diag`, `cam_flt62..66_clear_cb`, `cam_vel_pos_seed/state_reset` | Park/tracking/slow-response/active-test diags P0011/P0014, 5 gap DTC-clear callbacks, temp limits (`0bf636`), velocity resets |
| `0bf702–0bfcda` | `cam_vel_calc`, `cam_load_fault_snap`, `cam_*_edge_decode`, `cam_*_dpid_angle`, `cam_overlap_calc`, `cam_edge_jitter_det`, `cam_flush_enable`, `cam_*_evt_handler`, `cam_evt_enable` | Kinematics, CC13/CC14 decode, DPID tasks `0x7E`/`0x7F`, overlap, jitter, flush enable, event ISRs |
| `0c0000–0c0924` | `cam_pwm_init`, `cam_dither_stop_reset`, `cam_pwm_output`, `cam_pwm_idle_hold`, `cam_pwm_tables_upd` | 250 Hz `PW2`/`PW0` solenoid PWM driver & dither (`91CA2/CAA`) |
| `0c0a00–0c0db4` | `cam_sys_*`, `cam_nvm_adapt_clear`, `cam_task_1s/10ms/100ms/seg`, `cam_flush_hook`, `cam_in/ex_ctrl_task` | Top-level hooks and tasks `0x77`–`0x7D` |
| `0c0e12–0c1cdc` | `cam_tgt_rate_init`, `cam_catheat_ofs_init`, `cam_target_offsets_rates`, `cam_unstick_stop_reset`, `cam_tgt_offset_reset`, `cam_tgt_sys_init`, `cam_tgt_park_reset`, `cam_fullload_mode_chk`, `cam_target_schedule`, `cam_cold_blend_upd` | Target generation, offsets, slew limiter, PT1, blend |

---

## 4. Calibration items read (stock `SA58300A` vs custom `v2`)

**Stock vs v2:** **0 of 222** W4 calibration items changed in `SA58300A_custom_v2.dr`.

### 4.1 Warm part-load cam targets (`rpm` `7466C` × `load` `7468E`)

Intake `m_cam_in_pl_warm` (`0x756CD`, park `216`, smaller = more advance):
| rpm \ load | 2359 | 3822 | 5190 | 6369 | 8021 | 9672 | 11324 | 14626 | 17929 | 21845 | 24676 | 29252 |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 512 | 200 | 213 | 213 | 187 | 145 | 133 | 133 | 133 | 133 | 133 | 133 | 133 |
| 800 | 200 | 213 | 213 | 187 | 144 | 133 | 133 | 133 | 133 | 133 | 133 | 133 |
| 992 | 200 | 213 | 213 | 187 | 146 | 133 | 133 | 120 | 104 | 104 | 104 | 104 |
| 1248 | 200 | 213 | 213 | 187 | 153 | 133 | 133 | 107 | 91 | 93 | 93 | 93 |
| 1504 | 200 | 213 | 213 | 187 | 163 | 133 | 133 | 101 | 80 | 80 | 80 | 80 |
| 1792 | 200 | 213 | 213 | 200 | 172 | 133 | 133 | 93 | 77 | 75 | 75 | 75 |
| 2016 | 200 | 213 | 213 | 213 | 188 | 133 | 133 | 93 | 75 | 67 | 67 | 67 |
| 2304 | 200 | 213 | 213 | 213 | 204 | 148 | 133 | 101 | 81 | 64 | 64 | 64 |
| 2496 | 200 | 213 | 213 | 213 | 208 | 170 | 146 | 120 | 93 | 59 | 59 | 59 |
| 3008 | 200 | 213 | 213 | 213 | 213 | 200 | 187 | 160 | 107 | 55 | 53 | 53 |
| 3808 | 200 | 213 | 213 | 213 | 213 | 200 | 187 | 160 | 107 | 93 | 93 | 93 |
| 4192 | 200 | 213 | 213 | 213 | 200 | 160 | 133 | 120 | 107 | 117 | 117 | 117 |
| 4800 | 200 | 213 | 213 | 187 | 133 | 118 | 109 | 104 | 107 | 133 | 133 | 133 |
| 6016 | 200 | 213 | 184 | 160 | 114 | 104 | 93 | 92 | 133 | 160 | 160 | 160 |

Exhaust `m_cam_ex_pl_warm` (`0x7560D`, park `171`, smaller = more retard):
| rpm \ load | 2359 | 3822 | 5190 | 6369 | 8021 | 9672 | 11324 | 14626 | 17929 | 21845 | 24676 | 29252 |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 512 | 171 | 157 | 120 | 85 | 70 | 70 | 74 | 137 | 144 | 144 | 144 | 144 |
| 800 | 171 | 157 | 120 | 85 | 70 | 69 | 77 | 132 | 144 | 144 | 144 | 144 |
| 992 | 171 | 157 | 92 | 74 | **67** | **67** | 84 | 128 | 171 | 171 | 171 | 171 |
| 1248 | 171 | 157 | 82 | **67** | **67** | **67** | 84 | 123 | 171 | 171 | 171 | 171 |
| 1504 | 171 | 157 | 80 | **67** | **67** | **67** | 78 | 120 | 171 | 171 | 171 | 171 |
| 1792 | 171 | 157 | 77 | **67** | **67** | **67** | 73 | 115 | 171 | 171 | 171 | 171 |
| 2016 | 171 | 157 | 77 | **67** | **67** | **67** | 70 | 114 | 171 | 171 | 171 | 171 |
| 2304 | 171 | 157 | 76 | **67** | 69 | 72 | 82 | 117 | 147 | 155 | 155 | 155 |
| 2496 | 171 | 157 | **67** | **67** | 74 | 79 | 86 | 118 | 147 | 155 | 155 | 155 |
| 3008 | 171 | 157 | 70 | **67** | 77 | 87 | 94 | 120 | 147 | 155 | 155 | 155 |
| 3808 | 171 | 134 | 80 | 75 | 85 | 99 | 110 | 128 | 147 | 155 | 155 | 155 |
| 4800 | 171 | 134 | 79 | 75 | 82 | 107 | 127 | 144 | 155 | 171 | 171 | 171 |
| 6016 | 171 | 134 | 102 | 94 | 101 | 118 | 135 | 147 | 171 | 171 | 171 | 171 |

**Values behind the VVT row in [`SUMMARY.md`](../SUMMARY.md) §3:**
- **Exhaust retard at 992–2496 rpm, load `5190..11324`:** confirmed **exact**: `67` vs park `171` = **104 counts × 0.375 = 39.0 °CA exhaust retard** (heavy internal EGR).
- **Cold part-load maps** (`0x75345` intake, `0x75285` exhaust): exhaust is **flat `144` (10.1° ret)** everywhere (no heavy EGR below 50 °C), intake is `173..78` (mostly `173..117`).
- **Idle maps** (warm & cold identical): flat **intake `160` (21.0° adv)**, **exhaust `144` (10.1° ret)**.
- **Full-load warm 1D** (`> 95.3%` pedal): intake `0x755B5` = **`93`** (`512..2304 rpm`, 46.1° adv) → `85` (`3008`) → `128` (`6016`) → `106` (`6600`); exhaust `0x755A5` = **`160`** (4.1° ret, dip `133` @ `4192`).
- **Alt-runner maps (`FD7C.3 = 1`, `0aa98c`)**: `0x7586D` differs from `0x756CD` in **172/192 cells** (e.g. `160` instead of `213..187` at low rpm/load); `0x757AD` differs from `0x7560D` in **43/192 cells** (e.g. `67` instead of `92..77` at `load = 5190`, `992..2304 rpm`). `0x7579D` differs slightly at high rpm (`133` vs `106..128`); `0x75405/75425/7578D` equal the primary maps.

### 4.2 Slew rates & tip-in swing timing (`1 LSB = 4 counts/s = 1.50 °CA/s`)

Warm slew-rate tables (`m_cam_in_slew_rate` `0x74BD0`, `m_cam_ex_slew_rate` `0x74B70`, `rpm` × `load_grad`):
- **1000 rpm**: intake `54` (`81.0 °CA/s` base) → `171` (`256.5 °CA/s` max grad); exhaust `43` (`64.5 °CA/s`) → `137` (`205.5 °CA/s`).
- **1500 rpm**: intake `85` (`127.5 °CA/s`) → `196` (`294.0 °CA/s`); exhaust `68` (`102.0 °CA/s`) → `157` (`235.5 °CA/s`).
- **2000 rpm**: intake `100` (`150.0 °CA/s`) → `211` (`316.5 °CA/s`); exhaust `80` (`120.0 °CA/s`) → `169` (`253.5 °CA/s`).
- **4000 rpm**: intake `144` → `255`; exhaust `115` → `204`.

Temperature multipliers (`0x91CEA`, `0x91CF2`/`0x91CFA`):
- Coolant (`0x91CEA`): `26` (−30 °C), `51` (−9.8 °C), `102` (0 °C), `255` (≥ 17.2 °C).
- Oil (`0x91CF2`/`0x91CFA`): `34` (−20 °C, **13%**), `38` (−10 °C, **15%**), `52` (10 °C, **20%**), `74` (30 °C, **29%**), `139` (60 °C, **54.5%**), `255` (≥ 90 °C, **100%**).

Simulated target-pipeline response (base slew, warm oil, **before** hydraulic phaser lag):
| Scenario | rpm | 50% | 80% | 90% | 95% | Remaining err @ 0.5 / 1 / 2 s |
|---|---:|---:|---:|---:|---:|---|
| Exhaust `67 → 171` (**39.0 °CA**) | 1000 | 0.42 s | 0.60 s | 0.66 s | 0.84 s | 8.0 / 2.8 / 2.4 °CA *(snaps at 3.0 °CA)* |
| Exhaust `67 → 171` (**39.0 °CA**) | 1504 | 0.24 s | 0.36 s | 0.44 s | 0.56 s | 3.1 / 2.6 / 2.2 °CA |
| Exhaust `67 → 171` (**39.0 °CA**) | 2016 | 0.21 s | 0.30 s | 0.33 s | 0.42 s | 2.9 / 2.4 / 2.0 °CA |
| Intake `153 → 93` (**22.5 °CA**) | 1000 | 0.24 s | 0.30 s | **2.34 s** | >8 s | 3.0 / 2.7 / 2.3 °CA *(no park snap!)* |
| Intake `153 → 93` (**22.5 °CA**) | 1504 | 0.12 s | 0.20 s | **1.52 s** | >8 s | 2.8 / 2.5 / 2.1 °CA |
| Intake `153 → 93` (**22.5 °CA**) | 2016 | 0.12 s | 0.15 s | **1.16 s** | 6.43 s | 2.7 / 2.3 / 2.0 °CA |

At mid load-gradient (`92`/`115` at 1000 rpm), the initial ramp drops to ~0.12–0.24 s (to 80%), while the **PT1 tail (`0x7593F`/`0x75939`)** still slows the final ~5 °CA whenever there is no park snap.

### 4.3 GM variant differences across the 7 SPS/forum files

- `WA` (Z18XER) only: `7010F, 70110, 70116, 70117, 703BF, 7522D, 7523D, 75345, 755A5, 755B5, 755C5, 7560D, 756CD, 7578D, 7579D, 757AD, 7586D` (all 17 items).
- `XA` + `WA`: `74BD0` (`m_cam_in_slew_rate`).
- `VA, VD, VF, XA`: `75B6A, 75BAA, 75BEA, 75C2A` (cold/warm blend maps).
- No Z16XER-vs-Z18XER items are copied in v2; W4 is 100% stock.

---

## 5. Implications for owner complaints and calibration

- **Measured in pickups (2026-12-23):** out of overrun the exhaust cam swings from park to about 35° within 0.2–0.3 s while torque builds and
  takes about 3 Nm (up to 5) at that moment. See the [v6 study](../../custom/v6_study/README.md).

- **Weak below 2000 rpm (E10, `2026-12-19_1842_v2` transcript `18:45:09`: *"even at a thousand RPM, we're struggling, right? I'm not keeping up with traffic right now. I gotta slam it."*):**
  - On light/medium load at **992–2016 rpm**, warm VVT commands **39.0 °CA exhaust retard** (`67` vs `171`) plus late intake (`213..133`). On a tip-in demanding torque, both cams must swing **22–41 °CA** (exhaust `67 → 171`, intake `153/213 → 67–93`).
  - Even before hydraulic lag, the software slew limit + task `0x7B` rate (360° CA) takes **0.3–0.6 s** for the bulk move at base gradient (worse with oil < 90 °C: 54% at 60 °C, 29% at 30 °C), and the **PT1 filter tail** holds the last ~2–3 °CA for >1 s on non-park targets.
  - Because `air_ve_vvt_vis_interp` (`0c5e78`) reads **actual measured cam angles (`0xD534`/`0xD668`)**, the air/torque model tracks the real cam lag (it does not falsely assume instant cam movement).
  - **Same mechanism on both petrol and LPG** — explains why E10 behaves alike on both fuels.
- **Cold idle (E8):** VVT idle maps are identical cold and warm (`in=160, ex=144`), and cat-heat offsets are zero. Below `9.8 °C`, intake locks further advanced (`117`). Cold oil slows **dynamic** slew rates, not steady idle.
- **Interactions with other calibration areas:**
  - `m_cam_fl_pedal_thr` (`0x91D02` = **95.3% pedal**) compares `v_pedal_pos` directly — pedal-map changes below 95.3% won't trigger the 1D full-load curves directly, **but** shifting requested air charge (`v_cam_load`) moves across the steep part-load VVT cliffs (`load 11324 → 17929`).
  - `m_cam_*_slew_rate` reads `v_cam_load_grad` (`0xD67E`): slower load-change damping lowers `0xD67E` and slows VVT transitions further.
  - **No gear-specific VVT maps** exist in W4; everything is rpm/load/temperature/flap-based.
  - **Level-2 / checksum:** zero W4 items overlap the Level-2 ROM-test regions; normal cal-sector checksum applies.

---

## 6. Open questions & `$23` logging variables

**Recommended `$23` reads** (and existing DPID outputs) to observe cam target vs actual on a drive:
| RAM addr | Size | Meaning | Note |
|---|---|---|---|
| **`0xD508`** / **`0xD63C`** | `u8` | Final intake / exhaust **target** (`0.375 °CA/LSB`) | Park: `216` / `171` |
| **`0xD534`** / **`0xD668`** | `u8` | Intake / exhaust **actual** fed to VE model (`0.375 °CA/LSB`) | Copies of `0xD41E` / `0xD552` |
| **`0xD40E`** / **`0xD542`** | `u8` | Raw edge-decoded intake / exhaust angle | Pre-adaptation |
| **`0xD50A`** / **`0xD63E`** | `u16` | Q8.8 post-slew target (before PT1 `0x7593F`/`0x75939`) | Separates slew lag vs PT1 tail |
| **`0xC956..0xC958`** | `u8×3` | Intake DPID raw / actual / target (`+27` offset) | Written by task `0x7E` (`0bf8f4`) |
| **`0xC959..0xC95B`** | `u8×3` | Exhaust DPID raw / actual / target (`+27` offset) | Written by task `0x7F` (`0bf9ba`) |
| **`0xCB19`** / **`0xD402`** | `u8` / `u16` | Modelled oil temp (`raw−40 °C`) / `v_cam_load` | Confirms oil slew derate & map column |
| **`0xFD7C`** | `u16` | Bit `3` (`0x0008`) = alt-runner maps (`0xD538`/`0xD66C`) active | Check against `0x7586D`/`0x757AD` |

**Open questions:**
1. **Real hydraulic lag vs software slew limit:** `$23` logging of `0xD508/D50A/D534` and `0xD63C/D63E/D668` during a warm low-rpm tip-in (`1000 → 2000 rpm`) will separate software slew/PT1 lag from mechanical/oil phaser lag (especially relevant given the owner's noted VVT rattle M1).
2. Whether `0xD534`/`0xD668` match `0xD41E`/`0xD552` identically on live `$23` captures (expected yes, zero offset) and whether `0x7593F`/`0x75939` PT1 tail actually holds intake/exhaust ~2° off target for >1 s on the car.
3. Exact physical units/scales of the remaining `med`-confidence items (mostly `0b3198/0b32d2` edge-window tolerances and `0c0000/0c0924` PWM linearization `7C95C`), which would require checking the CC13/CC14 ISR tooth counters (`0x9C612`/`0x9CA8E`) and PWM timer hardware scaling.
