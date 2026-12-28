# 56 Ignition, coils, injectors, output chips, knock chip: proof pass (package 52, 2026-12-25)

Rows: `symbols/52_ignition_output.tsv`. Units: `work_units/52.tsv`. Read `19_inj_ign_outputs.md` first; this note completes it.

## Everything per cylinder counts in firing order

Index 0, 1, 2, 3 = **cylinder 1, 3, 4, 2**, everywhere in this area. Three independent proofs:

- the coil check turns index 0-3 into faults P0351, P0353, P0354, P0352 (`0b9ef4`, `0b9f06`, `0b9f26`, `0b9f46`);
- the tester's spark test maps coil request 1, 2, 3, 4 to index 0, 3, 1, 2 (`0db3ee`-`0db472`);
- injector checks P0201, P0203, P0204, P0202 use index bits 0-3 (`0da74a`).

| Index | Cylinder | Coil | Injector |
|---|---|---|---|
| 0 | 1 | CC4, P2.4 | CC0, P2.0 |
| 1 | 3 | CC6, P2.6 | CC2, P2.2 |
| 2 | 4 | CC7, P2.7 | CC3, P2.3 |
| 3 | 2 | CC5, P2.5 | CC1, P2.1 |

So the per-cylinder spark trims are `0x7009D` cylinder 1, `0x7009E` cylinder 3, `0x7009F` cylinder 4, `0x700A0` cylinder 2
(`c_ign_ofs_cyl1`, `_cyl3`, `_cyl4`, `_cyl2`: the names give the real cylinder, the addresses follow the firing order). The columns of
`0x9283E` are also in firing order. All are 0 in stock.

## The two sets of jump tables

`0x935BA` (4 x 10 entries) are the **injector** steps, `0x9365A` (4 x 11) the **coil** steps, `0x936B2` starts the **coils**. All targets were checked in the listing.
The three twin interrupts of each kind were compared instruction by instruction with the first one: only pins, flags, addresses and teeth differ.

- **Spark:** planned at tooth 92/2/32/62 (index 0-3). If the spark comes before the coil is full, the charge is cut short; the spark is never late for it.
- **Repeat sparks** (open in note 19): `0xF6F0` is their charging time and `0xF6EE` the pause. They run only while cranking and with coolant below 60 °C, cal `0x7036E` (`0d50da`-`0d5108`).
- **Injection:** the map angle is where the injector **opens**. Tooth 0 = 174° before the firing top dead centre: the injector opens at tooth value + 107, and a spark at 0°
  falls on tooth 136 of the same counter. This comes from the program's own numbers, no longer from a guess.
- **Make-up pulse:** if the wanted amount grows after the injector closed, a short second pulse follows.

## Knock chip

The five bytes (`0x46`, `0xE0`, filter, `0xC0`+time, `0x80`+gain) are the command set of the TI TPIC8101 (SLIS110C) and Renesas HIP9011 (FN4367). Also matching: one chip select
per byte, highest bit first, set-up only between listening windows, and the echo of each byte, which the ECU checks (`0a1904`). The echo in normal mode is described for the
TPIC8101 only. The exact part on the board is not claimed.

## Output driver chips

- Status **01 = short to battery, 00 = short to ground, 10 = open circuit**. Proof: they become symptoms 1/2/3 of the injector faults, whose fault text codes TIS2000 (Simtec 75, Z16XER)
  lists as "Circuit High Voltage", "Circuit Low Voltage", "Circuit Open".
- `0xFDCE`/`0xFDD4` are **restart requests**: an output that is wanted on but has a fault is switched off and on again so the chip tries once more.
- `0xFDEC` does not mean "switched on": it hides an injector from the check after a make-up pulse.

## Still open

- `78366`, `78396`, `0f6f4`, `0d362`: that the coil feedback time is the burn time of the spark. A scope on the feedback line settles it.
- `0fdca` bit 8: the starter relay output copies input pin P6.7. What drives the pin needs the spare ECU board.
- `93712`, `9371a`: the set-up digits need the chip marking. No public part fits the 4-bit command + 4-bit data format.
- The two efficiency curves `0x92826` and `0x9282E` are identical in stock, so the mixing map `0x92836` does nothing.
