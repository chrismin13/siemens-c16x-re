# 46: Cam, input/output and unidentified-byte leftovers (package 41)

Stock `SA58300A`, program `O758301C`. Names and values are in `symbols/41_cam_io_leftovers.tsv`, units in
`work_units/41.tsv`. This note only says how the parts fit, what was settled, and what is open.

## How the search for dead bytes was done

- The whole program was disassembled, including the interrupt code after computed jumps that `functions.tsv` and the
  decompiled files leave out (67 gaps). The code only ever points `DPP0` at an axis page and back to `0x1C`, and
  `DPP2` at `0x24`, so a search over all direct operands is complete.
- For each byte: direct operands, `extp`/`exts` accesses, far pointers, map calls (offset + page), descriptors, setup
  blocks, axis pointers and indexed tables that start below it.
- Some items that look unreferenced are read through blocks or tables (last section). All other unidentified bytes are tagged `[unused]`. They are the same in the
  WA/XA/VA/VD/VF/SD files, except `0x73A28` (0 in WA, TD, TH, TM).
- The older `O7581` files (TD/TH/TM) hold the same dead bytes and the same dead table scales next to the same
  neighbours, so they do not show what these once were.
- False hits worth knowing: `0aab46` uses offset `0xA34` with page `0x1F` (`0x7CA34`), `0c2028`/`0c2038` use page `0x1D`
  (`0x74CB0`, `0x74CF0`), and `0c7420` indexes `0x75167` with a small table index that does not reach `0x751B2`.

## Items that are easy to misread

| Address | What it is, with evidence |
|---|---|
| `0x700CD` | error limit of CAN message `0x380`, `0b0eac` |
| `0x7047A` | cruise switches still work during a CAN fault, `0b0eea` |
| `0x704C1` | permanent Sport request, `0b0f80`; also needs program byte `0x9004C` = `0xA8`, which is `0xFF` |
| `0x7097A` | cap on the CAN-reported compressor torque, `0b0de8`; not used on this car |
| `0x701DB`-`DC`, `0x701DF`-`E0` | drive levels of the cam valves, through blocks `0x91C8E`/`0x91C98` |
| `0x709E7`-`E8` | signed offset on the cam hold drive level, `0c0332` |
| `0x7174A` | air mass meter curve, read in the 1 ms interrupt at `0a1b02`; no such sensor on this car |
| `0x700E9` | cam movement threshold, `0aa7be` |
| `0x700F3` | steadiness for learning the park position; 0.75 deg per count |
| `0x700F2`, `0x7010E` | compared with a halved difference too, so one count is 0.75 deg of cam movement |
| `0x700F7` | band at the full-travel stop |
| `0x70116`, `0x70117` | constant targets behind the switch `0x70471` (0) |
| `0x70173` | size of move needed for a "passed" |
| `0x7046C` | valve shaking after a failed check |
| `0x70283`, `0x70294`, `0x703CA`, `0x703D0` | limits of the workshop test only |
| `0x7041C`, `0x70417` | flags that nothing reads |
| `0x7CA1C` | signed addition to the learned value |
| `0x750C9` `m_cam_dither_cycles` | number of shakes, not their size |
| `0x78910` `m_cam_learn_samples` | a number of samples |
| `0x70E4E` | coolant at engine start, `0ce92a`; `0x920EE` is the axis pointer inside descriptor `0x920EA` |
| `0x71550` | lambda; `0x920FA` is the axis pointer inside descriptor `0x920F6` |
| `0xCEEC` | ESP/ABS status; the wheel speeds are in `0xCEE4` (`0b2958`) |
| `09bfb6` | state `0x20` is running, `0x30` bus-off ([49](49_can_ccp.md)) |

## How the cam valve control fits together

- **Holding:** the valve gets a steady drive level: `0x7C95C` (coil temperature from `0x78090`, battery voltage) plus the
  learned value, the integral part and `0x709E7`/`E8`.
- **Moving:** a position error is turned into one pulse with a length in ms (`0x7725A` to `0x773AA`; `_hi` for cold
  oil, `_lo` for hot oil, mixed by `0x75C6A`/`0x75C70`). Interrupts `0a234c` (intake) and `0a24b6` (exhaust) play the
  pulse and then put the hold level back. Pulses longer than `0x7075C` (6 ms) run at the drive level `0x701DB` to
  `0x701E0`, shorter ones are plain on or off.
- **Learning:** `cam_adapt` adjusts the hold level in steps of `0x7C9DC`. The oil limit `0x703C7` never acts, because
  `0x7024C` = 0 allows learning at any speed.
- **After a failed tracking check:** the valve is shaken (`0x750C9` cycles, `0x7717B` half period). If the cam stays at
  its park stop, the target is pulsed up to `0x70139` times.

## Still open

- `0x70166` (byte 2 of CAN `0x301`): what the receiver does with it. Needs the decoder in the cluster or display.
- `0x7174A`: flow unit of one count. Needs a file for an engine with an air mass meter.

Settled later: driver chip status codes ([56](56_ignition_output.md)), which wheel is `0xD162`/`0xD164`, `09c1a2`/`09c338` and `0xC300`
([49](49_can_ccp.md)), `0xFD8C` bits 9 and 10 ([55](55_crank_cam.md)).
