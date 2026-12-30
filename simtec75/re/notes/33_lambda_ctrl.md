# 33 — Lambda control, fuel-trim adaptation & open-loop gating (gap package W7)

Symbols: [28_lambda_ctrl.tsv](../symbols/28_lambda_ctrl.tsv). Read-only analysis of `O758301C` / stock `SA58300A`
(v2 is byte-identical to stock on every lambda, LTFT, rear-O2 trim, and enrichment calibration item listed here).
O2/catalyst/heater diagnostics (`0c3510–0c398a`, `0c3fe2–0c46b0`, `0c9966–0ca42e`, `0d7cd6–0d8298`) are outside W7.

## 1. What the package covers

| Group | Functions |
|---|---|
| Lambda tasks & lifecycle | [0d7a80](../decomp/0d7a80.c) (5 ms), [0d7b38](../decomp/0d7b38.c) (task 0x25, 10 ms), [0d7b62](../decomp/0d7b62.c) (task 0x26, 10 ms), [0d7bb0](../decomp/0d7bb0.c), [0d7bc6](../decomp/0d7bc6.c), [0d7be8](../decomp/0d7be8.c), [0c2962](../decomp/0c2962.c), [0c2970](../decomp/0c2970.c), [0c29a0](../decomp/0c29a0.c), [0c34a0](../decomp/0c34a0.c) |
| Closed-loop enable & open-loop gates | [0da456](../decomp/0da456.c), [0da5be](../decomp/0da5be.c), [0da620](../decomp/0da620.c), [0d566e](../decomp/0d566e.c), [0d5720](../decomp/0d5720.c) |
| O2 signal switching | [0d8b66](../decomp/0d8b66.c) (upstream), [0d882a](../decomp/0d882a.c) (downstream), [0d8e72](../decomp/0d8e72.c) (switch comparator) |
| Upstream PI controller | [0c2a00](../decomp/0c2a00.c), [0c30ae](../decomp/0c30ae.c), [0c347a](../decomp/0c347a.c) |
| LTFT learning & blending | [0c2b8a](../decomp/0c2b8a.c), [0c2fc4](../decomp/0c2fc4.c), [0da580](../decomp/0da580.c), [0cdcea](../decomp/0cc570.c) (PID 06/07 encoder) |
| Rear-O2 delay-asymmetry trim | [0d76f2](../decomp/0d76f2.c), [0d761a](../decomp/0d761a.c), [0d78ba](../decomp/0d78ba.c), [0d7a74](../decomp/0d7a74.c), [0d787a](../decomp/0d787a.c), [0d7890](../decomp/0d7890.c) |
| Post-FC cat purge & ratio output | [0c39ac](../decomp/0c39ac.c), [0da504](../decomp/0da504.c), [0da5b0](../decomp/0da5b0.c) |
| Purge-trim helper | [0acb40](../decomp/0acb40.c) (`evap_trim_stable`) |

Also traced for end-to-end context: fuel-quantity application in [0d5f32](../decomp/0d5f32.c), component-protection enrichment in [0d636c](../decomp/0d636c.c), and LTFT NVM load/save in [0dd670](../decomp/0dd670.c) / [0deaf4](../decomp/0deaf4.c).

## 2. How it works

### 2.1 Execution rates and lambda object (`0xF460`, ptr `0xF5EC`)

`lam_task_5ms` ([0d7a80](../decomp/0d7a80.c), task `0x06`, 5 ms) copies `0xFDB6`/`0xFDBA`/`0xFDBC` into the object at `0xF460`, sets `0xF5EC = 0xF460`, and on every 2nd call (**10 ms**) queues:
- Task `0x25` (`lam_task_a`, [0d7b38](../decomp/0d7b38.c)): `lam_o2_down_signal`, `lam_ctrl_enable`, rear-O2 diags (every 10th pass = 100 ms), `cat_fc_o2_purge_enrich`, and (every 10th pass) `lam_adapt_steady_detect` + `lam_adapt_mult_learn`.
- Task `0x26` (`lam_task_b`, [0d7b62](../decomp/0d7b62.c)): `lam_o2_up_signal`, upstream O2 / P0170 diags (every 10th pass), circuit tests, `lam_o2_up_switch_count` (when `0xFDB6.0`), `lam_mon_steady_check`, `lam_trim_mon`, `lam_cat_mon_sm`, `lam_cl_ctrl_step`, and `lam_ltft_adapt`.
- Segment task `0x15` (`0d5cb0`) calls `lam_ltft_cell_blend` ([0c2fc4](../decomp/0c2fc4.c)) once per 180° crank segment.
- Task `0x85` (10 ms) runs `lam_cmd_calc` ([0da504](../decomp/0da504.c)); task `0x8A` (100 ms) runs `lam_enrich_hold` ([0da5be](../decomp/0da5be.c)).

### 2.2 Scaling of trims (verified against `0cdcea` and `0d5f32`)

