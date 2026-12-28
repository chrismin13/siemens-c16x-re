# Simtec 75 (`O758301C` + `SA58300A`): summary of the reverse engineering

What the engine ECU program of this **2007 Opel Astra-H Z16XER manual** does (Siemens Simtec 75, C166 core, Opel PN `55559394`,
broadcast `DH`, program `O758301C`, calibration `SA58300A`), and which note to read for each part.

- Every function of the program has a name and a note. Names, addresses and evidence are in `symbols/*.tsv`, **one row per address**.
- Every calibration byte is mapped (`cal_map.tsv`, map pack) and compared across the GlobalTIS files (`notes/14_cal_variants.md`).
- What is still open: `python3 scripts/check_wave.py --list` (names) and `python3 -m tools.simtec_mappack open --partly` (calibration items).
- What is on the car now: [docs/APPLIED_MODIFICATIONS.md](../../../docs/APPLIED_MODIFICATIONS.md). Rules for any change:
  [custom/INVARIANTS.md](../custom/INVARIANTS.md).

---

## 1. Which note to read

"Read first" is the authoritative note for the subsystem. "Also" adds detail or evidence and doesn't contradict it. Notes 01 to 13 are the
function-by-function reference for one address range each.

| Subsystem | Read first | Also | In short |
|---|---|---|---|
| Maths and map lookup library | [01](notes/01_lib.md) | | Fixed-point helpers, 1D/2D map readers, filters |
| Start-up, scheduler, tasks, ports | [02](notes/02_sys.md) | [54](notes/54_monitor_system.md), [39](notes/39_sys_io_dpid.md) | 1 ms tick, 5/10/100 ms and 1 s tasks, plus tasks every half crank turn |
| Analog inputs, SPI bus, driver chips | [52](notes/52_diag_io.md) | [56](notes/56_ignition_output.md), [46](notes/46_cam_io_leftovers.md) | Four SPI chips: knock, monitoring, two output drivers |
| Crank and cam sync | [55](notes/55_crank_cam.md) | [03](notes/03_099.md) | The first gap in the crank wheel gives sync; the cam alone is only a backup |
| Coils and injectors | [56](notes/56_ignition_output.md) | [19](notes/19_inj_ign_outputs.md), [42](notes/42_fuel_ignition.md) | CC0–3 = injectors, CC4–7 = coils. Everything per cylinder counts 1-3-4-2. `0xCD22` is the start of injection |
| Fuel-cut patterns | [19](notes/19_inj_ign_outputs.md) | [53](notes/53_torque.md), [55](notes/55_crank_cam.md) | `0x7194A` is indexed by a pattern number, not by a cylinder count |
| Pedal to torque, coordinator | [11](notes/11_tq.md) | [53](notes/53_torque.md), [41](notes/41_torque.md), [20](notes/20_torque_delivery.md), [22](notes/22_powertrain.md) | Pedal → demand → floor → ramps → air and spark. Delivered torque is `0xCFF0`/`0xCFF2`, not `0xE55E` |
| Spark angle | [28](notes/28_spark_path.md) | [07](notes/07_0b7.md), [04](notes/04_0a5.md) | 0.375° per count. Transient retard adds about 5–13° warm at 800–1000 rpm on load steps |
| Air charge and throttle | [29](notes/29_air_path.md) | [45](notes/45_air_throttle_sensors.md), [23](notes/23_airpath.md), [09](notes/09_0c4.md) | MAP only, no air mass meter. Manifold filling takes 0.31 s at 800 rpm |
| Cam phasers | [30](notes/30_vvt.md) | [46](notes/46_cam_io_leftovers.md), [08](notes/08_0be.md) | Warm part load runs 39° exhaust retard |
| Fuel amount, wall film | [27](notes/27_fuel_transient.md) | [58](notes/58_fuel_lambda.md), [42](notes/42_fuel_ignition.md), [12](notes/12_0d6.md) | On lift-off the film correction is much larger and longer than on tip-in |
| Fuel counter, petrol level, pump | [58](notes/58_fuel_lambda.md) | [18 pump](notes/18_pump_fan_alternator.md), [45](notes/45_air_throttle_sensors.md) | Counter step 0.03 ml; level in litres = X/655.36 |
| Engine state machine, fuel cut | [12](notes/12_0d6.md) | [32](notes/32_drivetrain.md) §3, [26](notes/26_status.md), [24](notes/24_handover.md) | `0d997c`, once per half crank turn |
| Idle control | [07](notes/07_0b7.md) §3 | [57](notes/57_idle_air_body.md), [43](notes/43_idle_drivetrain.md), [09](notes/09_0c4.md) | One fast correction split into air and spark, one slow integral |
| Clutch, gear, engaged detection, brakes | [32](notes/32_drivetrain.md) | [43](notes/43_idle_drivetrain.md), [57](notes/57_idle_air_body.md), [06](notes/06_0b2.md) | `FD40.13` "engaged" follows the rpm/speed ratio, not the clutch switch |
| Cruise control | [36](notes/36_cruise.md) | [06](notes/06_0b2.md), [47](notes/47_ac_cooling_cruise_nvm.md) | PI controller, joins the pedal demand before the ramps |
| Lambda control, fuel trims | [33](notes/33_lambda_ctrl.md) | [44](notes/44_exhaust_side.md) | Trims learn above 80.25 °C, clamp ±12 % |
| O2 sensors, heaters, catalyst, tank venting | [38](notes/38_obd_diag_evap.md) | [44](notes/44_exhaust_side.md), [08](notes/08_0be.md) | Front heater `0c441c`, rear heater `0c407a`. Tank venting is allowed at idle |
| Misfire and knock | [34](notes/34_misfire_knock.md) | [44](notes/44_exhaust_side.md), [08](notes/08_0be.md) | Knock control is off at warm idle |
| Temperature models, loss torque, thermostat, fan | [31](notes/31_temps_losses.md) | [18 pump](notes/18_pump_fan_alternator.md), [47](notes/47_ac_cooling_cruise_nvm.md), [10](notes/10_0c9.md) | Oil temperature is a model |
| A/C compressor | [47](notes/47_ac_cooling_cruise_nvm.md) | [25](notes/25_ac_compressor.md) | The ECU switches the relay; order and cut-outs |
| Level-2 torque monitor | [37](notes/37_level2_monitor.md) | [54](notes/54_monitor_system.md), [04](notes/04_0a5.md) | 15 checks with their own maps and their own checksum |
| Monitoring chip and its self-test | [40](notes/40_watchdog_level2.md) | [54](notes/54_monitor_system.md), [09](notes/09_0c4.md) | The self-test has its own maps and vectors: never edit them |
| Fault memory, OBD monitors | [51](notes/51_obd_faults.md) | [38](notes/38_obd_diag_evap.md), [48](notes/48_diag_obd.md), [10](notes/10_0c9.md) | 10 slots, fades with each tested clean trip |
| Tester services, `$AE`, `$23`, DPIDs | [48](notes/48_diag_obd.md) (`$AE`) | [05](notes/05_0aa.md), [39](notes/39_sys_io_dpid.md), [52](notes/52_diag_io.md) | `$2C` is not there; 25 fixed DPIDs |
| CAN and CCP | [49](notes/49_can_ccp.md) | [02](notes/02_sys.md), [05](notes/05_0aa.md) | HS-CAN and the ESP bus, messages and time limits |
| Saved values (adaptive flash), power-down | [13](notes/13_0dc.md) | [50](notes/50_nvm_immo_prog.md) | What survives a key-off and a reflash |
| Boot block, flashing, recovery | [15](notes/15_boot.md) | [13](notes/13_0dc.md) §5 | An interrupted calibration flash leaves the ECU in the CAN boot loader |
| Immobiliser | [16](notes/16_immobiliser.md) | [50](notes/50_nvm_immo_prog.md), [47](notes/47_ac_cooling_cruise_nvm.md) | Car Pass, key messages, spare ECU |
| Oil life, oil level | [10](notes/10_0c9.md) | [35](notes/35_dormant_features.md) §2.7, [31](notes/31_temps_losses.md) | Six separate limits: days, km, revs, cold starts |
| Features this car's coding switches off | [35](notes/35_dormant_features.md) | | Config word `0xC514` |
| Emissions behaviour | [17](notes/17_emissions_audit.md) | | Cold-start mode, odometer factor, dormant features |
| Factory calibrations, other Simtec versions | [14](notes/14_cal_variants.md) | [18 lineage](notes/18_simtec_lineage.md) | All GlobalTIS files compared |
| Replay of the v2 drives | [21](notes/21_v2_replay.md) | [22](notes/22_powertrain.md), [23](notes/23_airpath.md), [24](notes/24_handover.md), [26](notes/26_status.md) | Evidence from recordings. New work belongs in `tools/calsim` |

