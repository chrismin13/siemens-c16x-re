# Spark path and torque-to-angle coordination (Package W2)

Status: **verified against disassembly** for every function in this package (`O758301C` + `SA58300A`, custom v2 `SA58300A_custom_v2.dr`).
Outputs: [23_spark_path.tsv](../symbols/23_spark_path.tsv) (167 rows, 0 `low` confidence) and this note.

## 1. What this package covers

This package traces the complete spark side of torque delivery — from the torque request (`0xE55E`, `0xE578`, `0xE588`, idle D `0xD3B6`, anti-jerk `0xE5FA`) and air-reserve coordination (`0xCFFC`, `0xCFFE`) through the base/optimum ignition maps, intake-flap and temperature corrections, transient load-step retard, knock retard, torque-efficiency conversion, latest-angle floor, and final per-cylinder spark angle written to `0xCC24/25/26/2D` (and complements `0xCD2E..0xCD31`).

Internal spark-angle units (verified from `0xC906` / OBD `$0E` and `0x701D2 = 63` TDC):
- **1 count = 0.375° crank**, **63 (`0x3F`) = TDC**, **larger counts = more advance**.
- **Spark efficiency** (`0xE764/E766/E768/E76A`, `0xD37A/D37C/D380`, `0xCFD8`): u16 Q15 (`0x8000 = 32768 = 1.0`).
- **Torque words** (`0xE508`, `0xE55E`, `0xE5FA`, `0xD3B6`, `0xCFFC`, `0xCFFE`): s16 (`32` counts = `1 Nm`, i.e. `0.03125 Nm/count`).

Functions covered:
- **Coordination & torque-to-spark inputs:** [0d1ed4](../decomp/0d1ed4.c) (`tq_ign_path_filter`), [0ab596](../decomp/0ab596.c) (`tq_air_req_reserve`), [0d0d0a](../decomp/0d0d0a.c) (`tq_to_air_and_spark`), [0d23ee](../decomp/0d23ee.c) (`tq_antijerk`), [0d2758](../decomp/0d2758.c) (`tq_antijerk_enable`), [0bac5c](../decomp/0bac5c.c) (`ign_tq_req_grad`).
- **Base & optimum maps and additive corrections:** [0ba6f6](../decomp/0ba6f6.c) (`ign_base_angle`), [0dc7f0](../decomp/0dc7f0.c) (`ign_spark_map_blend`), [0ba17e](../decomp/0ba17e.c) (`ign_intake_flap_corr_state`), [0ba200](../decomp/0ba200.c) (`ign_intake_flap_corr`), [0aa0c6](../decomp/0aa0c6.c) (`ign_temp_corr_base`), [0aa110](../decomp/0aa110.c) (`ign_temp_corr_weight`), [0bab3a](../decomp/0bab3a.c)/[0bab48](../decomp/0bab48.c) (`ign_trans_retard_init` / `ign_trans_retard`), [0b9be0](../decomp/0b9be0.c) (`ign_adv_sum`), [0ba124](../decomp/0ba124.c) (`ign_opt_sum`).
- **Limits, efficiency conversion, knock & mixture:** [0aa1c8](../decomp/0aa1c8.c) (`ign_retard_lim_calc`), [0aa22e](../decomp/0aa22e.c) (`ign_basic_adv`), [0bae42](../decomp/0bae42.c) (`ign_knock_limit_f`), [0bae8a](../decomp/0bae8a.c) (`ign_knock_retard_eff`), [0bac8a](../decomp/0bac8a.c)/[0bac98](../decomp/0bac98.c) (`ign_tq_angle_init` / `ign_tq_to_eff`), [0d0ca6](../decomp/0d0ca6.c) (`knk_retard_copy_signed`), [0aab24](../decomp/0aab24.c) (`tq_lam_eff_calc`), [0aac38](../decomp/0aac38.c) (`tq_lam_opt_coolant_corr`), [0d4d3e](../decomp/0d4d3e.c) (`sys_cal_copy_f6b8`).
- **Task body & per-cylinder final angle:** [0dc484](../decomp/0dc484.c) (`ign_task_spark_eff`), [0dbc06](../decomp/0dbc06.c) (`ign_cyl_angle_init`), [0dbc5e](../decomp/0dbc5e.c) (`ign_cyl_angle_final`, cranking/after-start only), [0dc0f0](../decomp/0dc0f0.c) (`ign_cyl_angle_final_lo`, normal running).

## 2. How it works

### 2.1 Full chain from requested torque to coil firing angle

```mermaid
flowchart TD
    A["0d1ed4 (10 ms): tq_ign_path_filter<br/>E58E (~E588) -> LP E594 -> blend E590<br/>with E55E by E5A4"] --> B["0ab596 (10 ms): tq_air_req_reserve<br/>CFFC (air setpoint), CFFE (spark cap)<br/>FD24.13 (cat/air reserve active)"]
    B --> C["0d0d0a (task 0x86): tq_to_air_and_spark<br/>E508 = max(0, min(E578, E55E-E61E)<br/>+ idle D D3B6 + anti-jerk E5FA)"]
    D["0d23ee/0d2758: anti-jerk E5FA"] --> C
    E["0bb648: idle D D3B6"] --> C
    C --> F["0bac98: ign_tq_to_eff<br/>D37C = (E508/2) / (E55C * D37E * CFD8)<br/>FD4C.0/FD4A.15 latch -> C927 = C919 - C928 (else 0xFF)"]
    G["0dc7f0 + 0aa110 + 0ba200 + 0ba124:<br/>Optimum angle C919"] --> F
    H["0ba6f6 + 0aa110 + 0ba200 + 0bab48 + 0b9be0:<br/>Base angle C906 (incl. trans retard D36F-0x80)"] --> I["0dc0f0: per-cylinder final angle<br/>CC2x = C906 + knock CB7B..E + trims<br/>clamp to [C1B9, max(C927, C1B9)]"]
    F --> I
    G --> J["0aa1c8 + 0aa22e: latest angle C1B9 = C919 - C1B8"]
    J --> I
    I --> K["CC24/25/26/2D & ~CD2E..CD31<br/>mean CC1B -> coil driver"]
```

