# 36: Cruise control (`0b338e`–`0b4c10`, `0d2220`, Level-2 interface `0a5fa0`/`0a605e`)

Work package W11. Companion symbol table: [`symbols/31_cruise.tsv`](../symbols/31_cruise.tsv) (151 rows: 25 functions, 17 RAM vars, 109 cal/map rows). Read directly from the disassembly in `ecu/simtec75/re/decomp/*.c`, cross-checked against `SA58300A.dr`, `SA58300A_custom_v2.dr`, all six other `O7583` `.dr` files (`SD/VA/VD/VF/XA` Z16XER, `WA` Z18XER), `O758301C.BIN`, and the CIM firmware RE (`ecu/cim/re/`).

---

## 1. What the package covers

- All 21 `cru_` functions (`0b338e`–`0b4c10`) — task scheduler, init, adaptive-flash persistence, cancel/suspend checks, status/devctl, PI+FF speed controller, fuel-cut gate, state machine, setpoint ramp, command apply, stalk decoder, and Tustin speed filter.
- `0d2220` (`tq_demand_cruise_maxsel`) — cruise/pedal max-select feeding the torque target path.
- Interface summary of `0a5fa0` (`mon_cruise_init`) and `0a605e` (`mon_cruise_check`) — Level-2 monitor slot 2 cruise checks and its 7 calibration bytes `0x73A04..0x73A59`.
- Upstream stalk input path from HS-CAN `0x380` in `0b0c80` (`can_rx_380`), downstream uses of cruise outputs (`0b015c`, `0b05b0` CAN `0x110`, `0cc570` DPID `2021`/`1915`, `0d566e` `eng_pedal_state_flags`, `0d997c` `eng_state_machine`), and `v_vmax_kmh` (`0xC8B6`) in `0b852e` / `0c885c`.
- All **84 real Cruise calibration items** in the map pack (88 reported minus 4 misattributed thermostat maps `0x77C06..0x77C36`), plus the 7 Level-2 monitor cruise scalars (`0x73A04..0x73A59`).

**Stock vs custom v2:** zero cruise calibration bytes and zero Level-2 monitor cruise bytes differ between `SA58300A.dr` and `SA58300A_custom_v2.dr`. (All differences in `0x73A00..0x73A7F` are at `0x73A23`, `0x73A53–54`, `0x73A68–6C`, outside the cruise monitor scalars.)

---

## 2. How it works

### 2.1 Architecture and execution rates

Configured by `FD74.8` (variant coding DID `0x2E` bit `0x10`). If clear, `cru_task` clears fault ids `0x0E–0x11` every pass (`0b3416..0b342e`).

- **10 ms (`cru_task` [0b338e](../decomp/0b338e.c), task `0x2A`):**
  1. `cru_speed_filter` (`0b4c10`): bilinear (Tustin) low-pass `0xE694` → `0xD1AC` (`v_veh_speed_f`, km/h·128), `n = cal 0x70433 = 60` (`τ ≈ 300 ms`).
  2. Every pass (if `FD74.8`): `cru_cancel_conditions` (`0b35d2`), `cru_deviation_cancel` (`0b379c`), `cru_status_devctl` (`0b3926`), `cru_switch_decode` (`0b4600`).
  3. Command arbitration (`0b33a6..0b33de`): `FD3C.8` (cancel) → `v_cru_cmd = 1`; else `FD3C.9` (suspend) → `2`; else `v_cru_switch_cmd` (`0xC7DC`) if it is `1`, current `0xC7BD == 0`, or divider `0xC7BF == 9`.
  4. Mirrors `0xC7C2` → `0xC7C0` (DPID `2021`, `0cd13c`) while active, clearing `0xC7C2` except bits `0..1` on the rising edge of `FD3C.14`; bit 1 of `0xC7C0` is set when `v_cru_cmd ∉ {1, 2}`.
- **100 ms (when `0xC7BF == 0`, reloaded to `9`; also immediately on `v_cru_cmd == 1` while `FD3C.14` set, `0b347a..0b348e`):**
  1. `v_veh_accel` (`0xD180`) = `Δ(0xD1AC)` per 100 ms (sat s16; `46 ≈ 1.0 m/s²`).
  2. `cru_state_machine` (`0b3ed2`) → `cru_setpoint_ramp` (`0b4126`) → `cru_speed_controller` (`0b39dc`).
  3. Decrements startup divider `0xC7BE` (init `9` = 0.9 s in `0b3494`).
- **20 ms (alternate calls of task `0x81`):** `tq_demand_cruise_maxsel` ([0d2220](../decomp/0d2220.c)).

### 2.2 CAN `0x380` stalk input & physical switch mapping (Open Question resolved)

In `can_rx_380` ([0b0c80](../decomp/0b0c80.c) at `0b0d14..0b0d28`), HS-CAN ID `0x380` byte 0 (sent by the CIM) is unpacked into `FD32` / `FD34`:

