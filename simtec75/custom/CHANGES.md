# Simtec 75 Custom Firmware — Changes & Review Guide (`v1`)

> **Superseded by v2:** see [CHANGES_v2.md](CHANGES_v2.md) for the differences (pedal curve, Sport mode, fuel-cut delay, cold idle reserve). The rest of this guide applies to both.
>
> **Status:** Offline build for review — **NOT flashed to the vehicle.**
>
> **Target ECU:** Siemens Simtec 75 (`O758301C` + `SA58300A`, PN `55559394`, BC `DH`, SW `768`, 2007 Opel Astra-H `Z16XER` Manual, LPG + Petrol).
> *(Note: the header calibration ID string `SA58300A` is kept unchanged so diagnostic tools identify the calibration normally; use SHA-256 or CRC-16 to distinguish it from stock — see `DIFF.md`.)*

---

## 1. Files in This Folder (for Diff & Review)

| File | What it is |
|---|---|
| `stock/SA58300A.dr` | Exact unmodified factory calibration (verified byte-identical to `ecu/simtec75/sps/SA58300A.dr`) |
| `stock/O758301C.BIN` | Exact unmodified factory program (kept here for reference; **not modified in v1**) |
| `build.py` | Reproducible declarative build script + automated Level-2 / Level-3 safety validator |
| `out/SA58300A_custom_v1.dr` | Built v1 calibration with **both** checksums fixed (main CRC-16 `0x73EE0` + Level-2 ROM sum `0x73EDC`) |
| `DIFF.md` | Auto-generated complete parameter diff, exact-axis pedal map, Level-2 headroom table, and raw changed byte ranges |
| `compare_v1.html` | Self-contained offline SVG charts comparing Stock vs. v1 (pedal curves vs. physical travel, faithful 10 ms `FUN_0d1538` simulations, cold idle) |

Quick verification commands:
```bash
python3 ecu/simtec75/custom/build.py
python3 -m tools.simtec_cks verify ecu/simtec75/custom/out/SA58300A_custom_v1.dr
cmp -l ecu/simtec75/custom/stock/SA58300A.dr ecu/simtec75/custom/out/SA58300A_custom_v1.dr | wc -l
```

---

## 2. Why Calibration-Only (`SA58300A.dr`) for v1?

Flashing **only the 60 KB calibration** (`0x70000–0x7EFF0`, SPS mode 2) is safer than also flashing the 384 KB program (`O758301C.BIN`, mode 1):
- The 64 KB **boot block** (`0x00000–0x0FFFF`) is loader write-protected and is **never** touched by either calibration or program flashes.
- Keeping `O758301C.BIN` 100% stock means zero risk of introducing a C166 instruction/stack/timing bug, and flashing 60 KB takes a fraction of the time (smaller power-brownout window).
- Every driveability, idle, cooling, overheat, A/C, and oil-life item in `docs/OWNER_COMPLAINTS.md` is handled purely in calibration.
- The **only** item requiring a program patch is **M3** (running the 3 s fuel-pump prime on every ignition-on during after-run in `0dfc92`), which is deferred so v1 stays calibration-only.

---

## 3. Complaint-by-Complaint Summary of What Changed

### A. Pedal Feel, Deadzones & Predictability (`E1, E2, E3, E9, E17, E18`)

- **Trimmed excessive ADC deadzones (`0x703F6–0x703F9`) + Level-2 mirrors (`0x73A6A/C`, `0x73A53/54`):**
  - Stock ignores the first **6.2%** of physical pedal travel (`200 → 235 ADC`) and the last **10.7%** (`707 → 768 ADC`).
  - v1 trims the bottom deadzone to **`218 ADC` (P1) / `111 ADC` (P2)** — still leaving **+18 ADC (88 mV)** safety margin above this car's measured resting `200 / 100 ADC` so foot-off idle control and overrun fuel cut stay 100% reliable — and opens the top ceiling to **`748 / 372 ADC`** (20 ADC margin before the physical floor stop).
  - Active physical stroke increases from `472 ADC (83%)` → **`530 ADC (93%)`**.
  - Level-2 monitor APP1/APP2 offsets & gains are updated in lockstep (`217/109`, gain `123/123`), verified against your real car `pedal_sweep.jsonl` (max `|mon_p1 − mon_p2| = 3` vs. fault threshold `75`).