Step by step (execution order and gating):

1. **Ignition-path demand filter ([0d1ed4](../decomp/0d1ed4.c), 10 ms):**
   - `0xE592 = max(0, E4E6 - E646)` (net target minus loss = indicated target).
   - `0xE58E = max(0, E592 + (E588 - E592) * c_ignpath_blend / 65536)` (`0d1f54..0d1f78`). Since `0x705C8 = 65535`, `E58E ≈ E588`.
   - `0xE594` is a 2nd-order low-pass filter on `E58E` (`0d1f7c..0d2024`, coefficients `0x70908..0x70910`: `a1 = -27623`, `a2 = 11752`, `b0 = 8207`, `b1 = 16384`, `b2 = 8207`; DC gain `1.00`, half power at about 2.4 Hz at 10 ms).
   - `0xFD70.1` is **set** (`0d1ed8..0d1f24`) when any of: `0x704CE != 0` (0), `FD6E.14` set, overrun `FDBE.4` with `0x704D0 != 0` (0), fuel cut `FDBE.5`, moving (`!FD40.13 && speed > 0x7044B = 255`), flare (`FD42.0` while disengaged or `0x704CF != 0`), `0xC955` not 0/2, or `0x704D1 = 1` with **either** reserve active (`FD24.13 = 1`) **or** idle closed-loop (`FD4E.2 = 1`).
   - Blend factor `0xE5A4` (`0d2028..0d20ae`):
     - Forces `0` while cranking (`FDBE.1`) or during the first `0x7055A = 100` segments after start with pedal = 0.
     - While `FD70.1 = 1`, ramps **down** toward `0`: flare `0x70596 = 65535`/tick (**10 ms, instant**), idle CL `0x70598 = 1311`/tick (**~500 ms** full sweep), other (fuel cut / reserve active) `0x70594 = 360`/tick (**~1820 ms** full sweep).
     - While `FD70.1 = 0` (normal driving), ramps **up** toward `0xFFFF` at `0x7059A = 655`/tick (**~1000 ms** full sweep).
   - Output (`0d20ae..0d2116`, `0x704DF = 0` so LP branch active on manual car):
     - `0xE590 = max(0, E594 + (E55E - E594) * E5A4 / 65536)`.
     - **Effect:** in steady normal driving (`E5A4 = 0xFFFF`), `0xE590 = E55E` (no spark shaping). In idle CL, flare, fuel cut, or when `FD24.13` reserve is active (`E5A4 -> 0`), `0xE590` follows the filtered demand `0xE594`.

2. **Air-path torque request and reserve coordination ([0ab596](../decomp/0ab596.c), 10 ms):**
   - Computes the maximum torque that spark retard could still absorb (`0ab598..0ab5d8`):
     - `0xD00C = clamp(max(E58E, E58E * E766 / E768), max = E4CE)` (uses `E768` = efficiency at max permitted retard `0xC1B8`).
     - `0xCFFE = max(0, D00C - D3E2)`.
   - Two parallel reserve paths feed `0xD010` → **`0xCFFC`** (the air torque setpoint):
     - **Cat-heat / `E4F2` path (`0ab624..0ab674`):** `0xD01A = max(E4F2, E61C)` (enabled because `0x704A1 = 0`). If `D01A > 0x70976 (= 0)`, sets `FD24.13 = 1`; otherwise `FD24.13 = FD24.14`. `0xD014 = min(E58E + D01A, CFFE)`.
     - **Idle / standstill / A/C / misc reserve path (`0ab678..0ab764`):** `0xD016` caps using `D380` (efficiency at `min(C1B8, C92D)` from `0bae8a`). `s1 = max(D3E0, E596, E4EE, D01C, E5F4, E4F0)`. Hysteresis latch `FD24.15` (`0x70974 = 96` Nm/32 = `3.0 Nm` on, `0x7096C = 0` hyst; cruise `0x70978 = 0`, `0x7096E = 16`). When enabled (`0x704A0 = 0`) and latched, `FD24.14 = 1`, `D00E = s1`, `D012 = min(max(0, E58E + D00E), D016, CFFE)`.
   - `0xD010 = max(D012, D014)`; when `FD6C.1 = 1`, **`0xCFFC = D010`** (`0ab78c..0ab798`). **`0ab596` does NOT write any spark angle directly**; it only sizes air headroom and sets `FD24.13` (which feeds `0d1ed4` and `0d0d0a`).

3. **Torque coordinator spark output ([0d0d0a](../decomp/0d0d0a.c), task `0x86`):**
   - `0xE516 = sat_sub(E55E, E61E)` (`tq_act - cat_heat_retard`, `0d0d14`).
   - `0xE506 = min(E578, E516)` (`tq_req_fast` vs `E516`, `0d0d24`).
   - **`0xE50E = max(0, sat_add(sat_add(E506, D3B6), E5FA))`** (`0d0d3c..0d0d5a`). This is the **single injection point** for both the idle spark share (`0xD3B6`) and anti-jerk (`0xE5FA`).
   - The reserve-ratio path `E514 = E588 * E55E / CFFC` and `E510 = FD24.13 ? E588 : E514` (`0d0d5e..0d0e28`) is **bypassed in stock and v2** because `0x704D3 = 1` (`c_spark_interv_force`) and `0x704D4 = 0` force `FD6E.1 = 1` (`0d0dfe..0d0e14`).
   - Since `0x704E0 = 0` (test mode off), **`0xE508 = 0xE50E`** unconditionally (`0d0e42..0d0e56`).
   - Air branch (`0d0e5a..0d0ebc`): `0xE518 = max(0, E576 + D3B4)` → `/2 / E570` → `max(E54E)` → `0xE50C` → inverse air map `0x922A0` (`0x7CAA8`) → `0xE50A` (charge setpoint).
   - [0bac5c](../decomp/0bac5c.c) computes `0xD370 = E508 - E508[-3]` for knock transient detection (`0c293a`).

