# Simtec 75 custom calibration v3

> **Flashed to the car on 2026-12-21 (over v2);** see [APPLIED_MODIFICATIONS.md §8](../../../docs/APPLIED_MODIFICATIONS.md). Target: `O758301C` + `SA58300A`, 2007 Opel Astra-H `Z16XER` manual (petrol & LPG).

| File | What it is |
|---|---|
| `out/SA58300A_custom_v3.dr` | The calibration, both checksums fixed (CRC `0xd767`, Level-2 sum `0xa65b7e8a`, SHA-256 `cae60f5201f4c839…`) |
| `DIFF_v3.md` | Auto-generated parameter & byte diff against stock `SA58300A.dr`, plus automated safety checks |
| `compare_v3.html` | Interactive Stock vs v3 comparison charts (Normal & Sport) |

Build and check: `python3 ecu/simtec75/custom/build.py v3`

---

## Why v3 exists (summary of Dec 18–20 drive logs & complaints)

On v2, the owner loved the 1st-gear crawl (`21:06:37`), strong pull (`21:11:50`), cold idle, and controllable pedal travel, while reporting:
1. **Harsh low-rpm lift-offs & "breaking/clunk" noise** — two candidate mechanisms inferred on Dec 19–20 logs:
   - *Idle-entry cliff* (`2026-12-20_1923_v2` Marks 1 & 3, `2026-12-19_1725_v2` Mark 2): v2 sped up the single-zone idle lift-off ramp `6–10×` (from `150–250` to `25` passes), crossing zero torque `2.1×` faster than stock (`~185 ms` vs `~400 ms`) under heavy spark retard.
   - *Clutch-switch flare spark cut* (`2026-12-20_1923_v2` Mark 2, also present on stock): if the flare path is selected, it uses `c_ignpath_blend_dn_flare = 65535` (**10 ms instant**), dropping torque at `380–450 Nm/s` (p90 up to `1150 Nm/s`) before the plates fully separate.
2. **2nd/3rd-gear oscillations & "jello" tip-in/lift-off feel** (`2026-12-20_2052_v2` `21:01:17`, `21:03:52`, `21:05:33`) — driven by v2's `10.7×` faster anti-stall filter (`32/256`), steep low-pedal launch-lift slope, flattened `gap_fac`, and `z_out_lo = −35 Nm` putting the whole lift-off into a single uncushioned zone.
3. **Abrupt count-1 pedal jump (`+8.5 Nm` at 800 rpm)** and **leftover gear-specific / Z18XER-copied tables** from v1/v2 (`m_fc_reentry_steps` WA convention, per-gear `tipout_z2/z3`, per-gear `m_fuelcut_rpm_offset`, neutral vs in-gear idle ramps).

---

## What changed from v2 → v3 (7 targeted changes)

Everything not listed below (all v2 cold-start/fan/overheat/oil-life/A/C pull-away/idle reserve/idle-I changes, plus stock base/optimum spark maps, knock, VVT, fueling, rev limiter, alternator/fan load filters, and Level-3 Q/A tables) is unchanged.

