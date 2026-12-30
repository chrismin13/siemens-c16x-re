# 13 — Hardware ISRs, Software TRAPs & C167 Vector Mirror (`0x0E9AF6–0x0EFFFF`, `0x99174–0x99374`)

Complete disassembly-verified reverse engineering of **all 57 ISR/TRAP functions** in `0x0E9AF6–0x0EFFFF`, **all 19 ISR state-machine jump tables** in `0x90A14–0x90C9C` (plus their hidden jump-table handler blocks inside the ISR gaps), and **all 58 active entries** of the 128-entry C167 interrupt/trap vector mirror at `0x99174–0x99374` (`7M51BBC.bin`, 1.6L Duratec Ti-VCT Sigma).

- Symbol table: [`sim29/re/symbols/13_isr.tsv`](../symbols/13_isr.tsv) — 145 rows (`57 func`, `19 prog`, `65 ram`, `3 cal`, `1 map`), **0 errors** (`check_wave.py` & `--unique`).
- Confidence breakdown across the 57 functions: **54 `high`**, **3 `med`** (`io_isr_cc30_pwm`, `cool_isr_cc19_fan_pwm`, `io_isr_cc14_trip_latch`), **0 `low`**.
- **1-to-1 vector bijection:** Every single one of the 57 functions in `0x0E9AF6–0x0EFFFF` is the direct target of one of the 57 non-reset active vectors in `0x99174–0x99374` (vector `0x00` jumps to reset entry `0x0DE4EC`; all 70 unused vectors execute `JMPS self` infinite loops).
- Tail `0x0EFE2C–0x0EFFFB` is 464 bytes of `0xFF` padding; `0x0EFFFC–0x0EFFFF` holds 4-byte program trailer `9B D2 DB 00`.

---

## 1. Module Map (`0x0E9AF6–0x0EFFFF` & Jump Tables `0x90A14–0x90C9C`)

| Address Span | Module | Jump Tables (`DPP1=0x24`) | Notes |
|---|---|---|---|
| `0x99174–0x99373` | **C167 Vector Mirror** | — | 128 × 4-byte `JMPS`; 58 active (`0x00` reset + 57 ISRs/TRAPs), 70 `JMPS self` |
| `0x0E9AF6–0x0EA91B` | **Crank Angle Decoder (`CC24`)** | `0x90A14` init, `0x90A30`/`0x90AA2` 72-tooth action tables | **36-1 wheel** (72 teeth/cycle); 3,412 B state/action code in gap |
| `0x0EA91C–0x0EAA1B` | **CAN2 ISR (`XP1`)** | — | OSEK-style CAN2 (`0xEE00`), TX queue `0xD50C`, event 8 |
| `0x0EAA1C–0x0EB01D` | **Dual Cam ISRs (`CC22`, `CC29`)** | — | Intake cam `CC22` (P8.6, w/ cam-only crank limp backup) & exhaust cam `CC29` (P7.5) |
| `0x0EB01E–0x0EB10B` | **CAN1 ISR (`XP0`)** | — | CAN1 (`0xEF00`), msg 15 copy to `0xF579..80`, event 2 |
| `0x0EB10C–0x0EB16D` | **EVAP Purge Soft PWM (`CC21`)** | — | Variable-period soft PWM on P8.5 (16 Hz via cal `0xF18BB`) |
| `0x0EB16E–0x0EB389` | **Crank Gap/Stall/Guard (`T6`/`T5`/`CC15`/`TRAP 60`)** | `0x90A14` | Virtual tooth in gap, T5 stall watchdog, CC15 guard, angle reset |
| `0x0EB38A–0x0EB587` | **ADC Injected (`ADEIC`) & `ALT_MON` (`CC3`/`TRAP 6B`)** | `0x90B1E` ADC desc | Priority ADC inject (`ch0` knock, `ch13`) + Smart Charge 125 Hz PWM input |
| `0x0EB588–0x0ED459` | **4-Channel Sequential Injection (`CC5/6/1/4`, `CC25`, `TRAP 6F`, `CC27`)** | `0x90B26` (4×13), `0x90B8E` (4×13) | Firing order 1-3-4-2, 4-event monotonic skip mask, dynamic resched |
| `0x0ED45A–0x0EE62D` | **2-Channel Wasted-Spark Ignition (`CC12/13`, `CC20`, `CC8`, `TRAP 7E/6D`)** | `0x90BF6` (2×11), `0x90C22`, `0x90C2A` | Coil A (cyl 1/4) & Coil B (cyl 3/2), dwell queue, 1 ms primary current diag & adapt |
| `0x0EE62E–0x0EE991` | **8-Channel SPI/SSC Priority Arbiter (`SSCTIC`/`RIC`/`EIC`)** | `0x90C2E`/`3E`/`4E` (3×8) | Knock IC, WDM Q/A (PEC), output-driver IC, aux SPI, 16-bit SPI7 |
| `0x0EE992–0x0EECD7` | **1.000 ms System Tick (`CC26`)** | `0x90C5E`, `0x90C68` (2×5) | T8 `+= 375`, MAF seg sum, ADC filters, TRAPs `7E/6D/6B/6E`, O2 pull tests, event 12 |
| `0x0EECD8–0x0EECE3` | **Timer Overflow Counters (`T1`, `T8`)** | — | 6-byte ISRs incrementing `0xF7C6` (`T1`) and `0xF7C8` (`T8`) |
| `0x0EECE4–0x0EEF51` | **`APP1` Pedal PWM (`CC28`/`TRAP 6E`), `PWMIC`, `VSS` (`CC17`/`TRAP 6C`)** | — | Ford hybrid pedal PWM input, 4-ch HW PWM dispatcher, 4-pulse PEC2 VSS ring |
| `0x0EEF52–0x0EF51F` | **Smart Output Driver IC Retry (`TRAP 62/63`, `CC16`)** | `0x90C72` (4×4) | Diagnostic retry pulses on `0xFDC4.{9,10,12,8}` via SSC ch2, event 1 |
| `0x0EF520–0x0EF8A3` | **Tach Out (`CC7`) & Knock Window (`CC0`/`TRAP 64`)** | — | P2.7 2 pulses/rev tach; P2.0 knock window + TPIC8101/HIP9011 SPI frame |
| `0x0EF8A4–0x0EFA03` | **O2 Heaters (`CC18`/`CC23`), ETC (`TRAP 7B`), Reset Traps (`68/69/6A`), `ALT_COM` (`TRAP 78`)** | — | Two 8 Hz O2 heater PWMs; ETC H-bridge PWM0; 3 SRST traps; Smart Charge PWM1 |
| `0x0EFA04–0x0EFE2B` | **Soft PWMs (`CC30`/`CC19`), Dual Ti-VCT (`CC10/11`, `TRAP 76/77`), Trip Latch (`CC14`)** | `0x90C92`, `0x90C98` | P7.6 var PWM, P8.3 100 Hz fan PWM, 300 Hz dual VVT solenoids, P2.14->P7.7 trip |

