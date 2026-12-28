# 02 — 0x000180–0x09979A: startup, scheduler, OS, I/O drivers, CAN driver (+ program data region 0x90010–0x94000)

Status: every function entry in the range has a name (plus 3 gap functions and the ISR entry points outside the range). Scheduler, time
base, task table, ISR/vector map, watchdog and reset path are done. Deeper work open on the crank/ISR code that lives
outside the range (0x9C000–0xA2700, no Ghidra functions there yet).

## 0. Quick answer: time base and the rate of the torque functions

- **Hardware tick is 1 ms**: CC26 compare interrupt on T8 (`sys_tick_isr` 0xA1AC8, vector 0x3A, ILVL 6). T1 and T8 run at
  fcpu/128 = 5.333 µs/tick (24 MHz). The ISR adds 187 to CC26 three times and 188 once (`0xF984 & 3`), 749 ticks per
  4 ms, so one tick is 0.9987 ms (1 ms within 0.13 %).
- **Scheduler tick is 5 ms**: the ISR divides by 5 (`0xCED3`) and sets `0xFD96.13`. `sys_scheduler` then divides further:
  `0xCED4` /2 gives **10 ms**, `0xCED5` /20 gives **100 ms**, `0xF990` /200 gives **1 s**. All three dividers count 5 ms ticks.
- **Watchdog**: `WDTCON = 0xEA01` + `SRVWDT` in the 10 ms slot of the scheduler. WDTREL 0xEA, fcpu/128, so the timeout is
  (0x10000−0xEA00)·128/24 MHz = **30 ms**. One missed 10 ms slot is tolerated, three are not.
- **Tasks are cooperative** (run to completion, only ISRs preempt). Each slot pushes task ids into three FIFO run queues
  (Q1 `0xCE13`, Q2 `0xCE53`, Q3 `0xCE93`, 64 entries each). After every task the scheduler goes back to the top: 5 ms
  tick check → pending event tasks (`0xFDF4`, highest bit first) → one task from Q1 → else one from Q2 → else one from Q3
  → else idle hook (`0dbb10`, flash CRC step) and idle counter `0xF98C` (CPU load `0xF98E`).
- **Segment tasks**: the crank angle ISR (CC24, `0x9CB2C`) raises event bit 14 once per cylinder segment (180 °CA on this
  4-cylinder, i.e. 2 per revolution; period = 30000/rpm ms: 37.5 ms at 800 rpm, 15 ms at 2000, 5 ms at 6000). The event
  task `0d5812` then queues the crank-synchronous tasks. The ISR also raises it once when it detects a stall (sync lost).

| function | task | how it is scheduled | rate → "one pass" = |
|---|---|---|---|
| `tq_pedal_demand` 0d0814 | 0x81 (`0ce720`) | 10 ms slot, Q2, only after app init (`0xFDC6.3`) | **10 ms** |
| `tq_antistall_floor` 0d0a98 | 0x82 (`0ce772`) | 10 ms slot, Q2, app | **10 ms** (its own every-4th-pass branch = 40 ms) |
| `tq_loadchange_damping` 0d1538 | 0x83 (`0ce790`) | 10 ms slot, Q2, app | **10 ms** |
| `eng_state_machine` 0d997c | 0x15 (`eng_segment_task` 0d5cb0) | segment task, Q1, but only when `0xFD28.11` is set; task 0x3E (`0acf94`, 10 ms, Q1) sets it and 0d5cb0 clears it | **first segment after each 10 ms tick**: max(10 ms, segment period), jitter of one segment. 37.5 ms at 800 rpm, 30 ms at 1000, 15 ms at 2000, ~10 ms (7.5/15 alternating) above 3000 rpm |

The whole torque chain runs as tasks 0x80…0x88 in this order, all queued together into Q2 every 10 ms (after the Q1 tasks of
the same slot): 0x80 `0ce70e` (idle target) → 0x81 pedal demand → 0x82 losses/anti-stall floor → 0x83 coordinator +
load-change damping → 0x84 → 0x85 → 0x86 (`thr_setpoint_task`, `tq_to_air_and_spark`, anti-jerk) → 0x87 → 0x88. So the
pedal-to-throttle-setpoint path is a single 10 ms pass with no extra task delay. 0x89–0x8B are the 100 ms part,
0x8C/0x8D (`tq_cyl_cut_eff`) the per-segment part.

## 1. Modules found

| span | module | notes |
|---|---|---|
| `0x00180–0x001A4` | boot-block TRAP vector slots | not in the image. TRAP 0x60/0x67/0x68/0x69 vectors resolve through the mirror table at 0x90210 (see §6). Ghidra functions at 0x180/0x19C/0x1A0/0x1A4 are bogus. |
| `0x90010–0x93FFF` | program data region | header/CRC record, ids, vector mirror, boot entry table, ROM-test list, CRC tables, level-2 monitor map descriptors, calibration pointer tables, map descriptors, soft-timer/task/event tables, SPI/ADC/ign tables (§5) |
| `094000–0941FD` | ADC driver | init (PEC2 auto-scan to 0xF9AC), stop, external 8:1 mux stepping (latch 0xA000) |
| `0941E8–09428A` | supply/KL15 | KL15 debounce init, U_batt evaluation, boot wait for KL15 |
| `0942C8–0943E2` | crank/cam capture HW | CAPCOM/GPT setup for the 60-2 wheel and cam inputs, TRAP 0x60 to reset the angle ISR |
| `094404–095BDE` | SPI smart low-side driver chips A and B | two clone driver files (init, frame build/decode, diag decode, config readback) |
| `095BE0–095BF4` | CC10 capture (P2.10) | |
| `095C02–095ED8` | ignition HW (CC4–7) | init/off, test pulse, force-off (gap function 095e76) |
| `095EDA–0961E6` | injection HW (CC0–3) | init/off, injector open-time delta (fuel used), test pulse, force injector closed/open (diag device control) |
| `096252–0964B4` | ports, SPI arbitration | digital input sampling, safe port state, SSC init/stop |
| `096538–096634` | time base | 1 ms tick start/stop, T1/T8 init/stop, 32-bit timestamp read, elapsed µs (gap 0965ac) |
| `096668–09792E` | OS: scheduler | main loop, dividers, soft timers, empty task, stack-usage check |
| `09796C–097F1E` | startup / shutdown | `sys_main` (C main from the boot block), HW resume/shutdown, memory probe, PWM init/stop, empty hooks |
| `097F20–0981A4` | output driver cyclic + sync manager | smart-driver refresh and fault latch, crank sync state machine |
| `0981A4–09979A` (→0997CC) | CAN driver + ISO-TP | API, event task, ISO 15765-2 transport layer, controller driver, 500 kbit/s HW init |

The range ends inside the CAN module (0997ae/0997ca/099822 belong to it but are in the next range).

## 2. Scheduler task table (task id → function → rate)

Tables (code pointers `(offset16, segment16)`): 5 ms soft timer callbacks 0x92DD8 (1), 10 ms 0x92DDC (26), 100 ms 0x92E44
(35), 1 s 0x92ED0 (10), **task table 0x92EF8 (ids 0x00–0x8F)**, event table 0x93138 (11, index = 15 − event bit).
"app" = queued only when `0xFDC6.3` (application init done, set at the end of task 0x1B `0dcd76`).
"after startup delay" = `0xCC60` (20 × 10 ms with KL15 on, or until `0d53fa` says so) has reached 0.
Queue order within a slot is the row order of the scheduler code, i.e. 10 ms: Q1 0x22, [0x32], 0x1F, 0x3D, 0x43, 0x3E,
[app: 0x0F, 0x70, 0x2B, 0x62, 0x2A, 0x33, 0x45], 0x5F, 0x5E, 0x5D; Q2 [0x57], [app: 0x80–0x88, 0x31, 0x30, 0x4E, 0x4F,
0x13, (0x23), 0x24, 0x63, 0x77], 0x60, 0x72, 0x73; Q3 0x68, 0x69.

