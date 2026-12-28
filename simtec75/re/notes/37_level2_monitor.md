# 37 — Level-2 Torque Monitor (`0a4f16–0a88b4`)

Complete verification of the Simtec 75 **Level-2 ("E-Gas") torque monitor**, its calibration copies and mirrors,
tolerances, debounce timings, fault reactions, additive ROM-test checksum, and quantitative bounds against the
currently flashed calibration **`SA58300A_custom_v2.dr`**.

Companion symbol file: [`32_level2_monitor.tsv`](../symbols/32_level2_monitor.tsv).
Prior baseline: [`04_0a5.md`](04_0a5.md) §3–§4, [`11_tq.md`](11_tq.md) §6.5, and [`SUMMARY.md`](../SUMMARY.md) §4.2.

---

## 1. What the package covers

- **43 entries** in `0a4f16–0a88b4`: 42 functions (`mon_*`) plus the ROM-test end-boundary padding `data_0a88b4`.
- **Two protected calibration blocks** covered by the Level-2 additive checksum at **`0x73EDC`** (seed `0xA5A5A5A5`):
  - `0x73A00–0x73ADD`: scalars, debounce steps/limits, clamps, 4 axes + `m_mon_tq_tol` (`0x73ACE`), plus 2 scalars read outside `mon_*` (`0x73A3B` `c_cyl_cut_hard_n` read by `0d3a22`, `0x73A5C` `c_revlim_limp_hardcut` read by `0c8590`).
  - `0x7E5EE–0x7E9BB`: monitor map axes (`0x7E5F0–0x7E6DF`) and map data (`0x7E6E4–0x7E9BB`), plus boundary padding (`0x73A00`, `0x73ADE`, `0x7E5EE`, `0x7E9BC`).
- **20 program-ROM descriptors** `0x9099E–0x90A52` (covered by `prog_mon_rom_sum` at `0x901E0`, regions `0x9099C–0x90A5E` and `0xA3000–0xA88B4`).
- **2 main-calibration flags** read by the monitor / ROM test: `0x70475` (`c_mon_antistall_idle_k_en`, 0 in SA/v2) and `0x704C4` (`c_mon_rom_test_bypass`, 1 in SA/v2; `0xA5` skips the cal sum).
- **Level-3 watchdog Q/A items are NOT renamed** — flagged in §5.2 below.

---

## 2. How it works

### 2.1 Scheduling, program-flow checks, and complement storage

[`mon_task` (0a644c)](../decomp/0a644c.c) is scheduler task **`0x58`**, called every **10 ms** in Q1 after the 200 ms startup delay `0xCC60`. Every call runs [`mon_ext_tq_check` (0a5a72)](../decomp/0a5a72.c) (10 ms rate) plus one of four slots (`0xCA9E` = 0..3), so **every other check runs every 40 ms**:

| Slot | Flow counter | Functions in order |
|---|---|---|
| every call | `0xCF04` | `mon_ext_tq_check` (`0a5a72`) → alive `0xFDEE.0` |
| 0 | `0xCF05` | `mon_prep` (`0a6a92`) → `mon_ped2_compare` (`0a4f88`) → `mon_coolant_track` (`0a580a`) → `mon_rpm_check` (`0a5506`) → `mon_idle_tq_check` (`0a78ca`) → alive `0xFDEE.1` |
| 1 | `0xCF06` | `mon_pedal_check` (`0a560c`) → `mon_load_plaus_check` (`0a51e8`) → `mon_min_tq_check` (`0a82d2`) → `mon_max_tq_check` (`0a81a8`) → alive `0xFDEE.2` |
| 2 | `0xCF07` | `mon_limp_rpm_check` (`0a5460`) → `mon_cruise_check` (`0a605e`) → `mon_loss_tq_check` (`0a7ed8`) → alive `0xFDEE.3` |
| 3 | `0xCF08` | `mon_ign_ref` (`0a7398`) → `mon_tq_actual` (`0a755e`) → `mon_perm_tq` (`0a8634`) → `mon_tq_cmp_check` (`0a58c2`) → `mon_reaction_eval` (`0a5040`) → `mon_fault_report` (`0a657c`) → alive `0xFDEE.4` |

Each slot end checks its flow counter equals **`0xD0`** (`0a6482`, `0a64ac`, `0a64e0`, `0a650a`), resets it to `3`, and toggles `0xFDEE` low bits against the high byte written by the external watchdog module over SSC (`099b88`).

Every monitored variable and fault bit has a bitwise complement mirror. Any mismatch sets global monitoring error `0xFD94.7` and clears `0xFDFE.11` (reported as WDM error 9 → `SRST` software reset up to 7 times, then permanent `0xFD94.3` heavy reaction).

**Debounce helper** [`mon_cnt_inc` (0a4f16)](../decomp/0a4f16.c) / [`mon_cnt_dec` (0a4f50)](../decomp/0a4f50.c): `+step` on failing pass (clamped to `limit`), `-1` on passing pass (down to `0`). All steps `0x73A03–0x73A11` are `1`. All 40 ms limits are `12` (**480 ms** net fail); the 10 ms CAN checks (`0x73A14`, `0x73A16`) are `48` (**480 ms** net fail).

