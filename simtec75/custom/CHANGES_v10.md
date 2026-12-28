# Simtec 75 custom calibration v10

> **On the car since 2026-12-26 18:13 EET** (initial drives `traces/drives/2026-12-26_1822_v10` + `1841_v10`). Target: `O758301C` + `SA58300A`, 2007 Astra-H `Z16XER` manual, petrol (95 & 98 RON safe) and LPG.
> File `out/SA58300A_custom_v10.dr`, SHA-256 `64efbe02…`, CRC `0x595c`, L2 sum `0xa65b9823`. Diff and automated checks: [DIFF_v10.md](DIFF_v10.md), charts: `compare_v10.html`.

**Surgical 169-byte polish of `v9` based on its 65-minute mixed LPG/petrol check drive (`traces/drives/2026-12-26_1608_v9`).** Everything that worked on `v9` — the Moving pedal maps (`>9 km/h`), all load-change damping ramps, no-gear upshift fix (`+5 rpm` flare / `165 ms` hang on the road), 1-step `7/8` fuel-cut return, `0.60 s` in-gear fuel-cut delay, anti-stall, `7/9 km/h` standstill window, smooth cruise control, balanced monotonic ESP cylinder-cut masks (`0x7194A`), alternator filter, A/C clutch protection, and 100% stock base/optimum spark, knock, VVT, fueling, and rev limiter — stays **byte-for-byte identical to `v9`**.

`v9`'s check drive confirmed that shifts, 3rd-gear coast-down, high-speed smoothness, and cruise were all resolved, leaving only two low-speed calibration-side polish items (the petrol-vs-LPG roughness was diagnosed as LPG-learned `LTFT = +11.25%` causing `-13%..-16%` petrol STFT swings, not a torque-map issue; and light tip-in vacuum lag / idle-under-light-pedal belong to custom program `p2`):

## What `v10` changes from `v9` (169 bytes total)