All multiplicative trims (`0xF464` STFT, `0xF470..0xF478` LTFT, `0xF47C`, `0xF49E`, `0xF4A0..0xF4A4`) are signed 16-bit where **1 LSB = 1/65536 = 0.001526%** (`±16384` = `±25.0%`, `±7864` = `±12.0%`). Proof:
- `0cdcea` (OBD Mode 01 PID 06/07 encoder, [0cc570](../decomp/0cc570.c)): `((x >> 1) + 0x8000) >> 8`. Thus `0` → `128` (`0.0%`), `+7864` → `143` (`+11.72%`), `-7864` → `112` (`-12.50%`), `+16384` → `160` (`+25.00%`).
- Note at `0cd282` in `0cc570`: **Mode 01 PID `0x07` returns `0x80` (`0.0%`) whenever `0xFDB6.0` (closed loop) is clear**, and when CL is active it always reports `0xF470` (blended multiplicative LTFT), **never `0xF47A` (idle additive LTFT)**.
- `0c2f9c–0c2fba` in [0c2b8a](../decomp/0c2b8a.c): `0xF482 = clamp_u16(0x7FFF + ((0xF47C + 0xF464) >> 1))` (`0x8000` = `1.000`, `1 LSB = 1/32768`).
- `0d6178–0d6242` in [0d5f32](../decomp/0d5f32.c):
  `qty = (((base_0cc74 * (0xF482 + (0xF4C2 << 4) + 0xE6F6) >> 15) + 0xF47E) * (0xE716 >> 12) + 0xE6B4 - 0xD176) * (0xE700 >> 14)`
  where:
  - `0xF4C2` = post-FC cat O2 purge enrichment (`0` in SA58300A).
  - `0xE6F6` = map `0x7D7A4` (axes `0x70FC7`/`0x70FCC` all 0, data all `0`).
  - `0xF47E` = idle additive LTFT in **5.333 µs fuel ticks** (`0xF47A` warm, scaled down toward 0 above `1200 rpm` by `lib_muldiv_u16_s16_u16_rnd_sat(0x707C8, trim, v_rpm)` at `0c2efa–0c2f06`, then × `0x751AD(coolant)` which is flat `255 = 1.0`).
  - `0xE716` = combined after-start (`0xE6EA`) + full-load (`0xE6FC`) / component-protection (`0xE70A`) + lean cat-start (`0xE6EC`) multiplier (`0x1000 = 1.0`).
  - `0xE6B4` = transient wall-film correction ([note 27](27_fuel_transient.md)), **not** scaled by lambda trims.
  - `0xD176` = canister purge vapour flow per stroke subtracted directly in fuel ticks.
  - `0xE700` = injector differential-pressure correction (`0x4000 = 1.0`).

### 2.3 Upstream O2 switching & PI regulator (`0d8e72`, `0c2a00`, `0c30ae`, `0c347a`)

- **Switching thresholds** ([0d8e72](../decomp/0d8e72.c) lines `0d8f48–0d8f96`): ADC is 10-bit 0–5 V (`4.883 mV/LSB`).
  - `+0x6A > 0x70840` (`123` = **601 mV**): clears `+0x68.2` (**rich**) and sets edge `+0x68.3`.
  - `+0x6A < 0x7083A` (`61` = **298 mV**): sets `+0x68.2` (**lean**) and sets edge `+0x68.3`.
  - Debounce map `0x73375` has all-zero axes `0x70ACD`/`0x7105E`, so debounce is always **0** (instant switch).
- **Dynamic PI clamp limits** ([0c2a00](../decomp/0c2a00.c)):
  - Base limits from `0x7CA24` (rich, flat `49152` + `0x8000` → **`+16384 = +25.0%`**) and `0x7CA2C` (lean, `26214/22938/16384/16384` + `0x8000` → **`-10.0%` at −30 °C, `-15.0%` at 0 °C, `-25.0%` at ≥ 20.25 °C**).
  - Adjusted by blended LTFT `0xF470` (`0c2a72–0c2b30`) so **`LTFT + STFT` stays within `[-25.0%, +25.0%]`** warm (when `LTFT = +12.0%`, STFT is capped at **`+13.0%`** rich and `-25.0%` lean).
  - On the initial closed-loop swing (`0xFDB6.7`), limits are tightened to `0x70926 = -3277` (**−5.0%**) and `0x70924 = +6554` (**+10.0%**).
- **Idle vs part-load P-jump, I-ramp & switching delay** ([0c30ae](../decomp/0c30ae.c), 10 ms period):
  - Polarity verified from disassembly: `+0x68.2 == 0` (**rich**) calls `lib_sub_s16_u16_sat_s16` (subtracts fuel); `+0x68.2 == 1` (**lean**) calls `lib_add_u16_s16_sat_s16` (adds fuel).
  - **Idle (`0xFDBE.2`)**: delay on lean→rich (`+0x68.2 == 0`) = `0x7072E = 4096` (`>>9 + 1` = **9 passes = 90 ms**); delay on rich→lean (`+0x68.2 == 1`) = `0x7072C = 0` (**1 pass = 10 ms**). During the delay countdown (`+0x30 > 1`), PI output holds at `+0x04`. At `+0x30 == 1`, P-jump is `26 × 51 = 1326` (**2.02%** each way, `0x701E7 × 0x701EB/0x701EF`). At `+0x30 == 0`, I-ramp is `2 × 4 = 8` (**0.012% per 10 ms = 1.22%/s**, `0x701E6 × 0x701EA/0x701EE`).
  - **Part load**: switching delays from 8×8 maps `0x7D580` (rich, `+0x68.2 == 0`: **75–80 ms** at low load, `0` at high load) and `0x7D500` (lean, `+0x68.2 == 1`: `0` everywhere except `75 ms` at `704–1216 rpm`, high load). P-jumps from `0x76E2E` (rich) and `0x76EAE` (lean): `16..67 × 26` (**0.63%..2.66%**, typically **~1.8–2.2%** at low rpm). I-ramps from `0x76DEE` (rich) and `0x76E6E` (lean): `4..47 × 2` (**0.61%..7.17%/s**).
  - **Idle ↔ non-idle transition hold** (`0c31ae–0c31e2`): waits `0x701F0 = 2` switch cycles before switching between idle and part-load regulator tables (`0xFDB6.8`).
  - **Canister purge jump** (`0c334e–0c3382`): on rising edge of `0xFD26.0`, adds `0xD024` (`v_evap_purge_jump`, capped at `0x70922 = 3277 = 5.0%` by `0abc5e`) directly to `+0x40`. `0xFD50.14` gates purge clearing when non-idle and `0xD02A < 0x70526` (`19661`).
  - **Peak-pair average** (`0c3432–0c346c`): at each P-jump (`+0x30 == 1`), `+0x42 = (+0x40 + +0x06) / 2` (average of consecutive rich/lean peaks) and `+0x24` switch counter increments. `+0x44` is PT1-filtered `+0x42` with `k = 0x701E8 << 8` (`0.0078` per 10 ms).
  - **Saturation flags** (`0c3386–0c3432`): when clamped (`0xFDB6.2` lower/`-25%` rich-exhaust clamp or `0xFDB6.3` upper/`+25%` lean-exhaust clamp) for `0x701E5 × 10 = 2000` passes (**20.0 s**), sets `0xFDB6.4`. When purge state `0xD01E == 1` and `0xD020 == 0` for another `0x701E4 × 10 = 1000` passes (**10.0 s**), sets `0xFDB6.15` (arms `P0170-12` on `0xFDB6.2` or `P0170-11` on `0xFDB6.3` in `0c36f8`).