---

## 2. Verified Execution Rates & Control Architecture

Rates that matter when reading or changing a table:

- **Hardware & scheduler base (`02_sys.md`):** 1 ms hardware tick (CC26, triggers 16-ch ADC auto-scan), 5 ms scheduler base tick, 10 ms / 100 ms / 1 s task queues, plus crank-segment tasks (every 180 °CA = 37.5 ms at 800 rpm).
- **Torque chain actual execution rates (`10_0c9.md`, `11_tq.md`):**
  - **10 ms:** `tq_loadchange_damping` (`0d1538`, task `0x83`), `idle_pd_ctrl` (`0bb648`, task `0x86`), `thr_setpoint_task` (task `0x86`), `sens_pedal_*` (`0cddb0`, task `0x3D`), `tq_coordinator` (task `0x83`).
  - **20 ms (alternating on `0xFD66.9` in `0ce720`, task `0x81`):** `tq_pedal_demand` (`0d0814`), `idle_i_ctrl` (`0bb8d2`), `tq_target_from_demand` (`0d0bde`), `drv_flare_detect` (`0b5368`).
  - **40 ms:** `tq_antistall_floor` (`0d0a98`, every 4th pass in task `0x82`), `tq_max_calc` & `tq_mon_prelimit` (alternating on `0xFD66.10` in task `0x81`), and **Level-2 torque monitor** (`0a4f16`, 4 slots × 10 ms).
  - **500 ms (5-phase 100 ms switch in `0cf418`, task `0x1C`):** base idle targets (`0xE18C..0xE196`) and per-gear fuel-cut exit rpm (`0xCC05`/`0xCC06`). Changing gear/neutral therefore has up to **0.5 s lag** before `0xCC05`/`0xCC06` refreshes.
  - **Per crank segment (max of 10 ms or `30000 / rpm` ms):** `eng_state_machine` (`0d997c`, task `0x15`), knock control (`0c1de4`, task `0x8C`), and VVT edge/control tasks (`0x7B–0x7D`, every 360 °CA).
