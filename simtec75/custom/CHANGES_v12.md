# Simtec 75 custom calibration v12

> **Built and simulated 2026-12-30; ready to flash.** Target: `O758301C` + `SA58300A`, 2007 Astra-H `Z16XER` manual, petrol (95 & 98 RON) and LPG.
> - **96 °C thermostat build:** `out/SA58300A_custom_v12.dr`, SHA-256 `084f1b02…`, CRC `0x42fc`, L2 sum `0xa65b9823` ([DIFF_v12.md](DIFF_v12.md), `compare_v12.html`).
> - **Generic stock 105 °C thermostat build (any Z16XER):** `out/SA58300A_custom_v12_stock_tstat.dr`, SHA-256 `4d1f2e1b…`, CRC `0xb039`, L2 sum `0xa65b9823` ([DIFF_v12_stock_tstat.md](DIFF_v12_stock_tstat.md), `compare_v12_stock_tstat.html`) — preserves stock 105 °C fan curves while keeping conservative overheat protection (`111.75 °C` thermostat force-open, `115.1 °C` A/C cutout, `119.25 °C` OLS overheat warning), 7,500 km / 180-day OLS, and all `v12` driveability, knock, and VVT improvements.

**Ford SIM29 (`1.6 Ti-VCT`) cross-ECU calibration polish on top of `v11`** — built after `v11`'s first 95 RON check drive (`2026-12-30_1733_v11`, `+12 °C` warmer IAT than `v10`) delivered **`0 / 1,947` dynamic knock samples (`0.0%` of high load)** and **`0 / 240` learned `knock_adapt` cells** across full-throttle 5th-gear and uphill 3rd-gear pulls, while logging a real-world rolling coast sag (`705 rpm`, `-75 rpm` below `780` for `1.96 s` at `26 km/h`) and confirming warm exhaust cam retard jumping to `35–37°` at `1,000–1,250 rpm` (`32.6°` right before a `1,020 rpm` 3rd-gear pull).

Every `v11` pedal, damping, shift, fuel-cut, cruise, ESP, A/C, cooling, OLS, base-spark, knock-persistence, and hot-IAT setting stays **byte-for-byte identical to `v11`** (`+56` bytes modified vs `v11`). All 5 optimum spark maps (`m_ign_opt_*`, Level-2 reference), knock detection thresholds, `-12.0°` max knock retard, warm transient spark retard (`0x76DAC`), warm exhaust VVT at `≥1504 rpm` (cruise economy & KTEO `2750 rpm`), warm idle VVT (`0x755C5`), cold VVT (`0x75285`/`0x75345`), intake VVT (`0x756CD`), VVT slew (`0x74B70`/`0x74BD0`), fueling, and rev limiter stay **100% stock**.

## What `v12` changes from `v11`

| # | Item | `v11` | **`v12`** | Why |
|---|---|---:|---:|---|
| 1 | Rolling idle speed axis `ax_idle_vss_floor_kmh` (`0x74485`, 6 u8; length byte `0x74484 = 6` untouched, 0 other PROG refs) & target `m_idle_speed_floor` (`0x7D038`, 6 u16, desc `0x91F6A`) | `[0,0,0,0,0,0]` km/h → `[255,…]` rpm (inactive) | **`[0, 7, 10, 15, 30, 100]` km/h → `[780, 780, 820, 840, 840, 840]` rpm** | Ford SIM29-style gentle rolling idle floor. Stays strictly `780 rpm` up to `7 km/h` so parked idle and 1st-gear traffic crawl are 100% untouched; lifts rolling clutch-in catch by `+55.7 rpm` (`867 → 922.7 rpm`) and glides smoothly back to `780 rpm` in `0.55 s` at stops (`c_idle_target_rate = 100 rpm/s`) |
| 2 | Low-RPM warm exhaust VVT `m_cam_ex_pl_warm` (`0x7560D`, rows `0–3` = `512–1248 rpm` only; park = `171`, `0.375°/count`) | Stock `SA58300A` (`38–39°` retard @ `800–1248 rpm`) | **Capped strictly toward park in rows `0–3` (`34/192` cells): `512/800 rpm ≤ 10.1°` (`≥144`), `992 rpm ≤ 15.0°` (`≥131`), `1248 rpm ≤ 27.0°` (`≥99`); rows `4–15` (`1504–6600 rpm`) 100% stock** | Slashes low-RPM tip-in exhaust cam swing (`800 rpm: 27.4° → 0.0°`, `992 rpm: 39.0° → 15.0°`, `1248 rpm: 39.0° → 27.0°`) while matching Opel's own idle/cold maps (`10.1°`) and Ford `7M51BBC` (`15.4° @ 1000 rpm`). Simtec's 4-corner spark model (`0ba6f6`) automatically retards base spark `-0.75°..-10.12°` across every loaded cell (`load 20–57`) as internal EGR drops |
| 3 | Full-load 1D VVT pedal threshold `m_cam_fl_pedal_thr` (`0x7513F`, 16 u8, desc `0x91D02`) | Flat `243` (`95.3%` pedal) | **Flat `230` (`90.2%` pedal, matching Ford `7M51BBC`)** | Aligns the 1D full-load VVT switch with the pedal map's WOT region (`~96–100%` demand by `90%` pedal) so firm near-WOT presses engage full-load cam timing cleanly without needing to bury the carpet past `95.3%` |

