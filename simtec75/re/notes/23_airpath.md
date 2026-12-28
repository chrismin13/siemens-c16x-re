# 23 · Low-speed reserve, throttle and filling on v2

O758301C, Z16XER SA58300A custom v2, manual, Normal. This extends
[note 22](22_powertrain.md) with an [offline model](../../../../tools/drivelog/airpath.py)
and [archive checks](../../../../tools/drivelog/airpath_check.py). Times are EET.
No change to the calibration. Reproduce from the repo root with

```sh
python3 -m tools.drivelog.airpath_check --pairs
python3 -m unittest tools.drivelog.test_airpath tools.drivelog.test_powertrain tools.drivelog.test_v2_model tools.ecudash.test_ecudash
```

## Why two crawls at the same speed can feel different

The two Normal pedal maps match on v2. The moving weight **E4C4** still
controls a separate request for extra air. The idea is to admit air ahead
of demand and hold some torque back with spark timing. That can leave room
for a quicker torque increase by changing spark. The reserve is expressed
in Nm of potential indicated torque. It is separate from the anti-stall
floor E4D6 and from torque reaching the clutch.

- [0d0814](../decomp/0d0814.c) uses integer speed CBC6 every 20 ms. Below
  3 km/h subtract 3277, above 7 add 328, clamp to 0…65535. A complete
  transition takes 0.4 s toward stopped and 4 s toward moving. At **3–7
  km/h inclusive it holds the previous value**, including intermediate values.
- [0d211c](../decomp/0d211c.c) clears E596 outside part load (FDBE.3 clear)
  or at full moving weight. Otherwise take map 922B8 at rpm >> 5 and E588,
  subtract 32768, multiply by (65535 − E4C4)/65536, manual gain 701AA
  (128/128), then temperature factor 922C4 (flat 255/256). Shift at each
  stage. E5B6 is copied to E596 in 1/32 Nm units.
- [0ab596](../decomp/0ab596.c) takes the largest of D3E0, E596, E4EE,
  D01C, E5F4 and E4F0. With 704A0 = 0 the normal threshold is strictly
  above 3 Nm (70974), zero hysteresis. The alternate threshold is zero.
  [Idle reserve D3E0](../decomp/0bc00a.c) targets zero after idle exit
  but decays with gain 6/256. E596 = 0 alone cannot rule out reserve.
- With torque control FD6C.1 set, this branch adds the selected amount to
  E58E, clips to D016 and CFFE and competes with the separate D014 branch.
  CFFC is the higher result before further coordination. With control off
  CFFC copies E58E. FD24.13 sets if D01A > 0, otherwise it takes the
  previous FD24.14 **before** the new selection. [0d1ed4](../decomp/0d1ed4.c)
  tests .13 with 704D1 enabled ahead of the next reserve calculation
  ([task order](../decomp/0ce790.c)). A reserve request can thus affect
  which spark target is followed even when the air request is clipped.

### Evidence and limits

The older stock 7 December diagnostic blocks already contain E596 in
E588…E59B. Of 660 replies, 10 had a positive candidate (1.44–20.47 Nm).
The preceding E4C4 read was below 100% in all ten, five at zero and five
intermediate. Those reads were 0.18–0.26 s apart. All 483 replies with
a full moving weight in the preceding 300 ms had E596 zero. This confirms use on
this car with stock software. None of these samples measures v2 at the dip.

For v2, reconstruct a range for E4C4 from speed 0x410. At each interval
apply the smaller and larger of its two endpoint increments for the elapsed
20 ms ticks. Reset to full uncertainty after a gap over 250 ms. This assumes
no missed excursions, comparable CBC6 and broadcast speed, and approximate
tick alignment. Of 351 direct E4C4 samples across seven archived *_v2
sessions, 321 had a unique prediction. All 321 agreed at the logger's 0.1%
resolution, mostly at endpoints. The other 30 remain unresolved. This
checks endpoint reconstruction much better than transition timing.

Match full moving to full stopped weight **within each drive** at 3–7 km/h,
600–1350 rpm, positive pedal and recent part-load state. Both observations
are moving. Require rpm within 75, CAN target within 4 Nm and pedal byte 6
within 5 counts, both now and 200 ms earlier. Also require speed within
1 km/h and loss within 3 Nm. Greedily take the smallest sum of squared
normalised differences, keeping all times at least 2 s apart. Neither
plate nor torque estimate enters the ranking. Ten pairs came from 17:25
and two from 00:59 on 19 December. No pair came from the 18:42 drive.