- **Air-charge architecture (`09_0c4.md`):** Z16XER runs **pure MAP speed-density** (`0x704A5 = 0`, `0x704A7 = 1`) with a 20-map dual-VVT + VIS volumetric-efficiency model (`0c5e78`) and an inverse throttle-body model.
- **Diagnostics & live telemetry (`05_0aa.md`, `10_0c9.md`):**
  - HS-CAN `0x110`/`0x120` broadcast rpm, pedal, throttle, and torque every 10 ms.
  - `$AA` DPID stream (`0x5E8`) is decoded into named RAM variables by `tools/dpid_decode.py`.
  - `$23` ReadMemoryByAddress works with **24-bit addresses and no security access** on any RAM variable.

---

## 3. Root-Cause Map of Every Driveability Complaint

Explanations of the first complaints from the **stock** firmware and calibration. They are explanations, not test results: the owner's own
words, what each version changed and what is still open are in [docs/OWNER_COMPLAINTS.md](../../../docs/OWNER_COMPLAINTS.md).

| Complaint | Root Cause in Firmware & `SA58300A` Calibration | Where Documented |
|---|---|---|
| **Binary pull-away; revs jump to 1100–1200 then go flat** | Standstill manual pedal map `0xAD00` (< 3 km/h) acts as an idle-up governor (0.4% pedal → 44% demand at 600 rpm, 21% at 800, 0% at 1600), creating a flat equilibrium around 1100–1200 rpm. | `ECU_SIMTEC75.md` §5, `11_tq.md` §4.1/§6.4 |
| **Sluggish rolling at 2–5 km/h** | Above 7 km/h (`0x45D`), ECU blends to moving map `0xB300` and stays there until < 3 km/h (`0x45E`). At 800–1200 rpm, `0xB300` gives 2–6% demand vs 21–38% on standstill. **GM fixed this in 2010–2011 (`VA/VD/VF/XA`)** by adding a low-rpm floor to `0xB300` (13–34% at 600–800 rpm). | `11_tq.md`, `14_cal_variants.md` §4.1 |
| **Pedal dead zone & lag on slow/small inputs ("jab then settle" works)** | Three stacked causes: (1) Pedal 1 bottom deadzone `0x703F8 = 27` ADC (**5.7% of active pedal stroke**; `v_pedal_pos = 0` until 1.147 V); (2) `tq_pedal_demand` runs at **20 ms**; (3) `tq_loadchange_damping` (`0d1538`, 10 ms) stacks pedal-position (`0xA344`), target-rate (`0xA444`), and gap (`0xA44C`) multipliers so small slow inputs creep at **3–12%** of nominal step, while tip-out Zone 3 (`0xA380`) is instant (0 passes), letting a quick jab bypass the creep. | `10_0c9.md` §4c, `11_tq.md` §4.4 |
| **Lift-off jolt ("earthquake")** | Tip-out Zone 3 (`0xA380`) is **0 everywhere** in all Z16XER calibrations → torque drops in a single 10 ms pass to just above zero before easing through lash (25–30 passes). Z18XER (`WA/TD/TH/TM`) uses non-zero 2–38 passes in gears 1–3. | `11_tq.md`, `14_cal_variants.md` §4.2 |
| **Rev hang on upshift/lift-off** | Fuel-cut delay map `0x7D600` is a flat **90 (0.9 s)**, plus slow tip-out Zone 1 (`0xA368`, 50–100 passes) and idle-state tip-out (`0xA3D4`, 150–250 passes above 1200 rpm), and fuelled drag ≈ cut torque. | `11_tq.md`, `12_0d6.md` §4.1/§5 |
| **Unpredictable downshift blips & "blip before clutch" habit** | Clutch switch (`S41`) does **not** force gear 0 (`0x48C = 0`), and `drivetrain_engaged` (`FD40.13`) only follows the clutch below `idle_target + 100 rpm`. Blips therefore hit in-gear Zone 3 damping (82–120 passes) until clutch-flare (`0b5368`, 20 ms) or ratio-change trips. Also `0cf418` lags up to **500 ms** switching fuel-cut exit from 1024 rpm (in-gear) to 1184 rpm (neutral). (BOS `0cde9c` requires 1.5 s continuous brake+pedal, so it is **not** blocking blips.) | `06_0b2.md`, `10_0c9.md` §4c, `12_0d6.md` |
| **"Second idle point" (~470–510 rpm) & 432 rpm dip in `revdrop2.log`** | Any `v_pedal_pos > 0` leaves idle control (`FD3E.12`), so the idle correction ramps out and the idle reserve fades. In part load, the anti-stall floor (`0d0a98`, 40 ms) is filtered with **τ ≈ 3.4 s** (`0x12B = 3/256`) until rpm drops below **60% of idle target** (`0x696` = 470–510 rpm), where it snaps to unfiltered protection. | `11_tq.md` §6 |
| **Stall on clutch-in (~12 km/h, pedal released)** | Idle control has **0 warm min-combustion floor** (`0x7E27C = 0`), **no I start value when warm** (`0x78102 = 0` at ≥ 60 °C), and disengaged I-term can wind negative down to `−1280` while coasting above 780 rpm (`I` gain < 1 Nm/s near zero error). Combined with LPG fuel-cut re-entry, any combustion dip removes all margin. | `07_0b7.md` §6, `12_0d6.md` §4.3 |
| **Weak / low cold idle** | Manual base cold idle `0x7D014` is only **1000 rpm** at ≤ 0 °C (900 at 25 °C, 800 at 50 °C, 780 at 80 °C), cold-start-mode idle raise `0x7CFF4` (`17_emissions_audit.md`) is `0` at ≤ 0 °C, rolling-speed floor `0x7D038` is disabled (`255 rpm`), and slew rate `0x7029B` is 50 rpm/s. | `09_0c4.md` §4c, `10_0c9.md` |
| **"Gutless below 2000 rpm"** | Two concrete mechanisms found: (1) **VVT heavy internal EGR** (`08_0be.md`): warm part-load below 2000 rpm runs **39.0 °CA exhaust retard** (`67` vs park `171`), and tip-in requires a 30–41 °CA cam swing gated by 360 °CA task rate and low-rpm slew-rate limits (28% of 4000 rpm rate); (2) **persistent knock adaptation** (`0xC96A–0xCA59`, `08_0be.md` & `13_0dc.md`): learned retard up to −12 °CA survives key cycles and decays very slowly (worth checking live on LPG via `$23`). | `08_0be.md` §4c, `13_0dc.md` §6c |