| # | Area (address) | Stock | v2 | **v3** | Why |
|---|---|---:|---:|---:|---|
| 1 | **Pedal curve — byte 1 & light-pedal RPM slope** (`0x7AD00/B300`, `0x7BB00/C200`) | 21% standstill / 0% moving at 0.4% (800 rpm) | `7.6%` (`+8.5 Nm` jump); slope `−2.53 Nm/100 rpm` @ 2.4% | **`2.7%`** (`+3.0 Nm` jump, cleanly above `1.0%` idle-exit gate); slope **`−1.03 Nm/100 rpm`** @ 2.4% | Softens the abrupt first-touch step and halves light-pedal oscillation pumping while keeping 10–25% pull-away strong (`33.3% / 44.3% / 54.0%` at 800 rpm). |
| 2 | **Dedicated zero-crossing lift-off band & uniform ramps** (`0x7DF4A/DF5A`, `gap_fac`, Normal/Sport `tipin/tipout`, `idle_tipin/out`) | `z_out = −35..+20 Nm`, per-gear ramps, `gap_fac` min `15` | Same `z_out`, per-gear `tipout_z2/z3`, `gap_fac` min `160`, `idle_tipin/out = 0` in N / `8, 25` in gear | **`z_out = −8..+10 Nm`**; **all 14 maps uniform across N & gears 1–5**; Normal tip-out `10/16/10` (~`107 Nm/s` across zero, `360 ms` settle); Sport `6/12/8` (`260 ms`); `gap_fac` min `80`; `idle_tipin = (20,40,120…)`, `idle_tipout = (40,60,80,90…)` | Isolates zero-crossing lash cushioning into an 18 Nm band instead of slowing the whole lift-off. Removes v2's `423–448 Nm/s` lift-off slam and `-560 Nm/s` idle-entry cliff (`3–3.6×` gentler than v2's `25` passes) without throttle hang, neutral blip overshoot, or cold idle-branch L2 debounce, while damping `±2–5 Nm` ripples (`gap_fac` still `5.3×` faster than stock). |
| 3 | **Balanced anti-stall filter** (`0x7012B` + L2 mirror `0x73A23`) | `3/256` (`τ ≈ 3.41 s`) | `32/256` (`τ ≈ 0.32 s`) | **`8/256` (`τ ≈ 1.28 s`)** | `4×` slower than v2 to cut oscillation pumping (`2.76 → 1.27 Nm` p-p replay) and fixed-pedal dip (`10.3 → 6.0 Nm/s`), while still `2.7×` faster than stock. Unfiltered stall catch below `624 rpm` (`0x70696 = 6554`) stays intact. |
| 4 | **Z16XER-native staged fuel return** (`0x71976`, `0x7197C`) | `0x4040 / 0x0000` (7/8, 8/8) | `0x2088 / 0x1040` (WA convention) | **`0x5089 / 0x4040`** (5/8, 7/8, 8/8 firing) | Replaces v1/v2's Z18XER-copied step words with stock `SA58300A`'s own mask-table indices (`0x7194A[5]=0x089`, `[4]=0x040`). |
| 5 | **Uniform fuel-cut threshold & warm return rpm** (`0x7CE68`, `0x770F5`, `0x77073`) | Offset `700/600/550` by gear; return `1024–1184` (A/C off) / `1376–1440` (on) | Offset still `700/600/550`; return `1280` (50 °C A/C on still gear-varied) | **Offset uniform `[800,800,700,600,550,550]`** (`E740 = 1330` A/C off / `1400` on in all gears); **warm return `1216 rpm` A/C off / `1280 rpm` A/C on** (both 50 °C & 80 °C flat across all gears) | Removes gear-specific `E740` and 50 °C A/C-on fuel-return gear dependence. Keeps `+436 rpm` above idle / `+114 rpm` below `E740` (A/C off) and the matching `+430 rpm` above idle / `+120 rpm` below `E740` (A/C on), shrinking the idle-coast rocking band while staying `+128..+192 rpm` above stock A/C-off. |
| 6 | **Clutch-switch flare spark blend** (`0x70596`) | `65535` (10 ms instant) | `65535` (10 ms instant) | **`6554` (~100 ms sweep)** | Softens the instant spark cut across clutch-switch-to-plate-separation travel. Retains the soft rev limiter (`6496 rpm`) and independent hard fuel cut (`6796 rpm`). |
| 7 | **Idle-entry spark blend** (`0x70598`) | `1311` (~500 ms sweep) | `1311` (~500 ms sweep) | **`819` (~800 ms sweep)** | Gentle idle-entry spark-path blend between `SA58300A` (`1311`) and `WA58300A` (`393`). |

*(Note: base/optimum ignition timing maps, knock thresholds/retards, latest-angle spark safety floor, fueling, lambda control, VVT cams, and rev limiters are all **100% stock**.)*

---

## Safety & Verification Results

- **Checksums & allowlist:** Main CRC-16 = `0xd767` (OK), Level-2 sum = `0xa65b7e8a` (OK); all `3,048` modified bytes strictly in the explicit allowlist.
- **Level-3 Watchdog Q/A:** Zero overlap with all `36` protected ranges.
- **Level-2 E-Gas monitor (`mon_perm_tq` `0a8634`/`0a58c2`):**
  - *3-zone branch (filtered request proxy, fixed 50 Nm tolerance):* `99% → 0%` lift-offs (`1000..6000 rpm`, neutral & gears 1–5, Normal & Sport) → slowest settle **`370 ms` Normal / `270 ms` Sport**, max debounce **`0/12`**.
  - *3-zone branch with real `m_mon_tq_tol` (`0x73ACE`) + 150 ms air lag (no spark retard, zero floor):* max **`0/12`**, worst `(excess − tol)` = **`−50.0 Nm`** (`Normal 2500 rpm g0`).
  - *Idle branch (`m_tipout_idle` `0x7771A`) with real `m_mon_tq_tol` + 80 ms air lag (no spark retard, 0–80 °C, g0 & g2):* slowest `≤ 0 Nm` = **`860 ms`**, max **`0/12`**, worst `(excess − tol)` = **`−36.2 Nm`** (`25 °C / 1600 rpm g0`).