| id | entry | name | scheduled | callees (first 6, address order) |
|---|---|---|---|---|
| 0x00 | 0c6656 | `FUN_0c6656` | segment Q1 | lib_map1d_u16_x16, lib_div_u32_u16_rnd_sat, FUN_0c67a2 |
| 0x01 | 0c673c | `FUN_0c673c` | segment Q1 |  |
| 0x02 | 0dbc5e | `FUN_0dbc5e` | segment Q1 | lib_map1d_u8_x8, lib_map1d_u16_x8, lib_add_sat_s8, lib_add_u8_s8_sat_u8, lib_add_sat_u16, lib_min_u16 |
| 0x03 | 0dc0f0 | `FUN_0dc0f0` | segment Q1 | lib_step1d_u8_x8, lib_step2d_u8_x8y8, lib_add_sat_s8, lib_add_u8_s8_sat_u8, diag_devctl_abort_e3 |
| 0x04 | 0d87f6 | `FUN_0d87f6` | 100 ms Q2 app |  |
| 0x05 | 0c407a | `FUN_0c407a` | on demand from 0c3fe2, 0c4300 (100 ms timer 3) | lib_axis_set_a_u8, lib_axis_set_b_u8, lib_axis_set_a_u16, lib_split1d_u16, lib_split2d_u8, lib_add_u8_s8_sat_u8 |
| 0x06 | 0d7a80 | `FUN_0d7a80` | 5 ms Q2 |  |
| 0x07 | 0c3652 | `FUN_0c3652` | 1 s Q2 app | lib_sub_sat_u16, obd_fault_report_deb |
| 0x08 | 0d53d8 | `fuel_pump_on_count` | on demand from 0d53a2 (10 ms timer 2) |  |
| 0x09 | 0d44ee | `drv_speed_filter` | 1 s Q3 app | lib_lerp_u16, lib_absdiff_u8 |
| 0x0A | 0d5d46 | `FUN_0d5d46` | segment Q2, segment 0 only (per 720 deg) |  |
| 0x0B | 0d5f32 | `FUN_0d5f32` | segment Q1 if fd3a.9=0 | sys_trapvec_67, lib_axis_set_a_u8, lib_axis_set_b_u8, lib_axis_set_a_u16, lib_split1d_u8, lib_split1d_u16 |
| 0x0C | 0d636c | `FUN_0d636c` | 100 ms Q3 app | lib_map1d_u16_x16, lib_add_sat_u16, lib_add_u16_s16_sat_u16, lib_max_u16, lib_sub_u16_sat_s16, lib_sub_sat_u16 |
| 0x0D | 0b9c22 | `FUN_0b9c22` | segment Q1 | lib_split2d_step_u16, lib_axis_idx_a_u8, lib_axis_idx_b_u8, lib_lerp_u16, obd_fault_report_deb, obd_fault_report |
| 0x0E | 0d4ddc | `sys_task_stub_0d4ddc` | (not queued: unused?) |  |
| 0x0F | 0affe2 | `FUN_0affe2` | 10 ms Q1 app |  |
| 0x10 | 0d4de0 | `sys_task_stub_0d4de0` | 100 ms Q3 app |  |
| 0x11 | 0aca7c | `FUN_0aca7c` | 100 ms Q2 app | lib_add_sat_u16, lib_lerp_u16, lib_mul_u16_shr16, lib_absdiff_u16 |
| 0x12 | 0ab838 | `FUN_0ab838` | 100 ms Q2 app | FUN_0ab854, FUN_0aba92, FUN_0abc5e, FUN_0ac250, FUN_0ac2e4 |
| 0x13 | 0b2ed2 | `evap_purge_task` | 10 ms Q2 app | FUN_0ac646, evap_purge_flow_calc |
| 0x14 | 0b2ee2 | `evap_purge_devctl` | 100 ms Q2 app | lib_bitset_u32, diag_devctl_abort_e3 |
| 0x15 | 0d5cb0 | `eng_segment_task` | segment Q1 | FUN_0aacec, FUN_0b1300, FUN_0c2fc4, FUN_0cf8a6, sens_cadb_filter, eng_pedal_state_flags |
| 0x16 | 0d5d02 | `FUN_0d5d02` | segment Q1 | drv_clutch_soft_detect, FUN_0c9210, FUN_0d655a |
| 0x17 | 0d5d38 | `FUN_0d5d38` | segment Q1 | FUN_0a9e84, FUN_0baece, FUN_0cab9e |
| 0x18 | 0d4786 | `fuel_transient_comp` | segment Q1 | lib_axis_set_a_u8, lib_axis_set_b_u8, lib_axis_set_a_u16, lib_split1d_u8, lib_split1d_u16, lib_split2d_u8 |
| 0x19 | 0b4cfa | `obd_o2_release_task` | 100 ms Q2 app | obd_o2_release_front, obd_o2_release_rear |
| 0x1A | 0c48ba | `FUN_0c48ba` | 100 ms Q1 app | lib_add_sat_u16, lib_mul_u16_shr16 |
| 0x1B | 0dcd76 | `FUN_0dcd76` | once at init (main) | lib_axis_set_a_u8, lib_split1d_u16, lib_sub_sat_u8, mon_init, FUN_0a8c00, FUN_0a9af2 |
| 0x1C | 0cf418 | `FUN_0cf418` | 100 ms Q3 app | lib_axis_set_a_u8, lib_axis_set_b_u8, lib_split1d_u16, lib_split2d_u8, lib_split1d_step_u16, lib_axis_idx_a_u8 |
| 0x1D | 0c8544 | `FUN_0c8544` | on demand from 0c850c (1 s timer 1) |  |
| 0x1E | 0c7e00 | `FUN_0c7e00` | on demand from 0c7e7e (10 ms timer 4) |  |
| 0x1F | 0d5062 | `sys_battery_voltage_task` | 10 ms Q1 | lib_axis_set_a_u8, lib_split1d_u8, lib_split1d_u16, lib_add_u16_s16_sat_u16, io_switch_inputs_debounce, obd_monitor_inhibit |
| 0x20 | 0d5170 | `obd_config_fault_46` | 100 ms Q3 app | obd_blink_timers_dec, obd_fault_report, obd_dtc_clear, sys_slot_dispatch, io_p8_2_rpm_switch |
| 0x21 | 0d5234 | `sys_start_conditions` | 1 s Q3 app | lib_step1d_u16_x8, lib_add_sat_u16, lib_mul_sat_u16, lib_sub_sat_u16, FUN_0c4cf2, FUN_0c5c16 |
| 0x22 | 0d5040 | `sys_flags_fd90_update` | 10 ms Q1; also once at init (main) | io_dig_inputs_sample, io_odrv_cyclic, crk_sync_mgr |
| 0x23 | 0c66ac | `FUN_0c66ac` | 10 ms Q2 app, only while no crank signal (fd8c.6=0) | FUN_0c6656 |
| 0x24 | 0c682a | `FUN_0c682a` | 10 ms Q2 app | lib_add_u16_s16_sat_s16, lib_sub_sat_u16, obd_fault_report_deb, obd_fault_get_symptom, obd_fault_get_entry_ptr |
| 0x25 | 0d7b38 | `FUN_0d7b38` | on demand from 0d7a80 (task 0x06) | FUN_0c378c, FUN_0c386a, FUN_0c39ac, FUN_0d761a, FUN_0d76f2, FUN_0d882a |
| 0x26 | 0d7b62 | `FUN_0d7b62` | on demand from 0d7a80 (task 0x06) | FUN_0c2a00, FUN_0c2b8a, FUN_0c3510, FUN_0c35e6, FUN_0c36f8, FUN_0c9966 |
| 0x27 | 0c441c | `FUN_0c441c` | on demand from 0c4336, 0c46b0 (1 s timer 2) | lib_axis_set_a_u8, lib_axis_set_b_u8, lib_split2d_u8, lib_add_u8_s8_sat_u8, lib_add_sat_u8, lib_div_shl8_sat_u8 |
| 0x28 | 0d8dc8 | `FUN_0d8dc8` | 100 ms Q1 app |  |
| 0x29 | 097fb8 | `crk_sync_mgr` | segment Q1 if fdbe.0 and no 10 ms slot since last (fd96.7=0); also 10 ms via 0x22 | sys_trapvec_68, sys_trapvec_69, io_ubatt_eval, crk_capture_init, crk_capture_stop, ign_hw_init |
| 0x2A | 0b338e | `cru_task` | 10 ms Q1 app | lib_sub_u16_sat_s16, cru_cancel_conditions, cru_deviation_cancel, cru_status_devctl, cru_speed_controller, cru_state_machine |
| 0x2B | 0d410c | `drv_speed_gear_calc` | 10 ms Q1 app | lib_step1d_u8_x16, lib_add_sat_u32, lib_lerp_u16, lib_div_u32_u16_rnd_sat, lib_muldiv_u16_rnd_sat, lib_div_u32_u16_rnd_u32 |
| 0x2C | 0d451c | `drv_speed_sensor_check` | 1 s Q3 app | obd_fault_report_deb, obd_fault_report, FUN_0dfe46 |
| 0x2D | 0b7a94 | `FUN_0b7a94` | 100 ms Q2 app | lib_axis_set_a_u8, lib_split1d_u16, lib_map1d_u16_x16, lib_lerp_u16, lib_absdiff_u16, obd_fault_symptom_flags |
| 0x2E | 0db852 | `FUN_0db852` | 100 ms Q2 app | obd_fault_report_deb, obd_fault_report, obd_fault_get_symptom |
| 0x2F | 0db7a6 | `FUN_0db7a6` | 1 s Q3 app | lib_add_sat_u8, obd_fault_report, obd_dtc_clear |
| 0x30 | 0db782 | `FUN_0db782` | 10 ms Q2 app |  |
| 0x31 | 0af176 | `FUN_0af176` | 10 ms Q2 app | FUN_0af322, obd_fault_report |
| 0x32 | 099b88 | `FUN_099b88` | 10 ms Q1 after startup delay | FUN_099a56, FUN_099a6a, FUN_099ae6, FUN_09a2fa, FUN_09a35c, FUN_09a388 |
| 0x33 | 0af5b2 | `FUN_0af5b2` | 10 ms Q1 app | lib_map1d_u8_x8, lib_add_u16_s16_sat_u16, lib_add_sat_u32, lib_lerp_s16, lib_lerp_u16, lib_div_u32_u16_rnd_sat |
| 0x34 | 0aeefe | `FUN_0aeefe` | 100 ms Q3 app | lib_map2d_u16_x8y16, lib_add_u16_s16_sat_u16, FUN_0aef42 |
| 0x35 | 0b697a | `obd_blink_task` | on demand from 0b6940 (10 ms timer 12) | obd_blink_step, obd_blink_start |
| 0x36 | 0b3082 | `crk_cam_monitor` | segment Q1, segments 1/3 | crk_sensor_monitor, cam_in_monitor, cam_fault_summary, diag_adapt_value_store |
| 0x37 | 0b309e | `cam_ex_monitor_task` | segment Q1, segments 0/2 (cadd) | cam_ex_monitor, cam_fault_summary |
| 0x38 | 0b304a | `crk_fault_heal_check` | on demand from 0b3018 (10 ms timer 22) | obd_fault_get_symptom, obd_fault_heal |
| 0x39 | 0d54d4 | `obd_lamp_ctrl` | on demand from 0d5634 (10 ms timer 8) | lib_bitset_u32, diag_devctl_abort_e3, FUN_0b77d6, diag_devctl_stop_all |
| 0x3A | 0db6f0 | `FUN_0db6f0` | on demand from 0db732 (100 ms timer 9) | obd_fault_report_deb |
| 0x3B | 0daed8 | `FUN_0daed8` | on demand from 0db2d2 (100 ms timer 13) | cool_fan_faults_heal, obd_fault_report_deb, obd_fault_get_entry_ptr, FUN_0ce1d8, FUN_0da6cc, FUN_0da74a |
| 0x3C | 0db28c | `FUN_0db28c` | on demand from 0db2d2 (100 ms timer 13) | obd_fault_report_deb, obd_fault_report |
| 0x3D | 0cddb0 | `FUN_0cddb0` | 10 ms Q1 | lib_add_sat_u16, lib_div_shl8_sat_u8, lib_absdiff_u16, lib_sub_sat_u16, FUN_0cdf7e |
| 0x3E | 0acf94 | `FUN_0acf94` | 10 ms Q1 | lib_split1d_step_u8, lib_axis_idx_a_u16, lib_absdiff_u8, tq_idle_exit_check |
| 0x3F | 0ad024 | `FUN_0ad024` | segment Q1 | lib_avg_u16, lib_clamp_u16, lib_mul_u16_shrn_sat, lib_sub_sat_u16 |
| 0x40 | 0ce0b4 | `FUN_0ce0b4` | on demand from 0ce07a (10 ms timer 9) | lib_map1d_u16_x16, lib_add_sat_u8, lib_sub_sat_u8, lib_absdiff_u16, obd_fault_report_deb |
| 0x41 | 0caa78 | `FUN_0caa78` | 100 ms Q2 app | lib_add3_sat_s16, lib_lerp_s16, lib_muldiv_u16_s16_u16_rnd_sat, obd_fault_report_deb |
| 0x42 | 0d540a | `sys_call_0c7b78` | 5 ms Q1 | FUN_0c7b78 |
| 0x43 | 0d5410 | `sys_call_group_5410` | 10 ms Q1 | thr_limp_level, FUN_0bff44, FUN_0c7a84, FUN_0cfb1e |
| 0x44 | 0d5422 | `sys_call_ca774_ca8f0` | 1 s Q1 | FUN_0ca774, FUN_0ca8f0 |
| 0x45 | 0b67f2 | `fuel_cons_integrate` | 10 ms Q1 app | inj_time_acc_delta, lib_axis_set_a_u16, lib_split1d_u16, lib_div_u32_u16_rnd_u32, lib_mul_u16_shrn_sat |
| 0x46 | 0d57ec | `air_intake_switch_task` | 100 ms Q3 app | air_intake_switch, FUN_0d6a18 |
| 0x47 | 0ce92a | `FUN_0ce92a` | 100 ms Q3 app | lib_map1d_u8_x8, lib_map1d_u16_x16, lib_map2d_u8_x16y16, lib_map2d_u16_x8y8, lib_map2d_u16_x16y16, lib_step1d_u8_x8 |
| 0x48 | 0993fa | `can_isotp_send_cf` | on demand from 0993c8 (5 ms soft timer 0) | can_drv_process |
| 0x49 | 0b76d4 | `obd_fault_count_stable` | 100 ms Q2 app |  |
| 0x4A | 0994d4 | `can_isotp_timeout_task` | on demand from 0994a2 (10 ms soft timer 11) | can_isotp_reset |
| 0x4B | 0ad75c | `FUN_0ad75c` | on demand from 0ad684 (task 0x72), 0ad72a (10 ms timer 21) | can_api_request |
| 0x4C | 0df9e4 | `FUN_0df9e4` | 1 s Q3 |  |
| 0x4D | 0b74d2 | `obd_fault_delay_dec` | 100 ms Q3 app |  |
| 0x4E | 0aeff6 | `FUN_0aeff6` | 10 ms Q2 app | lib_add_sat_u8, lib_muldiv_u16_rnd_sat, obd_fault_report_deb, obd_dtc_clear |
| 0x4F | 0ae5f2 | `FUN_0ae5f2` | 10 ms Q2 app | lib_axis_set_a_u8, lib_split1d_u8, lib_map2d_u16_x8y16, lib_mul_u16_shr16_dup, lib_u16_to_u8_sat, lib_sub_sat_u8 |
| 0x50 | 0aef8c | `FUN_0aef8c` | 100 ms Q2 app |  |
| 0x51 | 0b623a | `cool_fan_ctrl` | 100 ms Q3 app | lib_step1d_u8_x8, lib_step1d_u8_x16, lib_step2d_u8_x8y8, lib_step2d_u16_x8y8, lib_min_u16, lib_sub_s8_u8_sat_s8 |
| 0x52 | 0e0c22 | `FUN_0e0c22` | (not queued: unused?) |  |
| 0x53 | 09b190 | `FUN_09b190` | on demand from 09b138, 09b190 (self) | FUN_0e0a30, FUN_0e0b2a |
| 0x54 | 0db5be | `FUN_0db5be` | on demand from 0db586 (100 ms timer 12) | obd_fault_report_deb |
| 0x55 | 0b1b80 | `FUN_0b1b80` | on demand from 0b1b1a (10 ms timer 15), 0b1ea4 | can_api_request |
| 0x56 | 0b1c30 | `FUN_0b1c30` | on demand from 0b1bec (10 ms timer 16) | can_api_request, FUN_0b1b1a |
| 0x57 | 09aada | `FUN_09aada` | 10 ms Q2 after startup delay | FUN_09a2fa, FUN_09ace2 |
| 0x58 | 0a644c | `mon_task` | 10 ms Q1 after startup delay | mon_ped2_compare, mon_reaction_eval, mon_load_plaus_check, mon_limp_rpm_check, mon_rpm_check, mon_pedal_check |
| 0x59 | 0c7344 | `FUN_0c7344` | on demand from 099b88 (task 0x32) | FUN_0c738a, FUN_0c7516, FUN_0c76ba, FUN_0c7858, FUN_0c78d2, FUN_0c7910 |
| 0x5A | 0ce2e8 | `FUN_0ce2e8` | 100 ms Q1 app | FUN_099a4c |
| 0x5B | 0c4a38 | `FUN_0c4a38` | segment Q1 | lib_axis_set_a_u8, lib_split1d_u8, lib_lerp_u16, lib_muldiv_u16_rnd_sat, lib_mul_u16_u8_shr8, lib_mul_u16_shrn_sat_b |
| 0x5C | 0c46f6 | `FUN_0c46f6` | segment Q1 | lib_muldiv_u16_rnd_sat, lib_div_u32_u16_rnd_u32, lib_mul_u32_u16_sat, lib_sub_sat_u32 |
| 0x5D | 0981bc | `can_rx_timeout_tick` | 10 ms Q1 | can_api_request |
| 0x5E | 0b0066 | `FUN_0b0066` | 10 ms Q1 | FUN_0b008e |
| 0x5F | 0b015c | `FUN_0b015c` | 10 ms Q1 | lib_mul_u8_shr7_sat, lib_absdiff_u8, lib_absdiff_u16, obd_fault_symptom_flags, FUN_0cc570 |
| 0x60 | 0b22c6 | `can_lostcomm_monitor` | 10 ms Q2 | FUN_0b0c06, FUN_0b0f98, obd_fault_report_deb, obd_fault_report, obd_dtc_clear |
| 0x61 | 0b008e | `FUN_0b008e` | on demand from 0b008e (self, task 0x61) | can_api_request, sys_call_far_r4r5 |
| 0x62 | 0cb38c | `FUN_0cb38c` | 10 ms Q1 app | lib_map1d_u16_x8, lib_lerp_u16, lib_div_shl16_rnd_sat, lib_div_u32_u16_rnd_sat, lib_muldiv_u16_rnd_sat, lib_div_u32_u16_rnd_u32 |
| 0x63 | 0cac50 | `FUN_0cac50` | 10 ms Q2 app | lib_axis_set_a_u8, lib_split1d_u8 |
| 0x64 | 0caca2 | `FUN_0caca2` | 100 ms Q3 app |  |
| 0x65 | 0a8ca8 | `FUN_0a8ca8` | on demand from 0a97e2 (event bit 11) | FUN_0a9982, FUN_0a99c4, FUN_0a99f0, FUN_0a9a64, FUN_0a9a90, FUN_0a9aa6 |
| 0x66 | 09c3dc | `FUN_09c3dc` | on demand from 0a8c00, 0a8ca8 | FUN_09c0c0 |
| 0x67 | 0a98e0 | `FUN_0a98e0` | segment Q1 | FUN_0a9850 |
| 0x68 | 0a98fc | `FUN_0a98fc` | 10 ms Q3 | FUN_0a9850 |
| 0x69 | 0a9910 | `FUN_0a9910` | 10 ms Q3 | FUN_09c3f6 |
| 0x6A | 0a995a | `FUN_0a995a` | on demand from 0a97e2 (event bit 11) | FUN_0a9850 |
| 0x6B | 0bff20 | `FUN_0bff20` | 100 ms Q3 app |  |
| 0x6C | 0cf9a8 | `FUN_0cf9a8` | 1 s Q3 app | lib_axis_set_a_u8, lib_axis_set_b_u8, lib_split1d_u8, lib_split1d_u16, lib_split2d_u16, lib_add_sat_s16 |
| 0x6D | 0cba82 | `FUN_0cba82` | 1 s Q3 app if fd74.14 | lib_map1d_u8_x8, lib_add_sat_u16, lib_mul_u8_shr8, lib_mul_u16_shr8_sat, lib_sub_sat_u16, FUN_0c3b70 |
| 0x6E | 0c3c64 | `FUN_0c3c64` | 100 ms Q3 app if fd74.13 |  |
| 0x6F | 0b4fa6 | `io_gen_lamp_check` | on demand from 0b5022 (10 ms timer 23) | obd_fault_report_deb, obd_fault_get_symptom |
| 0x70 | 0ce35c | `FUN_0ce35c` | 10 ms Q1 app | lib_axis_set_a_u8, lib_split1d_u8, lib_split1d_u16, lib_map1d_u16_x8, lib_bitset_u32, diag_devctl_abort_e3 |
| 0x71 | 0b2c34 | `crk_highrpm_alternate` | segment Q1 |  |
| 0x72 | 0ad684 | `FUN_0ad684` | 10 ms Q2 |  |
| 0x73 | 0ad2c8 | `FUN_0ad2c8` | 10 ms Q2 | can_api_request, FUN_0ad206, FUN_0ad60e, FUN_0ad75c |
| 0x74 | 0d90fc | `FUN_0d90fc` | on demand from 0ad684 (task 0x72) | obd_fault_find_slot, obd_fault_get_status, obd_fault_get_symptom, FUN_0d90ea, FUN_0d9716 |
| 0x75 | 0b8d00 | `FUN_0b8d00` | on demand from 0ad684 (task 0x72) | lib_sub_sat_u8, FUN_0cc570 |
| 0x76 | 0c885c | `FUN_0c885c` | 100 ms Q3 app | lib_map1d_u8_x8, lib_step1d_u8_x8, lib_add_sat_u16, lib_lerp_u16, lib_div_u32_u16_rnd_sat, lib_sub_sat_u16 |
| 0x77 | 0c0ba2 | `FUN_0c0ba2` | 10 ms Q2 app | FUN_0c070e |
| 0x78 | 0c0bdc | `FUN_0c0bdc` | 100 ms Q2 app | FUN_0be6ec, FUN_0be89a, FUN_0be9fa, FUN_0bf624, FUN_0bfbde, FUN_0c0924 |
| 0x79 | 0bfbde | `FUN_0bfbde` | 100 ms Q2 app |  |
| 0x7A | 0c0b90 | `FUN_0c0b90` | 1 s Q3 app | FUN_0ab450, FUN_0be5d2, FUN_0bf636, FUN_0c1cdc |
| 0x7B | 0c0c40 | `FUN_0c0c40` | segment Q2, segments 1/3 | lib_step1d_u8_x8, lib_div_u32_u16_rnd_sat, lib_mul_u32_u16_sat, FUN_0aa748, FUN_0aa932, FUN_0aa98c |
| 0x7C | 0c0d56 | `FUN_0c0d56` | on demand from 0bfc0e (event bit 6), 0c0c40 (task 0x7b) | FUN_0aa368, FUN_0aa464, FUN_0aa7be, FUN_0bc4b0, FUN_0bcb90, FUN_0bd52a |
| 0x7D | 0c0db4 | `FUN_0c0db4` | on demand from 0bfc74 (event bit 5), 0c0c40 (task 0x7b) | FUN_0aa368, FUN_0aa464, FUN_0aa7be, FUN_0bc4b0, FUN_0bcb90, FUN_0bd52a |
| 0x7E | 0bf8f4 | `FUN_0bf8f4` | on demand from 0bfc0e (event bit 6) | lib_add_u16_s16_sat_u16, lib_u16_to_u8_sat |
| 0x7F | 0bf9ba | `FUN_0bf9ba` | on demand from 0bfc74 (event bit 5) | lib_add_u16_s16_sat_u16, lib_u16_to_u8_sat |
| 0x80 | 0ce70e | `FUN_0ce70e` | 10 ms Q2 app | FUN_0bbd96, FUN_0bc00a, idle_target_rpm, FUN_0c8390 |
| 0x81 | 0ce720 | `FUN_0ce720` | 10 ms Q2 app | FUN_0ab298, drv_flare_detect, FUN_0bb506, FUN_0bb8d2, FUN_0c0c3a, FUN_0c4cc8 |
| 0x82 | 0ce772 | `FUN_0ce772` | 10 ms Q2 app | misf_warmup_blend, FUN_0c8590, tq_antistall_floor, ac_torque_load, tq_alt_load, tq_loss_calc |
| 0x83 | 0ce790 | `FUN_0ce790` | 10 ms Q2 app | FUN_0ab596, FUN_0ab7c6, tq_drag_reached, tq_actual_model, tq_coordinator, tq_loadchange_damping |
| 0x84 | 0ce7be | `FUN_0ce7be` | 10 ms Q2 app | FUN_0cf70c, FUN_0da2ac |
| 0x85 | 0ce7c8 | `FUN_0ce7c8` | 10 ms Q2 app | FUN_0aab24, FUN_0da504 |
| 0x86 | 0ce7d2 | `FUN_0ce7d2` | 10 ms Q2 app | FUN_0bac5c, FUN_0bb648, thr_setpoint_task, tq_to_air_and_spark, tq_antijerk, tq_antijerk_enable |
| 0x87 | 0ce7f0 | `FUN_0ce7f0` | 10 ms Q2 app | FUN_0ab526 |
| 0x88 | 0ce7f6 | `FUN_0ce7f6` | 10 ms Q2 app | FUN_0aa1c8, FUN_0aa2d6, knk_retard_copy_signed, FUN_0dc484 |
| 0x89 | 0ce80c | `FUN_0ce80c` | 100 ms Q3 app | FUN_0bb220, FUN_0bb568, FUN_0c680a, tq_fan_load, tq_loss_start_decay |
| 0x8A | 0ce822 | `FUN_0ce822` | 100 ms Q3 app | FUN_0bc156, tq_gear_limit, cat_heat_torque_reserve, FUN_0da22e, FUN_0da5be |
| 0x8B | 0ce838 | `FUN_0ce838` | 100 ms Q3 app | FUN_0aac38, FUN_0b7700 |
| 0x8C | 0ce860 | `FUN_0ce860` | segment Q1 | FUN_0bab48, FUN_0c1de4 |
| 0x8D | 0ce86a | `FUN_0ce86a` | segment Q1 | FUN_0aa2d6, tq_cyl_cut_eff |
| 0x8E | 09792c | `sys_task_nop` | 100 ms Q3 |  |
| 0x8F | 09792e | `sys_stack_check` | 1 s Q3 |  |

