# Cross-ECU Engineering Comparison: Opel Simtec 75 (`Z16XER`) vs Ford SIM29 (`1.6 Ti-VCT Sigma`)

Both ECUs control 1.6 L naturally aspirated 115 PS / 155 Nm dual-VVT four-cylinder engines and descend from the **exact same Siemens VDO Infineon C166/C167 Tasking-C codebase**. With 100% of functions reverse-engineered on both platforms (**1,643** in Simtec 75 `O758301C`/`SA58300A`; **1,982** in Ford SIM29 `7M51BBC`/`F19J00`), we can compare every hardware, software, and calibration decision directly from disassembly.

---

## 1. Platform & Hardware Comparison

| Attribute | Opel Simtec 75 (`O758301C` / `SA58300A`) | Ford SIM29 (`7M51BBC` / `F19J00`) |
|---|---|---|
| Engine | `Z16XER` (1598 cc, 10.8:1, dual VVT + VIS) | `HXDA`/`HXDB` Sigma (1596 cc, 11.0:1, dual Ti-VCT, fixed plenum) |
| CPU & Flash | Infineon C166/C167 (`24 MHz`), 512 KB `AM29F400BB` | Infineon SAK-C167 (`24.000 MHz`), 512 KB `AM29F400BB` |
| Memory / DPP Map | Cal `0x70000` (`DPP0=0x1C`), Descs `DPP2=0x24` (`0x90000`) | Cal `0xF0000` (`DPP0=0x3C`), Descs **`DPP1=0x24`** (`0x90000`), Cal3/VID **`DPP2=0x3F`** (`0xFC000`) |
| Bootloader sentinels & CRC | `90 48 24 42` / `42 24 48 90`; CRC-16/ARC (`0xA001`, seed `"30"`) | **Identical** sentinels & CRC-16/ARC (`0xA001`, seed `"J0"`/`"K0"`/`"H1"`) |
| Level-2 ROM/Cal Checksum | LE16 sum, seed `0xA5A5A5A5`, cal `0x73EDC` | **Identical** algorithm & seed, cal **`0xF3FFC`** |
| Level-3 WDM Q/A Self-Test | Task `0x59` (`0c7344–0c799c`), 10 answers `0x716F6`, 6 decoy maps | **1.0000 clone**: Task `0x48` (`0cc5ba–0ccb7c`), 10 answers `0xF57BC`, 6 decoy maps |
| Math & Map Library | `0x0A3002–0x0A4EF6` (136 funcs) | `0x09738C–0x09911C` (133 funcs — **78 exact 1.000 clones**) |
| Time base | `T1/T8 = fcpu/128` (5.333 µs), `CC26 += 187/188` (0.9987 ms) | **`T1/T8 = fcpu/64` (2.667 µs)**, `CC26 += 375` (**exact 1.000 ms**); `T5 = 6.0 MHz` |
| Crank wheel | **60-2** (120 teeth / 720 °CA, 6 °CA/tooth) | **36-1** (72 teeth / 720 °CA, 10 °CA/tooth) |
| Ignition output | **4-ch COP** (`CC4–CC7`) | **2-ch wasted spark** (`CC12` cyl 1/4, `CC13` cyl 3/2) |
| Injectors & skip table | 4 sequential (`CC0–CC3`); **non-monotonic 8-event** mask (`0x7194A`) | 4 sequential (`CC5/6/1/4`); **monotonic 4-event** mask (`0xF5BF0`: `0,8,10,11,15`) |
| Air metering | **Pure MAP speed-density** (no MAF sensor) | **MAF (`0xF0D26` 1 kHz curve) + virtual MAP** (no physical MAP sensor) |
| Pedal sensors | Dual analog ADC (`APP1` + `APP2`, `2:1` voltage) | **Hybrid: `APP1` PWM (`CC28`, P7.4) + `APP2` analog ADC** |
| Thermostat | Active map-controlled wax+heater (~105 °C cruise / ~90 °C load) | Mechanical wax thermostat (`0a058e` mapped-tstat calibrated disabled at 141.75 °C) |
| Alternator | Standard self-excited regulator (no ECU voltage control) | **Ford Smart Charge** (`ALT_MON` CC3 + `ALT_COM` PWM1 + idle load-shedding) |
| Radiator fan | 2/3-speed relays | **Single-wire 110 Hz PWM fan** (`P7.6`, 1 kHz soft-start, 90 °C ECT PID) |
| Adaptive NVM storage | Internal flash emulation sector (`0x04000–0x0FFFF`) | **External Microwire 93C86 SPI EEPROM** (dual-mirror CRC-16) + 2 KB CS2-overlaid **VID block (`0xFF800`)** |
| CAN & Diagnostics | GMLAN HS-CAN (`0x110/120/5E8/7E0`), 25 fixed `$AA` DPIDs, `$AE` CPIDs, `$27` 16-bit GM variant `0x0A` | Ford HS-CAN (`0x200/201/205/420/4B0/7E0`), 111 `$22` DIDs, 14 `$21` LIDs, `$2F` overrides, `$27` **24-bit LFSR (`0xC541A9`)** |

