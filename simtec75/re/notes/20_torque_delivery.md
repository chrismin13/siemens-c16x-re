# Torque delivery and anti-jerk audit · 2026-12-19

Checked the saved C166 disassembly for O758301C against the Z16XER SA58300A
stock and custom v2 calibration files. Addresses below are ECU addresses.
The program file begins at 0x90010. Calibration offsets are relative to 0x70000.
The saved pseudocode occasionally loses an operand, e.g. the add at 0ab570.
Use the register loads in the listings.

## What CAN 0x120 actually compares

- [0b066e](../decomp/0b066e.c) packs CFF2 and E4EA as two 12-bit fields.
  Decode each as raw / 4 − 200 Nm. Byte 4 is floor(abs(E646)/32) in whole Nm.
  The decoder is correct. The two signals follow different paths.
- [Task 81](../decomp/0ce720.c) runs [0d0bde](../decomp/0d0bde.c) every
  other 10 ms pass. E4E6 interpolates between the dynamic floor E4D6 and
  E4CC using final demand E5EE. E4EA = min(E4E6, E4D4) is the broadcast
  copy. [Damping](../decomp/0d1538.c) follows E4E6 itself to produce E58A.
  A 100 Hz broadcast can repeat a 50 Hz request. A changing floor or rpm
  can change the request with a steady foot.
- [Task 82](../decomp/0ce772.c) runs the [floor calculation](../decomp/0d0a98.c).
  In established part load it recalculates every fourth pass. The filtered
  factor E4DC continues updating even when E4DA selects the raw factor E4DE.
  Below 6554/8192 of idle target on v2 it selects raw on the next evaluation.
  The floor takes the larger of anti-stall support and the combustion minimum.
  Passing 624 rpm with a 780 rpm target therefore doesn't guarantee an immediate
  torque change. Task 81 must still consume the result.
- [Task 83](../decomp/0ce790.c) computes [E55C](../decomp/0d12a2.c) from
  rpm and predicted cylinder charge D6DE using map descriptor 0x922AC.
  It also computes E55E for coordination with a different efficiency chain.
  [Task 86](../decomp/0ce7d2.c) sets the air request E518 from coordinated
  E576 plus idle P, clamped to zero in normal operation. It can include torque
  reserve. E518 and E55C are indicated quantities. E58A and CFF2 are net.
- [Task 87](../decomp/0ab526.c), with FD6C.1 set, forms CFF6 from filtered
  ignition efficiency E764 × cylinder efficiency E670 × spark-related CFD8
  (unsigned Q15, staged truncation). CFF8 = max(0, E55C × CFF6 / 32768)
  with fixed-point saturation. If the gate is clear CFF8 keeps its prior value.
  CFF0 copies CFF8 and CFF2 adds signed loss E646. The separate rpm-gradient
  correction goes to CFF4 and never enters these CAN torque fields. No measured
  shaft torque, clutch load or actual combustion pressure enters the comparison.

## Rolling pickup at 18:51:49.196 EET

From [the drive](../../../../traces/drives/2026-12-19_1842_v2/findings.md),
take the first 582 rpm sample as zero. Use original receipt times, including
duplicate timestamps from USB batching. The observed target is well below its
105–107 Nm cap throughout the last 150 ms.

At −149 ms E58A was 17.38 Nm near a 17.5 Nm broadcast request. The estimate
was only 0.5 Nm. At −28 ms the request was 28.5 Nm and the estimate 6.75 Nm.
The target reached 39.25 at −17 ms and the estimate remained 6.75 at zero.
Of the 32.5 Nm gap, 10.75 appeared in that last target step. The first sampled
rpm below 624 was 603 at −39 ms. Timing fits the raw floor handover but does
not prove it. E4DA and E4D6 were absent. Loss magnitude stayed at 25 Nm,
so at the minimum modelled indicated torque was roughly 32 Nm against roughly
64 Nm indicated demand. Adding losses to both sides leaves the gap intact.

The plate stayed at a displayed 5.5% until +100 ms. That is quantised position,
not a throttle setpoint. E58A was next read at +390 ms approximately. We cannot
attribute the final gap to damping, a throttle fault, spark or physical torque.
Compare the [delivery read set](../../../../docs/ECU_DASHBOARD.md) on repeated
ordinary pickups. An early E518 rise with low E55C points toward charge buildup
or its model. A rising E55C with falling CFF6 points toward efficiency terms.
If E58A follows but E518 stays low, inspect coordination and reserve. Compare
timing first, accounting for the different torque bases.

## Anti-jerk is a timed controller

1. [0ce7d2](../decomp/0ce7d2.c) calls [enable](../decomp/0d2758.c) **before**
   [model update](../decomp/0d23ee.c). The trigger sees the previous E5FC.
   FD70.13 is an inhibit condition. Its falling edge sets FD70.11 for model
   restart and loads CBA4 from 0x70337 = 3. During this countdown the code
   skips recomputing FD70.12. Normally permission requires engagement, no
   relevant intervention or idle inhibition, idle feedback off and strictly
   800 < rpm < 6500. Permission alone does not command a correction.
2. With permission and FD70.10 clear, signed E5FC outside the threshold pair
   sets FD70.10 and loads F626 from 0x702D6 = 5. Manual axis 0x74317 and
   step tables 0x7E546/0x7E566 give −10 and +80 at index 1 (1st gear), −60/+55 in 2nd and −65/+55 in 3rd to 5th. This is asymmetric.
   Existing active passes skip the test and do not refresh the timer.
3. [Scheduler 0975be](../decomp/096668.c) decrements F624 + 2 × index each
   100 ms. Index 1 dispatches the pointer at 0x92E48 to [0d28a4](../decomp/0d28a4.c).
   It sets FD70.15. On the next normal enable pass, expiry or lost permission
   clears active and the timer. Five ticks mean about 0.4–0.5 s depending on
   tick alignment, possibly shorter if permission drops. A later pass may retrigger.
4. Model input E606 uses the previous limited spark request E506 plus loss.
   The model error E60A is clipped to ±150 in E604. E5FE is the scaled
   low-pass state. **E5FC = E604 − (E5FE >> 6)** is the residual used for
   triggering and correction. [Engagement detection](../decomp/0b505e.c)
   independently reads E5FE even when correction is inactive. Changing filter
   coefficients can therefore change engagement decisions.
5. For a linear check at 100 Hz put z = exp(−2πif/100). The residual response
   from E604 is 1 − (781/524288)(1+z)² / (1 − 30540z/16384 + 14266z²/16384).
   At 1.4 Hz its magnitude is about 1.15. This stage passes the observed
   frequency. The calculation excludes the model, gating, rounding and vehicle
   dynamics. It cannot predict closed-loop damping or prove activation.
6. Active E5FA depends on residual, gain, indicated target E592 and manual
   scale. [0d0d0a](../decomp/0d0d0a.c) clamps E506 + idle D + E5FA at zero
   into E50E. On v2 0x704D3/4 = 1/0 and 0x704E0 = 0 select E50E via E512
   into E508. [0bac98](../decomp/0bac98.c) also uses active status to change
   the normal spark efficiency margin from 983 to 328 Q15. A correction request
   can be clipped or have little effect. Positive authority depends on headroom.

In the complete 17:25 drive, pairing each active flag with the nearest E5FA
within 120 ms yielded 28 pairs, 22 within ±1 Nm. Samples are asynchronous
and selected by dashboard polling. This is a timing limitation, not an estimate
of effectiveness. The later 1.4 Hz event has no flag or correction samples.
Keep gain, filter and hold unchanged pending matched observations.