Event tasks (run before any queue, highest bit first; ISR does `fdf8.n |= fdf4.n; fdf4.n = fdf6.n`, so an event is only
raised when its enable bit in `0xFDF6` is set):

| bit | idx | entry | name | raised by | enabled by |
|---|---|---|---|---|---|
| 15 | 0 | 0d5376 | `sys_call_acf66_acb62` | PWM ISR (0xA20E8, raise at 0xA214E) | `io_pwm_init` |
| 14 | 1 | 0d5812 | segment task dispatcher | crank angle ISR CC24 at 0x9DA20 (each segment and on stall) | crank ISR at sync (0x9CF0A, 0x9D06C, 0x9D404, 0x9D540) |
| 13 | 2 | 0981b2 | `can_event_task` | CAN driver 0x9935E, CAN ISR 0x9DF3C | `sys_main`, `can_api_request` |
| 12 | 3 | 09b76a | ? (calls `09ba44`) | 0x9BB9A (`09ba44` itself), XP1 ISR (0xA2176, raise at 0xA2264) | `sys_main` |
| 11 | 4 | 0a97e2 | ? (queues 0x65, 0x6A) | function-less code at 0x9C3C6/0x9C3D2 (between `09c362` and `09c3dc`) | `sys_main` |
| 10 | 5 | 0b2fc8 | `cam_fault_reload_counter` | crank ISR 0x9D006, 0x9D172, 0x9D50A, 0x9D63C | crank ISR |
| 9 | 6 | 0d5dac | ? | crank ISR 0x9CBFE, 0x9D1C2, 0x9D64A | crank ISR |
| 8 | 7 | 0ab2ce | ? | crank ISR 0x9CC08 | crank ISR |
| 7 | 8 | 0b2742 | `can_rx_chassis_dispatch` | function-less code 0x9C1E0–0x9C282 (after `09c0c0`) | `sys_main` |
| 6 | 9 | 0bfc0e | ? (queues 0x7C, 0x7E) | cam ISR CC13 (0x9C612, raise at 0x9C80C) | `0bfcda` |
| 5 | 10 | 0bfc74 | ? (queues 0x7D, 0x7F) | cam ISR CC14 (0x9CA8E, raise at 0x9CB1E) | `0bfcda` |