4. **Base and optimum angle maps ([0ba6f6](../decomp/0ba6f6.c), [0dc7f0](../decomp/0dc7f0.c), 10 ms via `0dc484`):**
   - **What `0xD41E` and `0xD552` are** (closes open question in [notes/13_0dc.md](13_0dc.md)): `0xD41E` is the filtered **intake cam phaser position** (`v_cam_in_pos_filt`), blended between `0x700FF = 53` and `0x700FE = 216`. `0xD552` is the filtered **exhaust cam phaser position** (`v_cam_ex_pos_filt`), blended between `0x700EE = 51` and `0x700EF = 173`.
   - **Base angle `0xC91D` (`0ba6f6`):** bilinearly blends 4 corner maps `0x76164 / 0x762E4 / 0x76224 / 0x763A4` (rpm `0x743F7` × load `0x74408`), adds the 5th map `0x76464` weighted against the reference cam point `(0x700FC = 133, 0x700EC = 147)` by `0x73183(D41E, D552)`, and adds lambda correction `0x76524(E74E)` (`+5` counts rich up to `λ = 0.85`, `0` from `λ = 1.0`). Clamped `0..255`.
   - **Optimum (MBT) angle `0xCC33` (`0dc7f0`):** identical structure over `0x76814 / 0x76994 / 0x768D4 / 0x76A54` + 5th map `0x76B14` weighted by `0x731B4` (saved as `0xCC35`, `0x3F`-centred, read by `mon_ign_ref`) + lambda correction `0x76BD4(E74E)` (same data as `0x76524`). Reference blend saved to `0xCC3C`.

5. **Additive corrections and sums ([0dc484](../decomp/0dc484.c), 10 ms):**
   - **Intake-flap spark correction (`0ba17e` / `0ba200`):** state `0xC91C` follows `FD56.4/.7`, which `0c5acc` debounces from `FD7C.3` (intake flap A, switches only for demand ≥ 90% below 4576 rpm) and `FD7A.2` (intake flap B, map `0x750DB` is all zero so never switches) — **not** the cam phasers. Outputs `0xC91B` (base: `0x7662C`, `0..-18` counts = `0..-6.75°`) and `0xC91A` (optimum: `0x76D1C`, `0..-18` counts), PT1-ramped with `0x705A0 = 7406` on entry and `0x7059E = 9568` on exit.
   - **Temperature corrections (`0aa0c6` / `0aa110`, every 2nd pass = 20 ms):** raw coolant × IAT maps `0x7658C` (base) and `0x76C7C` (optimum), weighted by rpm × load maps (`0x765CC`/`0x765FC` and `0x76CBC`/`0x76CEC`) into `0xC1B4` (base) and `0xC1B5` (optimum).
   - **Transient load-step retard (`0bab48`, segment task `0x8C`):** detailed in §2.2 below. High byte `0xD36F - 0x80` is added to `0xC906`.
   - **Base sum (`0b9be0`):** `0xC906 = clamp_u8(C91D + s8(C1B4) + s8(CC3E) + (D36F - 0x80) + s8(C91B))`.
   - **Optimum sum (`0ba124`):** `0xC919 = clamp_u8(CC33 + s8(C1B5) + s8(CC3F) + s8(C91A))`.

6. **Latest-angle floor and exhaust-temp knock limit ([0aa1c8](../decomp/0aa1c8.c), [0aa22e](../decomp/0aa22e.c), [0bae42](../decomp/0bae42.c), [0bae8a](../decomp/0bae8a.c)):**
   - `0xC1B8 = max(0, map_0x90958(rpm, load) - C1BA)` = maximum permitted retard from optimum (`0x76664`, `65..147` counts = `24.4..55.1°`; at 800–2016 rpm, `71..147` counts = `26.6..55.1°`).
   - `0xC1BD = sat_sub_u8(C919, C1B8)`. Temporary reduction `0xC1BC` from `0x9094C` is **all zero** (and hold `0x701CA = 0`), so **`0xC1B9 = C1BD = C919 - C1B8`** (latest / most retarded angle allowed).
   - `0bae42` (`ign_knock_limit_f`) computes `0xC92D = curve_0x91AE0(D382)` from exhaust temp `0xE458`, but `0x767E4` is **255 everywhere (inert)**.
   - `0bae8a` (`ign_knock_retard_eff`, every 10th pass = 100 ms): `0xC92C = min(C1B8, C92D) = C1B8`, `0xD380 = eff(C92C)` (read by `0ab596` air reserve, not a knock action).