### 2.4 LTFT adaptation and 4-cell blending (`0c2b8a`, `0c2fc4`, `0dd670`/`0deaf4`)

- **Cold-hold vs warm-learn** (`0c2bb0–0c2bbc`): learning runs only when `coolant > 0x703AB` (`171` = **80.25 °C**), `IAT < 0x703AC` (`164` = **75.0 °C**), `load < 0x707C4` (`25495`), `0xFDB6.0 == 1`, `0xFD28.4 == 1` (`evap_trim_stable`), `0xFD28.5 == 1` (`evap_steady_detect`), `!0xFD28.3`, `!0xFD54.3` (no air-model pulsation), and `!0xFD44.10`.
- **Cold-hold tables** (`0x77C60`, `0x77C79`, `0x751AD`): **all flat `255` (`1.0×`) across all seven O7583 calibrations**. Only the shared coolant axis `0x70D9E` (and `0x71374`) differs in `XA58301A` and `WA58300A`; because the data is flat `255`, LTFT learned warm is applied **100% unattenuated** during cold petrol warm-up.
- **Update cadence & rates**:
  - **Idle additive (`0xF47A`, NVM `+0x212`)**: `rpm < 1200` (`0x707C8`), `load < 7077` (`0x707BE`). Updates every **`0x701E3 = 6`** O2 switch cycles by `(+0x42 * base_0cc74 >> 16) * (77/256)` (**gain `0.301`**), clamped **`[-95, +93]`** 5.333 µs fuel ticks (`0x7095C`/`0x7095A`, ~`±0.50 ms`!).
  - **4-cell multiplicative (`0xF472..0xF478`, NVM `+0x216..+0x21C`)**: `1300 < rpm < 5500` (`0x707CC`/`0x707CA`), `4718 < load < 23591` (`0x707C2`/`0x707C0`). Updates every **`0x701E2 = 8`** switch cycles by `+0x42 * (26/256)` (**gain `0.102`**) for each cell whose weight in `0x75D6C..0x75E2C` is **`>= 115`** (of `128`, `0x703A1..0x703A4`), clamped **`[-7864, +7864]`** (`0x70960`/`0x7095E` = **`±12.00%`**).
  - After every update (`0c2df6–0c2e30`), `+0x40/+0x42/+0x44` are reduced by the learned step so STFT doesn't double-count it.
- **Cell layout** (`0x75D6C..0x75E2C`, axes `0x7138C` `1300..4500 rpm` × `0x7139E` `4718..23591` load):
  - Cell 0 (`0xF472`): `1300–2500 rpm`, low/mid load (`4718–11795`)
  - Cell 1 (`0xF474`): `1300–2500 rpm`, high load (`14154–23591`)
  - Cell 2 (`0xF476`): `3000–4500 rpm`, high load (`14154–23591`)
  - Cell 3 (`0xF478`): `3000–4500 rpm`, low/mid load (`4718–11795`)
  - `lam_ltft_cell_blend` ([0c2fc4](../decomp/0c2fc4.c)) clamps rpm/load onto the axes and computes the weighted average into `0xF470` (`+0x10`, NVM `+0x214`). **Crucial consequence:** below `1300 rpm` and `4718` load (including **idle**), `0xF470` equals **Cell 0 (`0xF472`)**, NOT `0xF47A`!

### 2.5 Rear-O2 switching-delay asymmetry trim (`0d76f2`, `0d761a`, `0d78ba`)

- Runs every 100 ms in `lam_task_a` when `0xFDB6.0`, `!0xFD42.15`, cat temp high byte `0xE45D > 0x701F1` (`71` ≈ 251 °C; `VF58301A` sets `255` to disable), catalyst age metric `0xF5CC < 0x7011A` (`64` on SA/SD, `24` on VA/VD/VF/XA), rear O2 valid `+0x96.0`, steady flag `0xFDBA.5`, and STFT+LTFT inside clamp limits.
- Error `+0x4E = target_map_0x72196(rpm, load) - rear_O2_ADC` (target = `131..163` = **640..796 mV**).
- Proportional shift `+0x50` (`0x71D5C`, rpm `608..8000`, load `0..28309`) + integral shift `+0x54` (`0x71D44`, rpm/load window `0x71B8C`/`0x71B80`: `1696–3008 rpm`, clamped `0x70954..0x70952 = ±5120`).
- Combined `+0x48 = (+0x50 + +0x54) × map_0x731E5(rpm, load) >> 8`. Note `0x731E5` is **`0` at idle (`736 rpm`, low load)**, so rear-O2 trim only acts off-idle.
- Applied in `lam_cl_pi_regulator` (`0c30ea`/`0c311a`/`0c322a`/`0c3258`): positive `+0x48` (rear O2 lean) **lengthens** the rich→lean delay and **shortens** the lean→rich delay, nudging the mean AFR slightly richer.