### 2.2 Every monitored quantity: computation, tolerance, debounce, reaction

**Torque unit convention.** Main torque variables (`v_tq_max`, `v_tq_min`, `v_tq_loss`, `v_idle_tq_*`) are signed 16-bit, consistent with **1/32 Nm** (med confidence, [`11_tq.md`](11_tq.md)). Monitor byte torque variables (`0xCB6D`, `0xE5F1`, `0x7E90F`, `0x73ACE`) are scaled by **1/64 of main units** (`>> 6` / `<< 6`, i.e., **~2.0 Nm/unit**).

| Fault bit | Sub-code | Check & function | Monitor computation | Tolerance / bound | Debounce | Reaction |
|---|---:|---|---|---|---|---|
| `0xFD20.0` | 1 | Pedal sensor 2 compare [`0a4f88`](../decomp/0a4f88.c) | `\|0xCF13 - 0xCF11\|`: the ECU's own ADC value of pedal sensor 2 against the byte sent by the monitoring chip | `> 0x73A52` (`12`) | `1 / 12` (480 ms) | **light** |
| `0xFD28.8` | 2 | RPM [`0a5506`](../decomp/0a5506.c) | `v_mon_rpm_tooth = round(703125 / 0xF744)` vs `0xCADA` (or `0xCADA > 21` if `0xF744 = 0xFFFF`) | `> 0x73A29` (`11` = **352 rpm**) | `1 / 12` (480 ms) | **light** |
| `0xFD70.2` | 3 | Loss torque [`0a7ed8`](../decomp/0a7ed8.c) | (a) `v_tq_loss` `0xE646` vs lower bound `0xE5C6 = 0xE13E - 0x90A1A*64 - 0x90A26*64 + max(0xD39A,-640) + max(0xE4EC,0) + max(0xD392/94,-640)`; (b) `\|PT1(0xE646, k=4/256) - 0xE648\|` | (a) `< 0xE5C6`; (b) `> 0x73A4E<<6` (`15*64 = 960` = ~30 Nm) | `1 / 12` (480 ms) | **light** |
| `0xFD28.9` | 4 | Pedal [`0a560c`](../decomp/0a560c.c) | `APP1 = (0xF9BC - 0x73A6A)*0x73A53>>8`, `APP2 = (0xF9BA - 0x73A6C)*0x73A54>>7`; checks `\|APP1-APP2\|` above `0x73A31` (96 rpm), or main flags `0xFDA4.9-.11` / `0xFD5C.9/.10` | `> 0x7E8E7(min)` (`75..161` /255) | `1 / 12` (480 ms); degraded clamped to `0x73A3C` (`172` = 67.5%) or `0` on brake `0xFD5C.8` | **light** |
| `0xFD22.5` | 5 | TPS diff [`0a51e8`](../decomp/0a51e8.c) | `TPS1 = (0xF9C0-0xE494)>>2`, `TPS2 = (0xE496-0xF9BE)>>2` above `0x73A3A` (832 rpm) | `> 0x73A56` (`22` /255) | `1 / 12` (480 ms) | **light** |
| `0xFD22.4` | 6 | Load plaus [`0a51e8`](../decomp/0a51e8.c) | `model = m_mon_load_model(0x7E8A0)[rpm,thr] * m_mon_density(0x9099E)[IAT,baro]`, PT1 on rise `k=0x73A64` (`11796/65536 = 0.180/pass`); checks main load `0xD6DF` above `0x73A30` (960 rpm) | `0xD6DF < model - 0x7E8E0` (`50`) | `1 / 12` (480 ms) | **light** |
| `0xFD36.8` | 7 | ESP/MSR req [`0a5a72`](../decomp/0a5a72.c) | CAN `0xD15C/E`, alive `0xD166`, checksum `0xD168`, timeout `0x73A42` (500 ms), alive `0x73A43` (50 ms), err `0x73A21` (3), gated by `v_ubatt 0xCD3A > 0x73A57` (**10.6 V**) | implausible / timeout | `1 / 48` (480 ms @ 10 ms) | zeros `0xC796` (no limp) |
| `0xFD3E.6` | 8 | Cruise req [`0a605e`](../decomp/0a605e.c) | `0xD18E>>8 -> 0xC7CC` while `0xFD3C.14`, held `0x73A3E` (`85` = 3.4 s) after; CAN stalk alive `0xC78B` (`0x73A41=4`), parity (`0x73A3D=4`), speed `0xD1AD >= 0x73A58` (`9`), brake `0xFD5C.8`, config `0x73A59` (`1`) | implausible / mismatch | `1 / 12` (480 ms) | zeros `0xC7CC` (no limp) |
| `0xFD28.15` | 9 | **Core torque check** [`0a58c2`](../decomp/0a58c2.c) | `excess = sat(actual 0xCB6D - perm_hi 0xE5F1)`. `actual` = `m_mon_tq_from_load(0x909DA) * ign_eff * cyl_fac` ([`0a755e`](../decomp/0a755e.c)). `perm` = `max(ext 0xE134, floor 0xE136, E5D6+(E5D0-E5D6)*demand/128 + idleP 0xE532 - loss 0xE5BE)` ([`0a8634`](../decomp/0a8634.c)) | `> 0x73ACE(rpm, perm)`: **`25`** normal (~50 Nm), `100/75` at `<=704 rpm`, `75` at `perm>=100` | `1 / 12` (480 ms) | **light** |
| `0xFD22.6` | 10 | Limp rpm check [`0a5460`](../decomp/0a5460.c) | When `0xFD5C.5` (limp rpm limit required) and `0xC1E6 > 0x73A2F` (`55` = **1760 rpm**) and `(0xFDDE & 0xF) != 0` (any injector still active) | active injectors > 1760 rpm | `1 / 12` (480 ms) | **heavy** (+`0xFD94.8`) |
| `0xFD6E.9` | 11 | Idle I torque [`0a78ca`](../decomp/0a78ca.c) | `0xD3B8` vs ramped allowance `0xE53A`: ramp-out adds `0x73A4A*32` (`320`), decays by `0x73A60/8000` (`2%/pass`, ~2.0 s) to `0x73A50*32` (`320`). Reasons: (1) `> max` or `> 0x73A4B*32` (`1920`); (2) `!0xFD4E.2 & !0xC936.0 & state==0` `> 320`; (3) `0xFD4E.2 & state!=0` `> 1920`; (4) `0xFD4E.2 & state==0` `> 0x73A80` (`1280`) | see reasons 1–4 | `1 / 12` (480 ms) | **light** |
| `0xFD6E.8` | 12 | Idle P/D torque [`0a78ca`](../decomp/0a78ca.c) | `max(0xD3B4, 0xD3B6)` vs `m_mon_idle_p_allow(0xCAC6) * m_mon_idle_p_coolant(0xC1F1) / 2` (`8..66 * 54..156 / 2`, up to ~`5148` warm at 192 rpm under). Ramp-out: margin `0x73A4D*32` (`640`), initial `+0x73A4C*32` (`480`), decay `0x73A62/8000` (`20%/pass`, ~0.2 s). Idle control on but not idling (`0xFD4E.2 & state==0`): `0x73A4F*32` (`1280`). **Idle control off (`!0xFD4E.2`) and state 0: any P/D above 0 that is not the ramp-out counts** | see reasons 1–4 | `1 / 12` (480 ms) | **light** |
| `0xFD70.4` | 13 | Max torque [`0a81a8`](../decomp/0a81a8.c) | `v_tq_max 0xE4CC - (m_mon_tq_max_curve(0x90A2E)*64 + 0xE5C0)` (`m_mon_tq_max_curve`: `105..139` = `6720..8896` main units) | `> 0` | `1 / 12` (480 ms) | **light** |
| `0xFD70.5` | 14 | Min torque [`0a82d2`](../decomp/0a82d2.c) | Rebuilds `tq_antistall_floor` from mirror copies `0x73A23`, `0x73A68`, `0x73A66`, `0x90A36`, `0x90A46` (+ Easytronic-only `0xD396/0xE624/0xE622`). **Live at all rpm once `0xFD6C.0` (run-up latch) is set**; opened by `+0x7FFF` below `0x73A36` (`832 rpm`) only while `0xFD6C.0` is clear. | `v_tq_min > bound + 0x73A88` (`1600` = 25 mon units ≈ 50 Nm) | `1 / 12` (480 ms) | **light** |
| `0xFD36.9` | 15 | TCU req [`0a5a72`](../decomp/0a5a72.c) | CAN `0xD13A/C`, alive `0xD142`, checksum `0xD144`, timeout `0x73A40` (500 ms), alive `0x73A3F` (50 ms), err `0x73A02` (3), gated by `v_ubatt > 0x73A57` (10.6 V) | implausible / timeout | `1 / 48` (480 ms @ 10 ms) | zeros `0xC798` (no limp) |

