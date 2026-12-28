# Simtec 75 Custom Calibrations (`O758301C` + `SA58300A`, Opel Astra-H `Z16XER` Manual)

Driveability-focused, calibration-only builds for the **Siemens VDO Simtec 75** (`O758301C` program + `SA58300A` 60 KB calibration layout, 5-speed manual `Z16XER` 1.6L 115 PS), generated deterministically by [`build.py`](build.py) with automated safety verification against all ECU protection layers.

> [!WARNING]
> **DO NOT flash `v1`–`v10` (`SA58300A_custom_v1.dr` .. `SA58300A_custom_v10.dr`) onto a car with the factory 105 °C thermostat!**
>
> - **Thermostat difference:** `v1`–`v10` were calibrated for a vehicle fitted with a **96 °C mechanical / lower-opening thermostat** (Stage 1 fan ON at `99.9 °C` / OFF at `96.9 °C`, Stage 2 ON at `105.0 °C`, key-off afterrun at `105.0 °C`, map-thermostat heater forced 100% open at `105.75 °C`, A/C overheat cut at `111.9 °C`, and a 7,500 km / 6-month Oil Life System interval). Flashing `v1`–`v10` onto a stock **105 °C map-thermostat** car will cause the radiator fan to run continuously fighting a closed thermostat and over-drive the map-thermostat heater.
> - **For standard factory 105 °C thermostat cars, use [`out/SA58300A_custom_v10_stock_tstat.dr`](out/SA58300A_custom_v10_stock_tstat.dr) (`--sha 860e5bd9`)** — it has **100% of `v10`'s driveability improvements** while keeping every thermostat, fan, afterrun, overheat-cutout, oil-idle-floor, and Oil Life System byte **100% stock `SA58300A`**.
> - **Software & hardware match required:** Only for **`O758301C` / `SA58300A`-layout `Z16XER` manual** ECUs (verify with `simtec_flash status` / `backup` first — the flasher automatically checks program ID compatibility and refuses mismatches). Note also that `SA58300A` is calibrated for **MY2007 `Z16XER` without an oil-to-coolant heat exchanger** (`m_oil_cool_ect` `0x71FEE` is untouched stock); MY2008+ `Z16XER` cars fitted with the liquid-to-liquid oil cooler use `VA/VD/VF/XA58301A` oil-thermal maps.
> - **Use at your own risk:** Always take a verified backup before flashing and keep a battery charger connected (`≥12.2 V`).

---

## Which File to Use

| File | SHA-256 (prefix) | Main CRC / L2 Sum | Target Car | Cooling / Thermostat / OLS |
|---|---|---|---|---|
| **[`out/SA58300A_custom_v10_stock_tstat.dr`](out/SA58300A_custom_v10_stock_tstat.dr)** | `860e5bd9` | `0x9a66` / `0xa65b9823` | **Any stock 105 °C thermostat** `O758301C` `Z16XER` manual | **100% stock** (`S1 110.1/108.6 °C`, `S2 111.9/110.4 °C`, stock OLS) |
| [`out/SA58300A_custom_v10.dr`](out/SA58300A_custom_v10.dr) | `64efbe02` | `0x595c` / `0xa65b9823` | **96 °C thermostat** `O758301C` `Z16XER` manual | Lowered fans (`S1 99.9/96.9 °C`, `S2 105.0/102.0 °C`), afterrun, 7,500 km / 180-day OLS |
| `out/SA58300A_custom_v1..v9.dr` | *(see `DIFF_v*.md`)* | — | Historical development iterations (`96 °C` thermostat) | Superseded by `v10` / `v10_stock_tstat` |

Full byte-by-byte diffs and interactive charts for every version live alongside the binaries (`DIFF_v10_stock_tstat.md`, `compare_v10_stock_tstat.html`, `DIFF_v10.md`, `compare_v10.html`, and `CHANGES_v2..v10.md`).

---

## What Changed from Stock `SA58300A` and Why

Every change targets a specific, root-caused driveability flaw found in the `O758301C` disassembly ([`../re/SUMMARY.md`](../re/SUMMARY.md)) and validated over 10 road-tested iterations (`v1` → `v10`).

