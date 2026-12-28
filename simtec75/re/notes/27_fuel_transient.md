# 27 — Transient fuelling and fuel quantity (gap package W1)

Symbols: [22_fuel_transient.tsv](../symbols/22_fuel_transient.tsv). Read-only work; nothing was flashed. Values are
stock `SA58300A`. **v2 is byte-identical to stock in every item listed here** (it changes what moves the air charge:
pedal maps, damping ramps, fuel-cut delay and return staging).

## 1. What the package covers

| group | functions |
|---|---|
| transient (wall-film) compensation | 0d4786, 0d4738, 0d477c, 0d4c70, 0d4712 |
| quantity | 0aac5e base, 0d5f32 final, 0da504 ratio, 0d688e angle, 0b67f2 consumption |
| start / warm-up / protection | 0d5dac, 0d5d62, 0d655a, 0d636c |
| cold-start adaptation | 0aacc2–0ab3f8, 0cf840–0cf8a6 |
| **not fuel** | 0ab48c, 0ab492: cranking throttle setpoint |

**Units (verified):** fuel quantities (`0xCC74`, `0xF6B2`, `0xE6B4`, `0xF6C0`) are injector timer ticks of
**5.333 µs**: the injector ISR adds them to T1 (fcpu/128) times, and DPID `0x16` byte 2 = `0xCC74 × 0xDA7 >> 16` is
exactly 0.1 ms per count. So minimum quantity 188 = 1.00 ms, warm idle base about 280 = 1.5 ms, full load about
1880 = 10 ms. Dead time is added on top.

## 2. How the transient compensation works

The coordinator's reading is **confirmed** from [0d4786](../decomp/0d4786.c), with three refinements: the coolant maps
are rpm × coolant (not coolant alone), the two thresholds on the output are dead bands, and there is also an input
threshold and a direction flag that matter.

Task 0x18 (`0d4786`) and task 0x0B (`0d5f32` `fuel_inj_quantity_calc`) both run once per ignition segment (180° crank)
on segment Q1. (Queue order between 0x18 and 0x0B is not confirmed in `notes/02_sys.md`; if 0x18 runs first, it acts
on the same segment.)