| Matching | Larger plate at stopped weight | Median increase, percentage points | Smaller absolute target − estimate gap | Median reduction, Nm |
|---|---:|---:|---:|---:|
| As above | 12/12 | 1.9 | 11/12 | 3.375 |
| 75% of each tolerance and 5 s spacing | 7/7 | 2.3 | 7/7 | 2.5 |
| Original tolerances plus part load over previous 0.5 s | 6/6 | 2.1 | 6/6 | 3.5 |

The last check requires state 3 at 100 ms intervals with a maximum sample
age of 350 ms. The rows overlap and observations can share a manoeuvre.
Plate position is a broadcast measurement. CAN torque is an ECU estimate.
The association survives tighter matching, but clutch load, grade, prior
pedal movement, idle reserve, accessories, spark and fuel are uncontrolled.
The archive does not establish a causal effect size or a fault.

## The 582 rpm pickup on 19 December

At 18:51:49.196 the car was doing 6 km/h after slowing to about 4 km/h
from above 7. The inferred moving weight stayed full. At 18:49:56.689 and
18:53:23.633 it had reached zero. Use the note 22 replay with factory
index 1 and positive CAN loss magnitude added to the latest filtered net
request as an approximation of E588. Assume manual part load.

| Local time | rpm | km/h | E588 proxy, Nm | Inferred E4C4 | Model E596, Nm |
|---|---:|---:|---:|---:|---:|
| 18:49:56.689 | 611 | 5 | 91.00 | 0 | 20.47 |
| 18:51:49.196 | 582 | 6 | 63.59 | 65535 | 0 |
| 18:53:23.633 | 592 | 0 | 66.16 | 0 | 18.34 |

With only E4C4 changed to zero, the middle row would request **17.69 Nm**
of reserve. These are illustrative calculations. The other two dips show
why reserve alone cannot explain low rpm. E596 and CFFC were absent here.

### Could the coordinator clip that request?

[0aa1c8](../decomp/0aa1c8.c) uses map 90958 at rpm >> 5 and D6DE >> 8.
The [coolant trim](../decomp/0aa1b2.c) is zero. [0bae8a](../decomp/0bae8a.c)
caps this offset at C92D (curve 91AE0 flat 255) and uses 91AE8 for D380.
[0dc484](../decomp/0dc484.c) computes E768 using 92826 and 9282E. All
three efficiency curves are identical. D380 updates on counter zero,
E768 every ignition pass, so their inputs can still differ during a change.

For either hypothetical base torque in note 22 (31.75 or 63.5 Nm at 582 rpm),
the implied charge gives offset 120 and efficiency 6291/32768. If both
denominators are at that value, maximum indicated torque is at least 81.29 Nm
and D3E2 is zero, admitting the whole candidate requires E766 of roughly
0.2454 or higher (0.192 × 81.28 / 63.59). Thus the static curves allow
substantial reserve under these assumptions. Actual efficiencies and
headroom were unobserved. E500/E502 initialise to 0x7FFF in
[0d0c6c](../decomp/0d0c6c.c), map 9249C is flat 65535 and the three
704D5…704D7 selectors are 1. Those checks reveal no fixed low cap and
leave live coordination limits open.

### Why the plate can stay at 5.5% as requested torque rises

[0c577a](../decomp/0c577a.c) computes target mass flow D760 as
round(E50A × rpm / 12288). More air per cylinder can still mean less
air per second when engine speed falls. To isolate that effect, assume
no reserve, idle P or clipping, unity E570 and 25 Nm loss. Convert the
replayed request through 922A0. Use the latest rpm at each CAN target time.

| ms from minimum | rpm | Replayed net Nm | Charge proxy | Flow proxy | CAN plate |
|---:|---:|---:|---:|---:|---:|
| −149 | 810 | 17.28 | 5441 | 359 | 5.5% |
| −28 | 603 | 28.25 | 6626 | 325 | 5.5% |
| −17 | 603 | 33.22 | 7158 | 351 | 5.5% |
| +11 | 582 | 40.16 | 8001 | 379 | 5.5% |

