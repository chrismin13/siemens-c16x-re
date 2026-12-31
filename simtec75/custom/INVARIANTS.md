# Simtec 75 Calibration Invariants & Lessons Learned (`Z16XER` / `SA58300A`)

Read this before designing or editing any calibration (`v10+`) or program change. Current on-car calibration: **`v12`** (`7b62ae2c`, since 2026-12-30 18:35 EET, rolling idle + low-RPM warm exhaust VVT verified on `2026-12-30_1836_v12`, see [CHANGES_v12.md](CHANGES_v12.md)). Historical files (`CHANGES_v1..v9.md`, `DIFF_v1..v9.md`, `v5_study/`, `v6_study/`, `scorecard.py`) are kept for reference links only.

## 1. Non-negotiable hardware, fuel & safety invariants

- **Base strictly on Z16XER files (`SA58300A` + SPS Z16XER cals).** Never blind-copy values from Z18XER (`WA58300A` or `forum_z18_o7581/` — always call the latter "the forum dump", never "the donor"). Every edit must come from firmware disassembly or this car's own drive logs.
- **95 RON petrol & LPG safety:** The owner hears light metallic clicking under heavy low/mid-rpm load on 95 RON that disappears on 98 RON. Confirmed on 2026-12-30 (`2026-12-30_0238_v10`, 27 L fresh 95 RON vs. LPG): 426 knock samples across all 4 cylinders (`55.5%` of high load, peak `4.12°`, 21/240 learned cells strictly in `1152–2912 rpm`, `87.6%` steady load, `0` new dynamic knock on LPG). Road-verified solved in **`v11`** (`2026-12-30_1733_v11`: **`0/1,947` knock samples, `0/240` learned cells** at `+12 °C` warmer IAT). **Strictly never advance timing anywhere.** Keep **optimum spark maps (`m_ign_opt_*`, L2 ref), knock detection thresholds & `-12°` max retard, warm transient spark retard (`0x76DAC`), exhaust VVT `≥1504 rpm` + idle/cold/intake VVT, fueling, and rev limiter 100% stock**. Low-RPM warm exhaust VVT (`0x7560D`, `512–1248 rpm` only, moving strictly toward park) may be trimmed only when verified via `calsim vvt` that `0ba6f6` 4-corner base spark auto-retards across all loaded cells and `idle`/`KTEO` stay unchanged (see `CHANGES_v12.md`).
- **No oil-to-coolant heat exchanger (MY2007 `Z16XER`):** This car has no liquid-to-liquid oil cooler (added MY2008+ on `Z16XER` and on `Z18XER`). GM calibrated `m_oil_cool_ect` (`0x71FEE`) 3–7× weaker in `SA58300A`/`SD58300A` than in `VA/VD/VF/XA58301A` and `WA58300A`. Keep all oil thermal model maps untouched.
- **No extra A/C compressor cycles:** Clutch wear and weak cooling (owner, 2026-12-22). Keep stop-and-go pull-away thresholds high (`40%` below `992 rpm`, `15 km/h` end speed) and max engagement RPM lowered (`3520 rpm`).
- **Nothing gear-specific across gears 1–5:** Size shared values for the worst gear and shape by RPM or torque. **Only agreed exception** (2026-12-24 / 2026-12-26): stock-fast no-gear (`g0`) ramps and `m_fc_delay[g0]=0` while the ECU sees no gear (crisper stabs and clean clutch-in upshifts without altering gears 1–5).
- **One-touch starter stays stock on calibration-only builds:** Stock firmware has no clutch-in check; one-touch cranking belongs strictly in the custom program (`p2` `clutch_start`, which has a `P0704` immediate bypass + 3 s key-hold override).
- **Level-2 & Level-3 safety:** Never touch `L3_FORBIDDEN_RANGES` in `build.py`; always keep Level-2 mirrors (`c_mon_app1/2_*`, `c_mon_antistall_*`) in sync; verify `simtec_flash simulate` and `L2 = 0/12`. Near idle in custom programs, add torque into `0xE4D6` (least torque), **never** into idle P/D (Level 2 faults on that).
- **Car-side OP-COM safety:** Never send `$AE 6E` to the car ECU (resets immobiliser); never risk a wrong Car Pass on `$AE 60` / `0x488 $3B 6C`.