- **One unified mechanical-feel pedal curve across all 4 manual maps (`0x7AD00`, `0x7B300`, `0x7BB00`, `0x7C200`):**
  - Sampled onto each descriptor's **exact own axes**: 16-bit RPM `[0, 400, 600, 800, 1000, 1200, 1600, 2000, …, 6800]` × Normal pedal `0x74260` / Sport pedal `0x74271`. Normal and Sport agree within **≤ 0.30%** across the entire `(rpm, pedal)` plane, with **zero RPM dents**.
  - Eliminates the stock standstill "idle-up governor" that jumped straight to 1100–1200 rpm at 0.4% pedal and then went flat (`E2`), and removes the standstill↔moving difference **in the pedal maps** (`E9`). Speed history still affects [air reserve](../re/notes/23_airpath.md).
  - **Stronger low-pedal pull-away than Stock Moving, without Stock Standstill's jump:** at `800 rpm`, `5 / 10 / 15%` physical pedal gives `11.3 / 21.9 / 30.7%` demand (vs. Stock Moving `0 / 11.8 / 25.3%` and Stock Standstill's abrupt `0 / 48.3 / 72.8%`). At `1000 rpm`, `5 / 10 / 15%` physical pedal gives `7.7 / 17.9 / 27.1%` (vs. Stock Moving `0 / 11.6 / 24.8%`).
  - Spreads 0 → 100% torque smoothly across **~80–85% of physical pedal travel** instead of stock's compressed 37% (`E3`, `E18`), improving modulation over most of the stroke. The [v2 drive replay](../re/notes/24_handover.md) still finds a large first count near idle.
  - Strictly stays **below the Level-2 monitor ceiling (`0x7E75C`)** across all 11,088 checked `(rpm, pedal)` points `≥ 1200 rpm` (worst case `−0.85%` below ceiling).

### B. Lag, Lift-Off Shock, Rev Drop & Downshift Blips (`E1, E4, E11, E12, E13, E14, E15`)

- **Flattened nonlinear tip-in creep multipliers (`0x75D30–0x75D5F`, `0x7604A`, `0x7603E`):**
  - Stock stacked pedal-position (`0.90×` low vs. `0.18×` high), target-rate (`121/255`), and gap (`15/255`) penalties so small slow presses crept at **3–12% speed** while fast stabs bypassed the lag ("jab then settle").
  - v1 sets pedal & rate factors flat `255` (`1.00×`) and raises gap factor from `15` to `160–255` so gentle inputs respond just as predictably and crisply as fast inputs.