1. `0x0D478A` calls `fuel_base_quantity`: the base `0xCC74` from the predicted air charge `0xD6DE` and rpm.
2. `0x0D47EA–0x0D482C`: `step = base − previous base` (`lib_sub_u16_sat_s16` at `0x0A4E66` = `r12 − r13`). If
   `|step| < 0xE6D4` (map `0x71E94`: 8/7/6/**4** ticks at −30/0/60/90 °C) the step is 0, else `step/8` truncated
   toward zero, so **|step| < 8 ticks does nothing even warm**. Direction flag `0xFD78.0` = **1** for rising *or
   below threshold* (`r8 >= 0`, `0x0D4818`), **0** only on a segment where the base is falling (`r8 < 0`, `0x0D4826`).
3. `0x0D4830–0x0D49A0`: all four `jnb 0xfd78.0x0` branches jump to the **falling** maps when `0xFD78.0 == 0` and fall
   through to the **rising/steady** maps when `0xFD78.0 == 1`. Each input is
   `step/8 × film(rpm, coolant) / 2 × load(rpm, load) / 128`:

   | part | rising / steady (`FD78.0 = 1`): coolant / load | falling (`FD78.0 = 0`): coolant / load |
   |---|---|---|
   | fast (`0xE6B8`) | `0x737AF` / `0x73657` | `0x7372F` / `0x735D7` |
   | slow (`0xE6BA`) | `0x737EF` / `0x73697` | `0x7376F` / `0x73617` |

   *(Verified from disassembly `0x0D4830–0x0D49A0`.)*
4. `0x0D49A4`: in overrun (`FDBE.4`) only 236/256 (`0x701B4`) of the slow input stays slow and the rest moves to the
   fast part; in fuel cut (`FDBE.5`) 255/256 (`0x701B5`).
5. `0x0D49F6–0x0D4B0E`: each input ×8 goes through its own PT1 (`lib_pt1_hl32`, `0x0A43D6`, coefficient =
   `value × 128 / 65536 = value / 512` per segment). Fast: `0x735BE` = 133–199 (128 at ≥4000 rpm) rising/steady,
   `0x735AE` = 255 (half per segment) falling. Slow: `0x735C6` = 16–5 (32 segments at ≤992 rpm, 64 at 2016)
   rising/steady, `0x735B6` = 13–5 falling. The falling coefficients apply only while the base is still falling; once
   it stops, the decay uses the rising/steady ones.
6. `0x0D4A6A–0x0D4B62`: each PT1 output below its dead band (`0x71E9C` fast 5–32 ticks, `0x71EF6` slow 4–28, vs base)
   counts as 0; the sum is `0xE6CC`.
7. `0x0D4B66–0x0D4C6A`: `0xE6B4 = sum`. Then, all start-related:
   - adaptation factor `0xE6D0` (only if `FD22.7`, cold): weight map `0x73225` is all zero, so always 1.0;
   - positive values are multiplied by `1 + gain` while `0xE6CE` > 0 (1000 segments after start,
     `0x73305` × `0x7382F`: about ×1.16 warm restart, ×1.38 at −30 °C, falling to ×1.0);
   - for the first 255 segments after stop/init a negative sum is replaced by 0 (`0xCBC9` decremented by `0xFF1E`).
   The `0xD1D4` term is dead: `misf_warmup_blend` latches `0xD1D4 = 0` (cal `0x70371` = 0) and `0x736D7` is zero.

Reset only at engine stop ([0d4738](../decomp/0d4738.c)) and while stopped/cranking. **Nothing resets or blocks it in
idle, part load, overrun or fuel cut.**

`0d5f32` adds it last-but-three (`0x0D6224`): `((base × lambda) + additive trim) × after-start + 0xE6B4 − purge`,
then × injector pressure correction (`0xE700`), floor 188 ticks (`0x707C6`). It is not scaled by the lambda trims.
`0da504` (`0x0DA520`) subtracts `0xE6B4` back out of the denominator when forming `0xCC0D`, which is
`(base × LTFT + additive) / (F6B2/E700 + purge − E6B4)` (an air/fuel / lambda ratio, higher = leaner), so the
commanded ratio used by diagnostics does not see the transient term.

## 3. Sizes and durations (warm, 90 °C)

Total extra ticks for a base change Δ is about `G × Δ`, `G = film × load / 256` (using the verified `FD78.0` polarity,
clamped to the top coolant breakpoint 84.75 °C):

| | 992 rpm | 1216 rpm | 2016 rpm |
|---|---|---|---|
| fast, rising (`0x73657`/`0x737AF`) | 0.20–0.41 | 0.30–0.41 | 0.96–1.34 |
| slow, rising (`0x73697`/`0x737EF`) | 1.50–2.70 | 2.50–3.77 | 6.67–8.59 |
| fast, falling (`0x735D7`/`0x7372F`) | 0.88–2.35 | 0.75–2.02 | 0.75–1.62 |
| slow, falling (`0x73617`/`0x7376F`) | 2.41–4.00 | 3.31–5.50 | 2.71–3.59 |

(ranges over the load axis; "extra ticks summed over all following injections per tick of base change".)

An integer-exact replica of the code on the stock maps (ramp in base fuel over the stated time, then held):

| change in base | rpm | ramp | peak correction | lasts |
|---|---|---|---|---|
| 1.6 → 4.8 ms | 800 | 0.15 s | +0.16 ms (+3 %) | 0.52 s |
| 1.6 → 4.8 ms | 1200 | 0.10 s / 0.30 s | +0.37 ms (+8 %) / +0.19 ms (+4 %) | 0.70–0.72 s |
| 1.6 → 4.8 ms | 2000 | 0.06 s / 0.18 s | +0.91 ms (+19 %) / +0.54 ms (+11 %) | 1.09–1.12 s |
| 1.6 → 3.2 ms | 1200 | 0.30 s | **0** | — |
| 1.6 → 4.8 ms | 1200 | 1.0–3.0 s | **0** | — |
| 4.8 → 1.6 ms | 1200 | 0.30 s | −0.55 ms (−30 %) | 2.03 s |
| 4.8 → 1.6 ms | 2000 | 0.18 s | −0.48 ms (−26 %) | 1.77 s |
| 8.0 → 1.3 ms | 2000 | 0.18 s | −1.07 ms (−44 %, hits 1.0 ms floor) | 2.83 s |

So it is **strongly non-linear and asymmetric**: warm rising tip-ins are modest at 800–1200 rpm (+3 to +8 % for
0.5–0.7 s, growing to +19 % for 1.1 s at 2000 rpm because `0x737EF` rises sharply between 1216 and 2016 rpm), while
warm falling lift-offs are **much larger and longer** (−26 to −44 % for 1.8–2.8 s). A gentle ramp (base rising less
than about 8 ticks = 0.043 ms per segment, about 1.7 ms/s at 1200 rpm, or even 1.6→4.8 ms over 1.0 s) gets **zero**.
Near the threshold the `/8` truncation makes the response lumpy.

**Fuel-cut return:** nothing is computed specially. In the cut the value is still calculated but no injection happens;
whatever is left of the (negative) slow state applies to the first injections back and decays within 1–2 s. A separate
per-cylinder film model in the injector ISRs handles skipped injections (`0xF6C4/C6`, [note 19](19_inj_ign_outputs.md)).

## 4. Visibility in logs

- DPID `0x04` byte 2 bit 4 = `0xE6B4 > 0`; DPID `0x16` byte 2 = base fuel. In the **2026-12-07 DPID logs** (stock
  calibration) the bit follows rising base fuel: of 30 rises ≥ 0.5 ms between samples (8/11 in `revdrop.log`, 17/19 in
  `revdrop2.log`), 25 had the bit set within 3 samples. Across all samples of the two rev-drop logs it is set in
  23.9–27.7 % of rising samples against 2.0–5.3 % of steady or falling ones. That confirms the mechanism on this car
  (parked revving, not driving).
- The **19 December drives recorded neither `0xE6B4` nor `0xCC74`** (passive frames and other `$23` reads only).
- **Estimate only:** base fuel was reconstructed from the 0x120 torque estimate with a fit on the 2026-12-07 data
  (`base [0.1 ms] = 27.9 + 0.672 × Nm − 5.4 × rpm/1000`, R² 0.96, rmse 0.5 ms) and fed to the verified-polarity
  replica. Spark retard lowers the estimate without lowering air, so treat these as order of magnitude:

| 17:25 drive event | correction (estimate, −0.2..+1.6 s window) | cut flag |
|---|---|---|
| 17:50:05.2 lift | min −0.55 ms (−10 %) | 48/176 |
| 17:59:12.5 lift | min −0.23 ms (−23 %) | 0/88 |
| 17:59:26.9 lift | min −0.18 ms (−11 %) | 0/63 |
| 18:03:26.99 repeated reversal | min −0.70 ms (−20 %) | 0/84 |
| 18:09:12.3 release before first marked shock | min −0.38 ms (−22 %), max +0.00 ms | 0/85 |
| 18:12:40.6 lift | min −0.05 ms (−4 %) | 87/143 |
| 18:15:35.7 second marked shock | min −0.53 ms (−26 %), max +0.00 ms | 0/61 |
| 18:22:01.6 lift | min −0.21 ms (−21 %) | 0/87 |
| 18:24:18.5 liked strong push | max +0.91 ms (+10 %) | 0/147 |
| 18:24:53.0 liked strong push | max +1.10 ms (+13 %) | 0/122 |

  Whole 17:25 drive, 800–2000 rpm without cut: with pedal down (`ped>0`) the correction exceeds +10 % of base only
  0.2 % of the time and falls below −10 % 1.3 % (nonzero 12 %); with pedal up (`ped=0`) it is below −10 % **17.6 %**
  of the time and exceeds +10 % 0.0 % (p1 −0.68 ms, nonzero 44 %). In fuel cut (`cut=1`, any rpm) it is below −10 %
  10.5 % of the time (p1 −0.40 ms, nonzero 32 %). LPG (17:37–18:05:48: >+10 % 0.8 %, <−10 % 5.4 %, nz 22 %) and
  petrol (18:05:48–18:29:05: >+10 % 0.4 %, <−10 % 5.5 %, nz 20 %) give essentially identical statistics, as expected:
  the model has no fuel input. The 18:42 drive (`rpm>600`) is similar (>+10 % 1.0 %, <−10 % 5.7 %, nz 25 %).
- To see it directly, read `$23` `0xE6B4` (s16), `0xCC74`, `0xF6B2` at a fast rate (all read-only).

## 5. Per-function notes

| function | what it does | confidence |
|---|---|---|
| [0aac5e](../decomp/0aac5e.c) | base = air charge × `0x707BA`(816) × `0x73419` (about flat, 129–156) × 0x7F33 >> 13; 0 when stopped/cranking | high |
| [0d5f32](../decomp/0d5f32.c) | crank branch: `0x71E34` × restart × decay × baro; run branch as in §2; after cranking the quantity may only fall by `0x71EDE` per segment; torque cylinder cut replaces after-start by 0.98; ×1.2 (`0x707BC`) in idle/overrun while the hot catalyst blocks fuel cut | high |
| [0d655a](../decomp/0d655a.c) | after-start `0xE6EA` (start value × decay map), full-load ramp `0xE6FC` (+246 per segment up to `0x736DB`×16), cat-heating offset `0xE6EC`, warm-up `0xE6EE`, injector pressure factor `0xE700` (`0x71EE6`: 1.00 at WOT, 0.90 at high vacuum), film-skip terms | high |
| [0d5dac](../decomp/0d5dac.c), [0d5d62](../decomp/0d5d62.c) | prime pulse and angle; init | high |
| [0d636c](../decomp/0d636c.c) | component-protection enrichment; path A (exhaust) cannot build with these values (thresholds 32000/32752, rate never positive); path B (cat) can; 0 in idle/overrun/cut | high (code), med (temperature scale) |
| [0d688e](../decomp/0d688e.c) | injection end angle 0..100; fixed `0x700C3` (0) on cam-sensor fault `FD3C.1` (`0b336c`), extra `0x7721A` (all 30 = 0) when intake flap B active `FD7A.2` (`0d574a`), `0x7722A` (`0xCBE9`, weighted by `0xCB59` = 0) always read and copied to `0xCBEA` when `FD42.13` set (`0x7720A` when clear) | high (`0x700C3`, `0x7721A`), med (rest) |
| [0da504](../decomp/0da504.c) | `0xCC0D` commanded ratio `(base × LTFT + additive) / (F6B2/E700 + purge − E6B4)` (higher = leaner; excludes pressure factor, purge and transient term) | med |
| [0b67f2](../decomp/0b67f2.c) | fuel used from injector open time | med |
| [0ab492](../decomp/0ab492.c) | only if `FDBE.1` (cranking): `0xCFEE` = (map(rpm, coolant) + map(pedal)) × IAT × baro; `0xCFEC` = throttle map >> 2, taken by [0d0776](../decomp/0d0776.c) as throttle setpoint. Not fuel, not acceleration enrichment | high |
| [0aacec](../decomp/0aacec.c) etc. | adapts a fuel-quality factor per coolant band from the rpm rise after a cold start | high (structure), med (details) |

**The cold-start adaptation does nothing to fuelling:** all four weights on `0xC1CC − 128` are zero (`0x70199`,
`0x701A6`, `0x70198`, `0x701A7`) and the transient weight map `0x73225` is all zero. It learns, but the factor is unused.

**There is no other acceleration enrichment.** The terms in `0d5f32` once read as "temp/AE" are the lambda factor
`0xF482`, post-cut catalyst purge `0xF4C2` (cal 0) and a dead warm-up term `0xE6F6`.

## 6. Calibration items

All are rows in the TSV. Key transient values:

| item | direction (`FD78.0`) | GM varied? |
|---|---|---|
| `0x73617`, `0x7376F` (slow load/ect falling) | falling (0) | yes: VA, VD, VF, XA, WA |
| `0x73657`, `0x73697` (fast/slow load rising) | rising/steady (1) | yes: VA, VD, VF, XA, WA |
| `0x7372F`, `0x735B6` (fast ect / slow k falling) | falling (0) | only WA (Z18XER) |
| `0x737AF`, `0x737EF`, `0x735BE` (fast/slow ect, fast k rising) | rising/steady (1) | only WA (Z18XER) |
| `0x73305`, `0x7382F`, `0x701B4` | — | only WA (Z18XER) |
| `0x735D7`, `0x735AE`, `0x735C6`, `0x71E94`, `0x71E9C`, `0x71EF6`, `0x73225`, `0x701B5`, `0x703A7`=0, `0x704E7`=0, `0x706D4`=1000 | — | no |

The rpm axis (`0x70C07`), load axis (`0x70C10`) and coolant axis (`0x70C19`) are shared with other maps. The load byte
is the high byte of `0xD6DE`, roughly base ticks / 26.

## 7. Meaning for the complaints and for a calibration change

**LPG.** The gas controller converts the petrol injector pulse, so `0xE6B4` passes straight into the gas quantity.
Gas forms no wall film, so on LPG the extra on tip-in is surplus (rich) and the reduction on lift-off is a shortage
(lean, down to the 1.0 ms petrol floor before the cut) — and with the verified polarity the **lift-off pull-down is
much stronger than tip-in** (`ped=0`, no cut: below −10 % 17.6 % of the time, p1 −0.68 ms; `ped>0`: above +10 % only
0.2 %), lasting 1.8–2.8 s; lambda control is too slow to remove it. On petrol the same terms cancel the real film (if
GM's values fit this engine). Because the owner says the complaints are the same on both fuels, **this mechanism is
unlikely to be the main cause**. It could add a secondary difference, mainly around fast reversals and quick lifts.
Nothing was measured about mixture during transients, and how the Zavoli treats short or very small pulses is unknown.
Note that the zero-correction region (gentle pedal) covers exactly the fine control the owner asks for, so it does not
add any disturbance there.

**Interactions.** Anything that changes how fast the air charge moves (pedal maps, load-change damping, idle
feedback, anti-jerk through the throttle) changes this correction non-linearly: a slower ramp gets much less.
Cutting the maps would also change petrol warm-up, where the film is real and large (cold values are 10–20 times the
warm ones). One map set serves all gears and neutral; nothing here is gear-specific.

**Safety / checksum.** None of these items is in the Level-2 monitor blocks (`0x73A00–0x73ADD`, `0x7E5EE–0x7E9BB`).
The normal calibration checksum applies (`simtec_mappack check --fix`).

## 8. Open questions

| question | what would settle it |
|---|---|
| Real correction size while driving | `$23` log of `0xE6B4`, `0xCC74`, `0xF6B2` over tip-ins and lifts, on both fuels |
| Does the Zavoli follow 1.0 ms pulses and 1.8–2.8 s lean excursions on lift-off? | wideband lambda, or gas-controller live data |
| Exact queue order of task `0x18` (`0d4786`) vs task `0x0B` (`0d5f32`) on segment Q1 | scheduler table / queue init disassembly |
| Who writes `0xF6CC` (skipped-injection film term; `0xE6F8`/`0xE6FA` are written in `0cf418` case 1) | code search for indexed writes (not in this package) |
| Exhaust/cat temperature scale in `0d636c` | DPID/`$23` read against a known temperature |
| Exact meaning of `FD22.9` / `FD22.13` gated by `0x7015D` / `0x7024D` (the 2 remaining `low` rows) | trace all readers of `FD22.9` and `FD22.13` outside `0aacec` |