Segment task dispatcher `0d5812` (event bit 14) queues, per segment: Q1 0x71 `crk_highrpm_alternate`, [0x29
`crk_sync_mgr` if `0xFDBE.0` (engine not yet running: stall/crank phase) and `0xFD96.7`=0, i.e. not between a 10 ms slot start and its own 10 ms run of `crk_sync_mgr`], 0x15 `eng_segment_task`, 0x3F, 0x00, 0x01, 0x5C, 0x5B, 0x18, 0x16, 0x8C,
0x8D, 0x02, 0x03, 0x17, [0x0B if `0xFD3A.9`=0], 0x67, [0x37 on segments 0/2 = once per rev], [0x36 and Q2 0x7B on
segments 1/3 = once per rev], 0x0D, [Q2 0x0A on segment 0 only = once per 720 °CA]. The segment index is `0xCADD`
(written by `0c7c20` from the next-cylinder table 0x93552). It also handles the `0xCC02..0xCC04` counters and `0bb0dc`.

Two tasks are never queued: 0x0E (`0d4ddc`, empty) and 0x52 (`0e0c22`).

Soft timers: one-shot word counters, a nonzero value counts down once per group period, the callback runs when it reaches 0.
Group A 5 ms `0xF5EE` (1), B 10 ms `0xF5F0` (26), C 100 ms `0xF624` (35), D 1 s `0xF66A` (10); callbacks in the tables above
(list in `/symbols` via the `prog_swtmr_cb_*` rows; most callbacks just queue a task, see the "on demand" rows).

## 3. Per-function table (range 02)