| `0x380` byte 0 | ECU flag | `0xC7DD` bit (`0b4600`) | CIM `v_stalk_cru_wiper_bits` (`0x24D7`) | Role (`c_cru_config = 0xE004`, bit 1 = 0) |
|---|---|---|---|---|
| bit 2 (`0x04`) | `FD32.0` | bit 0 (`0x01`) | cruise bit 2 | **Switch A = SET / +** (tap off: SET, tap on: +2 km/h, hold: ACCEL) |
| bit 1 (`0x02`) | `FD32.1` | bit 1 (`0x02`) | cruise bit 1 | **Switch B = RES / −** (tap off: RESUME, tap on: −2 km/h, hold: DECEL) |
| bit 0 (`0x01`) | `FD32.3` | bit 4 (`0x10`) | cruise bit 0 | **Cancel** (0 / O button; only accepted when `FD32.2 == 1`) |
| bit 3 (`0x08`) | `FD34.2` | — | — | error/invalid (clears `FD32.0..3`, sets `FD34.3`, `0b0ef0..0b0f1c`) |
| bit 4 (`0x10`) | `FD32.6` | — | bit 4 (cruise parity) | odd parity over `(alive 0xC78B + FD32.5 + FD32.0 + FD32.3 + FD32.1 + FD32.6)` (`0b0e72..0b0e9e`) |
| bit 5 (`0x20`) | `FD32.5` | — | — | cruise bit included in parity check |

- `FD32.2` is the virtual "main switch ON" flag set by `can_rx_380` (`0b0f0e`) when no alive-counter error (`FD34.1`, unless `cal 0x7047A`), no `FD34.2`, no parity error (`FD34.9`), no `FD32.4` (parity debounced to `cal 0x700CD = 10`, unless `0x7047A`), and no lost-comm/fault flags (`FDA8.10`, `FD30.4/.5`). If any fails, `0b0f14..0b0f1c` clears `FD32.0..3` and sets `FD34.3`.
- Cross-check with CIM firmware RE ([`ecu/cim/re/notes/03_stalks_swc_and_cancel.md`](../../../cim/re/notes/03_stalks_swc_and_cancel.md), `stalk_cruise_sm` @ `0x0E51D4`): the Astra-H stalk buttons are `sw 0x15` = Cancel, `sw 0x16` = Set+, `sw 0x17` = Res−, matching bit 0 / bit 2 / bit 1 above. (Note: `c_cru_config` bit 1 = 0 keeps A = +/ACCEL and B = −/DECEL; bit 1 = 1 would swap their active roles. CIM binary is not in the repo, so the exact `sw 0x15..0x17` → `0x380` bit wiring is inferred as matching the order; confirm once with DPID `1915` bits 0..2 while pressing each button.)

### 2.3 Stalk decoder (`0b4600`, table `0x90D4A`)

`0xC7DC` commands: `0` none, `1` off/cancel, `2` suspend, `3` tap+, `4` tap−, `5` resume, `6` accel, `7` set, `8` decel.
`c_cru_config` (`0x70530`) = **`0xE004`** (bits 15, 14, 13, 2 set; bits 0, 1, 5, 6 clear).

- **States `0xC7E0`:** `0` idle → `1` A pressed → `2` A held (`> cal 0x70316 = 30` passes = 300 ms); `3` B pressed → `4` B held (`> 300 ms`); `5` cancel/main-off.
- **Short press (`<= 300 ms`, `timer > cal 0x7033F = 0`):**
  - Switch A release: inactive & inside `(vset_min, vset_max)` & `timer >= cal 0x702E7 (0)` → `cmd 7` (**SET**); active & in `(vmin, vmax)` & `status != 2` → `cmd 3` (**TAP+**, `0xC7DE++`); active & driver override (`status == 2`) → `cmd 7` (**SET** current speed).
  - Switch B release: inactive & inside `(vset_min, vset_max)` & `vtarget != 0` & `(v - vtarget) <= 0x70896` (70 km/h) & `(vtarget - v) <= 0x7089E` (70 km/h) → `cmd 5` (**RESUME**); active & in `(vmin, vmax)` & `status == 1` & (`state != 1` or `|v - vtarget| <= 0x7089C` = 2.0 km/h) → `cmd 4` (**TAP−**, `0xC7DE--`).
  - *Added 2026-12-22:* in steady hold (`state == 1`) with the car more than 2 km/h off target (`0x7089C`), A sets the current speed instead of stepping and B does nothing. While resuming (`state == 6`) likewise.
- **Hold (`> 300 ms`):** A while active (`status == 1`) → `cmd 6` (**ACCEL**); B while active (`status == 1`) → `cmd 8` (**DECEL**). On release from inactive (or override): A → SET (`cmd 7`), B → RESUME (`cmd 5`) if in the ±70 km/h window.
- **Cancel / Main off (`state 5`):** held `> cal 0x7033F (0)` → `cmd 1` (OFF); main off (`0xC7DD == 0x20`) also sets `FD3C.6` (erase target). Reason `0x08` (since bit 15 = 1).
- **Fault checks** (when KL15 `FD8A.11` and `v > cal 0x7088C` = 20 km/h):
  - `id 0x11` (P0565) sym 4: A+B pressed simultaneously (`(0xC7DD & 3) == 3`).
  - `id 0x10` (P0566) sym 3: (A or B) AND (`0xC7DD & 0xC7DF`) (`0xC7DF = 0x30` = cancel/main-off).
  - `id 0x0E` (P0568) sym 1: A pressed AND both brake switches (`FD40.8 && FD40.9`).
  - `id 0x0F` (P0567) sym 2: B pressed AND both brake switches.
  - `id 0x0D` (P0569) sym 5 / `id 0x0C` (P0570) sym 6: gated by `c_cru_config.6 = 0` (**disabled**; thresholds `0x708B8 = -32768`, `0x708BC = 32767`).

