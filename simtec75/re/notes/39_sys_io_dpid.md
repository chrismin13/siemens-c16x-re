# 39 — DPID / Diagnostics, System, NVM, I/O, CAN, Crank, A/C, Immobiliser & Unidentified Calibration Bytes (Package W13)

Worker `gapw13` (2026-12-20). Companion symbol file: [34_sys_io_dpid.tsv](../symbols/34_sys_io_dpid.tsv).

## 1. What the package covers

- **DPID layout & GMLAN diagnostics:** `diag_pid_read` (`0cc570`, 16 unnamed cal items), `diag_scale_load_obd` (`0cdd4e`),
  `diag_scale_temp_obd` (`0cdd1a`), `diag_svc_aa` (`0b8836`), `diag_dpid_builder` (`0b8d00`), `diag_a9_task` (`0d90fc`),
  `diag_svc_23_read_mem` (`0da2b8`), `diag_devctl_stop_all` (`0b908a`), `diag_comm_enable` (`0addaa`), and the remaining
  low-confidence `diag_*` stubs/confirmations (`0ad5b6`, `0ad5c0`, `0ad5c6`, `0ad724`, `0ad7fa`).
- **System / Starter / Battery / After-run / Segment dispatcher:** `sys_battery_voltage_task` (`0d5062`, settling W3's
  `0x71D3C` open question + verifying `0xF6EC` = coil dwell), `sys_ubatt_coil_init` (`0dc7a6`), `sys_starter_kl15_on`
  (`0ce322`), `sys_starter_boot_init` (`0ce338`), `sys_starter_ctrl_task` (`0ce35c`), `sys_start_conditions` (`0d5234`),
  `sys_powerdown_reset` (`0d4ef4`), `sys_queue_start_tasks` (`0d5812`).
- **NVM / cal-RAM overlay:** `nvm_calram_init/patch_check/writeback/copy/patch_restore` (`09b318`–`09b46c`),
  `nvm_write_cur_word` (`0e0544`, open question from `notes/13_0dc.md`), `nvm_flash_erase` (`0dfa60`), and the 25
  low-confidence `nvm_load_*`/`nvm_store_*` functions (`0dd60a`–`0df77e`).
- **Crank, I/O, CAN, A/C, Immobiliser:** `crk_sensor_monitor` (`0b30ac`), `crk_highrpm_alternate` (`0b2c34`),
  `io_gen_lamp_check_init/check` (`0b4f8e`/`0b4fa6`), `io_p8_2_rpm_switch` (`0d54ba`), `io_odrvA/B_cfg_check1/2`
  (`094e96`–`095b18`), `io_isr_cc10` (`09fff0`), `crk_isr_t5_stall` (`09dd34`), `can_drv_*`/`can2_*` (`098d26`–`09be14`),
  `can_flag_fd36_67` (`0aff44`), `can_tx_status_update` (`0b015c`), `can_rx_wheel_speed` (`0b293e`), `ac_restart_delay`
  (`0aef9e`), `ac_relay_set` (`0aefc6`), `ac_torque_load` (`0d227c`), `imm_startup_check` (`0b0fee`).
- **Calibration cleanup:** all 44 `Unidentified bytes`, 2 unnamed `Unknown subsystem`, and 5 unnamed `Header and checksums`
  items in `ecu/simtec75/mappack/simtec75_O7583.json`. No Level-3 watchdog Q/A items were touched or renamed.
- **Explicitly deferred (cross-refs only):** `sys_ols_task_1s` (`0cba82`) and `sys_trans_mode_from_config` (`0d3cdc`) to W10;
  `sys_cal_copy_f6b8` (`0d4d3e`) to W2.

---

## 2. How it works

### 2.1 GMLAN diagnostics, static DPID table (`0x915F6`), and `$2C`

- **Service dispatch table (`0x919DA`, 26 entries × 8 B):** verified directly in `O758301C.BIN`. Services are
  `04, 1A, 10, 12, 20, 23, 27, 28, 34, 36, 3B, 3E, A2, A5, A9, AA, AE, 01–03, 06–09, 31, 3D`. **`$2C`
  (DynamicallyDefineMessage) is NOT in the table**, so `diag_service_dispatch` (`0ad206`) returns **NRC `0x11`
  (ServiceNotSupported)**. There are no dynamic DPIDs on `O758301C`.