7. **Spark efficiency & torque-demanded angle cap ([0dc484](../decomp/0dc484.c), [0bac98](../decomp/0bac98.c), 10 ms):**
   - `0xE766 = eff(C919 - clamp(C906 + CB7A))` (base angle + signed average knock retard vs optimum — **includes transient retard**).
   - `0xE768 = eff(C1B8)` (efficiency at maximum permitted retard).
   - Efficiency curves `0x7E4AC` (`92826`) and `0x7E4CC` (`9282E`) are **identical**: `0` counts → `100%`, `40` (`15°`) → `90.1%`, `83` (`31.1°`) → `57.4%`, `120` (`45°`) → `19.2%`, `151` (`56.6°`) → `1.0%`. Weight map `0x7814A` (`92836`) blends two identical curves (and is **Level-3 protected — DO NOT EDIT**).
   - `0bac98` (`ign_tq_to_eff`):
     - `0xD37E = 0x8000` (1.0) during fuel cut and for `0x70307 = 200` passes (2.0 s) afterwards when `0x7047D = 1`; else `0xE670` (cylinder-cut efficiency).
     - `0xCFD8` is the **mixture (lambda) efficiency** from [0aab24](../decomp/0aab24.c) (not spark efficiency): curve `0x78A98` vs `(v_lam_w 0xE74E - 0xCFDC)`. Optimum lambda `0xCFDC = 870/1024 = 0.850` everywhere (`0x7CA34`, coolant corr `0x7CA7C` all zero); peak efficiency `32735` (~99.9%), ~99% at λ=1.0.
     - **`0xD37C = (E508 >> 1) / (E55C * D37E * CFD8)`** (`0bace2..0bad06`); `0xD37A = min(D37C, 0x8000)`.
     - Margin (`0bad1e..0bad52`): `0` if `FD72.8` or `FD72.1`; else `min(0x7058A = 328 [1%] if AJ active else 983, 0x7058C = 0 if idle CL else 0x70588 = 983 [3%])`.
     - Latch `FD4C.0` sets when `D37A < E766 - margin` (`0x70155 = 0` passes delay = immediate) and clears when `D37A >= E766`.
     - **Disassembly trap at `0bad9e`:** `bmov 0xfd4a.0xf, 0xff10.0x6` updates the `N` flag with the **newly written** `FD4A.15`, so `jmpr cc_NN, 0x0badfc` checks the **current** pass's latch (not the previous pass as the decompiled C implies).
     - When `FD4A.15 = 1` (`0x704D2 = 0`, `FD6C.13 = 1`, `FD4C.0 = 1`): `0xC928` = inverse curves `0x76804`/`0x767F4` (identical) at `0xD37A`, and **`0xC927 = sat_sub_u8(C919, C928)`**.
     - Otherwise **`0xC927 = 0xFF` (no torque cap)**.

8. **Per-cylinder final angle ([0dc0f0](../decomp/0dc0f0.c), task `0x03` and `0dc484` below 3008 rpm):**
   - `0xCC1E = max(C927, C1B9)`.
   - Knock retard copied by [0d0ca6](../decomp/0d0ca6.c): `0xCB7B..0xCB7E = CA5A..CA5D - 0x80`, avg `0xCB7A = CA60 - 0x80` (internal knock module, not CAN).
   - For each cylinder `i = 1..4`: `raw_i = sat_add(C906, CB7x + trim_i)` (trims `0x7009C..0x700A0` and rpm maps `0x7E4EC`/`0x7E516` are all `0` in stock and v2).
   - When `c_ign_ofs_cyl<n> + c_ign_ofs_all == 0`: **`final_i = clamp(raw_i, floor = C1B9, ceil = CC1E)`**. Note that **any nonzero static trim in `0x7009C..0x700A0` bypasses BOTH the floor and the torque cap** (`0dc1be..0dc1de`).
   - Writes `0xCC24, 0xCC25, 0xCC26, 0xCC2D`, complements `0xCD2E..0xCD31 = ~final_i`, and mean `0xCC1B`.
   - `0dc484` then computes `0xE764 = eff(C919 - CC1B)` (delivered spark efficiency) and `0xE76A` (with filtered knock offset `0xCC22`, `0x7012C = 255`).
   - [0dbc5e](../decomp/0dbc5e.c) (`ign_cyl_angle_final`) runs **only during cranking (`FDBE.1`) and after-start ramp-out (`FD82.11 = 1`)**; once `FD82.11` clears it returns immediately at `0dbcb2`.

#### `$23` RAM variables to follow the chain on a drive

| RAM | Size | Name / meaning | Scale |
|---|---:|---|---|
| `0xE55E` | s16 | Actual indicated torque | `/32 Nm` |
| `0xE58E` / `0xE594` / `0xE590` | s16 | Ign-path raw / LP / blended request | `/32 Nm` |
| `0xE5A4` | u16 | Blend factor (`0` = LP, `0xFFFF` = `E55E`) | `/65535` |
| `0xCFFC` / `0xCFFE` | s16 | Air setpoint / spark-retard cap | `/32 Nm` |
| `0xD3B6` / `0xE5FA` | s16 | Idle D / anti-jerk torque command | `/32 Nm` |
| `0xE508` | s16 | Final spark-path torque request | `/32 Nm` |
| `0xD37C` / `0xD37A` | u16 | Required spark eff (raw / clipped ≤ 1.0) | `/32768` |
| `0xE766` / `0xE764` | u16 | Base / final spark efficiency | `/32768` |
| `0xD372` / `0xD36E` | s16 / u16 | Trans retard filtered load step / factor (`0xD36F-0x80` = counts) | raw / `0.375°` |
| `0xC91D` / `0xCC33` | u8 | Base / optimum map blend | `(v-63)*0.375°` |
| `0xC906` / `0xC919` | u8 | Base sum (incl. trans retard) / optimum sum | `(v-63)*0.375°` |
| `0xC1B8` / `0xC1B9` | u8 | Max retard from opt / latest allowed angle | `0.375°` / `(v-63)*0.375°` |
| `0xC928` / `0xC927` | u8 | Torque-demanded retard / angle cap (`0xFF` = off) | `0.375°` / `(v-63)*0.375°` |
| `0xCC24..26, 0xCC2D` / `0xCC1B` | u8 | Final cyl 1–4 / mean spark angle | `(v-63)*0.375°` |
| `0xCB7A` | s8 | Signed average knock retard | `0.375°` |
| `0xFD4A` / `0xFD4C` / `0xFD70` | u16 | Bit flags (`FD4A.13` trans ret, `FD4A.15`/`FD4C.0` tq cap, `FD70.1` LP blend, `FD70.10` AJ active) | bitmask |

### 2.2 Transient load-step retard ([0bab48](../decomp/0bab48.c)) — tip-in & lift-off at 800–2000 rpm warm