## 2. Proven regressions — never repeat these

| Mistake (version) | Symptom on the car | Root cause & rule going forward |
|---|---|---|
| Slowing `c_ignpath_blend_dn_flare` (`0x70596 = 13107`) + slow `g0` tip-out / `m_fc_delay[g0]=60` (`v3`–`v8`) | Upshift rev flare (`+29 rpm`, `273 ms` hang) | Keep `0x70596 = 65535` (stock 10 ms), `g0` tip-out stock-fast (`0/0/5`, idle `0`), and `m_fc_delay[g0] = 0`. Gears 1–5 keep `v8`'s silky `6 / 50 / 35` + `0.60 s`. *(Measured on `v9`: flare `+5 rpm`, hang `165 ms`, shake `6.5 rpm`.)* |
| 3-step coasting fuel-cut re-entry `m_fc_reentry_steps` (`0x2069/0x5089/0x4040`, `v4`–`v8`) | 3rd-gear return-to-idle stutter & oscillation (`21.1 rpm` SD, *"part of the engine starts"*) | Phase alignment between the 3 masks drops torque back to full cut (`-21 Nm`) twice before slamming `+9.5 Nm`. Keep **stock 1-step `7/8` (`0x4040 / 0x0000 / 0x0000`)**. |
| Steep low-RPM hump in Moving pedal map + flat `m_tip_gap_factor = 255` + `11/13 km/h` reserve (`v6`/`v7`) | Steady-foot 10–30 km/h shake doubled (`5.85 → 11.9 rpm`), parked rev wander (`14–20 Nm` target swing), 2nd-gear slowing bump (`13.8 Nm`) | Keep Moving map (`>9 km/h`) long and linear, separate from Standstill governor (`<7 km/h`, `0.8 s` fade-out); keep `m_tip_gap_factor` gentle dip (`112/255`). |
| Slow anti-stall filter `c_antistall_filt_k = 14` (`τ = 0.72 s`, `v7`) | Standstill *"first big jump then revs drop back down"* | Held anti-stall floor near `0 Nm` for ~1 s then sank to `-20 Nm`. Keep **`c_antistall_filt_k = 32`** (`τ = 0.32 s`, with L2 mirror) + `0.85×` (`663 rpm`) instant catch. |
| Rising/flat neutral torque curve at low pedal (`v1`–`v5`) | Undrivable parked rev swing / two resting speeds (`parked.spread > 150 rpm`) | Standstill pedal map must taper with RPM (`-5 Nm/1000 rpm` or steeper) so neutral RPM self-regulates cleanly (`parked.spread < 150`, `neutral_hold.py` clean). |
| Halving `m_cru_ff_pos` or cutting `c_cru_demand_rate` below `3%/100 ms` (`655`) | `+1.4 km/h` cruise arrival overshoot; extra `1.3 km/h` steep-hill dip & `+0.6 km/h` crest overshoot | Keep **`m_cru_ff_pos` stock**; smooth cruise via `m_cru_ramp_tapup_t`/`m_cru_ramp_resume_t` starting from `0`, `c_cru_demand_rate = 983` (`3%/100 ms`), and uniform `0.60×` `m_cru_i_init_man`. |
| Unordered stock `m_fc_cyl_masks` (`0x7194A`) or Z18XER `0xAA` | Stock jumps UP from `4/8` to `7/8` firing during deep ESP cuts (`+9 Nm` surge); `0xAA` cuts cyls 1 & 4 permanently | Keep balanced monotonic rotating masks `[0, 0x10, 0x42, 0x92, 0x69, 0x6E, 0xBD, 0xFE, 0xFF]` (`0..8` skipped). Leave ESP CAN interface (`0d293c`) 100% stock. |
| `+25%` idle spark reserve (`0x7DB62`, `v1`–`v7`) | Cost ~10–12% extra warm idle fuel for only ~7–9 rpm extra load cushion | Keep `0x7DB62`/`0x780FA` stock; GM 2011 `XA58301A` fast alternator filter (`0x7054C=6554`, `0x7054E=328`) handles electrical dips faster and free. |
| Trying to speed up cold warm-up via spark retard or enrichment | Extra exhaust-valve/cat heat (bad on LPG) or bore wash for `<0.3 kW` gain | Keep bumped cold idle (`[1200,1200,1180,1080,900,780]` — net positive, stock warm `780 rpm`). Biggest real factor on cold drives is the cabin heater core (`3.5–5.5 kW` starting at ~50 °C). |
| Steep bottom `0–5%` in Standstill pedal map `0x7AD00` (`34%` at 5.1% / 800 rpm vs `13.6%` Moving) + `7 km/h` window (`v8`/`v9`) | 1st-gear traffic crawl (`5–7 km/h`) gives `+36 Nm` at 5% pedal (*"minimum gas too much"*, jumping between idle and power) | Soften `0x7AD00` at `0.4–5.1%` pedal / `800–1000 rpm` in `v10` while keeping `10–25%` launches and neutral RPM taper intact. |
| Petrol feeling rougher than LPG on the same calibration (`v9` drive: `16.4` vs `11.4 rpm` lift-off shuffle) | Petrol `STFT` swings `-15.9%..+3.2%` across every transient | Root cause is LPG-learned `LTFT = +11.25%` (Zavoli LPG map ~10% leaner than petrol), NOT torque maps. Fix LPG fuel multiplier / intake leak at the source. |

