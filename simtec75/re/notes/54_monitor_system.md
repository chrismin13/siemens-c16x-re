# Safety monitor, monitoring chip, scheduler, library (package 50)

Per-item text is in `symbols/50_monitor_system.tsv`. Read as code only; nothing was sent to the car.
`02_sys.md`, `04_0a5.md`, `37_level2_monitor.md` and `40_watchdog_level2.md` hold the older descriptions.

## How the parts fit

- **Start:** after the restart a 200 ms wait runs (`0xCC60`). It ends early when the throttle motor driver reports
  "switched off" on P2.10 (`0d53fa`). Then `099a8c` arms the watch: tasks 0x32 (chip), 0x57 (ROM test), 0x58 (monitor).
- **Monitor task `0a644c`, every 10 ms:** the ESP/gearbox check each time, plus one of four parts, so each other check
  runs every 40 ms. Flow counters prove that every check ran in order, then the part turns over its life bit.
  I recalculated all five counters from the code: 3 becomes `0xD0` (four parts) and `0x10` (`0xCF04`).
  `0a6a92` and `0a7398` are **not** in the count, so the chip would not notice if one of them were skipped.
- **Permitted torque `0xE5F0`:** demand between lowest and highest torque, plus idle P/D, minus losses, at least the
  floors `0xE134`/`0xE136`. It rises at once, holds 7 passes after a fall, then drops with 0.22 s.
- **Monitoring chip:** the chip is the SPI master and clocks 9 bytes both ways; the ECU only lays its frame ready.
  40 questions in fixed order, one deliberate wrong answer every 30 frames, life bits both ways.
- **Restarts:** any failure calls `09a2fa` with a reason (1 to 11). Up to 7 restarts, then emergency mode without
  restarts. Each 2.55 s of good running takes one off again. More than one at the next start gives P0601
  (`0xE750` bit 6).
- **Every fault bit is stored twice**, once inverted (`0xFDFA`, `0xFDFC`, `0xFDFE`). A pair that does not match is
  restart reason 9.

## Smaller facts

- **`7e6b8` `ax_tq_prelimit_margin_perm`** is the permitted-torque axis (10, 40, 95, 100) of the first-level limiter map `0x7E164`,
  loaded at `0d0f40`. No effect while `0x704D5`-`0x704D7` switch the limiter off.
- **`0xE7E4` `v_wdm_spi_err`:** the SPI error interrupt stores the SSC error bits there (`0a1a62`); checked by `sys_wdm_spi_err_check` `099b1c`.
- **`0dbbac` `obd_spi_chip_diag` / `0xCC18`** score SPI errors of the knock chip and the two output driver chips.
- **`0xE13C`: 8192 = 1.0.** Revs / 32 x 4 x 65536 / target (`0a6f74`-`0a6f88`).
- **`0xE136`** is never below 0 (`0a6da8`).
- **`0xF618`** ends in `0c7bae` (P0601 from restarts).
- **`0dcd76`** takes the lowest idle target from 8 maps, `0x7D020` among them.
- **`0xE750`:** bits 0-5 come from the boot self-test. The boot code (forum dump, checked equal to this
  car's boot for these addresses) sets bit 0 after a watchdog reset (boot `0x8146`), 1 for RAM F220-FDFE, 2 for
  E000-E7FE or C000-D7FE, 3 for 4000-7FFE, 4 and 5 for the CAN registers EF00 and EE00, then stores them at boot
  `0x8244`. The test for bit 3 is skipped, because word `0x904F0` is 0x4000. Bit 11 is the SPI chip score.
- **False references** in the listings: `0934xx`, `0925xx` and `091cxx` inside `ign_isr_cc4` are data shown as code. They seem to
  touch FD20, FD22 and others, but do not.

## Open

- **`0xCF11` / `73a52`:** the code proves that the chip sends a value which must follow pedal sensor 2 within 0.24 V.
  That the chip measures the sensor itself cannot be seen in the ECU's code. A recording of `0xCF11` and `0xCF13`
  (read by address) during a slow pedal sweep would settle it: a difference that moves by single counts means two converters.

## For calibration work

- The ROM test covers `0x73A00-0x73ADE` and `0x7E5EE-0x7E9BC`. Any change there needs a new sum at `0x73EDC`, or the ECU
  restarts itself up to 7 times and stays in emergency mode. The program parts `0x9099C-0x90A5E` and
  `0xA3000-0xA88B4` have their sum at `0x901E0`, which matters for program p2 if it touches them.
- The monitor divides with `0dfe54`, which lies outside that tested range.
