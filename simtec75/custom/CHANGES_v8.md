# Simtec 75 custom calibration v8

> **Built and simulated 2026-12-25; not flashed yet.** Target: `O758301C` + `SA58300A`, 2007 Astra-H `Z16XER` manual, petrol (95 & 98 RON safe) and LPG.
> File `out/SA58300A_custom_v8.dr`, SHA-256 `d4acf9ba…`, CRC `0x6909`, L2 sum `0xa65b9823`. Diff and automated checks: [DIFF_v8.md](DIFF_v8.md), charts: `compare_v8.html`.
> **One-touch starter cranking (`c_starter_keyoff_abort`) is reverted to stock** on this calibration-only file (no clutch-in check in stock program; saved for the custom program).

**Clean-sheet balance built from raw recordings, firmware disassembly, and real-firmware C166 simulation.** 2,913 bytes differ from stock `SA58300A`. Base/optimum spark maps, warm transient spark retard (`0x76DAC`), exhaust VVT (`0x7560D`), knock control, fueling, idle spark reserve (`0x7DB62`/`0x780FA`), anti-jerk, and rev limiter stay **100% stock** for full 95 RON petrol and LPG safety.

## What `v8` fixes

1. **Calm, long, predictable low-speed pedal (`>9 km/h`) with no power fade:** `v6` and `v7` stacked a huge low-RPM hump (`36.8%` at 5% pedal / 800 rpm, `55.3%` at 10%) into the shared moving map so starts and neutral holds would work. On the car, that doubled low-speed shake in 2nd gear (`5.85 → 11.9 rpm` HP SD), made light throttle touchy, and caused `−40 Nm` of torque to fade away as revs climbed from 800 to 1600 rpm. `v8` separates the **Moving** map (`>9 km/h`, long, fine, linear) from a harmonized **Standstill** map (`<7 km/h`, smooth launch support + neutral RPM governor) with a tiny `0.9–1.1%` first pedal count and a crisp **0.8 s** Standstill→Moving blend (`0x705AA = 1638` vs stock 4.0 s) so 1st-gear pulls transition smoothly onto the Moving map without dipping (`min` pull torque at 20% pedal doubles from `9.2 → 19.2 Nm`).
2. **Standstill "first big jump then revs drop back down":** Caused by two things working together: `v7`'s 800 rpm pedal hump and the slow-sinking anti-stall floor (`c_antistall_filt_k = 14`, τ = 0.72 s), which held the pedal floor near `0 Nm` for ~1 s and then sank it to `−20 Nm`. Speeding `c_antistall_filt_k` to `32` (τ = 0.32 s, with L2 mirror), raising the instant catch threshold to `0.85×` idle (`~663 rpm`), and tuning the smooth Standstill governor (`0.36 / 0.74 / 0.90` across `1600–2400 rpm`) eliminates parked rev-hold bistability in both Normal and Sport (`calsim` real-firmware `parked.spread`: **`31 rpm` Normal / `84 rpm` Sport**, vs. `988 / 896 rpm` on `v1`).
3. **Abrupt power cut-in / cut-out across zero torque:**
   - **Tip-in:** `v4`–`v7` left tip-in Zone 2 at stock `−6..+24 Nm`, with fast `tipin_z1 = 9` coming out of fuel cut and `m_tip_gap_factor` flattened to `255` in `v7`. `v8` narrows tip-in Zone 2 to **`−5..+5 Nm`**, shapes `tipin_z1` (`[8, 10, 12, 12, 12, 10, 8, 8]`, no-gear `6`) and `tipin_z2` (`[12, 15, 18, 18, 18, 14, 12, 12]`, no-gear `10`) across `800..4000 rpm` (identical across all gears 1–5 — peak cushioning in `1216–2016 rpm` city traffic, snappier off idle & at `2400–4000 rpm`), keeps `tipin_z3 = 16` crisp once on power (`12` at 800 rpm, 70 ms no-gear), smooths `m_tipin_pedal_factor` across all RPMs (`1.00 / 0.86 / 0.70 / 0.47×` in Z1/Z2, `0.39×` in Z3 — eliminating `v6`/`v7`'s sharp `14→30%` cliff and `800→2016 rpm` step while lifting weakest-20% downshift blips from `325 → 907 rpm` Normal and `603 → 1107 rpm` Sport), and restores mild gap rounding (`112/255` at small gaps, still 7.5× faster than stock `15/255`). How much the car actually shakes is only measured on the road (`calsim shake`), not predicted by simulation.
   - **Lift-off (fast Zone 3 + narrow zero-crossing Zone 2):** keeping **Zone 3 fast (`6` passes)** kills positive torque down to `+2 Nm` in **`50 ms`** (faster than stock's `70 ms` and far inside Level-2's `280 ms` hold, eliminating forward coast-over and keeping quick-upshift flare tight), while narrowing **tip-out Zone 2 to `+2..−8 Nm`** with **`50` passes** (`Z1 = 35`) focuses damping strictly onto the zero-torque driveline-slack crossing (real C166 Level-2 counter `0/12` across all worst-case WOT lifts, 1000–6000 rpm, cold & warm, petrol & LPG). Fuel-cut delay is set to **`0.60 s`** (between `0.45 s` and stock `0.90 s`).
4. **Slowing-down bump in 2nd gear:** Moving the reserve/standstill speed window from `11/13 km/h` to **`7/9 km/h`** (tight 2 km/h hysteresis, `1.8 s` fade-in matching spark handover, `0.8 s` fade-out) still covers rolling starts in 1st gear (`≤6.9 km/h`), while keeping 2nd gear (`>10.5 km/h`) cleanly on the Moving map—cutting the unasked slowing-down torque bump from `13.8 Nm` down to `3.9 Nm` (better than stock `4.4 Nm`).
5. **Electrical-load idle dips:** Adopts GM's 2011 Z16XER (`XA58301A`) fast alternator-load down-filter (`0x7054C = 6554`, τ ~0.1 s vs 3.3 s stock; `0x7054E = 328`).
6. **Sport mode:** ~1.3× punchier initial moving travel (reaching full pull around ~70% pedal) with crisper ramps (tip-in `11 / 18 / 12`, no-gear `6 / 8 / 7`; tip-out `6 / 38 / 26`) while sharing the same smooth zero-crossing bands.

## What changed from `v7`

| # | Item | `v7` | **`v8`** | Why |
|---|---|---:|---:|---|
| 1 | Pedal maps (`0x7AD00`, `0x7B300`, `0x7BB00`, `0x7C200`) | Unified `v6+v7` steep 800-rpm hump (`55.3%` @ 10% / 800 rpm) | **Harmonized Moving (long/linear, `24.8%` @ 10% / 800 rpm) + Standstill governor (`<7/9 km/h`)** | Calm low-speed control & minimal fade while driving; steady neutral holds & clean launches at standstill |
| 2 | Standstill/reserve window & fade (`0x7045E/D`, `0x705A8/AA`) | `11 / 13 km/h`, `1.8 s` in / `4.0 s` out | **`7 / 9 km/h`, `1.8 s` in / `0.8 s` out** | Covers rolling 1st starts (`≤6.9 km/h`), keeps 2nd gear reserve-free, and eliminates 1st-gear pull fade |
| 3 | Tip-in Zone 2 boundaries (`0x7DF6A` / `0x7DF7A`) | Stock `−6 .. +24..+8 Nm` | **`−5.0 .. +5.0 Nm` flat** | Isolates tip-in backlash cushioning strictly across zero torque so Zone 3 can stay crisp |
| 4 | Tip-in ramps Normal (`0x922D8/E4/F0`), in-gear / no-gear | `9 / 30 / 60` (`30` @ 800) / `9 / 14 / 12` | **`Z1=[8,10,12,12,12,10,8,8]`, `Z2=[12,15,18,18,18,14,12,12]`, `Z3=16` (`12` @ 800) / no-gear `6 / 10 / 8`** | Peak city cushion (`1216–2016 rpm`) with zero Zone 2→3 slope kink, snappier off-idle & 2400–4000 rpm pickup (identical across all gears 1–5) |
| 5 | Tip-in ramps Sport (`0x92454/60/6C`), in-gear / no-gear | `6 / 22 / 45` (`22` @ 800) / `6 / 10 / 8` | **`Z1=[6,8,9,9,9,8,6,6]`, `Z2=[10,12,14,14,14,11,10,10]`, `Z3=12` (`10` @ 800) / no-gear `6 / 8 / 7`** | Punchier than Normal across every RPM row, still cushioned across `−5..+5 Nm` |
| 6 | Tip-in pedal factors (`0x75D30/40/50`) | `1.00×` @ 800 rpm; cliff `1.00/1.00/0.47/0.18×` (`0.78/0.16×` Z3) @ 2016+ rpm | **Smooth `1.00 / 0.86 / 0.70 / 0.47×` (Z1/Z2) and `0.39×` (Z3) across all RPMs** | Removes `14→30%` cliff and `800→2016 rpm` step; softer hard-press hit (−34% jerk) and better low-rev downshift blips (`+293→+416 rpm` @ 1500 rpm) |
| 7 | Tip-out Zone 2 & ramps (`0x7DF4A/5A`, `0x92380/74/68`, Sport `0x92490/84/78`) | `−8..+10 Nm`, `8 / 18 / 21` (Sport `6 / 14 / 16`) | **`−8..+2 Nm`, `6 / 50 / 35` (Sport `6 / 38 / 26`)** | Fast `Z3` (`<=+5 Nm` in `50 ms`, less upshift flare), cushioned `+2→−8 Nm` slack crossing (−33..52% bounce) |
| 8 | Small-gap factor (`0x7603E`) | `255` flat (`1.00`) | **`255, 255, 224, 180, 140, 112, 112, 140, 180, 224, 255, 255`** | Rounds off small light-foot steps & ripples (still 7.5× faster than stock `15/255`) |
| 9 | Anti-stall filter + L2 mirror (`0x7012B` / `0x73A23`) | `14` (τ = 0.72 s) | **`32` (τ = 0.32 s)** | Cuts the delayed standstill floor-sink jump-then-drop |
| 10 | Anti-stall instant catch + L2 mirror (`0x70696` / `0x73A68`) | `6554` (`0.80×` = 624 rpm) | **`6963` (`0.85×` = 663 rpm)** | Earlier unfiltered catch on heavy clutch bite |
| 11 | Fuel-cut delay (`0x7D600`, all gears & neutral) | `0.45 s` | **`0.60 s`** | Keeps quick traffic lifts on smooth combustion without a late >1 s braking step |
| 12 | Alternator load voltage filter (`0x7054C` / `0x7054E`) | Stock `197 / 197` (τ = 3.3 s) | **`6554 / 328` (τ = 0.1 s dn / 2.0 s up)** | GM 2011 Z16XER (`XA58301A`) value: catches fan/defroster/steering load before idle sags |
| 13 | Idle spark reserve & coolant weight (`0x7DB62` / `0x780FA`) | `+25%` (`7.5–12.5 Nm`) + cold `0.80×` workaround (`54→64` jump) | **Stock (`6.0–10.0 Nm`, smooth `2.00→1.00×`)** | Saves ~8–14% warm idle fuel and removes the `60→90 °C` jump (only 7–9 rpm less sudden-load cushion; GM 2011 alternator filter handles loads faster) |
| 14 | A/C hard-launch end speed & max engage RPM (`0x7044E` / `0x7026A`) | Stock `3 km/h` / `5920 rpm` | **`15 km/h` / `3520 rpm`** | Keeps hard `>40%` launches A/C-free cleanly through 1st gear and cuts peak clutch engagement shock ~3× (`48.5× → 17×` idle). Already-running A/C stays ON at all speeds; **known note:** switching A/C ON above `~130 km/h` in 5th (`>3520 rpm`) waits until revs drop below `3520 rpm` (e.g., a brief clutch dip or slowing slightly) |
| 15 | Starter key-off & lockout (`0x7075A` / `0x7033D`) | `2000 ms` / `2.0 s` | **Stock (`10 ms` / `1.0 s`)** | No clutch-in check on stock program; reserved for custom program |

## Simulated results (real C166 firmware via `tools/calsim` & `tools/simtec_emu`)

All judged `calsim` numbers below run the real `O758301C` C166 firmware on the built `SA58300A_custom_v8.dr` (`d4acf9ba`) across 346 recorded tip-ins, 657 lift-offs, and 124 downshift blips from 19 sessions (clutch starts use `calsim`'s fitted model; real-car shake is not simulated and must be measured after driving with `calsim shake`):

| Check | `v1` (on car) | `v7` | **`v8` Normal / Sport** |
|---|---:|---:|---:|
| `parked.spread` (two resting speeds, real firmware, fail >150) | `988 / 896 rpm` | `<100 / 33 rpm` | **`31 / 84 rpm` (PASS)** |
| `parked.shift` (revs lost to 2 Nm load, worst tenth) | — | `252 / 288 rpm` | **`127 / 116 rpm` (2× steadier)** |
| `neutral_hold.py` swing (`LIVELY` engine, 0 km/h, petrol & LPG) | — | `57 rpm` | **`75 rpm` max swing, L2 `0/12`** |
| `start.revs.stop` / `roll` (revs first, then clutch) | `691 / 783 rpm` | `1104 / 1104` | **`1030 / 1034` (Sport `1115 / 1123`)** |
| `start.light.stop` / `roll` (light foot) | `641 / 704 rpm` | `1061 / 1071` | **`974 / 986` (Sport `1040 / 1053`)** |
| `start.together.stop` / `roll` / rolling loss | `704 / 669 / 149` | `— / — / 0` | **`972 / 972 / 0 rpm` (Normal & Sport)** |
| `tipin.fast.pull_ms` (≥1900 rpm) / `never` | `435 ms` / `—` | `690 ms` / `17%` | **`500 ms` / `9%` (Sport `370 ms` / `3%`)** |
| `tipin.cut.pull_ms` (out of fuel cut) / `never` | `445 ms` / `—` | `595 ms` / `13%` | **`540 ms` / `10%` (Sport `390 ms` / `2%`)** |
| `blip.revs` median / weakest 20% (`p20`) | `1273 / 1070` | `791 / 325` | **`1129 / 907` (Sport `1377 / 1107 rpm`)** |
| `liftoff.hang_ms` (until `0 Nm` flywheel torque) | `260 / 260 ms` | `220 / 330 ms` | **`320 / 410 ms`** |
| Slowing down 20→8 km/h at steady 6% pedal (unasked reserve bump) | — | `13.8 Nm` | **`3.9 Nm`** (stock `4.4 Nm`) |
| 1st-gear pull 0→20 km/h @ 20% pedal (min torque after bite) | — | — | **`19.2 Nm`** (vs `9.2 Nm` with 4 s blend) |
| `clutch_cut.py` worst-case (+10 Nm drag, LPG, 1230–1650 rpm) | — | `742 rpm` | **`739–745 rpm`** (`0.02–0.05 s` return) |
| Level-2 monitor max counter (all `build.py` & C166 WOT checks, fault at 12) | `0 / none` | `0 / none` | **`0 / none`** |

`python3 -m tools.simtec_flash simulate --image ecu/simtec75/custom/out/SA58300A_custom_v8.dr`: **PASS** (`calibration == image: True`, `violations: none`).

## `calsim check v8` — items flagged WORSE and why each is accepted

### Against `v1` (currently on the car: 13 Normal, 4 Sport)

| Metric (`calsim check v8 --against v1`) | `v1 → v8` (Normal / Sport) | Reason accepted |
|---|---:|---|
| `tipin.light/brisk/firm/fast/cut.pull_ms` & `.pedal`, `light.never` | Normal `+65..+200 ms`, `+1.2..+7.1%` pedal (`14→17%` light never); Sport only `firm` (`+60 ms`, `+3.2%`), while light/fast/cut are *faster* than `v1` | **Intentional:** `v1` used ultra-fast `Z1=2 / Z2=8 / Z3=12` ramps and `1.00×` pedal factor (quick on paper, abrupt across zero torque). `v8` gives a dedicated `−5..+5 Nm` slack cushion (`120–180 ms` in city traffic) and smoother `m_tipin_pedal_factor` while beating `v1` massively on parked rev hold (`988 → 31 rpm`) and standing/rolling starts (`+300..+340 rpm`, `0 rpm` rolling loss). |
| `blip.pull_ms` & `blip.revs` / `p20` | Normal `120→190 ms`, `1273→1129` (`p20 1070→907`); Sport `120→150 ms`, **`1294→1377` (better)** | **Intentional:** price of `v8`'s smooth `m_tipin_pedal_factor` (`0.47 / 0.39×` at 60%) vs `v1`'s uncushioned `Z1=2/Z2=8/Z3=12`; still delivers `>1100 rpm` median (`>900 rpm` worst-fifth) blips in Normal and outperforms `v1` in Sport. |
| `liftoff.hang_ms` (to `0 Nm`) | `260 → 320 ms` Normal / `260 → 410 ms` Sport | **Intentional:** `v8` unloads positive torque (`>+2 Nm`) immediately (`Z3 = 6`, `<=+5 Nm` in `50 ms`), then cushions `+2 → −8 Nm` (`50` passes Normal, `38` Sport) and uses `0.60 s` fuel-cut delay (vs `v1`'s `0.25 s`) to soften lift-off into engine braking. |

### Against `v7` (7 Normal, 6 Sport)

| Metric (`calsim check v8 --against v7`) | `v7 → v8` (Normal / Sport) | Reason accepted |
|---|---:|---|
| `tipin.light.pull_ms` & `tipin.brisk.pull_ms` | Normal `740→800 ms`, `360→420 ms`; Sport brisk `280→310 ms` | **Intentional:** longer, linear moving pedal (removing `v7`'s stacked low-RPM cliff that doubled steady-foot shake to `10.0 rpm`) plus smooth `m_tipin_pedal_factor`. Meanwhile `v8` beats `v7` on `1900+ rpm` (`690→500 ms`), out-of-FC (`595→540 ms`), fewer never-pulls, and 3× stronger weak blips (`325→907 rpm`). |
| `liftoff.hang_ms` (to `0 Nm`) | `220 → 320 ms` Normal / `330 → 410 ms` Sport | **Intentional:** `m_fc_delay` raised `0.45 → 0.60 s` plus dedicated zero-crossing cushion (`+2 → −8 Nm`, `50` passes). Positive torque (`>+2 Nm`) still drops `<=+5 Nm` in `50 ms` (`Z3 = 6`). |
| `start.revs.stop/roll`, `start.light.stop/roll` | Normal `1104→1030/1034`, `1061→974/986`; Sport `1272→1115/1123`, `1145→1040/1053` | **Intentional & safe:** still 200–340 rpm above idle (`780 rpm`), `+300 rpm` stronger than `v1` on the car, with `0 rpm` rolling-start loss (`start.together.roll` matches standstill). Trade-off for removing `v7`'s twitchy `55%` low-RPM moving cliff. |

*(Unjudged `rolling.spread` in neutral at 20 km/h is `684 / 686 rpm`, vs. `905 rpm` on `v1` and `22 / 42 rpm` on `v7` — intentional because `v8` keeps the Moving map nearly flat with RPM to eliminate `v7`'s torque fade and low-speed shake.)*

## Flash and first drive

```bash
git pull
python3 -m tools.simtec_flash flash -p /dev/ttyUSB0 --image ecu/simtec75/custom/out/SA58300A_custom_v8.dr --sha d4acf9ba
```

Ignition on for 30 s without touching the pedal, start, idle for a minute. To roll back to `v1` (what's on the car now), flash `out/SA58300A_custom_v1.dr` (`--sha 5cea2697`).

Record with `--profile v8` ([check drive](../../../docs/CHECK_DRIVE.md)), warm:
1. **Parked:** hold steady light pedal at ~1200, ~1400, ~1600 rpm (petrol & LPG). Check whether the "jump up then drop back down" is gone and whether revs hold more predictably.
2. **Standstill & rolling 1st starts:** 5 stops + 5 rolling starts at 3–7 km/h. Note pedal travel needed and whether the transition past 10 km/h feels completely invisible.
3. **Low-speed traffic (1st & 2nd, 10–30 km/h):** gentle on/off gas, steady light foot accelerating from 10→25 km/h (check that the `v7` power fade and 3.2 Hz shake are gone), and slowing from 20→8 km/h on a light foot (no reserve bump).
4. **Lift-offs & coasting:** brief (<0.5 s) lifts in traffic vs longer coasts from ~2000–2500 rpm (check `0.60 s` fuel-cut delay feel).
5. **Downshift blips & Sport mode:** quick 3rd→2nd blips, and a short run in Sport.
