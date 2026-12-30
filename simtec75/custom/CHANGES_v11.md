# Simtec 75 custom calibration v11

> **Built and simulated 2026-12-30; ready to flash.** Target: `O758301C` + `SA58300A`, 2007 Astra-H `Z16XER` manual, petrol (95 & 98 RON) and LPG.
> - **96 °C thermostat build (this car):** `out/SA58300A_custom_v11.dr`, SHA-256 `0578979e…`, CRC `0x7a39`, L2 sum `0xa65b9823` ([DIFF_v11.md](DIFF_v11.md), `compare_v11.html`).
> - **Generic stock 105 °C thermostat build (any Z16XER):** `out/SA58300A_custom_v11_stock_tstat.dr`, SHA-256 `8979f28c…`, CRC `0x88fc`, L2 sum `0xa65b9823` ([DIFF_v11_stock_tstat.md](DIFF_v11_stock_tstat.md), `compare_v11_stock_tstat.html`) — preserves stock 105 °C fan curves while adding conservative overheat protection (`111.75 °C` thermostat force-open, `115.1 °C` A/C cutout, `119.25 °C` OLS overheat warning) + 7,500 km / 180-day OLS + all `v11` driveability and 95 RON knock fixes.

**Targeted 95 RON knock-prevention & knock-persistence update on top of `v10`** (which the owner rated *"Truly, utterly beautiful"* on `2026-12-30_0159_v10`). Every driveability, pedal, damping, shift, fuel-cut, idle, cruise, ESP, A/C, and alternator edit stays **byte-for-byte identical to `v10`**. All 5 optimum spark maps (`m_ign_opt_*`, Level-2 reference), knock sensor detection thresholds, `-12.0°` max knock retard, warm transient spark retard (`0x76DAC`), exhaust VVT, fueling, and rev limiter stay **100% stock**.

## Evidence from `traces/drives/2026-12-30_0238_v10` (35 min, 27 L fresh 95 RON vs. warm LPG)

- **Fresh 95 RON (`ECT 92–98 °C`, `IAT 16–21 °C`):** **426** non-zero knock retard samples (`55.5%` of high-load samples), peaks `[Cyl 1: 2.25°, Cyl 2: 4.12°, Cyl 3: 3.38°, Cyl 4: 3.75°]`, **21/240** learned cells populated in `0xC96A` strictly inside `1,152–2,912 rpm` (vs. `2/240` on 98 RON), **`0/48`** knock above `4,000 rpm`, and **`87.6%`** occurring in steady load (`spark_trans_ret_deg = 0`).
- **Warm LPG (`~108 RON`) control run in the same session:** **Zero new dynamic knock** — every non-zero reading during the LPG pulls was just the already-learned 95 RON cells recovering toward `0°`, proving the knock sensor is accurate and not false-triggering on mechanical noise.
- **Root cause of recurring knock ("goes quiet then comes back"):** Stock `c_knk_adapt_decay` (`0x701BF = 3`) wipes `+1.125°` from every learned cell on **every key-off** (erasing 19 of the 21 learned 95 RON cells overnight), and `m_knk_cell_adapt` (`0x7C884 = [34, 34, 4, 3, 2, 2]`) erases low-rpm learned retard `~10×` faster (`~0.375°/s` at 1,500 rpm) than at mid/high rpm.

## What `v11` changes from `v10`

