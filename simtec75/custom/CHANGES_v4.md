# Simtec 75 custom calibration v4

> **On the car since 2026-12-22 00:15 EET, read back and verified (`9cd0d275…`).** Next step: [DESIGN_v5.md](DESIGN_v5.md). Target: `O758301C` + `SA58300A`, 2007 Opel Astra-H `Z16XER` manual (petrol & LPG).

| File | What it is |
|---|---|
| `out/SA58300A_custom_v4.dr` | The calibration, both checksums fixed (CRC `0x28aa`, Level-2 sum `0xa65b848a`, SHA-256 `9cd0d2758195d2b2…`) |
| `DIFF_v4.md` | Auto-generated parameter & byte diff against stock `SA58300A.dr`, plus automated safety checks |
| `compare_v4.html` | Interactive Stock vs v4 comparison charts (Normal & Sport) |

Build and check: `python3 ecu/simtec75/custom/build.py v4`

---

## Why v4 exists (summary of Dec 21 `delivery,tipin` + parked drive logs)

Across `2026-12-21_0151_v3` (14 min petrol), `2026-12-21_1954_v3` (45.5 min traffic with 12 `delivery`/`tipin` blocks on petrol & LPG, A/C off & on), and `2026-12-21_2040_v3` (parked neutral hold), the owner loved v3's smooth first-touch crawl, uphill reverse, and milder transmission clunk, while our `delivery` and `tipin` logs pinned down **five specific root causes** (and ruled out transient spark retard `0.00°`, wall-film fuel `0.00 ms`, and anti-jerk `0.00 Nm` on every bad transition):

