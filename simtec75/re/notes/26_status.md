# 26 · What the ECU was doing at the pedal transitions

19 December 2026, EET. Z16XER O758301C manual, SA58300A custom v2.
[Driver timeline](../../../../traces/drives/2026-12-19_1725_v2/findings.md) ·
[second recording](../../../../traces/drives/2026-12-19_1842_v2/findings.md) ·
[offline analysis](../../../../tools/drivelog/status_review.py).
Run `python3 -m tools.drivelog.status_review --detail` from the repo root.
The 17:25 and 18:42 drives supply the examples. The earlier 00:59 v2 drive
adds independent examples to the screens. Times are adapter receipt times.
All torque values are ECU requests or estimates in Nm.

## Recovering the switch observations

[0b015c](../decomp/0b015c.c) builds C761–C768. [0b0760](../decomp/0b0760.c)
sends them as 0x300 every 100 ms, with earlier sends on selected changes.
Byte and bit indices start at zero. Passive logging and dashboard sessions
already include this frame, even when diagnostic reads focus on other pages.

| Field | Source | Matching diagnostic observations |
|---|---|---:|
| b0.5 brake, b0.4 test contact | FD40.8 and .9, both suppressed by power flag 15 | 5,401 and 5,400 |
| b3.6 idle indication | FDBE.2 with rpm/32 ≥ 13 and cruise FD3C.14 clear | 14,508 |
| b3.2 cut indication | FDBE.5 | 14,521 |
| b4.6 clutch | FDC4.5, debounced switch on this car | 5,381 |
| b1.1 oil change due, b1.0 oil life low | FD64.7, FD64.8 | not compared |
| b2 remaining oil life, 0..255 = 0..100 % | CB21 | not compared; `00` in every drive 2026-12-18 to 12-23 |
| b5–6 consumption counter | big-endian D1DC, high word of D1DA:D1DC | no independent reference |

Of 59,407 frames, use adjacent agreeing indications either side of a
diagnostic sample, each within 180 ms, rpm above 500. Compare switches with
FD40, idle and cut against CC01 states 2 and 5. **Zero disagreements** in
the eligible comparisons. The counts are per field and include repeated
observations. The checks exclude ambiguous edges. They validate decoding
on these drives, without measuring switch latency. For the clutch see
[0b2c5e](../decomp/0b2c5e.c) and [0b4d7e](../decomp/0b4d7e.c).
FDC4.5 can include a software indication FD3A.11. On v2 the software detector requires a speed byte above 255 (7042F),
so this path cannot arm. The physical input uses three samples for debounce.

## The two marked shocks and the smooth downshift

| Pedal first zero | Last clutch up, CFF2 | First pressed, CFF2 | First idle indication |
|---|---|---|---|
| 18:09:12.313 | 12.603, −14.75 | 12.649, −14 | 12.939 |
| 18:15:35.728 | 35.903, −11 | 35.939, −14.75 | 35.787, still +9.5 |

The 649 and 899 ms diagnostic brackets narrow to **46 and 36 ms**.
In both the estimate was negative by the last unpressed report. Neither
shows cut in the next second. At the first mark rpm rises 1550 → 1591
across the bracket and to 1666 by 12.743. Anti-jerk was sampled active
at 12.173 and 12.743, with a separate zero correction at 12.463. At the
second, idle feedback was on at 35.928 and anti-jerk permission and activity
were clear by 35.997. Both had already reached negative E58A before the
first pressed indication. Clutch travel, plate separation and transmitted
load remain unknown. The shared observation is unloading under estimated
engine braking. Idle entry comes in **opposite order** relative to the switch.