**Source of `0xD6E2` (closes open question in [notes/07_0b7.md](07_0b7.md)):**
[0c4a38](../decomp/0c4a38.c) (`0c4bb4..0c4bca`) computes `0xD6E2 = D6DE_new - D6DE_old` (predicted air charge per stroke change per segment). If `0xFD3A.8` is set, `0c4a38` halves `0xD6E2` and `0bab48` (`0bab9e..0babb6`) decays `0xD372` an extra time and shifts `0xD6E2 << 1` to undo the halving.

**Filter & formula (`0bab82..0bac12`):**
- Runs in **segment task `0x8C`** (every 180° crank: 37.5 ms @ 800 rpm, 30 ms @ 1000, 20 ms @ 1500, 15 ms @ 2000).
- Active in **part load (`FDBE.3`)** and **idle (`FDBE.2` when `0x70493 = 1`)**, unless blocked by ESP-MSR (`FD74.0`) or Easytronic shift mode (`0xCBBA = 2 && 0x70494 = 1 && FD2E.13`). Not blocked on this manual car.
- `decay = 0x701D5 (205/256)` when `D372 < 0` (`τ = 4.5` segments), else `map_0x91AB8(rpm)` = **`243/256` at every rpm** (`τ = 19.2` segments: **720 ms @ 800 rpm, 576 ms @ 1000, 384 ms @ 1500, 288 ms @ 2000**; half-life 499 / 399 / 266 / 200 ms; 10% tail 1657 / 1325 / 884 / 663 ms).
- `D372 = (sat_add_s16(D372, D6E2/2) * decay) >> 8`.
- `D36E = 0x8000 - f_IAT(0xCB4F) * (128 - map_0x91AAC(rpm, D372 + 0x8000))`.
- Retard added to `0xC906` = `(D36E >> 8) - 128` counts (`0.375°/count`). Note `0x705E0 = 273/seg` is **only** the recovery rate when inactive (e.g. exiting to a non-overrun/non-cut inactive state, ~0.94 seg per count); in normal driving `D36E` tracks the decaying `D372`.
- **Negative load steps (lift-off):** `0x76DAC` is clipped at the left edge (`D372 = +472`, value `128`), so **lift-off gives 0° transient retard**. In overrun/fuel cut (`FDBE.4`), `D372 = 0` and `D36E = 0x8000` (instant reset to no retard).

**Real tip-in retard magnitudes** (`0x76DAC` rows × `D372` breakpoints `[472, 1887, 4718, 9436]`, = `[3.7, 14.7, 36.9, 73.7]` counts of `D6DF`):

| rpm | IAT | `D372 = 472` | `D372 = 1887` | `D372 = 4718` | `D372 = 9436` |
|---:|---:|---:|---:|---:|---:|
| 800 | 20.25 °C (`w=128`) | 0.0° | 3.0° | 6.6° | 7.1° |
| 800 | 39.75 °C (`w=230`) | 0.0° | 5.4° | 11.8° | 12.8° |
| 800 | 99.75 °C (`w=255`) | 0.0° | 6.0° | 13.1° | 14.2° |
| 992 | 20.25 °C (`w=128`) | 0.0° | 1.5° | 4.5° | 6.8° |
| 992 | 39.75 °C (`w=230`) | 0.0° | 2.7° | 8.1° | 12.1° |
| 992 | 99.75 °C (`w=255`) | 0.0° | 3.0° | 9.0° | 13.5° |
| 2016 | 20.25 °C (`w=128`) | 0.0° | 1.1° | 3.8° | 4.5° |
| 2016 | 39.75 °C (`w=230`) | 0.0° | 2.0° | 6.7° | 8.1° |
| 2016 | 99.75 °C (`w=255`) | 0.0° | 2.2° | 7.5° | 9.0° |
| 4000 | 20.25 °C (`w=128`) | 0.0° | 0.6° | 1.9° | 2.3° |

So warm-engine IAT (`40–60 °C` in traffic) nearly **doubles** the transient retard compared to `20 °C`, reaching **~5–13° at 800–1000 rpm** on a sharp positive load step and decaying over ~0.4–1.3 s.
*(Drive-log check for `traces/drives/2026-12-19_1725_v2`: **no `spark_adv_deg` samples** were logged during `18:22:00..18:22:30` or `18:24:00..18:24:30`, both on petrol. In `2026-12-19_1842_v2` on LPG/petrol, sparse OBD reads during heavy tip-ins around 1350–1826 rpm dipped to `1.0–6.0°` vs steady `31–38°` at 1000–2000 rpm, consistent with heavy retard during tip-in, though without simultaneous `D36E` / `C927` / knock we cannot separate transient retard from torque cap or load change.)*

### 2.3 Spark authority of anti-jerk and idle control

- **Anti-jerk (`0d23ee` / `0d2758`, `0xE5FA`):**
  - Enabled when `800 < rpm < 6500` (`0x7069C`/`0x7069A`), not idle CL, residual crosses gear-indexed trigger (`0x7E546`/`0x7E566`, e.g. `-10/+80` at idx 1, `-60/+55` at idx 2, `-65/+55` at idx 3–5).
  - Error `0xE604` is clamped to `±150` (`0x7093C`/`0x7093E`). Residual `0xE5FC = E604 - (E5FE >> 6)`.
  - `0xE5FA = E5FC * gain(rpm, gear) / 512 * tq_fac(E592) * (0x701AD = 128) / 128` (`0d2660..0d26f8`, manual mode `0xCBBA = 0`; `0x0a4996` is `>> 7` so `128 = 1.0×`).
  - Gain map `0x7AB9C` (normal, `v - 32768`): `0` at gear idx 0, `~3277` (`6.4×`) at idx 1 (1216+ rpm), up to `6292` (`12.3×`) at idx 3–7. Torque factor `0x7AC1C`: `0.01` at 0 Nm up to `1.0` at ≥ 300 Nm (`9600`).
  - **No dedicated clamp on `0xE5FA` itself** — its spark authority reaches the coils only through `0xE508 = max(0, min(E578, E55E - E61E) + D3B6 + E5FA)` and then `0bac98` / `0dc0f0`, where the final spark angle is bounded below by **`0xC1B9 = C919 - C1B8`** (max retard **`26.6–55.1°`**, minimum efficiency ~`1%` at `56.6°` retard) and above by **`0xC919`** (optimum/MBT, since `D37A` clips at `0x8000 = 1.0` and `C906` is the base angle). Note: when `FD70.10` (AJ active) is set, `0bac98` narrows the efficiency deadband from `3%` (`983`) to `1%` (`328`), making torque-angle retard engage sooner.
  - Because `0xE5FA` can go deeply negative (`-36.91 Nm` and `-37.69 Nm` sampled in `17:25 v2`, both near blips with clutch activity), when the requested spark torque falls below `E55C`, anti-jerk has **nearly full retard authority down to `0xC1B9`**. On the positive side, anti-jerk can advance the torque cap `0xC927` up to `0xFF` (allowing the base angle `0xC906` to fire unretarded), but it **cannot advance spark past `0xC906`**.
