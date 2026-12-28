# 29 · Air charge model, manifold dynamics and throttle (package W3)

O758301C + SA58300A. Custom v2 changes **none** of the calibration items in this note (byte compare of every `cal`
row in [24_air_path.tsv](../symbols/24_air_path.tsv)). Read-only analysis; nothing was run on the car.

## 1. What the package covers

The speed-density air model (manifold pressure, volumetric efficiency, cylinder charge), its adaptations and MAP
correction, the inverse model that turns a charge request into a throttle angle, intake flap switching, MAP/MAF
diagnostics, throttle adaptation and limp level, and the step from charge to the torque estimate E55C.
Sensor configuration: MAF off (704A5 = 0), MAP on (704A7 = 1).

## 2. How it works

### 2.1 Forward model, every half revolution ([0c4a38](../decomp/0c4a38.c))

Order (0c4ae6–0c4b02): baro adapt, baro PI, VE and throttle area, area PI, outflow table, manifold step, cylinder step.

| Quantity | RAM | Formula (code) |
|---|---|---|
| Throttle area | E092 | map 91EA8(angle D0BA, rpm) ([0c5a26](../decomp/0c5a26.c)) |
| Effective area | D718 | E092·(1 + (PI D6F6 + w·D754)/32768) + D752 ([0c4eb4](../decomp/0c4eb4.c), 0c4fac) |
| Upstream pressure | E098 | ambient D708 − intake drop curve 78550(flow) |
| VE line | E096 slope, E094 offset | §2.3 |
| Cylinder flow | D6E8 | p·E096/2048 − E094 ([0c566e](../decomp/0c566e.c) 0c5672) |
| Throttle flow | D6E6 | area × temp factor × (b − m·ratio) × E098; equal to cylinder flow above ratio 0.975 |
| Manifold pressure | D702 | trapezoidal step ([0c5480](../decomp/0c5480.c) 0c55ca–0c5654), rate D704 = (in − out)·D74C/2¹⁴ |
| Predicted pressure | D722 | D702 + mean rate × about CA82/32 segments (end of 0c566e; curve 732FF: 59→38) |
| Predicted charge | **D6DE** | (D722·E096/2048 − E094)·0xC000/(4·rpm) (0c4b88–0c4bc0) |
| Filtered charge | D6EC | 1/32 per segment while the rise is ≤ 472, else follows D6DE at once |
| Compared to MAP | D736 | lagged D702; D6F2 = MAP E0DA − D736 |

D6DF (high byte of D6DE) is the load input of the spark maps and of Level-2.

**Torque estimate** ([0d12a2](../decomp/0d12a2.c), 10 ms): E55C = map 7E2DC(rpm, D6DE), almost linear in charge,
1/32 Nm, **with no filter of its own**. Efficiencies are applied after it. So the modelled torque rises exactly as
fast as the predicted charge.

The charge comes from the **model** pressure. The MAP sensor acts only through the area PI (and baro PI/adapt), so it
corrects the model slowly; it is not used directly for the charge.

### 2.2 Area PI, baro and adaptations

- Area PI ([0c4eb4](../decomp/0c4eb4.c)): error = MAP − D736; gains from rpm × ratio maps 71A4C/719EC; integral
  clamped ±22938 (±70 % of area); off for the first 3 s; ramped to zero while ratio is high (FD54.9, > 0.68).
- Above ratio 0.68 the baro PI ([0c5008](../decomp/0c5008.c)) takes over and trims ambient pressure instead.
- [0c4cf2](../decomp/0c4cf2.c) (1 s) moves the integral into NVM: additive D752 at 544–1216 rpm, ratio < 0.43, clamp
  ±559 area units; multiplier D754 at 3008–4992 rpm, ratio 0.48–0.55, clamp ±2 %.
- [0c5144](../decomp/0c5144.c) learns NVM ambient D74E (+7/−2 per 180 passes at low ratio).

### 2.3 VE maps ([0c5e78](../decomp/0c5e78.c))

Table 91E08 (program) holds 20 far-pointer pairs (offset map, slope map).
Index = 4·(exhaust cam bin) + 2·FD56.7 (flap B) + FD56.4 (flap A).

