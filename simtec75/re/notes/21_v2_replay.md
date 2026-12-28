# Replaying v2 torque demand and anti-jerk · 2026-12-19

[Offline Python model](../../../../tools/drivelog/v2_model.py) for the manual Z16XER
O758301C with SA58300A custom v2, Normal maps. Run from the repository root.
Times below are local EET. The commands take epoch seconds to avoid timezone ambiguity.

```sh
python3 -m tools.drivelog.v2_model 2026-12-19_1725_v2 --validate
python3 -m tools.drivelog.v2_model 2026-12-19_1842_v2 --floor --start 1797699109.0 --duration .45
python3 -m tools.drivelog.v2_model 2026-12-19_1842_v2 --floor --start 1797699203.4 --duration .35
python3 -m tools.drivelog.v2_model 2026-12-19_1842_v2 --start 1797699143.4 --duration 4.5 --index 1
python3 -m unittest tools.drivelog.test_v2_model
```

This replays controller calculations along measured RPM. It does not simulate
the car's response to a different calibration. See the [signal audit](20_torque_delivery.md).

[Note 22](22_powertrain.md) separates the signed factor from the net floor,
checks archived stock blocks and follows v2 demand through smoothing.

## Inverting the request

[0cff9a](../decomp/0cff9a.c) supplies two different upper bounds.
With M = broadcast maximum E4D4, L = magnitude of filtered loss E648, and
A = maximum E4CC used by [0d0bde](../decomp/0d0bde.c), in Nm,

```
A ≈ (M + L) × cal[7080C] / cal[7080A] − L
D ≈ Normal pedal map(rpm, CB36) / 65536
inferred floor E4D6 ≈ (CAN target − A × D) / (1 − D)
```

The two v2 Normal maps have identical cells. Use the pedal byte from 0x110
byte 6, outside cruise, brake override, faults and Sport. RPM approximates
the mildly filtered input. Use the most recent 0x110 at each 0x120 receipt.
The ratio of maximum factors is 36045/32768. L is unavailable. Substitute
0x120 byte 4, the truncated magnitude of E646. [0d3634](../decomp/0d3634.c)
shows why that is approximate. E648 uses a separate pressure-drop assumption
and a slow filter. At 28% demand a 5 Nm error in L changes the inferred floor
by about 0.2 Nm, but changes the raw support prediction proportionally.

Exclude demand above 60% and targets within 0.25 Nm of the cap. Require
pedal range ≤1 byte in the preceding 80 ms with at least 40 ms of coverage.
The 17:25 drive contains 219 E4D6 samples. Of these 188 allowed inversion.

| Input group | Samples | Median absolute error | 90th percentile | Worst |
|---|---:|---:|---:|---:|
| Stable zero | 69 | 0.10 Nm | 0.25 | 1.20 |
| Stable positive | 86 | 0.16 Nm | 1.37 | 2.02 |
| Changing or sparse | 33 | 1.03 Nm | 5.40 | 180.68 |

A fast jab paired an earlier small request with a much larger current pedal
reading. The CSV omits inferences for that group. The observed stable positive
pedal floors only span −21.7 to −1.2 Nm. **There is no direct validation of
positive floors in this sample.** Even stable pedal can coincide with rapidly
changing rpm and different update phases.

### The 18:51:49 pickup

At 18:51:49.168 and .179 the CAN samples both had 603 rpm, pedal byte 13,
105 Nm maximum, loss magnitude 25 and 6.75 Nm estimated. The recorded request
rose from 28.5 to 39.25 Nm. Normal demand was about 28.4%, implying a floor
change from −7.03 to +7.98 Nm. Since those inputs are unchanged the inferred
**change** is independent of the assumed loss. These are receipt times.
Do not infer an 11 ms ECU update period.

At 603/780, the [anti-stall map](../decomp/0d0a98.c) gives approximately
1328/4096. With 25 Nm loss, negligible idle integral and no binding
combustion minimum, the direct branch predicts +8.11 Nm. The inferred floor
remains negative for some samples below the threshold before switching,
consistent with periodic evaluation. In the later parking manoeuvre at
18:53:23.553, 607 rpm and pedal byte 17, the inferred floor reached about
+8.5 Nm versus +7.1 Nm predicted with 23 Nm loss. This is a second example
with different initial load, not a controlled repeat.

The first jump is strong evidence for late anti-stall support. The estimate
already lagged before the jump, so this cannot explain the entire gap.
The support model updates the filtered state even during direct selection.
Its direct CSV column is a hypothetical raw contribution at the observed
rpm, independent of the unknown 40 ms task phase. Confirm with E4DA, E4D6,
E648 and D3B8 if available. Investigate downstream timing separately.

## Reconstructing the anti-jerk signal

[0d410c at 0d446c](../decomp/0d410c.c) copies CBC5 to CBC2 for manual.
The index selects existing factory parameters for replay only. [0d23ee](../decomp/0d23ee.c)
feeds back the previous **unclipped** rpm error, integrates net input in Q16,
clips the new error to ±150 for the filter and subtracts the low-pass state
shifted by six. The model preserves the separate arithmetic shifts and signed
division toward zero. It advances once per 0x110 frame. A gap over 120 ms
restarts it and results are withheld for the first second. Missing frames,
resets and changes of engagement can still invalidate a replay.

The internal E506 + E646 input was absent. Compare three proxies, CFF2,
E4EA and zero, without fitting gains. For each recorded E5FC use the last
model sample within 80 ms. Require engagement sampled within 1 s, ECU gear
within 1.5 s, and speed within 1.5 km/h of the expected RPM ratio at six
checkpoints covering the last second. This selects 174 of 1,585 samples
on the 17:25 drive. Median measured absolute signal was 5.5 raw units.

| Proxy | Median absolute error | 90th percentile | Worst |
|---|---:|---:|---:|
| CFF2 | 1 | 6 | 21 |
| E4EA | 1 | 7 | 24 |
| Zero | 2 | 7 | 23 |

Agreement supports the observer reconstruction in these conditions. Even
zero input often comes close, so the comparison does not establish E506.
The 1.4 Hz rocking at 18:52:23.4–27.9 had two gear reads of 1. Across 452
samples, all three reconstructions fell below −10 on 188 passes. The CFF2
run ranged from −49 to +76. Errors near the +80 threshold could easily
change individual decisions. **These are threshold comparisons, not activations.**
The enable routine evaluates the previous residual and the hold timer can
block retriggering. The event has no recorded anti-jerk flags.

If enabled throughout, the Normal correction request from the CFF2 run
would range from −0.94 to +1.25 Nm. The other proxies gave similar ranges.
The calculation approximates E592 by uncapped target plus loss magnitude here.
Neither timing of actual intervention nor effective ignition torque can be
recovered. A small correction could matter near zero torque. Keep the v2
settings unchanged until measured corrections can be compared with settling.