### 1. Mechanical-Health & Safety Invariants (100% Stock)
The following subsystems are **100% untouched stock `SA58300A`** (safe on 95 & 98 RON petrol as well as LPG):
- Base & optimum ignition timing maps, knock control, warm transient spark retard (`0x76DAC`)
- Intake & exhaust VVT target maps (`0x7560D`, etc.)
- Base fueling, lambda control, wall-film fueling, and rev limiter
- All 37 Level-3 external watchdog Q/A protected ranges (`L3_FORBIDDEN_RANGES`, enforced as a hard build failure)
- Both checksums (`0x73EE0` main CRC-16 and `0x73EDC` Level-2 additive ROM sum) and all Level-2 monitor mirror scalars/maps (`0x73A00–0x73ADD`, `0x7E75C` pedal ceiling)

### 2. Pedal Deadzones & Unified Mechanical-Feel Pedal Maps (`0x703F6–0x703F9`, `0x7AD00/B300/BB00/C200`)
- **Stock problem:** Stock `SA58300A` has a huge 5.7% bottom pedal deadzone (`0x703F8 = 27` ADC) and wasted top deadzone, compressing 0→100% torque into ~37% of physical pedal travel. Worse, its standstill map (`<3 km/h`, `0x7AD00`) acts like a binary idle-up governor (`0.4%` pedal → `44%` demand at `600 rpm`), while the moving map (`>7 km/h`, `0x7B300`) drops to `2–6%` demand at low RPM—making pull-aways jump to 1200 rpm then go sluggish while rolling at 2–5 km/h.
- **Change:** Halve bottom deadzones (`27 → 10` ADC on P1, `13 → 7` on P2, keeping generous margin above rest noise) and reclaim top deadzone (`707 → 748` ADC), keeping Level-2 monitor mirrors (`0x73A6A/6C`, `0x73A53/54`) in exact lockstep. Replace the 4 manual pedal maps with smooth, monotonic, dent-free curves strictly below the Level-2 ceiling (`0x7E75C`):
  - **Moving (`>9 km/h`):** Long, linear mechanical-feel curve using ~80% of pedal travel (`Sport` ~1.3× punchier, reaching full load around ~70%).
  - **Standstill (`<7 km/h`, `0.8 s` fade-out):** Calm `0.4–5.1%` 1st-gear traffic crawl near the Moving map, blending smoothly into strong launch support by `10–15%` pedal, with a clean `-5 Nm/1000 rpm` neutral taper so parked rev holding never hunts.

### 3. Load-Change Damping (`0d1538`: Tip-In, Lift-Off & Downshift Blips)
- **Stock problem:** Stock stacks pedal-position, target-rate, and torque-gap slowdown multipliers so small gentle inputs creep at `3–12%` speed, while tip-out Zone 3 (`0x7765A`) is **0 everywhere**—causing torque to slam to zero in a single 10 ms pass ("lift-off earthquake") followed by long heavy-flywheel overhang (`50–100` passes in Zone 1, `150–250` passes in idle tip-out).
- **Change:** Uniform across gears 1–5 (nothing gear-specific), shaped cleanly by RPM & pedal depth:
  - **Tip-in:** Remove rate penalty (`0x92444 = 255`), soften small-gap ripple suppression (`m_tipin_gap_fac` dip `112/255` instead of stock `15/255`), smooth RPM-shaped ramps across gears 1–5 (`8..10..8` Z1, `11..15..11` Z2, `16` Z3 Normal; quicker in Sport), and smooth pedal-depth shortening (`1.00 / 0.86 / 0.70 / 0.39×`) so downshift blips get through cleanly.
  - **Lift-off:** Non-zero `60 ms` Zone 3 (`6` passes) kills the 10 ms cliff slam, `500 ms` narrow backlash Zone 2 (`+2..-8 Nm`) cushions gear-teeth zero-crossing, and `350 ms` Zone 1 rolls cleanly into engine braking—always settling well inside Level-2's `280 ms` positive-torque hold (`L2 = 0/12`).
  - **No-gear (`g0`, clutch in / neutral):** Stock-fast tip-out (`0/0/5`, idle `0`) and crisp tip-in (`6/10/8`) so clutch-in upshifts drop revs cleanly with zero rev flare (`+5 rpm` measured) and quick blips respond immediately.

### 4. Fuel-Cut Delay & Re-Entry (`0x7D600`, `0x770F5/77073`, `0x71972`)
- **Stock problem:** Flat `0.90 s` fuel-cut delay across all gears & neutral causes upshift rev hang; low in-gear return RPM (`1024 rpm`) risks clutch-in stalls.
- **Change:** `0.60 s` in-gear fuel-cut delay (smooth lift-offs) with **`0.00 s` in `g0` (no gear / clutch in)** for crisp upshifts; uniform warm fuel-return RPM (`1216 rpm` A/C off, `1280 rpm` A/C on) across every gear; **stock 1-step `7/8` (`0x4040`) re-entry** (multi-step patterns were road-tested and proved to cause 3rd-gear coast-down oscillation).