- Bins: exhaust cam actual `0xD668` against `171 / 144 / 107 / 80 / 53` (`70105–70109`), linear between neighbouring
  bins (index + 4). Bin 4 is not interpolated.
- Rows: intake cam actual `0xD534`, axis `70DE4 = 64…213`. Columns: rpm, 16 points for flaps off, 10 points otherwise.
- **Cam identity proven (`high`, cross-checked against W4):** [`0c0d56`](../decomp/0c0d56.c) (`cam_in_ctrl_task`)
  statically binds `v_cam_param_ptr = 0xD504` (`0c0d5c`) and `v_cam_struct_ptr = 0xD40C` (`0c0d64`), and
  [`0c0db4`](../decomp/0c0db4.c) (`cam_ex_ctrl_task`) binds `0xD638` (`0c0dba`) and `0xD540` (`0c0dc2`). Inside
  [`cam_ctrl_mode` (`0bcb90`)](../decomp/0bcb90.c), three writes (`0bcfce`, `0bd164`, `0bd396`) copy `[r8+#0x12]`
  (measured/adapted cam angle `0xD41E` / `0xD552`) to `[r9+#0x30]`, and [`0bca82`](../decomp/0bca82.c) (`0bcb0a`)
  seeds `[r13+#0x30]` from park constants `0x70104` (`216`) / `0x70103` (`171`). Thus `0xD504+0x30 = 0xD534` is
  **intake actual** and `0xD638+0x30 = 0xD668` is **exhaust actual**. All 40 VE maps are upgraded to `high`.

Data addresses (offset / slope):

| exh cam | A0 B0 | A1 B0 | A0 B1 | A1 B1 |
|---|---|---|---|---|
| 171 | 78AF8 / 79AE4 | 78BF8 / 79BE4 | 79398 / 7A384 | 79438 / 7A424 |
| 144 | 794D8 / 7A4C4 | 795D8 / 7A5C4 | 79678 / 7A664 | 79718 / 7A704 |
| 107 | 797B8 / 7A7A4 | 798B8 / 7A8A4 | 78C98 / 79C84 | 78D38 / 79D24 |
| 80 | 78DD8 / 79DC4 | 78ED8 / 79EC4 | 78F78 / 79F64 | 79018 / 7A004 |
| 53 | 790B8 / 7A0A4 | 791B8 / 7A1A4 | 79258 / 7A244 | 792F8 / 7A2E4 |

Corrections on top ([0c65e0](../decomp/0c65e0.c)): slope × port-temperature factor E0A2 × baro E0A0 (flat 1.0);
offset × baro E09E − residual E0B2. **E0B2 is always 0**: maps 7A950 and 79964 are flat 32768 and their column axes
are all zero. This settles the notes/09 question: D404 is valve overlap, and it has no effect on charge here.

Flap switching: flap A ([0d6a18](../decomp/0d6a18.c), output `FDD2.4` / `odrvB.4`, state `FD7C.3`) is on only at
**demand ≥ 90 % below about 4576 rpm**, with a 100 ms on / 200 ms off VE blend. **Hardware confirmed on Z16XER
(`high`):** Opel EPC 4 (MY2007 Astra-H, `A04/OPM/G/-7/19_2`, `Z16XER[LDE]`) fits induction manifold
`55559368` (`58 50 176`) with callout 7 **`55561101`** (`8 17 186`, superseded by `93185739` / `58 07 482`,
*VALVE,CONTROL,RUNNER,INDUCTION MANIFOLD*, qty 1) and callout 15 `93191220` (*BOX,VACUUM*, qty 2). TIS2000 MY2007
Astra-H Z16XER wiring diagram `P11774` and CPR `6273` (`C-028`) identify it as **`Y21` (`Solenoid valve - Intake
manifold`)**, powered via fuse `FE26` (`X125` `XE3` pin 29) and low-side driven by ECU `A84` **`XC101` pin 3**,
diagnosed by **P0075-01/06** (fid `0x33` in [`0dace2`](../decomp/0dace2.c), which monitors `0xFDD2.4`). Flap B
([0d574a](../decomp/0d574a.c)) has an all-zero map and never switches, so half of the 20 map pairs are unused.

### 2.4 Inverse model, every 10 ms ([0c577a](../decomp/0c577a.c))

