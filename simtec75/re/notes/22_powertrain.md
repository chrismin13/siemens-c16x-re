# From the anti-stall factor to the torque estimate

Offline checks on O758301C, Z16XER SA58300A custom v2, Normal, manual.
The [model](../../../../tools/drivelog/powertrain.py) implements selected
controller calculations. The [checks](../../../../tools/drivelog/powertrain_check.py)
use recorded inputs or identify the assumed inputs. Run from the repository root.

```sh
python3 -m tools.drivelog.powertrain_check --full
python3 -m unittest tools.drivelog.test_powertrain tools.drivelog.test_v2_model tools.ecudash.test_ecudash
```

Omit `--full` for just the December 7 stock blocks, map check and two December 19
events. All clock times below are EET. See [note 20](20_torque_delivery.md)
for the CAN fields and [note 21](21_v2_replay.md) for observer validation.

## What changes below 624 rpm

[0c837a](../decomp/0c7eb8.c) and [0a4504](../decomp/0a4504.c) give
E172 = round(8192 × rpm / target idle). In established part load the manual
[0d0a98](../decomp/0d0a98.c) path evaluates about every 40 ms.

1. Look up E4DE at E172. The raw factor is zero at target idle, positive below
   and negative above. Update the signed filtered copy E4DC by 32/256 of the
   difference on v2, rounded with a minimum step of one count.
2. Select E4DA. Use E4DC inside **inclusive** 6554…24576, E4DE outside.
   At 780 target, 624 rpm rounds to 6554 and 623 to 6543. At 850 target,
   the lower transition is near 680 rpm. Outside part load the selector uses
   the raw value. This does not imply the pedal floor controls every state.
3. For this manual car, compute the following in raw torque counts (32 per Nm).
   Division truncates toward zero. E648 is normally negative.

```text
anti-stall contribution = trunc(−E648 × E4DA / 4096)
E4E0 = contribution + D3B8 (idle integral)
E4D6 = max(E4E0, E648 + E4D8)                established part load
E4E6 ≈ E4D6 + (E4CC − E4D6) × E5EE / 32768
```

Fuel cut overrides E4D6 with E646. Startup and some overrun conditions also
use different paths. The selector can return to a lagging filter on recovery.
A positive factor adds to E4E0. E4D6 can still be negative. A positive floor
means the low end of the demand range itself requests positive net torque.
Neither sign measures clutch torque or guarantees rising speed.

**Example from the 18:51:49 pickup.** The first 603 rpm samples arrived about
39 ms before the 582 rpm minimum. At 603/780, the raw factor is 1328/4096.
Assume 25 Nm filtered loss, zero idle I and no binding minimum. That gives
+8.11 Nm before fixed-point truncation, +8.09 Nm after. CAN supplies the
truncated magnitude of E646, so the 25 Nm assumption for E648 is approximate.
With pedal byte 13 and identical reported rpm, the request stepped from
28.5 to 39.25 Nm, implying a floor change from −7.03 to +7.98 Nm.
A roughly 15 Nm floor step produces about 10.75 Nm at 28.4% demand because
the floor only carries the remaining 71.6% weight. The timing fits direct
selection. E4DA, E4D6, E648 and D3B8 were not sampled together here.

## What the archive can verify

[Reassemble](../../../../tools/drivelog/diag_archive.py) complete, ordered
7E8 blocks from the four `traces/2026-12-07_ecu/diag*.log` files. The old
torque block began at E4BE. Current ones start at E4BC. Previously generated
JSON can contain unsigned E4DC, e.g. 65527 means −9. Use the raw logs.
The updated decoder keeps all three factors signed. Do not combine different
blocks as an instantaneous sample because the scan took about 1.5 s.

| Stock E4BE blocks | Floor ≤ 0 | Floor > 0 |
|---|---:|---:|
| Selected factor ≤ 0 | 526 | 60 |
| Selected factor > 0 | 19 | 56 |

At epoch 1796675189.417063, E4DA = E4DE = +69, E4DC = −9, E4E0 and
E4D6 both −45 counts (−1.41 Nm). Demand was zero. Only **two** of the
75 positive-factor snapshots had positive pedal demand. These are stock
sign checks. Direct confirmation of the v2 loaded pickup remains open.

Using pedal demand E4BE in place of final E5EE gives 0.021 Nm median,
0.094 Nm P90 and 3.31 Nm maximum absolute request error across 661 blocks.
E588 and E58E differed by at most one count across 660 output blocks.
Median absolute CFF8 minus CFF2 was 24.44 Nm across 665 blocks. Median
absolute plate position error was 8 raw counts, P90 36, maximum 1598 across
662 pairs. Sparse pairs cannot establish actuator response time.

## How well does the ramp follow?