- **Idle control D (`0bb648`, `0xD3B6`):**
  - Enters `0xE50E` identically to `0xE5FA`, scaled by `curve_0x7AB7C(coolant)` (`0bb89e..0bb8b4`).
  - Same asymmetric authority as anti-jerk: **full retard down to `0xC1B9`** when negative (pulling `0xE508` down), and **up to base angle `0xC906`** when positive (cannot add advance past `0xC906` because `0dc0f0` caps at `min(raw, max(C927, C1B9))` where `raw` starts from `C906`).
  - Meanwhile idle P (`0xD3B4`) goes to the air path `0xE518` (`0d0e6a`).

### 2.4 What custom calibration v2 changed in this package

**Nothing.** Byte-for-byte comparison of `ecu/simtec75/sps/SA58300A.dr` vs `ecu/simtec75/custom/out/SA58300A_custom_v2.dr` shows **zero modified bytes** in any calibration item read by any W2 function (both the 167 items in `23_spark_path.tsv` and the 72 previously-named items in earlier TSVs read by `0d0d0a`/`0d1ed4`/`0ab596`/`0d23ee`/`0d2758`).

## 3. Per-function table

| Addr | Name | Rate / Caller | Role | Conf |
|---|---|---|---|---|
| `0bab3a` | `ign_trans_retard_init` | init | `0xD36E = 0x8000`, `0xD372 = 0` | high |
| `0bab48` | `ign_trans_retard` | seg task `0x8C` | Filtered load-step (`0xD6E2`) retard factor `0xD36E` | high |
| `0ba6f6` | `ign_base_angle` | 10 ms (`0dc484`) | Base angle `0xC91D`: 4 cam-corner maps + 5th map + λ corr | high |
| `0dc7f0` | `ign_spark_map_blend` | 10 ms (`0dc484`) | Optimum angle `0xCC33` (same structure) + `0xCC35`/`0xCC3C` | high |
| `0ba17e` | `ign_intake_flap_corr_state` | 10 ms (`0dc484`) | State `0xC91C` from debounced intake flap flags `FD56.4/.7` | med |
| `0ba200` | `ign_intake_flap_corr` | from `0ba17e` | Flap corrections `0xC91B` (base) / `0xC91A` (opt), PT1 ramped | med |
| `0aa0c6` | `ign_temp_corr_base` | from `0aa110` | Raw coolant × IAT spark corrections | high |
| `0aa110` | `ign_temp_corr_weight` | 20 ms (`0dc484` even) | Weight temp corrections by rpm × load → `0xC1B4`/`0xC1B5` | high |
| `0b9be0` | `ign_adv_sum` | 10 ms (`0dc484`) | `0xC906 = C91D + C1B4 + CC3E + (D36F - 0x80) + C91B` | high |
| `0ba124` | `ign_opt_sum` | 10 ms (`0dc484`) | `0xC919 = CC33 + C1B5 + CC3F + C91A` | high |
| `0aa1c8` | `ign_retard_lim_calc` | 10 ms (`0ce7f6`) | Max retard from opt `0xC1B8 = map(rpm, load) - C1BA` | high |
| `0aa22e` | `ign_basic_adv` | 10 ms (`0dc484`) | Latest allowed angle `0xC1B9 = C919 - C1B8 - C1BC` | high |
| `0bae42` | `ign_knock_limit_f` | cyclic | Exh-temp retard cap `0xC92D` (curve all 255 = inert) | high |
| `0bae8a` | `ign_knock_retard_eff` | 100 ms (`0dc484` pass 0) | `0xC92C = min(C1B8, C92D)`, `0xD380 = eff(C92C)` | high |
| `0bac8a` | `ign_tq_angle_init` | init | `0xC927 = 0xFF`, `0xC92A = cal 0x70307` (200) | high |
| `0bac98` | `ign_tq_to_eff` | 10 ms (`0dc484`) | Req eff `0xD37C`, latch `FD4C.0/FD4A.15`, cap `0xC927` | high |
| `0bac5c` | `ign_tq_req_grad` | task `0x86` | `0xD370 = E508 - E508[-3]`, calls `0c293a` | high |
| `0d0ca6` | `knk_retard_copy_signed` | 10 ms (`0ce7f6`) | Signed knock retards `0xCB7A..0xCB7E = CA60/CA5A..D - 0x80` | high |
| `0dbc06` | `ign_cyl_angle_init` | init | Angles = `0x701CC` (90), eff = `0x8000`, `FD82.13 = (0x70492 != 0)` | high |
| `0dbc5e` | `ign_cyl_angle_final` | seg task `0x02` | Cranking / after-start ramp-out only (`FD82.11`) | high |
| `0dc0f0` | `ign_cyl_angle_final_lo` | seg task `0x03`, `0dc484` <3008 rpm | Normal per-cylinder final angle & complements `0xCD2E..31` | high |
| `0dc484` | `ign_task_spark_eff` | 10 ms (`0ce7f6`) | Ignition body + efficiencies `0xE764/66/68/6A` | high |
| `0aab24` | `tq_lam_eff_calc` | torque task | Lambda torque efficiency `0xCFD8` (opt λ = `870`) | high |
| `0aac38` | `tq_lam_opt_coolant_corr` | torque task | Coolant corr of opt lambda `0xCFE2` (all 0) | high |
| `0d4d3e` | `sys_cal_copy_f6b8` | init | Fuel factors `0xF6B8..BE`, spark trims `0xCBCB..CE` | high |
| `0d1ed4` | `tq_ign_path_filter` | 10 ms (`0ce790`) | LP `0xE594`, blend `0xE5A4`, ign-path req `0xE590` | high |
| `0ab596` | `tq_air_req_reserve` | 10 ms (`0ce790`) | Air setpoint `0xCFFC`, spark cap `0xCFFE`, `FD24.13` | high |
| `0d0d0a` | `tq_to_air_and_spark` | task `0x86` (`0ce7d2`) | Final `0xE508` (incl. `D3B6`, `E5FA`) and air `0xE50A` | high |
| `0d23ee` | `tq_antijerk` | task `0x86` (`0ce7d2`) | Observer residual `0xE5FC` → `0xE5FA` | high |
| `0d2758` | `tq_antijerk_enable` | task `0x86` (`0ce7d2`) | AJ enable & gear-indexed trigger thresholds | high |