*Rows 11 and 12: `0a78ca` copies `FD4E.2` to `FD6E.11` unchanged. Confirmed by running the monitor in `tools/simtec_emu`:
torque put into `D3B4`/`D3B6` under a light pedal sets `FD6E.8`.*

### 2.3 Reactions (`mon_reaction_eval` `0a5040` + `mon_fault_report` `0a657c`)

- **Any fault** → `0xFD20.11` (disables cruise via `0b015c`). Reports DTC fault id **`0x45`** (base `26 38`), symptom `4` (`1` = torque check, `2` = limp rpm), freeze sub-code `0xCAB7` (`1..15`), freeze bytes `0xCAB8–0xCABA`.
- **Light reaction `0xFD20.12`**: sets throttle limp level `0xC804 = 0x10` (`0b60da`, actuator off → spring limp-home) **and** forces rpm limit `0x73A2E` = **`47 × 32 = 1504 rpm`** (`0c885c` → `0xCAEB`). `tq_cyl_cut_request` (`0d3a22`) uses `0x73A3B` (`8` = `256 rpm`) and `tq_revlim_ctrl` (`0c8590`) uses `0x73A5C` (`50`).
- **Heavy reaction `0xFD20.13`**: triggered by `0xFD22.6` (limp-rpm check failed, also sets `0xFD94.8`), `0xFD94.3` (WDM comm lost / 7 resets exceeded), or `0xFD94.4` (WDM request). `0baece` sets `0xCD26 = 0x0F` → **all four injectors cut**.
- **`0xFD20.14`**: only reversible reaction (mirrors `0xFD94.4` from the watchdog module). All other latched faults require re-init (`0a63fe`: ignition cycle or DTC clear).