### 2.6 Closed-loop enable & open-loop/enrichment conditions (`0da456`, `0da5be`, `0da620`, `0d566e`, `0d5720`)

`lam_ctrl_enable` ([0da456](../decomp/0da456.c), 10 ms) sets `0xFD80.8 = 1` when `!0xFD44.4` AND either **`0xCC0C == 0`** (timeout override) OR **all** of:
- Post-fuel-cut delay `0xF486` (`+0x26`) expired (`0xFDB6.10`). Loaded from **`0x705E8 = 1` (10 ms)** while in fuel cut `0xFDBE.5`, so CL re-enables **10 ms** after exiting fuel cut.
- Upstream O2 ready (`+0x68.0` or `0xFD7E.7`).
- `rpm > 0x701E9` (`17 × 32 = 544 rpm`), not cranking (`!0xFDBE.1`).
- No active enrichment/cut inhibit: `!0xFDC2.8`, `!0xFDC2.10` (full-load enrichment, [0d566e](../decomp/0d566e.c): pedal ≥ `0x925EA/0x7512F = 95.3%`, delay `0x702FA = 0`), `!0xFDC2.14` (component-protection enrichment `0xE70A`, [0d636c](../decomp/0d636c.c)), `!0xFD7A.11` (cat-hot overrun enrichment `0d5f32`), `!0xFD4C.1` (cyl disable/anti-jerk inhibit), `!0xFD6C.12` (torque cylinder cut).
- Warm-ready flag: `0xFD52.0` (idle) or `0xFD50.15` (non-idle) — **both always true immediately** in SA58300A because `0x77BF8`/`0x77BF2` are flat `88` vs `0xCB58` (`128` = 0 °C rise).
- Not full-load open loop (`!0xFD80.9`, [0da620](../decomp/0da620.c): entered when load byte `0xD6DF > 110` from `0x73297`, left after `0x70314 = 128` toggle passes ≈ 2.56 s below `110 − 0`).

`0xFDB6.0 = 0xFD80.8 && !0xFDBA.1` (closed loop also yields during post-FC cat O2 purge, though `0x71B5C`/`0x735CE` are all `0` so purge enrichment is inactive in SA58300A).

`lam_enrich_hold` ([0da5be](../decomp/0da5be.c), 100 ms) is a **maximum open-loop timeout**, not a post-enrichment hold: if any of `0xFDC2.10`, `0xFDC2.14`, or `0xFD7A.11` stays active while upstream O2 is lean (`+0x68.2 == 1`) AND rear O2 `< 0x70864` (`144` = **703 mV**), `0xCC0C` counts down from `100` (`0x70323/324/325` = **10.0 s**) to `0`, which **forces `0xFD80.8 = 1`** in `0da456`. When those bits clear or rear O2 ≥ 703 mV, `0xCC0C` resets to `0xFF`.

## 3. Per-function summary table

