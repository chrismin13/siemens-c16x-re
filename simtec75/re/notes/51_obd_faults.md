# 51: OBD monitors, fault memory, purge, axes (package 47)

Rows: `symbols/47_obd_faults.tsv` (110 targets plus table 90b92), units: `work_units/47.tsv`. Everything below was read in the disassembly.
Nothing was sent to a car.

## How the fault memory fits together

1. A check calls `0b6b68` (counts first) or `0b6f98` (at once) with a fault number and a symptom (0 = passed).
   The result FD9C.1 is copied into the fault's own bit in `0xFD9E` to `0xFDAC`. Substitute values and other checks look at that bit.
2. A failing fault gets one of 10 slots (`0xD1FA`, 32 bytes each) from `0b7850`. When all 10 are used, the most faded one is dropped.
   If all 10 are failing at that moment, the new fault is **not stored**.
3. `0xE24E` keeps the state per fault: trips, confirmed, keeps the lamp on, tested and failed on this trip. Service 03 lists the confirmed ones.
   `0xC81D` holds the "not passed since cleared / since ignition on" bits for `$A9`, `0xE1D0` the readiness bits for PID 01.
4. When the engine stops with the ignition off, `0b7364` fades each tested, clean fault by one step. After 40 warm-up trips it is deleted.
5. The lamp follows `0b7720` and `0b77d6`. Blink codes: ignition on, engine off, brake pressed, pedal at 75 % or more, after 4 s.

The three `$A9` status names (bits 0, 2, 5) are from the public GMLAN library `roffe/gocan`; the code alone proves the behaviour.

## Smaller facts

| Item | What it is |
|---|---|
| 702f9 | 0A = 1.0 s in every file, without effect: nobody reads `0xC81B` |
| `0xFD9E` `v_flt_present_bits` | fault there **now** |
| 90b8a `t_obd_m08_handler`, 90b92 `t_obd_m09_handlers` | service 08 (one entry, `0ae4cc`) and service 09 (`0ae590`) |
| 0d750c `obd_m08_supported_00` | service 08 |
| 90b28 | mode `$06` table, 16 entries, first test number 00 (0d6b4a); FF10 is the entry count |
| 0d5170 | reads boot area byte 03D00 (`extp 0x0`) |
| `0xCA96` | all misfires in the catalyst check since start-up or clearing; never read, and neither is `0xCA97` |
| 0dbaf4 | reads the processor register ISNC |
| 0dbbac, `0xCC18` | data links to three chips ([54](54_monitor_system.md)) |
| 0b2ed2 | Ghidra prints ONES (0xFF1E) as `0xfd1e` in bit instructions; it is a flip, not a RAM access |

The 7104c axis is the inner resistance of the rear oxygen **sensor** (`0xF52A`, measured by `0d7cd6`), not of its heater.

## P0340

`cam_sync_lost_check` (0b328e) can never report it ([55](55_crank_cam.md)). Another path can: `cam_in_monitor` (0b3198, called by 0b308a)
reports fault 0x02 with symptom 3 (no cam edge seen, FD8C.7) or 4 (edge at the wrong tooth). It needs ignition on, FD8C.5 and no crank fault being counted.

## Settings and code that do nothing on this car

- Purge reserve at idle (0ab7c6): 704ca = 0 and 70132 = 0.
- Maps 73375, 735ce, 71b5c are all 0, so their axes 70acd, 7105e, 7102a, 7103e have no effect. 7104c has 8 equal points.
- P2639 (0x44): the limiter is off and the fault record has every symptom disabled.
- Misfire hold time 70724 = 0. Clear-all switch 70472 = 0.
- The six gearbox oil axes 74365 to 7439b belong to Easytronic code. Dormant here.

## Side effects worth knowing

- P0602 and P0610 are **deleted** as soon as the coding is fine, they do not fade like other codes.
- "P0601" can also mean a bad link to the knock chip or an output driver chip (`0xE750` bit 11), not only a bad checksum.
- The check numbers in service 09 item 06 are the stored ones. A changed calibration with a corrected checksum sends another number than stock.

## Still open (3)

- **7104c**: ohm per count of `0xF52A`. Needs the value of the test resistor on the ECU board, or a log with a known resistor in place of the sensor.
- **0db28c** (P0650): what bit 5 of byte 5 in CAN `0x380` tells. It was on in all 449 frames of `traces/2026-12-13_ecu/immo_keyon.log`.
  The speed limiter and P0610 also use it, as a sign of a complete car. The CIM program, which sends the frame, would settle it.
- **0dbaf4** (P0606): the bit name PLLIR comes from Infineon's [C161U addendum](https://www.keil.com/dd/docs/datashts/infineon/c161u_add.pdf),
  a sister chip with the same register address. The C167CS manual would settle it.
