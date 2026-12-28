# 55 Crank and cam: synchronisation, tooth handling, cam timing

Package 51, 2026-12-25. Rows: `symbols/51_crank_cam.tsv`. Read in the program O758301C only; nothing was tried on a car.

## How it fits together

1. **Teeth.** The crank wheel has 60 - 2 teeth, 6 deg each; the ECU counts 120 per engine cycle. The hardware stores each
   tooth time in a ring of 18 (0xF758). The code to run per tooth hangs on `trap 0x60`: each step names the next one.
2. **Start.** First tooth (09cb96), second tooth (09cbac), then 7 good teeth in a row (09cc7c). Then the ECU waits for the
   gap (09ce14). The intake cam level at that **first** gap tells which half of the cycle it is, and the engine is
   synchronised. That takes at most about one crank turn after the good teeth.
3. **Running.** Teeth 56/116 set a guard timer, 58/118 stop the real tooth input while T6 makes the 2 missing teeth, 60/120
   switch it on again, 1/61 check that the gap was right. Teeth 2/32/62/92 give the half-turn time, 22/52/82/112 pick the coil.
4. **Bad crank sensor.** The intake cam interrupt (09c612) can run the engine alone: from its 4th edge if the crank never gave
   7 good teeth, from the 5th if there is still no sync. If the crank fault is active and the cam is fine, the next start uses
   the cam only (0xFD8C.15). This is a backup, not a quicker start.
5. **State machine** 097fb8 (0xF3BE, 0 to 5) starts and stops all of this with the ignition.

## Bits 9 and 10 of 0xFD8C

- **Bit 9: position roughly known before full sync.** Set when the intake cam level changes between two teeth while teeth are
  being counted (09cce4, 09ce3e). The tooth guess 0xCD46 is put right at the same moment. The injection interrupt then places
  the first injections at the right tooth, not a fixed 30 teeth ahead (09f37a, 09f39e), and plans again when the bit changes
  (09f572). The oil pressure check takes it as "engine turning" (0dba8a). Cleared at capture start and at each new count.
- **Bit 10: the crank sensor has worked.** Set after the 7 good teeth (09cd14), cleared only at capture start (0942d0). Used
  only when running on the cam alone (0b30b8): set = P0335 symptom 4 (signal became unusable), clear = symptom 3 (no usable signal).

## Smaller facts

| Item | What the code does | Evidence |
|---|---|---|
| Sync | the first gap decides. The check over several gaps never runs: 0xCD44 counts only when 0xFD90.1 is set, and that is set only when 0xCD44 is not 0 | 09ce14, 0942ea |
| `cam_sync_lost_check` | can never report P0340, for the same reason (P0340 comes from `cam_in_monitor` 0b3198); 0xCE0C bit 5 is never set by it | 0b3292 |
| Slow flag, stop | 60 ms per half turn = 500 rpm; 1 s = 30 rpm | 09d978 |
| Stall | after 23 overflows on the cam alone or before the first tooth; 2 with teeth, 1 when synchronised | 09dd4e to 09dd70 |
| 0xF750 = 0xC0C0 | gap (2.2 to 5.5) before 7 good teeth | 09cc7c |
| `crk_isr_caprel` 09dc56 | inside / outside the gap | 0xFD8E.11 set at 09d73e |
| `v_cam_*_test_*` 0xD4DC, 0xD4EC, 0xD4ED, 0xD610, 0xD620, 0xD621 | workshop cam test: step and travel times | 0befe8 to 0bf152 |
| 0xD4F7, 0xD4F8, 0xD62B, 0xD62C | forced valve drive and its value; nothing sets them, `cam_force_drive_clr` 0bf624 clears them | 0c0358, 0c0526, 0c0724 |
| 0x700F9 | angle limit, 0.375 deg per count (0.75 deg) | 0bfab0 |
| `v_cyl_cut_pattern` 0xC92F, `v_cyl_cut_pattern_req` 0xCBB6 | row in mask table 0x7194A | 0bb0dc, 0d3c64 |
| 0x9370C | four separate things: prime injection mask, repeated sparks (2), teeth for the gap. Only the last byte and the word are about the crank | 095ffe, 09fee0, 09ff5e, 09430a, 094302 |
| 0xF61C | entry 22 (0x16) of the callback table at 0x92DDC | 0x92E34 = 0b3018 |

`v_cam_in_park_corr` 0xD416 and `v_cam_ex_park_corr` 0xD54A are the learned park corrections.
In `0ca6c8`, `mov r13,#0xe666` is the number 0.9, not a use of RAM 0xE666.

## Skip patterns in the rev limiter

Stability control and the soft rev limiter ask for pattern 2, 4, 6, 8. Through 0x7194A these skip 4, 1, 3 and 8 of 8 injections.
Less wanted torque therefore does not always mean more skipping. This agrees with note 53, checked here from the code side.

## Still open

- **0xC1E1**: that it is the valve's own temperature in raw - 40 follows only from the map and its uses. A measurement at the valve would settle it.