| Addr | Name | Rate / caller | Key effect |
|---|---|---|---|
| `0c2962` | `lam_ltft_snap_copy` | start (`0d7bc6`) | Copy `0xF47A → 0xF49C/0xF49E` |
| `0c2970` | `lam_ctrl_stop_reset` | stop/boot | Clear `0xFDB6` bits, `0xFD50.15`, `0xFD52.0`, `0xF460..94` |
| `0c29a0` | `lam_warm_ready_flags` | `0d544c` | Set `0xFD52.0`/`0xFD50.15` when `0xCB58 > 88` (always true) |
| `0c2a00` | `lam_cl_ctrl_step` | 10 ms (`0d7b62`) | Dynamic PI clamps (`±25%` net); call `0c30ae` or `0c347a` |
| `0c2b8a` | `lam_ltft_adapt` | 10 ms (`0d7b62`) | Cold-hold (`≤80.25 °C`) or learn `0xF47A`/`0xF472..78`; build `0xF482` |
| `0c2fc4` | `lam_ltft_cell_blend` | seg (`0d5cb0`) | 4-cell weighted average → `0xF470` |
| `0c30ae` | `lam_cl_pi_regulator` | 10 ms (`0c2a00`) | Switching PI regulator, delay asymmetry `+0x48`, purge jump `0xD024` |
| `0c347a` | `lam_cl_pi_reset` | 10 ms (`0c2a00`) | Zero PI state, delays, `0xFDB6.8/.9` |
| `0c34a0` | `lam_fc_clear_flag` | `0d997c` | Clear `0xFD52.5` when `!0xFD60.0` |
| `0c39ac` | `cat_fc_o2_purge_enrich` | 10 ms (`0d7b38`) | Post-FC cat O2 purge `0xF4C2` (cal'd 0) |
| `0d566e` | `eng_pedal_state_flags` | seg | Full-load enrich `0xFDC2.10` (pedal ≥ `95.3%`) |
| `0d5720` | `fuel_fl_enrich_enable` | seg | Set `0xFD7E.12` & `0xFDC2.10` when `!0xFD4C.2` |
| `0d761a` | `lam_adapt_mult_learn` | 100 ms (`0d7b38`) | Rear-O2 delay-trim gate & `+0x48` scaling |
| `0d76f2` | `lam_adapt_steady_detect` | 100 ms (`0d7b38`) | Steady rpm/load/STFT detector → `0xFD7E.4`/`0xFDBA.5` |
| `0d787a` | `lam_ofs_filter` | shutdown | PT1 `0xF4AA → 0xF4B4` (`k=0.85`) |
| `0d7890` | `lam_ofs_init` | start (`0d7bc6`) | `0xF4B6 = 0x73169(0xF5CC)` |
| `0d78ba` | `lam_adapt_mult_calc` | 100 ms (`0d761a`) | Rear-O2 P (`+0x50`) & I (`+0x54`, `±5120`) delay shifts |
| `0d7a74` | `lam_adapt_mult_clear` | `0d761a` | Clear `+0x50`, `0xFDBA.4/.7` |
| `0d7a80` | `lam_task_5ms` | 5 ms | Mirror flags into `0xF460`, queue `0x25`/`0x26` every 10 ms |
| `0d7b38` | `lam_task_a` | 10 ms | Downstream O2, CL enable, purge, rear-O2 trim |
| `0d7b62` | `lam_task_b` | 10 ms | Upstream O2, switch count, CL PI, LTFT |
| `0d7bb0` | `lam_stop_init` | stop (`0d97a8`) | Stop lambda & heaters |
| `0d7bc6` | `lam_start_init` | start (`0d98ba`) | Copy LTFT snap, reset tests, init heaters |
| `0d7be8` | `lam_boot_init` | boot (`0dcd76`) | Boot reset lambda & heaters |
| `0da456` | `lam_ctrl_enable` | 10 ms (`0d7b38`) | CL gating (`0xFD80.8`, `0xFDB6.0`), post-FC `0x705E8` |
| `0da504` | `lam_cmd_calc` | 10 ms (task 0x85) | Commanded ratio `0xE74E` (`0x400` = 1.0 in CL) |
| `0da580` | `lam_adapt_reset` | unreferenced | Clear `0xF470..0xF47A` etc. |
| `0da5b0` | `lam_ratio_init` | init | `0xE74E = 0x400`, `0xCC0C = 0xFF` |
| `0da5be` | `lam_enrich_hold` | 100 ms (task 0x8A) | Max OL timeout (`10.0 s` if both O2 lean) |
| `0da620` | `lam_fullload_open_loop` | 10 ms (`0da456`) | Load > `110` → `0xFD80.9` |
| `0d8e72` | `lam_o2_up_switch_count` | 10 ms (`0d7b62`) | `601 mV` rich / `298 mV` lean comparator |
| `0d8b66` | `lam_o2_up_signal` | 10 ms (`0d7b62`) | Read `0xF9C8` → `+0x6A`, adaptive envelope |
| `0d882a` | `lam_o2_down_signal` | 10 ms (`0d7b38`) | Read `0xF9C4` → `+0x98`, adaptive envelope |
| `0cdcea` | `obd_trim_pct_encode` | OBD | PID 06/07 byte encoding |
| `0acb40` | `evap_trim_stable` | `0c2a00` | `|0xF468 - 0xD09E| < 3.91%` → `0xFD28.4` |

## 4. Key calibration items (stock `SA58300A` = v2; GM O7583 diffs)

| Addr | Name | SA58300A (= v2) | Other O7583 diffs | Meaning |
|---|---|---|---|---|
| `0x7011A` | `c_lam_dly_adapt_cat_age_max` | `64` | VA/VD/VF/XA: `24` | Max cat-age metric `0xF5CC` to allow rear-O2 trim |
| `0x701F1` | `c_lam_dly_adapt_cattemp_min` | `71` (~251 °C) | VF: `255` (off) | Min `0xE45D` for rear-O2 trim |
| `0x70269` | `c_lam_dly_adapt_p_rpm_lo` | `19` (608 rpm) | VF: `250` (off) | Min rpm/32 for rear-O2 P trim `+0x50` |
| `0x70634` | `c_lam_dly_adapt_p_load_lo` | `0` | VF: `28309` (off) | Min load for rear-O2 P trim `+0x50` |
| `0x70952` / `0x70954` | `c_lam_dly_adapt_i_max/min` | `±5120` | VF: `0` (off) | Rear-O2 I delay-trim clamp |
| `0x751AD` / `0x77C60` / `0x77C79` | cold-hold LTFT multipliers | all flat `255` | data identical; shared axis `0x70D9E`/`0x71374` differs in XA/WA | 1.0× unattenuated LTFT when cold |
| `0x703AB` / `0x703AC` | `c_lam_ltft_cool_min` / `iat_max` | `171` (80.25 °C) / `164` (75 °C) | identical | LTFT learning temperature window |
| `0x7095A` / `0x7095C` | `c_lam_ltft_add_max/min` | `+93` / `-95` ticks | identical | Idle additive LTFT clamp (~±0.5 ms) |
| `0x7095E` / `0x70960` | `c_lam_ltft_mul_max/min` | `±7864` (±12.00%) | identical | Multiplicative LTFT clamp |
| `0x705E8` | `c_lam_fc_cl_dly` | `1` (10 ms) | identical | Post-FC closed-loop re-enable delay |
| `0x701E9` | `c_lam_cl_rpm_min` | `17` (544 rpm) | identical | Min rpm for closed loop |
| `0x7028E` | `c_lam_overrun_lean_rpm` | `255` (8160 rpm) | identical | Disables overrun lean-only clamp |
| `0x70323/324/325` | `c_lam_ol_timeout_*` | `100` (10.0 s) | identical | Max OL timeout when both O2 lean |
| `0x7083A` / `0x70840` | `c_o2_up_lean/rich_thr` | `61` (298 mV) / `123` (601 mV) | identical | Narrowband switching thresholds |
| `0x7072C` / `0x7072E` | idle delay lean/rich | `0` (10 ms) / `4096` (90 ms) | identical | Idle switching delay |
| `0x70924` / `0x70926` | init swing hi/lo clamp | `+6554` (+10%) / `-3277` (-5%) | identical | First-swing PI limits (`0xFDB6.7`) |
| `0x70928` / `0x7092A` | `c_lam_trim_mon_rich/lean` | `+5897` (+9%) / `-6554` (-10%) | identical | `lam_trim_mon` (`0c9eb0`) thresholds |
| `0x70922` | `c_evap_purge_jump_max` | `3277` (5.0%) | identical | Max purge step `0xD024` added to PI |
| `0x7CA24` / `0x7CA2C` | PI rich / lean clamp | `49152` (+25%) / `26214..16384` (-10..-25%) | WA differs on `0x7CA2C` | Dynamic PI clamp limits |
| `0x76EAE` / `0x71D5C` | PL lean P-jump / rear O2 P-ofs | see §2.3/2.5 | WA differs only | Z18XER-only differences |
| `0x77BF2` / `0x77BF8` | warm-ready `0xCB58` | flat `88` | identical | Immediately satisfied |
| `0x71B5C` / `0x735CE` | cat purge enrich / target | all `0` | identical | Disabled in SA58300A |
| `0x7512F` (`0x925EA`) | `m_thr_pedal_fl_enrich` | flat `243` (95.3%) | identical | Full-load enrich pedal threshold |

*(Note: the map pack attributes `0x70160` to `0d7a80`, which is a false positive from struct offset `mov [r12+#0x160], r13`.)*

## 5. Key questions, drive data & implications

### Q1 — Closed-loop & adaptation structure
Fully mapped above (§2.3–2.5). One notable asymmetry: at idle and light load, switching delays are heavily rich-biased (`75–90 ms` hold after seeing rich vs `0–10 ms` after seeing lean), while P-jumps (`~2%`) and idle I-ramp (`1.22%/s`) are symmetric. Combined `LTFT + STFT` is capped at `±25%` warm, with part-load LTFT clamped to `±12.0%` (`±7864`).

### Q2 — Tip-in, lift-off, return from fuel cut, and uneven idle/low-load torque
- **Tip-in (below 95.3% pedal):** Closed loop stays **ON** (no tip-in open-loop flag in `0da456`). Because `0xE6B4` (transient wall-film fuel, [note 27](27_fuel_transient.md)) adds up to +28% unscaled fuel while `0xD6DF` jumps, the narrowband controller keeps cycling with ~2% P-jumps and a small delay change across the rpm×load maps. A **lean spike** at tip-in will drive `+0x40` up at `1–7%/s` + `~2%` P-jump.
- **Lift-off (no fuel cut):** Closed loop stays **ON** unless `0xFD7A.9` (min-fuel floor `188` ticks) clamps `+0x40` to lean-only. (`0x7028E = 255` disables the overrun rpm gate.)
- **Return from fuel cut:** `0x705E8 = 1` (**10 ms**) means closed loop re-enables on the very next task pass after `0xFDBE.5` clears — faster than exhaust gas even travels from cylinder to O2 sensor! While in fuel cut, `0xC347A` zeroes `+0x40..+0x44`, and `0xFDB6.7` restricts the first swing to **`[-5%, +10%]`**. So right after return from fuel cut, the upstream O2 still reads residual air (lean) and CL immediately jumps `+2%` and integrates up toward `+10%` until rich gas reaches the sensor.
- **Could lambda cause uneven torque at idle/low load?** The switching PI ripple alone is `±2%` around stoich (normal narrowband cycling). **However**, when **LTFT is pinned near `+12%` and STFT swings sharply** (see Q4 below), total mixture swings can hit **+21%** and then rapidly drop back — much larger than normal cycling.

### Q3 — LPG interaction vs petrol-only driveability (data from `2026-12-19_1725_v2` & `1842_v2`)
Because `0x751AD`/`0x77C60`/`0x77C79` are flat `255` (`1.0×`), **every trim learned warm on LPG is applied 100% unchanged during cold petrol warm-up**.
However, checking warm (`ECT ≥ 80 °C`) Mode 01 PID `0x06`/`0x07` across the two drives shows the **+10% lean trim is NOT just an LPG mismatch**:

| Drive / fuel segment | nS / nL | LTFT mean (==11.7% frac) | STFT (nz) mean ± sd | Net trim (nz) mean |
|---|---|---|---|---|
| `1725_v2` **LPG1** (17:39–18:05:48) | 1949 / 1922 | **+10.34%** (36%) | -2.22% ± 4.60% | **+8.73%** |
| `1725_v2` **Petrol** (18:05:48–18:29:05) | 132 / 68 | **+9.87%** (7%) | -0.90% ± 5.36% | **+9.26%** |
| `1725_v2` **LPG2** (18:29:05–18:35) | 84 / 81 | **+10.40%** (0%) | +4.34% ± 3.87% | **+15.28%** |
| `1842_v2` warm idle (`650–950`, `ped=0`) | 277 / 358 | **+9.19%** (max 10.9%) | -0.49% | **+8.70%** |
| `1842_v2` warm `1500–2500 rpm` | 239 / 340 | **+7.84%** (max 11.7%) | -3.73% | **+4.11%** |

Even across **21 full minutes of petrol driving** (`18:05:48–18:26:48`, 3-minute bins: `+6.1%, +13.6%, +10.5%, +9.0%, +8.7%, +6.7%, +9.5%`), the net trim on petrol stayed around **`+9%`** instead of dropping to `0%`! And in both drives, **LTFT is highest at low rpm/idle** (`+11.01%` / `+9.19%`) and **lowest at ≥ 2500 rpm** (`+8.49%` / `+7.96%`, with STFT pulling `-2.8%..-3.7%` back out).
That pattern (**large positive trim at idle/low load shrinking as rpm/airflow rises**) is the classic signature of a **small unmetered air leak (vacuum/PCV/intake gasket)** or **weak fuel delivery/injector offset**, which acts identically on both petrol and LPG — matching the owner's report that the driveability complaints are the same on both fuels. (Wait: the Zavoli LPG controller's own trim multiplier can still stack on top of this, e.g. `LPG2` STFT `+4.3%`.)