### 2.4 Engagement, cancel, suspend and fault conditions

**Cancel / inhibit (`FD3C.8`, `0b35d2`):**
- **Erase target (`FD3C.6`, `0b366c..0b36b4`):** latched fault `FD3C.7` (`v_thr_limp_level 0xC804 != 0`, brake switch plaus `FD2C.8`, ids `0x0D..0x10`, Level-2 monitor cruise fault `FD3E.6`), OR ids `0x0A` (P0704 clutch), `0x0C` (P0570), `0x11` (P0565), OR engine stopped (`FDBE.0`), crank (`FDBE.1`), soft rev limiter (`FD5E.5`), startup delay (`0xC7BE != 0`). Reason `0x40` (fault) / `0x10`.
- **Brake / clutch (`0b36b8..0b36d8`):** brake light (`FD40.8`), brake test (`FD40.9`), or clutch switch (`FD40.7` in manual `v_trans_mode == 0`). Reason `0x04`.
- **`FD34.5` (`0b36da..0b36f2`):** disabled (`cal 0x704B6 = 0`).
- **Operating envelope (`0b36f4..0b3740`):** `20 km/h <= v <= 255 km/h` (`0x7088C..0x7088A`), accel OOR count `0xC7C3 <= 43` (`440 ms`, outside `-92..+230` ≈ `-2.0..+5.0 m/s²`), `rpm/32 <= 213` (`6816 rpm`, `0x7026E`), `v_rpm_grad <= 127` (`0x709EC`, bypassed by `FD2E.13`), **brake pressed once since start** (`FD3C.11`, required by `cal 0x70476 = 1`). Reason `0x10`.
- **TCS/ESP (`0b3742..0b376a`):** `c_cru_config.2 = 1`, cancels when `FD3C.12` (`FD72.1` torque reduction debounced `cal 0x702DA = 4` = 40 ms) or `FD3C.13` (`FD3A.1 && !FD3A.2` debounced `cal 0x70308 = 4` = 40 ms). Reason `0x20`.
- **VSS fault P0500 (`FDA0.3`, `0b376c`):** reason `0x40`. **CAN stalk fault (`FD34.3`, `0b3782`):** reason `0x80`.

**Suspend (`FD3C.9`, `0b379c`):**
- Battery `0xCD3A < cal 0x70413` (`98` = 9.8 V): sets both `FD3C.9` and `FD3C.6` (erases target), reason `0x10`.
- Gear `< 2` (`v_gear 0xCBC5 <= 1`, including gear `0` whenever `FD40.13` "engaged" clears!): reason `0x20`.
- Over/underspeed duration (only in state `1` hold): `v > target + 0x708A4` (`5.0 km/h`) for `> 0x7077C` (`6000` = 60 s), or `v < target - 0x70890` (`10.0 km/h`) for `> 0x7077A` (`6000` = 60 s).
- Speed deviation in hold: `v > target + 0xD18A` (50 km/h default) or `v < target - 0x7088E` (50 km/h).
- Ratio deviation (manual `v_trans_mode == 0`): `|ratio - ratio_engaged| / ratio_engaged > 77/256` (~30%, `cal 0x7029E`).

### 2.5 Max set speed (`0xC8B6`) and learned resume window (`0xD18A` / `0xC7C1`) (Open Questions resolved)

- **`0xC8B6` (`v_vmax_kmh`):** set by `drv_vmax_select` ([0b852e](../decomp/0b852e.c)) to `cal 0x70441 = 240 km/h` (or NVM `0xC8B7`, clamped `>= cal 0x70443 = 170 km/h`, when `FD48.8` is set; overridden by `cal 0x7043B` if non-zero — `0` here — in `0c885c`). Both `cru_state_machine` (`0b3ed4`) and `cru_switch_decode` (`0b4602`) compute:
  `v_cru_vset_max (0xD1AA) = min(cal 0x708AE (255), (0xC8B6 - cal 0x7043F (2)) * 128) = 238 km/h (0x7700)`.
- **`0xD18A` (`v_cru_resume_window`) & adaptive flash `+0xCC..+0xCE`:** `cru_load_learned` (`0b34c4`, called by `nvm_app_restore_all 0dcc36`) reads 3 bytes at adaptive flash `+0xCC`, `+0xCD - 1`, `+0xCE - 2` and runs a **2-of-3 majority vote** into `0xC7C1`. If `0xC7C1 == 0`, `0xD18A = cal 0x708A2` (`6400` = 50 km/h); otherwise `0xD18A = 0xC7C1 * 128` km/h. `0b3548` (`cru_store_learned`) writes `[0xC7C1, 0xC7C1+1, 0xC7C1+2]` back to `+0xCC..+0xCE` when called by `nvm_store_all` (`0df7d4` at `0df954`). **Nothing in `O758301C` ever writes a non-zero value to `0xC7C1`**, so in practice `0xD18A` stays at `50 km/h` unless those adaptive flash bytes were pre-populated externally. (Note: `0xD18A` is the *overspeed abort window while in hold* in `0b38ae`, **not** the resume-press acceptance window — the resume-press acceptance window is `0x70896` / `0x7089E` = ±70 km/h in `0b4600`.)