1. flow D760 = charge request E50A × rpm (0c577a–0c578a)
2. needed manifold pressure D762 = (D760 + offset)/slope; ratio D764, capped at 0.97
3. area D76C = (D760 − purge)/(upstream × psi(D764) × temperature)
4. PT1 → D76E: gain/256 = [166,166,166,154,128,51,11,5] picked by **min(modelled ratio D6FE, requested D764)** on
   axis 7110E (step table). Below 0.6 about 10 ms; 0.7–0.97 about 45 ms.
5. D770 = (D76E − D752)/(1 + PI) ; angle = map 91DFC(D770, rpm); blend to the WOT angle 720BE above 97 % load
6. [0d06e0](../decomp/0d06e0.c): clamp 0…10968, rate 1371 per pass (full travel about 80 ms)

**There is no manifold-filling term.** The angle is the steady-state angle for the requested charge at the present
rpm. No dp/dt enters (only E50A, rpm, VE, pressures), so the throttle is not opened further to fill the manifold
faster. Nothing else in [0d06a0](../decomp/0d06a0.c) adds it: [0d0776](../decomp/0d0776.c) only shapes the
after-start hand-over.

### 2.5 Throttle adaptation ([0d0000](../decomp/0d0000.c), [0d00d6](../decomp/0d00d6.c))

Runs at **5 ms** (200 Hz): PWM ISR [`0a20e8`](../decomp/0a20e8.c) divides PWM3 (`PP3 = 0xEA5F` at 24 MHz = 2.5 ms,
[`097c86`](../decomp/097c86.c) `097dba`) by 2 (`0a2146`) to raise event 15 → [`0d5376`](../decomp/0d5376.c) →
[`0acf66`](../decomp/0acf66.c) (`0acf7e`), which calls `0d00d6` while `0xFD6A.7 = 1`. Every state transition and all
27 calibration constants below were verified directly from the disassembly (`high`).

**Control bits in `0xFD6A` (`v_tps_start_flags`):**
- `.4` (`0x10`): full stop relearn pending — set by [`nvm_load_thr_stops` (`0dd8da`)](../decomp/0dd8da.c) when NVM
  reset mask `0xE776.7` is set or marker `+0x232 == 0xAA`, or by state `0` timeout (`0d0272`); cleared in state `5`
  (`0d0586`) once closed stops are stored.
- `.5` (`0x20`): disables all 4 injectors via [`fuel_cyl_disable_mask` (`0baece`)](../decomp/0baece.c) (`0baed6`)
  throughout adaptation.
- `.6` (`0x40`): disables the throttle H-bridge in [`0acb62`](../decomp/0acb62.c) (`0acb70`), letting the return
  spring hold the plate on its mechanical rest (limp-home) stop.
- `.7` (`0x80`): enables `0d00d6` and makes [`thr_setpoint_select` (`0ad1b2`)](../decomp/0ad1b2.c) (`0ad1b6`) command
  `v_thr_adapt_cmd` (`0xE492`).

**Init (`0d0000`, called at power-up `0acf2e` and after-run KL15-on `0dfc92`):** sets `0xFD6A.7/.5/.6`, heals P2176
(`0x3E`), clears `0xCB6B` and `0xE49E`. If `0xFD6A.4 == 0` (valid NVM stops), enters **state `0`** with timer
`0xCB6A = 0x7032A` (`120` = 600 ms) and `E494/E496 = E48E/E490 ± 5` (`0x70401`). If `0xFD6A.4 == 1`, loads unlearned
fallbacks `E48E = E494 = 0x703FC << 2` (`40`), `E490 = E496 = 0x703FD << 2` (`984`), `E48A = 0x70406 << 2` (`180`),
`E48C = 0x70407 << 2` (`844`), and enters **state `1`** with `0xCB6A = 0x70329` (`120` = 600 ms). Computes rest angle
`D0C0 = (mul_shr10(E48A−E494, 707EE) >> 1) + (mul_shr10(E496−E48C, 707EE) >> 1)` (`14.0127` units/ADC) and seeds
`E492 = D0BE = D0C0`.

