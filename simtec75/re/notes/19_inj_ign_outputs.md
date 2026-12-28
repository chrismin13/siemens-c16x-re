# 19 — Which outputs are the injectors, and what the staged cut patterns skip (2026-12-19)

Until 2026-12-19 the project had the two output groups of the C167 CAPCOM unit the wrong way round: CC0–CC3 were named
the coil ISRs and CC4–CC7 the injector ISRs. They are the other way round, and the names in `symbols/`, `notes/` and
`decomp/` were swapped on that date (script and full rename list in the commit). This note gives the evidence and then
describes what the staged fuel-cut patterns (`fuel_cut_pattern` `0bb0dc`) actually do, because the swap changes the
answer to the safety question raised on 2026-12-18 (`docs/ECU_SIMTEC75.md` §5b).

## 1. Evidence

| | CC0–CC3 (P2.0–P2.3, bank 0xF2F2) | CC4–CC7 (P2.4–P2.7, bank 0xF304) |
|---|---|---|
| Start angle | `0xCD22` = tooth (6° crank) at which the injection **starts**, bigger = later, from `fuel_inj_angle_calc` `0d688e` (map over rpm × quantity `0xF6B2 + 0xF6C0`) | `0xCD2E[i]` = per-cylinder spark angle, written by `ign_cyl_angle_final(_lo)` `0dbc5e`/`0dc0f0`, also read by `mon_ign_ref` and `misf_inhibit_check` |
| Time term | `F6B8 × quantity >> 12 + F6C0`. F6B8 is the injector constant also used by `fuel_inj_quantity_calc`; F6C0 is the battery dead time (map(U_batt) << 3, `sys_battery_voltage_task`, `fuel_start_prime_calc`) | `F6EC`/`F6F0` from cal `0x71E04` (10.0 ms at the lowest voltage point down to 2.34 ms) and `0x71E14` (6.13 → 0.86 ms), times `F6EA` (`ign_dwell_factor`, 0x8000 above 15.6 V else 0x9FFF): dwell against battery voltage |
| What their output feeds | open time summed in `F6E2/F6E4` → `inj_time_acc_delta` → `fuel_cons_integrate` → the fuel-used counter sent on CAN | feedback times `F6F6`/`F6FA` → `F6F4[cyl]` → `ign_coil_diag` (P0351–P0354) |
| Per-cylinder cut | `CD26.n` (`fuel_cyl_disable_mask`: misfire cut, `$AE` cylinder tests, the cylinder of a failed coil only in the spare spark mode after a cam sensor fault because `0x7049C` = 1, all four on the level-2 heavy reaction) | `FD88.0–3` (written by `ign_coil_diag`) |
| `$AE` actuator test | `diag_devctl_inj_test` `0db4aa`: 20 ms open every 100 ms (an injector click test) | `diag_devctl_ign_test` `0db33a`: 1.7 ms (`0x13E` ticks) once a second (a spark test) |
| Pin polarity | active low | active high |
| Paired mode | — | `FD8A.8` fires coil pairs from the CC31 kick (wasted spark, before cam sync) |

Each row points the same way. The two `$AE` tests settle it on their own: nobody charges a coil for 20 ms ten times a
second, and a 1.7 ms pulse once a second is a normal spark test.

## 2. The injection-skip pattern

`fuel_cut_pattern` writes the request word `v_inj_skip_req` `0xF6C2` (low 9 bits = mask, bit 15 = new pattern). The
injector ISRs check it in state 2, just before an injection starts (`0x9DFB4–0x9DFEC` in CC0, the same in CC1–CC3):

1. If `F6C2 ≠ F6E8`: if bit 15 is set, clear it in `F6C2` and restart the rotator `F6E6 = 0x80`. Either way latch
   `F6E8 = F6C2`. So a new pattern takes effect at the very next injection event, and a pattern sent with bit 15 starts
   at its first bit.
2. `r0 = F6E6`, rotate `F6E6` right by one (0x01 wraps to 0x80). The rotator is shared by all four injectors, so it
   advances once per injection event: 8 positions = 8 events = four crank revolutions = two opportunities per cylinder.
3. If `r0 & F6E8 ≠ 0`, **this injection is skipped**: the state machine goes back to idle and the pin is never driven.
   Bit 8 of the mask is never reached by the 8-position rotator.