### 2.6 Set-point state machine, ramp, PI+FF controller

- **State machine (`0b3ed2`, table `0x90D16`):** `0xC7D8` = `0` off, `1` hold, `2` tap+, `3` tap−, `4` set, `5` accel, `6` resume, `7` decel. On `cmd == 1` (cancel) or `2` (suspend), `0b3f6c` **immediately clears `FD3C.14`** and sets state `0` (also latching current clamped speed as target if leaving accel/decel, and erasing `0xD19C` if `FD3C.6` or leaving decel during driver override).
- **Command apply (`0b440e`, table `0x90D3E`):** tap ± adjusts `0xD19C` by `0xC7DE * 2.0 km/h` (`0x708AA`), rejected if delta from actual speed exceeds `20 km/h` (`0x70894`). Set (`cmd 7`) clamps actual speed into `[25, 238] km/h` (optional accel offset `0x90D0E` disabled since `0x704E6 = 0`). Accel (`6`) targets `vset_max` (`FD3E.10`); Decel (`8`) targets `vset_min` (`FD3E.11`; `c_cru_config.5 = 0` so it never auto-offs below `25 km/h`).
- **Set-point ramp (`0b4126`):** `v_cru_vref (0xD19A)` ramps toward `v_cru_vtarget (0xD19C)` every 100 ms:
  - Base step (`0x90D26`): default `46` (`1.0 m/s²`); tap+/accel `25` up / `37` dn (`0x704F4/4EE`); tap−/decel `23` up / `46` dn (`0x704F6/4F0`); resume `37` up / `37` dn (`0x704F8/4F2`).
  - Time scale `0xC7DB` (`0x90D32`): `m_cru_ramp_tapup_t` (`0x90CFE`: `128→255`), `m_cru_ramp_tapdn_t` (`0x90D06`: `72→255`), `m_cru_ramp_resume_t` (`0x90CF6`: `180→130`).
  - Speed fade (states 2/5/6 only, `0b4202..0b4266`): `255` below `80 km/h` (`0x7042D`), linear fade to `179/255` (`0x700D3`) at `180 km/h` (`0x7042C`).
  - Near-target scale (`|0xD190| < 5.0 km/h`, `0x7089A`): multiplies `0xC7DA` by `0x90CE6` (resume: `232,69,13,171,255`) or `0x90CEE` (other: `255,116,13,116,255`) over `ref - target ∈ [-4, +4] km/h`.
  - Combined factor `min(0xC7DB, 0xC7DA)`, minimum step `1`. Lead/lag clamp: `vref` stays within `[v - 3.0, v + 3.0] km/h` (`0x70898 / 0x70892`).
- **PI + FF controller (`0b39dc`):** controller state `0xC7C7` = `0` off, `1` ramp-out, `2` controlling.
  - Error `e = vref - v` (`0xD198`). Soft deadband (`0b3a82..0b3ade`): for `|e| < 0.80 km/h` (`0x708A0 = 102`), `e_s = e * 138/256` (`0x70431`); outside, continuous offset so there is no step jump.
  - Gains (rpm32 axis `0x74028`): **`Ki = m_cru_ki (0x75C7C) = 20..23`** → `0xC7C9`; **`Kp = m_cru_kp (0x75CF4) = 15..17`** → `0xC7CA`. Gear gain `Kg` (`0x90C72` manual, gears 2..5): **`58, 83, 103, 128`** → `0xC7CB`.
  - **Integral `0xD194` (0..`0x7FFF`):** on engagement (`FD3C.15`), initialised to `m_cru_i_init_man (0x90CC6) << 8` (19..98 → `4864..25088`, ~15..77%). Each 100 ms: `ΔI = e_s * Ki * Kg / 2048` (scaled by `0x70187 = 115/256 ≈ 0.45` when `v_cru_state != 1`); frozen on driver override in hold (`state == 1 && 0xD18E < 0xE4BE`); anti-windup blocks negative ΔI at `0xD18E == 0` and positive ΔI at `0xD18E == 0x7FFF`.
  - **P + FF `0xD196` (clamped `±0x4000`, added `×2`):**
    - Steady (`v_cru_ramp_step == 0`): `P = e_s * Kp * Kg / 128`; exiting ramp (`FD3E.0`), slews toward `P` at `0x701F2 << 5` (`255*32 = 8160` per 100 ms).
    - Ramping (`0xD1A0 != 0`): `FF = ±map(0x90CA2/0x90CAE) << 7` (`0b3ca0..0b3ce6`), blended as `FF * (Kg << 2) / 256 + P * (0x7018D = 179/256)`.
  - **Output `0xD18E` (0..`0x7FFF`):** `clamp(I + 2*P_FF, 0, 0x7FFF)`, rate-limited to **`cal 0x705C6 = 1638` (5.0%) per 100 ms** (bypassed on the engagement pass `FD3C.15`).
  - **Ramp-out (`0xC7C7 == 1`, triggered by suspend `cmd == 2`):** decrements `0xD18E` by `m_cru_rampout (0x90C82, 970..2425 per 100 ms ≈ 3.0..7.4%/100 ms)` until `0`. On cancel (`cmd == 1`), `0xC7C7` jumps directly to `0` and `0xD18E = 0`.
  - **Filtered demand `0xD192`:** lerps toward `0xD18E` with alpha **`0x70130 = 102/256` (0.40) rising**, **`0x7012F = 26/256` (0.10) falling** per 100 ms → `0xC7C8 = m_cru_pedal_equiv (0x90C8A)`. CAN `0x110` byte 3 sends `max(pedal 0xCB36, 0xC7C8)` (`0b0602..0b0616`).