CAN batching can give several frames the same rounded time. This example
explains why plate position alone cannot identify a stuck throttle, a
torque cap or a delayed command. RPM keeps falling while actual engine
torque is below load. This recording measures neither side directly.

## Throttle and manifold timing

[0d06a0](../decomp/0d06a0.c) runs the inverse model every 10 ms. Desired
area D76C is filtered into D76E (70463 = 1). The **lower** of modelled and
requested pressure ratios D6FE/D764 selects a step on axis 7110E, table
73147. [0a438a](../decomp/0a438a.c) moves by k/256 of remaining error,
rounded, at least one count for nonzero error and gain.

| Lower ratio, approximate | k | Passes for 90% of a large fixed step ignoring rounding |
|---|---:|---:|
| below 0.5 | 166 | 3 |
| 0.5 to below 0.6 | 154 | 3 |
| 0.6 to below 0.7 | 128 | 4 |
| 0.7 to below 63570/65536 | 51 | 11 |
| 63570/65536 | 11 | 53 |

D764 is capped at 63570, so the final 65535 bin (k = 5) is unreachable.
The actual ratio was unlogged. Adaptation, area-to-angle 91DFC and WOT
blend/cap 720BE follow. After the start ramp, [0d06e0](../decomp/0d06e0.c)
allows 1371/11105 of full scale per pass, slowing to 27 counts near the
stops (<55 or >10968). The disassembly at [0ad1c8](../decomp/0ad1b2.c)
copies E4B2 to D0BE on the normal running branch. A duplicate symbol made
this look like a self-assignment. D0BE feeds the [1 ms position loop](../decomp/0acb62.c).

**Crank time correction.** [0c7c20](../decomp/0c7c20.c) gives rpm ≈
5625000/T1 and E15C = saturate16(T1 × 0x5555 >> 14). One count is **4 µs**.
At 600 rpm, 50 ms is about 12500 counts. Across 663 stock RPM replies
the absolute error of 7500000/E15C against RPM has median 0.31 rpm,
90th percentile 0.86 and maximum 2.82. D716 doubles E15C with FD3A.8.
The forward experiment uses single intervals.

### Fixed-speed sensitivity experiment

Step indicated request from 32 to 64 Nm after 20 settling segments. Record
the first predicted base torque ≥48 Nm using D6DE and 922AC. Use ten
evenly spaced starting phases within one half revolution. The 10 ms task
runs first on ties. The plate follows the limited command immediately.
Use raw intake cam 64, IAT 97, baro 11819, three fixed [VE table](../decomp/0c5e78.c)
indices, neutral corrections, no purge, no reserve, unity efficiency and
no MAP feedback. Forward pressure and charge use [0c53fa](../decomp/0c53fa.c),
[0c5480](../decomp/0c5480.c), [0c566e](../decomp/0c566e.c) and
[0c4a38](../decomp/0c4a38.c). Tables interpolate approximately.

| rpm | Index 0, ms | Index 4, ms | Index 8, ms |
|---:|---:|---:|---:|
| 600 | 300–345 | 350–395 | 200–245 |
| 800 | 187.5–221.25 | 187.5–221.25 | 112.5–146.25 |
| 1200 | 125–147.5 | 125–147.5 | 100–122.5 |

These ranges show sensitivity to phase and assumed volumetric efficiency.
They are neither global bounds nor measured delays. Real cam interpolation,
temperature, residual gas, adaptation, physical actuation, changing rpm,
combustion and clutch load are missing. The fixed crossing uses the midpoint
of the input even when the predicted steady values differ.

## Next measurement

Use [`--focus reserve`](../../../../docs/ECU_DASHBOARD.md) first for ordinary
pickups after a stop and while still rolling. Check E4C4 and E596, then
look for a persistent increase from E58E to CFFC. If E596 changes without
a corresponding increase, inspect clipping or other reserve sources.
If CFFC rises, follow E58A, E518, E55C and CFF6 on a separate delivery run.
The four rotating reads cannot be subtracted as simultaneous measurements
during a fast transition. Compare repeated stable stretches and original
timestamps. Include uneventful pickups. No need to provoke a stall.