## 4. Key calibration items read

None of these items were modified in custom v2 (`SA58300A == v2` everywhere below). "GM varies" lists files in the 7-file O7583 set that differ from `SA58300A` (`WA` = Z18XER, comparison only).

| Addr | Name | Stock (= v2) value | GM varies | Notes |
|---|---|---|---|---|
| `0x76DAC` (`91aac`) | `m_ign_trans_retard` | 4×4 u8, `90..128` (`128` = 0 retard) | WA | rpm `[800..4000]` × `D372` `[472..9436]` |
| `0x76DBC` (`91ab8`) | `m_ign_trans_decay` | `[243, 243, 243, 243]` (`/256`/seg) | none | `τ = 19.2` segs |
| `0x74E19` (`91ac0`) | `m_ign_trans_iat` | `[115, 128, 230, 255]` at `-20/20/40/100 °C` | WA | Warm air nearly doubles retard |
| `0x701D5` | `c_ign_trans_decay_neg` | `205` (`/256`/seg) | none | Negative `D372` decay |
| `0x705E0` | `c_ign_trans_recover` | `273` (`/seg`) | none | Inactive recovery only |
| `0x70493` / `0x70494` | `c_ign_trans_idle` / `_off_easytronic` | `1` / `1` | none | Active in idle; Easytronic off n/a |
| `0x76164/2E4/224/3A4/464` | `m_ign_base_*` | 16×12 u8 | WA | Base angle, rpm × load, `(v-63)*0.375°` |
| `0x76814/994/8D4/A54/B14` | `m_ign_opt_*` | 16×12 u8 | WA | Optimum angle (NOT base!) |
| `0x73183` / `0x731B4` | `m_ign_base_cam_w` / `m_ign_cam_corr_w` | 7×7 u8 | none | 5th map weight vs cam positions |
| `0x76524` / `0x76BD4` | `m_ign_base_lam_corr` / `m_ign_lam_corr` | `[+5,+5,+5,+5,+4,+3,0,0]` (`v-63`) | none | Rich advance vs `E74E` |
| `0x700FF/FE/FC`, `0x700EE/EF/EC` | cam blend / ref breakpoints | `53/216/133`, `51/173/147` | none | Intake / exhaust cam phaser |
| `0x7662C` / `0x76D1C` | `m_ign_flap_a_corr` / `_opt` | `0..-18` counts (`v-128`) | WA | Flap A (only ≥90% demand <4576 rpm) |
| `0x7059E` / `0x705A0` | `c_ign_flap_corr_k_off` / `_on` | `9568` / `7406` (`/65536` per 10 ms) | WA (`7059e`) | Flap ramp off / on |
| `0x765CC/5FC/CBC/CEC` | `m_ign_temp_w_*` | 8×6 u8 | VA,VD,VF,XA,(WA) | Temp correction weights |
| `0x76664` (`90958`) | `m_ign_retard_lim` | `65..147` (`24.4..55.1°`) | VA,VD,VF,XA,WA | Max retard from opt (800–2016: `26.6..55.1°`) |
| `0x767E4` (`91ae0`) | `m_ign_retard_max_exh` | all `255` | none | Inert |
| `0x7E4AC` / `0x7E4CC` | `m_ign_eff_vs_retard(_b)` | `32768..328` (`0..151` counts) | WA | Identical curves |
| `0x76804` / `0x767F4` | `m_ign_retard_from_eff_a/b` | `151..0` counts (`328..32768`) | WA | Identical inverse curves |
| `0x7814A` (`91ad8`/`92836`) | `m_ign_eff_blend_load` | `[166,166,166,106,52,0]` | none | **L3 protected — DO NOT EDIT** |
| `0x70588` / `0x7058A` / `0x7058C` | `c_ign_eff_margin` / `_aj` / `_idle` | `983` (3%) / `328` (1%) / `0` | WA (`70588`) | Latch deadbands |
| `0x70155` / `0x704D2` | `c_ign_eff_latch_delay` / `_off` | `0` / `0` | none | Immediate latch, enabled |
| `0x7047D` / `0x70307` | `c_ign_postcut_en` / `_passes` | `1` / `200` (2.0 s) | none | Forces `D37E = 1.0` after cut |
| `0x70491` / `0x70492` | `c_ign_fixed_angle_en` / `_final_path_en` | `0` / `1` | none | Normal mode, after-start enabled |
| `0x7009C..0x700A0` | `c_ign_ofs_all`, `c_ign_ofs_cyl1..4` | all `0` | none | Nonzero bypasses `C1B9`/`CC1E`! |
| `0x700AA..0x700AE` | `c_fuel_cyl_fac_*` | all `128` | none | Fuel, not spark |
| `0x704D3` / `0x704D4` / `0x704E0` | `c_spark_interv_force` / veto / test | `1` / `0` / `0` | WA (`704d3`) | Forces `E508 = E50E` |
| `0x704D1` / `0x704DF` | `c_ignpath_reserve_retard` / `no_lp` | `1` / `0` | none | Reserve triggers LP blend |
| `0x70594/96/98/9A` | `c_ignpath_blend_dn/flare/idle/up` | `360` / `65535` / `1311` / `655` | WA (except `96`) | Blend rates per 10 ms |
| `0x705C8` | `c_ignpath_blend` | `65535` | none | `E58E = E588` |
| `0x70908..0x70910` | `c_ignpath_lp_a1..b2` | `-27623,11752,8207,16384,8207` | none | ~3 Hz LP filter |
| `0x701AC..0x701AE` | `c_antijerk_gain_m13/man/m2` | `128` / `128` / `23` (u8 `/128`) | none | Manual uses `0x701AD = 1.0` |
| `0x7AB9C` / `0x7AC1C` | `m_antijerk_gain` / `_tq_fac` | 8×8 / 8 u16 | WA | Gear-indexed gain (fact only) |
| `0x7CA34` / `0x7CA7C` / `0x78A98` | `m_tq_lam_opt` / `_cool` / `_eff` | `870` / `0x8000` / `31949..32735` | WA (`78a98`) | Mixture efficiency (not spark) |