- **Pedal & L2 ADC check:** Max vs L2 ceiling across `11,088` grid points = `−0.93%`; integer ADC count check (`200..768 × 600..6750 rpm`) worst `+0.00%`; real-car pedal sweep `|mon_p1 - mon_p2| = 3` (tol `≥ 75`).
- **Non-gear-specific check:** All 14 damping maps (all 8 cols equal), all 6 fuel-cut offset rows (all 7 cols equal), and 50 °C / 80 °C fuel-return rows A/C off & on (all 7 cols equal) are uniform across neutral & gears 1–5; `Zone 2` spans `−8.0..+10.0 Nm` across zero torque.
- **Rev limiter + clutch-in check (`c_ignpath_blend_dn_flare = 6554`):**
  - Soft PI rev limiter (`0c8590` @ **`6496 rpm`**) feeds `tq_coordinator` (`0d13b6`) as `min(v_tq_revlim, v_tq_req_ign_in)` — it overrides the spark blend immediately.
  - Hard 4-cylinder fuel cut (`0d3a22` @ **`6796 rpm`**) cuts all injectors independently of the spark path.
  - Reported illustrative (simulation code absent from this build) WOT clutch-in at `6350 rpm` (plates already fully open at `t = 0`, `140 Nm` indicated decaying at `τ = 120 ms`) peaks around **`6501 rpm`** (`+151 rpm`), caught right at the soft limiter and `~295 rpm` below the hard fuel cut (`~635 rpm` below P0219 overspeed at `7136 rpm`).
- **Map-pack diff:** `python3 -m tools.simtec_mappack diff stock v3` shows zero Level-3 warnings and zero Z18XER-copy warnings on `m_fc_reentry_steps` or any new v3 item (only the 3 expected `218` ADC pedal-zero coincidences noted in `AGENTS.md`).
- **Backward reproducibility:** `SA58300A_custom_v1.dr` (`5cea2697…`) and `SA58300A_custom_v2.dr` (`86143fca…`) rebuild byte-for-byte identically.

---

## Flash review · 20 December 2026 (updated)

**Ready for controlled experimental testing.** Both concrete issues found in the earlier review are now fixed in `cae60f5201f4c839…` (CRC `0xd767`):

- **`m_tipout_idle` (`0x7771A`) capped at `(40, 60, 80, 90…)` passes** (down from `150–180`) across neutral and all gears: still `3–3.6×` gentler than v2's `25` passes, avoids throttle hang / neutral blip overshoot, and clears the idle-branch + 80 ms air-lag Level-2 check (`0/12`, `−36.2 Nm` worst margin at `25 °C / 1600 rpm`).
- **A/C-on fuel return flattened at both 50 °C and 80 °C to `1280 rpm`** (`0x7708F` & `0x77096`), removing the missed gear-dependent 50 °C row and keeping the same `+430 rpm` cushion above `850 rpm` A/C idle (`+120 rpm` below `E740 = 1400 rpm`).

Remaining qualifications to keep in mind during testing:
- The offline Level-2 simulations use a simplified air-lag model rather than a full engine load/spark plant, though they are conservative (zero spark retard assumed).
- [Flare arming](../re/notes/32_drivetrain.md) has additional conditions beyond clutch position; confirm path selection and torque delivery via `$23` if investigating the clunk further. The reported `6501 rpm` peak is illustrative (simulation code not in this build).
- Staged fuel return (`0x5089 / 0x4040`) and the softer spark-path blends (`6554` / `819`) remain experimental until tested on petrol and LPG; `0d5812` cancels staged return immediately if rpm falls fast or reaches idle target.
- The existing `+10.9%` LTFT lean-mixture investigation is unchanged from v2 and should still be resolved before high-load WOT runs.

Start with stationary / low-speed idle and A/C recovery checks on petrol, then LPG, with verified rollback to v2 or stock available.

## First Drive Checklist

Flash command (once ready):
```bash
python3 -m tools.simtec_flash flash -p /dev/ttyUSB0 --image ecu/simtec75/custom/out/SA58300A_custom_v3.dr --sha cae60f52
```
Record with `tools.ecudash` (`--focus tipin` + built-in laptop mic + phone motion) and test:
1. **Stationary / low-speed idle & A/C recovery** (first on petrol, then LPG) — verify idle stays steady when turning A/C on/off and after gentle neutral blips.
2. Low-rpm **idle-entry lift-offs** (1st/2nd around 1100–1500 rpm) — check if the transmission shake/clunk is gone and verify no throttle hang or blip overshoot.
3. **Brisk fast clutch-ins** (especially shifting 1→2 and 2→3) — check if the subtle clunk softens *and* watch for any unwanted rev flare (rpm rising after lift) on quick shifts.
4. **2nd/3rd-gear light-pedal rocking & "jello" tip-ins** — verify oscillation damping and whether braking feel after lift-off stays prompt.
5. **Coasting fuel return at `1216 rpm` (A/C off) / `1280 rpm` (A/C on)** on both petrol and LPG — check smoothness and confirm idle does not dip or stall.
6. **Very light first touch in 1st gear** and **steady 1st-gear crawl** — verify the gentler count-1 step feels natural without hurting launch pull.