**Preconditions every 5 ms (`0d00d6–0d01be`):** returns immediately if `0xFD8A.11 == 0` (no KL15) or `0xFD94.0 == 1`.
Otherwise evaluates 6 checks, latching bits in `0xE49E` (`v_thr_adapt_flags`, DPID 32): `v_ubatt < 98` (`0x7041F`, bit
`0x0100`, sym `5`); `0xFD94.1` WDM fault (`0x1000`, sym `7`); `v_rpm32 > 6` (`0x70282` = 192 rpm, `0x0200`, sym `8`);
`v_vehicle_speed > 2` (`0x0400`, sym `6`); (`v_ect < 70` [+4.5 °C] or `> 198` [+100.5 °C] or `v_iat < 70` [+4.5 °C])
while `*(0x003D00) != 0xFF` (`0x0800`, sym `4` — EOL flag `0x3D00 == 0xFF` bypasses temp check); `0xFDA4.12/.13`
TPS1/TPS2 fault (`0x2000`, sym `7`). If any bit in `0x3F00` is set: clears `0xE49E.0`, reports P2176 (`0x3E`, sym) if
`0xFD6A.4 == 1` and `0xFD16.1 == 0`, and forces **state `7`**.

**State machine (`0xE498`, jump table `0x9219C`, cases `0..9`):**
- **Path A (normal key-on quick check, `0xFD6A.4 == 0`):** `0 → 8 → 3 → 7`. Cranking (`0xFDBE.1`) in state `0` or `8`
  exits cleanly to `7` without faulting. If state `0` times out, escalates into Path B (`0xFD6A.4 = 1 → state 1`).
- **Path B (full stop relearn, `0xFD6A.4 == 1`):** `1 → 2 → 3 → 4 → 5 → 9 → 6 → 7`.

| State | Disasm | Motor (`FD6A.6`) | Action & exit transitions |
|---:|---|---|---|
| **0** | `0d01d4` | off (`1`) | Check `\|TPS − E48A/C\| ≤ 25` (`70402`) for `20` ticks (`70305` = 100 ms), timeout `7032A` (600 ms). Pass (`FD6A.4=0`) → **8** (`CB6A=7032B`, motor on, `E49E\|=2`). Timeout → set `FD6A.4=1`, **1** (`CB6A=70329`). Cranking (`FD6A.4=0`) → **7**. |
| **1** | `0d0298` | off (`1`) | Learn rest stop inside `180/844 ± 74` (`70406/407<<2`, `70400<<1`), stable within `±4` (`703FE`) for `20` ticks (`70345` = 100 ms). Pass → store `E48A/C`, **2** (`CB6A=7032B`, motor on, `E49E\|=4`). Timeout (`70329`) → P2176 sym `1`, **7**. |
| **2** | `0d0374` | on (`0`) | Ramp `E492` up by `68`/tick (`703DC`) to `3427` (`707FC`), then wait `\|3427 − D0BC\| ≤ 28` (`703DB`) within `7032B`. Pass → **3** (`CB6A=7032A`, motor off, `E492=D0C0`, `E49E\|=8`). Timeout → P2176 sym `3`, **7**. |
| **8** | `0d03cc` | on (`0`) | Quick-check ramp `E492` up by `68`/tick to `2468` (`707FE`), wait `\|2468 − D0BC\| ≤ 28` within `7032B`. Pass → **3** (same as state 2). Timeout or cranking → **7** (no fault). |
| **3** | `0d01d4` | off (`1`) | Spring-return rest check (same code as state 0). Pass + `FD6A.4=1` → **4** (motor on, `E49E\|=2`); pass + `FD6A.4=0` → **7** (quick check done). Timeout → P2176 sym `3`, **7**. |
| **4** | `0d044e` | on (`0`) | Ramp `E492` down by `14`/tick (`703DA`) to `0` → **5** (`CB6A=70329`, `CB6B=0`). |
| **5** | `0d0466` | on (`0`) | Learn closed stop inside `104/924 ± 62` (`70403/404<<2`, `703FF<<1`), stable `±4` for `20` ticks (`70345`). Pass → store `E48E/90`, update `E494/96` (`±5`) & `D0C0`, **clear `FD6A.4`**, `E49E\|=0x10`, → **9** (**`CB6A` is not reloaded; state 9 shares the remainder of `70329`**). Timeout → P2176 sym `2`, **7**. |
| **9** | `0d05b2` | on (`0`) | Ramp `E492` up by `68`/tick to `275` (`70800`), wait `\|275 − D0BC\| ≤ 28` within remaining `CB6A`. Pass → **6** (`CB6A=7032A`, motor off, `E492=D0C0`). Timeout → P2176 sym `1`, **7**. |
| **6** | `0d01d4` | off (`1`) | Final spring-return rest check (same code as state 0). Pass → **7** (`E49E\|=2`). Timeout → P2176 sym `3`, **7**. |
| **7** | `0d062e` | exit | Clear `FD6A.7/.6/.5`, call `0baece` (re-enable injectors), recompute `E494/96` & `D0C0`, set `E49E\|=0x80`. |

