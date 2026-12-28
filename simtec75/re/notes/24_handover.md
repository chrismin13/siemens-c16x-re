# 24 · Where engine braking ends and drive begins

O758301C, Z16XER SA58300A custom v2, manual, Normal. See the [driver's timeline](../../../../traces/drives/2026-12-19_1725_v2/findings.md)
for the observations that led to these tests. The [offline replay](../../../../tools/drivelog/drive_review.py)
reads the existing v2 binary and the recorded CAN, RAM and phone data. No ECU edits.

## What one pedal count buys

[0d0814](../decomp/0d0814.c) samples the pedal in integer steps. In the two
identical v2 Normal maps, **byte 1** (about 0.39% pedal) gives 7.45% demand
at 800 rpm, 2.63% at 1200 and 1.57% at 1600. A smooth interpolated plot
between zero and one count can be misleading. The ECU cannot select those
intermediate pedal coordinates. The torque ramp can still pass through them.

[0d2220](../decomp/0d2220.c) supplies final demand E5EE. [0b4c56](../decomp/0b4c56.c)
sets FD3E.12 on **low** demand. With cruise off and no monitor fault, take T from 7ACE4 on axis
7404C at rpm >> 5. At 800 rpm T = 328/32768, about 1%. Clear the bit at
or above T, set at or below max(0, T − 134/32768), hold in between.
Byte 1 clears it at all three rpm points above. This is one eligibility
check. See [the state machine](12_0d6.md#41-eng_state_machine-0d997c-from-the-disassembly-the-decompile-has-wrong-bit-ops)
for the rest. From part load, release below E740 goes to idle, otherwise
to overrun. Fuel cut has additional conditions. Raising the threshold would
change eligibility for all three outcomes.

[0d0bde](../decomp/0d0bde.c) computes net request from a moving lower
endpoint E4D6 and upper endpoint E4CC. For the small uncapped requests here,
use [note 21](21_v2_replay.md) to approximate the upper endpoint from CAN.

    upper ≈ (cap + loss magnitude) × 36045 / 32768 − loss magnitude
    request = floor + demand × (upper − floor)

At **18:08:49.751**, zero to one count took the request from −1.25 to
+7.25 Nm. Around 825 rpm, 104.25 Nm cap and 22 Nm loss, freezing the floor
at −1.25 gives **+8.37 Nm** predicted change against +8.50 observed. CAN
estimate was still −3.25 and reached zero around 49.821 as the pedal
continued up. Timestamps can cluster at adapter delivery. The 2→3 state
change is bracketed by those diagnostic reads at 49.751 and 50.190. [Passive status](26_status.md) already shows idle clear at 49.798.

That brief first count fails the longer plateau screen below. Elsewhere,
require ≥0.5 s released, only byte 1 observed through the first 60 ms of
a sustained opening, no pedal gaps over 80 ms, 600–3000 rpm and a target
range ≤1 Nm from −100 to −10 ms. Compare the median there with the median
from +30 to +60 ms. These are **all five** matches.

| Time EET | rpm | Request change, Nm | Frozen floor prediction, Nm |
|---|---:|---:|---:|
| 17:37:23.198 | 900 | 7.25 | 6.85 |
| 17:42:04.317 | 1971 | 2.75 | 2.62 |
| 17:54:39.703 | 780 | 9.50 | 9.70 |
| 18:01:28.923 | 1094 | 5.25 | 4.48 |
| 18:18:59.536 | 776 | 8.50 | 8.66 |

The size of the first command is predictable here. Neither this sample
size nor the CAN estimate establishes how much reaches the wheels.

## Why the floor can move with the pedal at zero

[0bbec6](../decomp/0bbec6.c) enables idle feedback. [0bb648](../decomp/0bb648.c)
has fast proportional and derivative actions on air and spark. Separately,
[0bb8d2](../decomp/0bb8d2.c) accumulates a correction **I** as rpm stays
below target. In established engaged idle, every 20 ms evaluate curve 7DC92
on axis 74928 with signed rpm error (target minus speed). Both tables are
biased by 32768. Add the signed increment divided by 8192 Nm to the
accumulator. At +100 rpm error that is 1250/8192 Nm per pass, about
7.63 Nm/s. Bounds 70982/709BC give 0…32 Nm on v2 (stock upper 25).
D3B8 reports whole 1/32 Nm counts.

[0d0a98](../decomp/0d0a98.c) adds I to the loss-based contribution before
selecting the larger of that and the combustion minimum. In idle use the
raw 92274 factor at 8192 × rpm / target. Established part load can use
a slowly filtered factor instead. See [note 22](22_powertrain.md).
A positive I can coexist with a negative floor. At 18:25:00.25 D3B8 was
+51 counts (+1.59 Nm), followed at 00.32 by E4D6 at −3.2 Nm.

When closed loop drops out, state 2 ramps I toward zero. At exit the
divisor is 100 passes engaged or 3 disengaged (70752/70754). Round the
step in counts and enforce at least one count per pass. For example, from
+13.5 Nm engaged, 432 counts lose 4 per pass, leaving +7.25 after one
second if the ramp continues uninterrupted. Re-entry and limits can change
this. A pedal touch can end active idle regulation while some support remains.

### Replay of seven pedal-off intervals

Use measured rpm and target (780 rpm), starting I at zero each time,
with established integration and engaged coefficients assumed. Approximate
the filtered error by [raw error](../decomp/0c8390.c), E648 by whole Nm
CAN loss magnitude and the combustion minimum as nonbinding. Compare
predicted net floor against CAN request with and without I. No torque
measurement enters the I calculation. The table uses the first 20 ms grid
phase. Shifting that grid by 5, 10 and 15 ms changed final I by at most
0.125 Nm. Gaps over the replay age limits abort the calculation.

| EET interval | Last I, Nm | Median absolute error without I, Nm | With I, Nm |
|---|---:|---:|---:|
| 17:57:09.50–15.50 | 11.69 | 9.77 | 0.17 |
| 17:58:06–07.80 | 2.69 | 0.31 | 0.29 |
| 18:00:01.70–03.20 | 8.13 | 2.11 | 0.29 |
| 18:02:42–45.50 | 4.81 | 0.21 | 0.15 |
| 18:08:39–45.34 | 13.50 | 0.28 | 0.23 |
| 18:17:00.70–04.10 | 23.41 | 11.86 | 0.15 |
| 18:17:25.40–27 | 7.19 | 2.34 | 0.29 |

The driver comments determined which intervals to replay. Some spend
much of the interval above target with I near zero. At 18:08:45.34 the
raw contribution alone is +0.20 Nm, observed request +13.50. At 18:17:04.10
the two predicted contributions are +0.89 and +23.41, observed +24.25.
The clutch switch was still pressed at 18:17:00.59 with engaged set and
read released at 01.35. Neither switch measures actual load. Direct D3B8
reads only begin at 18:23:35. This validates the scale and time course
against an output, leaving the exact internal state uncertain.

## How far does lift-off get before the estimate follows?

Use ≥0.5 s positive pedal then ≥0.75 s zero at ≥6 km/h. Require pedal and
CAN estimate coverage within 120 ms across that interval. Of 155 releases,
101 have at least one sample of each switch from −350 to +750 ms with every
read indicating clutch and brake released and drivetrain engaged. The
18:15 mark demonstrates how this screen can miss clutch motion.

For each of those 101, look for the first E58A read in the first 750 ms
where **both** it and the CAN request are ≤−10 Nm. Using the most recent
CAN frame within 120 ms gives 78 matches. The CAN estimate is still positive
in 32, and above +5 Nm both then and around 50 ms later in 14. Pairing with
the following frame instead gives 29 positive out of 77. These are
asynchronous comparisons. The remaining releases may lack a well timed
read. This test cannot measure an exact delay or diagnose a fault.

[0d1538](../decomp/0d1538.c) has already moved E58A substantially by those
reads. Follow [0d1ed4](../decomp/0d1ed4.c) filtering, [0d13b6](../decomp/0d13b6.c)
coordination, [0d0d0a](../decomp/0d0d0a.c) air and spark requests and
[0ab526](../decomp/0ab526.c) CAN estimate (E55C × CFF6 plus signed loss).
See [note 23](23_airpath.md) for throttle and filling. These signals can
separate retained charge from changes in efficiency. They cannot directly
measure clutch force or backlash.

Of 59 screened releases with phone Z gaps ≤60 ms, 19 started at ≤5 Nm
estimated 350 ms before zero pedal. Their median drop to the minimum over
the next 750 ms was 13.5 Nm and median Z span (95th minus 5th percentile)
0.94 m/s². For 24 starting at ≥20 Nm these were 48 Nm and 1.26 m/s².
The other 16 are intermediate. Starting load enters the drop by definition.
Speed, road, mount movement and driver action vary. The two 17:59 driver
ratings even reverse the phone ranking. Single phone readings are
mostly vibration. Averages are usable: calibrated against road speed the phone matches the ECU torque within about 3 Nm
([v6 study](../../custom/v6_study/README.md)).

[Note 26](26_status.md) adds a faster switch screen, cross-drive zero-crossing
times and a forward test of the moving floor and decaying idle integral.

## Reproduce

From the repository root, omit `--detail` for totals only.

```sh
python3 -m tools.drivelog.drive_review --detail \
  --at 17:43:29 --at 17:43:29.40 \
  --idle 17:57:09.5 17:57:15.5 --idle 17:58:06 17:58:07.8 \
  --idle 18:00:01.7 18:00:03.2 --idle 18:02:42 18:02:45.5 \
  --idle 18:08:39 18:08:45.34 --idle 18:17:00.70 18:17:04.10 \
  --idle 18:17:25.4 18:17:27
python3 -m unittest tools.drivelog.test_drive_review
```