---

## 4. Safety, Monitoring & Checksum Rules (Must-Know Before Any Edit)

The rules for a change are in [custom/INVARIANTS.md](../custom/INVARIANTS.md). Four independent layers in the ECU govern what is safe:

### 4.1 Checksums (Two Independent Checks)
1. **Main calibration & program CRC-16 (`09ad0e`, `tools/simtec_cks.py`):** Reflected CRC-16 (`0xA001`, seed `0x3033`), cal record at `0x73EE0` (`0x70000–0x73ADF`, `0x74000–0x7E9BD`). Mismatch → watchdog-module error `0x0A` → 7 software resets → all injectors off (`13_0dc.md` §5.3).
2. **Level-2 ROM additive checksum (`09aada`, task `0x57`):** 32-bit LE16 word sum over monitor cal blocks `0x73A00–0x73ADD` + `0x7E5EE–0x7E9BB` (seed `0xA5A5A5A5`) compared against **`0x73EDC` (`0xA65B824B`)**. Outside the CRC ranges; supported by `tools/simtec_cks.py` (verified on all 10 stock `.dr` files). Mismatch → WDM error 8 → 7 software resets → all injectors off (`04_0a5.md` §4).

### 4.2 Level-2 Torque Monitor (`37_level2_monitor.md`)
- Runs every 40 ms (task `0x58`). Uses its **own** cal blocks (`0x73A00–0x73ADD`, `0x7E5EE–0x7E9BB`) and does **not** read the main pedal, damping, idle, or fuel-cut tables.
- **Pedal maps (`0xAD00/B300/BB00/C200`):** Monitor compares actual air-load torque against its own manual pedal map **`0x7E75C`** (no standstill/Sport blend). Staying at or below `0x7E75C` (within ~+15% at ≥ 1200 rpm) needs no monitor change; exceeding it for ~0.5 s triggers light reaction (throttle limp-home + hard **1504 rpm** limit).
- **Load-change damping (`0d1538`):** Tip-in damping is always safe. Tip-out from high load must settle in **≤ 1.0 s** (0.3–0.5 s Zone-3 ramp is well inside margin; ≥ ~1.25 s trips `0xFD28.15`).
- **Anti-stall floor (`0d0a98`):** Monitor rebuilds the floor from mirror copies **`0x73A23`, `0x73A68`, `0x73A66`, `0x7E952`** and checks `v_tq_min` at **all rpm once running** (`11_tq.md` §6.5). Editing main anti-stall (`0x7012B`/`0x70696`/`0x70694`) requires updating the mirrors **and** `0x73EDC`.
- **Idle target (`0x7D014`/`0x7CFDC`):** Must stay **≤ 1216 rpm** (`0x7E8E2`) unless `0x7E8E2` and `0x73EDC` are raised in step (`09_0c4.md`).
- **Warm min-combustion torque (`0x7E27C`):** Has a monitor copy (`0x90A46`) that must match if changed (`07_0b7.md` §6.3).