4. Otherwise, if `CD26.n` is set the injector is cut as well. If not, `FDDE.6+n` is set and the injection runs.

The coil ISRs never read `F6C2`, `F6E8` or `CD26`, so **the spark still fires in a cylinder whose injection was
skipped**. The command suppresses that petrol injection. Residual fuel, the LPG controller's response
and combustion cannot be inferred from the ISR alone.

**The overrun fuel cut itself is this same path.** With pattern number 8 the mask comes from `0x7194A[8] = 0x0FF`, so
every injection is skipped. The staged steps only use partial masks.

### Steps, holds and the pattern number

A ramp is started by the engine state machine with `v_cut_ramp_mode` `0xCC02` = 1 (into the cut), 2 (fuel return while
coasting) or 3 (fuel return because the pedal was pressed), and `0xCC03` = 4 steps. Every step loads the word at
`0x71972 + 2·mode + 6·row` (rows 0..3; the auto-gearbox copy is at `0x7195A`) and holds it for `8 + 0x72339[mode + 3·row]`
segments. One segment is 180 °CA, one injection event, so a hold of 8 is one full turn of the 8-event pattern. After the
fourth row the ramp ends with all cylinders cut (mode 1) or none (modes 2 and 3). A zero-mask row still loads its hold. A later dispatcher call advances it.
See [note 26](26_status.md) for interruptions, phase and reversal. `0d5812` can end a return ramp early (rpm gradient ≤ cal `0x709F0`, or `0xE16C ≥ 0`), and
the state machine skips it entirely on a fast rpm fall (`FDC2.11`) or below 4 km/h in neutral.

**In practice the early end hardly ever happens** (2026-12-23, [v4 drive](../../../../traces/drives/2026-12-23_1814_v4/findings.md)). `0x709F0` is signed: −62, about −2000 rpm/s.
Pressing the clutch during a fuel cut gives about −20 to −60 per segment, so the full staging runs until rpm reaches the idle target. `FDC2.11` only looks below 992 rpm,
and the return starts at about 1200. With v4's three steps the engine gets about half the fuel while the revs are falling.

Step word = `pattern number << 12 | mask`. The mask is applied directly. The number goes to `v_cyl_cut_pattern` `0xC92F`, read by
the catalyst temperature model, `fuel_cyl_disable_mask` and `ign_coil_diag`. A nonzero number sets FD4C.1
through `fuel_cyl_disable_mask` and can inhibit anti-jerk. In all the Z16XER calibrations the number
is the *index* of the step's mask in the mask table (`0x5089` → `0x7194A[5] = 0x089`, `0x306E` → `[3] = 0x06E`, `0x4040` →
`[4] = 0x040`). That table is not ordered by bit count in the Z16XER files: `[0, 0x010, 0x069, 0x06E, 0x040, 0x089,
0x091, 0x0FE, 0x0FF]`. In the official SPS Z18XER calibration `WA58300A` (same O7583 program) it is also the number of
skipped injections, and the table runs `[0, 0x080, 0x088, 0x0A8, 0x0AA, 0x0EA, 0x0EE, 0x0FE, 0x0FF]`.

| Calibration | Into the cut (mode 1), rows 0..3 | Return while coasting (mode 2) | Return on pedal (mode 3) |
|---|---|---|---|
| Z16XER `SA58300A` (this car's stock, = the car's backup), `SD58300A`, `VA/VD/VF58301A`, `XA58301A` | none, none, `0x089` (3 of 8 skipped), `0x06E` (5 of 8), then all | `0x040` (1 of 8), then 3 × 8 events with nothing skipped | nothing: full fuel at once |
| Z18XER `WA58300A` (SPS, reference only) | none, none, none, `0x034` (3 of 8); holds 16/12/8/8 | `0x088` (2 of 8), `0x040` (1 of 8), none, none | nothing |
| custom v1 and v2 | as stock | WA's: `0x088`, `0x040` (numbers 2 and 1, WA's convention) | as stock |

With aligned 8-event rows and no interruption, v2 coasting return (about 1270 rpm, 23.6 ms per event) would skip events 1, 5 and 10 of the first 16 (about 0.38 s). Stock,
returning at about 1020–1080 rpm, would skip event 2 of the first 8 (about 0.23 s). These indices are illustrative.