**Correction 2026-12-22: an air leak is not confirmed, and the paragraph above leans on it too much.**
- Steady warm samples from ten drives on LPG give a net trim of +10.5% at idle, +6.1, +8.7 and +11.6% as indicated power (a proxy for
  airflow) rises. It does not shrink steadily. The 4-minute stock petrol log of 2026-12-07 gives +9.4% and +11.1% at medium airflow (44 and
  32 samples). Too few steady petrol samples exist elsewhere.
- The charge model is corrected towards measured MAP (note 29 §2.2). Extra air behind the throttle raises MAP and is largely accounted for,
  so a leak alone need not leave a steady lean trim. It should instead show up in the air-path terms `0xD752` (learned area offset) and
  `0xD6FA` (area PI). A leak should push both positive at idle. Neither has been read on this car.
- Still open: fuel pressure or injector flow, an exhaust leak ahead of the front O2 sensor or a biased sensor, MAP or volumetric
  efficiency error, purge valve, and a leak. A shared cause fits both fuels, but the LPG controller follows the petrol pulses.
**Update 2026-12-27 (Dec 23–26 RAM-logged drives & `ECN 017011` root cause):**
Across 16 `$23`-logged drives (over 5 hours with `0xF464` STFT, `0xF470` LTFT, `0xF47A` idle additive, `0xFDB6`, and `0xD176` EVAP fuel) plus VAUX-COM O2/MAP traces:
- **`ECN 017011` (`P0170-11` Lean Exhaust) is caused by the LPG installation:**
  1. **Warm-up lean wall (`63–88 °C`):** Every cold-start recording (`12-19_1725`, `12-21_1954`, `12-26_1515`, `12-26_1608`, `12-26_1822`) leaps to **`+17–20%` median** right after LPG switchover (`~63 °C`) and hits the **`+25.0%` clamp (`0xFDB6.3`)** — staying `+16–19%` right across the `84.75 °C` P0170 enable floor. In `1515_v8` (`t = 302.8 s`, steady `1930–2320 rpm / 66–68 Nm`), trim jumped from `+3%` (petrol) to `+25.0%` clamped in 1 s when Zavoli switched over. All 15 real `0xFDB6.3` clamp samples and 97% of `≥ +21%` spikes happened on LPG (`0` on steady petrol).
  2. **Warm LPG map is too lean under load:** In `2026-12-26_1608_v9` (65 min, 4 clean petrol & 4 clean LPG blocks, warm `≥ 88 °C`, >15 s post-switch), **LPG** ran flat **`+11.2%` idle / `+10.2%` light / `+11.3%` cruise / `+12.1%` pull / `+11.8%` high load** (`n = 1,027`), while **petrol** in the same drive ran **`+9.3%` idle / `+7.7%` light / `+4.7%` cruise / `+3.3%` pull / `+3.8%` high load** (`n = 833`, matching Dec 7 stock petrol `+10.9% → +3.9%`). Every Petrol → LPG switch jumped total trim by `+4.5%` to `+8.7%`. Low LPG tank pressure added more lean bias at high load (`+15.5%` pre-refill `1822_v10` vs `+9.7%` post-refill `1841_v10`).
  3. **Multi-day LTFT drift:** Extended petrol running (Dec 23 `1814_v4`) dropped `LTFT` to **`+4.6%`** (flat `+3.4–5.3%` across all loads); returning to LPG marched `LTFT` monotonically back to the **`+12.0%` ceiling** (`+4.7% → +5.5% → +9.4% → +10.4% → +11.4% → +12.0%`).