- **Fuel-cut gate (`0b3e40`):** when `ctrl_state == 2`, `FD3E.1` (demand ≈ 0, hyst `655/1311` ≈ `2%/4%`), `FD3E.2` (error `> -13` / `< -26`), `FD3E.3` (error `> -39` / `< -144`), and `FD3E.4` (`FD3C.14 && 0xD192 > 32113`). Read by `eng_pedal_state_flags` (`0d566e`) and `eng_state_machine` (`0d997c`).

### 2.7 Handover to pedal & torque path (`0d2220`)

In `tq_demand_cruise_maxsel` ([0d2220](../decomp/0d2220.c), 20 ms):
- While `FD3C.14` set: `0xE5EC = max(0xD18E, 0xE4BE)`; sets `FD70.6` (`cruise >= pedal`) and `FD70.7` (`cruise > pedal`).
- While `FD3C.14` clear: `0xE5EC = 0xE4BE`; clears `FD70.6/.7`.
- `0xE5EE = min(0xE5EC, 0x8000)` → feeds `tq_target_from_demand` (`0d0bde`) → `0xE4E6` → **load-change damping (`0d1538`)**.

**Key finding on cancel/suspend handover:** `cru_state_machine` (`0b3f6c`) clears `FD3C.14` **immediately** on both cancel (`cmd 1`) and suspend (`cmd 2` — brake, clutch, gear < 2, ratio dev). Therefore, **`0d2220` drops `0xD18E` out of `0xE5EC` on the very next 20 ms pass**, even while `cru_speed_controller` is still ramping `0xD18E` down in `ctrl_state == 1`! The `m_cru_rampout` ramp does **not** soften torque cut at the wheels — it only drives `0xD192` / CAN `0x110` byte 3 (`0xC7C8`), `cru_fuelcut_gate`, and the Level-2 monitor mirror. The actual wheel-torque drop on cancel/clutch/brake relies completely on the shared downstream **load-change damping (`0d1538`)**.

### 2.8 Level-2 monitor interface (`0a5fa0`, `0a605e`)

Slot 2 of the Level-2 monitor (`mon_cruise_check`, [0a605e](../decomp/0a605e.c)):
- Mirrors `0xD18E >> 8` into `0xC7CC` (with complement `0xC7D2`) while `FD3C.14` is set, and holds `0xC7CC` for `0x73A3E = 85` monitor cycles after `FD3C.14` clears (countdown `0xC7CD`/`0xC7D3`).
- When `FD74.8 && c_mon_cruise_can (0x73A59 == 1)`: validates `0x380` alive counter `0xC78B` (timeout `0x73A41 = 4` cycles), parity over `(0xC78B + FD32.5 + FD32.0 + FD32.3 + FD32.1 + FD32.6)` (debounce `0x73A3D = 4` → `FD3E.8`), and speed byte `0xD1AD >= 0x73A58` (`9` = `18 km/h`).
- On failure (debounced `0x73A04 = 1`, limit `0x73A13 = 12`): sets **`FD3E.6`**, forces `0xC7CC = 0`, and causes `cru_cancel_conditions` (`0b3666`) to latch `FD3C.7` and cancel cruise.

---

### 2.9 What the buttons could do instead (asked by the owner 2026-12-22)

| | Needs |
|---|---|
| Step per click (`0x708AA`), how long a press counts as a hold (`0x70316`, up to 2.55 s), how fast a hold speeds up (`0x704F4`, 2 km/h per s) or slows down (`0x704F0`, 3.6 km/h per s), lowest set speed (`0x708B0`), brake once before first use (`0x70476`) | calibration |
| **Chosen: hold jumps to multiples of 10, click 2 km/h.** (v5 on the stock program meanwhile: 10 km/h per click.) Built in p2 (`../../program/patches.py`, `cruise_snap`): in states 2 and 4 the press timer `0xC7E1` stands still at `0x70316` + 1, so it times the jumps; both buttons share the stores at `0b4bac` / `0b4bb4` | program |
| Other hold and click combinations, small click and big hold or the reverse, SET or the end of a hold rounded to a multiple | program |

---

## 3. Per-function table