## 5. What it means for the owner's complaints and calibration changes

- **Tip-in "interrupt, then push" (E1/E4/V4, [findings.md](../../../traces/drives/2026-12-19_1725_v2/findings.md) 18:22 & 18:24):** the spark path has **two** separate mechanisms that pull torque out during tip-in without touching the air path:
  1. **Transient load-step retard (`0bab48`)** takes out **~5–13° at 800–1000 rpm warm** (and ~2–8° at 2000 rpm) on a sharp positive load step, then decays over **0.4–1.3 s** (`τ = 19.2` segments, unchanged in v2). Because `0x74E19` nearly doubles the retard between `20 °C` (`128`) and `40 °C` (`230`), the warm-engine effect is much larger than `20 °C` numbers suggest. Note: **no gear dependence** in `0bab48` itself (rpm × `D372` × IAT only).
  2. **Anti-jerk (`0d23ee`) + torque-angle cap (`0bac98`):** on a rapid step, negative `0xE5FA` has full retard authority down to `0xC1B9`, and `FD70.10` tightens the deadband from `3%` to `1%`.
- **Lift-off (E11/V2/V8):** `0bab48` produces **zero retard on negative load steps** and resets immediately in overrun (`FDBE.4`). Lift-off sharpness comes from the torque/air request and `0d1ed4` blend / `0d0d0a` path (not transient retard).
- **Gear dependence (fact):** `0d23ee`/`0d2758` (`0x7AB9C`, `0x7AC3C`, `0x7E546`, `0x7E566`) are gear-indexed. Everything in the ignition map/limit/transient-retard chain (`0ba6f6`, `0dc7f0`, `0bab48`, `0aa1c8`, `0bac98`, `0dc0f0`) is **gear-independent** (rpm, load, cam, IAT, coolant).
- **Safety / Level-2 / Level-3 / checksum implications:**
  - **`0x7814A` (`m_ign_eff_blend_load`) is Level-3 watchdog protected** (`0x7810A` / `0x7811A`): never edit it.
  - **`0x76B14` (`m_ign_opt_cam_extra`)** feeds `0xCC35`, read by Level-2 `mon_ign_ref`; **`0xC1B5`** (`0aa110`) and **`0xCD2E..CD31`** (`0dc0f0`/`0dbc5e`) are also read by `mon_ign_ref`.
  - **Static trims `0x7009C..0x700A0`:** any nonzero value bypasses BOTH the latest-angle floor `0xC1B9` and the torque-angle cap `0xC927` in `0dc0f0`/`0dbc5e`.
  - Any calibration edit requires fixing both checksums (`python3 -m tools.simtec_mappack check <bin> --fix`).

## 6. Open questions

1. **Actual transient retard (`0xD36E`, `0xD372`) during the owner's tip-ins on a warm drive:** `spark_adv_deg` was not logged at `18:22`/`18:24` in `2026-12-19_1725_v2`, and `D36E` / `C927` / `C906` / `C919` / `CB7A` were never polled together. **Settle by:** polling `0xD36E`, `0xD372`, `0xC906`, `0xC919`, `0xC927`, `0xCB7A`, `0xE5FA`, `0xE508`, `0xFD4A` via `$23` during repeated gentle and brisk tip-ins at 1000–2000 rpm warm (on both petrol and LPG).
2. **Exact separation of transient retard vs torque-cap (`0xC927`) vs anti-jerk (`0xE5FA`) on rough tip-ins:** same `$23` log plus `0xE766`, `0xD37A`, `0xFD70`.
3. **Intake flap A (`FD7C.3`) hardware mapping & real effect on `0xC91A/B`:** confirmed only to activate at ≥ 90% demand below 4576 rpm; physical manifold valve identity is still unverified (no impact on gentle tip-ins).
4. **LPG combustion angle vs petrol optimum (`0xCC33` / `0xC91D`):** the ECU has no fuel-type spark switch, so both fuels run identical maps and transient retard; whether LPG knocks less or burns slower at low rpm warm cannot be told from firmware alone (needs simultaneous `0xCB7A..E` + `0xCC24..2D` log on petrol vs LPG).
