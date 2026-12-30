# Ford SIM29 (`7M51BBC` / `F19J00`): Summary of the Reverse Engineering

Complete static reverse engineering of the **Ford Focus Mk2 / C-Max / Morgan 4/4 / Caterham 1.6L Duratec Ti-VCT Sigma** (`HXDA`/`HXDB`, 115 PS / 155 Nm, dual VVT, 2 O2 sensors) running **Siemens VDO SIM29** (Infineon SAK-C167, 512 KB `AM29F400BB`, primary target `7M51BBC.bin`, `MASK F19J00`, 2008-03-17).

- **100% function coverage:** All **1,941 Ghidra functions** in `0x094000–0x0EFFFF` plus **41 verified gap/dispatch-table functions** = **1,982 named functions** (**1,953 high / 29 med / 0 low** — 98.5% high confidence) in `symbols/*.tsv` (**4,274 total symbol rows**: `1,982 func`, `1,124 ram`, `823 cal`, `258 map`, `87 prog`, zero duplicates, zero errors via `python3 sim29/scripts/check_wave.py --unique`).
- **97.3% calibration coverage:** `cal_map.tsv` maps **54,590 B attributed (83.3%) + 9,159 B `0xFF` filler (14.0%)** across all 65,536 B (`0xF0000–0xFFFFF`), with **395/395 map descriptors proven** (0 inferred) and only 1,787 B (2.7%) unattributed small gaps. Generated TunerPro 1.60 `.xdf` & `.json` map pack in [`../mappack/`](../mappack/) (2,808 items, 29 categories).
- **Cross-ECU comparison with Opel Simtec 75 (`Z16XER`):** [`../../compare/SIMTEC75_VS_SIM29.md`](../../compare/SIMTEC75_VS_SIM29.md).

---

## 1. Subsystem Index (Which Note to Read First)

