# 58 Fuel counter, petrol level, wall film, start, pump, O2 records (proof wave, package 54)

Rows: [symbols/54_fuel_lambda.tsv](../symbols/54_fuel_lambda.tsv), units: [work_units/54.tsv](../work_units/54.tsv).
Values are stock `SA58300A`.

## Size of the fuel-used counter: one count of `0xD1DA` = 2⁻³¹ litre

One step of the high word `0xD1DC` = 1/32768 l = 30.5 µl. The chain, all read in code:

1. Engine ECU `0b0318`: `0xD1DC` → HS-CAN `0x300` bytes 5–6.
2. Steering column module, firmware `M:10.62`: `0x300` buffer `0x2EBC`; `0xF9018` reads bytes 5–6 (`0x2EC1/2`), `0xE6F78`/`0xFA01D`
   store them unchanged in `0x3035/6` = LS-CAN `0x130` bytes 1–2.
3. Display, firmware 8.0.0 (this car): difference × 100000/32768 → 10 µl (`0x7C160`), × 10000/32768 → 0.1 ml (`0x7C366`).

Checks on recordings: on the drive of 2026-12-03 `0x130` rose 6885 while the display's own fuel-used figure rose by 0.2 to 0.3 l, so
one step lies between 14 and 44 µl. Warm idle gives 7 to 9.5 steps/s on both buses, about 0.9 l/h.

So `m_fuel_cons_flow` is X·0.02801 cm³/min: 229 without vacuum, 257 at full vacuum. The counter wraps every 2 litres and starts
again at 0 with each ignition-on. It counts injector pulses, so on LPG it is "petrol that would have been used".
Petrol of a recorded drive: sum the differences of `0x300` bytes 5–6 (mod 65536) / 32768 = litres.

## Petrol level: litres = X/655.36

- Tank tables hold round numbers in every calibration file: 52/30/10/5/3/0 (SA, SD), 58/29/10/5/2/0 (the others), 59/50/40/30/20/10/6/0.
- 52 litres is this car's tank: TIS2000 (doc 00701124) and the top of the tank table in its display's EEPROM.
- The ECU and the display turn the same CAN byte into litres with different curves: byte 114 is 47 l for the ECU, 32 l for the display.
  Use the display's figure for the real contents.

## Wall film after skipped injections

One state word per injector, in the injector interrupt. First skipped injection: − `F6C4`; each further one: + `F6C8`, up to 0. First
injection again: + `F6C6`; if the sum is above 0 it is added to the pulse and shrinks by `F6CA` per injection. So a long cut gives
the full extra, a short cut less. `F6C4`, `F6C6`, `F6C8`, `F6CA` are worked out once per ignition event. `F6CC` is always 0:
nothing writes it, and the boot block's memory test leaves 0 there.

## Start and pump

- Cranking: base map × flood fade (`E738`) × air pressure, at least 1.0 ms. The after-start and warm-up terms take over once it runs.
- "Factory-new" extras (`m_start_decay_b`, extra pump seconds) are dormant: nothing sets `FD6C.15`, and boot byte `0x3D00` read from
  this car (`traces/2026-12-13_ecu/boot_dump`) is `0x00`.
- `CBD7` = time from pump on to the first injector pulse whose output was read back, 0.45 to 0.52 s on this car.
- Start learning runs and stores its factors, but every weight on them is 0.

## Smaller facts

| Item | What it is | Evidence |
|---|---|---|
| `c_start_lowbatt_cnt`, `c_start_lowbatt_v` | count 20 ms steps (8 = 0.16 s) | `0ce752` in timed task `0ce720` |
| `0x904EA`, first 8 bytes | top addresses of the four memory areas the boot block tests and zeroes | boot block `0x881A2`–`0x88276` |
| `0d5d02`, `0xE6E4` | counts engine revolutions | `0d5d1c`–`0d5d24`, every 2nd event |
| `0d787a` | one filter step per engine stop | callers `0dfbd8`, `0dfc12` only |
| `0d688e` | injection start tooth | interrupt opens at `CD22` + 107 |
| `0x78040` | data of `m_fuel_afterstart_b`, used while torque control cuts cylinders | `0cf62c`, `0d0cf0` |
| `0x927C6` | second header of `m_fuel_afterstart_a`, warm-up strength | `0d98be`, `0d676e` |
| Film terms | once per ignition event | `0d5d02` |
| `F4C8.6` (`0x70554`), `FD52.5` (`0c34a0`), `FD46.9` | nothing reads them | all reads of `F4C8` are listed in the row of `0x70554` |

Map data rows end in `_data`, because the map header already has the plain name.

## Open

- The column module's copy was read in the GlobalTIS file `M:10.62`; the version in this car was not compared. The recorded rates agree.
- How true the counter is in real litres (injector tolerance) needs a measured tank fill on petrol; trim is `0x7017B`.
