# 25. A/C compressor cut-outs (`ac_compressor_ctrl` `0ae5f2`), 2026-12-20

Read from the decompiled code (`decomp/0ae5f2.c`, helpers `0aeeb2`, `0aeefe`, `0aef42`, `0aef9e`). Every calibration item
named here is in `symbols/21_decomp_reading.tsv` with its value in `SA58300A`. Timer units come from the timer groups in
note 02: `0xF5F0..` 10 ms, `0xF624..` 100 ms. A/C pressure `0xC74D` has no established unit. Owner complaints this
touches: A1, A2 (A/C in traffic), E19 (load pulling the revs down), E6 (idle with load).

## What drops the compressor (stock values)

| Cut-out | Flag | Condition | Ends |
|---|---|---|---|
| Coolant hot | `0xFD9A.4` | coolant (q2) > `c_ac_overheat_ect_q2` | below it minus `c_ac_overheat_ect_hyst` |
| Pressure high | `0xFD9A.2` | pressure > 155 | < 120 |
| Pressure low | `0xFD9A.3` | pressure < 14 (12 in the `0xFD32.7` case) | > 16 (14) |
| Ambient cold | `0xFD2A.4` | only in the `0xFD32.7` case: ambient < −3 °C | > 0 °C |
| **Idle droop** | `0xFD9A.8` | (idle target − rpm) ≥ **300 rpm**, or ≥ **200 rpm** while rpm falls faster than about 800 rpm/s (gradient < −25) | droop ≤ 48 rpm, then a **3.0 s** restart delay |
| Full load at very low revs | `0xFD9A.7` | full-load enrichment `0xFDC2.10` with rpm < 512, practically never | rpm > 576; the 15 s timer `0xF658` only blocks new full-throttle and pull-away cut-outs, it does not hold the compressor off |
| WOT | `0xFD2C.2` | rpm/32 < `c_ac_wot_rpm32_max` = 0, so **never** | — |
| Pull-away | `0xFD2C.3` | manual only, speed < 2 km/h and pedal above `m_ac_pullaway_ped_on`(rpm) | pedal below `m_ac_pullaway_ped_off` or speed > 3 km/h; duration counter 1000 |
| Low-speed full load | `0xFD9A.6` | manual and automatic (Easytronic has its own branch): speed < 20 km/h and pedal > 96 % (the IAT test is 254 = off, the pressure test is 0 = always true) | speed > 25 km/h or pedal < 80 % |
| Brake vacuum | `0xFD2C.6` | with A/C on and the modelled brake-booster pressure `0xD10E` above `m_ac_pman_limit` (50 kPa absolute, 55 at 100 kPa ambient): manifold pressure above the limit but below `0xD10E + m_ac_load_pman_add`, i.e. dropping the compressor load could refill the booster | 4 s timer, then checked again |
| High rpm | — | not engaged above 5,920 rpm when off | — |

The relay closes 1.0 s after the request (`c_ac_relay_on_delay`) and opens 1.5 s after it ends (`c_ac_relay_off_delay`).

## Switch-on reserve (`ac_switch_on_reserve` `0d2366`)

When the compressor is switched on the air path gets a torque reserve `0xE5F4` for a fixed time, then it drops to 0
whatever the rpm does: at idle 480 (15 Nm at 1/32 Nm) for 2.0 s with the local switch (`c_ac_on_reserve_passes` = 100
passes of 20 ms), 1.5 s with A/C over CAN; off idle it comes from the rpm curve `0x924D0` (`0x924D8` for CAN). The
steady compressor load after that is left to the idle controller and the learned A/C idle cells (note 07).

This car's configuration word (DID `0x2E` = `C5 14`, read as `0xC514`) has A/C type 1 in bits 10–11: the ECU runs the
compressor relay itself and `0xFD74.12` (A/C over CAN) is clear, so the local-switch values above apply, and the
compressor torque comes from map `0x924B4`(rpm, A/C pressure) in `ac_torque_load`, not from the CAN value `0xD14A`.

## Why it matters for the complaints

- The idle-droop cut-out is how the stock calibration protects idle against the compressor: it does not stop the
  compressor until the rpm is already 200–300 rpm below the target. In traffic that means a visible dip each time, then
  the compressor drops for at least 3 s and comes back with another load step. That is consistent with A2 (hard to
  drive in traffic with the A/C in hot weather), but nobody has logged `0xFD9A` on the car yet, so it is not shown.
- The pull-away cut-out exists and is manual-only (`c_ac_pullaway_manual_only` = 1); v2 changed its pedal thresholds
  (`m_ac_pullaway_ped_on/off`).
- Next check (read-only): log `0xFD9A` (DPID 03 byte 3 per note 05), rpm and the idle target `0xE16A` with the A/C on
  in traffic, to see whether bit 8 fires and how deep the dips are before it does.