| Addr | Name | Rate / Caller | Role |
|---|---|---|---|
| `0b338e` | `cru_task` | 10 ms task `0x2A` | Main cruise task; 100 ms divider for controller |
| `0b3494` | `cru_init` | init | Resets cmd, dividers `0xC7BF/C7BE = 9`, calls sub-inits |
| `0b34c4` | `cru_load_learned` | `0dcc36` | Adaptive flash `+0xCC..+0xCE` 2-of-3 vote → `0xC7C1` → `0xD18A` |
| `0b3548` | `cru_store_learned` | `0df7d4` (`0df954`) | Writes `[C7C1, +1, +2]` to adaptive flash `+0xCC..+0xCE` |
| `0b35a0` | `cru_counters_reset` | `cru_init` | Clears `0xD186/88`, `0xC7C2/C3/C5`, `FD3C.7/.11` |
| `0b35ba` | `cru_devctl_inhibit_start` | `0dfd7c` | Optional `FD3C.10` inhibit timer (disabled: `0x70477=0x706F8=0`) |
| `0b35d2` | `cru_cancel_conditions` | 10 ms (`cru_task`) | Sets `FD3C.6/.7/.8/.11/.12/.13` and `0xC7C2` |
| `0b379c` | `cru_deviation_cancel` | 10 ms (`cru_task`) | Sets `FD3C.9` (gear<2, ubatt, over/underspeed, ratio dev) |
| `0b3926` | `cru_status_devctl` | 10 ms (`cru_task`) | Sets `0xCB7F` (`0..3`); `$AE` devctl bit 2 → `FD3C.10` |
| `0b39b6` | `cru_devctl_inhibit_cb` | timer `0x1A` | Clears `FD3C.10` |
| `0b39ba` | `cru_controller_reset` | `cru_init` | Clears `0xC7C7`, `0xC7C8`, `0xD18E..0xD198` |
| `0b39dc` | `cru_speed_controller` | 100 ms (`cru_task`) | PI+FF controller, rate limit, ramp-out, `0xD192`, `0xC7C8` |
| `0b3e38` | `cru_fuelcut_gate_init` | `cru_init` | Sets `FD3E.1=1`, `FD3E.2=0`, `FD3E.3=0` |
| `0b3e40` | `cru_fuelcut_gate` | `eng_state_machine` | Sets `FD3E.1..4` fuel-cut permissions |
| `0b3ecc` | `cru_state_reset` | `cru_init` | Clears `0xC7D8 = 0` |
| `0b3ed2` | `cru_state_machine` | 100 ms (`cru_task`) | State `0xC7D8` (`0..7`), `0xD1AA`, clears `FD3C.14` on cancel/suspend |
| `0b4126` | `cru_setpoint_ramp` | 100 ms (`cru_task`) | Ramps `0xD19A` toward `0xD19C` with time/speed/near-target scaling |
| `0b440e` | `cru_command_apply` | `cru_state_machine` | Applies tap±, accel, set, decel |
| `0b45b4` | `cru_switch_init` | `cru_init` | Resets decoder, heals `0x0C/0x0D`, sets `0xC7DF` |
| `0b4600` | `cru_switch_decode` | 10 ms (`cru_task`) | Stalk decoder, faults `0x0C..0x11`, tap/hold logic |
| `0b4bea` | `cru_speed_filter_init` | `cru_init` | Computes Tustin filter coeffs `0xD1AE/0xD1B0` |
| `0b4c10` | `cru_speed_filter` | 10 ms (`cru_task`) | Tustin LPF `0xE694` → `0xD1AC` |
| `0d2220` | `tq_demand_cruise_maxsel` | 20 ms (task `0x81`) | `0xE5EC = max(0xD18E, 0xE4BE)` if `FD3C.14` else `0xE4BE` |
| `0a5fa0` | `mon_cruise_init` | Level-2 init | Clears `FD3E.5..9` and mirror vars `0xC7CC..0xC7D7` |
| `0a605e` | `mon_cruise_check` | Level-2 slot 2 | Mirrors `0xD18E>>8`, validates `0x380` alive/parity/speed → `FD3E.6` |

---

## 4. Calibration items read (key values)

All **6 Z16XER `O7583` files (`SA/SD/VA/VD/VF/XA`) are identical** on all cruise scalars. Custom **v2 equals stock `SA58300A`** on every cruise item and Level-2 cruise monitor item. Only Z18XER (`WA`, comparison only) differs on the marked rows.

### Scalars (selected key values; complete list in `31_cruise.tsv`)

