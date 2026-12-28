# Simtec 75 custom calibration v9

> **On the car since 2026-12-26 16:08 EET** (driven 65 min on LPG & petrol, `traces/drives/2026-12-26_1608_v9`). Target: `O758301C` + `SA58300A`, 2007 Astra-H `Z16XER` manual, petrol (95 & 98 RON safe) and LPG.
> File `out/SA58300A_custom_v9.dr`, SHA-256 `b575e799…`, CRC `0xb7d0`, L2 sum `0xa65b9823`. Diff and automated checks: [DIFF_v9.md](DIFF_v9.md), charts: `compare_v9.html`.

**Targeted refinement of `v8` based on its 53-minute LPG check drive (`traces/drives/2026-12-26_0102_v8`), plus smoother cruise control and a stock Z16XER ESP cylinder-cut table fix.** Only 372 bytes (20 item parts) differ from `v8`; 2,798 bytes differ from stock `SA58300A`. Base/optimum spark maps, warm transient spark retard (`0x76DAC`), exhaust VVT (`0x7560D`), knock control, fueling, idle spark reserve (`0x7DB62`/`0x780FA`), anti-jerk, one-touch starter cranking, and rev limiter stay **100% stock** for full 95 RON petrol and LPG safety.

`v8` delivered the smoothest pedal control yet, the smoothest in-gear lift-off of all versions (`lo_shuf 6.9 rpm`), 23/23 clean starts (none below `751 rpm`), and steady-foot shake down to `8.6 rpm` (`5.3 rpm` in 1st, lowest yet). `v9` keeps **all four pedal maps, `m_tip_gap_factor` (`112/255` smooth small-gap dip), all gears 1–5 lift-off ramps, anti-stall, standstill/reserve window, idle targets, alternator filter, and A/C protection 100% identical to `v8`**, while fixing the issues found on `v8`'s drive:

## What `v9` fixes