### 2.4 Details of single items

1. **`0xE140`** (`v_mon_min_tq_ofs_zero`): unconditionally written to **`0x0000`** (complement `0xFFFF`) at [`0a72ce`](../decomp/0a6a92.c) in `mon_prep` and added to the min-torque bound at [`0a84ec`](../decomp/0a82d2.c) — a disabled/unused offset.
2. **`0xE5F6`, `0xE632`, `0xE614`** feeding `0xE13E`: already identified in `18_pump_fan_alternator.md` — `v_ac_torque` (`0xE5F6`), `v_tq_fan_load` (`0xE632`), `v_tq_alt_load` (`0xE614`), all negative = drag in 1/32 Nm. In `mon_prep` (`0a7234–0a728a`), each is clamped from below (limiting maximum drag magnitude the monitor credits to loss torque):
   - `0xE152 = max(0xE5F6, 0x73A82 = -1377)` (`-43.0 Nm`; `WA: -1062`, `TD/TH/TM: -1184`)
   - `0xE154 = max(0xE632, 0x73A86 = -279)` (`-8.7 Nm`, just below fan stage 2 = `-278`; `WA/TD/TH/TM: -209`)
   - `0xE156 = max(0xE614, 0x73A84 = -193)` (`-6.0 Nm`; `VA/VD/VF: -161`)
   - `0xE13E = sat_add_s16(0xE152 + 0xE154 + 0xE156)`.
3. **`0xD396`, `0xE624`, `0xE622`**: Easytronic-only branch in `mon_min_tq_check` (`0a8334–0a8406`). `0xD396` (`v_idle_adapt_2_rpm`) is clamped to `[0x73A7E=0, 0x73A7C=960]` → `0xE5DE`; `0xE624` (`v_tcu_shift_tq` from `0d2c24`) is capped at `0x73A7A=768` (`WA: 640`) → `0xE5E0`. The creep-torque loop (`0x73A27`, `0x90A3E`) only runs for `v_mon_trans_mode == 1` or `3`; on manual (`0`) `0xCB98 = 0`.
4. **`0x73A34`** (`35` = `1120 rpm` in `mon_prep` `0a71e0`): max `v_mon_idle_target / 32` allowed to enter idle-monitor state `3` (`0xCAC5 = 3`, off-idle, not released, `target - rpm > 96 rpm`). Across every factory file GM sets it to **`m_mon_idle_target_max (0x7E8E2) - 96 rpm`** (`SA/VA/VD: 1120/1216`, `VF: 1056/1152`, `XA: 1152/1248`, `WA: 1216/1312`).
5. **`0x73A57` (`106`)**: minimum battery voltage **`v_ubatt 0xCD3A > 10.6 V`** gating ESP/MSR (`0a5c2a`) and TCU (`0a5eaa`) CAN torque-request plausibility checks (not vehicle speed).
6. **`0x73A6E` (`122`), `0x73A70` (`287`), `0x73A72` (`737`)**: raw 10-bit ADC thresholds in `mon_prep`: `0x73A6E` = pedal stuck-low threshold (~0.60 V) for start-inhibit `0xFD5C.7`; `0x73A70`/`0x73A72` = TPS1 max (~1.40 V) / TPS2 min (~3.60 V) forcing limp-rpm limit `0xFD5C.5` when pedal = 0 and throttle drive is off.
7. **`0x73A74` (`0`), `0x73A76` (`2671`), `0x73A78` (`-13713`)**: **2-tap IIR filter** on permitted-torque fall (`0a879c–0a8832`), NOT a pure 1-tap PT1:
   `y_hi[k] = (0 * u[k] + 2671 * u[k-1] + 13713 * y_hi[k-1]) / 16384`
   Because `b0 = 0`, `hold = 7` (`0x73A45`) gives **7 + 1 = 8 passes (320 ms)** dead delay before `y_hi` starts falling, then exponential decay with **`τ = -40 ms / ln(13713/16384) = 224.8 ms`**.

### 2.5 Quantitative analysis of `m_mon_pedal_manual` (`0x7E75C`) and load-change limits

