# 41 Torque: clarity wave package 36 (2026-12-24)

Rows in `symbols/36_torque.tsv`, units in `work_units/36.tsv`. Read in the disassembly, stock values from `SA58300A`.
Adds to [notes/11](11_tq.md) and [notes/20](20_torque_delivery.md); see also [53](53_torque.md).

## Which gearbox tables are used

`0d3cdc` takes bits 0–1 of the coding word `0xE67E` into `0xCBBA`: 0 = manual, 1 = Easytronic, 2 = automatic. 3 is
rewritten to 1 at start-up, so every "== 3" branch is unreachable. `0xFDC4.7` is the Easytronic flag. This car's word is
`0xC514`, so 0: manual. All Easytronic and automatic items are dormant here and only a coding change would wake them.
`0xCBC2` and `0xCBC3` are two copies of the same gear (`0d4470`, `0d4474`), not two different signals.

## How the parts fit

- **Units.** Torques are 1/32 Nm. Cylinder ("indicated") torque = crank torque minus drag, and drag is negative.
- **Air and torque.** `0x7E2DC` (air to torque) and `0x7CAA8` (torque to air) are inverses and must be changed together.
- **Ramps.** `0d1538` moves the target through three zones each way. A table value is the *nominal* time for one full
  zone. The real step is multiplied by a rate factor (`0xCB90`) and a gap factor, both at most 1, so ramps take longer.
- **Spark.** `0d1ed4` blends (`0xE5A4`) between the real torque, which means no retard, and the smoothed request.
- **Rev limiter.** `0c8590` is a PI controller on rpm over the limit. More than 300 rpm over, all fuel is cut.
- **Minimum torque.** The level that allows the fuel cut is the lowest burnable torque (`0x7E27C` and add-ons)
  plus 11 Nm, reached by both the spark and the air path (mode 3).

## Details worth knowing

| Item | What the code does |
|---|---|
| `c_tq_standstill_gain_ezt/man/auto` (`0x701A8/AA/AB`) | size the standstill torque add-on in `0d211c`; the spark-path filter `0d1ed4` never reads them |
| `m_tq_prelimit_margin` (`0x7E164`) | is added to the permitted torque, so the limit is 120–180 Nm **above** it (`0d0ef2`) |
| `0x709D4` = 100 Nm | the first-level limit whenever the limiter may not run, e.g. with the throttle motor switched off ([53](53_torque.md)), and all the time if `c_tq_prelimit_fast_off` or `_slow_off` is set to 0 |
| `c_ignpath_lp_b0/b1/b2` | X/1048576, because the products are shifted right by another 6. Gain 1.0 at rest, half power at about 2.4 Hz |
| `0xCFF4`, `0xCFFA`, `c_tq_report_rpm_k` | nothing reads them. CAN `0x120` uses `0xCFF2` |
| `c_tq_msr_pi_*`, `c_tq_tcu_pi_*` | a time-out: excess over the driver's torque is summed over time, and at 250 Nm·s (100 for the gearbox) the request is ignored |
| `c_ignpath_reserve_retard` (`0x704D1`) | acts for any active torque reserve and closed-loop idle |
| `c_tq_rate_decay` (`0x703E0`) | decay of `0xE59C`. `0xCB90` is the factor looked up from it |
| Easytronic creep and shift times | X·10 ms: `0d2c24` shifts the value to suit its 20 or 40 ms call rate |
| `m_ezt_shift11_tq` | (X−32768)/32: 22 and 20 Nm |
| `m_cyl_cut_pattern` (`0x750CE`) | an index into `0x7194A`. With the Z16XER masks, index 2 / 4 / 6 / 8 skips 4 / 1 / 3 / 8 of 8 injections (masks and counting: [notes/19](19_inj_ign_outputs.md)). In `WA58300A` index and count agree |

The last row means the partial cut of the soft rev limiter is uneven in the stock Z16XER files: wanting 50–75 % of the
torque skips one injection in eight, wanting 75–100 % skips four. This is read from the code and tables, not seen in a
recording.

`0xE66E` (assumed share of working cylinders) is always 1.0, because no code sets the bits of `0xFD6C` that would select
another value.

## Still open

- What gearbox states `0x08` and `0x0B` (`0xC780`) are: eight pulse tables. And status bit `0xFD30.5`, for
  `c_revlim_vmax_vss_ezt_d`. All dormant here. A CAN `0x382` recording from an Easytronic car would settle both.
- `m_tq_from_air` and `m_air_from_tq` still show "which signal picks the rows/columns". The signals are known
  (in the comments), but each table is read with two different inputs, which the map pack cannot show.
- Map-pack scaling still missing (needs `units.py`): axis inputs `0xE592`, `0xE50C`, `0xCFFE` (X/32 Nm),
  `0xE5F6`+0x8000 ((X−32768)/32 Nm), `0xE616` (X/2560 V), `0xE666` (X/32768), `0xE0A8` (X/47.18592 mg/stroke),
  `0xC77D` (X−40 °C), `0xE5F1` (X·2 Nm). There is also no unit for Nm·s, Nm per rpm or rpm/s per Nm: `work_units/36.tsv`
  uses the nearest one and says so in its source column.