- **`$AA` handler [0b8836](../decomp/0b8836.c) & builder [0b8d00](../decomp/0b8d00.c):**
  - `AA 00` stops all periodic DPIDs; `AA 00 <dpid...>` removes specific DPIDs.
  - `AA 01 <dpid...>` queues up to 20 one-shot DPIDs into `0xC8CB[]`.
  - `AA 02 <dpid...>` adds to the slow list (100 × 10 ms = **1 Hz**), filling `0xC8B8[16]` from index `15` down (`0xC8C9`).
  - `AA 04 <dpid...>` adds to the fast list (10 × 10 ms = **10 Hz**), filling `0xC8B8[16]` from index `0` up (`0xC8C8`).
  - Total simultaneous periodic slots = **16** (shared by slow + fast). Unknown DPID → NRC `0x31`. Invalid rate/length →
    NRC `0x12`. Periodic requests emit **no positive response**; frames transmit on CAN **`0x5E8`** (`DPID#` + 7 bytes),
    up to **4 frames per 10 ms** tick from ring `0xD0D3[4][8]`.
- **Complete static DPID table (`0x915F6`, 25 DPIDs terminated by `0xFF`):**
  Every PID is dispatched by [0cc570](../decomp/0cc570.c) (`diag_pid_read`). Multi-byte values are big-endian.
  DPIDs `02–05, 10–1A` were already documented in [05_0aa.md](05_0aa.md) §0.2; **newly decoded DPIDs `01, 1B, 30–33, 35–38`**
  and **important points** are bolded below:

  | DPID | Bytes | PID | RAM / Source | Width | Scaling / Meaning |
  |---|---|---|---|---|---|
  | **01** | 1–2 | `1905` | `0xE67E` | u16 | `v_config_word` (DID `0x2E` coding word) |
  | **01** | 3–4 | `1906` | `0xD154` | u16 | `v_can_netcfg` (NVM `+0xA2`: TCM/ABS/etc.) |
  | **01** | 5 | `E1FF` | — | u8 | `00` |
  | **01** | 6 | `1940` | `0xFD48.8` | u8 | bit 1 = `0xFD48.8` |
  | **01** | 7 | `190A` | `0x3D00`, flags | u8 | b0 boot `0x3D00 != 0xFF`, b1 `0xFD74.6`, b2 `0xFD36.12`, b3 `0xFD48.6`, b5 `0xFD48.7`, b7 `0xE49E.7` |
  | 02 | 1–4,6–7 | `1907,1908,193E,193F,1915,2021` | `0xCC9E/9D/9C/9B`, bits, `0xC7C0` | u8 | Imm bytes, filler `00` at b5, cruise bits, cruise state (`05_0aa.md`) |
  | 03 | 1–7 | `190B,1915,1913,1914,193A,193B,193C` | `0xC806`, bits, `0xFD9A` lo, bits, `0xCA78,0xCB28,0xC7E2` | u8 | Fan, cruise bits, A/C flags, CAN/status bits, switches |
  | 04 | 1–7 | `190C..1912` | flags, `0xCAE1`, limp `0xC804` | u8 | **b1 bit4** `!(FDBE.0\|FDBE.1)`; **b2 bit0** `FD3E.12` (idle-eligible); **b2 bit3** & **b3 bit3** `FDBE.5` (fuel cut); **b2 bit4** `0xE6B4 > 0`; **b2 bit7** `0xD3EA == 2` |
  | 05 | 1–7 | `1934..1939,193B` | `0xCB23..0xCB29` | u8 | OLS/oil task block (`0cba82`, W10) |
  | 10 | 1–7 | `1916,000C,1917,1192,1918,000D` | `0xCD3A,0xE15A,0xE180,0xE16A,0xD180,0xCBC6` | u8/u16 | U_batt 0.1 V, rpm×4, idle/base target ÷12.5, idle target ÷12.5, accel s8, speed km/h |
  | 11 | 1–7 | `1919,0005,191A,000F,191B,1144,1928` | `0xCB52,0xCB53,0xCB4E,0xCB50,0xCB44,0xF996,0xC74D` | u8 | Temps (OBD °C = A−40), ADC mux2, A/C pressure |
  | 12 | 1–5 | `191C,0010,191E,000B` | `0xF9B2,0xD6D0,0xE0DC,0xE0DA` | u8/u16 | ADC ch12, MAF (0), MAP raw/kPa (b6–7 = `00`) |
  | **13** | 1–3 | `12BD,12BC,191F` | `0xE43E>>2,0xE440>>2,cal 0x703F4` | u8 | APP1, APP2, const |
  | **13** | **4** | **`E1FF`** | — | u8 | **always `00` (NOT `0xCB35`!)** |
  | **13** | **5** | **`1920`** | **`0xCB35`** | u8 | **processed pedal byte 0..255 = 0..100 %** (`0cd660: movb [r9],0xcb35`; b6–7 = `00`) |
  | 14 | 1–7 | `12BA,12B9,1921,1922,0011,1923,193D` | `0xD0C6,0xD0C8,0xE48E,0xE490,0xD0C6,0xD0A1,0xE0AE` | u8 | TPS1/2, learned stops, TPS1 dup, adapt status, `0xE0AE` |
  | 15 | 1–7 | `119B,114B,1924,1170,E1FF,1155,1339` | `0,0,0,0xD070>>7,0,0xD33A>>1,0xD341` | u8 | EVAP duty `0xD070>>7`, `0xD33A>>1` (gated by `0x704E1`), `0xD341` |
  | **16** | **1** | **`1925`** | **`0xF6EC`** | u8 | **`0xF6EC * 0x0DA7 >> 16` sat [0..255] = COIL DWELL** (NOT injector dead time! Verified in `0d5062`/`0dc7a6`) |
  | 16 | 2–7 | `1926,000E,2025,2026` | `0xCC74,0xC906,0xCFF2,0xCFF2-0xE4EA` | u8/u16 | Base petrol qty, spark adv, actual torque `0x320+(0xCFF2>>3)`, actual − capped target |
  | 17 | 1–7 | `1379,E1FF×2,2024,2020,E1FF` | `0xF95C,0xD17E/7F,cal 0x7017B` | u16/u8 | `0xF95C`, crank err delta, const |
  | 18 | 1–4 | `137B..137E` | `0xCA5A,0xCA5D,0xCA5B,0xCA5C` | u8 | CAN signed offsets (b5–7 = `00`) |
  | 19 | 1–4 | `201E,E1FF,192C,192D` | `0xF464,0,0xF9C8>>2,0xF9C4>>2` | u8 | STFT (OBD 06), ADC ch1, ADC ch3 (b5–7 = `00`) |
  | 1A | 1–7 | `1933,1901,1902` | `0xE6D6/60,0xE6A6:E6A8>>3,0xD1F6*6` | u8/u24 | Minutes since start, odometer km, operating time min |
  | **1B** | 1 | `0005` | `0xCB53` | u8 | Coolant temp (`A−40 °C`, via `0cdd1a`) |
  | **1B** | 2 | `2001` | `0xCB5C` | u8 | `v_ect2` radiator-outlet coolant temp (`A−40 °C`, via `0cdd1a`) |
  | **1B** | 3 | `E1FF` | — | u8 | `00` |
  | **1B** | 4 | `2003` | `0xC7FA` | u8 | `v_thst_target` thermostat target coolant temp (`A−40 °C`, via `0cdd1a`) |
  | **1B** | 5 | `2004` | `0xD1C0>>8` | u8 | `v_thst_duty` thermostat heater duty (0..255 ≈ 0..100 %) |
  | **1B** | 6 | `E1FF` | — | u8 | `00` |
  | **1B** | 7 | `2006` | `0xC7FB` | u8 | `v_thst_state` thermostat control state 0..5 |
  | **30** | 1–2 | `E21E` | `0xD384` | u16 | `v_idle_adapt_0` (idle torque adapt, A/C off default) |
  | **30** | 3–4 | `E21F` | `0xD388` | u16 | `v_idle_adapt_2` (idle torque adapt, A/C off `0xFDC4.6`) |
  | **30** | 5–6 | `E220` | `0xD38A` | u16 | `v_idle_adapt_ac_f` (filtered A/C-on idle adapt; b7 = `00`) |
  | **31** | 1–2 | `E221` | `0xF47A` | s16 | `v_lam_ltft_add` idle additive LTFT (5.333 µs ticks, −95..+93) |
  | **31** | 3–4 | `E222` | `0xF470` | s16 | `v_lam_ltft_mul` blended multiplicative LTFT (±7864 = ±12 %) |
  | **31** | 5–6 | `E223` | `0xF464` | s16 | `v_lam_stft` short-term fuel trim (±16384 = ±25 %) |
  | **31** | 7 | `E124` | `0xCC0D` | u8 | `v_lam_cmd` fuel/air ratio byte |
  | **32** | 1–2 | `F116,F117` | `0xE49E` | u16 | `v_thr_adapt_flags` (hi, lo) throttle adaptation status/abort reasons |
  | **32** | 3 | `E126` | `0xD0BC>>6` | u8 | `v_thr_angle` actual throttle angle (`>> 6`) |
  | **32** | 4–7 | `E12C..E12F` | `0xD362,0xD368,0xD364,0xD366` | u8 | Per-cylinder filtered coil feedback time `>> 3` (clamped 0..255) |
  | **33** | 1 | `E229` | `0xC7BB` | u8 | `v_crk_err_weight` P0335 crank tooth error weight |
  | **33** | 2–3 | `E22A` | `0xF750` | u16 | `v_crk_sync_err` last sync-loss reason / error counts |
  | **33** | 4–5 | `E22B` | `0xF72E` | u16 | `crk_isr_caprel` counter/word (b6–7 = `00`) |
  | **35** | 1–2 | `2266` | `0xE10C` | u16 | `v_misf_emiss_peak_dc` scaled `*100000/2000` (1000-rev misfire peak) |
  | **35** | 3–4 | `2267` | `0xE10A` | u16 | `v_misf_cat_peak_dc` scaled `*100000/1624` (200-rev misfire peak; b5–7 = `00`) |
  | **36** | 1–2 | `7200,7201` | `0xD4EC,0xD4ED` | u8 | Intake cam end-stop learn/adapt bytes (`0beaf2`) |
  | **36** | 3–4 | `7202,7203` | `0xD620,0xD621` | u8 | Exhaust cam end-stop learn/adapt bytes (`0beaf2`) |
  | **36** | 5–6 | `7208,7209` | `0xD4DC,0xD610` | u8 | Intake / exhaust cam end-stop learn state 0..5 (`0beaf2`; b7 = `00`) |
  | **37** | **1** | **`7206`** | **`0xD41E`** | u8 | **Intake cam filtered position (`v_cam_in_pos_filt`)** |
  | **37** | **2** | **`7207`** | **`0xD552`** | u8 | **Exhaust cam filtered position (`v_cam_ex_pos_filt`)** |
  | **37** | 3–4 | `7204` | `0xD416` | u16 | Intake cam struct `+0x0A` diag word (`0bf678`) |
  | **37** | 5–6 | `7205` | `0xD54A` | u16 | Exhaust cam struct `+0x0A` diag word (`0bf6a0`) |
  | **37** | 7 | `7303` | `0xD3EA` | u8 | `v_cam_ctrl_state` cam control release state |
  | **38** | 1 | `F120` | `0xFD52.13` | u8 | bit 0 = `0xFD52.13` (`v_lam_oil_flags` bit 13; b2–7 = `00`) |