## 3. What `calsim` judges — and what it CANNOT judge

- **Always run before flashing:** `python3 -m tools.calsim check vNEW --against vON_THE_CAR` (Normal and `--sport`), `python3 -m tools.simtec_flash simulate --image ...`, and `python3 -m tools.simtec_mappack explain-check`.
- **If the simulator disagrees with the owner, the simulator is wrong.** Log every drive (`calsim add`, `calsim road`, `calsim shake`) and every owner quote (`tools/calsim/feedback.json` + `docs/OWNER_COMPLAINTS.md`).
- **What simulation does NOT predict:**
  1. **Steady-foot low-speed shake:** Never rank calibrations by driveline jerk; measure real drives with `python3 -m tools.calsim shake`.
  2. **Pedal % offset in `simtec_emu`:** `simtec_emu` pedal % reads ~13% higher than the car on `v1+` (~24% on stock) — see [docs/CALSIM.md](../../../docs/CALSIM.md#pedal-percent-in-simtec_emu).
  3. **ECU torque over-estimation:** The ECU's own torque figure reads up to `8 Nm` high when the exhaust cam is retarded — always check neutral holds with `calsim hold` (resting speeds) **and** `v5_study/neutral_hold.py` (swing).
  4. **No-gear (`g0`) vs clutch switch:** "No gear" is not the same as clutch pressed, and the clutch switch clicks ~80 ms before physical plate separation (trips near top of travel). Always use `GearLoop` when `g0` matters.

## 4. Calibration-only vs Custom Program (`p3`) boundary

Do **not** keep tweaking calibration ramps to solve physics limits that require the custom program track ([PROGRAM_CHANGES.md](PROGRAM_CHANGES.md), [program/README.md](../program/README.md)):
- **~500 ms two-stage pause on light tip-in out of fuel cut** → Ford-style Damping Air Reserve (`p3` `dr_on`; optional `al_up`).
- **Idle control under a light pedal** → `p3` light-pedal idle support (into `0xE4D6`, never idle P/D) + anti-stacking + low-RPM spark cushion.
- **One-touch starter with clutch check, delayed crank pre-prime, safe oil-prime with flashing cluster MIL** → `p3` `clutch_start`.
- **Cruise shift survival, smooth stalk Cancel, 10 ms smoothing, hold-to-jump tens, overheat chime, fan-lead + inrush/load catches, cold-only high-idle glide, KOEO oil fix, rich telemetry, `$3D` live RAM tuning** → `p3`.

## 5. Custom Program Defensive Coding & Verification Rules (Mandatory for all `p3+` edits)

Every custom program change (`ecu/simtec75/program/patches.py`) must follow Siemens/MISRA-style defensive rules and pass all automated checks before being built or flashed:

1. **Defensive C166 coding discipline:**
   - **Zero odd-address word memory ops** (C167 traps immediately on odd word access); even-mask any indirect/RAM-sourced word pointer.
   - **No silent arithmetic wrap-around or divide-by-zero:** use Siemens's saturating helpers (`mul_shr_sat`, `add_sat_*`, `sub_sat_*`) wherever inputs can overflow 16 bits, clamp every intermediate & live-tunable knob in `pub_lv_clamp`, and guard every `divu` against a `0` divisor.
   - **Strictly bounded loops & fixed stack:** no unbounded loops, no recursion, no dynamic memory; keep added stack usage tiny (`<= +24 B` user, `<= +16 B` system).
   - **Automatic fail-safe stand-down:** every custom driveability/torque/air/cam patch must stand down immediately to 100% stock whenever throttle limp mode (`v_thr_limp_level 0xC804 != 0`) or a Level-2 safety reaction (`0xFD20.11 == 1`) is active.
   - **No ISR data races:** never temporarily swap any stock variable read by a hardware interrupt; verify against `re/decomp` ISRs before adding any swap hook.
   - **Never touch protected or recovery regions:** zero bytes changed in boot block (`0x000000–0x003FFF`), `sys_main`/scheduler/watchdog, CAN/ISO-TP driver, `$27`/`$28`/`$A5` reprogramming path, or Level-2 monitor (`0xA3000–0xA88B5`, `0x9099C–0x90A5F`).
2. **Mandatory automated verification suite (`lint.py` + `coverage.py` + `tools.simtec_emu.test_emu` + `simulate_idle.py`):**
   - **Build-time static safety linter (`ecu/simtec75/program/lint.py`, runs automatically inside `build.py` and `test_emu.py`):** enforces zero odd-address word ops, per-patch stock RAM write allow-list, zero-divisor guards on every `divu`, strictly bounded CFG loops, zero recursion, static `push`/`pop` stack balance on every path to `rets`, protected-region keep-out, and calibration slot alignment/non-overlap.
   - **Instruction & conditional-branch coverage (`python3 ecu/simtec75/program/coverage.py`):** runs the full `test_emu` suite with `c166.c` execution/branch tracking (zero ECU overhead) to audit covered instructions and both-ways conditional branches across every patch.
   - **Every hook entry point** must be covered by `test_all_hooks_preserve_callee_saved_registers_and_stacks` (both switches ON and OFF, verifying exact `r6–r9`, user stack `r0`, and system stack `SP` preservation) and `test_3d_off_preserves_r4_r5_and_no_odd_word_accesses`.
   - **Bit-exact switched-off equivalence:** `test_switched_off_is_stock` + `test_whole_torque_path_switched_off_is_stock` must pass with zero RAM diff outside `0xD780–0xD7FF`.
   - **OBD recovery door & limp stand-down:** `test_obd_reprogramming_path_and_3d_security_on_p3` and `test_fail_safe_limp_mode_stand_down` must pass.
   - **Extreme live-tuning fuzz & Level-2 stress:** `test_extreme_live_tuning_fuzz_and_state_recovery` (`all 0x00/0xFF/0x01/random` via `$3D` -> zero traps, unconditional upper **and** lower clamps for active features so `0xFF`/`0xFFFF` cannot bypass ceilings, zero L2 faults, zero stuck flags) and all 36 `simulate_idle.py stress` scenarios (`0 faults`, with `EngineLoop` setting `0xFDDE = 0x000F` so Level-2 `mon_tq_actual` is active across every run).
   - **Variant-specific thermal thresholds:** `program/build.py` must match overheat warning (`oh_hi`/`oh_lo`) and hot-oil cam park (`op_lo`) to each base calibration's thermostat/fan stages (`check_overheat=True` enforces `oh_hi > fan stage 2`).
   - **Full-range behavioral & boundary sweeps (`test_behavioral_sweeps_and_oracles`, `test_fine_pedal_4x_resolution_and_soft_zero_exit`):** never rely on 2–3 spot samples alone; sweep every numeric patch across its full raw input range and past every cutoff boundary against an independent Python oracle (verifying monotonicity, zero collapsed steps, smooth cutoff hand-off, and verifying any mirrored factory math directly against `re/decomp/` for rounding vs truncation).
3. **Real-car rollout safety (always on spare ECU first):**
   - Always test program flasher & new program on the **bench spare ECU** first while keeping the original married ECU untouched as physical rollback.
   - Run read-only `program-room`, `rehearse`, and `preflight` before flashing; flash new program with **all switches OFF** (`v12`) first to confirm clean boot + OBD comms, then enable switches via calibration flash (`SA58300A_v12_p3.dr`).