[0b5368](../decomp/0b5368.c) tests a filtered pedal rate D1B4. Add 128
times the count change with signed saturation, then multiply by the byte
from 90D9E or 90DA6 according to the previous sign. Divide by 256
[toward zero](../decomp/0a4970.c). The ordinary arming path needs rate
below −1638 and CFF2 − E4E6 above 5 Nm together, plus clutch, temperature,
age and other checks. Firing then needs an rpm rise. Approximate each
10 ms pass by a 0x110 sample, CB35 by CB36, E4E6 by capped E4EA.
Minimum rates within 100 ms of the brackets were −55 and 0. Neither
window from −400 to +1000 ms around release had both necessary inputs.
No FD40.15 was sampled. Brief activity between samples is still possible.
On the explicitly smooth **17:49:16** downshift the rate reached −3003,
the joint test passed and FD40.15 was actually set at 16.226.
The audible shock is a poor label for the ECU's flare detector.

## Why some releases take a different path

[0c8390](../decomp/0c8390.c) computes E740 as idle target E16A plus the
manual 7CE68 table. [0d997c](../decomp/0d997c.c) tests that boundary on
release from part load. Its C output misrenders bit-field instructions.
Check the assembly, e.g. 0d9c34 selects bit 5 among the low six FDBE bits.

Keep the [note 24](24_handover.md) screen for sustained releases at ≥6 km/h
with diagnostic evidence of engagement, then require continuous 0x300
coverage with both brake contacts and clutch clear from −350 to +750 ms.
**96** survive. For **72** with coolant at the top table row, current idle
target, no idle or cut indication at −150 ms and status in the next 200 ms,
compare rpm at release to the entire range of warm offsets. No ratio
inference is needed.

| RPM relative to idle target | Idle indicated at last status sample through +200 ms |
|---|---:|
| below +550 | 19/19 |
| +550 to below +700 | 2/9 |
| +700 or more | 0/44 |

At a 780 rpm target the warm boundary lies between 1330 and 1480 rpm.
The rougher 17:59:12.503 release at 1655 rpm first showed idle **719 ms**
later at 1473 rpm. The preferred 17:59:26.941 release at 1212 rpm showed
it **35 ms** later. Neither had cut or a clutch transition around release.
But the very abrupt 18:03:26.990 release also showed idle within **22 ms**
while CFF2 was still +46.5. Entering idle quickly does not guarantee
smoothness. The starting load and subsequent torque change also matter.

## What happens after the request falls

In 74 of the 96 releases, E58A and the first subsequent CAN request were
both ≤−10 within 750 ms. CFF2 was **still positive in 34**, including 31
with the last idle and cut flags both clear. In all 34 the first CFF2 ≤0
appeared with no intervening cut indication or CAN request above −10.
From the first qualifying E58A read the residual interval ranged from
**30 to 509 ms, median 162 ms**. This measures the recorded remainder.
E58A is sparsely sampled. Its true crossing can precede the read, and it
can change again between reads. No wheel torque or actuator delay follows
directly from these times.

For **17:50:05.182**, “power going away in two steps”, the code constrains
how early drag could be declared. [0dc484](../decomp/0dc484.c) computes
two different efficiencies.

* E764 uses CC1F, saturated optimum C919 minus **final angle CC1B**.
  See [low](../decomp/0dc0f0.c) and [high](../decomp/0dbc5e.c) rpm
  calculations, normally averaging four cylinder angles.
* E76A uses CC1C, saturated C919 minus CC23. CC23 uses C906 plus the
  **filtered** CB7A offset CC22. This feeds [air coordination](../decomp/0d12a2.c).

After run-up [0ab526](../decomp/0ab526.c) uses CFF6 = E764 × E670 × CFD8
in Q15. The two identical spark curves 92826/9282E top out at unity.
[E670](../decomp/0d3c70.c) is at most unity and [CFD8](../decomp/0aab24.c)
uses 16 unity words at 7AA98 on v2. Where indicated torque is positive,
**E55C ≥ CAN CFF2 + CAN loss magnitude** to model rounding precision.
[CAN](../decomp/0b066e.c) truncates both fields down. This is a lower
bound on the ECU's predicted charge torque, conditional on aligned model
values and negative signed loss.