- **Answers for `notes/11_tq.md` §9 priority RAM variables:**
  - `0xCB35` (pedal byte): **DPID `0x13` byte 5** (NOT byte 4, which is `E1FF` = `00`).
  - Cam angles (`0xD41E`, `0xD552`): **DPID `0x37` bytes 1 & 2** (plus `0xD3EA` in byte 7, learn states in DPID `0x36`).
  - `0xCC01` / `0xFDBE` (engine state): **not exposed as a byte** in any static DPID or PID; only individual bits appear in DPID `0x04` (`FDBE.0|.1` inverted, `FDBE.5`, `FD3E.12`).
  - `0xE4D6` (anti-stall floor), `0xE588` (indicated torque target), `0xE648` (filtered loss), `0xE4CC` (max torque), `0xCB19` (modelled oil temp): **NOT exposed** in any static DPID or PID. `0xE6B4` appears only as `> 0` in DPID `0x04` b2 bit 4.
- **`$23` fast live logging recipe (replacing missing `$2C`):**
  `diag_svc_23_read_mem` ([0da2b8](../decomp/0da2b8.c)) requires an exact **6-byte** request `23 A2 A1 A0 S1 S0` (`S0` = 1..251, `S1` ignored). **No security access** is needed for RAM `0x0C000–0x0CC80` and `0x0CCFC–0x0FFFF`. Round-trip is ~50 ms (pause `$AA` bursts during multi-frame replies; use Flow Control `STmin = 10 ms`):
  - **Torque block (1 read, 192 B):** `23 00 E4 CC 00 C0` → returns `0xE4CC` (max tq), `0xE4D6` (anti-stall floor), `0xE4E6` (target), `0xE4EA` (capped target), `0xE588` (indicated damped), `0xE58A` (net damped) simultaneously (LE u16/s16).
  - **Engine state + flags (1 read, 4 B / 2 B):** `23 00 CC 01 00 01` (`0xCC01`) and `23 00 FD BE 00 02` (`0xFDBE`).
  - **Loss + oil + `0xE6B4`:** `23 00 E6 46 00 70` (112 B: `0xE646..0xE6B5`, covers `0xE648` and `0xE6B4`) and `23 00 CB 19 00 01` (`0xCB19`).
  - **Low-latency alternative for cam/pedal/rpm/actual tq:** keep `$AA 04 10 13 14 16 37` (5 DPIDs = 10 Hz, no ISO-TP overhead).