| Subsystem | Read First | Also | Key Highlights |
|---|---|---|---|
| Math & map interpolation library (`0x09738C–0x09911C`) | [01_lib](notes/01_lib.md) | | 133/133 funcs (`high`); 78 exact 1.000 clones of Simtec 75; `DPP0=0x3C`, `DPP1=0x24`, split-axis scratch `0xF411–F413`/`0xF718`/`0xF71A` |
| OS, scheduler, 84-task table, CAN1/2 drivers, EEPROM (`0x0E3000–0x0E9AF5`) | [02_sys](notes/02_sys.md) | [04_099](notes/04_099.md) | 24.000 MHz `fcpu`, exact 1.000 ms tick (`CC26 += 375`), 5/10/100/1s slots, 84 tasks, 26 Ford HS-CAN1 IDs, 93C86 SPI EEPROM |
| Level-2 torque monitor (`0x094000–0x097389`) | [03_l2_mon](notes/03_l2_mon.md) | [11_0cb](notes/11_0cb.md) | 43/43 funcs, 14 descriptors (`0x93F68–0x93FE8`), cal ranges `0xF3F00–0xF3F62` + `0xFF542–0xFF7DE` → sum at `0xF3FFC`; explains `7M51BGA` un-updated `0xF3FFC` bug |
| Scheduler core, CS2 VID RAM-overlay, ETC PID, A/C clutch, Smart Charge (`0x099374–0x09DC07`) | [04_099](notes/04_099.md) | [05_09d](notes/05_09d.md) | VID 1,814 B overlay (`099c20`), ETC PID `09b0a0` (`7M51BGA` 2× PWM0 + 2.2× stiffer P), soft PI + `+200 rpm` rev limiter (`09c884`), 5-state A/C SM, `ALT_COM` PWM1 |
| Smart Charge thermal, WOT baro, gear ratios, KWP2000 & CCP 2.1 (`0x09DC08–0x0A49B9`) | [05_09d](notes/05_09d.md) | [06_0a4](notes/06_0a4.md) | Focus IB5 vs Morgan MT75 gear table (`0xF1A66`), 30-service KWP dispatcher (`0a2a16`, 111 `$22` DIDs), 23-cmd CCP 2.1 (`0a38b6`), wax-thermostat disabled mapped-tstat |
| Ford HS-CAN1 app layer, PWM fan, EVAP purge, `$27` LFSR (`0x0A49BA–0x0AB73B`) | [06_0a4](notes/06_0a4.md) | [02_sys](notes/02_sys.md) | All 11 TX + 11 RX CAN1 frames, 110 Hz PWM fan (`P7.6`), 8-state EVAP purge + lambda time-sharing, 24-bit `$27` LFSR (`0xC541A9`), 1 ms CKP ADC diag |
| OBD-II 127-entry fault manager, Dual-VVT VE, engine SM, fuel-cut delay (`0x0AB73C–0x0B1661`) | [07_0ab](notes/07_0ab.md) | [08_0b1](notes/08_0b1.md) | ROM `0x92316` → 127×18 B cal table `0xF0150–0xF0A3D`, 4 Dual-VVT VE maps `0xF75CE–0xF7C19`, `eng_state_sm_seg` (`0acd88`), `m_eng_fc_delay` (`0xFD490`) |
| Ignition/spark path, Ford PATS, idle PI, 4-bit skip patterns, Ti-VCT targets (`0x0B1662–0x0B8E1D`) | [08_0b1](notes/08_0b1.md) | [09_0b8](notes/09_0b8.md) | 16×12 base/opt (`+40` bias) + 4-mode VVT spark offset (`0b39fc`), Morgan heat-soak retard, PATS (`0b4680–0b67e2`), idle PI (`0b7212`), monotonic 4-bit skip `[0,8,10,11,15]` |
| Dual Ti-VCT controllers, OBD-II `$01–$09`, knock control (`0x0B8E1E–0x0C2371`) | [09_0b8](notes/09_0b8.md) | [08_0b1](notes/08_0b1.md) | 300 Hz Ti-VCT Smith-predictor+PI (`0ba1f6`), ≤3.75° exhaust retard @ 800 rpm, hot-oil park lock (`106 °C`), OBD-II ISO-TP (`0bf366`), knock core (`0c12e2`, `0c1556`) |
| Closed-loop lambda, O2 heaters, MAF+VE air-charge model, misfire (`0x0C2372–0x0CBC9F`) | [10_0c2](notes/10_0c2.md) | [07_0ab](notes/07_0ab.md) | No physical MAP sensor: implicit manifold-filling + VVT VE closed on filtered MAF (`0xF0D26`), tasks `0x1E/0x1F` bank-1/2 lambda, misfire core (`0c9e4e`) |
| Level-3 WDM self-test (DO NOT EDIT), idle targets, APP1/2 pedal, power-down (`0x0CBCA0–0x0D145F`) | [11_0cb](notes/11_0cb.md) | [03_l2_mon](notes/03_l2_mon.md) | Task `0x48` L3 self-test (`0cc5ba`, answers `0xF57BC–0xF57CF` + 6 decoy maps), idle target arbitrator (`0xD1AC`), hybrid PWM APP1 + ADC APP2 (`0d0008`), BOS (`0xF229B`) |
| 31 cyclic task wrappers, cruise, starter, EOI fuel, ETC adapt, anti-jerk (`0x0D1460–0x0D870D`) | [12_0d1](notes/12_0d1.md) | [04_099](notes/04_099.md) | All 31 task wrappers (`0d2714–0d2af2`), cruise control (`0d160e`), 5 ms ETC adapt (`0d5076`, `7M51BGA` TB swap), active anti-jerk (`0d7168`), ABS/ESP gear ratios |
| All 58 C167 interrupt/trap vectors (`0x0E9AF6–0x0EFFFF`, table `0x99174`) | [13_isr](notes/13_isr.md) | [02_sys](notes/02_sys.md) | 36-1 crank wheel (10 °CA/tooth, 375 kHz T1/T8, 6 MHz T5), 1-3-4-2 firing, 2 wasted-spark coils (`CC12/13`), 4 injectors (`CC5/6/1/4`), 1 kHz MAF lin (`0xF0D26`) |
| Core torque chain, Focus/Morgan pedal maps, damping, coordinator, wall-film (`0x0D870E–0x0E2FFF`) | [14_0d8](notes/14_0d8.md) | [03_l2_mon](notes/03_l2_mon.md) | 10 ms pedal (`0d8ff2`, `0xF9030`/`0xF9270`), 3-zone damping (`0d94aa`/`0d988e`, Morgan halves tip-out!), active L1 soft-limiter (`0da866`), wall-film (`0dc67e`), dual-bank flash NVM |
| 6 factory calibration variants & `cal_map.tsv` coverage | [15_cal_variants](notes/15_cal_variants.md) | | Focus `7M51BBC/BBB/AZB/BGA` vs Morgan `8U1LAB` vs Caterham `7U1LBA` |

---

## 2. Verified Hardware, Memory Map & Execution Rates