| Addr | Name | Type | SA / v2 | Physical / meaning | WA (Z18) |
|---|---|---|---|---|---|
| `0x70530` | `c_cru_config` | u16 | `0xE004` | b15 main/cancel, b14 sw A, b13 sw B, b2 TCS cancel; b6/b5/b1/b0=0 | same |
| `0x7088C` / `0x7088A` | `c_cru_vmin` / `c_cru_vmax` | u16 | `2560` / `32640` | `20` / `255 km/h` operating window | same |
| `0x708B0` / `0x708AE` | `c_cru_vset_min` / `c_cru_vset_max` | u16 | `3200` / `32640` | `25` / `255 km/h` (clamped by `0xC8B6 - 0x7043F = 238`) | same |
| `0x708AA` / `0x70894` | `c_cru_tap_step` / `c_cru_tap_delta_max` | u16 | `256` / `2560` | `2.0 km/h` per tap, `20 km/h` max delta from `v` | same |
| `0x70896` / `0x7089E` | `c_cru_res_win_hi` / `c_cru_res_win_lo` | u16 | `8960` / `8960` | `±70 km/h` resume acceptance window | `25600` (200) |
| `0x708A2` / `0x7088E` | `c_cru_resume_win_def` / `c_cru_underspeed_abort` | u16 | `6400` / `6400` | `±50 km/h` immediate suspend window in hold | same |
| `0x708A4` / `0x70890` | `c_cru_overspeed_thr` / `c_cru_underspeed_thr` | u16 | `640` / `1280` | `+5` / `-10 km/h` counters (60 s limit `0x7077C/77A`) | `1280` (+10) / same |
| `0x7089C` | `c_cru_tapdn_hold_diff` | u16 | `256` | `2.0 km/h` `|v - target|` gate in hold | `204` |
| `0x70892` / `0x70898` | `c_cru_vref_lead_max` / `c_cru_vref_lag_max` | u16 | `384` / `384` | `±3.0 km/h` ref lead/lag clamp | same |
| `0x708A0` / `0x70431` | `c_cru_err_deadband` / `c_cru_err_gain_db` | u16 / u8 | `102` / `138` | `±0.80 km/h`, gain `0.54` inside deadband | same |
| `0x7089A` | `c_cru_ramp_near_err` | u16 | `640` | `5.0 km/h` near-target ramp scale trigger | same |
| `0x704EE..0x704F8` | `c_cru_ramp_*` | u16 | `37,46,37,25,23,37` | dn tap, dn decel, dn res, up tap, up decel, up res | `F4=37, F6=46` |
| `0x7042D` / `0x7042C` / `0x700D3` | `c_cru_ramp_spd_fade_*` | u8 | `80` / `180` / `179` | ramp speed fade `80→180 km/h` down to `0.70` | `60/140/128` |
| `0x70187` / `0x7018D` / `0x701F2` | `c_cru_ki_ramp_scale` / `kp_ramp` / `prop_slew` | u8 | `115` / `179` / `255` | `0.45` I-scale, `0.70` P-scale, `8160` slew | `18D=128` |
| `0x705C6` | `c_cru_demand_rate` | u16 | `1638` | `5.0 %` max slew of `0xD18E` per 100 ms | same |
| `0x7012F` / `0x70130` | `c_cru_demand_filt_dn` / `_up` | u8 | `26` / `102` | `0.10` dn / `0.40` up lerp alpha for `0xD192` | same |
| `0x705C0` / `0x705BE` | `c_cru_fc_dem_lo` / `_hi` | u16 | `655` / `1311` | `2.0%` / `4.0%` `FD3E.1` fuel-cut gate hyst | same |
| `0x709D8..0x709DE` | `c_cru_fc_err_*` | s16 | `-13,-26,-39,-144` | `FD3E.2/.3` speed-error fuel-cut thresholds | `9DE=-192` |
| `0x7026E` / `0x70413` / `0x70433` | `c_cru_rpm_max` / `ubatt_min` / `speed_filt` | u8 | `213` / `98` / `60` | `6816 rpm`, `9.8 V`, `n=60` (`τ≈300 ms`) | `26E=206` |
| `0x7029E` / `0x702DA` / `0x70308` | `ratio_dev_max` / `tcs_deb` / `esp_deb` | u8 | `77` / `4` / `4` | `30%` ratio dev, `40 ms` TCS/ESP deb | `100/100` |
| `0x70316` / `0x70476` / `0x7043F` | `hold_time` / `need_brake_once` / `vset_max_margin` | u8 | `30` / `1` / `2` | `300 ms`, brake-once req, `-2 km/h` | `316=40` |
| `0x708BA` / `0x708BE` | `accel_oor_lo` / `_hi` | s16 | `-92` / `230` | `-2.0` / `+5.0 m/s²` (440 ms cancel) | same |
| `0x73A04..0x73A59` | `c_mon_cruise_*` | u8 | `1,12,4,85,4,9,1` | Level-2 monitor (step, lim, par, hold, to, vmin, en) | same |

### Maps (all 18 descriptors + 2 standalone split maps)

- `0x75C7C` `m_cru_ki` (split u8, axis `0x74028` rpm32 `[32..188]`): `20,20,20,21,21,21,22,23,23,23` (WA differs)
- `0x75CF4` `m_cru_kp` (split u8, axis `0x74028`): `16,16,15,15,15,15,16,16,17,17` (WA differs)
- `0x90C6A`/`90C72`/`90C7A` `m_cru_kgear_{at,man,ez}` (step u8, gear `[2..5]`): manual `58,83,103,128` (WA differs)
- `0x90C82` `m_cru_rampout` (u16, rpm32 `[25..156]`): `970,1507,1901,2130,2425`
- `0x90C8A`/`90C96` `m_cru_pedal_equiv{,_ez}` (6×6 u8, rpm32 × demand `[0..32768]`): manual `0..255` (`90C96` WA differs)
- `0x90CA2`/`90CAE` `m_cru_ff_{accel,decel}` (10×5 u8, rpm32 × |step| `[0,5,12,23,37]`): accel `1..32`, decel `2..12` (WA differs)
- `0x90CBA`/`90CC6`/`90CD2` `m_cru_i_init_{at,man,ez}` (10×4 u8, rpm32 × gear `[2..5]`): manual `19..98` (WA differs)
- `0x90CDE` `m_cru_demand_high` (u16, rpm32 `[16..203]`): flat `32113`
- `0x90CE6`/`90CEE` `m_cru_ramp_near_{res,up}` (u8, `ref-target` `[-4..+4 km/h]`): `232,69,13,171,255` / `255,116,13,116,255` (WA differs)
- `0x90CF6`/`90CFE`/`90D06` `m_cru_ramp_{resume,tapup,tapdn}_t` (u8, `[0,5,12,21,50]`×100 ms): `180..130` / `128..255` / `72..255` (WA differs)
- `0x90D0E` `m_cru_set_offset` (u16, accel `±0.8 m/s²`): `32730..32806` (unused, `0x704E6=0`)