- **O2 sensors, EVAP purge, and major intake leak ruled out for `017011`:**
  - Front O2 (B1S1) switches crisply (`59–840 mV`, `~0.68` crossings/s, `0.000 V` on fuel cut in `petrol_fueltrim.jsonl` and VAUX-COM `00009`/`00010`/`00026`), rear O2 steady `762–801 mV` in `00009`, zero O2/heater DTCs.
  - Warm idle MAP is a textbook **`28–31 kPa`** (VAUX-COM `00009`/`00010`/`00026`), `0xF47A` idle additive LTFT stayed tiny (`-0.03` to `+0.09 ms`, vs `±0.50 ms` clamp), and EVAP purge (`0xD176` `0` vs `> 0`) changed trim by `< 1%`.
- **Remaining open secondary item:** petrol itself still shows a mild `+3–5%` load / `+4–9%` idle baseline (small petrol injector/rail-pressure bias vs tiny air/exhaust leak; log `0xD752` learned throttle-area offset on warm petrol via `ecudash` Fuel & leak page to separate them).
- **Settled petrol + warm LPG confirmation (2026-12-30, `2026-12-30_0159_v10` & `0238_v10` after ~250–300 km on petrol):**
  - **Settled petrol trims:** `LTFT` Cell 0 (`1500–2500 lo/mid`) = **`+1.17%`**, Cell 3 (`3000–4200 lo/mid`) = **`-0.64%`**, `0xD752` (`air_adapt_add`) = **`-104`** (negative → **no significant intake vacuum leak**!), idle additive `0xF47A` = **`+0.117 ms`** (`+6.1%` on `1.95 ms` idle pulse, `<1/4` of `±0.50 ms` clamp — mild petrol injector dead-time/deposit offset). High-load Cells 1 (`+5.53%`) and 2 (`+10.91%`) still held stale LPG carryover, proven immediately when easing off WOT into closed loop drove `STFT = -6.4%..-11.8%` so `STFT + LTFT` stayed **`-0.9%..+3.4%`** across all loads (misfires `[1,1,1,1]`, `P0170-11` fading in slot 0 with 30/40 clean warm-up trips remaining).
  - **Same-drive warm (`≥ 88 °C`) Petrol vs. LPG (`0238_v10`):** Petrol ran **`+0.6%..+2.1%`** multiplicative across idle/light/cruise/pull/high load, while switching to warm LPG immediately jumped `STFT` to **`+14.8%..+18.5%`** (`STFT + LTFT = +16.3%..+19.8%` lean) — confirming warm LPG is **`~14–16%` too lean** (check reducer pressure under load + enrich Zavoli gas map & cold-gas temp compensation).