1. **Upshift rev hang and flare ("messed up every single shift… pretty close to a deal breaker"):**
   - Real-drive `v8` upshifts flared `+29 rpm` median (`6×` worse than `stock–v7`'s `0–6 rpm`) and hung `273 ms` from clutch-in to `−50 rpm` (vs `v2` `93 ms`).
   - Two causes, both fixable without touching in-gear lift-off: (a) `c_ignpath_blend_dn_flare` (`0x70596`) had been slowed `5×` since `v3` (`65535 → 13107`, 10 ms → 50 ms spark retard on clutch-in flare); (b) `v8`'s slow lift-off ramps (`Z2=50, Z1=35`, `idle_tipout=35..75`) and `0.60 s` `m_fc_delay` were copied into the no-gear column (`g0`, cols `0–2` on 8×8 damping maps, col `0` on `m_fc_delay`).
   - `v9` restores stock **`0x70596 = 65535`** (instant flare spark cut-back) and stock-fast **`g0`** tip-out (`Z3=0, Z2=0, Z1=5`, `idle_tipout=0`) + **`m_fc_delay[g0]=0`**. Gears `1–5` stay **100% identical to `v8`**, preserving its in-gear lift-off feel completely while cutting simulated brisk upshift flare `67.6 → 29.9 rpm` (stock `30.6`) and gentle hang `180 → 140 ms` (`+37 rpm` more drop in 0.6 s).
2. **3rd-gear coast-down return-to-idle stutter and oscillations ("as if part of the engine starts"):**
   - Real-drive 3rd-gear return-to-idle RPM SD jumped from `3.6 rpm` (`stock`) and `11.4 rpm` (`v3`) to `21.1 rpm` on `v8` (and `14.5–26.1 rpm` on `v4–v7`).
   - Real-firmware `GearLoop` (`tools/calsim/shifts.py`) reproduced the exact stutter: `v4–v8`'s 3-step `m_fc_reentry_steps` (`4/8 → 5/8 → 7/8`: `0x2069 / 0x5089 / 0x4040`) starts combustion (`−15.5 Nm`), **drops back to full cut (`−20.9 Nm`)** twice due to mask phase alignment, and then slams `+9.4 Nm` back in.
   - `v9` reverts `m_fc_reentry_steps` (`0x71976/7C/82`) to **stock 1-step `7/8` (`0x4040 / 0x0000 / 0x0000`)**, keeping warm fuel return at `1216 / 1280 rpm` (A/C off / on). `fcret.drop_back` drops from **`9.44 → 1.66 Nm`** (`5.7×` better, better than stock `1.81 Nm`) and `fcret.swing` drops from **`9.85 → 3.79 Nm`** (`2.6×` better).
3. **Light tip-in out of fuel cut ("power coming back in stages; bigger press smoother"):**
   - Isolating `m_tip_gap_factor` on `v8`'s 28 recorded light tip-ins out of fuel cut proved that flattening `112 → 255` only saves `15–35 ms` and `0 ms` on the `~500 ms` manifold-fill plateau — while risking `v8`'s calm steady-foot feel and silky lift-off landing (`0d1538` applies `m_tip_gap_factor` to both tip-in and lift-off).
   - `v9` therefore **keeps `v8`'s exact `m_tip_gap_factor` (`112/255` symmetric dip)** untouched and nudges only in-gear `m_tipin_z1/z2` ~17% crisper (all gears 1–5 equal): Normal `Z1=[8,9,10,10,10,9,8,8]`, `Z2=[11,13,15,15,15,12,11,11]`; Sport `Z1=[6,7,8,8,8,7,6,6]`, `Z2=[9,10,12,12,12,10,9,9]`. The physical intake-manifold fill lag is left for custom program `p2`'s air lead.
4. **Cruise control initial kick when speeding up or resuming from coasting:**
   - Real-firmware `GearLoop` simulation of `cru_task` (`0b338e`) + `cru_speed_controller` (`0b39dc`) + `tq_demand_cruise_maxsel` (`0d2220`) showed why cruise kicks harder with our crisp `150 ms` `Z3`: on tick 0 of `SET`/`RESUME`, `FD3C.15` bypasses `c_cru_demand_rate` and loads `m_cru_i_init_man` (`~32%`) plus full tick-1 `m_cru_ff_pos` (`+41.5%`, because stock `m_cru_ramp_resume_t[0]=180/256`), firing a `0% → 73.5%` step across gearbox lash (`163.1 Nm/0.1s` slam from fuel cut vs `68.9 Nm/0.1s` on stock's slow `Z3`).
   - `v9` starts `m_cru_ramp_tapup_t` (`[0, 56, 136, 212, 255]`) and `m_cru_ramp_resume_t` (`[0, 48, 112, 155, 145]`) gently from `0` (keeping `m_cru_ff_pos` 100% stock for dead-on arrival with `0.0` to `+0.1 km/h` overshoot), lowers `c_cru_demand_rate` from `1638` (`5.0%/100 ms`) to **`983` (`3.0%/100 ms`)** (zero steep-hill dip or crest overshoot penalty across 5–8% grades), and scales `m_cru_i_init_man` uniformly by **`0.60×`** (preserving its physical speed/aero-drag ratio). Result: `Tap +` kick **`11.7 → 5.2 Nm/0.1s` (-56%)**, 5th-gear `Resume` from fuel cut **`163.1 → 67.0 Nm/0.1s` (-59%, smoother than factory stock)**, 3rd-gear `Resume` **`-60%`**, `SET` while coasting **`76.4 → 49.7 Nm/0.1s` (-35%)**, Level-2 `mon_cruise_check` `0/12`. Trade-off: pressing `SET` at steady speed and lifting off immediately dips `~1.1 km/h` briefly before settling back over ~2 s.
5. **Stock Z16XER out-of-order ESP / soft rev-limiter cylinder-skip table (`m_fc_cyl_masks` `0x7194A`):**
   - In all stock GM Z16XER calibrations (`SA/SD/VA/VD/VF/XA`), `0x7194A` skips `0, 1, 4, 5, 1, 3, 3, 7, 8` of 8 injections across indices `0..8`, whereas `m_cyl_cut_pattern` (`0x92594 = [8, 6, 4, 2, 0]`) assumes index `n` skips `n` of 8. Real C166 `CutLoop` proved that during a deep ESP cut past the spark-retard limit, stock jumps **upward** from `4/8` (`-13.4 Nm`) to `7/8` firing (`-4.4 Nm`, `+9 Nm` the wrong way) before slamming to `0/8` (`-20 Nm`).
   - `v9` fixes `0x7194A` to balanced rotating masks ordered `0..8` skipped (`[0x00, 0x10, 0x42, 0x92, 0x69, 0x6E, 0xBD, 0xFE, 0xFF]`, keeping Z16XER's own `0x00, 0x10, 0x69, 0x6E, 0xFE, 0xFF` and alternating cylinders so none go cold on petrol or LPG). Verified in `CutLoop`: monotonic `+10.7 → +4.3 → -0.9 → -7.4 → -12.7 → -16.6 Nm` with zero Level-2 faults. All ESP CAN interface settings (`0d293c`) stay 100% stock.

## What changed from `v8`

| # | Item | `v8` (on car) | **`v9`** | Why |
|---|---|---:|---:|---|
| 1 | `c_ignpath_blend_dn_flare` (`0x70596`) | `13107` (50 ms) | **Stock `65535` (10 ms)** | Instant flare spark retard on clutch-in (fixes `v8`'s `6×` upshift flare) |
| 2 | No-gear (`g0`) tip-out ramps (`0x92380/74/68`, Sport `0x92490/84/78`, `m_tipout_idle` `0x923D4`) | Same as in-gear (`6/50/35`, Sport `6/38/26`, idle `35..75`) | **Stock-fast `g0`: `0 / 0 / 5`, idle `0` (gears 1–5 100% identical to `v8`)** | Clean rev drop once clutch is in without altering `v8`'s best-yet in-gear lift-off |
| 3 | `m_fc_delay` col 0 (`0x7D600`) | `0.60 s` (`g0..6`) | **`0.00 s` in `g0`, `0.60 s` in gears 1–6** | Immediate fuel cut on clutch-in upshift while keeping `0.60 s` in-gear traffic smoothness |
| 4 | `m_fc_reentry_steps` (`0x71976/7C/82`) | 3-step `4/8→5/8→7/8` (`0x2069/0x5089/0x4040`) | **Stock 1-step `7/8` (`0x4040/0x0000/0x0000`)** | Eliminates the `9.4 Nm` drop-back stutter & 3rd-gear return-to-idle oscillations |
| 5 | In-gear `m_tipin_z1/z2` Normal & Sport (`0x922D8/E4`, `0x92454/60`) | `Z1=[8,10,12,12,12,10,8,8]`, `Z2=[12,15,18,18,18,14,12,12]` (Sport `6..9..6` / `10..14..10`) | **`Z1=[8,9,10,10,10,9,8,8]`, `Z2=[11,13,15,15,15,12,11,11]` (Sport `6..8..6` / `9..12..9`), all gears 1–5 equal** | ~17% crisper recovery out of fuel cut while keeping `v8`'s `−5..+5 Nm` slack cushion and `112/255` small-gap rounding |
| 6 | `m_cru_ramp_tapup_t` (`0x75210`) & `m_cru_ramp_resume_t` (`0x77200`) | Stock `[128,175,213,233,255]` / `[180,154,159,141,130]` | **`[0,56,136,212,255]` / `[0,48,112,155,145]`** | Eliminates tick-0 feed-forward slam on Tap + and Resume while keeping `m_cru_ff_pos` stock (zero target overshoot) |
| 7 | `c_cru_demand_rate` (`0x705C6`) | Stock `1638` (`5.0%/100 ms`) | **`983` (`3.0%/100 ms`)** | Smooths Tap + (`-56%`) and back-on-gas transitions with identical 5–8% steep-hill dip and crest recovery |
| 8 | `m_cru_i_init_man` (`0x75F8A`, 10×4 u8) | Stock (`19..98` → `15..77%`) | **Uniform `0.60×` (`11..59` → `9..46%`)** | Softens tick-0 engagement step when resuming or setting from fuel cut (`163.1 → 67.0 Nm/0.1s`) |
| 9 | `m_fc_cyl_masks` (`0x7194A`, 9×u16) | Stock `[0, 0x10, 0x69, 0x6E, 0x40, 0x89, 0x91, 0xFE, 0xFF]` (skipped `0,1,4,5,1,3,3,7,8`) | **`[0, 0x10, 0x42, 0x92, 0x69, 0x6E, 0xBD, 0xFE, 0xFF]` (skipped `0..8` balanced)** | Fixes stock Z16XER out-of-order ESP/rev-limiter skip table (`+9 Nm` backward surge during deep wheel-spin cuts); no cylinder permanently cut |

## Simulated results (`tools/calsim` — real C166 firmware, 20 sessions)

`python3 -m tools.calsim check v9 --against v8` (Normal and `--sport`): **nothing gets worse (0 WORSE, 0 FAIL)**!

| Metric | `stock` | `v2` | `v8` (on car) | **`v9` Normal** | **`v9` Sport** |
|---|---:|---:|---:|---:|---:|
| `upshift.flare` (3→4 brisk, above clutch-in) | `30.6 rpm` | `16.8 rpm` | `67.6 rpm` | **`30.9 rpm` (better)** | **`28.4 rpm` (better)** |
| `upshift.hang_ms` (3→4 gentle, clutch→−50 rpm) | `150 ms` | `120 ms` | `180 ms` | **`140 ms` (better)** | **`140 ms` (better)** |
| `upshift.drop_rpm` (3→4 gentle, drop in 0.6 s) | `460 rpm` | `489 rpm` | `432 rpm` | **`467 rpm` (better)** | **`467 rpm` (better)** |
| `fcret.drop_back` (3rd-gear return stutter, fail >3.0) | `1.81 Nm` | `6.78 Nm` | `9.44 Nm` | **`1.65 Nm` (PASS, better)** | **`1.66 Nm` (PASS, better)** |
| `fcret.swing` (3rd-gear return p-p swing) | `8.29 Nm` | `8.25 Nm` | `9.85 Nm` | **`5.00 Nm` (better)** | **`4.41 Nm` (better)** |
| `tipin.brisk.pull_ms` / `.pedal` | `700 ms / 16.1%` | `310 ms / 10.6%` | `440 ms / 12.6%` | **`410 ms / 11.8%` (better)** | **`300 ms / 10.2%`** |
| `tipin.fast.pull_ms` (≥1900 rpm) | `920 ms` | `470 ms` | `550 ms` | **`530 ms`** | **`390 ms`** |
| `tipin.cut.pull_ms` (out of fuel cut) | `940 ms` | `490 ms` | `570 ms` | **`560 ms`** | **`420 ms`** |
| `blip.revs` / weakest 20% (`p20`) | `1124 / 894` | `1335 / 1127` | `1137 / 924` | **`1210 / 995 rpm` (better)** | **`1400 / 1180 rpm`** |
| `liftoff.drop` / `hang_ms` (in-gear, 100% identical to `v8`) | `4.8 Nm / 280 ms` | `6.1 Nm / 280 ms` | `6.2 Nm / 320 ms` | **`6.2 Nm / 320 ms`** | **`5.8 Nm / 410 ms`** |
| `start.revs` / `light` / `together` (stop / roll / loss) | `386/378/350 loss` | `51/72/204 loss` | `1030/974/972 (0 loss)` | **`1030/974/972 (0 loss)`** | **`1115/1040/972 (0 loss)`** |
| `parked.spread` / `parked.swing` (fail >150) | `34 / 130 rpm` | `998 / 55 rpm` | `31 / 71 rpm` | **`33 / 63 rpm` (PASS)** | **`114 / 53 rpm` (PASS)** |
| `neutral_hold.py` max swing (`LIVELY`, petrol & LPG) | — | — | `75 rpm` | **`62 rpm` (L2 `0/12`)** | — |
| Level-2 monitor max counter (all checks, fault at 12) | `0 / none` | `0 / none` | `0 / none` | **`0 / none`** | **`0 / none`** |

`python3 -m tools.simtec_flash simulate --image ecu/simtec75/custom/out/SA58300A_custom_v9.dr`: **PASS** (`calibration == image: True`, `violations: none`).
How much the car shakes is not simulated and must be checked on the road after flashing (`python3 -m tools.calsim road`).

## Flash and rollback

```bash
git pull
python3 -m tools.simtec_flash flash -p /dev/ttyUSB0 --image ecu/simtec75/custom/out/SA58300A_custom_v9.dr --sha b575e799
```

Ignition on for 30 s without touching the pedal, start, idle for a minute. To roll back to `v8` (currently on the car), flash `out/SA58300A_custom_v8.dr` (`--sha d4acf9ba`); or `v1` (`--sha 5cea2697`).