---

## 5. Implications for owner complaints & calibration changes

- **Lift-off / tip-in harshness & load-change damping:** Cruise enters `0xE5EE` *before* `tq_target_from_demand` (`0d0bde`) and load-change damping (`0d1538`). Pressing the pedal beyond cruise smoothly takes over via `max()`, freezing the integral term in hold. Cancelling or pressing brake/clutch clears `FD3C.14` immediately — `m_cru_rampout` does **not** reach the torque path — so the snap-off feel on cancel depends entirely on `0d1538`'s tip-out ramp (and any v2 changes to tip-out damping automatically apply to cruise cancel too).
- **Gear-dependent behaviour (factual observation):** `m_cru_kgear_man` (`58, 83, 103, 128`) and `m_cru_i_init_man` (`19..98`) both index `v_gear` (2..5) so cruise gain and initial demand scale with gear ratio; `cru_deviation_cancel` suspends whenever `v_gear < 2` (which also triggers if `FD40.13` "engaged" clears). Per owner preference, do not propose per-gear edits.
- **Level-2 / Level-3 / checksums:** All cruise scalars/maps live inside CRC ranges (`0x70000..0x73ADF`, `0x74000..0x7E9BD`). Level-2 cruise monitor scalars `0x73A04..0x73A59` sit inside `L2_RANGES` (`0x73A00..0x73ADD`) and require Level-2 sum updating. **Crucially, `0x75F62` (`m_cru_i_init_at`) and `0x75F8A` (`m_cru_i_init_man`) are NOT Level-3 Q/A tables** (see §6).

---

## 6. Boundaries with other areas

- Cruise fault bits: `c_cru_config` bit 6 = 0 switches P0569/P0570 off.
- `0d2220` cuts cruise at once on suspend (`cmd 2`), although `ctrl_state 1` ramps out.
- The trailing lines `0b57a8..0b580a` in `decomp/0b4126.c` belong to `cool_thst_ctrl` (`0b559c`): maps `0x90DAE/DBA/DC6/DD2`
  (`0x77C06..0x77C36`) are thermostat targets, not cruise.
- `0x75F62` (`m_cru_i_init_at`) and `0x75F8A` (`m_cru_i_init_man`) are normal cruise maps. The monitoring-chip test map before them
  ends at `0x75F61`.

## 7. Open questions & `$23` drive checks

**RAM variables to log with `$23` (or DPID `02`/`03`) on a cruise test drive:**
- `0xFD3C` (u16: bit 14 active, 11 brake-seen, 8 cancel, 9 suspend, 6 erase, 7 fault), `0xFD3E` (u16: bits 1–4 fuel-cut gates, 6 L2 fault).
- `0xCB7F` (u8: status 0/1/2/3), `0xC7D8` (u8: state 0..7), `0xC7C7` (u8: ctrl_state 0/1/2), `0xC7C2` (u8: cancel reason), `0xC7DD` (u8: stalk bits), `0xC7DC`/`0xC7BD` (u8: raw/eff cmd).
- `0xD1AC` (u16: filtered speed /128), `0xD19A` (u16: ref /128), `0xD19C` (u16: target /128), `0xD18E` (u16: cruise demand), `0xE4BE` (u16: pedal demand), `0xE5EE` (u16: final demand), `0xD194` (u16: I term), `0xD196` (s16: P+FF term), `0xD192` (u16: filtered demand), `0xC7C8` (u8: pedal equiv).
- DPID `02` byte 6 (`PID 1915`) and byte 7 (`PID 2021` = `0xC7C0`) already expose switch bits, brake/clutch, speed window, active flag, and cancel reason without `$23`!

**Open questions:**
1. **Confirm stalk A/B → `0x380` bit wiring on the car:** DPID `1915` bits 0/1/2 while tapping SET/+, RES/−, and Cancel (expected: bit 0 = SET/+, bit 1 = RES/−, bit 2 = Cancel).
2. **`0xC7C1` / adaptive flash `+0xCC..+0xCE` writer:** nothing in `O758301C` writes a non-zero `0xC7C1`. Reading adaptive flash `+0xCC..+0xCE` (or `$23 0xC7C1` / `0xD18A`) on this car would confirm whether it is `0` (`0xD18A = 50 km/h`) or set externally.
3. **`FD34.5` exact meaning** (`0b36e0`, gated off by `cal 0x704B6 = 0`): trace `0b0b10` / `0b0c80` callers for the AT/body signal behind `FD34.5`.
4. **Feel of cruise cancel vs pedal lift-off:** capture a drive segment cancelling cruise with the stalk button and with brake/clutch (`0xD18E`, `0xE5EE`, `0xE4E6`, rpm/accel) to confirm whether the immediate `FD3C.14` clear matches the owner's perception.
5. **Exact cadence of `mon_cruise_check` (`0a605e`)** slot 2 (to convert `0x73A3E = 85` and `0x73A41 = 4` cycles into ms) — covered by the Level-2 monitor worker.