### 4.3 Monitoring-chip self-test (`40_watchdog_level2.md`, **do not touch**)
- Task `0x59` (`0c7344–0c799c`, queued by `sys_wdm_exchange` `099b88`) runs test vectors through **its own copies** of the monitor maps
  (`0x75F22`, `0x7811A`, `0x76BDC`, `0x75A7E/86`, `0x75C86`, `0x7810A`). The result `0xE7C4` must be one of the 10 answers at `0x716F6–0x71709`.
- The engine never uses these maps, so editing them improves nothing. It makes the reply to the chip wrong, which most likely ends in resets.
  `custom/build.py` refuses such an edit. The items right after them are ordinary cruise, knock, cam, spark and idle data.

### 4.4 Other Guardrails & Reflash Effects (`10_0c9.md`, `13_0dc.md`)
- **Pedal bottom deadzone `0x703F8 = 27`:** Never lower it below resting Pedal 1 ADC noise above `208` ADC, or `v_pedal_pos` stays non-zero at rest and permanently disables idle control and overrun fuel cut.
- **Warm-reset E-gas limp latch (`0ce2a6`):** Complement pair `0xE7EC/0xE7EE = 0xAF50` latches limp across CPU/watchdog resets until power cycle.
- **Post-reflash resets (`13_0dc.md` §5.4):** Bootloader reflashing resets throttle learned stops, mixture (LTFT), and start adaptations; expect a throttle re-learn (KL15 on) and a few drive cycles to re-adapt.

---

## 5. Which tables act on which complaint

Levers found in the stock calibration, with what the monitor and the checksums need. This is not a to-do list: what was really changed and why
is in `explain/calibrations/` and [docs/APPLIED_MODIFICATIONS.md](../../../docs/APPLIED_MODIFICATIONS.md). Values come from the Z16XER files;
never copy Z18XER (`WA58300A`) values, they are for another engine.