### 2.6 Intake flaps, sensors, limp level, detectors

- [0c5acc](../decomp/0c5acc.c): inhibit flags FD54.10–15 and the flap state bits (debounce 0).
- **MAF flow-filter time base (`0x71D3C`, `0x71A7C`) — OEM firmware bug in [`0c4c08`](../decomp/0c4c08.c):** `0x71D3C`
  is a **`4 u16`** table (`[6210, 5715, 5217, 4969]` in SA, `[4687, 4313, 3937, 3750]` in WA = `1.25/1.15/1.05/1.00×`
  of `4969/3750 µs` — MAF sensor lag time constants in `1 µs/LSB`). Its intended 4-point
  airflow axis `0x710A0` (`[640, 1920, 3200, 9600]`, sitting between `0x71092` and `0x710AA`) has zero code references
  in `O758301C`: `0c4c08` calls `lib_split1d_u16(0x1d3c, 0x1c)` at `0c4c14` without first calling `lib_axis_set_a`, so
  it inherits the 8-point `v_ubatt` axis `0x70C27` set by its sole caller [`0d5062`](../decomp/0d5062.c) (`0d50a8`) and
  reads out of bounds into `0x71D44` (`lam_adapt_mult_calc`) at normal running voltage. `0x71A7C` over `0x71092` is the
  exact exponential PT1 gain `65536 × (1 − exp(−x / 8192))` (`x / 8192 = dt_seg·4 µs / tau`). Completely benign on
  this car because `0xD74A` only filters `0xD6EE`, which is read only in MAF mode (`0xFD56.2`, `0c4ad4`), and MAF is
  disabled (`0x704A5 = 0`).
- **IAT factor `0x77026` → `0xCA83` (`v_air_iat_corr_b`):** written at 1 s in [`0c5c16`](../decomp/0c5c16.c) (`0c5caa`,
  `[141..112]` = `128 × sqrt(293 K / T_iat)`, unity `128` at 20 °C) and consumed exclusively by
  [`thr_tps_diag_task` (`0cfb1e`)](../decomp/0cfb1e.c) (`0cfc7c`, `0cfcf2`, `0cfd7c`, `0cfdb4`) to scale
  `m_tps_airflow_plaus` (`0x76EEE`) × baro (`0xE09D`) into `v_tps1/2_air_model` (`0xE4A0`/`0xE4A2`) for P0120/P0220.
- MAP: [0c67a2](../decomp/0c67a2.c)/[0c673c](../decomp/0c673c.c) feed only the diagnostic;
  [0c682a](../decomp/0c682a.c) sets FD56.10 on a P0105, after which the model pressure replaces MAP.
- [0c47fa](../decomp/0c47fa.c): threshold 71CA0 is all 65535, so pulsation is never detected.
- [0acf94](../decomp/0acf94.c): angle history for monitors only. [0b60da](../decomp/0b60da.c): limp level C804.

## 3. Per-function table