| addr | name | what it does | conf |
|---|---|---|---|
| 000180 | `sys_trapvec_60` | not code in image: boot-block vector slot for software TRAP #0x60 (0x60*4=0x180); boot table jumps to mirror 0x90210+0x180 = JMPS 0x9DDE4. Called via TRAP from 0942c8 | high |
| 00019c | `sys_trapvec_67` | not code in image: TRAP #0x67 vector slot (0x19C) -> mirror 0x903AC -> JMPS 0x9EAFA. TRAP from 0d6346 | high |
| 0001a0 | `sys_trapvec_68` | not code in image: TRAP #0x68 vector slot (0x1A0) -> mirror 0x903B0 -> JMPS 0x9F8AE. TRAP from 097fb8 (sync lost path) | high |
| 0001a4 | `sys_trapvec_69` | not code in image: TRAP #0x69 vector slot (0x1A4) -> mirror 0x903B4 -> JMPS 0xA1668. TRAP from 097fb8 (sync lost path) | high |
| 09001f | `sys_notcode_09001f` | NOT CODE: inside the program CRC record at 0x90010 (range list). Bogus function, delete | high |
| 09099c | `sys_notcode_09099c` | NOT CODE: 0x9099C-0x90A5E = level-2 monitor map descriptors (e.g. 0x909DA, 0x909E6, 0x909F2, 0x909FA; data in cal 0x7E5EE-0x7E9BC), region 1 of the level-2 ROM-test table 0x901F0. Bogus function, delete | high |
| 090a5e | `sys_notcode_090a5e` | NOT CODE: end of level-2 ROM-test region 1 (0x90A5E), descriptor data. Bogus function, delete | high |
| 094000 | `io_adc_init` | ADC init at power-up: 16 single conversions (ADCON 0x280/ch, busy-wait <=46 T1 ticks) into v_adc_res[], primes 8 external-mux channels (latch 0xA000 bits0-2) into v_adc_mux[], then sets PEC2 (src ADDAT, dst 0xF9AC), PECC2=0x2FF, ADCIC=0x7A, ADEIC=0x77 | high |
| 094166 | `io_adc_stop` | ADCON=0 twice, ADCIC=0 (ADC off; shutdown / flash entry table 0x90420) | high |
| 094174 | `io_adc_mux_step` | 10 ms (direct call from scheduler): store ADC ch0 (0xF9CA) as sample of current external-mux input v_adc_mux[v_adc_mux_idx], advance mux index 0..7 and write select bits0-2 of v_ext_latch to latch 0xA000 (each mux input sampled every 80 ms) | high |
| 0941e8 | `io_kl15_init` | Resets the ignition-on (KL15) sensing at start-up: clears the "KL15 off" flag FD8C.0 and the low-sample flag FD8A.15, sets the debounce counters CD3C = 1 and CD3D = 8 and the sample sum F71C = 0. Because CD3C is 1 (not 10), the first low sample after boot already switches KL15 off (0a1b84 to 0a1bca). Called from 09796c and 097ada | high |
| 0941fe | `io_ubatt_eval` | Battery voltage and KL15 state, every 10 ms from 097fb8 (0d5040) and per segment while cranking: v_ubatt CD3A (copy CD3B) = F71A x 242 / 1024 in 0.1 V; F71A is the mean of 8 one-ms samples of ADC channel 14 (0a1bce to 0a1bf4). Sets FD8A.12 = U > 0x70417 (stock 0; nothing reads this bit), .13 = U >= 0x7041C (8.8 V), .14 = U >= 0x7041D (9.8 V), .11 = KL15 on | high |
| 09428a | `io_kl15_wait_boot` | Boot wait: loops until ADC channel 14 (0xF9AE) reads at least 0xF8 (about 5.9 V, ignition on) or 0x6DDD ticks of T1 (150 ms) have passed, and services the watchdog in the loop | high |
| 0942c8 | `crk_capture_init` | Gets the crank and cam inputs ready before the engine turns. Clears the sync flags in 0xFD8C and 0xFD8E and the counters 0xCD44..0xCD47, sets how many good teeth are needed (program byte 0x9370F minus 1 = 7) and which intake cam level to expect at the gap (0xF78A) | high |
| 094396 | `crk_capture_stop` | Switches the crank and cam inputs and their timers off (T0, T5, T6, T7; T1 keeps running) and tells the rest that there is no crank signal: 0xFD8C.6 = 0, 0xFD8C.3 = 1, segment times 0xF730, 0xF744 and 0xF788 = 0xFFFF (= standstill). The crank interrupts hold their own copy of the same steps for a loss of sync | high |
| 0943e2 | `io_adc_lin_tab_init` | Points F69A/F69C at calibration table 0x7174A. The 1 ms interrupt uses it to linearise ADC channel 12 (0xF9B2) before averaging (0a1b02 to 0a1b12) | high |
| 094404 | `io_odrvA_init` | Start-up of output driver chip A on the SPI bus: masks FDEC, F926 and F928 = 0xFFFF, clears the diagnosis words F910 to F91E, copies the configuration nibbles 05 0A 0A 0A 0F 0F 00 0F from program table 0x9371A into CDCF to CDD6 and builds the read-back it expects (F92A/F92C/F92E). Then it sends the first frame (FD92.13 = 1, 09466c) and waits at most 0xBB T1 ticks (1 ms) for it | high |
| 09466c | `io_odrvA_frame` | Reads the last answer of driver chip A and sends the next frame. Status goes to 094db4; the new frame holds the 16 outputs of FDCA as commands 0x2x (bits 0 to 3), 0x3x (4 to 7), 0x4x (8 to 11) and 0x5x (12 to 15), then a 0x90 command and the configuration | high |
| 094db4 | `io_odrvA_diag_decode` | Decodes the status of driver chip A, two bits per output: 01 short to battery voltage into 0xF914, 00 short to ground into 0xF918, 10 open circuit into 0xF91C, 11 = in order. Bits are only added, never cleared here, and only for outputs whose status may be believed (0xFDEC AND 0xF926). 0xF920 = any fault | high |
| 094e96 | `io_odrvA_cfg_check1` | Compares three configuration bytes read back from chip A with the expected F92A/F92C and ORs the differences into F910. Nothing reads F910. Its cyclic call can never be reached (CDCA is only 0x40 and CDC7 only 0, 09466c), so it has an effect only once, at start-up (094404) | high |
| 094f2a | `io_odrvA_cfg_check2` | Compares two more configuration bytes read back from chip A with the expected F92E and ORs the differences into F912. Nothing reads F912; like 094e96 it only runs at start-up (094404) | high |
| 094fe8 | `io_prior4` | R4 = PRIOR(R12) & 0xF (index of highest set bit, helper for toggle requests) | high |
| 094ff2 | `io_odrvB_init` | Start-up of output driver chip B: instruction for instruction the same as 094404 with its own RAM. Configuration nibbles 05 0A 0A 06 0F 03 07 0F from program table 0x93712, expected read-back F97E/F980/F982, busy flag FD96.2 and request FDEA.12 | high |
| 09525a | `io_odrvB_frame` | Reads the last answer of driver chip B and sends the next frame: instruction for instruction the same as 09466c, with outputs FDD0, test pulses FDD4, answer from CDAB and frame built at CDB9. Starts the transfer with FDEA.12 and a software CC20 interrupt (0a1722) | high |
| 0959a2 | `io_odrvB_diag_decode` | Decodes the 2 status bits per output of chip B: instruction for instruction the same as 094db4, with its own diagnosis words and the same output-to-diagnosis bit order | high |
| 095a84 | `io_odrvB_cfg_check1` | Same as 094e96 for chip B: compares three configuration bytes with F97E/F980. Only effective at start-up (094ff2) | high |
| 095b18 | `io_odrvB_cfg_check2` | Same as 094f2a for chip B: compares two configuration bytes with F982. Only effective at start-up (094ff2) | high |
| 095bd6 | `io_prior4_b` | duplicate of io_prior4 (PRIOR & 0xF) | high |
| 095be0 | `io_cc10_capture_init` | Sets up the fault line of the throttle motor bridge: P2.10 is an input, CC10 captures its falling edge (CC10IC = 0x4F). The interrupt 09fff0 takes P3.1 low (bridge off) if it was high and sets FD92.0; 0c7b78 then reports fault 0x40 symptom 4 (P2118, throttle motor bridge) | high |
| 095bf4 | `io_cc10_capture_stop` | CC10IC=0, CC10 mode off | high |
| 095c02 | `ign_hw_init` | ignition HW init: CC4..CC7 (P2.4..P2.7 coil driver outputs) compare regs=0xFFF, int levels CC4IC=0x64/CC5=0x67/CC6=0x65/CC7=0x66, T2IC/T3IC, CC27IC (ESFR), CC31IC; clears CD32/CD33, fd8a.8 |
| 095c94 | `ign_hw_off` | all coils off: CC4..CC7 modes 0 and ints off, P2.4..P2.7 driven low, T2/T3 off, clears coil state flags fd88.4..15 / fd8a.0..7, CD39 |
| 095d32 | `ign_test_pulse` | single coil pulse (spark test): R12 = coil idx (0->CC4/P2.4, 1->CC6/P2.6, 2->CC7/P2.7, 3->CC5/P2.5), R13 = dwell in T1 ticks (5.333 us); sets pin high (charge), compare mode 5 toggles it off (spark). Called from 0db33a (1 s soft timer 4, 0x13E = 1.7 ms dwell once a second) |
| 095eda | `inj_hw_init` | injection HW init (unless fd86.5): CC0..CC3 compare (P2.0..P2.3 injector drivers, active low) regs 0xFFF, CC0IC..CC3IC=0x5C..0x5F, CC25/CC15 ints, injection state F6D6..F6E8 (incl. skip pattern) cleared, FDDE|=0x3CF |
| 095f7e | `inj_hw_off` | injection off (unless fd86.5): CC0..CC3 ints off, P2.0..P2.3 high (injectors closed), CC25/CC15 ints off, clears F6CE..F6E4 counters |
| 095ffe | `sys_init_e7e0` | Allows the prime injection for all four injectors: 0xE7E0 = inverse of byte 0x9370C (0xF0) & 0xF = 0xF, one bit per injector. Called on a cold start of the ECU (097a2c) and at ignition on (0dfcb2). The crank interrupt 09f0d0 plans the prime injection only for injectors whose bit is set and clears all bits afterwards | high |
| 09600e | `inj_time_acc_delta` | returns (32-bit accumulator F6E2:F6E4 - snapshot F6DE:F6E0) saturated to 0xFFFF (T1 ticks) and advances the snapshot. The accumulator is the injector open time summed by the injector ISRs CC0..CC3 (R5 + F6CE when the cylinder bit in FDDE is set); fuel_cons_integrate (task 0x45, 10 ms) scales the delta by a map and /187 (ticks->ms) for the fuel-used figure on CAN |
| 09603e | `inj_test_pulse` | single injector pulse: R12 = injector idx (0->CC0/P2.0, 1->CC2/P2.2, 2->CC3/P2.3, 3->CC1/P2.1), R13 = ticks; pin low (open) for R13 T1 ticks then compare toggles back high. Called from 0db4aa (100 ms soft timer 31, 0xEA6 = 20 ms open every 100 ms: injector actuator test) |
| 096182 | `inj_force_closed` | injector idx R12: CCx int off, compare mode 0, P2.x high (injector closed). Called from diag device control code at 0xB934E.. (no Ghidra function) after inj_hw_off + TRAP 0x68 + fd86.5 |
| 0961e6 | `inj_force_open` | injector idx R12: CCx int off, compare mode 0, P2.x low (injector open). Called from diag device control code at 0xB9346.. per bit of 0xC900 |
| 096252 | `io_dig_inputs_sample` | Reads the switch inputs every 10 ms (0d5040) and once at start (09796c). Each port is read twice, 3 timer ticks (16 us) apart, and only a pin that differs in both readings is taken over. P2.10 and P2.11 go to FDE2.10 and .11, P3.3 (inverted, clutch switch) and P3.11 to FDE4, P4.4 (inverted) to FDE6.12, P6.6 and P6.7 (inverted) to FDE6.6 and .7, P8.3 to FDE8.3 | high |
| 0963b8 | `io_port_init` | Safe state of all outputs, at start (09796c) and shutdown (097aea): the driver chip words FDCA, FDCE, FDD0, FDD4 and FDD8 are set to 0 (all off, not 0xFF; 0963ba to 09648e). Pins: P3.1, .4, .5, .12, .15 low, P2.8, .9 and P3.10 high, P4.5 low, P6.0 to .2 high, P7.1 high, P7.6 (fuel pump) and P7.7 (starter) low, P8.1, .2, .5 high, P8.4 low; all push-pull | high |
| 096494 | `io_spi_init` | Prepares the SPI bus manager: F90A = 0xF000 (which requests in FDEA may be served), F90C = 0x0FFF, receive interrupt SSCRIC = 0x69, error interrupt SSCEIC = 0x68 and the software-triggered interrupt CC20IC = 0x6A (0964ac; not T6IC). Called from 09796c | high |
| 0964b4 | `io_spi_stop` | Stops the SPI bus: serial unit off, its three interrupts and CC20 off, all four chip selects (latch bits 3 to 6) high, 5 timer ticks (27 us) wait, P3.8 input, P3.9 and P3.13 high, bus-busy flag FD92.12 and all requests FDEA cleared. Called from 09796c and 097aea | high |
| 096538 | `sys_tick_init` | start 1 ms base tick: CC26 compare on T8 (mode 5), CC26 = T1+0xBB, CC26IC=0x5B (ILVL 6); first divider v_tick_div5=9; ISR 0xA1AC8 | high |
| 096558 | `sys_tick_stop` | CC26IC off, CC26 mode 0 | high |
| 096566 | `sys_timer_init` | T1 and T8 stopped, both cleared, T1IC=0x74, T8IC=0x75, then both started at fcpu/128 (T1I=T8I=4, 5.333 us/tick at 24 MHz) -> T1 = free-running timestamp, T8 = tick/PWM time base | high |
| 096634 | `sys_time32_read` | read 32-bit timestamp: T1 low word + overflow count F956 (overflow pending corrected via T1IC.IR); writes to [R12]=T1, [R12+2]=high | high |
| 096668 | `sys_scheduler` | main loop: 3 FIFO run queues (Q1 0xCE13, Q2 0xCE53, Q3 0xCE93, 64 each), 5 ms tick fd96.13 from CC26 ISR, /2 10 ms (0xCED4, WDT service, 094174, 0dbaf4), /20 100 ms (0xCED5, CPU load), /200 1 s (0xF990); 4 software timer groups; event bits 0xFDF4; idle hook 0dbb10 | high |
| 097918 | `sys_sched_div_init` | init dividers: CED4=1, CED5=2, F990=1 (first 10 ms and 1 s slots on 1st tick, first 100 ms slot on 2nd) | high |
| 09792c | `sys_task_nop` | empty task 0x8E (100 ms, Q3) | high |
| 09792e | `sys_stack_check` | task 0x8F (1 s): counts untouched stack fill pattern -> v_sysstack_free (0xF988, from 0xF220, pattern 0x7D7F) and v_userstack_free (0xF98A, from 0xE012, pattern 0x7F7D) | high |
| 09796c | `sys_main` | C main, entered from boot block via entry table 0x90410[0]: stack fill patterns, HW init sequence, enable ints, wait KL15, warm/cold start check (E7F4/E7F6), start tick, sync to first tick, queue tasks 0x22 and 0x1B (app init), CC60=20, call sys_scheduler (never returns) | high |
| 097ada | `sys_hw_resume` | Starts the hardware again after a flash write: clock tick 096538, interrupts on, ignition input 0941e8, ADC 094000. Reached through pointer 0x9042C and called after each settings write (0b2190, 0b7faa, 0b98a4, 0d4ef4, 0dcfb4) | high |
| 097aea | `sys_hw_shutdown` | Makes the hardware safe: waits up to 187 ticks for the SPI driver chips, switches all their outputs off, interrupts off, then injection, ignition, crank, PWM, SPI, ADC and the clock tick off. Through pointer 0x90430; called at power-down (0d4ef4) and before reprogramming (0dfa10) | high |
| 097bcc | `sys_memcfg_probe` | At start: is a calibration RAM (development ECU) fitted? Writes DEAD BEEF ABAD FACE at 0x70000 through a temporary memory window and looks for them at 0x78000. Found: FD84.0 = 1, read by 09b318, 09b334 and 0a8c00. If such RAM does not answer, FD84.0 stays 0 | high |
| 097c86 | `io_pwm_init` | Starts all pulsed outputs. P7.0 and P7.2: 200 Hz for the two cam oil valves (duty F944 and F932, 0c0000). P7.3: 400 Hz throttle motor (duty from 0acb62, direction in latch bit 12), and every second period gives the 5 ms event FDF6.15. P7.5 by CC29: 50 ms purge valve (F71E, F720; 0ac646). P8.0 by CC16: 10 ms thermostat heater (F722, F724; 0b559c) | high |
| 097e76 | `io_pwm_stop` | Reverse of io_pwm_init 097c86: PWM, CC16, CC29 and heater interrupts off, P7.0, .2, .3, .5 and P8.0 high (P8.1 too with FD76.9), both lambda heaters off (latch bits 8 and 10 high), FDF6.15 cleared. Called at shutdown and before the adaptation memory is written (0b2190, 0b7faa) | high |
| 097f1c | `sys_stub_init` | empty init hook (rets), called from main | high |
| 097f1e | `sys_stub_shutdown` | empty shutdown hook (rets), called from 097aea | high |
| 097f20 | `io_odrv_cyclic` | Refreshes the driver chips every 10 ms (0d5040): reads the knock chip result (09b0ee), sets FDCA.8 when pin P6.7 is low (097f26 to 097f38), sends the outputs to chip A (09466c) and chip B (09525a) | high |
| 097fb8 | `crk_sync_mgr` | Main start/stop state machine of the engine, called from task 0x22 (0d5040) and task 0x29 | high |
| 0981a4 | `can_api_init` | Boot: marks the three layers of the CAN1 software as off: message layer 0xF908, ISO-TP layer 0xF888 and controller driver 0xF806 all = 0 (0981a4). They only start with code 0x13 of can_api_request. Called once, by sys_main 097992 | high |
| 0981b2 | `can_event_task` | Event task 13, first entry of the event table 0x93140: runs can_drv_process with request block 0xF7EC (0981b6), which handles whatever the CAN1 interrupt left in 0xF7EE. Raised by can_isr 09df40 (0xFDF4.13) and raised again by can_drv_process while something is left (09935e) | high |
| 0981bc | `can_rx_timeout_tick` | Every 10 ms (task 0x5D, queued at 096e22): receive time limit of the two supervised CAN messages. Counts 0xCD74 (0x382 from the gearbox) and 0xCD75 (0x380 from the body) down; when one reaches 0 it sends code 0x31 to can_api_request, which marks the message as lost (0981bc, 0981f2). Limit 25 passes = 250 ms, from program 0x933F7. Has nothing to do with ISO-TP | high |
| 098546 | `can_isotp` | ISO 15765-2 (long diagnostic messages over CAN), state 0xF3FA: 0 idle, 1 receiving, 2 waiting for flow control, 3 message complete and in the hands of the diagnosis, 4 single frame sent, 5 first frame sent, 6 sending consecutive frames. Codes: 0x2B open, 0x2C close, 0x2E plain frame, 0x2D send a message (up to 0xFFF bytes), 0x20 frame sent, 0x21 frame received | high |
| 098d26 | `can_drv_process` | CAN1 controller driver, state 0xF806: 0 off, 0x20 on. Code 0 = look at the interrupt notes 0xF7EE (bit 0 sent, 1 received, 2 bus-off, 3 bus-off over, 4 error warning; several at once: 3 first, then 0, 1, 4, 2) and run again until empty. Other codes: 0x28 start, 0x29 stop, 0x33 set the controller up again, 0x2A send, 0x32 bus state | high |
| 099376 | `can_isotp_send_fc` | send ISO-TP flow control 0x30 00 02 (BS=0, STmin=2 ms, pad 0x55), id from 0x933B2, arm N_Cr timer F606=0x65 | high |
| 0993c8 | `can_isotp_stmin_cb` | 5 ms soft-timer 0 callback (table 0x92DD8): queue task 0x48 (Q3) | high |
| 0993fa | `can_isotp_send_cf` | task 0x48: send next consecutive frame 0x2n (seq F407, data ptr F40C, remaining F3F8), re-arm STmin timer (F5EE) or N_Bs timer (F606) | high |
| 0994a2 | `can_isotp_timeout_cb` | 10 ms soft-timer 11 callback: queue task 0x4A (Q3) | high |
| 0994d4 | `can_isotp_timeout_task` | task 0x4A: can_isotp_reset | high |
| 0994da | `can_isotp_reset` | ISO-TP back to idle: clears state 0xF3FA, lengths 0xF410/0xF3F8, frame counters, all bits of 0xFD00 and the timer 0xF606; pointers 0xF412/0xF40C/0xF40A = 0xC200, room 0xF40E = 255; empties the one-frame buffer 0xF418/0xF420 for broadcast requests (0994da). Called when ISO-TP is opened (09856a), after an over-long pause and by the 1 s time limit (0994d4) | high |
| 09954e | `can_msgobj_int_ack` | Takes the next finished CAN1 message object: highest bit set in the software list R12 points to (0xF7F0 sent or 0xF7F2 received), returns its index (0 = object 1) and clears the bit with mask table 0x93410 while the CAN1 interrupt is held off | high |
| 099584 | `can_hw_start` | CAN1 controller on: sets the hardware up (can_hw_init 099592), then interrupt register XP0IC = 0x0A (level 2, group 2) and enable (099584). Only caller: code 0x28 of can_drv_process 098d9a | high |
| 099592 | `can_hw_init` | CAN controller init: CSR=0x074B (INIT+CCE), BTR=0x2701 = 500 kbit/s at 24 MHz, GMS/UGML/LGML=0xFFFF, UMLM 0xE0FF, message objects from table 0x933C2 (MCR 0x55A5/0x5595/0x5599), default data 0x93432 | high |
| 09979a | `can_hw_stop` | XP0IC.IE off, CSR.INIT=1 (CAN offline), F7EE=0 | high |
| 095e76 | `ign_force_off` | GAP (no Ghidra function, no callers found: dead code or table-less): R12 = coil idx (0->CC4/P2.4, 1->CC6/P2.6, 2->CC7/P2.7, 3->CC5/P2.5): CCxIC=0, compare mode 0, ODP2.x clear, P2.x low, DP2.x output (coil off) |
| 096594 | `sys_timer_stop` | GAP (no callers found): T1/T8 run bits cleared (T01CON/T78CON high byte), T1IC=0, T8IC=0; counterpart of sys_timer_init | high |
| 0965ac | `sys_time32_elapsed_us` | Time since a stored 32-bit clock value (pointer in R12) in microseconds, x 16/3 from the 5.33 us clock, limited to 0xFFFFFFFF; result in R4/R5. No call and no pointer to it in the program | high |
| 0981f2 | `can_api_request` | Front door of the CAN1 software; R12 = request block {code, status, message index, length, data}. State 0xF908: 0 off, 0x20 on | high |

