# v5 drivability review · 2026-12-22

> **Superseded image.** v5 was rebuilt after this review with a shorter tip-in zone 3 above 30% pedal ("Downshift blips" in [CHANGES_v5.md](CHANGES_v5.md)), and again with
> starter and cruise button items that do not affect driving. A later one (2026-12-23) changes the fuel return with the clutch pressed. Another the same evening changes the light-pedal map below 2000 rpm and the reserve at light load, because the revs did not hold in neutral. The current image is `09f06a61…`.
> Light presses, lift-offs, rolling starts and Sport's light pedal are unchanged by it, so those findings stand. Firm presses lose most of the smoothness gain
> listed here. `calsim` also changed since: see "What building it corrected" in [CALSIM.md](../../../docs/CALSIM.md).

**Keep v4 as the reference until its [check drive](../../../docs/CHECK_DRIVE.md) is recorded.**
The strongest case for v5 is more consistent access to drive and less rpm loss on rolling starts.
The strongest case against it is exactly where the owner wants finesse, a small press after a lift.
The evidence supports a comparison drive in Normal. It does not establish a smoother car overall.

This review covers **`e265d3cc4b51e350be4f01292aa7a66c4ab19003fa961f402ce11d4dcf781473`**,
the v5 with pedal factors for zones 1 and 2, at commit `21063114`. Both v4 and this v5 rebuilt byte for byte
from SA58300A and passed their build checks. No v4 or v5 recording was available.

## Does the benefit extend beyond the last complaint?

The [original priorities](../../../docs/OWNER_COMPLAINTS.md) were predictable response, fine control, crawling,
smooth lift-off and shifts. They can pull in different directions. Counting improved metrics would count the
same press several times under pedal, rpm and fuel cut. Instead, compare each foot movement with itself.

| Normal replay | v2 | v4 | v5 |
|---|---:|---:|---:|
| Positive torque within 1 s, all 177 presses | 157 | 138 | 154 |
| Same, 78 light presses | 59 | 44 | 56 |
| Same, 25 light presses at ≥1900 rpm | 17 | 6 | 12 |
| Light press median jerk, m/s³ | 3.18 | 2.49 | 3.01 |
| Brisk press median jerk, m/s³ | 4.28 | 4.29 | 4.16 |
| Firm press median jerk, m/s³ | 11.36 | 11.89 | 9.93 |
| Lift-off median jerk, m/s³ | 2.96 | 2.70 | 2.81 |
| Time to −10 Nm among lifts reaching it, ms | 830 | 780 | 860 |
| Light foot, standing start minimum rpm | 841 | 765 | 763 |
| Light foot, worst rolling minimum rpm | 790 | 747 | 784 |
| Gas and clutch together, worst rolling minimum rpm | 758 | 706 | 938 |

- **Response improves broadly.** All 138 v4 presses reaching positive torque by one second still do on v5.
  Their median paired gain is 80 ms. The gain appears in all ten sessions with presses, including the nine with
  multiple presses (35–135 ms). Split by source calibration, the gains are 130/70/80 ms on stock/v2/v3 feet.
  The petrol subset goes from 33 to 36 of 43, LPG from 105 to 118 of 134. These are fuel labels on the recorded
  inputs. Both use the same torque model.
- **Earlier drive and fine control are different outcomes.** For the 25 light presses at ≥1900 rpm,
  20 have higher jerk by more than 0.4 m/s³ and none lower by that much. Only six reach drive by one second
  in both versions. Some drivers' inputs may be intended only to reduce engine braking. At 2000 rpm and 8%
  pedal the steady request goes from −2.9 to +3.7 Nm (v2 +4.6) using the simulator's median light loads
  and unfiltered support. That is a useful change if you wanted drive and a loss of travel if you wanted to coast.
  The driver's next foot movement could change either result.
- **Lift-off is a real trade-off.** Time from released pedal to first negative torque increases by a paired
  median of 30 ms over 331 lifts and 90 ms for the 82 light lifts at ≥1900 rpm. The latter group's median jerk
  goes from 1.32 to 2.62. The usual −10 Nm check omits 14 lifts in each Normal replay. Neither crossing
  measures continued vehicle acceleration. The unchanged tip-out ramps start from a different torque.
- **Sport is less convincing.** Presses reaching drive within one second rise from 155 to 170, with a 50 ms
  median advance on the 155 shared hits. Across all presses 85 get rougher and 35 smoother beyond the same
  tolerance. Lift-off crosses zero 70 ms later, 130 ms later for light lifts at ≥1900 rpm. The standard
  check flags light press jerk, jerk out of fuel cut, lift jerk and time to −10 Nm. Normal flags the first and last.