### Q4 — Rough idle at `17:41:10` in `2026-12-19_1725_v2` and recommended `$23` reads
At `17:41:06–17:41:12` (just after LPG engaged at `17:39:02`, **LPG**):
- **ECT (`PID 05`) was `76–78 °C`** (below the `80.25 °C` LTFT learning threshold `0x703AB`, so LTFT was **frozen**!).
- **LTFT (`PID 07`, i.e. `0xF470` Cell 0)** was pinned at **`+11.7%`** (the `+12.0%` clamp).
- Right after a brief rev blip (`1559 rpm` at `17:41:06`), rpm dipped to **`724 rpm`** (`17:41:09`) while **STFT (`PID 06`) climbed from `+1.6%` to `+8.6% → +9.4%`** (total **`LTFT + STFT = +20.3% to +21.1%`**, close to the `+25.0%` total cap!).
- So contrary to the owner's spoken guess (*"the LPG adds a bit more fuel"*), the engine was **severely lean** at that moment — requesting `+21%` extra fuel. Because `PID 07` hides `0xF47A` (idle additive trim), read these via read-only GMLAN `$23` on the next drive:

| RAM addr | Size / type | What it tells you |
|---|---|---|
| `0xF47A` | `s16` | **Idle additive LTFT** (5.333 µs ticks, clamp `-95..+93`) — completely invisible on OBD PID `0x07`! |
| `0xF472`..`0xF478` | 4× `s16` | **Individual multiplicative LTFT cells 0–3** (`±7864 = ±12%`) — tells you whether only low-rpm/low-load Cell 0 is pegged (vacuum leak) or all 4 cells are high (fuel pressure/MAF/global bias) |
| `0xF464` | `s16` | **Live STFT** (100 Hz capable, no OBD quantization or `0x80` blanking) |
| `0xF482` | `u16` | **Total multiplicative lambda factor** actually applied in `0d5f32` (`0x8000 = 1.0`) |
| `0xF4CA` / `0xF4F8` | 2× `u16` | **Upstream / downstream O2 ADC** (`5 V/1024`) |
| `0xF4A8` | `s16` | **Rear-O2 delay-asymmetry trim** (`+0x50 + +0x54`) |
| `0xFDB6` | `u16` | **Closed-loop flags** (`.0` CL active, `.1` LTFT learn en, `.2` `-25%` rich-exhaust clamp [P0170-12], `.3` `+25%` lean-exhaust clamp [P0170-11], `.7` init swing) |
| `0xD024` / `0xD176` | 2× `u16` | **Evap purge jump / purge vapour subtracted per stroke** |
| `0xE6B4` / `0xCC74` | `s16` / `u16` | **Transient wall-film fuel / base fuel** (`5.333 µs` ticks) |

### Implications for calibration
- Do not adjust lambda clamps or `0x705E8` to mask a `+10%` base trim offset: first confirm via `$23` (`0xF47A`, `0xF472..0xF478`) and a smoke/vacuum check whether the idle-heavy lean trim is a physical air leak.
- No Level-2/Level-3 checksums are touched by W7 calibrations alone, but `0x703AB`/`0x7095E..60`/`0x7CA24..2C` directly affect emissions diagnostics (P0170/P0169 in `0c36f8`/`0c9eb0`). Nothing here is gear-specific.

## 6. Open questions

1. **Secondary `+3–9%` petrol baseline (after LPG is retuned)** — the `+11–25%` lean trims and `ECN 017011` are resolved as LPG calibration/warm-up error (see §5 Q3 2026-12-27 update); `0xF47A` is near zero (`-0.03..+0.09 ms`) and warm idle MAP is `28–31 kPa`. Reading `0xD752` (`air_adapt_add`) and `0xF472..0xF478` on warm petrol (`ecudash` Fuel & leak page) will separate a small unmetered air leak from petrol fuel-pressure / injector offset.
2. **Exact unit/scaling of `0x7091E` (`1966`) and `0x70526` (`19661`)** in `evap_canister_load_est` (`0abc5e`/`0ac172`) — read `0abc5e` / `0ac172` completely (W4/evap scope).
3. **Why `PID 06` reported `0.0%` for 14–17% of frames** — confirm via `$23` `0xFDB6` + `0xFDBE` whether those were all fuel cuts or if `0xFD80.9` / `0xFDC2.10/.14` also fired.
4. **Caller of `0da580` (`lam_adapt_reset`)** — unreferenced in Ghidra; likely invoked via a diagnostic/table pointer (check `0x90xxx` tables if ever needed).