### 5. Cold Idle, Anti-Stall & Engaged Idle-Crawl Stability
- **Stock problem:** Weak cold idle (`1000 rpm` at `0 °C`, `900` at `25 °C`), sluggish `3.4 s` anti-stall filter (`0x7012B = 3`) causing deep RPM dips before catching at `60%` target (`470 rpm`), and negative disengaged I-term wind-up down to `-1280` while coasting.
- **Change:** Higher cold idle (`1200 / 1200 / 1180 / 1080 / 900 / 780 rpm`, staying `<1216 rpm` L2 cap; **warm idle stays exact stock `780 / 850 rpm`**); faster anti-stall filter (`τ = 0.32 s`, `0x7012B = 32`) + `0.85×` (`~663 rpm`) instant catch (with matching L2 mirrors); capped disengaged negative I-term wind-up; `2×` faster subtracting engaged idle I-gain with stock positive gain (cuts 2nd-gear idle-crawl swing by `28–44%`).

### 6. Cruise Control, ESP Cylinder-Cut Masks, Alternator Filter & A/C Clutch
- **Cruise smoothing:** Ramp `m_cru_ramp_tapup_t` / `m_cru_ramp_resume_t` from `0` (eliminating tick-0 `0→73.5%` slam on Resume/Tap+), `3%/100 ms` demand slew (`0x705C6 = 983`), and `0.60×` engagement integral seed while keeping `m_cru_ff_pos` stock (zero target overshoot).
- **ESP cylinder-cut masks (`0x7194A`):** Stock Z16XER has an out-of-order mask table (`0, 1, 4, 5, 1, 3, 3, 7, 8` skipped) that actually surges torque *up* during deep ESP cuts; replaced with balanced monotonic rotating masks (`0..8` skipped, no cylinder permanently cut).
- **GM 2011 `XA58301A` fast alternator filter (`0x7054C = 6554`, `0x7054E = 328`):** Responds in `~0.1 s` instead of `3.3 s` to sudden electrical loads (fan, steering, defroster) without wasting idle fuel.
- **Clutch-friendly stop-and-go A/C:** Raises standstill (`<2 km/h`) pull-away cutout threshold from `5.1% → 40%` pedal below `992 rpm` (fewer harsh OFF→ON clutch slams and colder traffic A/C) and lowers max engagement RPM (`5920 → 3520 rpm`, cutting compressor clutch shock by `2.8×`).

### 7. Cooling Fan, Overheat Ladder & Oil Life System (`v1`–`v10` ONLY — Stock in `v10_stock_tstat`)
- **Only in `v1`–`v10` (`custom_cooling=True`):** Lowered fan thresholds (`S1 ON 99.9 / OFF 96.9 °C`, `S2 ON 105.0 / OFF 102.0 °C`), key-off fan afterrun at `105 °C` (up to `60 s`, stops `<98.25 °C`), earlier thermostat-heater force-open (`105.75 °C`), earlier A/C overheat cut (`111.9 °C`), hot oil-temp idle circulation boost (`≥130 °C` oil), and `7,500 km / 180-day` Oil Life System.
- **In `v10_stock_tstat` (`custom_cooling=False`):** **100% stock `SA58300A`** (all 45 cooling/OLS bytes untouched).

---

## Rebuilding & Flashing

```bash
# Rebuild v10 and v10_stock_tstat (runs all 25 automated safety assertions)
python3 simtec75/custom/build.py v10 v10_stock_tstat

# Dry-run flash against the simulated ECU bootloader
python3 -m simtec75.tools.simtec_flash simulate --image simtec75/custom/out/SA58300A_custom_v10_stock_tstat.dr --sha 860e5bd9

# Read-only status & backup on a real car (OP-COM USB V2 on HS-CAN)
python3 -m simtec75.tools.simtec_flash status -p /dev/ttyUSB0
python3 -m simtec75.tools.simtec_flash backup -p /dev/ttyUSB0

# Flash v10_stock_tstat (for standard 105 °C factory thermostat cars)
python3 -m simtec75.tools.simtec_flash flash -p /dev/ttyUSB0 --image simtec75/custom/out/SA58300A_custom_v10_stock_tstat.dr --sha 860e5bd9
```

See [`../docs/FLASHING.md`](../docs/FLASHING.md) for the full preflight checklist, timing, recovery procedure, and `ecu_log` reading/logging commands.