## Verification (`calsim`, `vvt`, `rollidle`, `simtec_flash simulate`)

- **`python3 -m tools.calsim check v12 --against v11` (Normal):** **0 regressions (`nothing gets worse`)**, with two real improvements:
  - Light press (`<15%` pedal) until engine pulls: **`835 → 715 ms` (`-120 ms`)**
  - Light press (`<15%` pedal) never pulls: **`19% → 15%`**
- **`python3 -m tools.calsim check v12 --against v11 --sport` (Sport):** **0 regressions (`nothing gets worse`)**, with two real improvements:
  - Light press (`<15%` pedal) until engine pulls: **`590 → 530 ms` (`-60 ms`)**
  - Out of fuel cut until engine pulls: **`420 → 390 ms` (`-30 ms`)**
- **`python3 -m tools.calsim rollidle stock v11 v12`:**
  - Rolling target `780 → 840 rpm`, rolling clutch-in catch **`867.0 → 922.7 rpm` (`+55.7 rpm`)**, stop target **`780 rpm`**, stop glide **`550 ms`**, `6 km/h` traffic-crawl target **`780 rpm`**, **`L2 max = 0/12`**.
- **`python3 -m tools.calsim vvt v12 --against v11 --allow-advance`:**
  - Warm idle (`780 rpm`): `in = 21.0°`, `ex = 10.1°`, `spark = +29.6°` (**`idle=OK`**, 100% unchanged).
  - KTEO fast idle (`2750 rpm`): `in = 1.1°`, `ex = 36.8°`, `spark = +46.1°` (**`KTEO=OK`**, 100% unchanged).
  - Tip-in exhaust cam swing (`load 31 → 84`): `800 rpm: 27.4° → 0.0°`, `992 rpm: 39.0° → 15.0°`, `1248 rpm: 39.0° → 27.0°`, `1504+ rpm: 39.0°` (stock).
  - 4-corner base spark (`0ba6f6`) auto-retards **`-0.75°..-10.12°`** across all 17 loaded cells (`load 20–57`), with one benign 1-LSB interpolation tick (`+0.38°`, `36.0° → 36.4°`) at no-load vacuum `992 rpm / load 15` (where knock cannot occur). VE slope (`0c5e78`) shifts smoothly `-1.6%..+6.0%`.
- **`python3 -m tools.simtec_flash simulate`** (`v12` & `v12_stock_tstat`): **PASS** (`calibration == image: True`, `violations: none`).
- **All `build.py` safety assertions** (including zero overlap with L3 Q/A ranges, `0x7560D` rows `4–15` 100% stock & rows `0–3` moving strictly toward park, idle/cold/intake/slew VVT 100% stock, `0x74484 == 6`, rolling floor `≤780` through `7 km/h` and `<1216` L2 cap): **PASS**.

## Flash and rollback

```bash
git pull
# 96 C mechanical thermostat build:
python3 -m tools.simtec_flash flash -p /dev/ttyUSB0 --image ecu/simtec75/custom/out/SA58300A_custom_v12.dr --sha 084f1b02
# Generic stock 105 C thermostat Z16XER build:
python3 -m tools.simtec_flash flash -p /dev/ttyUSB0 --image ecu/simtec75/custom/out/SA58300A_custom_v12_stock_tstat.dr --sha 4d1f2e1b
```

Ignition on 30 s without touching the pedal, then start and idle for a minute. Rollback to `v11`: `--image ecu/simtec75/custom/out/SA58300A_custom_v11.dr --sha 0578979e`.