Mode 3 [drag logic](../decomp/0d108a.c) sets FD6E.13 when E578 ≤ E550
and E55C ≤ [E552](../decomp/0d123e.c). Before cut, E552 is the larger
of 7E18C plus the 7E1EC compressor term and the 7E27C combustion minimum,
plus 709C2 (11 Nm). At **05.461** E58A reads −21.28 while the bound is
**38.75**, above the **30.125** threshold assuming zero compressor torque.
All 721 compressor samples in the drive were off, none within 10 seconds
before this event. At a hypothetical −16 Nm A/C load the threshold would
be about 40.9 Nm. At 05.741 the bound has fallen to 21.25. We can exclude
a fresh ordinary assertion at the first sample under the zero-load
assumption. The latch has hysteresis, other entry paths exist and neither
the actual assertion time nor the second sensation can be recovered.
The v2 450 ms timer at 7D600 is only one entry condition.

## State, injector staging and pedal reversals

The first cut indication was **17:50:06.302**, 1.12 s after release.
The counter advanced from 20815 then to 20820 at 06.714 and stayed flat
from there. [0b67f2](../decomp/0b67f2.c) integrates a scaled injector-time
delta, with startup suppression and wrap. It cannot measure combustion,
actual LPG flow or individual skips. Among 22 continuous cut spans ≥1 s
with clear switches and at least 300 ms of final plateau, median times to
the last observed counter change were 394, 407 and 401 ms in the three
sessions respectively. One span had no further change and counts as zero.
A partial pattern can have a flat counter before the sequence ends.

[0d997c](../decomp/0d997c.c) and [0bb0dc](../decomp/0bb0dc.c) resolve
the reversal question in note 12. `Transitions.ramp` enumerates the v2
manual words, subject to the normal entry gates and overrides.

* Mode 1 into cut uses masks 00, 00, 89, 6E then FF. While entering cut,
  a return to part load or coasting **bypasses** the return sequence
  (CC02 was 1). The ordinary request returns to zero skipped events.
* From settled cut, mode 2 coasting uses 88, 40, 00, 00. Mode 3 on
  pedal uses four zero masks. The two nonzero v2 return words therefore
  cannot explain every hesitation on reapplication. If idle changes to part load mid-return,
  0d997c switches mode 2 to 3, clears the hold and calls the stepper
  with the remaining row count. The overrun → part-load branch has
  no corresponding rewrite.
* On re-entry to cut during return, 0d9c90 writes 4 − old CC03 and
  clears CC04. The stepper predecrements and indexes 3 − new CC03.
  Thus old CC03 = 2 starts at row 2 (89 then 6E). These are row indices,
  independent of how far the current hold progressed.
* [0d5812](../decomp/0d5812.c) decrements a nonzero hold and returns
  from that branch. A **later** call advances the row. The 10 ms path
  [0ce7d2](../decomp/0ce7d2.c) → [0d3a22](../decomp/0d3a22.c) →
  [0d0ce4](../decomp/0d0ce4.c) also calls the stepper. Each of four
  8-segment holds can therefore have additional dispatch latency.
  An early mode 2 cancellation uses rpm gradient or E16C ≥ 0 (idle target
  minus rpm when updated). See [note 19](19_inj_ign_outputs.md).

For shorter reversals require ≥0.5 s on pedal, 0.1–1.5 s at zero,
≥0.5 s back on, ≥6 km/h, continuous CAN and clear clutch/brakes from
−300 ms through 500 ms after reopening. **16** qualify. Three showed cut
during release. One estimate fell another ≥5 Nm after reopening
(18:03:10.808, −1.5 → −7 → +2). Fifteen were positive at the end.
The exception at 17:42:04.317 started with a one-count touch from cut.
The screen misses sub-100 ms contacts, near-stationary crawling and
oscillatory taps. These are descriptive counts, without comfort labels.

## Anti-jerk permission

[0baece](../decomp/0baece.c) sets FD4C.1 when **either** CD26 (disable
mask) or C92F (cut count) is nonzero. Even a staged row with a nonzero
count can therefore inhibit [0d2758](../decomp/0d2758.c) via FD70.13.
On inhibit release it sets the restart bit and loads CBA4 from 70337
(3 passes). Permission is recalculated when the counter is zero.
It separately requires FD4E.2 idle feedback clear, 800 < rpm < 6500
and the other variant and intervention gates. FD70.10 activity, E5FA
command and delivered spark effect are three further questions.