**Monitor pedal map `0x7E75C`** (8×8 u8, `128 = 100%`; axes `0x7E613` rpm `[96, 576, 800, 1152, 2048, 3200, 4768, 6784]` × `0x7E61C` pedal `[0, 6, 10, 39, 51, 78, 114, 254]` = `0..99.6%`):

| RPM \ Pedal % | 0.0% | 2.4% | 3.9% | 15.3% | 20.0% | 30.6% | 44.7% | 99.6% |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **96** | 0.0 | 157.8 | 102.3 | 103.9 | 103.1 | 103.1 | 102.3 | 102.3 |
| **576** | 0.0 | 148.4 | 108.6 | 108.6 | 103.1 | 103.1 | 102.3 | 102.3 |
| **800** | 0.0 | 60.2 | 50.8 | 105.5 | 109.4 | 106.2 | 102.3 | 102.3 |
| **1152** | 0.0 | 25.0 | 25.8 | 71.1 | 96.1 | 106.2 | 102.3 | 102.3 |
| **2048** | 0.0 | 14.8 | 21.9 | 63.3 | 82.8 | 104.7 | 102.3 | 102.3 |
| **3200** | 0.0 | 9.4 | 11.7 | 39.1 | 58.6 | 105.5 | 106.2 | 103.1 |
| **4768** | 0.0 | 6.2 | 8.6 | 26.6 | 35.9 | 86.7 | 107.8 | 104.7 |
| **6784** | 0.0 | 5.5 | 6.2 | 15.6 | 26.6 | 64.1 | 100.0 | 107.8 |

*(Note: values > 100% give slight extra headroom; `0x7E7DC` `m_mon_demand_shape` is an exact identity map.)*

**Exact tip-out load-change limit simulation** (target steps instantaneously `T0 → 0` at `t = 0`; actual torque decays linearly `T0 → 0` in `ramp_ms`; exact `mon_perm_tq` 7-pass hold + 2-tap IIR `b0=0, b1=2671, a1=-13713` at 40 ms; `tol = 25` units; debounce `12` passes = 480 ms):

| Start torque `T0` (mon units) | 200 ms | 400 ms | 800 ms | 1000 ms | 1200 ms | 1400 ms | 1600 ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| **60** (mid load) | 0/12 | 0/12 | 0/12 | 0/12 | 0/12 | 0/12 | 7/12 |
| **80** | 0/12 | 0/12 | 0/12 | 0/12 | 0/12 | 11/12 | **TRIP @ 960 ms** |
| **100** (near WOT) | 0/12 | 0/12 | 0/12 | 0/12 | 8/12 | **TRIP @ 920 ms** | **TRIP @ 880 ms** |
| **120** (peak) | 0/12 | 0/12 | 0/12 | 0/12 | 10/12 | **TRIP @ 880 ms** | **TRIP @ 880 ms** |

Any tip-out completing in **≤ 1.0 s** from peak load leaves the debounce counter at `0/12`. Even 1.2 s peaks at `10/12` (does not trip). Tripping begins at **`~1.3–1.4 s`**.

---

## 3. Per-function table (`0a4f16–0a88b4`, 43 entries)