Gap functions found (code after a `RETS` with no Ghidra function; no callers or pointer references found, so likely dead
library code that the linker kept with its module): `095e76` `ign_force_off`, `096594` `sys_timer_stop`, `0965ac`
`sys_time32_elapsed_us`. All other gaps in 0x94000–0x9979A are single `DB 00` (RETS) padding words.

## 4. Startup, reset, shutdown and watchdog

**Reset path.** The reset vector (mirror 0x90210+0) jumps to the boot block at 0x88050 (not in this image). The boot block
calls the application through the entry table 0x90410: `[0]` = `sys_main` 0x9796C. Other entries: `[1]` 0xDFA10 (reprogramming
entry, calls `sys_hw_shutdown`), `[2]` 0xDFA82, `[3]` 0xDFA84, `[4]` `io_adc_stop`, `[5]` `io_adc_init`, `[6]` 0xE0514
(adaptive save at flash entry, reads `[4]/[7]` from this table), `[7]` `sys_hw_resume`, `[8]` `sys_hw_shutdown`, `[9]` 0x9A2BE,
`[12]` 0x90052 (program CRC seed / id), `[13]` 0x90068; calibration pointers at 0x9045C (0x70000, 0x7004C, 0x7000C cal CRC
seed, 0x70010).

**`sys_main` (0x9796C), in order:** fill the system stack down to 0xF220 with 0x7D7F and the user stack down to 0xE012
with 0x7F7D (for `sys_stack_check`, task 0x8F) → `sys_memcfg_probe` → `09b318` (flash/EEPROM driver init) →
`can_api_init` → `io_port_init` → `0ce338` (reads a coding pin, P?.7 into `0xFDE8.15`) → `sys_timer_init` → `io_kl15_init`
→ `io_adc_init` → `io_adc_lin_tab_init` → `io_spi_stop` → `io_spi_init` → `sys_stub_init` → `09b112` (SSC link to the
external monitor chip) → `09c5f0` → `sys_tick_init` → **interrupts on** (PSW.IEN) → `io_kl15_wait_boot` (≤150 ms, services
the WDT) → pair checks `099b1c`/`099b34` (last error code 0xE7E1/E3, SPI error bits 0xE7E4/E5, reset counter 0xE7E2/E6; any corrupt pair → all cleared
by `099b5c`) → `09b75c` → `io_dig_inputs_sample` → `0dcc36` (application/NVM init: big fan-out into the nvm/adaptive
readers) → `io_odrvA_init`, `io_odrvB_init` → `crk_capture_stop`, `ign_hw_off`, `inj_hw_off` → **warm/cold start
check**: `[0xE7F4] == [0xE7F6] + 0x6393` means warm start (RAM kept, `0xFD98.1` set); otherwise cold start: write
0x56A9/0xF316 and `sys_init_e7e0` → `knk_window_off`, `io_cc10_capture_init`, `09b06a(4)`, `io_pwm_init` → enable events
13, 7 → `09bf90(0)` (frame 0x2C to the external monitor) → enable events 12, 11 → `sys_sched_div_init` → `0df9d2` →
wait for the first 5 ms tick → queue Q1 0x22 and 0x1B (application init `0dcd76`, sets `0xFDC6.3` when done) →
`0xCC60` = 20 (200 ms startup delay), `0xCE0C |= 8` (startup phase) → `sys_scheduler` (never returns).

At the end of the startup delay (`0xCC60` reaches 0 or `0d53fa` = KL15 on and `0xFDE2.10` clear) the scheduler clears
`0xCE0C.3`, sets 10 ms soft timer 20 to 4 (40 ms → `0ad72a`) and calls `099a8c`, which arms the level-2 monitor flow
counters (`0xCF04..`, `0xFDEE = 0xA5A5`, `0xE7C8 = 0xA5A5`) and the SSC PEC channel to the external monitor, then
`09a9c2` (level-2 ROM test init). From then on tasks 0x32 (`099b88`, external watchdog Q/A), 0x57 (`09aada`, level-2
ROM test) and 0x58 (`0a644c`, level-2 torque monitor) run every 10 ms.

**Watchdog (internal C167 WDT).** Serviced in exactly three places:
1. `sys_scheduler`, every 10 ms slot: `WDTCON = 0xEA01` + `SRVWDT` → **30 ms** timeout. Any task (or chain of tasks
   between two 10 ms slots) that blocks the main loop for more than ~20–30 ms resets the ECU. The 10 ms service sits at
   the start of the slot, before the slot's tasks are queued, so it also proves that the 5 ms tick and the scheduler loop run.
2. `io_kl15_wait_boot` during boot (WDT still at its reset setting).
3. `sys_powerdown_reset` (0d4ef4) and the adaptive flash write `0e0022` (`WDTCON = 0x9201`, 150 ms timeout during erase).

**Forced resets.**
- `sys_tick_isr`: if the ADC auto-scan stops delivering (channel nibble of `0xF9AE` not refreshed) for 200 consecutive ms:
  `0xE7FC = 0x10`, `0xE7FE = ~0x10`, `WDTCON = 0xFF00` (shortest timeout) and a dead loop → watchdog reset. So a dead
  ADC = immediate reset, not a limp mode.
- `09a2fa` (external-monitor error reporting, range 03/04): `SRST` while the monitor reset counter `0xE7E2` ≤ 7.
- `sys_powerdown_reset` (100 ms soft timer 2 callback, after-run end): saves the adaptive block (`0e0022` with the block
  id at 0x92DCE), `09b334`, `sys_hw_resume`, clears external latch bit 7 (`0xA000`, main relay hold), then services the WDT
  for 10 ms (0x753 T1 ticks) and executes `SRST`.
- Every unused interrupt/trap vector is a self-loop at 0x902xx/0x903xx (jump to itself), so a spurious interrupt ends in
  a 30 ms watchdog reset. Class-B hardware traps (stack overflow 0x02, 0x04, 0x06, BTRAP 0x0A) go to the boot block
  (0x8B2F4..0x8B300).

## 5. Interrupt map (vector mirror 0x90210, `JMPS` per vector; each ISR switches to its own register bank with `SCXT CP`)

The C167 vector number is the trap number. Register banks (CP values) group the ISRs by subsystem: crank 0xF2C4, cam 0xF2BC,
injection 0xF2F2, ignition 0xF304, SPI 0xF31A, tick 0xF32A, CAN 0xF2E0. The crank angle ISR keeps its state machine
in its bank (R4 = resume address, `JMPI [R4]`), and the TRAP handlers 0x60/0x68/0x69 reset those ISR states by writing
into the banks.

| vector | source | ISR | name / purpose |
|---|---|---|---|
| 0x00 | reset | 0x88050 | boot block |
| 0x10–0x13 | CC0–CC3 | 0x9DF48, 0x9E5AC, 0x9E16A, 0x9E38C | injectors 1–4 (P2.0–P2.3), bank 0xF2F2 |
| 0x14–0x17 | CC4–CC7 | 0x9F8C0, 0xA0E38, 0xA0000, 0xA0714 | ignition coils (P2.4–P2.7), bank 0xF304 |
| 0x18, 0x19 | CC8, CC9 | 0xA1F32, 0xA24B6 | ? (banks 0xF33E, 0xF456) |
| 0x1A | CC10 | 0x9FFF0 | P2.10 capture |
| 0x1C | CC12 | 0xA1E7E | ? (knk_window_on/off in range 03) |
| 0x1D, 0x1E | CC13, CC14 | 0x9C612, 0x9CA8E | cam phase captures; raise events 6 and 5 |
| 0x1F | CC15 | 0x9DDC0 | crank tooth capture (PEC7 → 0xF758) |
| 0x21 | T1 overflow | 0x9FFE4 | `0xF956++` (timestamp high word) |
| 0x22 | T2 | 0xA1686 | ? (bank 0xF318) |
| 0x25, 0x26, 0x27 | T5, T6, CAPREL | 0x9DD34, 0x9DB0A, 0x9DC56 | GPT2 angle clock / crank timeout (T6 and CAPREL in the crank bank) |
| 0x29 | ADC channel injection | 0x9DDFA | `io_adc_inject_isr` |
| 0x2D–0x2F | SSC tx/rx/err | 0xA1AC2, 0xA18DC, 0xA1A28 | SPI (smart drivers, external monitor) |
| 0x30, 0x31, 0x33 | CC16, CC17, CC19 | 0xA2302, 0xA2270, 0xA234C | soft-PWM compares on T8 (io_pwm_init) |
| 0x34 | CC20 | 0xA1722 | SPI job dispatcher (software-triggered) |
| 0x37 | CC23 | 0xA1DCA | ? |
| 0x38 | CC24 | 0x9CB2C | **crank angle state machine** (T7 tooth counter compare), raises the segment event (bit 14) |
| 0x39 | CC25 | 0x9E7CE | ignition angle compare |
| 0x3A | CC26 | 0xA1AC8 | **1 ms base tick** (`sys_tick_isr`) |
| 0x3B | CC27 | 0xA15C2 | ignition bank (spark-time queue) |
| 0x3C | CC28 | 0xA1E02 | ? |
| 0x3E | T8 overflow | 0x9FFEA | `0xF958++` |
| 0x3F | PWM | 0xA20E8 | PWM module; raises event 15 |
| 0x40 | XP0 = CAN | 0x9DE58 | CAN; raises event 13 |
| 0x41 | XP1 | 0xA2176 | ? raises event 12 |
| 0x42 | XP2 | 0x9F0D0 | ignition bank (software-triggered ignition interrupt?) |
| 0x44–0x46 | CC29–CC31 | 0xA22B8, 0xA2620, 0xA154C | soft-PWM 50 ms / ? / ignition bank |
| 0x60 | TRAP | 0x9DDE4 | `crk_trap60_reset`: crank ISR resume address = 0xCB34 (or 0xD3C8) |
| 0x67 | TRAP | 0x9EAFA | `inj_trap67_resched`: ILVL 7, ignition reschedule via table 0x9360A (from 0d6346) |
| 0x68 | TRAP | 0x9F8AE | `inj_trap68_reset`: 4 injector states = 0x0E |
| 0x69 | TRAP | 0xA1668 | `ign_trap69_reset`: 0xCD2A..0xCD2D = 0x14 |

