# Fuel, spark and coil check: what was still unclear (package 37)

2026-12-24. Program `O758301C`, stock values from `SA58300A`. Everything was read in the disassembly; nothing was
measured on the car. Symbols: [37_fuel_ignition.tsv](../symbols/37_fuel_ignition.tsv), units:
[37.tsv](../work_units/37.tsv). Builds on notes [19](19_inj_ign_outputs.md), [27](27_fuel_transient.md) and
[28](28_spark_path.md).

## 1. Coil check (`0b9c22`)

Timer T3 starts at the spark event (`09fe52`) and runs while the feedback line is low. It is read before the next spark
(`09fcf8`) into `0xF6F4`. The check accepts 0.10 ms (`0x78396`) up to 20 ms (`0x78366`). Timer T2 (`0a1686`) is the fast
protection: if the line is high for 245 µs within 2 ms of switching the coil on, the coil is switched off at once.

Five net bad sparks store P0351-P0354. What happens next hangs on `0x7049C`:

- **1 (stock): only the code is stored.** The coil keeps firing and the cylinder keeps its petrol.
- 0: coil off, then petrol off after `0x700C9` faults, a retry every `0x701D4` sparks, at most `0x701D6` retries.

So those three values do nothing on this car. The one exception is the spare spark mode after a camshaft sensor fault
(`FD8E.3`), where stored coil faults do reach the cut masks.

## 2. Cylinder cut and fuel cut

`0xCD26` (no petrol) = coil cut `0xC913` OR misfire cut `0xCA93` (`0baece`). `0x704A9` is not the enable for this. It
only blocks full-load and component-protection enrichment while a cylinder is cut (`FD4C.2`, `0d5704`, `0d6404`).

Overrun cut steps (`0bb0dc`): the word is at `0x71972 + 2 x mode + 6 x row`, modes 1 to 3. The three neighbouring tables
overlap by one word because the index never starts at 0: the word at `0x7195A` belongs to the mask table `0x7194A`
(entry 8 = `0x0FF`), and the word at `0x71972` is the last entry of `0x7195A`. **Changing "index 0" of either table
changes its neighbour.** `0x7195A` is only read for Easytronic or automatic, and both switches (`0x704B9`, `0x704BA`)
are 0.

## 3. Injection timing is the start

The interrupt compares the crank tooth with `0xCD22 + 107`, switches the
injector on there (`09df7a`) and sets the end to now + pulse (`09e034`-`09e072`). One step is one tooth, 6° of crank;
bigger is later. `0x700A6` runs the other way: bigger is earlier.

## 4. Start learning (`0aacec`)

It compares the rise in revs per ignition event with a lowest and a highest map, and steps one factor per coolant band.
Closing (`FD22.9`) happens 20 events after the run-up ends, or on an abort. The result is stored only if the engine still
turns (`FD22.13`). A refill, or a level reading more than 13 below the saved one, pulls the stored value back to 1.0.
**The learned factor reaches no fuel quantity in this calibration:** all weights (`0x70198`, `0x70199`, `0x701A6`,
`0x701A7`, map `0x73225`) are 0.

## 5. Smaller facts

- `m_ign_start_ezt` (cranking spark) and `m_start_rise_*_ezt` are for Easytronic cars only; `FDC4.7` is the gearbox type (`0d3e50`, `0aaf38`).
- `v_exh_temp_ign_lim`: exhaust temperature with a 50 K hysteresis (`0bae42`).
- `ign_dwell_factor` limits the longest coil-on time and leaves the planned charging time alone (`09fba0`-`09fbc4`).

The cranking petrol table `0x73545` has a gap that looks deliberate: the factor is 0 from cranking injection 70 to 90 and
again from 220, with 0.6 in between. Only the minimum pulse `0x707C6` (1.0 ms) is left there.

## 6. Still open

- Ignition module: that `0xF6F4` is the burn time and that a high line means over-current is inferred from timing. A
  scope on the feedback line, or the driver chip's part number, would settle it.

Settled later: tooth 0 of the injection angle ([56](56_ignition_output.md)), the fuel-used counter `0xD1DA`, `FD6C.15` and `0xCBD7`
([58](58_fuel_lambda.md)), `0xE7E4` ([54](54_monitor_system.md)).