---

## 2. Complete Active C167 Vector Table (`0x99174–0x99374`)

All 58 active vectors in `0x99174–0x99374` (the other 70 entries are `JMPS self`):

| Vec | CPU Off | Mirror Addr | C167 Source | Target | Bank (`CP`) | Function Name | Role |
|---|---|---|---|---|---|---|---|
| `0x00` | `0x0000` | `0x99174` | `RESET` | `0x0DE4EC` | — | *(startup entry)* | Application entry / reset vector |
| `0x10` | `0x0040` | `0x991B4` | `CC0IC` (P2.0) | `0x0EF540` | `0xFC5C` | `knk_isr_cc0_window` | Knock integrate/hold window + TPIC8101/HIP9011 SPI + ADC0 |
| `0x11` | `0x0044` | `0x991B8` | `CC1IC` (P2.1) | `0x0EBBF6` | `0xFBEA` | `inj_isr_cc1_cyl4` | Injector firing idx 2 — **Cylinder 4** (base tooth 27) |
| `0x13` | `0x004C` | `0x991C0` | `CC3IC` (P2.3) | `0x0EB3EE` | `0xFBDC` | `alt_isr_cc3_pwm_in` | Smart Charge `ALT_MON` ~125 Hz PWM input (8-sample avg) |
| `0x14` | `0x0050` | `0x991C4` | `CC4IC` (P2.4) | `0x0EBF2C` | `0xFBEA` | `inj_isr_cc4_cyl2` | Injector firing idx 3 — **Cylinder 2** (base tooth 45) |
| `0x15` | `0x0054` | `0x991C8` | `CC5IC` (P2.5) | `0x0EB588` | `0xFBEA` | `inj_isr_cc5_cyl1` | Injector firing idx 0 — **Cylinder 1** (base tooth 63) |
| `0x16` | `0x0058` | `0x991CC` | `CC6IC` (P2.6) | `0x0EB8C0` | `0xFBEA` | `inj_isr_cc6_cyl3` | Injector firing idx 1 — **Cylinder 3** (base tooth 9) |
| `0x17` | `0x005C` | `0x991D0` | `CC7IC` (P2.7) | `0x0EF520` | `0xFC5A` | `io_isr_cc7_rpm_out` | Tachometer square-wave output (`+9` mod 72 = 2 periods/rev) |
| `0x18` | `0x0060` | `0x991D4` | `CC8IC` | `0x0EDF8A` | `0xFBFA` | `ign_isr_cc8_dwell_queue` | 2-entry sorted T1 max-dwell/spark-abort queue |
| `0x1A` | `0x0068` | `0x991DC` | `CC10IC` (P7.2) | `0x0EFAC4` | `0xFC8C` | `cam_in_isr_cc10_dither` | Intake VVT solenoid dither/kick before PWM2 handoff |
| `0x1B` | `0x006C` | `0x991E0` | `CC11IC` (P7.3) | `0x0EFC2C` | `0xFC96` | `cam_ex_isr_cc11_dither` | Exhaust VVT solenoid dither/kick before PWM3 handoff |
| `0x1C` | `0x0070` | `0x991E4` | `CC12IC` (P2.12) | `0x0ED45A` | `0xFBFA` | `ign_isr_cc12_coil14` | Wasted-spark **Coil A (Cyl 1 & 4)** (base teeth 53/17) |
| `0x1D` | `0x0074` | `0x991E8` | `CC13IC` (P2.13) | `0x0ED9DA` | `0xFBFA` | `ign_isr_cc13_coil32` | Wasted-spark **Coil B (Cyl 3 & 2)** (base teeth 71/35) |
| `0x1E` | `0x0078` | `0x991EC` | `CC14IC` (P2.14) | `0x0EFDF8` | `0xFCA4` | `io_isr_cc14_trip_latch` | Debounced (200 µs) falling-edge overcurrent trip latch -> clears P7.7 |
| `0x1F` | `0x007C` | `0x991F0` | `CC15IC` (P2.15) | `0x0EB318` | `0xFB88` | `crk_isr_cc15_tooth` | Crank tooth capture guard (in-gap err / >55.5 ms stall) |
| `0x21` | `0x0084` | `0x991F8` | `T1IC` | `0x0EECD8` | *(none)* | `sys_isr_t1_ovf` | T1 (2.667 µs) overflow high-word counter `0xF7C6++` |
| `0x25` | `0x0094` | `0x99208` | `T5IC` | `0x0EB29E` | `0xFB88` | `crk_isr_t5_stall` | T5 (0.167 µs) overflow `0xF992++` & stall watchdog |
| `0x26` | `0x0098` | `0x9920C` | `T6IC` | `0x0EB16E` | `0xFB88` | `crk_isr_t6_gap` | T6 (2.667 µs) virtual tooth in 36-1 gap & cam-only mode |
| `0x29` | `0x00A4` | `0x99218` | `ADEIC` | `0x0EB38A` | `0xFBD8` | `io_isr_adc_inject` | Priority-queued ADC injected conversions (`0xF924`) |
| `0x2D` | `0x00B4` | `0x99228` | `SSCTIC` | `0x0EE62E` | `0xFC0C` | `io_isr_ssc_tx` | SPI/SSC 8-channel priority TX arbiter |
| `0x2E` | `0x00B8` | `0x9922C` | `SSCRIC` | `0x0EE66C` | `0xFC0C` | `io_isr_ssc_rx` | SPI/SSC RX dispatcher & WDM PEC restore |
| `0x2F` | `0x00BC` | `0x99230` | `SSCEIC` | `0x0EE6A2` | `0xFC0C` | `io_isr_ssc_err` | SPI/SSC error handler & TX recovery |
| `0x30` | `0x00C0` | `0x99234` | `CC16IC` | `0x0EF092` | `0xFC4E` | `io_isr_cc16_drv_diag` | Smart output-driver IC fault-retry state machine (event 1) |
| `0x31` | `0x00C4` | `0x99238` | `CC17IC` (PECC2) | `0x0EEDE2` | `0xFC36` | `drv_isr_cc17_vss` | VSS capture every 4 pulses -> 8-entry 32-bit T8 ring `0xF744` |
| `0x32` | `0x00C8` | `0x9923C` | `CC18IC` (P8.2) | `0x0EF8A4` | `0xFC68` | `lam_isr_cc18_htr1_pwm` | Upstream O2 heater 1 soft PWM (8.0 Hz, 125 ms) |
| `0x33` | `0x00CC` | `0x99240` | `CC19IC` (P8.3) | `0x0EFA66` | `0xFC88` | `cool_isr_cc19_fan_pwm` | Cooling fan soft PWM (100.0 Hz, 10 ms) |
| `0x34` | `0x00D0` | `0x99244` | `CC20IC` | `0x0EDF5A` | `0xFBFA` | `ign_isr_cc20_kick` | Per-segment coil kick (`CC12IC.7` / `CC13IC.7`) at teeth 12/30/48/66 |
| `0x35` | `0x00D4` | `0x99248` | `CC21IC` (P8.5) | `0x0EB10C` | `0xFBD2` | `evap_isr_cc21_pwm` | EVAP purge soft PWM on P8.5 (variable period, cal 16 Hz) |
| `0x36` | `0x00D8` | `0x9924C` | `CC22IC` (P8.6) | `0x0EAA1C` | `0xFBB6` | `cam_in_isr_cc22` | Intake cam sensor ISR + cam-only limp-home crank backup |
| `0x37` | `0x00DC` | `0x99250` | `CC23IC` (P8.7) | `0x0EF8EE` | `0xFC68` | `lam_isr_cc23_htr2_pwm` | Downstream O2 heater 2 soft PWM (8.0 Hz, 125 ms) |
| `0x38` | `0x00E0` | `0x99254` | `CC24IC` | `0x0E9AF6` | `0xFB88` | `crk_isr_cc24_angle` | 36-1 crank angle resumable state machine (72 teeth/cycle) |
| `0x39` | `0x00E4` | `0x99258` | `CC25IC` | `0x0EC264` | `0xFBEA` | `inj_isr_cc25_angle` | Angle-based 4-cyl injector window monitor on T7 |
| `0x3A` | `0x00E8` | `0x9925C` | `CC26IC` | `0x0EE992` | `0xFC2C` | `sys_isr_cc26_1ms` | **1.000 ms OS tick** (`CC26 += 375` on T8), MAF sum, ADC/O2, event 12 |
| `0x3B` | `0x00EC` | `0x99260` | `CC27IC` | `0x0ECAA8` | `0xFBEA` | `inj_isr_cc27_sched` | Software-triggered injector state-machine planner/sync-start |
| `0x3C` | `0x00F0` | `0x99264` | `CC28IC` (P7.4) | `0x0EECE4` | `0xFC32` | `drv_isr_cc28_app_pwm` | Ford `APP1` accelerator pedal PWM input (98.7 µs debounce) |
| `0x3E` | `0x00F8` | `0x9926C` | `T8IC` | `0x0EECDE` | *(none)* | `sys_isr_t8_ovf` | T8 (2.667 µs) overflow high-word counter `0xF7C8++` |
| `0x3F` | `0x00FC` | `0x99270` | `PWMIC` | `0x0EED9C` | *(none)* | `io_isr_pwm` | HW 4-ch PWM dispatcher (`PWM0..3` -> TRAPs `7B/78/76/77`) |
| `0x40` | `0x0100` | `0x99274` | `XP0IC` (CAN1) | `0x0EB01E` | `0xFBC0` | `can1_isr` | CAN1 (`0xEF00`) ISR -> event 2 (`0xFD00.2`) |
| `0x41` | `0x0104` | `0x99278` | `XP1IC` (CAN2) | `0x0EA91C` | `0xFBA8` | `can2_isr` | CAN2 (`0xEE00`) OSEK-style ISR -> event 8 (`0xFD00.8`) |
| `0x44` | `0x0110` | `0x99284` | `CC29IC` (P7.5) | `0x0EAF3A` | `0xFBB6` | `cam_ex_isr_cc29` | Exhaust cam sensor ISR (tooth+36 mod 72, fine angle `0xF97E`) |
| `0x45` | `0x0114` | `0x99288` | `CC30IC` (P7.6) | `0x0EFA04` | `0xFC82` | `io_isr_cc30_pwm` | Variable-period soft PWM on P7.6 (`0xF7B8`/`0xF7BA`) |
| `0x60` | `0x0180` | `0x992F4` | `TRAP 0x60` | `0x0EB36A` | `0xFB88` | `crk_trap60_reset` | Reset crank angle ISR pointers (`R8` -> `0x90A14` or `0x90A18`) |
| `0x62` | `0x0188` | `0x992FC` | `TRAP 0x62` | `0x0EEF52` | `0xFC4E` | `io_trap62_cc16_reset` | Reset output-driver diagnostic CC16 pointer `R0 = 0x90C72` |
| `0x63` | `0x018C` | `0x99300` | `TRAP 0x63` | `0x0EEF70` | `0xFC4E` | `io_trap63_drv_retry_tmr` | 4-ch output-driver retry holdoff timers (`0xF840..0xF846`, reload 151) |
| `0x64` | `0x0190` | `0x99304` | `TRAP 0x64` | `0x0EF84E` | `0xFC5C` | `knk_trap64_sync` | Re-sync knock window base tooth (`9`/`45`) & cyl idx (`3`/`1`) |
| `0x68` | `0x01A0` | `0x99314` | `TRAP 0x68` | `0x0EF9B8` | *(none)* | `sys_trap68_rst_c1ff` | Diagnostic SRST trap: logs `0xC1FF` -> `0xE7F4/6`, `SRST` |
| `0x69` | `0x01A4` | `0x99318` | `TRAP 0x69` | `0x0EF968` | *(none)* | `sys_trap69_rst_c1fc` | Diagnostic SRST trap: logs `0xC1FC` -> `0xE7F4/6`, `SRST` |
| `0x6A` | `0x01A8` | `0x9931C` | `TRAP 0x6A` | `0x0EF990` | *(none)* | `sys_trap6a_rst_c1fd` | Diagnostic SRST trap: logs `0xC1FD` -> `0xE7F4/6`, `SRST` |
| `0x6B` | `0x01AC` | `0x99320` | `TRAP 0x6B` | `0x0EB520` | `0xFBDC` | `alt_trap6b_cc3_timeout` | `ALT_MON` (CC3) timeout handler (called from 1 ms tick) |
| `0x6C` | `0x01B0` | `0x99324` | `TRAP 0x6C` | `0x0EEEF4` | `0xFC36` | `drv_trap6c_vss_sum` | Saturating 32-bit sum of last `0xF427` VSS periods (`0xF740:42`) |
| `0x6D` | `0x01B4` | `0x99328` | `TRAP 0x6D` | `0x0EE4A0` | `0xFBFA` | `ign_trap6d_coil_adapt` | 1 ms coil A/B primary current 32-sample window accumulator |
| `0x6E` | `0x01B8` | `0x9932C` | `TRAP 0x6E` | `0x0EED70` | `0xFC32` | `drv_trap6e_app_timeout` | 8.0 ms `APP1` PWM timeout handler (called from 1 ms tick) |
| `0x6F` | `0x01BC` | `0x99330` | `TRAP 0x6F` | `0x0EC4FE` | `0xFBEA` | `inj_trap6f_resched` | Dynamic 4-cyl injector pulse/angle rescheduler |
| `0x76` | `0x01D8` | `0x9934C` | `TRAP 0x76` | `0x0EFD94` | `0xFCA0` | `cam_in_trap76_pwm2_reload` | Intake VVT solenoid PWM2 period/duty reload (from `PWMIC`) |
| `0x77` | `0x01DC` | `0x99350` | `TRAP 0x77` | `0x0EFDC6` | `0xFCA2` | `cam_ex_trap77_pwm3_reload` | Exhaust VVT solenoid PWM3 period/duty reload (from `PWMIC`) |
| `0x78` | `0x01E0` | `0x99354` | `TRAP 0x78` | `0x0EF9E0` | `0xFC80` | `alt_trap78_pwm1_reload` | Smart Charge `ALT_COM` PWM1 period/duty reload (from `PWMIC`) |
| `0x7B` | `0x01EC` | `0x99360` | `TRAP 0x7B` | `0x0EF938` | `0xFC7A` | `thr_trap7b_pwm0_hbridge` | ETC throttle H-bridge direction (P7.0/P6.5) & `PW0` update |
| `0x7E` | `0x01F8` | `0x9936C` | `TRAP 0x7E` | `0x0EE016` | `0xFBFA` | `ign_trap7e_coil_diag` | 1 ms coil A/B primary overcurrent/open-circuit diagnostic |