[Ramp](../decomp/0d1538.c) steps once per 0x120 in frame order. It retains
the midpoint, rate, original gap through same-pass zone changes, integer
pass scaling, idle branch and observed flare bypass. In v2 Normal a pedal
factor of 255 makes 12 passes become 11 after the shift. Rate factor is
constant. Use the [note 21](21_v2_replay.md) maximum approximation and E646
magnitude for the lower endpoint. Reject cap-adjacent samples. Start at the
first available request, restart after missing inputs or gaps over 120 ms
and withhold 500 ms. The model assumes no FD74.10 modifier. Sparse state,
flare and factory index can be stale. Interpolation approximates ECU rounding.

For each E58A read require a positive manual index sampled within 1.5 s and
engagement within 1 s. First require state 3 at 0, 250 and 500 ms before the
read (350 ms maximum age). Select a target range ≥ 5 Nm over the last 150 ms.
Compare five offsets around the last 0x120 received at or before the read,
requiring two frames either side in the ±80 ms window. Median absolute errors
in Nm follow. The first drive suggested +1 and the second reproduced it.

| Drive | Reads | −2 | −1 | Last | Next | +2 |
|---|---:|---:|---:|---:|---:|---:|
| 17:25 | 54 | 1.655 | 1.091 | 0.516 | 0.128 | 0.643 |
| 18:42 | 16 | 1.187 | 0.624 | 0.151 | 0.110 | 0.326 |

For a broader check drop the state requirement, require a **net change** of
at least 5 Nm over 150 ms and require the adjacent pair. The sets overlap
the first check. All errors are absolute Nm. Each offset uses the same
samples for the raw target and ramp comparisons.

| Drive | Direction | Reads | Last target median | Next target median | Next ramp median | Next ramp worst |
|---|---|---:|---:|---:|---:|---:|
| 17:25 | Falling | 73 | 0.28 | 0.53 | 0.096 | 0.223 |
| 17:25 | Rising | 54 | 0.16 | 0.175 | 0.122 | 0.223 |
| 18:42 | Falling | 15 | 0.34 | 0.37 | 0.151 | 0.215 |
| 18:42 | Rising | 9 | 0.12 | 0.12 | 0.028 | 0.433 |

Use the next frame for this offline comparison only. ECU scheduling, diagnostic
reply time and USB batching all affect order. This does not establish a fixed
10 ms delay or justify shifting every signal.

The 582 rpm pickup lacks a recent positive engagement and gear confirmation.
Replaying factory indices 0 and 1 gives the same local result. On the first
39.25 Nm frame the model gives 33.22 Nm, then 38.59 Nm on the frame at the
minimum. The next frame gives 39.47 Nm. No E58A read lands at the minimum.
The last read 149 ms earlier was 17.38 Nm, compared with about 17.4 in the
replay. Smoothing alone looks unlikely to explain the full 32.5 Nm gap.

## Where the remaining gap could be

The following stages are conditional calculations with explicit inputs.
They have synthetic branch tests. The drives lack the intermediate values
needed to validate their timing.

- [0d1ed4](../decomp/0d1ed4.c) filters E58E to E594 and blends it with
  E55E according to E5A4. The replay's LP column assumes E58E ≈ E588 and
  zero blend. It gives 46.75 Nm **indicated** at the minimum. The actual
  blend, E55E and final spark request are unknown.
- [0ab596](../decomp/0ab596.c) has two reserve paths. One adds the greater
  of E4F2 and E61C. The other takes the largest of D3E0, E596, E4EE, D01C,
  E5F4 and E4F0, subject to a strict threshold (normally 3 Nm on v2) and
  the D016 retard limit. Both face the CFFE ceiling based on maximum
  indicated torque, ignition efficiencies and idle extra reserve. CFFC
  takes the larger result with control active. The model uses Nm arithmetic
  for these limits, without intermediate ECU rounding.
- [0d13b6](../decomp/0d13b6.c) applies the lower of the path request and
  ceilings, then the greater of that and minimum requests, then the final
  prelimit. Compute this separately for air and spark. With engagement
  clear, E4E8 can supply a minimum of max(0, E4D6 − E646).
  [0d0d0a](../decomp/0d0d0a.c) adds idle P to coordinated air torque.
  Spark uses the lesser of coordinated spark and E55E minus catalyst
  retard, plus idle D and anti-jerk. Both results are clamped at zero.
- E518, efficiency E570 and minimum E54E give inverse-map input E50C.
  Descriptor 0x922A0 returns the requested charge. [0d12a2](../decomp/0d12a2.c)
  uses **predicted** charge D6DE at 0x922AC to give base torque E55C.
  Feeding the requested charge straight back is only a static consistency
  check. For 600–1200 rpm in 20 rpm steps and 20–100 Nm in 1 Nm steps,
  unity efficiency, zero minimum, the 2,511 round trips have median error
  0.063 Nm and worst 0.688 Nm.