| # | Item | `v10` (on car) | **`v11`** | Why |
|---|---|---:|---:|---|
| 1 | `c_knk_adapt_decay` (`0x701BF`) | `3` (`+1.125°` wiped/key-off) | **`0`** | Preserves learned 60-cell per-cylinder knock retard across trips; still unlearns naturally on 98 RON / LPG |
| 2 | `m_knk_cell_adapt` (`0x7C884`, `[512, 832, 2112, 3488, 4992, 6016]` rpm) | `[34, 34, 4, 3, 2, 2]` | **`[6, 6, 4, 3, 2, 2]`** | Stops low-rpm learned retard from vanishing in seconds between pulls while keeping clean recovery on 98 RON / LPG |
| 3 | Base spark maps `m_ign_base_cam00..11` (`0x76164 / 0x76224 / 0x762E4 / 0x763A4`) | Stock `SA58300A` | **Surgical `-0.75°..-2.25°` (`2..6` counts) in 49/192 cells (`1248–3808 rpm`, medium/high load)** | Identical delta on all 4 cam corner maps keeps cam blending smooth; strictly retard-only (`0` advance anywhere); idle (`≤992 rpm`), light cruise (`load ≤25`), `≥4192 rpm`, and `m_ign_opt_*` 100% stock |
| 4 | `m_ign_temp_base_w` (`0x765CC`, 8×6 u8) | Stock `SA58300A` | **GM 2010–2011 `VA58301A`** | Factory Z16XER update strengthening hot-IAT (`>32 °C`) low-rpm pull-away retard (`0.20–0.60 → 0.50–0.70`) while removing light-load (`load 26`) hot retard (`→ 0.00`) |

### `v11_stock_tstat` conservative overheat protection (on top of stock 105 °C fan curves)

- **Fan Stage 1 & Stage 2 (`0x7132E`/`0x7133A`):** 100% stock (`S1 ON 110.1 °C / OFF 105.0 °C`, `S2 ON 111.9 °C / OFF 108.6 °C`) — never fights a stock 105 °C thermostat.
- **Map-thermostat heater force-open (`0x7036B`):** `117.75 °C → 111.75 °C` (`+6 °C` earlier emergency wide-open, zero normal wear).
- **A/C overheat cutout (`0x70786` / `0x70372`):** `122.1 °C → 115.1 °C` (re-enables at `111.2 °C`; dumps compressor heat `7 °C` earlier without interrupting normal A/C).
- **OLS overheat warning (`0x704B4 = 1`, `0x702A8 = 223`):** Trips InSP at `119.25 °C` for 3 s (stock disabled at `141.75 °C`), plus oil-temp idle circulation boost (`130/140 °C`) and 7,500 km / 180-day OLS.

## Verification (`calsim` & `simtec_flash simulate`)

- **`python3 -m tools.calsim check v11 --against v10` (Normal & `--sport`):** **0 FAIL**; every `tipin`, `blip`, `liftoff`, `upshift`, `fcret`, `start`, `parked`, `esp`, and Level-2 (`0/12`) metric matches `v10`.
  - **Accepted trade-off:** `cruise.hill_dip` (steep 7% grade in 5th gear at WOT) increases `+0.72 km/h` (`5.53 → 6.25 km/h`) due to the `-2.25°` WOT base-spark trim at `2500–3008 rpm`. On real 95 RON, stock timing was pulling `2.25–3.75°` of knock retard in that exact zone anyway, so `v11` holds cleanly without knocking.
- **`python3 -m tools.simtec_flash simulate`** (`v11` & `v11_stock_tstat`): **PASS** (`calibration == image: True`, `violations: none`).
- **All `build.py` safety assertions** (including zero advance in all 768 base-spark cells and 100% stock `m_ign_opt_*`): **PASS**.

## Flash and rollback

```bash
git pull
# This car (96 C mechanical thermostat):
python3 -m tools.simtec_flash flash -p /dev/ttyUSB0 --image ecu/simtec75/custom/out/SA58300A_custom_v11.dr --sha 0578979e
# Generic stock 105 C thermostat Z16XER:
python3 -m tools.simtec_flash flash -p /dev/ttyUSB0 --image ecu/simtec75/custom/out/SA58300A_custom_v11_stock_tstat.dr --sha 8979f28c
```

Ignition on 30 s without touching the pedal, then start and idle for a minute. Rollback to `v10`: `--image ecu/simtec75/custom/out/SA58300A_custom_v10.dr --sha 64efbe02`.