Unused (self-loop): NMI 0x01, STKUF 0x03, 0x05, 0x07–0x09, 0x0B–0x0F, CC11, T0, T3, T4, ADCIC (the ADC end-of-conversion
goes to PEC2 instead), ASC0 (all four), CC18, CC21, CC22, T7, XP3, 0x48–0x5F, 0x61–0x66, 0x6A–0x7F.
ISR entries (all outside range 02, no Ghidra functions yet) are listed as `func` rows in the tsv so they can be created:

| addr | name | description |
|---|---|---|
| 09cb2c | `crk_isr_angle` | ISR CC24 (vector 0x38, bank CP=0xF2C4): crank-angle state machine on T7 tooth counter, resumes at address in its bank R4 (jmpi [r4]); gap detection (tooth period ratio 0x16..0x186A), raises event bits 8/9/10/14; at each cylinder segment advances v_seg_cyl (0xCD43 -> 0xE000, next-cyl table 0x93552) and raises event bit 14 (segment tasks). Outside range 02 |
| 09c612 | `cam_isr_cc13` | ISR CC13 (vector 0x1D, bank 0xF2BC): cam phase input capture (any edge on T1). Outside range 02 |
| 09ca8e | `cam_isr_cc14` | ISR CC14 (vector 0x1E, bank 0xF2BC): second cam phase input capture. Outside range 02 |
| 09ddc0 | `crk_isr_tooth` | ISR CC15 (vector 0x1F, bank 0xF2C4): crank tooth capture (falling edge on T1, PEC7 copies CC15 to 0xF758). Outside range 02 |
| 09dde4 | `crk_trap60_reset` | TRAP #0x60 handler (bank 0xF2C4 = crank ISR bank): sets the angle ISR resume address R4 = 0xCB34 (sync search) or 0xD3C8 when fd8e.2; RETI. Used by crk_capture_init |
| 09db0a | `crk_isr_t6` | ISR T6 (vector 0x26, bank 0xF2C4): GPT2 timer 6 (crank timeout / angle clock). Outside range 02 |
| 09dc56 | `crk_isr_caprel` | ISR CAPREL (vector 0x27, bank 0xF2C4): GPT2 capture/reload (tooth period angle clock). Outside range 02 |
| 09dd34 | `crk_isr_t5_stall` | ISR T5 (vector 0x25, bank 0xF2DA). Outside range 02 |
| 09ddfa | `io_adc_inject_isr` | ISR ADEINT/channel injection (vector 0x29, bank 0xF2DC): serves queued injected ADC conversions: request bits 0xF9CC (PRIOR, highest first), channel table 0x935B0, result (ADDAT2 0xF0A0 &0x3FF) to 0xF9A2+2n; restarts the 1 ms auto-scan (ADCON=0x2AF) when fd96.15 pending |
| 09de58 | `can_isr` | ISR XP0 = on-chip CAN (vector 0x40, bank 0xF2E0): message object interrupts, raises event bit 13 (can_event_task). Outside range 02 |
| 09df48 | `inj_isr_cc0` | ISR CC0 injector idx 0 (cyl 1, P2.0 active low; bank 0xF2F2, state RL3, table 0x935BA): tooth compare on T0 to the start tooth from the injection start angle (cd22+107), then T1 time compare (pulse = F6B8 x fraction >>12 + battery dead time F6C0) opens/closes the injector; open time summed into F6E2/F6E4 (fuel used); event skipped by the 8-event pattern F6C2/F6E6/F6E8 and per-cylinder cut bit CD26.0; guard F6B2/F6AE |
| 09e7ce | `inj_isr_cc25` | ISR CC25 (T7 tooth compare, injection bank): resumes at R2; per-injector angle scheduling (tooth cd23+10 etc.), cranking/prime pulse states |
| 09eafa | `inj_trap67_resched` | TRAP #0x67 (injection bank, ILVL 7): re-plans the injector states via table 0x9360A after a quantity/angle change (from 0d6346 fuel_inj_quantity_calc); skips injectors cut by CD26 |
| 09f0d0 | `inj_isr_xp2` | ISR XP2 (software-triggered, injection bank): per-segment injector scheduler; needs FD8C.5 (synced); separate paths for cam-only sync (FD8E.2) and FD86.3; start tooth cd24+107 |
| 09f8ae | `inj_trap68_reset` | TRAP #0x68 (injection bank): RL3=RH3=RL4=RH4=0x0E (all four injector state machines idle); sync loss and diag injector control |
| 09f8c0 | `ign_isr_cc4` | ISR CC4 coil idx 0 (cyl 1, P2.4 active high; bank 0xF304, state 0xCD2A, table 0x9365A): dwell start tooth = spark angle 0xCD2E[i] (ign_cyl_angle_final, 1/16 tooth) - dwell (time/tooth period, max 30 teeth); T0 tooth compare then T1 time compare starts dwell; dwell from battery maps F6EC/F6F0 x factor F6EA; FD88.0 = coil cut (no pin action, FD88.8); spark time into sorted queue (F6FC/F704, CC27); coil feedback F6F6/F6FA for ign_coil_diag; Ghidra function body is corrupt (5652 B) |
| 09ffe4 | `sys_isr_t1_ovf` | ISR T1 overflow (vector 0x21): v_t1_ovf (0xF956) += 1 (high word of 32-bit timestamp) |
| 09ffea | `sys_isr_t8_ovf` | ISR T8 overflow (vector 0x3E): 0xF958 += 1 |
| 09fff0 | `io_isr_cc10` | ISR CC10 (vector 0x1A): P2.10 capture, see io_cc10_capture_init. Outside range 02 |
| 0a1668 | `ign_trap69_reset` | TRAP #0x69 (ignition bank): 0xCD2A..0xCD2D = 0x14 (all coil state machines idle); sync loss |
| 0a1686 | `ign_isr_t2_abort` | ISR T2: every coil charging (FD88.12-15) for less than 376 T1 ticks (2 ms): end the dwell now (P2.x low, state 10, FD88 bit 4+n) |
| 0a1722 | `io_spi_isr_cc20` | ISR CC20 (vector 0x34, bank 0xF31A): SPI job dispatcher (PRIOR of v_spi_req & mask, jump table 0x936CA); SSC receive 0xA18DC and SSC error 0xA1A28 share the bank |
| 0a1ac8 | `sys_tick_isr` | ISR CC26 (vector 0x3A, bank 0xF32A), the 1 ms base tick: CC26 += 187/188 T8 ticks (187.25 avg = 0.9987 ms at 24 MHz); segment-averages ADC ch12 via lin. table F69A; ch13 sum; /5 -> fd96.13 5 ms scheduler tick; KL15 debounce (ch14 > 0xF8 on / < 0xA5 off, 10 ms); 8-sample ch14 average F71A; ADC liveness (channel nibble of 0xF9AE): 200 ms (corrected 2026-12-25, was 56) without new scan -> reason 0x10 to 0xE7FC/0xE7FE + forced watchdog reset; restarts ADC auto-scan 15..0 (ADCON 0x2AF); state machine on 0xCD18 (table 0x936E2) |
| 0a1dca | `io_isr_cc23_rpm_out` | ISR CC23 (vector 0x37, bank 0xF330). Outside range 02 |
| 0a1e02 | `drv_isr_cc28_vss` | ISR CC28 (vector 0x3C). Outside range 02 |
| 0a1e7e | `knk_isr_cc12_window` | ISR CC12 (vector 0x1C, bank 0xF33A). Outside range 02 |
| 0a1f32 | `io_isr_cc8` | ISR CC8 (vector 0x18, bank 0xF33E). Outside range 02 |
| 0a20e8 | `io_isr_pwm` | ISR PWM (vector 0x3F, bank 0xF34A). Outside range 02 |
| 0a2176 | `can2_isr` | ISR XP1 (vector 0x41, bank 0xF34C). Outside range 02 |
| 0a2270 | `io_isr_cc17` | ISR CC17 (vector 0x31, bank 0xF35A): soft-PWM 100 ms channel (io_pwm_init). Outside range 02 |
| 0a22b8 | `io_isr_cc29` | ISR CC29 (vector 0x44, bank 0xF35E): soft-PWM 50 ms channel. Outside range 02 |
| 0a2302 | `io_isr_cc16` | ISR CC16 (vector 0x30, bank 0xF362): soft-PWM 10 ms channel. Outside range 02 |
| 0a234c | `io_isr_cc19` | ISR CC19 (vector 0x33, bank 0xF366). Outside range 02 |
| 0a24b6 | `io_isr_cc9` | ISR CC9 (vector 0x19, bank 0xF456). Outside range 02 |
| 0a2620 | `io_isr_cc30` | ISR CC30 (vector 0x45). Outside range 02 |

## 6. Program data region 0x90010–0x94000

| span | content |
|---|---|
| 0x90010–0x9004D | **program CRC record** (`tools/simtec_cks.py`): crc16 0xC160, n = 6 ranges 0x90210–0x9FFF9, 0xA0000–0xAFFFD, 0xB0000–0xBFFFD, 0xC0000–0xCFFFF, 0xD0000–0xDFF0D, 0xE0000–0xE8001; marker 0x5AA5 at 0x90044. Reflected CRC-16/ARC (table 0x93722), seed = word at the far pointer 0x90440 (→ 0x90052). The record itself, the ids and 0x901F0 are outside the checked ranges; the vector mirror is inside range 1. Checked by `sys_crc_check_a/b` (09ad0e/09b032) step by step from the scheduler idle hook `0dbb10`. Ghidra's function `09001f` is bogus. |
| 0x9004E–0x901EF | ids: "O758301C", "O7583065779356 56", "111O752083001" ×3; "SIMTEC75" at 0x90113, SW 0x0300 = 768 at 0x90120, "20.05.2008" at 0x90139 |
| 0x901F0–0x9020F | level-2 ROM test region list (4 far-pointer pairs): 0x9099C–0x90A5E (monitor map descriptors), 0xA3000–0xA88B4 (lib + level-2 monitor code), 0x73A00–0x73ADE and 0x7E5EE–0x7E9BC (monitor calibration). Used by `09a9c2` and task 0x57 `09aada`. |
| 0x90210–0x9040F | vector mirror, 0x80 × `JMPS` (§5) |
| 0x90410–0x9046B | boot entry table (§4) |
| 0x904EA–0x9067F | first 8 bytes: top addresses of the four memory areas the boot block tests and zeroes (boot `0x881A2`–`0x88276`); then the immobiliser cipher S-box `0x904F2–0x905F1` (`0e0a30`), the challenge multipliers `0x905F2` (`0e0c22`) and the CCP identification table `0x90602` (`0a99f0`) |
| 0x90680–0x9087F | CRC-16/CCITT table (poly 0x1021, MSB first), used by `0a9a64` |
| 0x90880–0x908C7 | 6-byte records {0xC3xx..0xC7xx, value, mask}: init table (CAN?) |
| 0x908C8–0x908D1 | small byte table 00 00 00 00 01 02 03 04 1E 1F |
| 0x908D2–0x90917 | near jump table into segment 9 (35 entries, 0x98D42…0x99782): `can_drv_process` switch |
| 0x90918–0x9099B | map descriptors (start of the descriptor area as listed in `cal_map.tsv`) |
| 0x9099C–0x90A5D | level-2 monitor map descriptors (0x909DA, 0x909E6, 0x909F2, 0x909FA …, data in cal 0x7E5EE–0x7E9BC); ROM-test region 1. Ghidra's `09099c`/`090a5e` are bogus. |
| 0x90A5E–0x90BDD | far pointer lists into calibration pages 0x1C/0x1D/0x1F (purpose open: measurement/DPID tables?) |
| 0x90BDE–0x90BF9 | 7 far code pointers for `0b008e` (task 0x61 state handlers 0xB05B0…0xB08BC) |
| 0x90BFA–0x92871 | map descriptors (`(data, x axis[, y axis])` far pointers into calibration; ~370 pointers), read with `tools.simtec_maps` |
| 0x92872–0x92DCB | FF |
| 0x92DCC–0x92DD7 | adaptive flash block: length word 0x055A, id "O7A8001C00" at 0x92DCE |
| 0x92DD8–0x92EF7 | soft-timer callbacks: 5 ms ×1 (0x92DD8), 10 ms ×26 (0x92DDC), 100 ms ×35 (0x92E44), 1 s ×10 (0x92ED0) |
| 0x92EF8–0x93137 | **task table**, ids 0x00–0x8F (§2) |
| 0x93138–0x93163 | event task table, 11 entries (§2) |
| 0x93164– | `io_odrv_cyclic` channel masks; then CAN tables (0x93282 API msg table, 0x933B2 ISO-TP ids, 0x933C2 message-object config, 0x933FC/0x9340E/0x93410, 0x93430 ext. address, 0x93432 default data), 0x93552 next-cylinder table, 0x935B0 ADC injection channels, 0x9360A ignition trap jump table, 0x936CA SPI dispatcher table, 0x936E2 tick-ISR jump table, 0x9370C four constants (prime injection mask, repeated sparks, teeth for the gap), 0x93712/0x9371A smart-driver config, 0x93722–0x93921 CRC-16/ARC table |
| 0x93922–0x93FFF | FF |