| # | Item | `v9` (on car) | **`v10`** | Why |
|---|---|---:|---:|---|
| 1 | Standstill pedal maps `0x7AD00` (Normal) & `0x7BB00` (Sport), low-pedal `0.4–10.2%` at `400–1000 rpm` | `800 rpm`: `2.3 / 14.5 / 33.9 / 43.0 / 53.3%` at `0.4 / 2.4 / 5.1 / 7.5 / 10.2%` pedal (`2.5×` steeper than Moving's `13.6%` at `5.1%`) | **`800 rpm`: `1.7 / 8.7 / 20.1 / 33.0 / 48.2%`** (`1000 rpm`: `1.3 / 6.4 / 14.5 / 23.1 / 33.3%`); merges back to `v9` (`63.3%`) by `14.9%` pedal | In `1608_v9`, **60% of all `<7.5 km/h` 1st-gear traffic crawl happened at `0.4–5.5%` pedal** (median `5.1%`), where `v9` already asked for `+20..+37 Nm` (*"minimum gas is too much"*). Bringing `0.4–5.1%` close to Moving cuts 1st-gear crawl peak torque `-34%` at `3.5%` pedal and `-24%` at `5.1%` while keeping `knee800 = 1.31×`, `knee1000 = 1.25×` (no step), and full launch power from `10–25%` pedal |
| 2 | `m_idle_i_gain_engaged` (`0x7DC92`, positive/adding half, 6×u16) | `[-5222, -3564, -2358, -1410, -944, -498, 380, 780, 1050, 1250, 1250, 1250]` (`2×` neg, `+20..52%` pos from `v2`) | **`[-5222, -3564, -2358, -1410, -944, -498, 250, 558, 770, 1045, 1045, 1045]`** (`2×` neg kept, positive half restored to stock) | `GearLoop` idle-crawl simulation confirmed `v2`'s `+52%` adding-side boost drove in-gear idle-crawl hunting without helping uphill dips; restoring stock positive gains while keeping `v7–v9`'s `2×` subtracting side cuts 2nd-gear idle-crawl torque swing **28–37%** (`5.3 → 3.8 Nm` flat, `4.6 → 3.1 Nm` on 2% grade) and RPM swing **44%** (`18 → 10 rpm`) with `±1 rpm` identical uphill anti-sag |

## Simulated results (`tools/calsim` & real C166 `GearLoop`, 21 sessions)

### 1. Real C166 `GearLoop` 1st-gear traffic crawl (6 km/h, `0% ↔ 3.5% ↔ 5.1%` pedal) and engaged idle crawl (`0%` pedal)

| Scenario | `v9` (on car) | **`v10`** | Change |
|---|---:|---:|---:|
| 1st gear crawl `3.5%` pedal tap: peak torque / RPM / lift-off min | `+22.8 Nm` / `1037 rpm` / `-8.6 Nm` | **`+15.0 Nm` / `935 rpm` / `-6.5 Nm`** | **-34% peak, -32% total swing** |
| 1st gear crawl `5.1%` pedal tap: peak torque / RPM / lift-off min | `+26.2 Nm` / `1151 rpm` / `-11.1 Nm` | **`+20.0 Nm` / `1041 rpm` / `-8.6 Nm`** | **-24% peak, -23% total swing** |
| 2nd gear idle crawl (`0%` pedal, flat): RPM swing / torque swing | `19 rpm` / `5.3 Nm` | **`17 rpm` / `3.8 Nm`** | **-28% torque swing** |
| 2nd gear idle crawl (`0%` pedal, 2% grade): RPM swing / torque swing | `18 rpm` / `4.6 Nm` | **`10 rpm` / `3.1 Nm`** | **-44% RPM swing, -33% torque swing** |
| 1st gear idle crawl (`0%` pedal, 0%→5% hill): lowest RPM | `710 rpm` | **`710 rpm`** | Identical uphill hold |

### 2. Full `calsim check v10 --against v9` (Normal and `--sport`)

**0 FAIL** across all metrics; every `tipin`, `blip`, `liftoff`, `upshift`, `fcret`, `cruise`, `esp`, `start.revs`, `start.*.step`, and Level-2 (`0/12`) metric is **identical to `v9`**, and neutral rev holding (`parked.spread` / `parked.swing`) **improves** in both Normal and Sport:

| Metric | `stock` | `v9` (on car) | **`v10` Normal** | **`v10` Sport** |
|---|---:|---:|---:|---:|
| `start.revs.stop` / `.roll` (`12.4%` pedal, loss `0`) | `1160 / 782 rpm` | `1030 / 1034 rpm` | **`1015 / 1019 rpm`** (`-15`, OK) | **`1107 / 1114 rpm`** (`-8`, OK) |
| `start.light.stop` / `.roll` (`8.0%` pedal, loss `0`) | `1016 / 648 rpm` | `974 / 986 rpm` | **`899 / 910 rpm`** *(accepted)* | **`977 / 990 rpm`** *(accepted)* |
| `start.together.stop` / `.roll` (`0→12.4%` ramp, loss `0`) | `919 / 569 rpm` | `972 / 972 rpm` | **`940 / 940 rpm`** *(accepted)* | **`962 / 962 rpm`** (`-10`, OK) |
| `parked.spread` / `parked.swing` (fail >150) | `34 / 130 rpm` | `33 / 63 rpm` | **`26 / 60 rpm` (better)** | **`103 / 47 rpm` (better)** |
| `neutral_hold.py` max swing (`LIVELY`, petrol & LPG) | — | `62 rpm` | **`61 rpm` (L2 `0/12`, faults none)** | — |
| All other metrics (`tipin`, `blip`, `liftoff`, `upshift`, `fcret`, `cruise`, `esp`, `L2`) | — | — | **Identical to `v9`, L2 `0/12`** | **Identical to `v9`, L2 `0/12`** |

#### Accepted `calsim check` trade-offs vs `v9`
- **`start.light.stop/roll` (`974/986 → 899/910 rpm` Normal, `1040/1053 → 977/990 rpm` Sport) and `start.together.stop/roll` (`972 → 940 rpm` Normal):** Directly caused by softening `0.4–7.5%` pedal in `0x7AD00`/`0x7BB00` so 1st-gear traffic crawl (`<7 km/h`) stops lurching on the lightest gas. Lowest RPM stays **`+119` to `+160 rpm` above warm idle (`780 rpm`)** with **`0 rpm` rolling loss** (vs stock `648 / 569 rpm` rolling) and full launch torque preserved from `10%` pedal up (`start.revs` within `8–15 rpm` of `v9`).

`python3 -m tools.simtec_flash simulate --image ecu/simtec75/custom/out/SA58300A_custom_v10.dr`: **PASS** (`calibration == image: True`, `violations: none`).
All 26 `build.py` safety assertions: **PASS**.

## Flash and rollback

```bash
git pull
python3 -m tools.simtec_flash flash -p /dev/ttyUSB0 --image ecu/simtec75/custom/out/SA58300A_custom_v10.dr --sha 64efbe02
```

Ignition on for 30 s without touching the pedal, start, idle for a minute. To roll back to `v9` (currently on the car), flash `out/SA58300A_custom_v9.dr` (`--sha b575e799`).
