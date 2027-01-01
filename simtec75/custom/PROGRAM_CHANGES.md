# Program-change ideas (living document)

> **Track rule:** Calibration-only files (`SA58300A_custom_v*.dr`) always run standalone on the stock `O758301C` program. Any custom program build (`p2`, future `p3`) keeps its **own independent companion calibration file** (with feature switch bytes in unused space `0x77CB0…`, blank = stock behavior), so either track can be flashed and rolled back independently.
>
> **Current state (2026-12-31):** Calibration-only **`v12`** (`7b62ae2c`) is on the car (`2026-12-30_1836_v12`); **`v13`** (`08e54624`, fixing hot-IAT spark-retard load-axis alignment, overrun fuel-cut ramp tags, GM 2010 fast-fall fuel-cut rescue, and GM 2010 Euro-4 rear-O2 cat-aging trim cutoff) is built and ready to flash on stock. **`p3`** (`O758301C_p3.BIN`, `0968c2c2`) is built and simulated on top of **`v13`** (`SA58300A_v13_p3.dr`, `18fe6f7a`; `SA58300A_v13_stock_tstat_p3.dr`, `751cd7a4`; `v12_p3` kept intact alongside; see [../program/README.md](../program/README.md)) — incorporating all `p2` features, Phase 1 (10 ms pedal, 4× fine 10-bit bottom pedal across `0..23.5%` matching stock nearest-integer rounding, Ford `C1` Damping Air Reserve paired with fast 80 ms spark-blend authority `0x70594=8192`, continuous `sc_jerk=64` zero-crossing S-curve with immediate direction-reversal reset, idle-`I` smoothly blended anti-stacking + low-RPM spark cushion with `1.0 Nm` `0x7096C=32` hysteresis, Ford `C2` hot-oil exhaust cam park routed before stock slew/PT1), Phase 2 (silky fuel-cut re-entry ramp with instant abort on neutral / steep RPM plunge `≤ -608 rpm/s` / emergency low RPM / gas touch — deliberately NOT aborting on the top-of-travel clutch switch while still clamped, coast negative-only idle-`I` freeze, fan pre-relay inrush + electrical dip load catches with `ac_on=0` by default because stock already pre-leads A/C by 700 ms + 130% inrush boost, cold-only post-start high-idle glide, KOEO oil-temp bug fix, cruise shift survival across `cru_deviation_cancel` + stalk-Cancel-only L2-safe smooth glide-off + 10 ms smoothing, one-touch clutch starter + delayed crank pre-prime, safe oil-prime with active 10 ms injector skip + flashing cluster MIL, 4 Hz rich HS-CAN telemetry `0x7F2–0x7F6` + sticky trip flight recorder, `$3D` live RAM tuning via `tools.simtec_live`, and optional OFF-by-default VVT cam lead), and MISRA-style hardening (saturating math, zero-divide guards, unconditional active-feature live-knob clamping, automatic limp-mode/L2 stand-down). Passes **48 emulator/audit/behavioral-sweep/fuzz/regression tests (with active Level-2 actual-torque checking) + 46 flasher tests + 36 Level-2 stress cases (0 faults, max `1494/1600`)**. **Never flashed yet** (awaiting bench spare ECU; generic OP-COM program flasher `tools.simtec_flash flash-program` is built and simulator-verified).

Things calibration (`SA58300A.dr`) cannot do cleanly because the logic lives in code (`O758301C.BIN`).

---

## 1. Already built & simulated in `p2` (unflashed; to rebase on `v9`+)