| Addr | Name | Rate | Confidence |
|---|---|---|---|
| [0c47fa](../decomp/0c47fa.c) | air_pulsation_detect | segment | high |
| [0c493a](../decomp/0c493a.c) | air_model_init | init | high |
| [0c4a38](../decomp/0c4a38.c) | air_model_seg_task | segment | high |
| [0c4c08](../decomp/0c4c08.c) | air_model_10ms_gains | 10 ms | high |
| [0c4cf2](../decomp/0c4cf2.c) | air_path_adapt_1s | 1 s | high |
| [0c4df8](../decomp/0c4df8.c) | air_pi_filter_10ms | 10 ms | high |
| [0c4eb4](../decomp/0c4eb4.c) | air_path_pi_ctrl | segment | high |
| [0c5008](../decomp/0c5008.c) | air_baro_pi_ctrl | segment | high |
| [0c5144](../decomp/0c5144.c) | air_baro_adapt | segment | high |
| [0c5480](../decomp/0c5480.c) | air_manifold_pres_step | segment | high |
| [0c577a](../decomp/0c577a.c) | air_charge_to_throttle | 10 ms | high |
| [0c5a26](../decomp/0c5a26.c) | air_ve_and_sensor_mgr | segment | high |
| [0c5acc](../decomp/0c5acc.c) | air_model_flags_10ms | 10 ms | high |
| [0c5c16](../decomp/0c5c16.c) | air_baro_density_1s | 1 s | high |
| [0c5d28](../decomp/0c5d28.c) | air_charge_temp_corr | segment | high |
| [0c5df8](../decomp/0c5df8.c) | air_ve_egr_resid_corr | segment | high |
| [0c5e78](../decomp/0c5e78.c) | air_ve_vvt_vis_interp | segment | high |
| [0d6a18](../decomp/0d6a18.c) | air_runner_switch | 100 ms | high |
| [0d69ec](../decomp/0d69ec.c) | air_runner_out_init_a | init | high |
| [0d574a](../decomp/0d574a.c) | air_intake_switch | 100 ms | high |
| [0c673c](../decomp/0c673c.c) | sens_map_stab_seg_task | segment | high |
| [0c67a2](../decomp/0c67a2.c) | sens_map_grad_filter | segment | high |
| [0c682a](../decomp/0c682a.c) | sens_map_diag_10ms | 10 ms | high |
| [0c66fc](../decomp/0c66fc.c) | sens_map_diag_init | init | high |
| [0bff44](../decomp/0bff44.c) | air_maf_range_diag | 10 ms | high |
| [0d0000](../decomp/0d0000.c) | thr_adapt_init | init | high |
| [0d00d6](../decomp/0d00d6.c) | thr_adapt_learn | 5 ms, engine off | high |
| [0acf94](../decomp/0acf94.c) | thr_dyn_detect | task | med |
| [0b60da](../decomp/0b60da.c) | thr_limp_level | task | high |
| [0d12a2](../decomp/0d12a2.c) | tq_actual_model | 10 ms | high |
| [0ab492](../decomp/0ab492.c) | thr_start_setpoint_calc | 10 ms | high |

## 4. Calibration values that matter

Every item has a row in the TSV. All are read in this package; "GM" = differs in any of the other six files.

| Item | Value (stock = v2) | GM varies |
|---|---|---|
| Manifold volume, not idle, rising (722D6), 800→6016 rpm | ~630 → 1000 → 500 | only WA |
| Manifold volume, not idle, falling (72276) | ~1380 → 1570 | only WA |
| Manifold volume, idle, rising / falling (72216 / 721B6) | ~965–1090 / ~1480–1520 | only WA |
| Outflow table 7170A/7172A | choked below ratio 0.52 | only WA |
| Desired-area PT1 73147 | [166,166,166,154,128,51,11,5] | no |
| Max charge 91EB4 | 64 … 85 (3800 rpm) … 77 | only WA |
| Prediction lead 732FF | [59,54,51,45,42,38] at 704…4992 rpm | no |
| VE blend times 70718/7071A/7071E/70720 | 100/100/100/200 ms | no |
| Flap A map 751C7 | 1 at demand ≥ 29491 and rpm < ~4576 | only WA |
| Area adaptation clamps 708CE–708D4 | ±559 area, ±655 Q15 | no |