### 2.2 `sys_battery_voltage_task` (`0d5062`) → `0c4c08` → `0x71D3C` (W3 open question settled!)

From [0d5062](../decomp/0d5062.c) (`0d5098–0d510a`), [0c4c08](../decomp/0c4c08.c) (`0c4c08–0c4c14`), and [0c5acc](../decomp/0c5acc.c):
1. At `0d5098`, if **`0xFD8A.15 == 0`** (normal running), `0d50a8` calls `lib_axis_set_a_u8(0x0C27, 0x1C, v_ubatt)`, setting global split-axis A (`0xCC45`/`0xE780`) to **`v_ubatt` (`0xCD3A`) on the 8-point axis `0x70C27` = `[69, 78, 88, 98, 108, 118, 137, 157]` (6.9–15.7 V)**.
2. `0d50b4` reads `0x71E04` (8×u16 main coil dwell) + `0x700A8` → `0xF6EC`; `0d50ce` reads `0x733ED` (8×u8) `<< 3` → `0xF6C0`; `0d50fc` reads `0x71E14` (8×u16 cold/start coil dwell) → `0xF6F0`. (Confirmed: `0xF6EC` is **coil dwell**, matching `0dc7a6`.)
3. `0d510a` calls `air_model_10ms_gains` (`0c4c08`), which calls `air_model_flags_10ms` (`0c5acc`). **`0c5acc` makes zero axis calls.**
4. `0c4c14` immediately calls `lib_split1d_u16(0x1D3C, 0x1C)` — **so it uses `0xCC45`/`0xE780` left over from `v_ubatt` (`0..7`)!**
5. **BUG FOUND (out-of-bounds spill into `0x71D44`):** `0x71D3C` contains only **4 words** (`0x71D3C..0x71D43`: `SA = [6210, 5715, 5217, 4969]`, `WA = [4687, 4313, 3937, 3750]`, exact ratios `1.25 : 1.15 : 1.05 : 1.00` in both files!). At normal battery voltage (`≥ 10.8 V`, axis index **`4..7`**), `0c4c14` reads **`0x71D44..0x71D4B`** (`32753, 32758, 32765, 32766` — the first 4 words of `lam_adapt_mult_calc`'s 12-word table at `0x71D44`!). So at normal voltage `v_air_dt_seg >> 1` is divided by `~32765` instead of `4969` (~6.6× smaller ratio → slower MAF/flow filter `k` in `0xD74A`), and if `0xFD8A.15 == 1` it uses whatever stale axis A was left behind earlier!
6. **`0xCA83` / `0x77026`:** verified **not read anywhere in W13's scope** (only written in `0c5c16` and read in `0cfb1e`).

### 2.3 Starter, 1 s after-run/soak task, crank-segment dispatcher, power-down

- **`sys_starter_ctrl_task` ([0ce35c](../decomp/0ce35c.c), task `0x70`, 10 ms):** drives starter relay `P7.7`/`0xFDE8.15` (start control on every gearbox + `$AE` device control). Key items: `0x702DD = 22` (P/N delay), `0x702F7 = 100` (1.0 s boot crank-reset latch), **`0x7033D = 100` (1.0 s re-crank inhibit lockout `0xCB3F`)**, `0x7075A = 1` (key-off abort ticks), `0x77173 = [28, 19]` (896/608 rpm cutoff), `0x77175 = [25, 25]` (AT 4-seg 800 rpm cutoff), `0x7D6E0 = [3000, 3000]` (30.0 s max crank), `0x9206E` (`m_starter_delay`, all zeros).
- **`sys_start_conditions` ([0d5234](../decomp/0d5234.c)):** the **1 s system/after-run/soak task**: calls `0d4d3e`, `0c5c16`, `0c4cf2`, `0ce65c`, `0ce8cc`; maintains `v_afterrun_s` (`0xE6DA`) vs map `0x925B4(v_ect)`; on `0xFD7E.13` extends key-off after-run timer `0xF628` up to `0x7073C = 120 s` when `v_ect > 99.8 °C` (`0x70399`) and `v_iat > 30.0 °C` (`0x703BC`); latches **hot-soak flag `0xFDC4.1`** when running and `v_ect > 110.2 °C` (`0x70381`) and `v_iat > 56.2 °C` (`0x703B6`); increments seconds-since-start `0xE6D6` (DPID `1A` b1 = `/60`).
- **`sys_queue_start_tasks` ([0d5812](../decomp/0d5812.c)):** the **crank-segment (180 °CA) task dispatcher** (queues `0x71, 0x29, 0x15, 0x3F, 0, 1, 0x5C, 0x5B, 0x18, 0x16, 0x8C, 0x8D, 2, 3, 0x17`, steps `fuel_cut_pattern` `0bb0dc` — ending mode 2 early when the rpm gradient is ≤ `0x709F0` = −62 (signed, about −2000 rpm/s; corrected 2026-12-23) — decimates task `0xB` via `0xFD3A.9` toggled by `crk_highrpm_alternate` `0b2c34` above `0x70298 = 141` = 4512 rpm, and queues `0x67, 0x37` / `0x36+0x7B, 0xD, 0xA`).
- **`sys_powerdown_reset` ([0d4ef4](../decomp/0d4ef4.c)):** requests WDM shutdown (`09a2be`), calls `097aea`, if `!0xCE0C.0` loads 4-byte reset mask `0x7011F..0x70122` (`00 00 00 00`) into `0xE776/0xE778` and calls `nvm_blk_write` (`0e0022`), calls `nvm_calram_writeback` (`09b334`), waits ~1.87 ms, executes `SRST`.

### 2.4 NVM cal-RAM overlay & `nvm_write_cur_word` (`0e0544`)

- **`nvm_calram_patch_restore` ([09b46c](../decomp/09b46c.c)):** `09b47e: mov r12, #0x88a4` uses **DPP2 (`0x24`) → PROGRAM `0x908A4`**, **NOT** calibration `0x708A4` (`c_cru_overspeed_thr`)! `0x908A4` lists **9 `(ram_addr, len)` records** covering `0xC300..0xC735` (`0x3E6` bytes total), restored from `0x7F004` after checking length `0x7F000` and CRC-16 `0x7F002`.
- **`nvm_calram_writeback` (`09b334`):** compares 12 masked bytes each of cal `0x70010/20/30` with program `0x90068/74/80`, then uses boot service `0x208` if `0xFD84.1/.2` are set.
- **`nvm_write_cur_word` ([0e0544](../decomp/0e0544.c), open question from `notes/13_0dc.md` — SETTLED):** **dead/unreferenced helper** (88 B, `0e0544..0e059b`). Zero `calls 0x0e0544` (`DA 0E 44 05`) and zero far pointers (`44 05 0E 00`) exist anywhere in `O758301C.BIN`, it is NOT in boot entry table `0x90410` (entries 0..11), and it is NOT referenced in the forum dump boot block.

### 2.5 Unidentified bytes (44), Unknown subsystem (2), Header (5)

- **2 Unknown subsystem items → resolved to `high`:**
  - `0x70E4E` (mappack clipped to 6 B, **real length = 9 B**, `0x70E4E..0x70E56`): **u8 `v_ect_start` axis** `n=8` (`-40..90 °C`), shared x-axis of `0x9208A`/`0x920EA` (cat dew-point energy, `0ce92a`).
  - `0x71550` (mappack clipped to 6 B, **real length = 14 B**, `0x71550..0x7155D`): **u16 `v_lam_w` axis** `n=6` (`768..2048`), x-axis of `0x920F6` (cat exotherm ΔT, `0ce92a`).
- **5 unnamed Header items:** `0x70013` (45 B, triple-stored `O750083000000111` compat IDs checked by `09b334`), `0x7004C` (4 B `FF` pad), `0x70060` (9 B `FF` pad), `0x70073` (11 B `'55559394 DH'`, `z16-variants-differ`), `0x70094` (4 B `0x00002B44`, unreferenced header word before `0x70096`).
- **44 Unidentified bytes — 11 REAL / active or structural items found!**
  - **`0x7233A` (12 B, `00` in SA, `08 00 00 04` in WA):** **LIVE `fuel_cut_pattern` ([0bb0dc](../decomp/0bb0dc.c) @ `0bb1e0`) hold-segments table!** Indexed dynamically as `0x72339 + mode + (3-step)*3` (`0x7233A..0x72345`). **Directly affects fuel-cut re-entry staging!**
  - **`0x71C80` (24 B = 12 u16, WA differs):** **rows 4–5 of 6×6 `m_misf_min_load_m`** (`0x71C50..0x71C97`, `0caebe`); mappack truncated `0x71C50` to 6×4.
  - **`0x741DC` (9 B):** **cam tracking error axis** `n=8` `[0,2,4,8,13,21,32,53]` read by `cam_ctrl_pwm` (`0bd52a @ 0bdfb2`).
  - **`0x70214` (2 B `FFFF`) & `0x7021C` (1 B `FF`):** unused bytes inside the OBD-II PID bitmask table (`0cc570` hard-codes `0`).
  - **`0x73A00` (2 B), `0x73A28` (1 B, SA=`02`/WA=`00`), `0x73A5B` (1 B `FF`):** **inside Level-2 monitor sum block 1 (`0x73A00..0x73ADD`)** — modifying any of them breaks `0x73EDC`!
  - **`0x73ADE` (2 B), `0x74000` (3 B), `0x7E9BC` (2 B):** trailing/leading zero padding at the exact boundaries of **CRC ranges 1 (`0x70000–0x73ADF`) and 2 (`0x74000–0x7E9BD`)**.
  - Remaining **33 items** are unreferenced padding bytes (`FF`/`00`), gaps between neighboring scalars, or unused default axis templates (`0x70A34, 0x70A51, 0x70AE6, 0x70CAC, 0x70CE5, 0x70CFA, 0x70D97, 0x710A0, 0x730CE, 0x74DFD`). None of those 33 are modified in v2.

---

## 3. Per-function table

See [34_sys_io_dpid.tsv](../symbols/34_sys_io_dpid.tsv) for all 82 function rows (key summary below):

| Group | Addresses | Conf | Key role |
|---|---|---|---|
| Diagnostics / DPID | `0cc570`, `0cdd4e`, `0cdd1a`, `0b8836`, `0b8d00`, `0d90fc`, `0da2b8`, `0b908a`, `0addaa`, `0ad5b6..0ad7fa` | high/med | Static DPID table `0x915F6`, PID switch, `$AA`/`$A9`/`$23` (no `$2C`), `$AE` stop, `$28` end |
| Battery / Coil / Air axis | `0d5062`, `0dc7a6`, `0c4c08` | high | `0xF6EC` = coil dwell; sets ubatt axis A `0x70C27` which leaks into `0c4c08` → `0x71D3C` |
| Starter / After-run / Seg | `0ce322`, `0ce338`, `0ce35c`, `0d5234`, `0d4ef4`, `0d5812` | high | Starter relay (`0x7033D` lockout), 1 s after-run/hot-soak task, 180 °CA dispatcher, power-down SRST |
| NVM / Cal-RAM | `09b318..09b46c`, `0e0544`, `0dfa60`, `0dd60a..0df77e` | high/med/low | Real patch list `0x908A4`; `0e0544` dead/unreferenced; adaptive block loaders/stores |
| Crank / I/O / CAN | `0b30ac`, `0b2c34`, `0b4f8e/a6`, `0d54ba`, `094e96..095b18`, `09fff0`, `09dd34`, `098d26..09be14`, `0aff44`, `0b015c`, `0b293e` | high/med | P0335 monitor, >4512 rpm task `0xB` decimation, P0621, P8.2=0 rpm, `09fff0` = P2118 H-bridge fault ISR, CAN1/2 drivers |
| A/C / Imm | `0aef9e`, `0aefc6`, `0d227c`, `0b0fee` | high | `0aef9e` uses hot-soak `0xFDC4.1` (not clutch!); `0x709BA` = −10 Nm A/C fallback; imm grace limit `0x701D7` |

---

## 4. Calibration items read (key values)

None of the W13 calibration items differ between stock `SA58300A.dr` and custom v2 (`SA58300A_custom_v2.dr`), except the
CRC/header boundaries are untouched by v2. Key values in `SA58300A.dr`:
- **Diagnostics:** `0x70200 = 95` (`WA` differs), `0x70213..0x70220 = FF` (OBD PID bitmasks; `70214/7021C` unused), `0x702A6 = 6` (EOBD), `0x702A7 = 0x61`, `0x702B0 = 3`, `0x702E5 = 100`, `0x7032F = 30`, `0x704E1 = 1`, `0x70840 = 123`.
- **Battery / Coil / `0x71D3C`:** `0x70C27 = [69,78,88,98,108,118,137,157]`, `0x71E04 = [1875..439]`, `0x71E14 = [1150..161]`, `0x733ED = [50..9]` (`WA` differs), `0x700A8 = 0`, `0x701D3 = 24`, `0x702EA = 200`, `0x7036E = 144` (60 °C), `0x70415/7040D = 95/162` (9.5/16.2 V), `0x70421/70420 = 108/118` (10.8/11.8 V, `WA` differs on `70421`), **`0x71D3C = [6210,5715,5217,4969]` (`WA = [4687..3750]`)**.
- **Starter / After-run / Fuel-cut:** `0x702DD = 22` (`WA` differs), `0x702F7 = 100`, `0x7033D = 100` (1.0 s), `0x7075A = 1`, `0x77173 = [28,19]`, `0x77175 = [25,25]`, `0x7D6E0 = [3000,3000]`, `0x9206E` (all 0), `0x70381/703B6 = 211/139` (110.2/56.2 °C), `0x70399/703BC = 197/104` (99.8/30.0 °C), `0x7073C = 120 s`, `0x709F0 = −62` (s8 rpm gradient, about −2000 rpm/s), **`0x7233A` (12 B = all 0 in SA, `08 00 00 04` in WA)**.
- **Crank / CAN / I/O / A/C / Imm:** `0x700CA/CE/CF/D0 = 4/40/24/8`, `0x70298 = 141` (4512 rpm), `0x70166 = 0x4B` (`WA` differs), `0x70287 = 13`, `0x704E2/4E4 = 1/1`, `0x75207 = [0,2,4,6]`, `0x701D7 = 10`, `0x7024A = 17` (544 rpm), `0x7024E = 0`, `0x70297 = 0`, `0x702EF = 80`, `0x70320 = 200`, `0x70330/338 = 255/255`, `0x704BB = 0`, `0x702D4/2D5 = 20/20`, `0x7030E = 255`, `0x709BA = -320` (−10.0 Nm).

---

## 5. What it means for the owner's complaints and calibration / flashing safety

- **Driveability & live logging:**
  - Use **`$23`** (`23 00 E4 CC 00 C0`, `23 00 CC 01 00 01`, `23 00 FD BE 00 02`, `23 00 E6 46 00 70`, `23 00 CB 19 00 01`) to capture the exact missing torque-path signals (`0xE4D6`, `0xE588`, `0xE648`, `0xE4CC`, `0xCC01`, `0xFDBE`) since `$2C` is unsupported.
  - **Cam phaser tracking (complaint E10 "gutless below 2000 rpm")** CAN be logged natively at 10 Hz with **DPID `0x37`** (`0xD41E`, `0xD552`, `0xD3EA`) and `0x36`.
  - **Fuel-cut re-entry staging (complaint E16):** `0x7233A` (12 B, previously unidentified) is the live `fuel_cut_pattern` hold-segments table; editing it requires only main CRC fix.
  - **Starter grind (M4):** `0x7033D = 100` (1.0 s) is the re-crank lockout. **It works on this manual car too**: TIS `P11400` feeds the starter relay coil from terminal 15 and the ECU grounds it (`P7.7`), on a start request that comes over CAN (`0x380`). `0x7075A` = least cranking time after the key is let go. v5 sets both to 2 s.
  - **Misfire / coil dwell (E19/M2):** `0x71E04`/`0x71E14` govern coil dwell vs `v_ubatt` (and `tools/dpid_decode.py` should stop calling DPID `0x16` byte 1 "injector dead time?").
- **Calibration / flashing safety:**
  - **`0x71D3C` out-of-bounds bug:** do NOT blindly "fix" or resize `0x71D3C` — at normal voltage (`≥ 10.8 V`) `0c4c08` reads `0x71D44..0x71D4B` (`lam_adapt_mult_calc`'s table!), so changing `0x71D44..0x71D4B` also alters the air-model flow filter time base `0xD74A`.
  - **Level-2 sum (`0x73EDC`):** `0x73A00`, `0x73A28`, `0x73A5B` are inside `0x73A00..0x73ADD`; leave them untouched.
  - **Main CRC boundaries:** `0x73ADE`, `0x74000`, `0x7E9BC` sit at the exact edges of CRC ranges `0x70000–0x73ADF` and `0x74000–0x7E9BD`.
  - **Power-down reset mask:** `0x7011F..0x70122` are all `00`; setting any bit wipes that adaptive group on every key-off.
  - **Unidentified padding (33 items):** safe to ignore; none affect driveability or flashing safety.
  - **No Level-3 watchdog Q/A items** were renamed or touched.

---

## 6. Open questions

| Question | What would settle it |
|---|---|
| Physical load on `P8.2` (`io_p8_2_rpm_switch` `0d54ba`, `0x7024E = 0`) | TIS2000 ECU pinout for `P8.2` or bench probe |
| Meaning of CAN TX byte `0xC773` (`cal 0x70166 = 0x4B`, differs in WA) | Match against `0x300`/`0x510`/`0x301` CAN DB notes or trace `0b015c` consumer |
| Exact intent of `0x71D3C` 4-word vs 8-point `v_ubatt` axis spill into `0x71D44` | Check `0x71D3C` in an older Simtec 75/71 binary or measure `0xD74A` via `$23` at 14 V vs <10 V |
| Exact meaning of `0x70094` (`0x00002B44`) in header | Compare across all 10 GlobalTIS `.dr` variants (likely build/layout word) |
| Whether `0x73A28` (SA=`02`, WA=`00`, inside L2 sum) is read via indirect pointer | Trace `0a63fe–0a8634` struct/pointer accesses around `0x73A00` |
| Exact owners of low-conf NVM groups `0xE09C`, `0xE3CE`, `0xE114`, `0xE10A..`/`0xE3D8..` | Targeted read of `0c491c/d4`, `0cab6c`, `0c6a36`, `0c6b3a/0cad16` (outside W13) |