---

## 2. Driveability & Calibration Philosophy Compared

One of the core motivations for reverse-engineering Ford SIM29 was seeing how Ford solved (or shared!) the driveability quirks of Opel's `Z16XER` Simtec 75 calibration (`simtec75/re/SUMMARY.md` §3). The disassembly answers every single one:

| Driveability Topic | Opel Simtec 75 (`SA58300A` Stock) | Ford SIM29 Focus (`7M51BBC`) & Morgan (`8U1LAB`) | Engineering Takeaway |
|---|---|---|---|
| **Pedal response & travel** | 20 ms rate; 5.7% bottom deadzone (`0x703F8=27`); `0xB300` hits **100% torque at ~45% travel**; huge standstill (`0xAD00`) vs moving (`0xB300`) cliff at 7/3 km/h | **10 ms rate** (`0d8ff2`); tiny **0.78% deadzone** (`0xF1D5C=8/1023`); Focus still saturates **100% torque by 52.9% pedal** (`0xF54CE` max `135`), while **Morgan 4/4 stretches `0xF54CE` to 95.7% (`244`)** (and updates L2 `0xFF5B1`) | Both OEMs compressed mainstream hatchback pedal travel to ~45–53% for showroom "punch"; Morgan's factory SIM29 tune proves the exact same full-travel linearization we chose for Simtec 75 `v10`! |
| **Low-RPM dual-VVT ("gutless below 2000 rpm")** | Slams **37.9–39.0 °CA exhaust retard all the way down to 800–992 rpm** (`0x7560D`), forcing a 30–41° cam swing on every tip-in | Parks both cams at idle and holds exhaust retard to **≤3.75 °CA @ 800 rpm** and **≤15.4 °CA @ 1000 rpm**, ramping smoothly to 39.75–45.0° only at **1500–2000+ rpm** (`0xF6D58`/`0xF6E18`) | **Biggest calibration difference between the two 1.6 dual-VVT engines:** Ford deliberately avoids Opel's heavy sub-1200 rpm internal EGR! |
| **Rev hang & tip-out damping** | Tip-out Zone 3 = **0** (instant drop → driveline "earthquake"), Zone 1 slow (`50–100` passes), flat `0.90 s` fuel-cut delay (`0x7D600=90`) across all gears | Focus uses **massive tip-out damping** (`0xFCB16` up to **2.55 s** g1, `0xFCB96` **1.90 s**) + high warm min air (`0xFEA8E` 24–28 Nm) → notorious Focus rev hang! **Morgan halves every cell (50%)** of both tip-out maps, lowers `0xFEA8E`, and keeps **gear-0 `m_eng_fc_delay = 1` (instant)** | Focus traded Opel's lift-off jolt for heavy rev hang; Morgan's factory calibration validates halving tip-out damping + instant neutral fuel cut. |
| **Anti-stall / light-pedal 500 rpm dip** | `tq_antistall_floor` (`0d0a98`, 40 ms) filters loss with **`τ ≈ 3.4 s`** (`0x7012B=3/256`) until `< 60%` idle rpm → causes 470–510 rpm "second idle point" | Anti-stall loss PT1 is **~9× faster (`τ ≈ 0.38 s`)** — never creates a 3.4 s droop hole | Directly validates speeding up `0x7012B` on Simtec 75! |
| **Air-charge & throttle responsiveness** | Pure MAP speed-density; sluggish low-load desired-area PT1 (`166..5/256`); has an axis-lookup bug in `0c4c08` | Same Siemens implicit manifold-filling model, closed on filtered **MAF**; **fixes `0c4c08` bug**, uses much faster low-load PT1 (`253/256`), and **1.6× longer prediction lead** (`3.0–2.0 segs`) | Ford tuned the exact same Siemens air-path code to react much faster on light tip-in. |
| **Spark advance & transient retard** | 5-corner cam-blended spark maps + heavy warm transient load-step retard (`5–13°` at 800–1000 rpm, `0x76DAC`) | Single `16×12` base/opt (`+40` bias) + 4-mode VVT offset (`0b39fc`); transient retard hook `0aff98` is an **empty `rets` stub** (relies on proactive knock-control tip-in retard `0c1e72` up to `10.1°`) | Cleaner modular VVT spark offset + reactive/proactive knock path rather than static warm tip-in retard. |
| **Fuel-cut re-entry** | Jumps `0xFF → 0x40` (all cut → 7/8 firing) in 1 step on Z16XER (`0x71972`) | Monotonic 4-event skip mask (`0, 8, 10, 11, 15`) + staged overrun ramp sequencer (`0b685e–0b69bc`) | Smoother progressive re-entry with no uneven cylinder skip pattern. |
| **Torque monitors & limits** | L1 pre-limiter (`0d0ef2`) disabled; gear torque limit (`0x9249C`) all `65535`; L2 single manual pedal map (`0x7E75C`); L2 fall filter `τ = 0.225 s`; L2 idle cap flat `1216 rpm` | **L1 soft-limiter (`0da866`, `0xFF74E`) ENABLED**; 1st-gear 145 Nm torque cap (`0xFE786`) active; **L2 blends standstill & moving pedal maps**; L2 fall filter **`τ = 1.31 s` (+320 ms hold, 5.8× headroom)**; L2 idle cap tapers `1280 → 1088 rpm` vs ECT; **Brake-Throttle Override** (`0xF229B`: `1` Focus/Morgan, **`0` Caterham**!) | SIM29 has tighter steady-state L2 tolerance (`20–25` vs `75–100` low-rpm) backed by an active L1 soft-limiter, but 5.8× more L2 tip-out headroom to accommodate Focus's longer damping. |
| **Driveline anti-jerk** | Luenberger observer + 2nd-order IIR + per-gear 8×8 gains (`0d23ee`/`0d2758`) | **Exact same Siemens observer + 2nd-order IIR (`671, 2621, 636, -30966, 14695`) + per-gear 8×8 gains (`0d7168`)** | Shared control core across OEMs. |

---

## 3. Summary Verdict

**Yes — Ford SIM29 is now at full static reverse-engineering parity with Opel Simtec 75:**
- **Simtec 75 (`O758301C`):** 1,643 named functions, 99.5% cal coverage, TunerPro `.xdf`/`.json` map pack, `SUMMARY.md`, checksum tool, variant comparison.
- **Ford SIM29 (`7M51BBC`):** **1,982 named functions (98.5% high, 0 low)**, **97.3% cal coverage (395/395 proven descriptors, 0 inferred)**, **TunerPro `.xdf`/`.json` map pack (`2,808` items, Level-3 DO-NOT-EDIT segregated)**, `SUMMARY.md`, **4-checksum verifier/fixer (`sim29_cks.py`)**, and 6-variant Focus/Morgan/Caterham/MY2008.25 comparison.
- *(Only vehicle-side live logging / OBD flashing / road-tested custom tunes remain Simtec 75-only since there is no physical Ford SIM29 car attached.)*