> **C167 `EXTR #1` ESFR note:** Ghidra's decompiler misprints `EXTR #1` ESFR operands as their SFR aliases (`0xFF70` = `CC24IC`, not `S0EIC`; `0xFF6C` = `CC22IC`, not `S0TIC`; `0xFF84` = `CC29IC`, not `CC6IC`; `0xFE50` = `T7`, not `T0`; `0xFF60` = `CC16IC`, not `T2IC`; `0xFF76` = `CC27IC`, not `SSCEIC`; `0xFF78` = `CC28IC`, not `CC0IC`; `0xFF7C` = `T8IC`, not `CC2IC`). All assignments above are verified directly from C166 disassembly and `EXTR` prefixes.

---

## 3. Clock Tree & Timer Resolution (`fcpu = 24.000 MHz`)

Unlike Simtec 75 (where `T1 = fcpu/128 = 5.333 µs` and `T5 = fcpu/32 = 1.333 µs`), **SIM29 runs every timer faster by 2×–8×**, proven directly from `sys_isr_cc26_1ms` (`0x0EE992`) and crank/timer init `0x0E5DCC`:

| Timer | Init Control Reg | Prescaler | Frequency | Tick Resolution | 16-bit Overflow | Overflow Counter |
|---|---|---|---|---|---|---|
| **`T1`** (CAPCOM1) | `T01CON = 0x43xx` (`0x0EE9B2`) | `fcpu / 64` | 375.000 kHz | **2.6667 µs** (`8/3 µs`) | 174.763 ms | `0xF7C6` (`sys_isr_t1_ovf`) |
| **`T8`** (CAPCOM2) | `T78CON = 0x43xx` (`0x0EE9BE`) | `fcpu / 64` | 375.000 kHz | **2.6667 µs** (`8/3 µs`) | 174.763 ms | `0xF7C8` (`sys_isr_t8_ovf`) |
| **`T6`** (GPT2 down) | `T6CON = 0x0084` (`0x0E5E7E`) | `fcpu / 64` | 375.000 kHz | **2.6667 µs** (`8/3 µs`) | 174.763 ms | — (gap virtual tooth) |
| **`T4`** (GPT1 down) | `T4CON = 0x0083` (`0x0E5E22`) | `fcpu / 64` | 375.000 kHz | **2.6667 µs** (`8/3 µs`) | — | Reloaded `9` ticks (24 µs PEC blanking) |
| **`T5`** (GPT2 up) | `T5CON = 0xA000` (`0x0E5E72`) | `fcpu / 4` | 6.000 MHz | **0.1667 µs** (`1/6 µs`) | **10.9227 ms** | `0xF992` (`crk_isr_t5_stall`) |
| **`T0` / `T7`** | `T01CON`/`T78CON = xx0A` | External tooth | Crank edges | **10.0 °CA / tooth** | Reset at 72 | 1..72 over 720 °CA |