**Level-3 watchdog data (DO NOT EDIT):** `75F22`, `7811A`, `76BDC`, `75A7E`, `75A86`, `75C86`, `7810A` (already named
`m_wdm_qa_*`; read by `0c7516`/`0c76ba`/`0c7858`, none by this package's functions).

**Exact verified protected range around `0x75A7E` (`high`, from `O758301C.BIN` descriptors and `0c738a`–`0c799c`
disassembly):**
- `0x91F4A` (`m_wdm_qa_ign_eff_hi`, 1D `u8`, 8-pt axis `0x74128..0x74130`): **`0x75A7E..0x75A85`** (8 bytes).
- `0x91F42` (`m_wdm_qa_ign_eff_lo`, 1D `u8`, 8-pt axis `0x74131..0x74139`): **`0x75A86..0x75A8D`** (8 bytes).
- All 23 test-vector loads in [`sys_wdm_qa_load_vec` (`0c738a`)](../decomp/0c738a.c) were walked from disassembly: the
  10 page-`0x1D` vectors span `0x74AEC..0x74AF5`, `0x74AF6..0x74AFF`, `0x74D70..0x74D79`, `0x74E0F..0x74E18`,
  `0x75077..0x75080`, `0x7508E..0x75097`, `0x7511B..0x75124`, `0x75125..0x7512E`, `0x75167..0x75170`, and
  `0x751BD..0x751C6` — none touch `0x75A7E..0x75B0D`, and no other Q/A function (`0c7344..0c799c`) reads past
  `0x75A8D` in this region.
- Therefore the exact protected range for those two curves is **`0x75A7E..0x75A8D`** (16 bytes), **not**
  `0x75A7E..0x75AE5` as currently listed in `L3_FORBIDDEN_RANGES` in [build.py](../../custom/build.py). The two 8×8
  port-temperature weight maps `0x75A8E..0x75ACD` (`m_air_port_w_ect`) and `0x75ACE..0x75B0D` (`m_air_port_w_iat`)
  read by [`0c5d28`](../decomp/0c5d28.c) are **not** Level-3 Q/A data.
- For reference, the exact data bounds of the other shared L3 Q/A maps from `O758301C.BIN` are: `0x91F1E`
  `0x75F22..0x75F61` (8×8, 64 B), `0x91F36` `0x76BDC..0x76C1B` (8×8, 64 B), `0x91F52` `0x75C86..0x75C8B` (6 B),
  `0x7810A` (`0c7858`, 4×4, 16 B) + `0x91F2A` (`0x7811A..0x78149`, 6×8, 48 B) = `0x7810A..0x78149` (64 B). (`build.py`
  was not modified here.)

## 5. Answers and what they mean for the complaints

### 5.1 What limits the rise of charge and torque after the throttle opens (800–2000 rpm)

**Manifold filling.** The area filter (≈10 ms at low ratio), the rate limit (80 ms full travel) and the torque map
(no filter) are all shorter. VIS switching plays no part below 90 % demand.

Time constant of the model, τ = 2³⁸·4 µs / (D74C·E096), at IAT ≈ 25 °C, intake cam row 64, exhaust bin 171, flaps
off, choked throttle (unchoked is shorter). A range is intake cam 64 to 133.

| rpm | rising, part load | falling, part load | rising, idle state |
|---:|---:|---:|---:|
| 800 | 0.31–0.35 s | 0.61 s | 0.42 s |
| 1000 | 0.26 s | 0.49 s | 0.34 s |
| 1200 | 0.23 s | 0.40 s | 0.28 s |
| 1600 | 0.18 s | 0.29 s | 0.20 s |
| 2000 | 0.15 s | 0.23 s | 0.16 s |
| 3000 | 0.09 s | 0.15 s | 0.10 s |

90 % of a step takes about 2.3 τ: **≈0.7 s at 800 rpm, 0.55 s at 1200, 0.35 s at 2000**. The prediction lead gives
back roughly 1.8 half-revolutions (≈70 ms at 800 rpm). These are the model's constants (GM's estimate of this
engine), not a measurement. With no filling term in the inverse model (§2.4), this is also the response the ECU
commands.

VE at low rpm sets two things: the slope (∝ rpm·VE) sets τ, and slope with max charge sets how much charge is
available. A low-rpm VE error would be corrected by the MAP PI only slowly.

Both fuels share all of this, which fits the complaint being similar on LPG and petrol. It does not by itself
explain a fault: τ like this is normal for a port-injected 1.6.