- **Rolling starts address an old problem (E9).** The table uses three modelled foot patterns across 2–6 km/h.
  The [recorded approaches](CHANGES_v5.md) give a more modest result. Of the 12 missing reserve on v4,
  the median gain was 54 rpm and four minima below 750 rpm became two. Standing starts barely change in Normal.
  The older scorecard predicts worse roughness at 3–13 km/h (press jerk p90 13.9 to 15.4, 54 events).
  With little validation in this range, the exact 11/13 km/h thresholds are less certain than the direction of the fix.

## Which changes earn their place?

Putting only the v5 pedal maps into the v4 model recovers the same 154 Normal hits and the same 30 ms lift penalty.
The median advance on the 138 shared hits is 60 ms. For firm presses this maps-only replay gives 11.93 m/s³
versus 9.93 with the complete image. Of 30 firm presses, 22 get smoother and three rougher versus v4.
The Normal light-press penalty and firm-press improvement both survive changing the driveline frequency parameter
from 3.6 to 2.8 and 2 Hz. The counts depend on this assumption. For example, the 20 rougher high-rpm light
presses become 14 and nine. The frequencies span [observed shuffle](../../../docs/ECU_SIMTEC75.md).

**Downshifts need a separate comparison.** The scorecard's clutch-down screen requires the clutch already down
200 ms before the press. That excludes the owner's early blip (E15). A synthetic fast press and the
clutch-down sample alone cannot settle this. Shortening zone 3 on firm presses would affect in-gear torque too.
Recheck the 30 firm presses and their roughest cases in both modes on any rebuild.

An exploratory check with the concurrent downshift study included 50 abrupt blips around actual gear changes,
allowing gas before the clutch. Integrating positive torque over the same recorded windows put this image ahead
of v4 on 38/50 Normal blips but only 19/50 Sport blips. With faster filling at high demand those counts were
36/50 and 10/50. Neither replay beat v2 on any of the 50 in either mode. This is potential rev gain, with
unknown clutch load. Treat the direction as tentative. The faster model missed its stock blip validation
target (median torque RMSE 36.5 Nm against 30). These figures use the in-progress blip extractor and are
separate from the committed comparison below.

## What could overturn this assessment?

- The simulator was fitted to these recordings. The feedback check uses pull delay and missed presses as proxies for
  the owner's complaint about smoothness. Agreement is not independent validation. On historical Normal inputs the
  replay reaches drive within one second 149 times against 155 in the ECU torque estimates. Median absolute timing
  error on shared hits is 50 ms for presses and 30 ms for lifts, rising to **235 ms for firm lifts**.
  Jerk is unmeasured. The paired replay excludes short lift/reapply cycles and clutch-in shocks.
- Neutral's worst modelled slope improves from +1.2 to −1.0 Nm per 1000 rpm. Confirm held revs in the car.
  Preserve v4's praised no-pedal crawl. Idle calibration is unchanged, but idle crawl, hills, steady-pedal rocking,
  deceleration fuel return, A/C and fan load, and cold catalyst-heating behaviour remain unverified. Spark hand-over
  also changes during warm-up. The [reserve cost estimate](DESIGN_v5.md) rises from an upper bound of 3% to 4% of
  total fuel in the slow-driving sample. This does not predict actual consumption or mixture on either fuel.
- Record v4 before losing the baseline and learned trims. On both fuels compare the same route, warm, with the
  same loads. Include gentle partial lifts, a short lift and reapplication, full lifts, crawling, standing and
  rolling starts, ordinary downshifts and steady cruise. Record comfortable events too. Judge first contact,
  the following kick and the release separately. **Prefer v4 if quicker pickup costs control, raises lift-off
  push or spoils crawling.** Keep Sport separate. No further calibration change follows from this replay alone.

## Reproduction

Use the [paired report](../../../docs/CALSIM.md) alongside the standard checks. The main tables use the simulator,
case set and calibration at `614cd302`. Later simulator changes can move the figures even on the same image.
The scorecard and calsim use different event screens and air models.

```bash
python3 -m tools.calsim compare stock v2 v3 v4 v5
python3 -m tools.calsim compare stock v2 v3 v4 v5 --sport
python3 -m tools.calsim check v5 --against v4
python3 -m tools.calsim check v5 --against v4 --sport
python3 -m tools.calsim.paired v4 v5 --validate
python3 -m tools.calsim.paired v2 v5
python3 -m tools.calsim.paired v4 v5 --sport
python3 -m tools.calsim.paired v4 v5 --maps-only
python3 -m tools.calsim.paired v4 v5 --hz 2.8
python3 -m tools.calsim.paired v4 v5 --hz 2
python3 ecu/simtec75/custom/scorecard.py v2 v4 v5
```