- **CPU & Flash:** Infineon SAK-C167 (`fcpu = 24.000 MHz`), 512 KB `AM29F400BB` mapped at CPU `0x80000–0xFFFFF` (`0x80000–0x8FFFF` bootloader, `0x90000–0xEFFFF` 384 KB app program, `0xF0000–0xFF7FC` 62 KB cal, `0xFF800–0xFFFEF` 2 KB VID block).
- **Default DPP registers:** `DPP0 = 0x3C` (`0xF0000–0xF3FFF`, cal page 0), `DPP1 = 0x24` (`0x90000–0x93FFF`, prog page 0: map descriptors & tables), `DPP2 = 0x3F` (`0xFC000–0xFFFFF`, cal page 3 / CS2 RAM-overlaid VID), `DPP3 = 0x03` (`0x0C000–0x0FFFF`, RAM + SFRs).
- **Time base & rates:**
  - **1.000 ms tick:** `CC26 += 375` on `T8` (`fcpu/64 = 375 kHz = 2.667 µs/tick`); triggers 1 ms injected CKP ADC task `0x49` (`0ab30c`) and `/5` → 5 ms scheduler tick.
  - **5 ms:** ADC external mux step + task `0x1D` (`0d27b4`: ETC PID `09b0a0`, ETC adapt `0d5212`, safety-pin/tracking diags `0ccbb6/0ccee4`).
  - **10 ms:** Watchdog (`WDTCON = 0xEA01`, 30.0 ms timeout), CAN1 RX/TX (`0x16/0x17`), WDM Q/A (`0x0D`), L2 monitor (`0x0F`, 4 slots × 10 ms = 40 ms/check), **entire torque chain** (`0x11/0x12/0x14/0x15` — pedal `0d8ff2`, damping `0d988e`, coordinator `0da20e` all run at **10 ms**, faster than Simtec 75's 20 ms pedal!), L2 ROM test (`0x2E`), lambda bank-1/2 (`0x1E/0x1F`), Ti-VCT 10 ms (`0x3A`).
  - **30 ms:** Smart Charge `ALT_COM`/`ALT_MON` (`0x4E/0x4F`), Ubatt plausibility (`0x2B`).
  - **100 ms & 1 s:** OBD/cat/EVAP/fan/cruise/VVT slow tasks + 60 s 93C86 EEPROM mirror verify (`0x01`).
  - **Crank-synchronous:** 30 °CA misfire sub-segments (event 15 → `0x19`, 6 MHz `T5`), 180 °CA engine segments (event 14 → `0x08..0x0B`), 360 °CA cam edges (events 10/9 → Ti-VCT `0x37/0x38/0x39`), knock window (event 11 → `0x0C`).

---

## 3. Checksums, Level-2 Monitor & Level-3 DO-NOT-EDIT Rules

Verified by [`../scripts/sim29_cks.py`](../scripts/sim29_cks.py) across all 6 factory dumps:

1. **Main Program CRC-16/ARC (`0x90010`):** Reflected `0xA001` table at `*(u32*)0x9022C` (`0x90C9E`), seed at `*(u32*)0x90224` (`0x90160` = ASCII mask, e.g. `"J0"` = `0x304A`), 7 inclusive ranges (`0x90200–0x90257`, `0x90290–0xDF799`, `0xE3026–0xEFFFF`).
2. **Main Calibration CRC-16/ARC (`0xFF7F0`):** Same algorithm & seed (`*(u32*)0x90244` → `0xF0040`), 1 range `0xF00F6–0xFF7EF`.
3. **Level-2 Monitor Program & Calibration Additive Sums (`0e7f64`/`0e8080`, task `0x2E`):**
   - LE16 word sum with seed `0xA5A5A5A5` (`0x90284`/`0x9028A`) over 3 program ranges (`0x93F66–0x93FF4`, `0x94000–0x97388`, `0x9738A–0x9911C` → stored at `0x90280`) and 2 calibration ranges (**`0xF3F00–0xF3F62`** + **`0xFF542–0xFF7DE`** → stored at **`0xF3FFC`**, which is itself inside the main cal CRC!).
   - Mismatch calls `0e7796(8)` → 7 software resets (`SRST`) → permanent injector cutoff (`0xFD9A.3`). Factory bypass: `cal[0xF22A0] == 0xA5` (0x00 in all 6 stock dumps).
   - **Notable finding on `7M51BGA.PHF`:** `0xF3F5D` (`c_mon_tps_diff_tol`) was widened `17 → 37` for the MY2008.25 1 kHz throttle body, **without updating `0xF3FFC`** (`0xA610592D` stored vs `0xA6106D2D` computed, exact `+0x1400` mismatch). Always run `sim29_cks.py fix` before flashing any modified image!
4. **Level-2 Torque Monitor Guardrails ([03_l2_mon](notes/03_l2_mon.md)):**
   - Blends standstill (`0xFF61F`) and moving (`0xFF65F`) L2 pedal ceilings (Morgan `8U1LAB` updated `0xFF5B1` axis + `0xFF61F–0xFF69E` + `0xF3FFC` cleanly!).
   - **Active L1 soft-limiter (`0da866`)** reads **`0xFF74E`** (inside L2 cal sum!) and is **ENABLED** in stock (`0xF22C8/C9/CB = 0`).
   - Idle RPM ceiling `0x93F94` tapers `1280 → 1088 rpm` vs ECT; light reaction caps revs at **`1500 rpm`** (`min(0xF3F3F<<5 = 2688, 0xF1CDA = 1500)` in `0cd7e6`); heavy reaction cuts all 4 injectors (`0b7c06`) and latches NVRAM `0xE7B8 = 0xA5`.
5. **Level-3 WDM Q/A Self-Test — DO NOT EDIT ([11_0cb](notes/11_0cb.md)):**
   - Task `0x48` (`0cc5ba–0ccb7c`) runs fixed test vectors through decoy copies of torque/spark/load maps and checks the packed result `0xD4D6` against the 10 expected answers at **`0xF57BC–0xF57CF`**.
   - **Never edit:** `0xF57A8–0xF5F33` (test arrays + answers), decoy maps **`0xF753A`, `0xF9230`, `0xF9470`, `0xF9D80` (decoy opt spark), `0xFE95E`, `0xFECCE` (decoy torque)**, descriptors `0x935A0–0x935D8`, or the 14 L3 scalars (`0xF174A/4B/A0/A1`, `0xF19E0/E4`, `0xF1A44/46/48/8F`, `0xF1CF1`, `0xF1F0C`, `0xF2215/17`). All are segregated under `DO NOT EDIT (Level-3 WDM)` in the TunerPro XDF.

---

## 4. Key Calibration & Factory Variant Highlights

- **Focus (`7M51BBC`) vs Morgan 4/4 (`8U1LAB`, 0 program byte diffs, 1,144 cal diffs):**
  - **Pedal & rev hang:** Focus saturates 100% torque at **52.9% pedal** (`0xF54CE` max `135`) and applies up to **2.55 s** g1 tip-out damping (`0xFCB16`) + **1.90 s** Z2 (`0xFCB96`). Morgan stretches `0xF54CE` to **95.7% pedal** (`244`, updating L2 `0xFF5B1`), **halves every cell (50%) of `0xFCB16` & `0xFCB96`**, lowers warm min air torque `0xFEA8E` by 150–230 units, and slightly lengthens in-gear `m_eng_fc_delay` (`0xFD490`, keeping gear 0 = instant `1`).
  - **Drivetrain & heat soak:** Morgan uses MT75 gear ratios (`0xF1A66`, ~20% taller 5th), hardwired `CC17` VSS (`0xF22DD=0`, `3.73:1` axle `0xF18A4=373`), disables ABS/Fan2 DTCs (`U0121`/`P0692`), and pulls up to `-4.875°` extra hot ECT/IAT spark retard (`0xF962A`) for underbonnet heat soak.
- **Caterham (`7U1LBA`, vs `7M51AZB`, 592 cal diffs):**
  - **Cable-throttle & heel-and-toe:** Sets `0xF22BE/CD/CF/C9 = 1` (bypasses ETC setpoint, damping, air/spark coord, L1 ign limit), **disables Brake-Throttle Override (`0xF229B = 0`)**, re-calibrates **383/512 B** of the 256×u16 MAF linearization curve (`0xF0D26`), enables cam-phase transient fuel comp (`0xF22D9 = 255`), and enables map-controlled thermostat DTC `P0599` (`0x5C`).
- **MY2008.25 Focus Mk2.5 (`7M51BGA`, 18 prog diffs, 1,911 cal diffs):**
  - Complete **1,000 Hz ETC throttle-body hardware swap**: doubles `PW0` (`0xE6FDC`/`0x9B864`: `500 → 1,000 Hz`), updates 20 ETC scalars, 2.2× stiffer PID (`09b0a0`), 20×20 throttle flow (`0xF6568`), inverse area (`0xFDD86`), MAF fallback (`0xF142A`, fixing a `192` typo spike in `7M51BBC`), and tracking-error limit (`0xFDC8E`). Do **not** mix `7M51BGA` ETC tables onto `7M51BBC` hardware.