1. **Neutral 2000 rpm drop & hunting (`1954_v3` `20:39:18` EET, `2040_v3` `20:41:03–20:41:35` EET):** Flattening pedal demand above `1600 rpm` (`9.2%` flat at `5.1%` pedal) while max torque rises with rpm meant holding a motionless `6.7%` pedal actually produced a `+0.9 Nm/1k rpm` upward slope and a `−7.5 Nm` torque valley around `1581 rpm`, causing positive-feedback collapse to `1192 rpm` and limit-cycle hunting (and requiring only ~7% pedal for 2000 rpm vs stock's ~10–12%).
2. **Engine-braking lift-off slam & pogoing (`1954_v3` `20:34:31`, `20:28:38`, `20:30:11` EET):** Lifting from light cruise (`0` to `−4 Nm`) exited v3's `−8..+10 Nm` Zone 2 band almost immediately and hit fast Zone 1 (`10` passes = `100 ms`), slamming `tq_damped` straight to `−22..−25 Nm` and firing `21–56°` of torque-demanded spark pullback (`tq_eff: 0.87 → 0.11`, actual torque `−6.5 → −21.8 Nm` in `<200 ms`, causing `±110 rpm` pogoing).
3. **Jumpy tip-in out of fuel cut (`1954_v3` `20:11:59` EET downhill 3rd, `20:28:00` EET *"extremely jumpy"*):** Because `CC02 = 3` fires all cylinders immediately on pedal press, smoothing relies solely on `0d1538` tip-in Zone 1 & Zone 2. v3's `m_tipin_z1_man = 3` (`20 ms` effective) teleported `tq_damped` out of overrun in one tick (`eff: 0.00 → 0.49/0.99`, kicking `+7 Nm` at `2.7%` pedal and `+20.7 Nm` in `200 ms`).
4. **Abrupt coast-down fuel return (`1954_v3` `20:05:27`, `20:10:08`, `20:19:53` EET):** Median target step was `+14.7 Nm` A/C off and `+22.3 Nm` A/C on as 2-stage `5/8 → 7/8 → 8/8` return ended overrun drag abruptly.
5. **Easier launch dips (`10` dips `<580 rpm`, min `441 rpm`) & upshift clutch-in rev flare (`20:20:32` EET `+182 rpm`, `02:04:24` EET `+203 rpm`):** v3's softer `2.4–7.5%` launch lift + `4×` slower anti-stall filter (`8/256`) made low-pedal pull-aways dip more easily than v2, while `100 ms` flare blend + `800 ms` idle blend + `100 ms` Zone 3 let revs rise on brisk upshifts.

---

## What changed from v3 → v4 (6 targeted changes)

Everything not listed below (all v2/v3 cooling fan, overheat, oil-life, A/C pull-away, cold idle, warm 780/850 idle, idle reserve/I, `1216`/`1280 rpm` flat warm fuel return, uniform `E740` offsets, `0.45 s` fuel-cut delay, plus stock base/optimum spark maps, knock, VVT, fueling, lambda, rev limiters, alternator/fan filters, and Level-3 Q/A tables) is unchanged.

| # | Area (address) | v3 | **v4** | Why |
|---|---|---:|---:|---|
| 1 | **Unified pedal maps with gentle light-pedal RPM taper** (`0x7AD00 = 0x7B300` Normal, `0x7BB00 = 0x7C200` Sport) | Flat above `1600 rpm` (`+0.9 Nm/1k rpm` valley at 2k) | **Standstill == Moving identically** (zero speed-dependent switching); gentle cosine RPM taper (`0.70×` @ 2000 rpm, fading smoothly `5% → 30%` pedal, `dT/dRPM ≈ −6.1 Nm/1k rpm`) | Eliminates neutral 2000 rpm hunting with no speed-dependent pedal lookup (**correction 2026-12-22:** `0xE4C4` is *not* neutralized, it still switches the air reserve `0xE596` off above 7 km/h, see [DESIGN_v5.md](DESIGN_v5.md)), keeps 100% full torque on hill starts (`≥ 30%` pedal or `≤ 1000 rpm`), and gives natural cable-throttle light cruise (`~20%` pedal @ 100 km/h). |
| 2 | **Low-rpm launch lift & anti-stall filter** (`0x7AD00/B300/BB00/C200`, `0x7012B` + L2 `0x73A23`) | Soft `2.4–10.2%` lift (`4.5..13.5`); `8/256` (`τ = 1.28 s`) | Keep v3's silky `0.4%` touch (`1.4`), restore half of v2's `2.4–14.9%` lift (`7.5..16.0`); **`14/256` (`τ = 0.73 s`)** | Restores v2's stall-proof launch confidence (`1.75×` quicker catch than v3, still `2.3×` calmer than v2) while keeping v3's praised crawl and uphill reverse. |
| 3 | **Tip-out 3-zone ramps** (cal `0x7765A / 0x7755A / 0x7745A`, Sport `0x7769A / 0x7759A / 0x7749A`; desc `0x92380/74/68`, `0x92490/84/78`) | Normal `10 / 16 / 10` (`Z3/Z2/Z1`), Sport `6 / 12 / 8` | **Normal `8 / 18 / 21`** (`80 ms` fast drop `>+10 Nm`, `180 ms` lash `+10..−8 Nm`, **`210 ms` engine-braking `−8..−25 Nm`**); **Sport `6 / 14 / 16`** | `2.1×` gentler roll into engine braking (kills the `20:34:31` `eff 0.87→0.11` slam and pogoing) while unloading faster above `+10 Nm` to curb rev flare. |
| 4 | **Tip-in 3-zone ramps** (cal `0x7784A / 0x7794A / 0x77A4A`, Sport `0x7788A / 0x7798A / 0x77A8A`; desc `0x922D8/E4/F0`, `0x92454/60/6C`) | Normal `3 / 10 / 12` (`20 / 90 / 110 ms` eff), Sport `3 / 7 / 6` | **Normal `9 / 14 / 12`** (**`80 ms`** overrun/fuel-cut exit, **`130 ms`** lash, `110 ms` pull); **Sport `6 / 10 / 8`** | `4×` smoother fuel-cut exit (`CC02 = 3`) and gentler lash take-up without slowing positive acceleration. |
| 5 | **3-stage Z16XER-native coast fuel return** (`0x71976/7C/82`) | 2-step `0x5089 / 0x4040` (`5/8 → 7/8 → 8/8`) | **3-step `0x2069 / 0x5089 / 0x4040`** (**`4/8 → 5/8 → 7/8 → 8/8`**, stock `0x7194A` indices `2, 5, 4`) | Softens the `+14.7/+22.3 Nm` coast-down idle kick; cancels via `0d5812` when rpm reaches the idle target (**correction 2026-12-23:** the "falls fast" exit needs about −2000 rpm/s and mostly does not trigger with the clutch pressed, so revs dip to 644–720 rpm, see the [v4 drive](../../../traces/drives/2026-12-23_1814_v4/findings.md)), or on pedal press (`CC02 = 3`). |
| 6 | **Clutch-in flare & idle-entry blends** (`0x70596`, `0x70598`, `m_tipout_idle` `0x7771A`) | `6554` (~100 ms), `819` (~800 ms), `m_tipout_idle (40,60,80,90…)` | **`13107` (~50 ms)** flare blend (`5×` softer than stock 10 ms), **`1092` (~600 ms)** idle blend, **`m_tipout_idle (35,50,65,75…)`** | Cuts upshift clutch-in rev flare (`+182/+203 rpm`) while keeping the milder v3 clunk and improving idle-branch L2 margin. |

---

## Safety & Verification Results

- **Checksums & allowlist:** Main CRC-16 = `0x28aa` (OK), Level-2 sum = `0xa65b848a` (OK); all `3,019` modified bytes strictly in the explicit allowlist.
- **Level-3 Watchdog Q/A:** Zero overlap with all `36` protected ranges.
- **Unified pedal & neutral stability checks:** Standstill == Moving byte-for-byte (both Normal and Sport, zero speed-dependent switching); strictly `dT/dRPM < 0` across `1000–3200 rpm` at `2.4–14.9%` pedal; max vs L2 ceiling across `11,088` grid points = `−1.84%`; integer ADC count check (`200..768 × 600..6750 rpm`) worst `+0.00%`; smoothness Normal `1.54×`, Sport `1.64×` (`≤ 1.65×`).
- **Level-2 E-Gas monitor (`mon_perm_tq` `0a8634`/`0a58c2`):**
  - *3-zone branch (filtered proxy):* slowest `99% → 0%` settle **`500 ms` Normal / `380 ms` Sport** (`≤ 500 ms`), max debounce **`0/12`**.
  - *3-zone branch with real `m_mon_tq_tol` (`0x73ACE`) + 150 ms air lag (no spark retard, zero floor):* max **`0/12`**, worst `(excess − tol)` = **`−50.0 Nm`**.
  - *Idle branch (`m_tipout_idle` `0x7771A`) + 80 ms air lag (no spark retard, 0–80 °C, g0 & g2):* slowest `≤ 0 Nm` = **`730 ms`**, max **`0/12`**, worst `(excess − tol)` = **`−48.9 Nm`** (more margin than v3's `−36.2 Nm`).
- **Non-gear-specific check:** All 14 damping maps, all 6 fuel-cut offset rows, and 50/80 °C fuel-return rows (A/C off & on) are strictly uniform across neutral & gears 1–5.
- **Flash simulation & backward reproducibility:** `simtec_flash simulate` v3→v4 OK (`violations: none`), 36/36 `simtec_flash` unittests PASS, and `v1` (`5cea2697…`), `v2` (`86143fca…`), and `v3` (`cae60f52…`) rebuild byte-for-byte identically.

## First Drive Checklist

Flash command:
```bash
git pull
python3 -m tools.simtec_flash flash -p /dev/ttyUSB0 --image ecu/simtec75/custom/out/SA58300A_custom_v4.dr --sha 9cd0d275
```
*(Remember the 30 s ignition-on throttle relearn before starting!)*

Test in one short drive (`python3 -m tools.ecudash --profile v4 --focus delivery,tipin --note "v4 first test"`):
1. **Parked neutral 2000 rpm hold** (petrol & LPG) — verify revs sit rock-steady around ~10% pedal with zero drop or hunting.
2. **2nd/3rd-gear light-cruise lift-offs** (like the bad `20:34` lift-off) — verify engine braking rolls in smoothly without lurching/pogoing.
3. **Light tip-ins out of fuel cut** (downhill 3rd / ~2000 rpm) — verify the abrupt fuel-cut exit jump is smoothed out.
4. **Coast-downs to idle** (A/C off & on, petrol & LPG) — check the 3-stage `4/8→5/8→7/8→8/8` fuel return feels smoother with zero stall risk.
5. **1st-gear pull-aways & brisk 1→2 / 2→3 upshifts** — verify launches feel more stall-proof than v3 and upshifts don't flare `+180 rpm`.
