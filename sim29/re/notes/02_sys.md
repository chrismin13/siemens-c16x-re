# 02 — `0x0E3000–0x0E9AF5`: OS, Scheduler, Startup/Shutdown, Hardware I/O Drivers, CAN1/CAN2, ISO-TP, WDM/L2 ROM Test & Program-Page-0 Tables (`0x90000–0x93FFF`)

Status: **all 175 functions** in `0x0E3000–0x0E9AF5` (plus **6 verified gap functions**: `0e3ece`, `0e3f36`, `0e5aa6`, `0e6560`, `0e87d8`, `0e9a0c`) are disassembly-verified at **100% high confidence** in [`sim29/re/symbols/02_sys.tsv`](../symbols/02_sys.tsv). Complete scheduler architecture, 84-task table (`0x00–0x53`), 16-event table, all 4 soft-timer groups, Ford CAN1/CAN2 tables, boot pointer table (`0x90200`), WDM/reset counters, Level-2 ROM test, and the `7M51BGA` `0x0E6FDC` PWM change are documented below.

---

## 0. Quick Reference: Clock, Time Base, Watchdog & Scheduler Architecture

- **CPU clock (`fcpu`) is 24.000 MHz**, independently proven four ways:
  1. `sys_timer_init` (`0e87b2`): `T01CON`/`T78CON` set `T1I = T8I = 3` (`fcpu / 64` = **375.000 kHz = 2.6667 µs/tick**). `sys_tick_isr` (`0ee992`) adds **`0x177` (375)** to `CC26` every interrupt → **exact 1.0000 ms** tick (cleaner than Simtec 75's `fcpu/128` + 187/188 alternation = 0.9987 ms).
  2. `sys_time32_elapsed_us` (`0e87ec`): scales T1 delta by `0x2AAA / 4096` = **2.6665 µs/tick** (`64 / 24 MHz`).
  3. CAN1 (`0e57c0`) `C1BTR = 0x1841` (`BRP=1`, `SJW=1`, `TSEG1=8`, `TSEG2=1` → 12 tq) and CAN2 (`0e3542`) `C2BTR = 0x3601` (`BRP=1`, `SJW=0`, `TSEG1=6`, `TSEG2=3` → 12 tq): with `f_CAN = fcpu / 2 = 12 MHz`, both yield **500.000 kbit/s**.
  4. `io_pwm_init` (`0e839c`): `PW2`/`PW3` (VVT cam solenoids) use `PS2=PS3=1` (`fcpu/64` = 375 kHz) and `PP2=PP3=0x4E1` (1249 → 1250 ticks) = **300.0 Hz** (matching `0xFB62`/`0xFB78 = 300`); `PW0` (throttle H-bridge, `0e6fc2`) uses `PS0=0` (`fcpu/1` = 24 MHz) and `PP0=0xBB7F` (47999 → 48000 ticks) = **500.0 Hz** (`0x5DBF` = 23999 → **1000.0 Hz** in `7M51BGA`).
- **Scheduler tick is 5 ms:** `sys_tick_isr` (`0ee992`, CC26 on T8, ESFR `CC26IC = 0x5B`, ILVL 6, GLVL 3) counts down `v_tick_div5` (`0xF4F6`, reload `5`) and sets **`0xFD96.4`**.
- **Scheduler dividers (`09a6d2`, initialized in `09a6ba`):** all three count 5 ms ticks:
  - **5 ms slot:** direct call `099376` (`io_adc_mux_step` + queues task `0x1D`), then **4** 5 ms soft timers (`0xF7CA..0xF7D1`).
  - **10 ms slot:** `v_sched_div10` (`0xF42D`, init `2`, reload `2`) → `0993ac` (**services WDT**, queues Q1 & Q2 10 ms tasks), then **26** 10 ms soft timers (`0xF7D2..0xF805`).
  - **100 ms slot:** `v_sched_div100` (`0xF42E`, init `21`, reload `20`) → computes CPU load `v_cpu_load` (`0xF83A`) & peak (`0xC37E`) from idle counter `v_idle_cnt` (`0xF83C` vs `0x6304` = 25348), calls `09977c`, then **19** 100 ms soft timers (`0xF806..0xF82B`).
  - **1 s slot:** `v_sched_div1s` (`0xF42F`, init `200`, reload `200`) → `0998b0`, then **7** 1 s soft timers (`0xF82C..0xF839`).
- **Watchdog:** `WDTCON = 0xEA01` + `SRVWDT` at the start of the 10 ms slot (`0993ac`). `WDTREL = 0xEA`, `WDTIN = 1` (`fcpu/128`), so timeout = `(0x10000 − 0xEA00) × 128 / 24 MHz` = **30.04 ms** (same as Simtec 75; up to two missed 10 ms slots tolerated). During power-down sticky-relay wait (`0e88e4`), WDT is temporarily extended to `0xC501` (**80.2 ms**) and `0x6D01` (**200.5 ms**).
- **Cooperative scheduler (`sys_scheduler` `09a92c`):** non-preemptive (only ISRs preempt). Each pass loops back to the top in strict priority order:
  1. **5 ms tick check (`0xFD96.4`):** clears flag, runs `09a65e` (power-down / mode-4 timer) and `09a6d2` (slots + soft timers).
  2. **Pending event tasks (`v_os_event_pend` `0xFD00`):** `PRIOR` picks the highest set bit (`idx = 15 − bit`), clears it via mask table `0x909F4`, and calls `prog_sched_event_table[idx]` (`0x90736 + 4·idx`) via far-call helper `0df536`. Loops until `0xFD00 == 0`.
  3. **FIFO run queue Q1 (high priority, 32 entries, mask `0x1F`):** head `0xF430`, tail `0xF431`, ring `0xF436..0xF455`, overflow flag `0xFD96.6`.
  4. **FIFO run queue Q2 (medium priority, 128 entries, mask `0x7F`):** head `0xF432`, tail `0xF433`, ring `0xF456..0xF4D5`, overflow flag `0xFD96.7`.
  5. **FIFO run queue Q3 (low priority, 32 entries, mask `0x1F`):** head `0xF434`, tail `0xF435`, ring `0xF4D6..0xF4F5`, overflow flag `0xFD96.8`.
  6. **Idle hook:** calls `0999a4` (background program CRC check) and increments `v_idle_cnt` (`0xF83C`).
  - When dispatching a task ID `id` (`0x00..0x53`), the scheduler writes `v_sched_cur_task` (`0xE7D5 = id`) and calls `prog_sched_task_table[id]` (`0x9085E + 4·id`) via `0df536`.

---

## 1. Modules Found (`0x0E3000–0x0E9AF5` + `0x90000–0x93FFF`)

| Span | Module | Notes |
|---|---|---|
| `0x090010–0x093FF5` | Program-page-0 data region | CRC record, IDs, boot table `0x90200`, L2 ROM-test regions `0x90290`, CAN2/CAN1 tables, scheduler event/timer/task tables, EEPROM blocks, CRC-16/ARC table, map descriptors (§5) |
| `0x0E302A–0x0E31FA` | ADC + capture init (`io_adc_*`, `io_cc3/14_*`) | PEC0 16-ch auto-scan (`0xD4E0`), external 8:1 mux (`P3.12/P3.4/P2.8`, 5 ms step = 40 ms/ch), injected ADC (`0xF924`), Smart Charge `ALT_MON` CC3 (`P2.3`), CC14 (`P2.14`) |
| `0x0E31FE–0x0E41A6` | CAN2 driver & NM (`can2_*`) | Controller `0xEE00`, 500 kbit/s (`BTR=0x3601`), ESFR `XP1IC=0x4C`, 5 CCP objects (`0x7E8` RX, `0x7EA..0x7ED` TX), DAQ pools (`0xE594/E654/E6B4`), gap callbacks `0e3ece`/`0e3f36` |
| `0x0E41A8–0x0E5DCA` | CAN1 driver & ISO 15765-2 (`can_*`) | Controller `0xEF00`, 500 kbit/s (`BTR=0x1841`), ESFR `XP0IC=0x47`, 26 Ford HS-CAN messages (MO1 shared TX + MO2..MO15), ISO-TP (`0e463a`, BS=3, STmin=2 ms, pad `0x00`), bus-off NM (`0e5ac2`) |
| `0x0E5DCC–0x0E5F00` | Crank/cam capture HW (`crk_capture_*`) | Init (`TRAP #0x60`), stop (standstill flags `0xFDD4.6..7`) |
| `0x0E5F02–0x0E60E4` | Smart output-driver cyclic & mask (`io_odrv_*`) | 10 ms cyclic refresh for primary (`0e6ab2`/`0e6ccc`) & secondary (`0e85c8`/`0e85d8`) SPI smart drivers, 24 ms supply-validity mask (`0e600e`) |
| `0x0E60E6–0x0E61D4` | Microwire 93C86 SPI EEPROM low-level (`nvm_eeprom_*`) | 16-bit READ (`0x1800|a`), WRITE (`0x1400|a`), EWEN (`0x1300`), EWDS (`0x1000`) |
| `0x0E61D6–0x0E6584` | Wasted-spark 2-coil ignition HW & coil diag (`ign_*`) | 2 coils only (`CC12/P2.12` cyl 1/4, `CC13/P2.13` cyl 2/3), test pulse (3.89 ms), force-off, burn-time/impedance adaptive diag (`0e639c–0e6526`) |
| `0x0E6586–0x0E6894` | 4-cyl injection HW (`inj_*`) | Injectors on `CC5/P2.5`, `CC6/P2.6`, `CC1/P2.1`, `CC4/P2.4`; prime mask `0xE7DC=0x0F`, actuator test pulse, force closed/open |
| `0x0E6896–0x0E6A58` | Knock window, ports, digital inputs, KL15 wait, MAF lin | `CC0/P2.0` knock gate (`0.625 °CA/LSB`), double-read switch sampler (`40 µs`), `lib_hyst_u16`, 150 ms boot KL15 wait, safe ports + main relay, MAF curve `0xF0D26` |
| `0x0E6AB2–0x0E6FA8` | Primary SPI smart driver ASIC (`io_odrvA_*`) | 16-ch TLE6240-class SPI output driver frame builder, config frame, 2-bit/ch fault decoder with 51-pass open-load debounce |
| `0x0E6FB0–0x0E6FFA` | Safety cutoff pin & throttle PWM0 (`io_safety_pin_*`, `io_thr_pwm_*`) | `P3.15` ETC H-bridge enable/cutoff (`0e6fb0/b6/bc`), `PW0/P7.0` + dir `P6.5` (`PP0=0xBB7F` = 500 Hz; `0x5DBF` = 1 kHz in `7M51BGA`) |
| `0x0E6FFC–0x0E82A8` | External WDM Q/A, reset counters & L2 ROM test (`sys_wdm_*`, `sys_rstcnt_*`, `sys_l2_*`) | 10 ms SPI Q/A state machine (`0e6ffc`), 4 exact-S75 CPU/Q/A answer funcs (`0e79a0–0e7dcc`), complement-paired reset counters (`0e7934/4c/74`), incremental L2 prog+cal ROM checksum (`0e7f64/0e8080/0e827e`) |
| `0x0E82AA–0x0E8AF8` | Time base, PWM, power-down, secondary ASIC, VSS/APP1 | `CC28` APP1 pedal PWM, NVM lock refcount (`0e82f0/0a/1e`), power-down + KL15 off wait (`0e832e/52/68`, `0e88e4`), `io_pwm_init/stop` (`0e839c/0e859c`), secondary SPI driver (`0e85c8/d8/66`), boot crank-spin detect (`0e8692`), SPI init (`0e8764`), `sys_tick_init`/`sys_timer_init`/`sys_time32_*`, 30 ms Ubatt plaus (`0e8a10`), `CC17` VSS (`0e8a9c`) |
| `0x0E8AFA–0x0E9880` | Microwire 93C86 EEPROM block manager (`nvm_eeprom_*`) | Dual-mirror (primary + `+0x0D` backup) CRC-16 boot restore (`0e8afa`), 5-deep write queue (`0e8e36`), non-blocking task `0x02` (`0e8e9e`), 60 s background verify (`0e9770/a8`) |
| `0x0E9882–0x0E9AF5` | Startup, reset wrappers & shutdown (`sys_main`, `sys_hw_shutdown`) | Boot entry `0e9882`, warm/cold counter helpers (`0e99b6–0e9a02`, `0e9ae8`), gap `sys_hw_resume` (`0e9a0c`), `sys_hw_shutdown` (`0e9a18`) |

---

## 2. Complete Scheduler Tables (Tasks, Events & Soft Timers)

### 2.1 Task Table (`0x9085E–0x909AD`, 84 Tasks `0x00–0x53`)

Queue order in fixed slots:
- **5 ms (`099376`):** direct `io_adc_mux_step` (`0e3126`) → Q1: `0x1D`.
- **10 ms (`0993ac`):** `WDTCON=0xEA01; SRVWDT` → Q1: `0x16, 0x17, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15` → Q2: `0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x2C, 0x3A` → `[if cal-RAM dev mode 0xF4F7==3 && 0xFD96.9: Q1 0x25 + CCP DAQ 0a4a26]`.
- **100 ms (`09977c`):** Q2: `0x26, 0x27, 0x32, 0x3B` → Q3: `0x51` → `[if cal-RAM dev mode: Q2 0x24]`.
- **1 s (`0998b0`):** Q2: `0x3D, 0x33` → Q3: `0x42, 0x43, 0x52`.

| ID | Entry | Name / Role | Scheduled (Rate / Queue / Trigger) | Key Callees |
|---|---|---|---|---|
| `0x00` | `0e976a` | `nvm_eeprom_write_task` | on demand Q3 from `0e96fe` (5 ms timer 1, when `0xFD90.2` write-wait) | `0e8e9e` |
| `0x01` | `0e97a8` | `nvm_eeprom_verify_task` | 60 s Q3 from `0e9770` (1 s timer 0) | `0e97ba` |
| `0x02` | `0e8e9e` | `nvm_eeprom_task` | on demand Q3 from `0e96fe`, `0e97ba`, `0e8e9e` (self) | `0e60e6, 0e6110, 0e619e, 0e61ba, 0dee80` |
| `0x03` | `0e3f42` | `can2_ccp_dto_task` | on demand Q1 (`0a381a`) / Q2 (`0a38b6`) | `0e3cb4` |
| `0x04` | `0a4b4a` | CCP DAQ/cmd helper | on demand Q1 from `0a49ba` (task `0x05`) | `0a4a26` |
| `0x05` | `0a49ba` | CCP RX/TX event task | event bit 4 (`0de2a6`) → Q1 | — |
| `0x06` | `0e320c` | `can2_event_task` | event bit 8 (`0de2d6`, CAN2 ISR) → Q1 | `0e38e2` |
| `0x07` | `0a4acc` | CCP crank-sync DAQ | event bits 14/15/7 (`0ddf38`, `0de108`, `0de204`) → Q1 | `0a4a26` |
| `0x08` | `0d2714` | segment group A (RPM/MAF/load) | **segment** (event bit 14 `0ddf38`) → Q1 | `09a416, 0acd88, 0b69bc, 0c8fb6, 0cd060, 0ddde6, 0e6a5a` |
| `0x09` | `0d273e` | segment group B (fuel/air) | **segment** (event bit 14 `0ddf38`) → Q1 | `0b7bfc, 0b7d40, 0c7c3e, 0cb64e, 0d3a4a` |
| `0x0A` | `0d275c` | segment group C (ign/knock) | **segment** (event bit 14 `0ddf38`) → Q1 | `09d18e, 0aff9a, 0b28a4, 0b2d82, 0b412e, 0d8f0c` |
| `0x0B` | `0d2776` | segment group D (misc/inj) | **segment** (event bit 14 `0ddf38`) → Q1 | `09feee, 0adb8a, 0d3ca2, 0d4bd0` |
| `0x0C` | `0c12e2` | knock / PWM event task | event bit 11 (`0de0d8`, `0ef540`) → Q1 | `0987fa, 0c1556, 0c261c` |
| `0x0D` | `0d27d6` | 10 ms HW I/O + WDM group | **10 ms** Q1 (`0993ac`) | `09a416, 0e5f02, 0e68ea, 0e6ffc` |
| `0x0E` | `0d27fa` | 10 ms torque/sensors group 1 | **10 ms** Q1 (`0993ac`) | `0a03b4, 0c7d9a, 0c922a, 0c97f2, 0d0008, 0d3c3a` |
| `0x0F` | `0d2822` | 10 ms L2 monitor / pedal group | **10 ms** Q1 (`0993ac`) | `094998, 0a000c, 0cd2e0, 0cf46e, 0cf564, 0cff70` |
| `0x10` | `0d2840` | 10 ms group 3 | **10 ms** Q1 (`0993ac`) | `0c8960, 0cccea` |
| `0x11` | `0d284a` | 10 ms group 4 (VSS/fuel/etc.) | **10 ms** Q1 (`0993ac`) | `0b7212, 0b7b54, 0d870e, 0d8f4e, 0dbfc6` |
| `0x12` | `0d2860` | 10 ms group 5 (torque/idle) | **10 ms** Q1 (`0993ac`) | `09c884, 09cb32, 09ff96, 0d22ca, 0d7846, 0d8cd2` |
| `0x13` | `0d2882` | 10 ms group 6 (ign coil diag) | **10 ms** Q1 (`0993ac`) | `0aff9a, 0b2d08, 0b30dc, 0e63e0` |
| `0x14` | `0d2894` | 10 ms group 7 (torque/air) | **10 ms** Q1 (`0993ac`) | `0d7168, 0d8b4e, 0d93b4, 0da20e, 0da9be` |
| `0x15` | `0d28aa` | 10 ms group 8 (coord/outputs) | **10 ms** Q1 (`0993ac`) | `09c6c4, 09c7b2, 0b412e, 0b7bf2, 0b7d40, 0d03d4` |
| `0x16` | `0d28dc` | 10 ms CAN1 RX timeout group | **10 ms** Q1 (`0993ac`, 1st task) | `0e41c0` (`can_rx_timeout_tick`) |
| `0x17` | `0d28e2` | 10 ms CAN1 TX/app group | **10 ms** Q1 (`0993ac`, 2nd task) | `0a1086, 0a6ac8` |
| `0x18` | `0d1318` | ECU power-down / after-run | on demand Q1 from `0d12e6` (100 ms timer 1) | `099064, 09a3cc, 0d1460, 0e775c, 0e832e, 0e88e4` |
| `0x19` | `0d278c` | misfire 30 °CA sub-seg group | event bit 15 (`0de108`) → Q1 | `0c9d98, 0cbd00, 0cd5d0, 0d4692` |
| `0x1A` | `0cc482` | timer-driven Q1 task | on demand Q1 from `0cc44a` (10 ms timer 20) | — |
| `0x1B` | `0d279E` | per-rev / phase group | event bit 7 (`0de204`) → Q1 | `09b98a, 0c9e4e, 0cb9ce, 0cbb90, 0cc046` |
| `0x1C` | `0cbca2` | per-rev / cam group | event bit 7 (`0de204`) → Q1 | `0b140a` |
| `0x1D` | `0d27b4` | **5 ms ETC throttle & safety** | **5 ms** Q1 (`099376`) | `09b0a0` (ETC PID), `09b89e/d4/f4, 0c48e6, 0ccbb6, 0ccee4, 0d5212` |
| `0x1E` | `0c49ce` | 10 ms lambda bank-1 pipeline A | on demand Q1 from `0c48e6` (inside task `0x1D`) | `0b2602, 0c4e74, 0c4f3e, 0c5590, 0c573c, 0c5d5c` |
| `0x1F` | `0c4a30` | 10 ms lambda bank-1/2 pipeline B | on demand Q1 from `0c48e6` (inside task `0x1D`) | `0c31be, 0c32e2, 0c4b90, 0c546e, 0c549e, 0c577c` |
| `0x20` | `0a2a16` | KWP / OBD diagnostic dispatcher | on demand Q1 from `0a2c2a` (`0x7E0`) & `0a2c5c` (`0x7DF`) RX callbacks | `0a2b54, 0df536` |
| `0x21` | `0d8324` | timer-driven Q2 task | on demand Q2 from `0d82ec` (10 ms timer 16) | `lib_*` |
| `0x22` | `0e5dba` | `can_busoff_recover_task` | on demand Q1 from `0e5d88` (10 ms timer 24) | `0e4e46` |
| `0x23` | `0a38b6` | CCP command processor | on demand Q2 from `0a49ba` (task `0x05`) | — |
| `0x24` | `0a4afc` | 100 ms CCP DAQ | **100 ms** Q2 (`09977c`, dev/cal-RAM mode only) | `0e3f5c` |
| `0x25` | `0a4ae8` | 10 ms CCP DAQ | **10 ms** Q1 (`0993ac`, dev/cal-RAM mode only) | `0a4a26` |
| `0x26` | `0d2992` | 100 ms group 1 | **100 ms** Q2 (`09977c`) | `09ae8e, 09feda, 0a058e, 0a07d2, 0a7750, 0ac5ba` |
| `0x27` | `0d29d4` | 100 ms group 2 | **100 ms** Q2 (`09977c`) | `09c026, 09d750, 09f37e, 09f63e, 0a4d32, 0a4dec` |
| `0x28` | `0acd66` | 100 ms timer Q1 task | on demand Q1 from `0acd2e` (100 ms timer 2) | `0a7942, 0d23ae` |
| `0x29` | `09cc72` | 10 ms timer Q2 task | on demand Q2 from `09d156` (10 ms timer 2) | `09d1ee, 09d232, 09d30e, 09d364, 09d380` |
| `0x2A` | `09d19e` | 10 ms timer Q2 task | on demand Q2 from `09d1ae` (10 ms timer 1) | — |
| `0x2B` | `0e8a10` | `io_ubatt_plaus_task` | **30 ms** Q2 from `0e89d8` (10 ms timer 6, self-rearming) | `0df434` |
| `0x2C` | `0d28f4` | 10 ms Q2 group 6 (diag/test) | **10 ms** Q2 (`0993ac`) | `09e576, 09ef48, 0b3336, 0d25b8, 0d3d4e` |
| `0x2D` | `0d2912` | 10 ms Q2 group 1 (MAF avg) | **10 ms** Q2 (`0993ac`) | `0e6a5a` (`io_adc_seg_avg_calc`) |
| `0x2E` | `0d2928` | 10 ms Q2 group 2 (**L2 ROM test**) | **10 ms** Q2 (`0993ac`) | `0c144c, 0e8080` (`sys_l2_romtest_step`) |
| `0x2F` | `0d2932` | 10 ms Q2 group 3 | **10 ms** Q2 (`0993ac`) | `0ab5ce, 0bcd7e, 0ce3d8` |
| `0x30` | `0d2940` | 10 ms Q2 group 4 (OBD/diag) | **10 ms** Q2 (`0993ac`) | `09c07e, 09cb54, 09d7fa, 09d844, 09ddba, 09ee8e` |
| `0x31` | `0d2980` | 10 ms Q2 group 5 | **10 ms** Q2 (`0993ac`) | `0a949e, 0a9b52, 0aaac6, 0d8a7a` |
| `0x32` | `0d2a3e` | 100 ms Q2 group 3 | **100 ms** Q2 (`09977c`) | `09c17c, 0a926a, 0a97ea, 0a9b40, 0aa3ba, 0aad98` |
| `0x33` | `0d2a58` | 1 s Q2 group 2 | **1 s** Q2 (`0998b0`) | `09c2ce, 09ed64, 0a037a, 0ab932, 0ac1be, 0c6918` |
| `0x34` | `0a1098` | CAN1 TX scheduler/queue task | on demand Q2 (self-requeueing `0a1098`) | `0df536, 0e4200` |
| `0x35` | `0ac528` | 1 s timer Q2 task | on demand Q2 from `0ac4b2` (1 s timer 1) | `0ae4fc` |
| `0x36` | `0ad136` | 10 ms timer Q1 task | on demand Q1 from `0ad0fe` (10 ms timer 22) | — |
| `0x37` | `0bd1ea` | Ti-VCT cam coordinator | event bit 10 (`0de038`, intake cam ISR) → Q2 | `0b83da, 0b868c, 0b86b6, 0bb5ae, 0bb85e, 0bbe6a` |
| `0x38` | `0bd2e0` | intake VVT controller task | event bit 10 (`0de038`) & `0bd1ea` → Q2 | `0b8e5e, 0b937a, 0b94c4, 0b98e2, 0ba1f6, 0bb5f0` |
| `0x39` | `0bd33e` | exhaust VVT controller task | event bit 9 (`0de0a2`, exhaust cam ISR) & `0bd1ea` → Q2 | `0b8e5e, 0b937a, 0b94c4, 0b98e2, 0ba1f6, 0bb5f0` |
| `0x3A` | `0bd144` | 10 ms VVT task | **10 ms** Q2 (`0993ac`) | `0bc636, 0bcb84` |
| `0x3B` | `0bd186` | 100 ms VVT task | **100 ms** Q2 (`09977c`) | `0bb2fa, 0bb51c, 0bb7b4, 0bbf72, 0bc928` |
| `0x3C` | `0a0af2` | on-demand Q2 task | on demand Q2 from `0a0936`, `0a0c50` (10 ms timer 21) | `09ff2c, 0ae28c` |
| `0x3D` | `0b3730` | 1 s Q2 group 1 | **1 s** Q2 (`0998b0`) | `lib_*` |
| `0x3E` | `0ad1aa` | 10 ms timer Q2 task | on demand Q2 from `0ad15e` (10 ms timer 23) | `lib_*` |
| `0x3F` | `09c674` | 100 ms timer Q2 task | on demand Q2 from `09c5fe`, `09c638` (100 ms timer 18) | `09808a` |
| `0x40` | `0bf366` | OBD-II ISO-TP (`0x7E8`) task | on demand Q2 from `0bf4de` (10 ms timer 25) | `0bf9be, 0bf9c4, 0e4200` |
| `0x41` | `0c6788` | 100 ms timer Q2 task | on demand Q2 from `0c67f4` (100 ms timer 8) | — |
| `0x42` | `0d2aac` | 1 s Q3 group 1 (coil cal reload) | **1 s** Q3 (`0998b0`) | `09ae2c, 09b902, 09c0f8, 09f44a, 0e6526` |
| `0x43` | `0d2af2` | 1 s Q3 group 2 | **1 s** Q3 (`0998b0`) | `09d7d0, 0b039e, 0b1354, 0b396a, 0b649c, 0ce662` |
| `0x44` | `0ac876` | crank sync / fault task | on demand Q1 (`0ac70e/68/9e/d4/80a`) & Q3 (`0ac83e`), also direct from event 3 | `0ac9f6` |
| `0x45` | `0a840e` | 1 s timer Q2 task | on demand Q2 from `0a7a8e`, `0a83d4` (1 s timer 6) | `09853e` |
| `0x46` | `0ab73c` | VSS / driver event task | event bit 1 (`0de17a`, `0ef092`) → Q2; also Q3 from `0ab704` (10 ms timer 3) | `0df536` |
| `0x47` | `0c78a0` | 100 ms timer Q3 task | on demand Q3 from `0c79ae` (100 ms timer 6) | `098332` |
| `0x48` | `0cc5ba` | WDM / L2 monitor reaction task | on demand Q1 from `sys_wdm_task` (`0e6ffc`) | `0cc60e, 0cc75e, 0cc92a, 0cca52, 0ccab0, 0ccaf0` |
| `0x49` | `0ab30c` | **1 ms tick Q2 task** (injected ADC) | **1 ms** event bit 12 (`0de1b4`, from `sys_tick_isr` `0ee992`) → Q2 | `0ab478, 0ae28c, 0e318c` (`io_adc_inject_req`) |
| `0x4A` | `0e5648` | `can_isotp_send_cf` | on demand Q3 from `0e5616` (5 ms timer 2, STmin) | `0e4e46` |
| `0x4B` | `0e5726` | `can_isotp_timeout_task` | on demand Q3 from `0e56f4` (10 ms timer 9, N_Bs/N_Cr) | `0e572c` |
| `0x4C` | `0a2790` | KWP diag 1 s timer task | on demand Q3 from `0a275e` (1 s timer 3) | `0ad4be` |
| `0x4D` | `0a2866` | KWP diag 10 ms timer task | on demand Q3 from `0a2834` (10 ms timer 11) | `0a2b54, 0ad4be` |
| `0x4E` | `09d99a` | 10 ms timer Q3 task | on demand Q3 from `09d896`, `09dbc4` (10 ms timer 12) | `lib_*` |
| `0x4F` | `09e68e` | 10 ms timer Q3 task | on demand Q3 from `09e606/4a`, `09e7c2` (10 ms timer 13) | `09e7fa, lib_*` |
| `0x50` | `0c6b68` | 10 ms timer Q3 task | on demand Q3 from `0c6b6e` (10 ms timer 7) | `0c6bb2` |
| `0x51` | `0d2a86` | 100 ms Q3 group | **100 ms** Q3 (`09977c`) | `09c1dc, 09dc44, 09e238, 09e97c, 0a78ae, 0adc24` |
| `0x52` | `0bd132` | 1 s VVT Q3 task | **1 s** Q3 (`0998b0`) | `0b8d96, 0bb1c0, 0bbfa0, 0d4d44` |
| `0x53` | `099a66` | empty stub (`RETS`) | never queued (unused) | — |

### 2.2 Event Table (`0x90736–0x90775`, 16 Event Bits)

ISRs raise events atomically with `BOR 0xFD04.n, 0xFD00.n; BMOV 0xFD00.n, 0xFD02.n` (overrun latched in `0xFD04`, event only raised if enabled in `0xFD02`):

| Bit | Idx | Entry | Action | Raised by | Enabled by |
|---|---|---|---|---|---|
| 15 | 0 | `0de108` | queues Q1 `0x19, 0x07` | crank ISR `0x0EA490` (30 °CA misfire sub-seg) | crank ISR `0x0EA08C` |
| 14 | 1 | `0ddf38` | queues Q1 `0x08, 0x09, 0x0A, 0x0B, 0x07` | crank ISR `0x0EA3B2` (**180 °CA segment**) | crank ISR `0x0EA08A/0EA78A` |
| 13 | 2 | `099374` | `RETS` (unused) | — | — |
| 12 | 3 | `0de1b4` | queues Q2 `0x49` (`0ab30c`) | `sys_tick_isr` `0ee992` (`0x0EECD0`, **every 1 ms**) | `sys_main` `0e998c` |
| 11 | 4 | `0de0d8` | queues Q1 `0x0C` (`0c12e2`) | knock/PWM ISR `0ef540` (`0x0EF7B4`) | crank ISR `0x0EA08E/0EA78C` |
| 10 | 5 | `0de038` | calls `0bca1c, 0bca66`; queues Q2 `0x37, 0x38` | intake cam ISR `0x0EA576` | cam ISR `0x0EA570` |
| 9 | 6 | `0de0a2` | calls `0bcb06`; queues Q2 `0x39` | exhaust cam ISR `0x0EA580` | cam ISR `0x0EA57A` |
| 8 | 7 | `0de2d6` | queues Q1 `0x06` (`can2_event_task`) | `can2_isr` `0ea91c` (`0x0EAA14`), `can2_hw_request` `0e3a84` | `sys_main` `0e999e` |
| 7 | 8 | `0de204` | queues Q1 `0x1B, 0x1C, 0x07` | crank ISR `0x0EA526` (per-rev phase) | crank ISR `0x0EA090` |
| 6 | 9 | `0de1fa` | calls `09ff36, 0a0d48` | crank ISR `0x0EA754` (gap/sync) | crank ISR `0x0EA74E` |
| 5 | 10 | `0de1ec` | calls `0ab12c` | crank/cam ISR `0x0EA13A, 0x0EA742, 0x0EAE78` | crank/cam ISR `0x0EA134/0EA73C/0EAE72` |
| 4 | 11 | `0de2a6` | queues Q1 `0x05` (`0a49ba`, CCP) | `can2_ccp_rx_cb` `0x0E3F30`, `can2_ccp_tx_cb` `0x0E3F3C` | `sys_main` `0e9996` (dev mode) |
| 3 | 12 | `0ddf2e` | calls `0d3cd2, 0ac876` | crank ISR `0x0EA098, 0x0EA794` (1st tooth/stall) | crank ISR `0x0EA092/0EA78E` |
| 2 | 13 | `0de032` | calls `0e41b6` (`can_event_task`) | `can_isr` `0eb01e` (`0x0EB104`), `can_drv_process` `0e55a8` | `can_api_request` `0e4282` |
| 1 | 14 | `0de17a` | queues Q2 `0x46` (`0ab73c`) | `0ef092` (`0x0EF0CE`, VSS/drv ISR) | `0ab7b4` |
| 0 | 15 | `0de1f2` | calls `0ce566` | (unused / software-set only) | — |

### 2.3 Soft-Timer Tables (`0x90776–0x9085C`)

One-shot `u16` down-counters decremented once per group period in `09a6d2`; reaching 0 invokes the far callback:

- **5 ms group (count = 4 at `0x90786`, table `0x90776–0x90785`, RAM `0xF7CA–0xF7D1`):**
  - `[0]` `0xF7CA` → `0999a2` (`RETS`, unused)
  - `[1]` `0xF7CC` → `0e96fe` (`nvm_eeprom_5ms_cb` → Q3 `0x00` or `0x02`, reload 60 = 300 ms)
  - `[2]` `0xF7CE` → `0e5616` (`can_isotp_stmin_cb` → Q3 `0x4A` `can_isotp_send_cf`)
  - `[3]` `0xF7D0` → `0a21b0`
- **10 ms group (count = 26 at `0x907F0`, table `0x90788–0x907EF`, RAM `0xF7D2–0xF805`):**
  - `[0]` `0xF7D2` → `0ac80a` (Q1 `0x44`), `[1]` `0xF7D4` → `09d1ae` (Q2 `0x2A`), `[2]` `0xF7D6` → `09d156` (Q2 `0x29`), `[3]` `0xF7D8` → `0ab704` (Q3 `0x46`), `[4]` `0xF7DA` → `0c154a`, `[5]` `0xF7DC` → `0ad0fa`, `[6]` `0xF7DE` → `0e89d8` (`io_ubatt_timer_cb` → Q2 `0x2B`, 30 ms), `[7]` `0xF7E0` → `0c6b6e` (Q3 `0x50`), `[8]` `0xF7E2` → `0cb4e6`, `[9]` `0xF7E4` → `0e56f4` (`can_isotp_timeout_cb` → Q3 `0x4B`), `[10]` `0xF7E6` → `0a214e`, `[11]` `0xF7E8` → `0a2834` (Q3 `0x4D`), `[12]` `0xF7EA` → `09dbc4` (Q3 `0x4E`), `[13]` `0xF7EC` → `09e7c2` (Q3 `0x4F`), `[14]` `0xF7EE` → `0b8e18`, `[15]` `0xF7F0` → `0b8e1e`, `[16]` `0xF7F2` → `0d82ec` (Q2 `0x21`), `[17]` `0xF7F4` → `0b68ac`, `[18]` `0xF7F6` → `0b68f0`, `[19]` `0xF7F8` → `0a84e8`, `[20]` `0xF7FA` → `0cc44a` (Q1 `0x1A`), `[21]` `0xF7FC` → `0a0c50` (Q2 `0x3C`), `[22]` `0xF7FE` → `0ad0fe` (Q1 `0x36`), `[23]` `0xF800` → `0ad15e` (Q2 `0x3E`), `[24]` `0xF802` → `0e5d88` (`can_busoff_timer_cb` → Q1 `0x22`), `[25]` `0xF804` → `0bf4de` (Q2 `0x40`, OBD-II ISO-TP).
- **100 ms group (count = 19 at `0x9083E`, table `0x907F2–0x9083D`, RAM `0xF806–0xF82B`):**
  - `[0]` `0xF806` → `0ac83e` (Q3 `0x44`), `[1]` `0xF808` → `0d12e6` (Q1 `0x18`, power-down), `[2]` `0xF80A` → `0acd2e` (Q1 `0x28`), `[3]` `0xF80C` → `0d7834`, `[4]` `0xF80E` → `09d744`, `[5]` `0xF810` → `0c7afa`, `[6]` `0xF812` → `0c79ae` (Q3 `0x47`), `[7]` `0xF814` → `0c7b18`, `[8]` `0xF816` → `0c67f4` (Q2 `0x41`), `[9]` `0xF818` → `0a2c94`, `[10]` `0xF81A` → `0a9438`, `[11]` `0xF81C` → `0a9434`, `[12]` `0xF81E` → `0aa3b0`, `[13]` `0xF820` → `0aa3aa`, `[14]` `0xF822` → `0b85e0`, `[15]` `0xF824` → `0ba0f8`, `[16]` `0xF826` → `09ef44`, `[17]` `0xF828` → `09f212`, `[18]` `0xF82A` → `09c638` (Q2 `0x3F`).
- **1 s group (count = 7 at `0x9085C`, table `0x90840–0x9085B`, RAM `0xF82C–0xF839`):**
  - `[0]` `0xF82C` → `0e9770` (`nvm_eeprom_1s_cb` → Q3 `0x01`, reload 60 = 60 s), `[1]` `0xF82E` → `0ac4b2` (Q2 `0x35`), `[2]` `0xF830` → `0a21ba`, `[3]` `0xF832` → `0a275e` (Q3 `0x4C`), `[4]` `0xF834` → `0a9430`, `[5]` `0xF836` → `0aa3b6`, `[6]` `0xF838` → `0a83d4` (Q2 `0x45`).

---

## 3. Ford HS-CAN1 (`0xEF00`), CCP CAN2 (`0xEE00`) & ISO 15765-2 / KWP Core

### 3.1 CAN1 Message Table (`0x90388`, 26 Standard 11-bit Ford Focus Mk2 IDs)

CAN1 runs at **500 kbit/s** (`C1BTR = 0x1841`, `XP0IC = 0x47`). Message Object 1 (`0xEF10`, MCR `0x55A5`) is shared across all 12 periodic/event vehicle TX messages via a 12-slot software TX queue (`txq = 0x00..0x0B`); MO2–MO15 are dedicated hardware objects:

| Idx | ID (`0x90388+4i`) | MO Reg | Dir | API Idx | Flags | Period / Timeout | DLC | Callback | Ford Focus Mk2 Function |
|---|---|---|---|---|---|---|---|---|---|
| 0 | `0x200` | `0xEF10` (MO1) | TX | 13 | `0x02` | **10 ms** (`per=1`) | 8 | — | PCM torque / pedal / throttle |
| 1 | `0x201` | `0xEF10` (MO1) | TX | 14 | `0x02` | **10 ms** (`per=1`) | 8 | — | PCM RPM / vehicle speed / pedal |
| 2 | `0x205` | `0xEF10` (MO1) | TX | 15 | `0x02` | **10 ms** (`per=1`) | 8 | — | PCM torque / engine status |
| 3 | `0x231` | `0xEF10` (MO1) | TX | 16 | `0x02` | **10 ms** (`per=1`) | 7 | — | PCM gear / clutch / shift |
| 4 | `0x280` | `0xEF10` (MO1) | TX | 17 | `0x02` | **50 ms** (`per=5`) | 8 | — | PCM cruise / A/C / status |
| 5 | `0x420` | `0xEF10` (MO1) | TX | 18 | `0x02` | **100 ms** (`per=10`) | 8 | — | PCM ECT, fuel flow, MIL, warnings |
| 6 | `0x428` | `0xEF10` (MO1) | TX | 20 | `0x02` | **100 ms** (`per=10`) | 4 | — | PCM thermal / fan / status |
| 7 | `0x4F0` | `0xEF10` (MO1) | TX | 21 | `0x02` | **1000 ms** (`per=100`) | 6 | — | PCM slow config / status |
| 8 | `0x4F1` | `0xEF10` (MO1) | TX | 22 | `0x02` | **1000 ms** (`per=100`) | 8 | — | PCM slow status / ID |
| 9 | `0x4F3` | `0xEF10` (MO1) | TX | 23 | `0x02` | **1000 ms** (`per=100`) | 8 | — | PCM slow status / ID |
| 10 | `0x424` | `0xEF10` (MO1) | TX | 19 | `0x02` | **100 ms** (`per=10`) | 8 | — | PCM auxiliary / alternator status |
| 11 | `0x040` | `0xEF10` (MO1) | TX | 24 | `0x03` | event (`per=0`) | 8 | — | **PATS immobiliser** PCM response |
| 12 | `0x220` | `0xEF20` (MO2) | RX | 7 | `0x00` | timeout `3` (30 ms) | — | `0a65ec` | ABS/ESP torque intervention |
| 13 | `0x222` | `0xEF30` (MO3) | RX | 8 | `0x00` | `1` | — | `0a66e2` | ABS/ESP status |
| 14 | `0x3E9` | `0xEF40` (MO4) | RX | 9 | `0x00` | `1` | — | `0a6794` | Chassis / steering / EPS |
| 15 | `0x046` | `0xEF50` (MO5) | RX | 12 | `0x01` | `1` | — | `0a696c` | **PATS immobiliser** IC challenge |
| 16 | `0x190` | `0xEF60` (MO6) | RX | 0 | `0x00` | timeout `5` (50 ms) | — | `0a5e6e` | ABS/brake / gearbox |
| 17 | `0x275` | `0xEF70` (MO7) | RX | 3 | `0x00` | `1` | — | `0a6044` | Body / GEM / A/C |
| 18 | `0x430` | `0xEF80` (MO8) | RX | 2 | `0x00` | `1` | — | `0a600a` | Instrument cluster (IC) fuel/odo |
| 19 | `0x433` | `0xEF90` (MO9) | RX | 1 | `0x00` | `1` | — | `0a5f22` | IC ambient / status |
| 20 | `0x211` | `0xEFA0` (MO10) | RX | 5 | `0x00` | `1` | — | `0a637e` | Gearbox / chassis |
| 21 | `0x212` | `0xEFB0` (MO11) | RX | 6 | `0x00` | `1` | — | `0a64e4` | Gearbox / chassis |
| 22 | `0x4B0` | `0xEFC0` (MO12) | RX | 4 | `0x00` | timeout `5` (50 ms) | — | `0a6286` | ABS 4-wheel speeds |
| 23 | `0x7E8` | `0xEFD0` (MO13) | TX | 25 | `0x07` | event | 8 | `0a2c14` (TX cb) | **OBD-II / KWP ISO-TP response** |
| 24 | `0x7E0` | `0xEFE0` (MO14) | RX | 10 | `0x05` | `1` | — | `0a2c2a` (→ Q1 `0x20`) | **OBD-II / KWP physical request** |
| 25 | `0x7DF` | `0xEFF0` (MO15) | RX | 11 | `0x05` | `1` | — | `0a2c5c` (→ Q1 `0x20`) | **OBD-II functional broadcast** |

- **RX timeout supervision (`can_rx_timeout_tick` `0e41c0`, 10 ms via task `0x16`):** decrements 3 counters `0xF59C..0xF59E` reloaded from `0x906D2` → `0x903F0..0x903F2` (`5, 5, 3` = 50 ms for `0x190`, 50 ms for `0x4B0`, 30 ms for `0x220`).
- **ISO 15765-2 / KWP Transport Core (`can_isotp` `0e463a`, `0e55bc..0e572c`):**
  - Direct structural twin of Simtec 75 `098546`, using RAM state `v_isotp_state` (`0xC102`), 136-byte buffer at `0xC170` (`0xC0FA = 0x88`), and `can_isotp_send_fc` (`0e55bc`) sending **`30 03 02 00 00 00 00 00`** (**BS = 3**, **STmin = 2 ms**, pad `0x00`; vs Simtec 75's `30 00 02 55 ...`, BS = 0, pad `0x55`).
  - Both `0x7E0` (`0a2c2a`) and `0x7DF` (`0a2c5c`) RX completion callbacks push task **`0x20`** (`0a2a16`, KWP/OBD service dispatcher) into Q1.
  - **Note on `0xE7B22`:** Early `sim29/dumps/README.md` noted `0xE7B22` as `diag_response_build` from an automated raw-byte overlap script; actual disassembly proves `0x0E79A0–0x0E7DC8` are **`sys_wdm_answer_0..3`** (exact 1.0000 matches to Simtec 75 `09a3fe..09a82a`), while the ISO-TP transport core lives at **`0x0E463A–0x0E576A`**.

### 3.2 CAN2 Controller (`0xEE00`, CCP Calibration/Development Bus)

CAN2 (`0e31fe–0e413e`) is a 1:1 twin of Simtec 75's `09b75c–09c548` stack, initialized and enabled only when warm-RAM dev signature `0xC051 == 0xA5` (`0xFD96.9 = 1`). Runs at **500 kbit/s** (`C2BTR = 0x3601`, `XP1IC = 0x4C`) with **5 CCP message objects** at `0x902EA`:
- `MO1` (`0xEE10`, RX): `0x7E8` (CCP CRO command → gap callback `0e3ece` raises event bit 4)
- `MO2` (`0xEE20`, TX): `0x7EA` (CCP DTO response, built by `0e413e`, sent by task `0x03` `0e3f42`)
- `MO3..MO5` (`0xEE30..0xEE50`, TX): `0x7EB, 0x7EC, 0x7ED` (CCP DAQ lists 0–2 → gap callback `0e3f36` raises event bit 4; 3 buffer pools at `0xE594` [16], `0xE654` [8], `0xE6B4` [1]).

---

## 4. Startup, Boot Pointer Table (`0x90200`), Watchdog/Reset Counters, L2 ROM Test & `0xE6FDC` Diff

### 4.1 Boot-Entry & Metadata Pointer Table (`0x90200–0x9024B`)

| Addr | Far Pointer | Target & Role |
|---|---|---|
| `0x90200` | `0x0E9882` | **`sys_main`** — application C entry point invoked by primary bootloader |
| `0x90204` | `0x09FFFE` | empty stub (`RETS`) |
| `0x90208` | `0x0E830A` | `nvm_lock_inc` — increment power-down/NVM lock refcount `0xE3BE` |
| `0x9020C` | `0x0E831E` | `nvm_lock_dec` — decrement power-down/NVM lock refcount `0xE3BE` |
| `0x90210` | `0x0E9A18` | **`sys_hw_shutdown`** — safe peripheral/relay shutdown before flash erase/program |
| `0x90214` | `0x0E775C` | **`sys_wdm_flash_entry`** — sets WDM state `0xE3E5=0x3B` & `0xC0BA` handshake for reprogramming |
| `0x90218..0x90220` | `0x09FFFE` ×3 | empty stubs (`RETS`) |
| `0x90224` | `0x090160` | pointer to SW version tail (`"J0"`) |
| `0x90228` | `0x09013C` | pointer to program ID string (`"111F1981J000"`) |
| `0x9022C` | `0x090C9E` | pointer to **512-byte CRC-16/ARC table** (`0x90C9E–0x90E9D`) |
| `0x90240` | `0x0FF7F0` | pointer to **calibration CRC record** (`CRC16=0x4A78`, 1 range `0x0F00F6..0x0FF7EF`) |
| `0x90244` | `0x0F0040` | pointer to calibration version string (`"J010133312AA  "`) |
| `0x90248` | `0x0F0010` | pointer to calibration ID string (`"111F1981J0000000"`) |

### 4.2 `sys_main` (`0e9882`) Boot Sequence

1. Sets `0xFD96.10`; checks complement pair `0xC051/0xC052` via `09acd8`: `0xA5` sets dev/cal-RAM flag `0xFD96.9` (`0xF4F7=3`, initializes CCP/CAN2 `0e31fe`), `0x69` is normal production, anything else flags `0xC0B6/0xC0B8 |= 4`.
2. Pre-interrupt HW init: `sys_timer_init` (`0e87b2`) → `io_kl15_init` (`0e88c4`) → `sys_tick_init` (`0e8794`) → `io_adc_init` (`0e302a`) → `io_adc_lin_tab_init` (`0e6a48`) → `io_spi_init` (`0e8764`) → `io_dig_inputs_sample` (`0e68ea`) → `can_api_init` (`0e41a8`).
3. **Enables global interrupts (`PSW.IEN = 1`)**; sets `0xF564=0x0C, 0xF565=0x30`; safe ports `io_port_init` (`0e69c4`) → `io_kl15_wait_boot` (`0e699e`, ≤150 ms) → `io_adc_mux_prime` (`0e3084`) → `io_p2_10_output_sync` (`0e8782`) → **`crk_boot_running_detect` (`0e8692`)** (listens for 4 crank teeth on `CC15` to detect a warm reset while the engine is spinning → `0xFD0A.7`) → `0ddf18` → increments `v_run_reset_cnt` (`0xE778`) if running else 32-bit `v_boot_cnt_32` (`0xC380:0xC382`).
4. Calls `09a2ae` (reset reason check) → `sys_wdm_init` (`0e787e`, which calls `sys_l2_romtest_init` `0e7f64`) → `inj_hw_off` (`0e6634`) → `inj_hw_init` (`0e6586`) → `ign_coil_fault_decay(0x80)` (`0e6340`) → `ign_hw_off` (`0e621e`) → `ign_hw_init` (`0e61d6`) → `ign_coil_adc_peak_reset` (`0e638a`) → `knk_window_hw_init` (`0e6896`) → `crk_capture_init` (`0e5dcc`) → `io_cc17_vss_init` (`0e8a9c`) → `io_pwm_init` (`0e839c`) → `io_odrv_diag_init` (`0e5ff0`) → `io_safety_pin_boot_init` (`0e6fb0`) → `io_cc3_alt_mon_init` (`0e319c`) → `io_cc28_app1_init` (`0e82aa`) → `io_cc14_capture_init` (`0e31e0`) → enables event bit 12 (`0xFD02.12`) → `ign_coil_diag_init` (`0e639c`) → if dev mode (`0xFD96.9`), enables event bits 4 & 8 and starts CAN2 NM `0e3b28(0)`.
5. Initializes scheduler dividers `09a6ba` → sets `0xFD96.11` → arms 30 ms Ubatt plaus timer `0e89d0` → waits for the first 5 ms tick (`0xFD96.4`) → enters **`sys_scheduler` (`09a92c`)** (never returns).

### 4.3 Watchdog Monitor, Reset Counters (`0e7934/4c/74`) & Level-2 ROM Test (`0e7f64/0e8080`)

- **Complement-protected warm-RAM reset counters (`0xE7D6..0xE7DB`, exact S75 `099b1c/34/5c`):**
  - `0xE7D6` / `0xE7D8` (`v_wdm_last_fault` + complement): last WDM/L2 fault code (e.g. `8` = L2 ROM test mismatch).
  - `0xE7D7` / `0xE7DB` (`v_wdm_srst_cnt` + complement): software-reset count incremented by `sys_wdm_fault_reset` (`0e7796`). While `< 8`, triggers `SRST`; at `8`, stops resetting and latches permanent safety cutoff `0xFD9A.3` + `v_wdm_state = 0x3B`.
  - `0xE7D9` / `0xE7DA` (`v_wdm_spi_err` + complement): WDM SPI error flags.
  - Checked at boot by `sys_wdm_spi_err_check` (`0e7934`) and `sys_rstcnt_a_check` (`0e794c`); cleared together by `sys_rstcnt_clear_all` (`0e7974`) via `sys_warm_reset_init` (`0e99e8`) if either pair is corrupt.
- **Level-2 ROM checksum test (`0e7f64` init, `0e8080` step via 10 ms task `0x2E` every 40 ms):**
  - Sums 16-bit words (`0e827e`) across **3 program regions** (`0x90290`: `093F66–093FF4`, `094000–097388`, `09738A–09911C` [math lib `01_lib`]) seeded with `0xA5A5A5A5` (`0x90284`) against expected 32-bit word sum at **`0x90280`** (`0xBA8CFC13`), AND **2 calibration regions** (`0x902A8`: `0F3F00–0F3F62`, `0FF542–0FF7DE`) seeded with `0xA5A5A5A5` (`0x9028A`) against **`0xF3FFC`** (`0xA610592D` in Focus `7M51BBC`; **`0xA610470A` in Morgan `8U1LAB`**!).
  - **Factory calibration bypass byte:** `sys_l2_romtest_step` (`0e8080`) skips the calibration sum check if **`cal[0xF22A0] == 0xA5`** (`0x00` in all factory dumps). Any edit inside `0x0F3F00–0x0F3F62` or `0x0FF542–0x0FF7DE` without updating `0xF3FFC` triggers `sys_wdm_fault_reset(8)` → 7 software resets → permanent limp cutoff!

### 4.4 The `0x0E6FDC` Diff in `7M51BGA` (MY2008.25 Focus Mk2.5)

Of the 18 program bytes differing between `7M51BBC` (`MASK F19J00`) and `7M51BGA` (`MASK F19K00`), 14 are the CRC/build-ID header (`0x90010–0x90160`) and **only 4 bytes are executable code** — a matched pair doubling the **ETC electronic throttle motor H-bridge PWM0 frequency from 500 Hz to 1000 Hz**:

| CPU Addr | Function | `7M51BBC` / `8U1LAB` (`F19J00`) | `7M51BGA` (`F19K00`, MY2008.25) | Meaning (at `fcpu = 24 MHz`, `PS0 = 0`) |
|---|---|---|---|---|
| `0x0E6FDC` | `io_thr_pwm_init` (`0e6fc2`) | `PP0 = 0xBB7F` (47,999) | **`PP0 = 0x5DBF` (23,999)** | PWM0 period `48,000 → 24,000` ticks: **500 Hz → 1000 Hz** on `P7.0` |
| `0x09B864` | ETC PID (`09b0a0`) | `R2 = 0xBB80` (48,000) | **`R2 = 0x5DC0` (24,000)** | Duty scaling `(|PID| << 1) * PP_ticks >> 16` halved to keep identical % duty |

---

## 5. Program-Page-0 Data Region (`0x90000–0x93FFF`)

| Span | Symbol / Contents |
|---|---|
| `0x90010–0x90052` | `prog_crc_record`: CRC-16/ARC `0xC867`, 7 ranges (`090200–090257`, `090290–09FFFF`, `0A0000–0AFFFF`, `0B0000–0BFFFF`, `0C0000–0CFFFF`, `0D0000–0DF799`, `0E3026–0EFFFF`) |
| `0x90120–0x90161` | `prog_id_strings`: `F19J0000F19J0010133310AA  111F1981J000` ×3 + `J0` |
| `0x90200–0x9024B` | `prog_boot_entry_table`: bootloader entry & metadata far pointers (§4.1) |
| `0x90280–0x9028F` | `prog_l2_checksum_hdr`: expected L2 prog sum `0xBA8CFC13` + seeds `0xA5A5A5A5` |
| `0x90290–0x902B7` | `prog_l2_romtest_regions`: 5 far-pointer region pairs (3 prog + 2 cal) |
| `0x902C0–0x902C9` | `prog_adc_mux_seq`: `00 01 02 03 04 05 06 07 80` |
| `0x902CA–0x902E9` | `prog_can2_bitclr_masks`: 16 × `u16` bit-clear masks |
| `0x902EA–0x90387` | CAN2 CCP tables: `prog_can2_objs` (`0x902EA`, 5 × 10 B), `prog_can2_api_table` (`0x9031C`, 5 × 12 B), `prog_can2_daq_pools` (`0x90364`) |
| `0x90388–0x90727` | CAN1 Ford HS-CAN tables: `prog_can1_id_table` (`0x90388`, 26 × `u32`), `prog_can1_rx_timeouts` (`0x903F0`), `prog_can1_mo_descs` (`0x903F6`, 26 × 8 B), `prog_can1_api_table` (`0x904C6`, 26 × 18 B), `prog_can1_mo_ptrs` (`0x90698`), `prog_can1_rx_flag_map` (`0x906B8`), `prog_can1_bitclr_masks` (`0x906F6`), default MO data (`0x9071A`) |
| `0x90736–0x90775` | `prog_sched_event_table`: 16 event handler far pointers (§2.2) |
| `0x90776–0x9085D` | Soft-timer tables + counts: 5 ms ×4 (`0x90776`, cnt `0x90786`), 10 ms ×26 (`0x90788`, cnt `0x907F0`), 100 ms ×19 (`0x907F2`, cnt `0x9083E`), 1 s ×7 (`0x90840`, cnt `0x9085C`) (§2.3) |
| `0x9085E–0x909AD` | `prog_sched_task_table`: 84 cooperative task far pointers `0x00–0x53` (§2.1) |
| `0x909AE–0x909D9` | `prog_nvm_blocks`: 2 × 12 B Microwire 93C86 EEPROM block descriptors (`0xD7D0` 20 B cb `0e6560`, `0xD52E` 2 B cb `0e5aa6`) + null terminator + completion cb slots |
| `0x909DA–0x909F3` | Near jump tables: `prog_nvm_sm_jmptab` (`0x909DA`, 7 states) + crank ISR states (`0x909E8`) |
| `0x909F4–0x90A13` | `prog_sched_evt_bitclr`: 16 × `u16` event bit-clear masks |
| `0x90A14–0x90C9D` | ISR jump/dispatch tables (crank/cam/ign/inj/SPI/VVT — documented in `13_isr`) |
| `0x90C9E–0x90E9D` | `prog_crc16_arc_table`: 512-byte reflected CRC-16/ARC lookup table |
| `0x90F7E–0x93BCD` | Application 1D/2D map descriptors (`DPP1 = 0x24`) |
| `0x93F66–0x93FF5` | Level-2 monitor map descriptors (L2 ROM-test region 0) |

---

## 6. Per-Function Summary (`0x0E3000–0x0E9AF5`, 175 + 6 Gap Functions)

| Addr | Name | Summary | S75 Counterpart |
|---|---|---|---|
| `0e302a` | `io_adc_init` | PEC0 16-ch ADC auto-scan (`0xD4E0`), `ADCIC=0x78`, `ADEIC=0x6B`, `ADCON=0x2AF` | `094000` |
| `0e3064` | `io_adc_stop` | Disable `CC26IC`/tick, `ADCON=0` ×2, `ADCIC=0` | `094166` |
| `0e3084` | `io_adc_mux_prime` | Boot 8:1 mux prime (`P3.12/P3.4/P2.8`, 4 ms/ch → `0xF914`) | `094000` (inlined) |
| `0e3126` | `io_adc_mux_step` | 5 ms 8:1 mux step (`0x902C0`, ch6 `0xD4EC` → `0xF914`, 40 ms/ch) | `094174` |
| `0e318c` | `io_adc_inject_req` | Queue injected ADC mask `R12` in `0xF924` & kick `ADEIC.IR` | — |
| `0e319c` | `io_cc3_alt_mon_init` | Init `CC3`/`P2.3` Smart Charge `ALT_MON` capture on T1 (`CC3IC=0x58`) | — |
| `0e31e0` | `io_cc14_capture_init` | Init `CC14`/`P2.14` falling-edge capture (`CC14IC=0x10`, IE if `P7.7`) | — |
| `0e31fe` | `can2_init` | Boot CAN2 init (`0e3ae2`, `0e3a94`, `0e3b08`) | `09b75c` |
| `0e320c` | `can2_event_task` | Task `0x06`: dispatch CAN2 ISR events `0xFB3E` → `0e38e2` | `09b76a` |
| `0e3216` | `can2_il_request` | CAN2 middle layer (start/stop/reinit/status/rx-act) | `09b774` |
| `0e32ee` | `can2_drv_api` | CAN2 message layer (`0xE54A`, table `0x9031C`) | `09b834` |
| `0e3530` | `can2_hw_start` | Start CAN2 HW (`0e3542`) + ESFR `XP1IC=0x4C` | `09bba8` |
| `0e3542` | `can2_hw_init` | Init CAN2 `0xEE00`, `BTR=0x3601` (500 kbit/s), active MOs | `09bbba` |
| `0e3666` | `can2_hw_offline` | Set `C2CSR.INIT=1` | `09bcc8` |
| `0e3678` | `can2_hw_tx_direct` | Direct MO TX write (`MCR=0xFAFF` → `0xE7FF`) | — |
| `0e36a8` | `can2_hw_tx_queued` | Queued MO TX with `XP1IC` masked | — |
| `0e373a` | `can2_hw_bus_status` | Query `C2CSR` bus-off bit 15 | — |
| `0e375a` | `can2_msgobj_int_ack` | Pop highest pending CAN2 MO bit (`PRIOR` + `0x902CA`) | — |
| `0e377e` | `can2_hw_tx_ind` | CAN2 TX complete callback (`0x10` → `0e32ee`) | — |
| `0e37d4` | `can2_hw_rx_ind` | CAN2 RX complete callback (`0x0F` → `0e32ee`) | — |
| `0e3880` | `can2_err_indication` | CAN2 bus-off/wake ISR error report (`0x11` → `0e3216`) | `09beb6` |
| `0e38e2` | `can2_hw_request` | CAN2 controller driver state machine (`0xE516`, re-raises evt 8) | `09ba44` |
| `0e3a94` | `can2_obj_init` | Map 5 CCP objects `0x902EA` → `0xE51A`/`0xE518` | `09bf00` |
| `0e3ae2` | `can2_msgstate_clear` | Clear 5 CAN2 msg states `0xE3FB` & `0xE54A=0` | `09bf4e` |
| `0e3afc` | `can2_memcpy_thunk` | Thunk into `0e3b02` | `09bf64` |
| `0e3b02` | `can2_memcpy_loop` | Near byte copy `[R12] ← [R13]` (`R14` B) | `09bf6a` |
| `0e3b08` | `can2_nm_init` | CAN2 NM init (`0xE6D0/D2/D4=0`, `0e3ec8`) | `09bf70` |
| `0e3b28` | `can2_nm_cmd` | CAN2 NM start (`0`→`0x2C`) / stop (`1`→`0x2D`) | — |
| `0e3b5a` | `can2_nm_sm` | CAN2 NM state machine (`0xE6D4`: 0/0x20/0x30) | — |
| `0e3c48` | `can2_mode_sm_a` | CAN2 upper layer A (`0xE6D0`: `'o'/'n'/'p'`) | `09c06a` |
| `0e3cb4` | `can2_mode_sm_b` | CAN2 upper layer B / CCP (`0xE6D2`: `'o'/'n'/'p'`, `0x14/15/30`) | `09c0c0` |
| `0e3df0` | `can2_mode_broadcast` | Broadcast mode char `R12` to `0e3cb4` & `0e3c48` | `09c288` |
| `0e3e20` | `can2_rx_timeout_init` | Set `0xE404..0xE405 = 0xFF` | `09c2b8` |
| `0e3e38` | `can2_nm_bus_off` | CAN2 NM bus-off reinit (`0x1F`, `'p'`, state `0x30`) | `09c2ce` |
| `0e3e64` | `can2_nm_go_offline` | CAN2 NM go offline (`0x1E`, `'n'`, state `0`) | `09c2fa` |
| `0e3e90` | `can2_sat_inc_u8` | Saturating increment of byte `[R12]` up to `0xFF` | — |
| `0e3ec8` | `can2_buf_reset_entry` | Wrapper → `0e40f4` | `09c362` |
| `0e3ece` | `can2_ccp_rx_cb` | *GAP* (`0x90320`): read CCP CRO `0x7E8` & raise event 4 | — |
| `0e3f36` | `can2_ccp_tx_cb` | *GAP* (`0x90338`): raise event 4 on DAQ TX confirm | — |
| `0e3f42` | `can2_ccp_dto_task` | Task `0x03`: send CCP DTO (`0x30/0x8C` → `0e3cb4`) | — |
| `0e3f5c` | `can2_daq_queue_send` | Allocate CCP DAQ slot from pool `0x90364` & TX (`0x26`) | — |
| `0e40f4` | `can2_buf_reset` | Mark 16+8+1 CCP DAQ slots free (`byte+11=3`) when dev mode | `09c548` |
| `0e413e` | `can2_ccp_dto_build` | Pack 8-byte CCP DTO TX block `0xE6C0` (msg 1 = `0x7EA`) | — |
| `0e41a8` | `can_api_init` | CAN1 boot init: states `0xFB3C/FA9E/F9F2 = 0` | `0981a4` |
| `0e41b6` | `can_event_task` | Event 2 handler: `can_drv_process(0xF9D8)` | `0981b2` |
| `0e41c0` | `can_rx_timeout_tick` | 10 ms CAN1 RX timeout tick (3 counters `0xF59C..9E`) | `0981bc` |
| `0e4200` | `can_api_request` | CAN1 upper API front door (`0xFB3C`: 0/0x20, 26 msgs) | `0981f2` |
| `0e463a` | `can_isotp` | ISO 15765-2 transport (`0xC102`, buf `0xC170`, BS=3, pad `0x00`) | `098546` |
| `0e4e46` | `can_drv_process` | CAN1 controller driver (`0xF9F2`, MO1 mux TX + MO13, re-raises evt 2) | `098d26` |
| `0e55bc` | `can_isotp_send_fc` | Send FC `30 03 02 00..` on `0x7E8`, arm N_Cr `0xF7E4=101` | `099376` |
| `0e5616` | `can_isotp_stmin_cb` | 5 ms timer 2 cb → Q3 task `0x4A` | `0993c8` |
| `0e5648` | `can_isotp_send_cf` | Task `0x4A`: send next ISO-TP CF (`0x2n`, pad `0x00`) | `0993fa` |
| `0e56f4` | `can_isotp_timeout_cb` | 10 ms timer 9 cb → Q3 task `0x4B` | `0994a2` |
| `0e5726` | `can_isotp_timeout_task` | Task `0x4B`: call `can_isotp_reset` `0e572c` | `0994d4` |
| `0e572c` | `can_isotp_reset` | Reset ISO-TP state, timers, flags `0xFD06.1..3`, buf `0xC170` | `0994da` |
| `0e576c` | `can_msgobj_int_ack` | Pop CAN1 MO bit (`PRIOR` + `0x906F6`, `XP0IC` masked, MO1 mux cnt) | `09954e` |
| `0e57b0` | `can_hw_start` | Start CAN1 HW (`0e57c0`) + ESFR `XP0IC=0x47` | `099584` |
| `0e57c0` | `can_hw_init` | Init CAN1 `0xEF00`, `BTR=0x1841` (500 kbit/s), MO1..MO15 (`0x90698`) | `099592` |
| `0e5a04` | `can_hw_stop` | Disable `XP0IC.IE`, `C1CSR.INIT=1`, clear `0xF9DA..DE` | `09979a` |
| `0e5a20` | `can_hw_bus_status` | Query `C1CSR` bus-off bit 15 (`3` off / `1` ok) | — |
| `0e5a40` | `can_memcpy_thunk` | Thunk into `0e5a46` | — |
| `0e5a46` | `can_memcpy_loop` | Near byte copy `[R12] ← [R13]` (`R14` B) | — |
| `0e5a4c` | `can_decode_id` | Decode C167 UAR/LAR/MCFG → 11-bit/29-bit ID | `can_decode_id` |
| `0e5aa6` | `nvm_blk1_default_init` | *GAP* (`0x909BA`): init EEPROM block 1 (`0xD52E`) | — |
| `0e5ac2` | `can_nm_sm` | CAN1 bus-off / TX queue NM state machine (`0xF9CE`) | — |
| `0e5d58` | `can_rx_flag_set` | Set CAN1 RX flag bit in `0xF9CA` via `0x906B8` | — |
| `0e5d88` | `can_busoff_timer_cb` | 10 ms timer 24 cb → Q1 task `0x22` | — |
| `0e5dba` | `can_busoff_recover_task` | Task `0x22`: send `0x28` (start) → `can_drv_process` `0e4e46` | — |
| `0e5dcc` | `crk_capture_init` | Init crank/cam capture & fire `TRAP #0x60` | `0942c8` |
| `0e5ebc` | `crk_capture_stop` | Stop crank/cam capture & set standstill `0xFDD4.6..7` | `094396` |
| `0e5f02` | `io_odrv_cyclic` | 10 ms SPI smart-driver refresh, test pulse & diag decode | `097f20` |
| `0e5ff0` | `io_odrv_diag_init` | Boot init for primary & secondary SPI smart drivers + `TRAP #0x62` | — |
| `0e600e` | `io_odrv_diag_mask_update` | Update valid-diag masks `0xF868`/`0xF87E` from 24 ms supply shift regs | — |
| `0e60e6` | `nvm_eeprom_write_word` | 93C86 SPI EEPROM 16-bit WRITE (`0x1400|addr`) | — |
| `0e6110` | `nvm_eeprom_read_word` | 93C86 SPI EEPROM 16-bit READ (`0x1800|addr`) | — |
| `0e619e` | `nvm_eeprom_ewen` | 93C86 SPI EEPROM EWEN (`0x1300`) | — |
| `0e61ba` | `nvm_eeprom_ewds` | 93C86 SPI EEPROM EWDS (`0x1000`) | — |
| `0e61d6` | `ign_hw_init` | 2-coil wasted-spark HW init (`CC12/P2.12`, `CC13/P2.13`, `CC8`, `CC20`) | `095c02` |
| `0e621e` | `ign_hw_off` | Turn both wasted-spark coils off (`P2.12/P2.13` low) | `095c94` |
| `0e625e` | `ign_test_pulse` | Single coil test pulse (`0x5B2` = 3.89 ms dwell) | `095d32` |
| `0e630c` | `ign_force_off` | Force coil 0 (`CC12`) or 1 (`CC13`) off | `095e76` |
| `0e6340` | `ign_coil_fault_decay` | Decay 2-coil fault counters `0xC28B`/`0xC28D` vs `0x80` → `0xFDCE.0..1` | — |
| `0e638a` | `ign_coil_adc_peak_reset` | Reset coil diag ADC peak words `0xF8B8/BA = 0x03FF` | — |
| `0e639c` | `ign_coil_diag_init` | Boot load 2-coil burn-time diag cal scalars `0xF1F75..86` | — |
| `0e63e0` | `ign_coil_diag_eval` | 10 ms 2-coil dwell/burn-time diagnostic (`0xF8C8`/`0xF8D0`, `0xFD9E.10/.11`) | — |
| `0e6514` | `ign_coil_diag_accum_reset` | Reset 2-coil slope/offset accumulators `0xC384..8A` | — |
| `0e6526` | `ign_coil_diag_cal_reload` | 1 s reload of coil diag cal scalars `0xF1F75..86` | — |
| `0e6560` | `nvm_blk0_default_init` | *GAP* (`0x909AE`): init 20 B EEPROM block 0 (`0xD7D0`) | — |
| `0e6586` | `inj_hw_init` | 4-cyl injection HW init (`CC5/CC6/CC1/CC4`) | `095eda` |
| `0e6634` | `inj_hw_off` | All 4 injectors closed (`P2.5/6/1/4` high, states `0x0E`) | `095f7e` |
| `0e6698` | `inj_prime_enable` | Enable prime injection all 4 cyls (`0xE7DC = 0x0F`) | `095ffe` |
| `0e66aa` | `inj_test_pulse` | Single injector actuator test pulse (`R13` T1 ticks) | `09603e` |
| `0e67d2` | `inj_force_closed` | Force injector `R12` (0..3) closed | `096182` |
| `0e683c` | `inj_force_open` | Force injector `R12` (0..3) open | `0961e6` |
| `0e6896` | `knk_window_hw_init` | Init knock window gate `P2.0`/`CC0` (`CC0IC=0x19` off) | — |
| `0e68ac` | `knk_window_hw_stop` | Disable knock window gate `P2.0`/`CC0` | — |
| `0e68b6` | `knk_window_angle_set` | Convert knock start & width (`1 °CA` → `0.625 °CA` 1/16-tooth via `<<4 / 10`) | — |
| `0e68ea` | `io_dig_inputs_sample` | 10 ms double-read switch sampler (`40 µs`, `P2.10/P3.1/~P8.4`) | `096252` |
| `0e697e` | `lib_hyst_u16` | Unsigned 16-bit hysteresis comparator → `R4` & `PSW.C` | — |
| `0e699e` | `io_kl15_wait_boot` | Wait ≤150 ms for ADC ch14 `>= 0xD5` (services WDT) | `09428a` |
| `0e69c4` | `io_port_init` | Safe output port state + main relay `0xFDC4=0x0100` → `0e6bf4` | `0963b8` |
| `0e6a48` | `io_adc_lin_tab_init` | Point `0xF76A` to MAF curve `0xF0D26` & reset min/max | `0943e2` |
| `0e6a5a` | `io_adc_seg_avg_calc` | Compute per-segment MAF mean from active ping-pong bank → `0xF764` | — |
| `0e6ab2` | `io_odrvA_frame` | Build & queue primary smart driver SPI frame (`0x90`, `0x2x..5x`) | `09466c` |
| `0e6bf4` | `io_odrvA_cfg_send` | Send full 13-byte config + outputs frame to primary smart driver | — |
| `0e6ccc` | `io_odrvA_diag_decode` | Decode primary smart driver 2-bit/ch faults (`0xF858/5A/5C/5E`) | `094db4` |
| `0e6f74` | `io_odrvA_init` | Init primary smart driver RAM & send initial frame | `094404` |
| `0e6fb0` | `io_safety_pin_boot_init` | Boot enable ETC H-bridge safety pin `P3.15 = 1`, `0xFD94.0 = 0` | — |
| `0e6fb6` | `io_safety_pin_enable` | Enable ETC safety pin `P3.15 = 1`, `0xFD94.0 = 0` | — |
| `0e6fbc` | `io_safety_pin_disable` | Safety cutoff: drive `P3.15 = 0`, `0xFD94.0 = 1` | — |
| `0e6fc2` | `io_thr_pwm_init` | Init ETC PWM0 `P7.0`/dir `P6.5`, `PP0=0xBB7F` (500 Hz; `0x5DBF` 1 kHz in `BGA`) | — |
| `0e6fe8` | `io_thr_pwm_stop` | Stop ETC PWM0, drive `P7.0` & `P6.5` low | — |
| `0e6ffc` | `sys_wdm_task` | 10 ms external WDM SPI Q/A state machine (`0xE3E5`), queues task `0x48` | `099b88` |
| `0e775c` | `sys_wdm_flash_entry` | Boot entry `0x90214`: set WDM flash handshake `0xC0BA`, state `0x3B` | — |
| `0e7796` | `sys_wdm_fault_reset` | Record fault `0xE7D6`, inc `0xE7D7`, `SRST` if `<8` else latch `0xFD9A.3` | — |
| `0e77e4` | `sys_wdm_frame_xor` | 8-byte XOR checksum of SPI WDM frame | — |
| `0e7802` | `sys_wdm_spi_kick` | Arm WDM SPI transfer (`0xFDBC.14`) & kick `SSCTIC` | — |
| `0e7812` | `sys_wdm_err_count` | Increment WDM error counter; at threshold call `0e7796` | — |
| `0e7844` | `sys_wdm_err_heal` | Decrement WDM error counter (clamped at 0) | — |
| `0e7858` | `sys_wdm_answer_idx` | Match 16-bit question `R12` in 10-entry cal table `0xF57BC` | `09a3da` |
| `0e787e` | `sys_wdm_init` | Boot WDM & flow-check init (`0xFDBE=0xA5A5`, `0e7f64`) | `09a388` |
| `0e78ea` | `sys_wdm_spi_recover` | Recover SSC SPI bus after WDM timeout (toggle `P3.3` CS, 48 µs) | — |
| `0e7934` | `sys_wdm_spi_err_check` | Validate complement pair `0xE7D9/0xE7DA` → `PSW.C` | `099b1c` |
| `0e794c` | `sys_rstcnt_a_check` | Validate complement pairs `0xE7D6/E8` & `0xE7D7/DB` → `PSW.C` | `099b34` |
| `0e7974` | `sys_rstcnt_clear_all` | Zero all 3 complement-paired reset/WDM counters | `099b5c` |
| `0e79a0` | `sys_wdm_answer_0` | WDM CPU-instruction & Q/A answer function 0 | `09a3fe` (1.000) |
| `0e7b28` | `sys_wdm_answer_1` | WDM CPU-instruction & Q/A answer function 1 | `09a586` (1.000) |
| `0e7c18` | `sys_wdm_answer_2` | WDM CPU-instruction & Q/A answer function 2 | `09a676` (1.000) |
| `0e7dcc` | `sys_wdm_answer_3` | WDM CPU-instruction & Q/A answer function 3 | `09a82a` (1.000) |
| `0e7f64` | `sys_l2_romtest_init` | Init incremental L2 ROM test (3 prog + 2 cal regions at `0x90290`) | `09a9c2` |
| `0e8080` | `sys_l2_romtest_step` | 40 ms L2 ROM checksum step vs `0x90280`/`0xF3FFC` (bypass `0xF22A0==0xA5`) | `09aada` |
| `0e827e` | `sys_word_sum32` | Accumulate `R14` far `u16` words into 32-bit sum `[R15]` | `09ace2` |
| `0e82aa` | `io_cc28_app1_init` | Init `CC28`/`P7.4` Ford APP1 pedal PWM capture on T8 (`CC28IC=0x60`) | — |
| `0e82ea` | `io_cc28_app1_stop` | Disable `CC28` APP1 capture interrupt | — |
| `0e82f0` | `nvm_lock_dispatch` | Refcount dispatcher: `0`→`0e830a`, `1`→`0e831e` | — |
| `0e830a` | `nvm_lock_inc` | Boot entry `0x90208`: inc power-down/NVM lock `0xE3BE` | — |
| `0e831e` | `nvm_lock_dec` | Boot entry `0x9020C`: dec power-down/NVM lock `0xE3BE` | — |
| `0e832e` | `io_kl15_wait_off` | Interrupts off, poll ADC ch4 via `0e8368` until `< 0xB1` (servicing WDT) | — |
| `0e8352` | `sys_powerdown_reset` | Drop main-relay latch `P6.6`, wait KL15 off (`0e832e`), `SRST` | `0d4ef4` |
| `0e8368` | `io_kl15_adc_check` | Average 8 single ADC conversions; return 1 if `< 0xB1` | — |
| `0e839c` | `io_pwm_init` | Init all HW & soft-PWMs (VVT 300 Hz, ETC 500 Hz, fan 100 Hz, O2 htr 8 Hz, EVAP, ALT_COM) | `097c86` |
| `0e859c` | `io_pwm_stop` | Stop soft-PWMs (`CC21/18/23`) & ETC PWM0 (`0e6fe8`) | `097e76` |
| `0e85c8` | `io_odrvB_spi_kick` | Arm secondary SPI output driver (`0xFDBC.11`) & kick `SSCTIC` | — |
| `0e85d8` | `io_odrvB_diag_decode` | Decode secondary SPI driver status `0xF526` (`sync 0x96`) → `0xF870..80` | `0959a2` |
| `0e8666` | `io_odrvB_init` | Init secondary SPI driver RAM (`0xF87C=0xFFFF`, `0xF527=0x96`) | `094ff2` |
| `0e8692` | `crk_boot_running_detect` | Boot `CC15` check for 4 fast crank teeth → `0xFD0A.7` (running warm reset) | — |
| `0e8764` | `io_spi_init` | Init SSC (`SSCCON=0x4610`, `SSCTIC=0x2A`, `SSCRIC=0x69`, `SSCEIC=0x68`) | `096494` |
| `0e8782` | `io_p2_10_output_sync` | Mirror `0xFDC6.10` to `P2.10` output & `0xFDAA.13` | — |
| `0e8794` | `sys_tick_init` | Start exact 1.000 ms `CC26` tick (`+0x177`, `CC26IC=0x5B`, `v_tick_div5=5`) | `096538` |
| `0e87b2` | `sys_timer_init` | Start `T1` & `T8` at `fcpu/64` (375 kHz = 2.667 µs/tick), `T1IC=0x74`, `T8IC=0x75` | `096566` |
| `0e87d8` | `sys_timer_stop` | *GAP*: stop `T1` & `T8` and clear `T1IC`/`T8IC` | `096594` (gap) |
| `0e87ec` | `sys_time32_elapsed_us` | Elapsed µs since stored 32-bit T1 stamp (`× 0x2AAA / 4096`) | `0965ac` (gap) |
| `0e8890` | `sys_time32_read` | Atomic 32-bit T1 timestamp (`T1` + `v_sys_t1_ovf` `0xF7C6`) | `096634` (1.000) |
| `0e88c4` | `io_kl15_init` | Reset KL15 debounce (`0xF5A5=3`) & ch14/ch15 averages | `0941e8` |
| `0e88e4` | `sys_powerdown_hold` | Drop main relay `0xFDC4.8`, wait 40 ms + ≤400 ms sticky-relay check (`WDT=0xC501/0x6D01`) | — |
| `0e89d0` | `io_ubatt_timer_init` | Arm 10 ms timer 6 (`0xF7DE = 3` → 30 ms) | — |
| `0e89d8` | `io_ubatt_timer_cb` | 10 ms timer 6 cb: re-arm 30 ms & queue Q2 task `0x2B` | — |
| `0e8a10` | `io_ubatt_plaus_task` | Task `0x2B` (30 ms): KL15 vs main-relay supply plausibility (`0xFB4E` vs `0xFB50`) | `0941fe` |
| `0e8a9c` | `io_cc17_vss_init` | Init `CC17`/`P8.1` VSS capture (`CC17IC=0x7A`, `PECC2=4`) & clear ring | — |
| `0e8ad6` | `io_cc17_buf_clear` | Fill 8 × `u32` VSS ring `0xF744..0xF763` with `0xFFFFFFFF` | — |
| `0e8afa` | `nvm_eeprom_boot_load` | Boot 93C86 EEPROM dual-mirror load + CRC-16 verify/repair (`0x909AE`) | — |
| `0e8e36` | `nvm_eeprom_queue_write` | Enqueue EEPROM block copy in 5-entry FIFO `0xF5A0` & kick `0e97ba(3)` | — |
| `0e8e9e` | `nvm_eeprom_task` | Task `0x02` (Q3): 93C86 EEPROM write/verify state machine (`0xD4AA`, states 2..9) | — |
| `0e968a` | `nvm_eeprom_save_group` | Save all EEPROM blocks matching group `R12` (update CRC & enqueue) | — |
| `0e96fe` | `nvm_eeprom_5ms_cb` | 5 ms timer 1 cb → Q3 task `0x00` or `0x02`, reload 300 ms | — |
| `0e976a` | `nvm_eeprom_write_task` | Task `0x00`: call `nvm_eeprom_task` `0e8e9e` | — |
| `0e9770` | `nvm_eeprom_1s_cb` | 1 s timer 0 cb → reload 60 s & Q3 task `0x01` | — |
| `0e97a8` | `nvm_eeprom_verify_task` | Task `0x01` (60 s): start background verify `0e97ba(8)` | — |
| `0e97b0` | `nvm_eeprom_set_notify` | Arm completion callback notify for block copy `R12` | — |
| `0e97ba` | `nvm_eeprom_sm_event` | EEPROM state-machine event trigger (`0` stop, `1` start, `3` write, `8` verify) | — |
| `0e9882` | `sys_main` | Boot entry `0x90200`: full HW/OS boot → `sys_scheduler` `09a92c` | `09796c` |
| `0e99b6` | `sys_check_stub_a` | Stub (`PSW.C = 0`) | — |
| `0e99ba` | `sys_wdm_spi_err_check_wrap` | Wrapper → `0e7934` | — |
| `0e99ca` | `sys_check_stub_b` | Stub (`PSW.C = 0`) | — |
| `0e99ce` | `sys_rstcnt_a_check_wrap` | Wrapper → `0e794c` | — |
| `0e99de` | `sys_cold_counters_reset` | Call `09a410` + `sys_reset_counts_clear` `0e9ae8` | — |
| `0e99e8` | `sys_warm_reset_init` | Check `0e7934`/`0e794c`, clear via `0e7974` if corrupt, call `inj_prime_enable` | — |
| `0e9a02` | `sys_warm_counters_reset` | Call `09a3da` + `ign_coil_diag_accum_reset` `0e6514` | — |
| `0e9a0c` | `sys_hw_resume` | *GAP*: `sys_tick_init`, `PSW.IEN=1`, `io_adc_init` | `097ada` |
| `0e9a18` | `sys_hw_shutdown` | Boot entry `0x90210`: safe peripheral + main-relay shutdown | `097aea` |
| `0e9ae8` | `sys_reset_counts_clear` | Zero `v_boot_cnt_32` (`0xC380:82`) & `v_run_reset_cnt` (`0xE778`) | — |

---

## 7. Calibration Items & Cross-Variant Comparison

All hardware-driver calibration scalars below are **identical** across `7M51BBC` (Focus), `8U1LAB` (Morgan 4/4), `7M51BGA` (MY2008.25), `7M51AZB` (2007 Focus), and `7U1LBA` (Caterham), **except** `c_l2_cal_checksum` (`0xF3FFC`) and `m_maf_curve_data` (`0xF0D26`):

| Addr | Name | Value (`7M51BBC`) | Variant Notes & Role |
|---|---|---|---|
| `0xF0D26` | `m_maf_curve_data` | 256 × `u16` (`0..37140`) | Differs 383/512 B on Caterham `7U1LBA` (different intake/MAF housing); pointed to by `0e6a48` |
| `0xF1940` | `c_ubatt_mrel_diff_max` | `0x0080` (128 counts) | Max `|KL15 − main-relay|` supply delta (`0e8a10`) |
| `0xF1E58` | `c_ubatt_plaus_deb` | `5` (150 ms) | Supply plausibility debounce passes (`0e8a10`) |
| `0xF1F80` | `c_ign_coil_diag_rpm_min` | `0x0816` (2070) | Min segment-period/speed gate (`0e63e0`) |
| `0xF1F83/84` | `c_ign_coil_diag_ub_max/min` | `0x9D` (15.7 V) / `0x6B` (10.7 V) | Battery voltage window for 2-coil burn-time diag (`0e63e0`) |
| `0xF2160/62` | `c_ubatt_kl15_max/min` | `0x027E` (638) / `0x0119` (281) | Valid KL15 ADC avg window (`0e8a10`) |
| `0xF2164/66` | `c_ubatt_mrel_max/min` | `0x039B` (923) / `0x00B1` (177) | Valid main-relay supply ADC avg window (`0e8a10`) |
| `0xF2168` | `c_mrel_sticky_thresh` | `0x0119` (281) | Sticky main-relay threshold during power-down (`0e88e4`) |
| `0xF22A0` | `c_l2_cal_cks_bypass` | `0x00` (all factory) | `0xA5` bypasses L2 calibration word-sum check (`0e8080`) |
| `0xF3FFC` | `c_l2_cal_checksum` | `0xA610592D` | **`0xA610470A` in Morgan `8U1LAB`** (L2 monitor cal edited!) |

---

## 8. Safety, Monitoring & Simtec 75 Architecture Comparison

- **SIM29 vs Simtec 75 (`Z16XER`) highlights:**
  1. **Exact 1.000 ms tick:** SIM29 runs `T1`/`T8` at `fcpu/64` (2.667 µs/tick, `+375` = exact 1.000 ms) instead of Simtec 75's `fcpu/128` (5.333 µs/tick, `+187/188` = 0.9987 ms), and steps its 8:1 analog mux at **5 ms** (40 ms/ch vs 80 ms/ch).
  2. **2-coil wasted spark + 36-1 crank wheel + MAF:** SIM29 drives 2 wasted-spark coils (`CC12/CC13`), decodes a 36-1 wheel (`0.625 °CA` per 1/16 tooth), runs 300 Hz VVT solenoids (vs Simtec 75's 200 Hz), and linearizes a MAF sensor (`0xF0D26`) every 1 ms.
  3. **External Microwire 93C86 EEPROM vs flash adaptive block:** SIM29 stores dual-mirrored CRC-16 blocks in an external SPI 93C86 EEPROM (`0e8afa/0e8e9e`) rather than erasing/rewriting an internal flash adaptive sector like Simtec 75.
  4. **ETC throttle loop is 5 ms + 500→1000 Hz PWM:** Task `0x1D` (`0d27b4`) runs the ETC PID (`09b0a0`) and safety cutoff (`0ccee4` → `P3.15`) every **5 ms** (vs Simtec 75's 5 ms PWM event), and MY2008.25 (`7M51BGA`) doubled the throttle motor carrier from 500 Hz to 1000 Hz (`0x0E6FDC` / `0x09B864`) for smoother/quieter throttle actuation.
  5. **Calibration tuning safety:** Always update **both** the main calibration CRC-16/ARC record at `0x0FF7F0` AND (if touching `0x0F3F00–0x0F3F62` or `0x0FF542–0x0FF7DE`) the 32-bit Level-2 calibration word sum at **`0x0F3FFC`** — otherwise `sys_l2_romtest_step` (`0e8080`) triggers 7 watchdog `SRST` resets and latches permanent limp cutoff (`0xFD9A.3`).