| # | Feature | Complaint / Goal | Where | Status & notes |
|---|---|---|---|---|
| 1 | **Idle control under a light pedal (`idle_support`)** | E5, E6, E9, light-touch rev drop | `0ce7da`, `0ce782` (adds via `E4D6`, never idle P/D!) | **Built in `p2`.** Keeps idle support alive when touching 1–5% pedal without tripping Level 2 (L2 faults on idle P/D while idle CL is off, but allows `E4D6` up to 50 Nm over estimate). |
| 2 | **Air lead (`al_up`)** | E1, E4, intake-fill lag & `v8` light-from-cut pause | `0x77CB0`… | **Built in `p2`.** Opens throttle slightly further briefly on rising air demand so torque follows in ~130 ms instead of ~250 ms; zero effect in steady cruise or idle. `v8`'s drive confirmed the ~500 ms two-stage plateau on light tip-ins out of fuel cut is physical intake-manifold vacuum fill—this is the exact fix for it. |
| 3 | **One-touch starter with clutch-in check (`clutch_start`)** | M4 (safe one-touch start) | `0ce35e`, `0ce4ae`, `0ce43a` | **Built in `p2`.** One-touch cranking stays stock in calibration-only `v8`/`v9` because stock program has no clutch check; here, flicking the key cranks only with clutch pressed, with a 3 s key-hold manual override and automatic immediate key-hold bypass if `P0704` is stored. |
| 4 | **Cruise: hold to jump in 10 km/h steps (`cruise_snap`)** | Cruise usability | `0b4bac`, `0b44de`, `0b4520` | **Built in `p2`.** Clicks stay 2 km/h; holding jumps to the next multiple of 10 km/h once per second (cal-only `v8`/`v9` use 10 km/h per click as a stopgap). Works in true ECU/GPS speed (scaled from stored `v_tyre_circ_cm` `0xC8B3`), not the cluster needle's +4–5 km/h over-read. |
| 5 | **Overheat chime & flashing lamp (`heat_and_log`)** | T2 (early overheat warning) | `0b0080`, `0b0798`, `0b087e` | **Built in `p2`.** Chimes via CIM (`0x279`) and flashes engine lamp at 109.5 °C. *(Note: the cluster's red coolant lamp was already lowered to 107/104 °C via IPC config on 2026-12-24 — see [APPLIED_MODIFICATIONS.md §11](../../../docs/APPLIED_MODIFICATIONS.md).)* |
| 6 | **Torque before radiator fan (`fan_lead`)** | E19 (fan-start idle dip) | `0b65a8`, `0b6744`, `0b674e` | **Built in `p2`.** Delays rising fan relay by 0.3 s after ECU adds fan torque (small gain: dip 66 → 55 rpm; combine with `v8`/`v9`'s fast `XA` alternator filter). |
| 7 | **Fuel pump prime on every ignition-on** | M3 | `0dfc92` | **Built in `p2`.** Runs 3 s prime even when ECU stayed awake in after-run (note: masks check-valve pressure bleed rather than fixing it). |
| 8 | **Fast 100 Hz RAM logging (`0x7F0` / `0x7F1`)** | Diagnostics | `0b0080`… | **Built in `p2`.** Broadcasts 8 even-aligned RAM words every 10 ms without polling (check bus IDs before enabling). |

---

## 2. New ideas from the `v7`–`v9` research rounds (evaluate after `v9` drive)

| # | Idea | Why calibration alone hits a wall | Where | Priority |
|---|---|---|---|---|
| 9 | **Prevent idle-`I` stacking on first pedal touch** | In `1725_v2` (18:08:45), creeping at 760 rpm wound idle integrator `I` (`D3B8`) up to `+13.5 Nm`; touching just `3.5%` pedal added pedal demand *on top* of `I`, jumping `req` from `+13.8` to `+34.0 Nm` in 0.15 s. In code, taking `max(idle_floor, pedal_req)` or smoothly fading `I` out instead of stacking eliminates that sudden "first step" surge. | `0d0a98`, `0d0bde` | **High** (re-check on `v9`) |
| 10 | **S-curve / jerk-limited shaping across zero torque** | Calibration `0d1538` only provides piecewise-linear ramp rates across `Z1/Z2/Z3` (`v8`/`v9` narrow `Z2` to `−5..+5 Nm`), leaving a sharp slope corner when entering/leaving `Z2` and when starting a very light press. A true smooth S-curve (jerk cap) across `−8..+8 Nm` would make crossing zero torque virtually invisible even on very light throttle. | `0d1538` | **High** (re-check after `p2` air lead) |
| 11 | **Smooth pedal fuel-cut exit via brief spark hand-over** | Coast-down return-to-idle stutter is already solved in `v9` by reverting `m_fc_reentry_steps` to stock 1-step `7/8`. On pedal exit from fuel cut (`mode 3`), skipping injections chops violently (`+1747 Nm/s` in C166 sim), while firing all 4 cylinders at once creates a step unless `Z1` slows it down. Briefly holding spark slightly retarded across the first ~100–150 ms of fuel restoration (blending smoothly into `E58A`) would erase any pedal-exit kick without adding lag. | `0d1ed4`, `0d0d0a`, `0bb0dc` | **Medium** (check `v9`'s crisper `Z1/Z2` + `0.60 s` delay first) |
| 12 | **Finer pedal resolution in the first 5% of travel** | `0d0814` quantizes `v_pedal_pos` to 8-bit integers (`0.39%` steps), so `0 → 1 count` is a discrete jump. Reading 10-bit ADC (`0xE43E`) or sub-count interpolation across `0–5%` would allow continuous feathering right above engine braking. | `0cddb0`, `0d0814` | **Low–Medium** (`v8`/`v9` already lowered 1-count demand to `0.9–1.1%`) |

---

## 2b. New ideas from Ford SIM29 (`1.6 Ti-VCT`) cross-ECU reverse engineering (2026-12-30)

| # | Idea | Why it matters (from `../siemens-c16x-re/compare/SIMTEC75_VS_SIM29.md`) | Where | Priority |
|---|---|---|---|---|
| 13 | **Ford-style Damping Air Reserve (`C1`)** | In SIM29 `0d94aa`, whenever load-change damping is ramping torque up, Ford injects up to `+15 Nm` (`0xFE382` → `0xD3D6`) into the **existing torque-reserve coordinator**: the throttle opens early to pre-fill the intake manifold while spark absorbs the excess air so actual torque follows the exact smooth damped ramp with zero clunk. Factory-grade replacement/upgrade for `p2`'s `al_up` air lead. | `0d1538`, `0d1ed4` | **High** (evaluate for `p2`/`p3` rebase; fully testable in `simtec_emu` `AirLoop`/`GearLoop`) |
| 14 | **Hot-oil exhaust cam park protection (`C2`)** | In SIM29 `0bd476` (`0xFDB0C`), Ford parks the exhaust cam phaser whenever modelled oil temp exceeds `106 °C` at `≤ 1400 rpm` (or `135 °C` at any RPM) to protect the phaser when hot, thin oil + low RPM mean minimal oil pressure. Especially relevant for this MY2007 `Z16XER`, which has no oil-to-coolant heat exchanger. | `0c0ec2`, `0c15e0` | **Medium** (summer longevity protection for `p2`/`p3`) |

*(Calibration-only `v12` candidates to test after the `v11` 95 RON drive — not program edits: **Rolling idle floor** `0x7D038`/`0x74484` [`820 rpm @ 10 km/h`, `840 rpm @ 15+ km/h`, `0x7029B = 4`], already verified in `calsim check` vs `v11` with 0 regressions and `-120 ms` Normal / `-60 ms` Sport faster light tip-ins; and optional **low-RPM warm exhaust VVT** `0x7560D` trim strictly in `512–1248 rpm` pending `v11` 95 RON knock & `cam_ex_deg` logs. B1 `0x73147` PT1 and B2 `0x705A8` fast fade-in were tested and ruled out.)*

---

## 3. Open / future program ideas (revisit when time allows)

- **Radiator-outlet coolant sensor (`B39B` / `0xCB5C`) secondary overheat & low-coolant fail-safe (future `p4` / telemetry idea):**
  - *Stock gap:* In factory Simtec 75 software, **only** the main high-mounted engine-outlet coolant sensor (`B39A`, thermostat housing) drives the cluster coolant gauge/lamp (`0x510`), direct coolant fan stages, and `p3`'s overheat chime. The lower radiator-outlet sensor (`B39B`) is only used for the cold-start stuck-open thermostat rationality test (`0a9d5c`), an electric thermostat heater upper cutoff (`112.5 °C`, `0a9b12`), and holding back thermostat-error fan requests when the radiator is cold (`m_fan_thst_diff`).
  - *Idea A — Secondary overheat backup:* Trigger the overheat warning/chime and force fan stage 2 if radiator-outlet temperature itself ever exceeds a high threshold (e.g. `103–105 °C` on a 96 °C mechanical thermostat car), even if the main engine sensor sits in steam/air or reads low.
  - *Idea B — Low-coolant / air-pocket / lost-circulation backup (to the expansion-tank float switch):* Because `B39A` sits high in the thermostat housing and `B39B` sits low at the radiator bottom outlet, serious coolant loss or stalled circulation produces an unmistakable split: either the head spikes hot while the radiator outlet stays cold (sustained `ΔT > 35–45 °C` once hot), or the dry high sensor stalls/drops while load and modeled oil temperature (`0xCB19`) keep climbing.
  - *Idea C — Live cooling health & thermostat monitor (`ecudash` / telemetry):* First log both `v_ect` (`0xCB55`) and `v_ect2` (`0xCB5C`) across normal city traffic and highway drives to record this car's exact healthy `ΔT` and thermostat crack-open curve before choosing fail-safe thresholds (zero risk, also catches a dying thermostat or silted radiator early).
- **Wheel-speed-based driveline shake damping:** Standard ECU anti-jerk (`0d23ee`) only sees engine RPM and can only retard spark (never advance past base spark), which our C166 `DriveLoop` test confirmed barely affects low-speed 2nd-gear ringing (`0.55` vs `0.54 m/s²`). Measuring wheel-vs-engine speed twist directly from ABS CAN (`0x140`/`0x280`/`0x290`/`0x383`) is theoretically cleaner, **but** needs one short `--wheels` recording first to check frame rate and resolution (<0.1 km/h at ≥50 Hz).
- **Anti-jerk while idle control is on (`0d2758`):** Hard-coded off whenever `FD4E.2` is set. Low priority because idle D (`0xD3B6`) already acts on spark and anti-jerk has the same retard-only authority limit.
- **Clutch switch immediate gear-0 (`0x7048C`):** Needs care because the clutch switch trips near the top of pedal travel (resting a foot on the pedal would drop gear to 0 prematurely, see `v6` findings).

---

## 4. Rejected / Do not build

- **Anything that adds extra A/C compressor cycles:** Rejected by owner (clutch wear + already marginal cooling).
- **Separate persistent fuel trims for LPG:** Requires modifying adaptation flash layout (`nvm_store_all`, `0df7d4`) next to immobilizer & odometer data; petrol barely runs warm enough to learn anyway. Fix the intake air leak first, and only revisit if warm petrol vs LPG STFT gap exceeds ~5% afterwards.
- **Reducing warm transient spark retard (`0x76DAC`):** Keep 100% stock for 95 RON light-knock safety. *(Re-evaluated 2026-12-30 for **low-RPM warm exhaust VVT `0x7560D`**: Ford SIM29 keeps `800–1250 rpm` exhaust retard near park while Opel slams `38–39°`, and Opel's 4-corner spark model `0ba6f6` automatically pulls `10–25°` less advance when exhaust moves toward park. Still keep `0x7560D` stock until `v11`'s 95 RON knock + `cam_ex_deg` road data is reviewed, because `simtec_emu` has no combustion-knock or dynamic VVT EGR model.)*
- **Patching the anti-stall upward-crossing "tooth" (`0d0a98` at `0.85×` / `663 rpm`):** Harmless `+2–3 Nm` bump that rarely triggers (0/23 starts on `v8` dropped below `751 rpm`), and sits right next to Level-2 anti-stall mirror checks; not worth patching. *(Note: Ford-style 10 ms pedal sampling `0ce720` was initially considered low-priority on its own, then later implemented cleanly in `p3` as `p10_on` alongside 4× fine pedal interpolation and 10 ms cruise smoothing while preserving exact 20 ms blend/filter timing.)*

---

## Practical notes before flashing any program change

- Flashing the 384 KB program sector is longer and higher-risk than calibration-only flashes; **always bench-test on the spare Simtec 75 ECU first** ([SIMTEC75_BENCH.md](../../../docs/SIMTEC75_BENCH.md)) and run the read-only `python3 -m tools.ecu_log program-room` check on the car beforehand.
- Free flash space: 29.5 KB of unused `0xFF` at `0xE0C98–0xE7FFF`.
- Update program CRC at `0x90010` (`tools.simtec_cks fix`), and **never** modify Level-2 monitor code/tables (`0xA3000–0xA88B3`, `0x9099C–0x90A5D`) or Level-3 Q/A ranges.