| Addr | Name | Size | Slot / rate | Key role | Conf |
|---|---|---:|---|---|---|
| `0a4f16` | `mon_cnt_inc` | 58 B | helper | complement-checked byte counter `+= step`, clamp `limit` | high |
| `0a4f50` | `mon_cnt_dec` | 42 B | helper | complement-checked byte counter `-= 1` down to 0 | high |
| `0a4f7a` | `mon_qa_seq_init` | 14 B | init | clears `0xFD20.0`, `0xC1A2/C1A3` | med |
| `0a4f88` | `mon_ped2_compare` | 122 B | 0 / 40 ms | `\|0xCF13 - 0xCF11\| > 0x73A52` → `0xFD20.0` | med |
| `0a5002` | `mon_reaction_init` | 62 B | init | clears `0xFD20.11-.14`, `0xFD94.8` | high |
| `0a5040` | `mon_reaction_eval` | 318 B | 3 / 40 ms | OR of 12 faults + WDM → light/heavy reaction | high |
| `0a517e` | `mon_load_plaus_init` | 106 B | init | clears TPS/load state & `0xFD22.4/.5` | high |
| `0a51e8` | `mon_load_plaus_check` | 598 B | 1 / 40 ms | TPS diff `0xFD22.5` + min-load model `0xFD22.4` | high |
| `0a543e` | `mon_limp_rpm_init` | 34 B | init | clears `0xFD22.6`, `0xC1C9/C1CA` | high |
| `0a5460` | `mon_limp_rpm_check` | 106 B | 2 / 40 ms | verifies inj cut > 1760 rpm when limp required | high |
| `0a54ca` | `mon_err_init` | 6 B | init | clears `0xFD94.7` / sets `0xFDFE.11` | high |
| `0a54d0` | `mon_rpm_init` | 54 B | init | clears `0xFD28.8`, `0xC1E6/C1E7` | high |
| `0a5506` | `mon_rpm_check` | 236 B | 0 / 40 ms | independent tooth-period rpm vs `0xCADA` | high |
| `0a55f2` | `mon_pedal_init` | 26 B | init | clears `0xFD28.9/.10`, `0xC1EB/C1ED` | high |
| `0a560c` | `mon_pedal_check` | 462 B | 1 / 40 ms | dual APP rescale, plausibility & degraded clamp | high |
| `0a57da` | `mon_coolant_init` | 48 B | init | seeds `0xC1F1 = 0xCB55`, clears timer | high |
| `0a580a` | `mon_coolant_track` | 170 B | 0 / 40 ms | rate-limited coolant copy + substitute `0xCB56` | high |
| `0a58b4` | `mon_tq_cmp_init` | 14 B | init | clears `0xFD28.15`, `0xC1FD/C1FE` | high |
| `0a58c2` | `mon_tq_cmp_check` | 166 B | 3 / 40 ms | core actual vs permitted torque comparison | high |
| `0a5968` | `mon_ext_tq_init` | 266 B | init | clears ESP/TCU counters & `0xFD36.8-.11` | high |
| `0a5a72` | `mon_ext_tq_check` | 1326 B | every 10 ms | ESP/MSR & TCU CAN torque-increase checks | high |
| `0a5fa0` | `mon_cruise_init` | 190 B | init | clears cruise counters & `0xFD3E.5-.9` | high |
| `0a605e` | `mon_cruise_check` | 928 B | 2 / 40 ms | cruise torque demand & stalk plausibility | high |
| `0a63fe` | `mon_init` | 78 B | boot / DTC | calls all 14 `mon_*_init` routines | high |
| `0a644c` | `mon_task` | 286 B | task `0x58` / 10 ms | slot dispatcher, flow counters, alive bits | high |
| `0a656a` | `mon_freeze_init` | 18 B | init | clears `0xCAB7–0xCABA` | high |
| `0a657c` | `mon_fault_report` | 730 B | 3 / 40 ms | sub-code `1..15` & freeze frame → `0b6f98` id `0x45` | high |
| `0a6856` | `mon_prep_init` | 572 B | init | clears `0xFD5C`, `0xE134–E158`, `0xCAB9–CAD6` | high |
| `0a6a92` | `mon_prep` | 2310 B | 0 / 40 ms | enable flags, pedal map, floor, idle target, drag caps, `0xE140=0` | high |
| `0a7398` | `mon_ign_ref` | 412 B | 3 / 40 ms | `~0xCD2E`, optimum ign delta, rev counter `0xE138` | high |
| `0a7534` | `mon_tq_actual_init` | 42 B | init | clears `0xCB6D/CB6E` | high |
| `0a755e` | `mon_tq_actual` | 532 B | 3 / 40 ms | load × ign efficiency × cyl factor → `0xCB6D` | high |
| `0a7772` | `mon_idle_tq_init` | 344 B | init | clears idle-torque monitor state & `0xFD6E.8-.12` | high |
| `0a78ca` | `mon_idle_tq_check` | 1438 B | 0 / 40 ms | bounds idle P/D (`0xD3B4/B6`) and I (`0xD3B8`) | high |
| `0a7e68` | `mon_loss_tq_init` | 112 B | init | clears `0xE5BE/C0/C4`, `0xFD70.2/.3` | high |
| `0a7ed8` | `mon_loss_tq_check` | 666 B | 2 / 40 ms | checks `0xE646/0xE648` lower bound & PT1 consistency | high |
| `0a8172` | `mon_max_tq_init` | 54 B | init | clears `0xE5D0`, `0xFD70.4` | high |
| `0a81a8` | `mon_max_tq_check` | 184 B | 1 / 40 ms | checks `v_tq_max` ≤ curve + loss | high |
| `0a8260` | `mon_min_tq_init` | 114 B | init | clears `0xE5D6`, seeds `0xE5E4` | high |
| `0a82d2` | `mon_min_tq_check` | 776 B | 1 / 40 ms | anti-stall floor mirror check (live all rpm after `0xFD6C.0`) | high |
| `0a85da` | `mon_perm_tq_init` | 90 B | init | clears `0xE5F0`, reloads `0xCB9E = 7` | high |
| `0a8634` | `mon_perm_tq` | 640 B | 3 / 40 ms | permitted torque + 2-tap IIR fall filter | high |
| `0a88b4` | `data_0a88b4` | 36 B | data | `00 00` + FF padding; ROM-test end boundary | high |

---

## 4. Complete mirror/bound table: main calibration ↔ Level-2 monitor (with `v2` verification)

Every main-calibration item that has a **Level-2 mirror, copy, or bound**, plus its exact status in **`SA58300A_custom_v2.dr`** (`ecu/simtec75/custom/build.py`):