## What the compressor does to the pedal (2026-12-24, complaint A5)

`tq_loss_model` puts the compressor torque into two losses: the live one (`0xE646`), which turns the wanted net torque into engine torque, and a
filtered one (`0xE648`), from which the bottom and top of the pedal range are made (`0xE4D6`, `0xE4CC`). The second has a weight for the loads,
**`c_tq_loss_e4bc_gain` `0x701AF`, 255 = all of it, in every O7583 file.** So the ECU could hide the compressor from the pedal, but does not: the
same foot asks for as much less as the compressor takes. Simulated in 2nd with v7 (`python aircon.py v7 v7+ag=160 v7+ag=128` in `custom/v6_study`):

| A/C pressure, raw | weight | pedal for zero torque at 1500 / 2000 rpm | Nm at 11 %, 2000 rpm | fuel cut after lift-off | lowest rpm setting off, median / worst fifth |
|---|---|---|---:|---:|---:|
| off | any | 5.5 / 8.8 % | 8 | 0.74 s | 875 / 770 |
| 45 (cool day) | 255 | 6.1 / 10.2 | 3 | 0.72 | 903 / 779 |
| | 160 | 5.7 / 9.5 | 5 | 0.76 | 920 / 798 |
| | 128 | 5.5 / 9.3 | 6 | 0.82 | 926 / 806 |
| 90 (warm) | 255 | 9.0 / 12.1 | -5 | 0.73 | 861 / 708 |
| | 160 | 7.6 / 10.9 | 0 | 0.81 | 899 / 749 |
| | 128 | 7.2 / 10.4 | 2 | 0.93 | 918 / 771 |
| 150 (map end) | 255 | 10.4 / 13.7 | -12 | 0.72 | 822 / 602 |
| | 160 | 8.4 / 11.8 | -4 | 1.09 | 884 / 702 |
| | 128 | 7.8 / 11.3 | -1 | 1.40 | 902 / 743 |

- **Limit:** at 96 the fuel is no longer cut on lift-off at pressure 150, so 128 is too near the edge. 160 is the sensible lowest value.
- The A/C-off column does not move: alternator load read 0 while driving (2026-12-18/19). Only the radiator fan (3.9 Nm in stage 1) would shift by about 1.5 Nm.
- Level 2 compares the two losses (30 Nm allowed): 16 Nm at most with 160.
- **It does not soften the jolt.** With the compressor the engine brakes harder in the fuel cut (-27 to -44 against -21 Nm), so the step back is larger:
  kick 0.27 to 0.41 against 0.15 m/s2, whatever the weight. The A/C part of the least running torque (`0x7E1EC`) changes neither.
- The compressor torque map itself is about right on a cool day: at steady idle the unexplained torque is the same with the A/C on and off (-1.6 and -1.3 Nm).
- Pressure was not logged on 2026-12-24; 45 fits the recorded loss. The `check` recording reads the compressor torque (`ac_load`) since then.

**`0x701AF` is not a fix for A5 (dropped 2026-12-24).** The owner pointed out that the complaint is smoothness, not power. Compared fairly, the driver
presses until the car pulls the same and then moves the foot by the same amount (`python smooth.py v7 v7+ag=160`, 2nd and 3rd gear, 18 cases, medians):

| A/C | weight | pedal held | foot +-2 %: swing | lift 1.2 s and back: shake / rise in 0.1 s |
|---|---|---:|---:|---:|
| off | 255 | 8.8 % | 10 Nm, 0.17 m/s2 | 0.45 / 0.49 m/s2 |
| 45 (cool day) | 255 | 10.3 | 11, 0.20 | 0.46 / 0.54 |
| | 160 | 9.4 | 11, 0.20 | 0.47 / 0.57 |
| 90 (warm) | 255 | 12.5 | 16, 0.30 | 0.47 / 0.61 |
| | 160 | 11.3 | 16, 0.33 | 0.54 / 0.55 |

- Warm weather makes the car touchier, because the foot rests further along, where the pedal curve is steeper. The weight does not cure that.
- Clutch switching while driving was checked on the v7 drive and is [not the cause](../../../../traces/drives/2026-12-24_1532_v7/findings.md).
- Back-to-back on a cool evening (5.6 to 8 Nm while driving), presses and lift-offs in 2nd shook [no more with the A/C on](../../../../traces/drives/2026-12-24_1715_v7/findings.md). At full throttle the compressor did drop out, twice, and was back within 2 s.
- On a cool day the simulation shows hardly any difference with the A/C, while the owner felt a large one. **So the cause is still open.** Not simulated:
  the real compressor load following the revs.
- The compressor is switched by a clutch (`L7`, relay `K5`, TIS2000 `P11496`): on or off. Only the load while it is on varies, with pressure and revs.