- **Short, uniform tip-in AND tip-out ramps across all gears 1–5 in BOTH Normal and Sport (`0x7784A/94A/A4A`, `0x7788A/98A/A8A`, `0x77B0A`, `0x7745A/55A/65A`, `0x7749A/59A/69A`, `0x7771A`):**
  - Tip-in overrun→lash (`Z1`): `5–10` → **`2` (20 ms)**; lash (`Z2`): `18–25` → **`8` (80 ms)**; positive torque (`Z3`): `82–120` → **`12` (120 ms)**; idle tip-in: `20–100` → **`8` (80 ms)**.
  - Tip-out `Z3` (`0x7765A` & Sport `0x7769A`): stock **`0`** everywhere (10 ms cliff = "magnitude 8 earthquake" `E11`) → **`12/12/10/8/8`** (80–120 ms smooth ease-off, inspired by GM Z18XER `WA58300A`).
  - Tip-out `Z2` lash: `25–30` → **`12/12/12/10/10`**; `Z1` overrun: `50–100` → **`15` (150 ms)**; idle tip-out: `150–250` → **`25` (250 ms)**.
  - **Simulated result (faithful `FUN_0d1538` with `rate_fac * gap_fac` on both directions):** a 0→15% small tip-in settles in **~100 ms** (vs. >700 ms stock); a 180 ms 40% downshift blip hits **100% of target torque** (vs. swallowed on stock); a 60→0% lift-off eases smoothly in **~200 ms** (vs. stock's 10 ms cliff followed by an ~800 ms tail, and well under the 1000 ms Level-2 limit).

### C. Crawling on the Clutch (`E21`), "Second Idle Point" (`E5, E6`) & Cold-Only Idle (`E8`)

- **Warm idle targets stay stock (`780 rpm` A/C off, `850 rpm` A/C on, hot-ambient A/C floors `850 rpm`) until the modelled oil temperature passes about `110 °C`.** Above that the raised oil-temperature floor (`0x7D02C`, section E) takes over: `847 rpm` at 115 °C oil, `920 rpm` at 120 °C. Stock only does this above about 124 °C.
- **Eliminated the 500 rpm "second idle point" (`0x7012B` / `0x70696` + Level-2 mirrors `0x73A23` / `0x73A68`):**
  - Sped up part-load anti-stall filter `c_antistall_pt1` by ~10× (`3` → **`32`**, τ ≈ **0.32 s** vs. stock 3.4 s) and raised the unfiltered catch threshold from `0.60×` (~470 rpm) → **`0.80×`** (~624 rpm warm) of idle target, with both Level-2 mirrors updated in lockstep.
- **Made zero-pedal clutch crawling smooth & confident (`E21`, `E6`, `E19`):**
  - Clamped disengaged idle-I negative wind-up (`0x70984`): `-1280` (−40 Nm) → **`-256`** (−8 Nm), preventing the −18 Nm deficit observed during coasting in `diag1.jsonl`.
  - Restored warm falling-rpm I-preload (`0x78102`): `26 / 0` → **`80 / 64`** (25% warm preload at ≥ 60 °C).
  - Raised engaged idle-I ceiling (`0x709BC`: `800` → **`1024`** = 32 Nm, verified inside Level-2 ramp-out allowance) and strengthened engaged I-gain for small under-target drops (`0x7DC92`: `[250, 558, 770, 1045]` → **`[380, 780, 1050, 1250]`**).
  - Raised warm instant spark-path idle torque reserve (`0x7DB62`) by **+25%** (`6–10` → **`7.5–12.5 Nm`**) while scaling cold coolant weight (`0x780FA`) down (`2.0× → 1.6×` at −30 °C, `1.0×` warm unchanged). In v1 this only cancels out at −30 °C: the reserve is still +8% at 0 °C, +14% at 20 °C and +21% at 40 °C. Fixed in v2.
  - Doubled idle target slew rate (`0x7029B`: `50` → **`100 rpm/s`**).
- **Healthier Cold Idle Only (`E8`):**
  - Manual base idle (`0x7D014` across `[-30, -15, 0, 25, 50, 80 °C]`): `[1000, 1000, 1000, 900, 800, 780]` → **`[1200, 1200, 1180, 1080, 900, 780]` rpm**.
  - Manual A/C idle (`0x7CFDC`): `[1000, 1000, 1000, 900, 850, 850]` → **`[1200, 1200, 1180, 1080, 920, 850]` rpm**.
  - Even with the +50 rpm cold-start mode bump at 17–40 °C, every target stays **≤ 1200 rpm** (`< 1216 rpm` Level-2 cap `0x7E8E2`).

### D. Fuel-Cut Re-Entry Jolt (`E16`) & Overhang (`E13`)

- **Adopted GM's exact Z18XER (`WA58300A`) 2-step progressive re-entry (`0x71976`, `0x7197C`):** all-cut → **2/8 cut (`0x2088`, 8 segs)** → **1/8 cut (`0x1040`, 8 segs)** → all firing.
- **Raised warm fuel-cut exit RPM slightly (`0x77118`):** `[1184, 1088, 1024, 1024, 1024, 1024, 1088]` → **`[1248, 1216, 1184, 1152, 1152, 1152, 1184]` rpm**.
- **Shortened in-gear fuel-cut delay (`0x7D600`):** `90` (0.90 s) → **`25` (0.25 s)** in gears 1–6 (neutral stays 0).

### E. Cooling Fan (`T1`), Overheat Protection (`T2`) & Oil Life System (`T3`)

- **Radiator fan tuned for your ~96 °C thermostat (`0x7132E`, `0x7133A`):**
  - **Stage 1:** ON at **`99.9 °C`** (was `110.1 °C`), OFF below **`96.9 °C`** (was `108.6 °C`) — 3.0 °C hysteresis safely above ~96 °C cruising temp.
  - **Stage 2:** ON at **`105.0 °C`** (was `111.9 °C`), drops to Stage 1 below **`102.0 °C`** (was `110.4 °C`).
  - **Key-off fan afterrun (`0x70362/361/38B/3D1` + duration table `0x783D0` row 3):** activates above **`105.0 °C`** for up to **60 s** (instead of stock's 10 s unless oil ≥ 120 °C), stopping automatically once coolant cools below **`98.25 °C`** (capped at 60 s to stay gentle on the battery).
- **Earlier, more cautious Overheat Protection (`T2`):**
  - **Map-thermostat overheat force-open (`0x7036B`):** forces the map-enabled thermostat heater to 100% wide-open (`90 °C` target) at **`105.75 °C`** (was `117.75 °C`; clears below `100.5 °C`). Normal driving stays 93–100 °C so it adds zero extra heater wear.
  - **A/C overheat cutout (`0x70786`, `0x70372`):** cuts A/C at **`111.9 °C`** (was `122.1 °C`), re-enables at **`108.0 °C`**.
  - **High oil-temp idle circulation boost (`0x7D02C`):** boosts idle to **`920 rpm`** at 120 °C oil and **`1020 rpm`** at 130 °C oil. The table interpolates from `700 rpm` at 105 °C, so it starts to lift the normal 780 rpm idle at about 110 °C oil (850 rpm A/C idle: about 115 °C).
  - **OLS Overheat Oil-Change Flag (`0x704B4`, `0x702A8`):** enabled (`0 → 1`) at **`119.25 °C`** for 3 s (was disabled at `141.75 °C`).
  - *(Note: the red dash coolant warning lamp threshold lives in the IPC firmware reading the standard CAN coolant byte; the ECU levers above act earlier than the IPC lamp.)*
- **Oil Life System (`T3`) → balanced 7,500 km / 6 months:**
  - `c_ols_days_max` (`0x7074E`) = **`180` days** (6 mo), `c_ols_dist_max_km` (`0x7056A`) = **`7,500` km**, `c_ols_ipc_disp_scale` (`0x70568`) = **`75`** (`7,500 km` shown on IPC `InSP` at 100%).
  - `c_ols_weighted_rev_max` (`0x706CE`) = **`11,500`** (`23M` oil-temp-weighted crank revs: ~6,000–6,800 km mixed driving, 7,500 km highway, dropping smoothly to ~4,500–5,500 km under heavy idling/traffic).
  - `c_ols_days_cb2e_zero` (`0x70774`) = **`140` days** (~4.6 mo) with `0x7056C = 6,000` (triggers early only if `< 1,500 km` driven in 4.6 months — invisible under normal 7,500 km/6 mo driving), plus `0x70556 = 180` un-warmed short cold trips and `0x70558 = 1,050` cold starts.
  - *(Enable Flexible Service / Oil Life Monitoring in both ECU & IPC via OP-COM, then reset `InSP` once to load the new limits.)*
  - **2026-12-24:** the cluster is in fixed mode (30,000 km / 52 weeks), so these limits do not reach `InSP` on this car. Set the cluster itself instead ([IPC_CONFIG.md §2](../../../docs/IPC_CONFIG.md)).

### F. Clutch-Friendly Stop-and-Go A/C (`A4`, Option B)

- **Raised standstill (`< 2 km/h`) pull-away A/C cutout threshold (`0x771EB` / `0x771DB`, `0–992 rpm`):**
  - Stock drops the A/C magnetic clutch on **every** pull-away above just **`5.1%` pedal** (`0x771EB`) under `1000 rpm`, then slams it back on once rolling past `3 km/h` or after a hold.
  - v1 raises `0–992 rpm` in `0x771EB` from **`5.1%` → `40.0%` pedal** (matching the `44.7%` cell at `1216 rpm`) and hysteresis `0x771DB` from **`1.2%` → `9.0%`** (matching `1216 rpm`).
  - **All A/C cutout & re-engage timers (`0x70714/716/33B/33C/2D2/2D3`) stay 100% stock.**
  - Result: normal traffic pull-aways keep the A/C clutch **continuously engaged** (fewer OFF→ON clutch slams = *less* clutch wear + much colder stop-and-go A/C), while heavy >40% hill launches, `< 20 km/h` WOT (>95.7%), and the real anti-stall cutout (200–300 rpm sag) still shed compressor load cleanly.

---

## 4. What Was Deliberately Left 100% Stock (Verified by Exact Byte Allowlist)

Every modified byte in the 61,424-byte file is checked against an explicit allowlist in `build.py`. The following remain **100% stock**:
- **Warm idle targets** (`780 rpm` A/C off, `850 rpm` A/C on, `850 rpm` hot-ambient A/C floors), except with oil above about 110 °C (see section E)
- **Alternator & radiator-fan torque load filters** (`0x7054C`, `0x7054E`, `0x705F6`) — untouched until we capture a live `ecu_log loads` trace
- **All A/C cutout & re-engage timers** (`0x70714/716/33B/33C/2D2/2D3`)
- **VVT cam targets & slew rates** (`E10`, `M1`) — health first, zero extra stress on aging VVT phasers or emissions
- **Fueling, lambda, ignition advance, knock control, rev limiter (`6496 rpm`), thermostat heater targets**
- **All 36 Level-3 External Watchdog Q/A ranges** (scalars, 7 shared maps, all 23 test vector tables)
- **Program `O758301C.BIN`** (`M3` pump prime deferred)

---

## 5. Pending Data & What to Expect After Any Future Flash

- **Helpful to log before any v2 refinement:** `python3 -m tools.ecu_log -p /dev/ttyUSB1 loads --out traces/<date>_ecu/loads.log` with radiator fan Stage 1/2 and A/C cycling, plus checking `0xFD74.14` (flexible OLS enable bit).
- **Before ever flashing to the car:** confirm a verified backup/recovery plan (bench C167 BSL backup or spare `55559394`-family ECU tested first) and stable ≥ 12.5 V battery support (recall weak battery `M2`).
- **Normal post-flash behaviour (`notes/13_0dc.md` §5.4):** turn ignition ON for ~30 s before starting so the throttle body re-learns its stops, expect 2–3 drive cycles for LTFT/idle adaptation to settle, and reset `InSP` once if ECU OLS is enabled. Immobiliser pairing lives in flash `0x4000–0x7FFF` (untouched by calibration flashing).