| Main calibration item(s) | Monitor mirror / bound | Stock (main / mon) | v2 (main / mon) | GM variants differ? | v2 status |
|---|---|---|---|---|---|
| `0x703F8` `c_ped1_bot_dead` (zero = `208 + bot`) | `0x73A6A` `c_mon_app1_offset` (`= zero - 1`) | 27 (`235`) / `234` | **10 (`218`) / `217`** | WA: `10 / 217` (coincidence; rule holds in all 7 O7583 files) | **PASS** (exact formula) |
| `0x703F9` `c_ped2_bot_dead` | `0x73A6C` `c_mon_app2_offset` (`= round(app1/2)`) | 25 / `117` | **7 / `109`** | WA: `48 / 109` (`217/2 = 109`) | **PASS** (max `\|APP1-APP2\| <= 5` vs tol `75..161`) |
| `0x703F6` `c_ped1_top_dead` (span = `921 - top - zero`) | `0x73A53` `c_mon_app1_gain` (`= round(255*256/span)`) | 213 (`473`) / `138` | **172 (`531`) / `123`** | WA: `207 / 132` | **PASS** (`(748-217)*123>>8 = 255`) |
| `0x703F7` `c_ped2_top_dead` | `0x73A54` `c_mon_app2_gain` (`= app1_gain`) | 108 / `138` | **88 / `123`** | WA: `123 / 132` | **PASS** (`(372-109)*123>>7 = 252`, diff 3 vs tol 161) |
| `0x7AD00`, `0x7B300`, `0x7BB00`, `0x7C200` (4 manual pedal maps) | `0x7E75C` `m_mon_pedal_manual_data` (independent ceiling, no Sport/standstill blend) | Sport-moving `-2..-9%` under L2 ≥ 1200 rpm | **Normal & Sport max `-0.78%` across 11,088 pts** (`+0.00%` worst in ADC domain) | WA differs on `0x7E75C` | **PASS** |
| Load-change damping (`0x75D30–0x77B49`) | `mon_perm_tq` 8-pass (`320 ms`) hold + τ `224.8 ms` + `0x73ACE` (`25`) + 12-pass (`480 ms`) debounce | tip-out varies by gear | **slowest lift-off: 210 ms Normal / 120 ms Sport** (vs ~1.3 s trip) | — | **PASS** (0/12 debounce) |
| `0x7012B` `c_antistall_filt_k` | `0x73A23` `c_mon_antistall_filt_k` | `3 / 3` | **`32 / 32`** | XA: `3 / 2`; WA/TD/TH/TM: `10 / 10` | **PASS** (exact match) |
| `0x70696` `c_antistall_unfilt_lo` | `0x73A68` `c_mon_antistall_unfilt_lo` | `4915 / 4915` (0.60×) | **`6554 / 6554`** (0.80×) | WA: `0 / 0` | **PASS** (exact match) |
| `0x70694` `c_antistall_unfilt_hi` | `0x73A66` `c_mon_antistall_unfilt_hi` | `24576 / 24576` (3.0×) | `24576 / 24576` | TD/TH/TM: `16384`; WA: `0` | **PASS** (unchanged) |
| `0x7AB6C` (`0x92274`) `m_antistall_ratio` | `0x7E952` (`0x90A36`) `m_mon_antistall_ratio` (5-pt resampled, `+0..+517` margin) | stock | unchanged | WA differs | **PASS** (unchanged) |
| `0x7E27C` (`0x9227C`) `m_min_comb_tq` | `0x7E98C` (`0x90A46`) `m_mon_min_comb_tq` | stock | unchanged | VA/VD/VF/XA/WA differ | **PASS** (unchanged) |
| `0x7D014`, `0x7CFDC`, `0x7CFF4`, `0x7D02C` (idle targets + cat bump + oil floor) | `0x7E8E2` (`0x909CA`) `m_mon_idle_target_max` = **`1216 rpm`**; `0x73A34` = **`1120 rpm`** (state-3 gate) | max `1000 rpm` | **max `1200 rpm`** (`-30/-15 °C`; `1080+50=1130` @ 25 °C; oil floor max `1100`) | VF: `1152/1056`, XA: `1248/1152`, WA: `1312/1216` | **PASS** vs `1216` cap (`16 rpm` margin); **NOTE:** `1180–1200 > 0x73A34 (1120)` — see §5.1 |
| `0x709BC` `c_idle_i_eng_max` | `0x73A80` (`1280` off-idle `!0xFD4E.2`), `0x73A4B*32` (`1920` idle/ramp-out), `0x73A50*32` (`320` off-idle `0xFD4E.2`) | `800` | **`1024`** (`32.0 Nm`) | all same | **PASS** (`256` margin vs `1280`; ramp-out 2.92 s > `0x70752` 2.0 s) |
| `0x7DB62` / `0x780FA` (`m_idle_tq_reserve`) | indirect via `0xCB6D` vs `0xE5F1` (tol `25` = `1600` main units) | `192..320` | `+48..+80` warm (`+0.75..1.25` mon units) | — | **PASS** (negligible vs tol 25) |
| `v_tq_max 0xE4CC` | `0x7E90F` (`0x90A2E`) `m_mon_tq_max_curve` (`105..139 × 64`) | stock | unchanged | WA differs | **PASS** |
| `v_ac_torque` / `v_tq_fan_load` / `v_tq_alt_load` | `0x73A82` (`-1377`), `0x73A86` (`-279`), `0x73A84` (`-193`) | stock | unchanged | `73a84` VA/VD/VF: `-161`; `73a82/86` WA/TD/TH/TM | **PASS** |
| **Checksums** | `0x73EDC` L2 additive sum + `0x73EE0` main CRC-16 | `0xA65B824B` / `0x2ADC` | **`0xA65B968A` / `0x474D`** | all differ | **PASS** (both verified by `tools/simtec_cks.py`) |