| Goal | Main Calibration Target(s) | Factory Reference / Direction | Monitor / Checksum Impact |
|---|---|---|---|
| Fix slow-roll dullness & standstill/moving split | `0x7AD00`, `0x7B300`, `0x7BB00`, `0x7C200` | Copy a single smooth curve (or adopt GM's 2010 `VA/VD/VF/XA` `0xB300` low-rpm floor) staying ≤ `0x7E75C` at ≥ 1200 rpm | Main CRC only (if ≤ `0x7E75C`) |
| Remove small-input lag & lift-off shock | `0xA2D8/E4/F0`, `0xA368/74/80`, `0xA444`, `0xA44C`, `0xA344` | Flatten gap/rate/pedal factors; uniform short Zone 2/3 ramps; add a gentle non-zero tip-out Zone 3 `0xA380` (total tip-out ≤ 0.5 s) | Main CRC only (safe if tip-out ≤ 1.0 s) |
| Reduce rev hang | `0x7D600` (FC delay), `0xA368` (tip-out Z1), `0xA3D4` (idle tip-out) | Reduce `0x7D600` from 90 (0.9 s); shorten `0xA368`/`0xA3D4` | Main CRC only |
| Fix light-pedal 500 rpm fall-through | `0x7012B` (filter `3`→faster) ± `0x70696` (0.6 threshold) | Speed up `0x7012B` (smooth, no switching step) | **Update L2 mirrors (`0x73A23/68/66`) + `0x73EDC`** + main CRC |
| Add warm idle / clutch-in stall margin | `0x78102` (warm I start value), `0x70984` (disengaged I min −1280→−320), `0x7E27C` (warm min-combustion) | Modest warm start value & limit negative I wind-up | Main CRC (+ `0x90A46` + `0x73EDC` if `0x7E27C` touched) |
| Smooth fuel-cut re-entry jiggle | `0x71972` / `0x72339` (skip-pattern steps), `0x770F5` (warm FC exit rpm) | More steps than the stock `0xFF → 0x40` with masks of the car's own table `0x7194A` ([19](notes/19_inj_ign_outputs.md)); raise warm `0x770F5` slightly (`1024 → 1152–1216 rpm`) | Main CRC only |
| Stronger cold idle | `0x7D014` / `0x7CFDC` (≤ 25 °C rows), `0x7CFF4` (cold-start-mode raise, only 17–40 °C starts) | Raise ≤ 25 °C rows keeping all targets ≤ 1216 rpm (`0x7E8E2`) | Main CRC only (if ≤ 1216 rpm) |

---

## 6. Live Car Diagnostic Findings (2026-12-07 / 2026-12-08)

Captured read-only on this car using `tools/ecu_log.py` (`snapshot`, `drive-diag`, OBD Mode `01`, and pedal sweep) and visualized with `tools/simtec_vis.py` (`torque_visualizer.html`, `torque_visualizer_creep.html`). All traces are saved in `traces/2026-12-07_ecu/`.

1. **Pedal potentiometer health & measured physical deadzones (`snap_keyon.log`, `pedal_sweep.jsonl`):**
   - Dual pedal sensors are in mint condition: resting `P1 = 200 / P2 = 100 ADC` (`0.978 V / 0.489 V`), floored `P1 = 768 / P2 = 382 ADC` (`3.754 V / 1.867 V`), smooth across 3 full sweeps with max `|P1 − 2·P2| = 6 ADC` (fault threshold starts at `86 ADC`).
   - Against calibration window `235 → 707 ADC` + stock `0xB300` hitting 100% torque at ~45% `v_pedal_pos`: **first `6.2%` of physical travel (`200→235 ADC`) is dead**, **next `37.3%` (`235→447 ADC`) spans 0→100% engine torque**, and **last `56.5%` (`447→768 ADC`, incl. `10.7%` pure ADC top deadzone past `707`) is flat at 100%**.
   - Target direction for a future pedal curve: linear/progressive curve using ~`75–85%` of travel (doubling modulation resolution) paired with trimmed bottom deadzone (`0x703F8` `27 → ~10–12`), mild low-rpm anti-bog floor, and fast uniform damping so heel-and-toe blips stay crisp without needing a 0.5 s hold.
2. **Knock adaptation is clean (`snap_keyon.log`, `snap_warm_idle.log`):**
   - Key-on: all 240 cells `0x80` (`0.0°` retard). Warm idle after 4,800 rpm driving (`ECT = 96 °C`, `Oil = 92 °C`): Cyl 1–3 `0/60`, Cyl 4 one cell at `0x7E` (`−0.75°`). Rules out LPG learned knock retard as a cause of low-rpm dullness.
3. **Idle I-term wind-up & zero-pedal clutch slingshot confirmed live (`diag1.jsonl`, `diag2_creep.jsonl`):**
   - Clutch-in coasting (`diag1.jsonl` `dt = 84–89 s`): `I` wound down to **`−562`** (~−18 Nm bias) with the air share `D3B4` at −335 and the spark share `D3B6` at −574; `diag2_creep.jsonl` (`dt = 98 s`): `I = −208`, forcing `D3B4 = +686, D3B6 = +1177` on clutch re-engagement.
   - Zero-pedal 1st-gear pull-away (`diag2_creep.jsonl` `dt = 14–26 s`, `ped = 0%`): dipped to **`524 rpm`**, `I` wound up to **`+1171`**, then slingshot to `10 km/h / 1237 rpm` (crossing 7 km/h and locking `standstill_blend` at `100%` Moving map for the next 100 s). Brushing `3.1%` pedal at `6 km/h` (`dt = 69.6 s`) switched idle control off and handed control to the Moving map.
4. **A/C transition (`diag1.jsonl` `dt = 584–593 s`) & summer 2nd-gear shudder:**
   - Confirmed `idle_target` `780 → 850 rpm` and `fc_exit` `1184 → 1440 rpm`. In cold weather, A/C feedforward (`airRes` `1023 → 1408`) exceeded actual compressor drag so idle pulled `−158..−204` negative torque to hold 850 rpm (explaining why cold A/C didn't eliminate rev hang). In hot summer heat, heavy compressor drag (~12–15 Nm) combined with low-pedal moving-map torque, tip-in creep, and 39 °CA VVT EGR leaves net wheel torque oscillating right across `0 Nm` driveline lash until more gas is applied.
5. **Fuel-cut re-entry jiggle (`0bb0dc`, `0x71972`, `0x770F5`):**
   - Z16XER (`SA58300A` & `VA58301A`) jumps directly from all-cut (`0xFF`) to 7 of 8 injections (`0x40`) at `1024 rpm`, vs. Z18XER (`WA58300A`) using a 2-step progressive re-entry (`0x88 → 0x40 → 0x00`). Combined with `+11%` LTFT on fuel-cut re-entry, the first firing delivers a noticeable lash jiggle.
6. **O2 sensors, catalyst & petrol vs. LPG fuel trims (`petrol_fueltrim.jsonl` + live O2 tests):**
   - **O2s & catalyst 100% healthy:** `B1S1` swings `0.000–0.915 V` with crisp 0.27–0.3 s fuel-cut transitions (91 crossings / 131 s); `B1S2` sits steady (`0.562 V` petrol idle, `0.529 V` avg drive); OBD readiness `00 07 61 00` = `0` DTCs, MIL OFF, Cat/O2/Heater monitors all PASSED.
   - **Fuel trims show a parallel ~8% idle→high-load drop on BOTH fuels:**
     - Petrol: `+12.8%` (idle) → `+12.5%` (0–20% load) → `+9.3%` (20–45% load) → `+4.2%` (65–100% load) (`Δ ≈ −8.6%`).
     - LPG: `+7.8%` (idle) → `~0%` (cruise) (`Δ ≈ −7.8%`).
     - **The long-term trim on petrol is at its limit** (found 2026-12-17): the ECU clamps the part-load trim to ±12.0% (`0x70960/95E`), and the recording shows `11.7%`, the OBD reading of that limit, in 138 of 245 samples. The short-term
       trim averaged −1% there, so the mixture was still right, but there is no learning range left on the lean side.
     - Points to a small idle/light-load unmetered-air or pre-O2 exhaust leak (worth checking EVAP purge valve, intake/booster hoses, exhaust manifold gasket, and double-checking the replaced valve cover's PCV suction), plus a ~5–8% petrol-vs-LPG offset (rarely used petrol injectors/pressure or intentional LPG richness).
7. **Tooling & flashing notes:**
   - **OP-COM HS-CAN ISO-TP (`tools/ecu_log.py`):** Must use Flow Control `STmin = 10 ms` (`30 00 0A`) and disable `$AA` DPID bursts during `$23` multi-frame reads so OP-COM's PIC RX buffer never overflows.
   - **Security & bootloader (updated 2026-12-12):** `$27 01` returns a per-ECU fixed 2-byte seed; the key follows GM seed→key variant `0x0A` (reversed from TIS2000 `DllSecurity.dll`, `notes/15_boot.md`; verified live on a Z16XER ECU). The 4-digit Car Pass is the immobiliser code: it is what `$AE` CPIDs 60/6E and the `0x488` `$3B` 61/63/6C messages compare, while `$27 AA` only uses its last digit and grants nothing beyond `27 01` (`notes/16_immobiliser.md`). The 64 KB boot block (flash `0x00000–0x0FFFF`) is absent from GlobalTIS SPS and was analysed from a Z18XER full dump (matching the Z16XER boot block code byte-for-byte). Recovery (2026-12-18, `notes/15_boot.md`): an interrupted or failed flash leaves the ECU in the CAN boot loader (markers destroyed before the erase, rewritten only after a CRC-checked verify, application started only with valid markers), and downloads cannot reach the boot or adaptation/immobiliser sectors. So a calibration-only flash needs no backup beyond the stock SPS `SA58300A.dr`. A full backup (bench read, since `$23` cannot reach the adaptation sectors) is still needed before anything that touches those sectors.
   - **Calibrations of this car (`ecu/simtec75/custom/`):** `tools/simtec_cks.py` checks and fixes the main CRC-16 (`0x73EE0`) and the
     Level-2 sum (`0x73EDC`). Versions and flash dates: [docs/APPLIED_MODIFICATIONS.md](../../../docs/APPLIED_MODIFICATIONS.md).

---

## 7. Facts that change how an edit or a log is judged

| Fact | Where |
|---|---|
| Neutral and in-gear stay different even with flat gear tables: the code itself branches on `FD40.13` | [32](notes/32_drivetrain.md) |
| `0x704D6`/`0x704D7` must never be 0: that caps the torque at 100 Nm. The same 100 Nm apply whenever the throttle motor is switched off | [41](notes/41_torque.md), [53](notes/53_torque.md) |
| The soft rev limiter's partial cut is uneven in the Z16XER files: steps 2/4/6/8 skip 4/1/3/8 of 8 injections | [41](notes/41_torque.md) |
| The idle error `0xE16C` is frozen above 2500 rpm unless idle control is on: don't read it there | [57](notes/57_idle_air_body.md) |
| Single-cylinder spark trims `0x7009E`/`9F`/`A0` belong to cylinders 3/4/2 | [56](notes/56_ignition_output.md) |
| A coil fault only stores its code: `0x7049C` leaves the petrol on | [42](notes/42_fuel_ignition.md) |
| P0068 only trips beyond ±70 %, so its absence doesn't rule out an air leak | [45](notes/45_air_throttle_sensors.md) |
| Fan after-run: the "very hot" stage (`0x70361`/`0x70362`) switches no relay on this car | [47](notes/47_ac_cooling_cruise_nvm.md) |
| `$AE 40` saves the learned values (`$3B 41` resets them). `$AE` 35, 15-08, 23, 33 and A0 are risky | [48](notes/48_diag_obd.md) |
| `$AE 14` (heater test) leaves the oxygen sensor heaters off until the ECU powers down; `$AE 31`/`32` store the idle speed for good | [52](notes/52_diag_io.md) |
| P0601 can also come from restarts or a bad link to a chip on the board; P0650 means the dashboard was silent for 3 s | [51](notes/51_obd_faults.md), [54](notes/54_monitor_system.md) |

### Reading values on the car

`$2C` is not supported (NRC `0x11`). Fixed DPID `0x37` gives the filtered cam positions (`0xD41E`/`0xD552`/`0xD3EA`) and DPID `0x13` byte 5 the
pedal byte `0xCB35`. Everything else is read with 24-bit `$23`:

- **Torque / state / loss:** `0xCC01`/`0xFDBE`, `0xE4CC`, `0xE4D6`, `0xE588`, `0xE648`, `0xE508`, `0xE5FA`, `0xC927`, `0xD36E`/`0xD372`
- **Transient fuel / lambda / tank venting / rough idle:** `0xE6B4`, `0xCC74`, `0xF6B2`, `0xF47A`, `0xF472..0xF478`, `0xF464`, `0xFDB6`, `0xD024`/`0xD176`, `0xD072`, `0xE3F8..0xE3FF`, `0xE3C4`
- **Oil and cams:** `0xCB19`, `0xD508`/`0xD50A`/`0xD534`, `0xD63C`/`0xD63E`/`0xD668`, `0xFD7C`