**Cross-proofs:**
1. **`CC26` 1 ms OS tick (`0x0EE99A`)**: `CC26 += 0x177` (**375 ticks** on `T8` = `375 / 375,000 s = 1.0000 ms` exact).
2. **RPM formula (`0x0CD060`)**: `v_rpm (0xD198) = 0x00ABA950 / v_crk_seg_period (0xF95A)` where `0x00ABA950 = 11,250,000 = 30 s/rev × 375,000 Hz` (vs `5,625,000` on Simtec 75 at `187.5 kHz`).
3. **500 rpm slow-crank threshold**: `0x4E2` = 1,250 T1 ticks/tooth (`3.333 ms` × 36 teeth = 120 ms/rev = **500.000 rpm**) and `0x57E4` = 22,500 T1 ticks/segment (`60.000 ms` per 180 °CA = **500.000 rpm**).
4. **30 rpm stall threshold**: `0x5161` = 20,833 T1 ticks/tooth (`55.555 ms` × 36 = 2.000 s/rev = **30.000 rpm**) and `0x5B8D8` = 375,000 T1 ticks/segment (`1,000.000 ms` per 180 °CA = **30.000 rpm**).
5. **T5 stall watchdog (`0x0EB29E`)**: `> 183` (`0xB7`) overflows unsynced/cam-only = `184 × 10.923 ms = 2.010 s` (matching Simtec 75's `23 × 87.38 ms = 2.010 s`); `> 5` overflows synced = `6 × 10.923 ms = 65.5 ms`.

---

## 4. Crank Wheel (36-1 Ford) & Dual Ti-VCT Cam Decoding

### 4.1 Hardware PEC Tooth-Capture Chain (`0x0E5DCC`)
Unlike Simtec 75's 18-word PEC ring, SIM29 uses a **3-PEC blanked stamp pipeline** for every crank falling edge on `P2.15`:
1. **`CC15` (`0xFE9E`)** captures `T1` on every crank edge; `CC15IC` (`0x7E` = **PEC6**) reloads `T4` (`0xFE44`) with `0xF996 = 9` ticks (24 µs blanking).
2. **`CRIC` (`0x7F` = PEC7)** copies the previous stamp `0xD50A -> 0xD508` (`v_crk_prev_stamp`), while GPT2 hardware latches `T5 -> CAPREL (0xFE4A)` for 0.167 µs misfire timing.
3. **`T4IC` (`0x79` = PEC1)** fires 24 µs later and copies `CC15 (0xFE9E) -> 0xD50A` (`v_crk_curr_stamp`).
4. Every ISR therefore obtains the latest validated tooth period as **`CC15 (0xFE9E) - 0xD508`** (checking `CC15` stability around the read and filtering `< 0x4C` against `v_crk_tooth_per_sh 0xF984`).

### 4.2 36-1 Sync & Gap Recognition (`0x0E9C80–0x0E9F42`)
| Parameter | Ford SIM29 (**36-1**, 10 °CA/tooth) | Opel Simtec 75 (**60-2**, 6 °CA/tooth) |
|---|---|---|
| Teeth per 720 °CA cycle | **72** (`0x48`) | 120 (`0x78`) |
| Phase A / Phase B start tooth (`T7`) | **1** (`0x90A30`) / **37** (`0x25`, `0x90AA2`) | 1 (`0x93558`) / 61 (`0x3D`, `0x93584`) |
| Good teeth before gap search | **5** (`R3 = 5` at `0x0E9C98`) | 7 (`0x9370F - 1`) |
| Noise floor (min tooth period) | `0x4C` = 76 T1 ticks (202.7 µs ≈ **8,224 rpm**) | 22 T1 ticks (117.3 µs ≈ 8,522 rpm) |
| Stall ceiling (max tooth / gap) | `0x5161` (55.56 ms) / `0xA2C2` (111.1 ms) = **30 rpm** | 6,250 ticks (33.3 ms ≈ 17 rpm) |
| Normal tooth ratio (`p·256 / (p1²/p2)`) | **`0x80..0x180`** (`0.50 .. 1.50`, nom. 1.00) | `0x80..0x200` (`0.50 .. 2.00`) |
| Gap ratio (`p·256 / (p1²/p2)`) | **`0x1B4..0x380`** (`1.703 .. 3.500`, nom. **2.00**) | `0x233..0x580` (`2.20 .. 5.50`, nom. 3.00) |
| Post-gap verification (teeth 1 & 37) | Gap ≥ `1.6875 × tooth_per` (`divlu #0x1B0`) | Gap check at teeth 1 & 61 |
| Phase decision at first gap (`0x0E9DF0`) | Last 2 intake cam samples (`R7 & 3`, P8.6): `0` → Phase B, `3` → Phase A, `1/2` → **reject & resync!** | Single intake cam level at first gap |

### 4.3 Complete 72-Tooth Action Table (`0x90A30` Phase A / `0x90AA2` Phase B)
| Teeth (Phase A / Phase B) | `r0` / `r1` Handler | Action |
|---|---|---|
| **1 / 37** | `0x0E9EC4` / `0x0EA6A0` | Post-gap ratio verify (`>= 1.6875×`), sync-recovery coil enable (`0xFD92.8/9`), gap-interpolated 30 °CA T5 period (`0xF9BE`), **OS event 5** (cam task) |
| **2, 20 / 38, 56** (every 180 °CA) | `0x0E9BC8` / `0x0EA276` | **Segment boundary:** 32-bit T1 segment period `0xF95A:5C`, slow (`500 rpm`) & stall (`30 rpm`) checks, swap MAF ADC bank `0xFD92.11`, advance `v_crk_seg_cyl 0xF566` (`0..3`), **OS event 14** (segment tasks) |
| **3 / 39** | `0x0E9BC8` / `0x0EA650` | 30 °CA T5 sub-segment `0xF9C0` (adds post-gap correction `0xF9B6`) |
| **6, 24 / 42, 60** | `0x0E9BC8` / `0x0EA60C` | 30 °CA T5 sub-segment `0xF9C2` |
| **9, 27 / 45, 63** (every 180 °CA) | `0x0E9BC8` / `0x0EA400` | Advance `v_crk_misf_cyl 0xF573`, compute `0xF9C4`, snapshot all **6 × 30 °CA T5 periods `0xF9BA..C4 -> 0xF9A6..B0`**, **OS event 15** (misfire detection!) |
| **12, 30 / 48, 66** (every 180 °CA) | `0x0E9BC8` / `0x0EA4A6` | **Ignition kick:** trigger `CC20` (`0xF542`) if coil state ≠ 0; T5 sub-segment `0xF9BA -> 0xF9B4`, **OS event 7** |
| **15, 33 / 51, 69** | `0x0E9BC8` / `0x0EA52C` | 30 °CA T5 sub-segment `0xF9BC` |
| **18 / 54** (every 360 °CA) | `0x0E9BC8` / `0x0EA570` | 30 °CA T5 sub-segment `0xF9BE` + **OS events 10 & 9** |
| **19 / 55** (every 360 °CA) | `0x0E9BC8` / `0x0EA748` | **OS event 6** |
| **21 / 57** | `0x0E9BC8` / `0x0EA5C8` | 30 °CA T5 sub-segment `0xF9C0` |
| **34 / 70** | `0x0E9F44` / `0x0EA086` | Arm `T6` with `1.5 × tooth_per` (gap entry guard) |
| **35 / 71** | `0x0E9F80` / `0x0EA8D2`/`886` | Enable `CC12/CC13/CC0` ISRs, latch pre-gap T5 `0xF9B8`, disable real tooth clocks `T0/T7`, set `0xFDD4.2` (in-gap), load `T6 = 1.0 × tooth_per` for virtual missing tooth |
| **36 / 72** (missing tooth) | `0x0EA006` / `0x0EA02A` | Re-enable real tooth clocks `T0/T7`, stop `T6`, clear `0xFDD4.2`; at **tooth 72 (`0x0EA02A`)** verify `T0 == T7`, zero both, wrap `R8 = 0x4A30` |

### 4.4 Dual Ti-VCT Cam ISRs (`CC22` Intake, `CC29` Exhaust)
- **`cam_in_isr_cc22` (`0x0EAA1C`, P8.6):** Measures intake cam edge on `T8` (`0xF96A/C`) and crank tooth `T0` (`1..72` -> `0xF567`, rising `0xF568`, falling `0xF569`), computes fine angle `v_cam_in_angle 0xF972 = tooth*16 + frac` (**0.625 °CA/LSB**). Also implements full **cam-only limp-home crank backup** (`0xFDA6.9`): uses cam edge tooth spacing `0xC27B/C` (mod 72) to synthesize virtual crank teeth via `T6` and fires `TRAP 0x60` (`0x0180`) + OS event 5 (`0xFD00.5`).
- **`cam_ex_isr_cc29` (`0x0EAF3A`, P7.5):** Measures exhaust cam edge on `T8` (`0xF97A/C`), shifts tooth by `+36 mod 72` (`0xF56A`), computes fine angle `v_cam_ex_angle 0xF97E` (**0.625 °CA/LSB**), sets edge flag `0xFDA6.3` and level `0xFDA6.4`.

---

## 5. Injection (4-Ch Sequential) & Ignition (2-Ch Wasted Spark)

Everything per cylinder runs in **firing order 1-3-4-2** (18 teeth = 180 °CA between consecutive cylinders on the 36-1 wheel):

| Firing Idx | Cylinder | Injector Channel & Pin | Inj Base Tooth (`CCx`) | Inj Guard (`CC25`) | Inj State / Cut Bit | Wasted-Spark Coil & Pin | Coil Base Tooth | Coil State / Cut Bits |
|---|---|---|---|---|---|---|---|---|
| **0** | **1** | **`CC5` (`0x0EB588`), P2.5** (active-low) | **63** (`0x3F`) | `39` (`0x27`) | `0xF557` / `0xFDD2.0` | **`CC12` (`0x0ED45A`), P2.12** (Coil A, active-high) | **53** (`0x35`) | `0xF53A` / `0xFDCC.8 \| 0xFDCE.0 \| 0xFD9E.3` |
| **1** | **3** | **`CC6` (`0x0EB8C0`), P2.6** (active-low) | **9** (`0x09`) | `57` (`0x39`) | `0xF558` / `0xFDD2.1` | **`CC13` (`0x0ED9DA`), P2.13** (Coil B, active-high) | **71** (`0x47`) | `0xF53B` / `0xFDCC.9 \| 0xFDCE.1 \| 0xFD9E.4` |
| **2** | **4** | **`CC1` (`0x0EBBF6`), P2.1** (active-low) | **27** (`0x1B`) | `3` (`0x03`) | `0xF559` / `0xFDD2.2` | **`CC12` (`0x0ED45A`), P2.12** (Coil A, active-high) | **17** (`0x11`) | `0xF53A` / *(same Coil A cuts)* |
| **3** | **2** | **`CC4` (`0x0EBF2C`), P2.4** (active-low) | **45** (`0x2D`) | `21` (`0x15`) | `0xF55A` / `0xFDD2.3` | **`CC13` (`0x0ED9DA`), P2.13** (Coil B, active-high) | **35** (`0x23`) | `0xF53B` / *(same Coil B cuts)* |

### 5.1 Injection Mechanics (`0x0EB588–0x0ED459`)
- **Pulse-width formula (`0x0EB640–0x0EB684`):** `pulse_T1 = ((v_inj_pulse_req 0xF8DC + 0xF8EA) * 0xF8E0) >> 12 + v_inj_dead_time 0xF8E8` (in 2.667 µs T1 ticks). Long cold-crank/prime pulses (`0xF8D8`/`0xF8DE`) split into chained `0xF000`-tick (163.8 ms) chunks using remaining-time slots `0xF900..0xF906`.
- **Two independent cut mechanisms:**
  1. **4-event rotating skip pattern (`0x0EB5EA`):** `v_inj_skip_rot 0xF8FC` rotates right through 4 bits (`8 -> 4 -> 2 -> 1 -> 8`) and ANDs with `0xF8FE` (latched from `v_inj_skip_pattern 0xF8FA`, fed by `0x0B7C06` via step table **`0x92E76` / `0xF5BF0`**: `x=[0..4] -> v=[0, 8, 10, 11, 15]` = strictly monotonic 0, 1, 2, 3, or 4 of 4 skipped! Compare Simtec 75's non-monotonic 8-event table `0x7194A`). Also gated by global inhibit `0xFDA2.9`.
  2. **Per-cylinder cut bitmask (`v_inj_cut_mask 0xFDD2.0..3`):** Checked in every injector ISR and in `inj_trap6f_resched` (`0x0EC4FE`); `0x0F` cuts all 4 cylinders (overrun / rev limiter / L2 safety reaction).
- **Dynamic mid-cycle rescheduling (`inj_trap6f_resched`, `0x0EC4FE`):** Called after quantity/angle changes (`0x0D3CA2`/`0x0D3CD2`); shortens currently-open pulses, fires make-up pulses if `0xF8DC - delivered > 0xF8DA`, or shifts unstarted tooth compares.

### 5.2 Wasted-Spark Ignition & Primary Current Diagnostics (`0x0ED45A–0x0EE62D`)
- **2-channel wasted spark vs Simtec 75 4-channel COP:** Ford's 1.6 Sigma uses a 4-tower wasted-spark coil pack; `CC12` (P2.12) toggles `0xFDA0.1` to alternate cyl 1 (`0xF534[0]`, base tooth 53) and cyl 4 (`0xF534[2]`, base tooth 17), while `CC13` (P2.13) toggles `0xFDA0.4` to alternate cyl 3 (`0xF534[1]`, base tooth 71) and cyl 2 (`0xF534[3]`, base tooth 35).
- **Dwell safety caps:** Dwell is capped at **`0x1200` (18 teeth = 180 °CA)** and **`0x493E` (18,750 T1 ticks = 50.000 ms)** (vs 30 teeth = 180 °CA and 100 ms on Simtec 75). `ign_isr_cc8_dwell_queue` (`0x0EDF8A`) runs a 2-entry sorted T1 abort queue (`0xF8A0`/`0xF8A4`) to guarantee no coil ever exceeds max dwell.
- **Repeat sparks (`0xFD9E.6`):** Up to `0xF52A` follow-up sparks with pause `0xF884`, dwell `0xF882`, within `0x57E4` ticks (60 ms) and angle window `0x1C + min(0xF529, 3)` teeth.
- **1 ms real-time primary current diagnostics (`ign_trap7e_coil_diag`, `0x0EE016`):** Samples ADC ch0 (`0xD4E0`) against overcurrent threshold `0xF894` (increments debounce `0xC28B`/`0xC28D` by `+127`, latches **immediate hardware coil cut `0xFDCE.0` / `0xFDCE.1`** at `>= 0x80`!) and open-circuit threshold `0xF892` (fault masks `0xF896..0xF89C`).
- **1 ms coil dwell current adaptation (`ign_trap6d_coil_adapt`, `0x0EE4A0`):** Accumulates 32 ADC ch0 (`0xD4E0`) samples within `[0xF8BC .. 0xF8BC+0xF8BE]` after dwell start for Coil A (`0xF8CE -> 0xC384/0xC386`) and Coil B (`0xF8D6 -> 0xC388/0xC38A`).

---

## 6. 1 ms Tick, SPI/SSC Arbiter, Dual VVT & Ford-Specific Peripherals

### 6.1 `sys_isr_cc26_1ms` (`0x0EE992`, 1.000 ms on `T8`)
Every 375 T8 ticks (1.000 ms exact), `sys_isr_cc26_1ms`:
1. Increments `v_sys_tick_1ms 0xC0B0` and `0xC100` (plus `0xE7E4` & ADC snapshot `0xE7D4`/`0xE7D3` when `0xFD96.11` set).
2. **Hot-wire MAF linearization & segment averaging:** Looks up 8-bit `ADC[3]` (`0xD4E6 >> 2`) in the 256-entry `u16` curve **`m_maf_curve_data` (`0xF0D26` via `0xF76A`)**, tracks min/max (`0xF768`/`0xF766`), and adds to double-buffered 180 °CA segment accumulators (`0xF76C:E / 0xF774` vs `0xF770:2 / 0xF776`, swapped by `0xFD92.11` at every segment boundary!).
3. Filters `ADC[11]` (`0xD4F6`, 8-sample avg `0xFB4E`, debounce flag `0xFD9E.2`) and `ADC[14]` (`0xD4FC`, 4-sample avg `0xFB50`), plus 32-bit threshold shift registers `0xF848..0xF856`.
4. Invokes 4 software TRAPs: `TRAP 0x7E` (coil diag), `TRAP 0x6D` (coil adapt), `TRAP 0x6B` (`ALT_MON` timeout if `T1 >= 0xF930`), `TRAP 0x6E` (`APP1` pedal PWM 8 ms timeout).
5. Runs two 5-state **O2 sensor pull-down diagnostic tests** (tables `0x90C5E` on P3.7 / `ADC 0xD4F4` and `0x90C68` on P3.6 / `ADC 0xD4F2`).
6. Re-arms 16-channel ADC continuous auto-scan (`ADCON = 0x2AF`, `0xFCE2 = 0xD4E0`, timestamp `0xF926 = T1`) and raises **OS event 12** (`0xFD00.12`).

### 6.2 SPI/SSC 8-Channel Priority Arbiter (`0x0EE62E–0x0EE991`, `0x90C2E/3E/4E`)
| Slot (`0xFDBC` bit) | Chip Select | Protocol / Peripheral |
|---|---|---|
| **Ch 0 (`b15`)** | `P6.7` (`0xFFCC.7`, active-low) | **Knock IC (TPIC8101/HIP9011):** 5 bytes `0xF4FD..0xF501` (`0x46, 0xE0|.., 0x00|.., 0x80|.., 0xC0|..`), byte-by-byte echo verify -> err `0xFDBC.7` |
| **Ch 1 (`b14`)** | `P3.3` (`0xFFC4.3`, active-low) | **External L3 Watchdog/Monitor Module (WDM Q/A):** 9-byte PEC4/PEC5 DMA (`0xE3E7` TX / `0xE3F0` RX), `SSCTIC=0x7D`, `SSCRIC=0x7C`, error pair `0xE7D9/A` (`+0x6D` complement) |
| **Ch 2 (`b13`)** | `P6.4` (`0xFFCC.4`, active-low) | **Smart Output-Driver IC:** 6-byte 4-bit cmd + 4-bit data (`0x90, 0x2x, 0x3x, 0x4x, 0x5x, 0xB0`, `0xF518..` / `0xF50B..`), driven by `CC16` (`0x0EF092`) |
| **Ch 4 (`b11`)** | `P6.3` (`0xFFCC.3`, active-low) | **2-byte SPI diagnostic IC:** sends `0x96, 0xFFFF`, reads `0xF526..0xF527` |
| **Ch 7 (`b8`)** | `P8.0` (`0xFFD4.0`, active-high) | **16-bit SPI peripheral (EEPROM / aux driver):** sends `0xFB4A` (+ optional `0xFB4C`), receives `0xFB48`, polls `P3.8` MISO busy |

### 6.3 Dual Ti-VCT Solenoids & Ford-Specific I/O
- **Dual 300 Hz Ti-VCT Solenoids:** `CC10` (P7.2, `0x0EFAC4`) + `PWM2` (`TRAP 0x76`, `0x0EFD94`, `PP2 = 0x4E1 = 1249` -> `375 kHz / 1250 = 300.0 Hz`) for **intake VVT**, and `CC11` (P7.3, `0x0EFC2C`) + `PWM3` (`TRAP 0x77`, `0x0EFDC6`, `300.0 Hz`) for **exhaust VVT**. Both use `CC10`/`CC11` for high-resolution kick/dither pulses before handing off seamlessly to hardware `PWM2`/`PWM3`.
- **Ford Hybrid Pedal (`APP1` PWM + `APP2` Analog):** `CC28` (P7.4, `0x0EECE4`) + `TRAP 0x6E` (`0x0EED70`, 8 ms timeout) decodes Ford's PWM accelerator pedal track (`10.14%..58.00%` duty -> `0..1023` in `0x0D0008`), paired against analog track `APP2` (`0xC94C`).
- **Ford Smart Charge Alternator:** `CC3` (P2.3, `0x0EB3EE`) + `TRAP 0x6B` (`0x0EB520`) measures 125 Hz `ALT_MON` (clamped `6.60–10.00 ms` in `0x09E576`); `PWM1` (`TRAP 0x78`, `0x0EF9E0`) drives `ALT_COM`.
- **ETC Throttle Body:** `PWM0` (`TRAP 0x7B`, `0x0EF938`) updates complementary H-bridge direction pins `P7.0` / `P6.5` and `PW0` (`0xF784`).
- **O2 Heaters, EVAP, Fan, VSS, Tach:** `CC18` (P8.2) & `CC23` (P8.7) run 8.0 Hz (`46,875` T8 ticks = 125 ms) O2 sensor heaters; `CC21` (P8.5) runs 16 Hz (`0xF18BB`) EVAP purge; `CC19` (P8.3) runs 100.0 Hz (`3,750` T8 ticks = 10 ms) cooling fan PWM; `CC17` (`PECC2=4`) captures VSS into an 8×32-bit T8 ring (`0xF744`); `CC7` (P2.7) outputs a 2-pulse/rev tachometer square wave (`+9` mod 72).

---

## 7. Calibration & Variant Comparison Highlights

| Cal / Map | Physical Addr | `7M51BBC` (Focus) | `8U1LAB` (Morgan) | `7U1LBA` (Caterham) | Role |
|---|---|---|---|---|---|
| `m_maf_curve_data` | `0xF0D26` (512 B) | 0..37,140 | Identical (0 diffs) | **383/512 bytes differ!** | 256-entry hot-wire MAF transfer curve sampled at 1 kHz in `sys_isr_cc26_1ms` (Caterham uses a different intake/MAF housing) |
| `m_inj_skip_mask` | `0x92E76` -> `0xF5BF0` | `[0, 8, 10, 11, 15]` | Identical | Identical | Monotonic 4-event skip mask (`0/4..4/4` skipped) vs Simtec 75's non-monotonic 8-event mask |
| `c_app1_pwm_min_edges` | `0xF190E` (1 B) | `0` | `0` | `0` | Min valid APP1 PWM edges before setting `0xFD94.6` in `drv_isr_cc28_app_pwm` |
| `0xF1E0E` (crank startup delay) | `0xF1E0E` (2 B) | `0` | `0` | `0` | Loaded into `0xF988` at crank start; `0` bypasses initial delay state |

---

## 8. Safety, Driveability & Open Questions

- **Safety & Protection:**
  - **Hard coil protection:** Dwell capped at 180 °CA and 50 ms (`0x493E`), enforced by `CC8` abort queue (`0x0EDF8A`) plus real-time 1 ms primary overcurrent shutdown (`0xFDCE.0/1` in `ign_trap7e_coil_diag`).
  - **Stricter cam-phase sync validation:** Unlike Simtec 75 (which samples intake cam once at the first gap), SIM29 requires **two consecutive identical intake cam readings** (`R7 & 3 == 0` or `3`) across the first 36-1 gap, rejecting ambiguous cam transitions during sync.
  - **Diagnostic reset traps (`TRAP 0x68/69/6A`):** Log complement-protected (`val - 0x6393`) reset counter pointers `0xC1FF` / `0xC1FC` / `0xC1FD` into `0xE7F4/6` before `WDTCON=0xFF00; SRVWDT; SRST` (counted at boot in `0x09A2AE`).
  - **Hardware trip latch (`CC14`):** 200 µs debounced falling edge on `P2.14` immediately kills `P7.7` in hardware ISR (`0x0EFDF8`).
- **Driveability:**
  - **RPM & MAF update rate:** Both `v_crk_seg_period` (`0xF95A`) and the 1 kHz linearized MAF sum (`0xF76C`/`0xF770`) latch once per 180 °CA segment (every 37.5 ms at 800 rpm, 15 ms at 2000 rpm). Misfire/roughness gets **6× finer resolution** (six 30 °CA T5 windows per segment at 0.167 µs resolution).
- **Open Questions:**
  - Exact physical actuator on `P7.6` (`io_isr_cc30_pwm`, `0x0EFA04`) and the high-current load switched by `P7.7` with fault feedback on `P2.14` (`io_isr_cc14_trip_latch`, `0x0EFDF8`).
  - Exact part number / role of the 2-byte SPI ch4 (`P6.3`, `0xF526`) and 16-bit SPI ch7 (`P8.0`, `0xFB4A`) peripherals.