---

## 5. Findings, warnings, and driveability implications

### 5.1 Genuine subtle notes in `v2` (no violations, watch items for v3)

- **No Level-2 or Level-3 bound violations in `v2`.** All 2,958 modified bytes satisfy every L2 check, both checksums match (`0x474D`, `0xA65B968A`), and **0 bytes overlap any of the 36 Level-3 Q/A protected ranges**.
- **Cold-idle state-3 threshold (`0x73A34 = 1120 rpm`).** v2 lifts `m_idle_target_man_base` at `-30/-15/0 °C` to `1200/1200/1180 rpm` (under `0x7E8E2 = 1216 rpm` by `16 rpm`, but **above** `0x73A34 = 1120 rpm`). While `v_mon_idle_target >= 1120 rpm`, `mon_prep` (`0a71e0`) will not set `v_mon_idle_state = 3` when the driver lightly presses the pedal (`FD5C.13 = 0`) with `rpm < target - 96`. Off-idle limits (`P/D <= 1280`, `I <= 320 / 1280`) apply instead. This is safe unless `v_idle_tq_i` stays above `320` for 480 ms after idle exit without ramp-out (`0xC936.0`) being active; for any future cold-idle bump above `1120 rpm`, keep `0x73A34 = 0x7E8E2 - 96 rpm` in mind.
- **No headroom left on `m_mon_pedal_manual` (`0x7E75C`) in `v2`.** Both `v2` Normal and Sport sit up to `-0.78%` (`+0.00%` worst in ADC domain at `6750 rpm / 219 ADC`) under `0x7E75C`. Future pedal edits cannot raise those cells without raising `0x7E75C` (and updating `0x73EDC`).
- **`0x709BC = 1024` vs `0x73A80 = 1280`.** Leaves `256` main units (`8 Nm`) margin against `mon_idle_tq_check` reason 4. Do not raise `0x709BC` past `1280` without also raising `0x73A80` (and `0x73EDC`).
- **Two unused bytes in `0x73A00–0x73ADD`**: `0x73A28 = 2` (0 in TD/TH/TM/WA) and `0x73A5B = 255` — unread by code, covered by `0x73EDC`.

### 5.2 Level-3 watchdog Q/A items (DO NOT RENAME / DO NOT TOUCH)

All **36 protected Level-3 ranges** from `simtec75_O7583.json` (`0c7344–0c799c`, task `0x59`, Q/A checksum `0xE7C4`) were checked against `v2`: **zero overlap**. They are the self-test's own maps, not those of the real monitor ([40](40_watchdog_level2.md)): `0x75A7E`, `0x75A86`, `0x75C86`, `0x75F22`, `0x76BDC`, `0x7810A`, `0x7811A`.

### 5.3 Relevance to owner complaints

- The Level-2 monitor causes none of the owner's complaints while no fault is latched. A tripped light reaction feels completely flat with a hard **1504 rpm** rev limit until key-off/DTC clear (read fault id `0x45`, sub-code `0xCAB7`).
- Every driveability-targeted calibration edit in `v2` (`0x703F6–9`, `0x7012B`, `0x70696`, pedal maps, damping, idle targets, `0x709BC`, `0x73EDC`) is verified inside all L2 bounds.

---

## 6. Open questions

- **Exact Nm/unit scale of `m_mon_tq_from_load` (`0x909DA`) / `m_mon_tq_max_curve` (`0x90A2E`)**: `1 mon unit = 64 main units` is proven by code; `main unit = 1/32 Nm` (so `1 mon unit = 2.0 Nm`) remains `med` confidence pending dyno/torque-spec confirmation.
- **Exact meaning of `0x73A28` (`2` on Z16XER, `0` on Z18XER) and `0x73A5B` (`255`)**: no code references found in `0a4f16–0a88b4` or `functions.tsv`; likely unused/spare fields in the L2 cal block.
- **`0x73A52` (`12`) / `0xCF11` / `0xCF13` exact watchdog frame field meanings**: requires checking `099b88` SSC frame specification (outside this package).
- **Cold-idle `< 0 °C` transient check on `v2`**: verify via live `$23` read of `0xCAC5`, `0xD3B8`, `0xFD6E.8/.9` whether `v_mon_idle_state = 0` (due to `1200 > 0x73A34 = 1120`) produces any debounce increments on `0xCB84`/`0xCB81` during gentle pedal pull-aways when cold.