For the 18:49:56 / 18:51:49 dips ([findings](../../../../traces/drives/2026-12-19_1842_v2/findings.md)): at
600–800 rpm a new air request needs several tenths of a second to become torque, however fast the plate moves. In
the second dip the plate stayed at 5.5 % while target rose: as rpm falls, the same flow is more charge per stroke,
so the steady-state angle barely changes, and nothing adds opening to fill the manifold. Spark is the only fast
path. This is consistent with the data, not proven by it (D6DE and D702 were not logged).

### 5.2 Inverse model and filters

§2.4. One observation for calibration: the PT1 bins above ratio 0.7 (51/256) matter only near high load; in a pickup
from closed throttle the gain is 166–154.

### 5.3 Can a bad learnt value make small openings feel dead?

- **Closed stop:** a stop learnt N ADC counts too low makes every angle read 14·N units high, so the plate sits more
  closed than commanded. Idle-region angles are 140–400 units; 5 counts ≈ 70 units ≈ 20 % of idle-area flow. The
  acceptance window is wide (±62 counts).
- **But** the MAP PI (±70 % of area) and the 1 s area adaptation correct a steady airflow error within seconds, at
  any engine speed. So a bad stop can cause a soft or strong tip-in while the integral is still moving (and in the
  first 3 s, when the PI is off), not a permanent dead band in steady running.
- A bad **D752** behaves the same way: the inverse subtracts it and the forward model adds it, so the PI sees the
  mismatch and relearns it at low speed.
- **On this car (2026-12-22, steady driving and idle on v2 and v3):** the plate stands about 2.8 % (310 counts, 22 ADC counts) further open than the area map
  gives for the same air, equally at idle and at 90 Nm, 800 to 2400 rpm. A constant angle fits, a constant factor does not. Dirt on the throttle
  edge or a stop learnt too low would both look like this. The ECU corrects for it: reported torque equals the request within 3 %, and over whole
  replayed drives it does not slow pickups either ([v6 study](../../custom/v6_study/README.md)).
- Settle it by reading E48E/E490, E494/E496, D0C0, D752, D754 and D6FA once (key on).

### 5.4 `$23` reads for a drive

| Block | Holds |
|---|---|
| D6DE (2), D6EC (2), D6F2 (2), D6FA (2) | predicted and filtered charge, MAP error, PI integral |
| D702 (2), D6FE (2), D722 (2) | model manifold pressure, ratio, predicted pressure |
| E0DA (2) | measured MAP (120.6 counts per kPa = 12.06 per hPa) |
| D75A, D764, D76C, D76E (2 each); D0BC (2) | angle setpoint, requested ratio, area before/after PT1, actual angle |
| E50A (2), E55C (2), E15A (2) | charge request, base torque, rpm |
| E094, E096 (4) | VE line in use |
| D534, D668, FD56 | cam rows/bins and flap state |
| D752, D754 (4); D74E; E48A–E497; D0C0 | adaptations (static, read once) |

For filling: D6DE, D702, E0DA, E50A at the highest rate. A measured τ is the lag of E0DA behind D0BC.

## 6. Level-2, checksum and interaction notes for any change

- D6DF feeds Level-2 (as C1C2) and the spark maps. VE, area (91EA8/91DFC) or volume changes move it.
- 91EA8 and 91DFC are a matched forward/inverse pair; the intake-drop curves 78550 and 719B4 likewise.
- The VE maps also set the steady charge estimate, hence torque estimate, spark load and fuelling. Making τ shorter
  in the volume maps changes only the model, not the air: it would mis-predict charge in transients.
- Axis 70DE4 is shared by 40 items. All items here are inside the calibration checksum handled by
  `simtec_mappack check --fix`. Do not copy Z18XER (WA) values.

## 7. Open questions

| Question | What would settle it |
|---|---|
| Whether real filling matches the model τ: the stock program run in a loop with an intake that follows the model reproduces recorded plate (0.7 points) and torque (3.6 Nm) in 177 presses without fitting (`tools/simtec_emu/replay.py`, 2026-12-22). That compares the ECU's own estimate, so MAP is still the proof | the drive read in §5.4 (`D6DE`, `D702`, `E0DA`, `E50A`, `D0BC`) |
| Live learnt throttle stops and air-path trims on this car | key-on `$23` read of `E48A–E496`, `E498`, `E49E`, `D0C0`, `D752`, `D754`, `D6FA` |