| Surrounding status | FD70 reads | Inhibited | Allowed | Active |
|---|---:|---:|---:|---:|
| Idle indicated for ≥200 ms before and 100 ms after | 1,259 | 1,030 | 0 | 0 |
| Cut indicated for ≥600 ms before and 100 ms after | 100 | 100 | 0 | 0 |
| Pedal positive, clutch, brakes, idle and cut clear from −200 to +100 ms | 833 | 14 | 813 | 113 |

Counts are reads, dominated by 17:25. The 229 idle reads without
inhibition or permission illustrate why a clear inhibit bit is insufficient.
There are no FD70 samples during the 18:52 rocking. Anti-jerk can work
on this car, but how much authority it had in that event remains unknown.

## Testing the moving pedal floor forward

Use [note 24](24_handover.md) and [note 21](21_v2_replay.md) with measured
rpm, idle target, cap and whole-Nm loss as a proxy for E648. Start the
filtered factor at zero, test four possible 40 ms scheduler phases 10 ms
apart and score stable uncapped pedal samples against the floor inferred
from CAN. These are short conditional replays using measured inputs.

* **17:43:29–29.83** with clutch switch pressed. Starting at 27.88,
  median absolute error was **0.22–0.41 Nm** with the part-load filter
  versus 3.75–3.81 using the raw rpm curve. A 129 ms gap falls during
  initialisation before scoring. The falling request is largely reproduced.
* **18:08:45.50–47.70** after the crawl. Starting at 45.376 with the
  replayed +13.5 Nm idle integral decaying after exit gave **0.65–0.94**
  versus 6.10–6.53 with no carryover. Direct D3B8 is missing.
* **18:52:23.4–27.9**. All 45 status frames have clutch, brake, idle
  and cut indications clear. Fit the [same 1.4 Hz component](22_powertrain.md)
  to each 40 ms series after starting at 18.141. Observed request amplitude
  1.18–1.25 Nm, replay 1.03–1.09. Freeze pedal at count 16, retain
  measured rpm, cap and losses and the replay still gives **0.86–0.88**.
  Using the unfiltered floor with that same fixed pedal raises it to
  **2.74–2.78**. The measured speed variation can feed back into demand
  without foot movement. This experiment supplies the measured oscillation
  as input. It cannot identify its origin or predict a changed car.

The highest-value missing observation is still **delivery** on naturally
smooth and rough releases. Follow E58A → E518 → E55C and CFF6 with the
[existing fixed reads](../../../../docs/ECU_DASHBOARD.md). Passive status
provides switch and cut timing alongside them. Check E4D6/E4DA/E648/D3B8
separately for the first pedal step, then FD70/E5FA if rocking recurs.
Do not infer clutch torque, actual spark timing or wheel force from CAN.

## Can wheel motion resolve the rocking?

[0b07de](../decomp/0b07de.c) sends the integer speed CBC6 shifted left
seven bits in 0x410 bytes 1–2. Dividing by 128 cannot recover fractions.
The last four bytes are D162 and D164, two 16-bit distance accumulators.
[0b29d0](../decomp/0b29d0.c) handles source validity, 14-bit input wrap
and scaling by C8B4. Do not assign a wheel corner or assume continuity
across a reset. From 18:52:23.4 to 27.9 the 45 frames have only **seven**
increments of 126 per channel across 44 intervals. That is roughly one
increment per oscillation. The distance fields cannot resolve its shape.

[0b293e](../decomp/0b293e.c) chooses a valid wheel speed, and on the
normal CAN path [0d410c](../decomp/0d410c.c) computes E694 from D160
and C8B4 before truncating to CBC6. The optional `--focus wheels`
records E694 (units 1/128 km/h), E5FA and FD70 within the existing
diagnostic budget. Confirm the effective resolution and gaps against CBC6
on a future recording. Source filtering and wheel slip still limit this
measurement. Compare repeated oscillations in fine speed, rpm and phone
motion before treating any frequency as a physical resonance.