- [0c5480](../decomp/0c5480.c), [0c566e](../decomp/0c566e.c) and
  [0c4a38](../decomp/0c4a38.c) advance manifold pressure, charge, pressure
  gradient and predicted pressure, then calculate D6DE from predicted
  cylinder flow. The model starts with supplied ECU counts for temperature-
  corrected effective area, pressure factors, VE, scaled purge, time and
  manifold constant. Upstream adaptation, throttle actuation and sensors
  are outside this calculation. A half revolution takes about 50 ms at
  600 rpm. E15C and D716 use **4 µs counts**. The segment task can also use doubled intervals. No measured
  filling time can be inferred from this alone.
- [0bac98](../decomp/0bac98.c) compares required efficiency with E766.
  The latch sets below reference less 983/32768 normally, 328/32768 during
  anti-jerk, or zero margin in idle feedback. It clears at reference.
  Even a small anti-jerk request can therefore change the decision.
  Permission is separate. The two v2 retard curves are identical. The
  model returns lookup counts, not degrees or delivered spark. Supply
  E55C × CFD8 × D37E for available torque, including post-cut selection.
  [0ab526](../decomp/0ab526.c) uses [final-angle ignition efficiency](26_status.md), cylinder
  and other efficiency factors to produce CFF6 and the CFF2 estimate.

### Cylinder count

[0d3c70](../decomp/0d3c70.c) counts **enabled injection events** in FDDE
bits 0–3, as identified in [note 19](19_inj_ign_outputs.md). It adds the
previous count and scales the sum by 4096. E67A is therefore the two-count
average as a Q15 fraction of four. After [initialization](../decomp/0d3a12.c)
E670 is forced to unity until a full pair sets FD74.5. Thereafter, four
then two enabled bits give 0.75, two then two give 0.5. This is a software
efficiency factor. It cannot confirm combustion.

The distinction affects the comparison between control and CAN. V2 bytes
704AA/704AB are 1/0. [0d12a2](../decomp/0d12a2.c) forms E55E for coordination
from E55C × E766 × (E66E × CFD8), and air efficiency E570 from E76A ×
(CFD6 × E66E). [E66E](../decomp/0d3a22.c) selects unity or E4F6 on v2.
In contrast, CAN uses E764 × **E670** × CFD8 as CFF6. Even if the charge
estimate agrees, those paths can diverge. There is no evidence here of a
particular cylinder being cut in the pickup.

At the minimum, 6.75 Nm estimated net plus roughly 25 Nm losses gives about
31.75 Nm indicated. That fits **both** 31.75 Nm base at unity efficiency and
63.5 Nm base at half efficiency. These illustrate why the recording alone
cannot identify the cause. The engine can keep slowing whenever delivered
torque falls short of instantaneous load. Neither side of that physical
balance was measured directly.

For the speed-history hypothesis see [note 23](23_airpath.md) and use `--focus reserve` first.
Use [delivery](../../../../docs/ECU_DASHBOARD.md) to trace the next stages.
If E58A rises while E518 stays low, inspect coordination. If E518 rises
before E55C, inspect charge buildup and prediction. A rising E55C with falling
CFF6 points to efficiency terms. The four channels are asynchronous and
cannot resolve a single 17 ms transition. Use repeated events and original
timestamps. A separate support run can test the loss and idle contributions.
No need to provoke a stall.

## Rocking at 18:52:23.4–27.9

The observer in note 21 crossed a threshold on 188 of 452 passes. Assuming
permission throughout, an initially inactive controller, previous-pass
triggering and no restarts, [the hold](../decomp/0d2758.c) yields 300–341
active passes over the ten possible 100 ms scheduler phases. The held
controller can still act after the residual returns inside the band. Zero
actual intervention also remains possible because the permission flags
were absent. Compare `--focus shuffle` before drawing conclusions about gain.

Fit a constant, linear trend, sine and cosine at 1.4 Hz independently to rpm
and phone Z on their original timestamps. The fitted amplitudes are 79.41 rpm
and 0.445 m/s². With perfect coupling, the nominal observed ratio 7.9 km/h
per 1000 rpm implies 79.41 × 7.9 / 3600 × 2π × 1.4 = 1.53 m/s². In each
half, predicted versus phone amplitudes were 1.38 vs 0.36 and 1.74 vs 0.52.
This discrepancy makes engine speed a poor direct proxy for the phone signal
here. Axis alignment, mount movement, sensor filtering, compliance and clutch
state remain unresolved. The comparison cannot identify slip, damping or
a resonance to target with input shaping. Keep the existing calibration.