## 3. What else in the ECU knows about skipped injections

- **Wall film, per cylinder.** The injector ISRs keep a film state per injector (`F6D6/F6D8/F6DA/F6DC`). On a cylinder's
  first skipped injection the state drops by `F6C4` = base fuel × `v_film_skip_fac` (0.50 warm, 1.12 at −30 °C). On each
  further skip it climbs back by `F6C8` (step map `0x719A4` over rpm) until it reaches 0. The first injection after skips
  adds `F6CC` and `state + F6C6` when that is positive, where `F6C6` = base fuel × `v_film_resume_fac` (0.10 warm, 1.88 at
  −30 °C), and the extra then decays by `F6CA` per injection (`0x71994`). Warm, a single skipped event therefore gets
  no extra fuel on the next injection, and only a long cut earns the full +10 % first-injection extra. All the factors come
  from `fuel_after_start_enrich` `0d655a` (once per ignition event, called from `0d5d02`) and are set to 0 during torque interventions. The ECU already models
  the petrol wall film for skipped injections, so the staged patterns are designed operation and not a corner case. On LPG,
  that petrol film model only changes the petrol pulse width the gas controller converts.
- **Misfire monitor.** `misf_seg_task` copies `FDDE` bits 0–3 (the injection happened) into `0xCB0A` per segment.
  `misf_inhibit_check` keeps a cylinder's bit in `0xCB05` set for its next 2 events after a skipped or cut injection and
  only evaluates misfire for cylinders whose bit is clear. **A skipped injection is never counted as a misfire** and does
  not set P0300–P0304. Crank-wheel adaptation runs only when all four bits are set, that is in a full fuel cut.
- **Torque model.** `tq_cyl_cut_eff` `0d3c70` combines two counts of enabled events into `0xE67A`. After initialization
  `0xE670` carries that fraction (0x8000 = all) into the CAN estimate at `0ab526`. On v2 `0d12a2` uses E66E for
  coordination. See [note 22](22_powertrain.md) for the distinction and startup condition. The spark path (`ign_tq_to_eff` `0bac98`)
  uses 1.0 instead while in fuel cut and for 200 passes (2 s, cal `0x70307`) afterwards. So during a staged return the
  firing cylinders are *not* given more spark advance to make up for the skipped ones, and the skipping really does lower
  the torque, which is its purpose.
- **Lambda.** Closed loop needs only 1 pass after a fuel cut (cal `0x5E8` = 1), and the staged return is not a torque
  intervention (`FD6C.12` stays clear). The oxygen sensor sees the air from the cut at every return anyway; one or two more
  skipped events add a little to that.
- **Catalyst.** The injector ISR establishes which petrol pulses are skipped. The exhaust gas composition during the transition is unmeasured.

## 4. Open points

- Writer of `F6CC` (no direct-address write found; maybe zero).
- What the coil state machine does with `F6F0` (added to the CC4 compare 0x9FFC2 after the pin goes high, state 0x0C;
  probably the instant the coil current is checked).
- Whether the LPG controller copies a missing petrol pulse (most sequential gas controllers fire a gas injector only
  when its petrol pulse arrives, but this car uses Zavoli, exact model unrecorded). The injection-side effect on gas remains open. The ECU still sees the cut count.
- The torque request follows the idle-state tip-in ramp (`0x77B0A`) at the fuel return. Its step is
  (`tq_max` − `tq_loss`) / passes per 10 ms (`0d1538`, then the rate and gap factors), so "passes" is the time to sweep
  the whole torque range, not the time for this step. With a range of very roughly 140 Nm, stock (20 passes at 800–992
  rpm, 100 from 1216 rpm in gear, 0 in neutral) spreads an 11–18 Nm return step over a few tens of ms (up to ~0.1 s
  above 1216 rpm). v2's 8 passes do it in one pass. Neither comes close to the 0.3–0.5 s shuffle period, and the u8
  limit of 255 passes caps this lever at roughly 0.2 s for an 11 Nm step. The idle P/D terms are added after this ramp
  (`tq_to_air_and_spark`), but the anti-stall floor and the idle I part are inside it, so a slow ramp has to stay above
  the rpm where stalls are caught. The full fuel-return analysis and the levers are in `docs/ECU_SIMTEC75.md` §5b
  ("Where the fuel-return step comes from").