`sys_scheduler` uses the tables like this: the soft-timer loops index `0xF5EE + 2i` (counter) and `0x92DD8 + 4i` (callback,
read with DPP2 as 0xADD8/0xADDA, called through `0bfff8` = far call R4:R5); the dispatcher reads the task id from a
queue and calls `0x92EF8 + 4·id` (0xAEF8/0xAEFA); the event loop does `PRIOR` on `0xFDF4`, clears that bit and calls
`0x93138 + 4·(15−bit)`.

## 7. Calibration items read (range 02)

Only three scalars and one table; the scheduler, drivers and CAN stack are not calibrated.

| addr | name | value | use |
|---|---|---|---|
| 0x70417 | `c_ubatt_min` | 0 | `io_ubatt_eval`, U_batt > c → `0xFD8A.12` |
| 0x7041C | `c_ubatt_flag13_v` | 88 (8.8 V) | `0xFD8A.13` |
| 0x7041D | `c_ubatt_ok_hi` | 98 (9.8 V) | `0xFD8A.14` |
| 0x7174A | (table) | — | ADC ch12 linearisation table pointer set by `io_adc_lin_tab_init`, used by the 1 ms tick ISR |

Note for everyone: Ghidra shows indirect accesses (`mov rX,[rY]` with a RAM address in rY) as `DAT_07xxxx` because the
decompiler applies DPP0. `DAT_0735ee` in the scheduler is RAM 0xF5EE, `DAT_072f00` in the CAN driver is the CAN SFR
0xEF00, `DAT_073460` in `0d7a80` is RAM 0xF460. Rule: `0x7xxxx` with offset ≥ 0x3000 in a pointer access is usually
RAM/SFR `0xC000 + (x & 0x3FFF)`. These are not calibration reads (cal_map/functions.tsv list them as such).

## 8. Flags

### (a) Safety / protection
- **Watchdog**: internal WDT 30 ms, served only from the 10 ms scheduler slot. Any blocking of more than ~2–3 slots resets.
- **ADC alive check** in the 1 ms ISR: 200 ms without a fresh scan → logged reason 0x10 (`0xE7FC/0xE7FE`) → watchdog reset.
- **Level-2/3 monitoring is wired into the scheduler**: after the 200 ms start delay, tasks 0x32 (external watchdog Q/A
  over SSC, `099b88`), 0x57 (level-2 ROM test of 0x9099C–0x90A5E, 0xA3000–0xA88B4 and cal 0x73A00–0x73ADE,
  0x7E5EE–0x7E9BC) and 0x58 (level-2 torque monitor) run every 10 ms. `099a8c` arms their flow counters at the end of
  the startup delay. **A calibration edit inside 0x73A00–0x73ADE or 0x7E5EE–0x7E9BC changes the level-2 ROM checksum**;
  see notes 04 for what that triggers. The whole calibration is also covered by the cal CRC record at 0x73EE0
  (`tools/simtec_cks.py fix`).
- Program CRC is checked continuously in the idle hook (`0dbb10` → `sys_crc_check_a`) and sets `0xE750` bits/`0xFD94.5`.
- Sync loss: `crk_sync_mgr` stops capture and resets the injection (TRAP 0x68) and ignition (TRAP 0x69) ISR states.
- `0xE7E1..0xE7E6` (with complements) survive warm resets: `0xE7E1` is the code of the last error, `0xE7E2` the monitor's SRST counter, `0xE7E4` the error bits of the SPI link (`0a1a62`).
- Unused vectors are self-loops, so a spurious interrupt → watchdog reset.

### (b) Interactions with pedal maps, load-change damping, idle and fuel-cut tables
- **Time base for every "pass"/counter in the torque path is 10 ms** (tasks 0x80–0x88). A load-change ramp of N passes
  lasts N × 10 ms; an "every 4th pass" branch runs every 40 ms.
- `eng_state_machine` (idle / part load / overrun / fuel cut transitions, `0xCC01`) is **not** on a fixed 10 ms grid: it
  runs at the first crank segment after each 10 ms tick, so at idle (800 rpm) it runs every 37.5 ms and at 1000 rpm every
  30 ms. Any state-machine debounce counted in passes is therefore rpm-dependent: N passes = N × max(10 ms, 30000/rpm ms).
  That matters for the fuel-cut entry/exit and the overrun → idle hand-over (rev hang, lift-off jolt).
- The torque chain order inside one 10 ms slot is fixed: idle target (0x80) → pedal demand (0x81) → losses/anti-stall
  (0x82) → coordinator + load-change damping (0x83) → … → throttle setpoint, air/spark split, anti-jerk (0x86). The
  state machine (segment task 0x15, Q1) usually runs between two of these slots, so a state change is seen by the torque
  path at the next 10 ms slot (≤10 ms latency on top of the segment wait).
- The level-2 monitor (task 0x58, 10 ms, 4 slots → 40 ms per check) compares against its own pedal map: an edited main
  pedal map that asks for more torque than the monitor's map allows will be flagged (notes 04).

### (c) Driveability complaints
- **Pedal lag**: the pedal → throttle setpoint path is one 10 ms task chain; the scheduler adds at most ~10 ms
  (sample at the start of the slot, Q2 runs after Q1). Nothing in range 02 adds a filter; any lag is in the torque
  calibration (filters/ramps counted in 10 ms passes) or the throttle controller.
- **Rev hang / lift-off jolt**: see (b). At low rpm the state machine reacts in 30–40 ms steps; a fuel-cut entry delay
  counted in state-machine passes is ~4 × longer at idle speed than at 3000 rpm.
- **Second idle point ~500 rpm / stall behaviour**: when the engine stops, the angle ISR raises the segment event once
  (sync lost), so all segment tasks (including `eng_state_machine`) run one last time with rpm = 0 (`0xF744 = 0xFFFF`).
  While no crank signal is present (`0xFD8C.6` = 0) the scheduler rotates `v_seg_cyl` 0..3 every 10 ms and calls
  `0a9850` + task 0x23: per-cylinder work is emulated on a 10 ms grid at standstill.

### (d) Surprises
- The scheduler's "10 ms" divider counts **5 ms** ticks (`/2`), the hardware tick is 1 ms (CC26), not 10 ms.
- Two tasks (0x06 at 5 ms, 0x42 at 5 ms) are the only 5 ms work: 0x06 (`0d7a80`) snapshots `0xFDB6/FDBA/FDBC` into RAM
  0xF460.. every other tick and queues 0x25/0x26 (so those run at 10 ms); 0x42 is a diagnostic fault check (`0c7b78`).
- `eng_state_machine` is gated by a flag from a 10 ms task but executed in the segment task (see b).
- The ADC is triggered by software every 1 ms (auto-scan 16 channels, PEC2 to RAM), not by crank angle; per-segment ADC
  averages are built in the tick ISR (ch12 through a linearisation table, ch13 raw) and swapped by the angle ISR
  (`0xFD18`). These sums (0xF69E/0xF6A2 and 0xFCB2/0xFCB8) are probably MAP and throttle/pedal per-segment averages.
- Decompiler DPP0 artifact on pointer accesses (§7).

## 9. Open questions
- What are tasks 0x00–0x03, 0x16–0x18, 0x5B, 0x5C, 0x67, 0x71, 0x8C, 0x8D (the per-segment work)? Names belong to the
  owners of their ranges; the table in §2 gives the schedule.
- The crank/cam/ignition/injection ISRs (0x9C612–0xA2700) have no Ghidra functions. Creating functions at the vector
  targets (tsv rows) and at the CC24 state addresses (R4 values 0x9CB34, 0x9CB6E, 0x9CB96, 0x9CBAC, 0x9CC7C, 0x9D3C8 …)
  would let them be decompiled.
- Event bits 8, 9, 11, 12 handlers (`0ab2ce`, `0d5dac`, `0a97e2`, `09b76a`): purpose open.
- Exact fcpu: 749 T8 ticks per 4 ms implies 23.968 MHz if the tick is meant to be exactly 1 ms; with a 24 MHz clock the
  tick is 0.9987 ms. Either way the scheduler times are 1 ms/5 ms/10 ms within 0.13 %.
- `0ce338` reads a pin (bit 7 of SFR 0xFFCC) as a coding input that sets `0xFDE8.15`, `0xFD66.5` and copies cal 0x702F7:
  which variant does it select?

## 10. Cross-references (used by range 02, defined elsewhere)
- `0bfff8`: far call through R4:R5 (scheduler/timer/event dispatch).
- `0a4504` `lib_div_shl16_rnd_sat`: CPU load computation.
- `0d53fa`: startup-delay early end (KL15 on and `0xFDE2.10` clear).
- `099a8c` (range 03): arms the level-2 / external-monitor flow counters; `09a9c2` level-2 ROM test init; `099b1c`,
  `099b34`, `099b5c`, `099a4c`, `099a56`, `099a76`: complement-pair helpers for reset counters and the warm-start word.
- `0dbaf4` (10 ms direct call, before the slot's tasks): `obd_fault_report(0x5D, 1)` when bit 2 of the byte at 0xF1DE (pointer access, ESFR area; decompiler shows 0x731DE) is set.
- `0dbb10` (idle hook): incremental program CRC (`sys_crc_check_a`) and fault bits in `0xE750`.
- `0a9850` (task 0x68 too): per-cylinder handler called with `v_seg_cyl` at standstill.
- `0dcc36`: application init at boot (NVM/adaptive restore). `0dcd76` (task 0x1B): application init, sets `0xFDC6.3`.
- `0d4ef4` `sys_powerdown_reset`, `0e0022` adaptive flash block write, `0e0514` (boot entry 6).
- `0b2190` `nvm_adapt_block_rewrite` calls `io_adc_stop`, `sys_hw_resume`, `io_pwm_init/stop` around a flash rewrite.
- Diagnostic device control at 0xB92xx–0xB93CE (inside `diag_devctl_stop_all` 0b908a's neighbourhood, no function yet)
  calls `inj_hw_off`, TRAP 0x68 and `inj_force_closed/open`; `0db33a` (1 s soft timer 4) calls
  `ign_test_pulse`; `0db4aa` (100 ms timer 31) calls `inj_test_pulse`.
- CAN users of `can_api_request`: `0ad2c8` (task 0x73), `0ad60e`, `0ad75c` (task 0x4B), `0ade48`, `0aff14`, `0b0000`,
  `0b008e` (task 0x61), `0b1b80` (0x55), `0b1c30` (0x56), `0b20e6`.
