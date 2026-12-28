# 50 — Adaptive flash NVM, immobiliser, program data blocks (proof wave, 2026-12-25)

Package 46 (`symbols/46_nvm_immo_prog.tsv`, 96 rows, 86 `high`). Everything here was read in the disassembly of
`O758301C`; nothing was tried on the car. Deeper background already proven lives in [`13_0dc.md`](13_0dc.md) (the
adaptive block, loaders/stores, reprogramming recoverability) and [`16_immobiliser.md`](16_immobiliser.md) (protocol,
Car Pass, spare ECU). This note only records what this pass settled or left open; it does not repeat the
per-row TSV or the slot-layout table in 13.

## How the pieces fit

- **One block, two sectors, a ring of slots.** `nvm_scan_both` (0e08fa) reads the ring-predecessor counters from flash
  `0x7800`/`0x7FDC` and runs `nvm_sector_scan` (0e0600) over the four 2 KB slots of sector A (`0x4000`, status bytes
  `0xCD06`) and B (`0x6000`, `0xCD0A`). Each slot gets a status byte (bit0 blank, bit1 CRC-ok, bit2 half-written,
  bit3 counter==~complement, bits4/5 ring-continuation, bit7 header-blank). `nvm_blk_find` (0e047e) and `nvm_blk_write`
  (0e0022) both call it; the write path then erases the full sector when it fills, re-marks blank slots
  (`nvm_sector_mark_erased` 0e09d0) and re-signs the slot CRC with `nvm_crc16_far` (0e0000, CRC-16/ARC, table at
  program `0x93722`, seed `0x000F`).
- **Restore then use.** `nvm_app_restore_all` (0dcc36) finds the block, sets the active base `0xE76E`/`0xE770` (or
  `0x4010` + all-reset masks `0xFFFF`), and calls every `nvm_load_*`. Each loader either defaults (its reset bit in
  `0xE776`/`0xE778`) or copies its bytes from the slot. Six groups are **id-independent** (read the newest slot even on
  an id mismatch, so they survive a reflash): immobiliser (0dcfb4), counters/odometer (0dd4cc), pump-prime count
  (0dd5d8), VIN/vmax/tyre (0b841e/0b84d2/0b85cc), thermostat latches (0de4d6), brake ref (0de52c). The matching
  `nvm_store_*` all run from `nvm_store_all` (0df7d4) during a `nvm_blk_write`, each through `nvm_flash_write` (0dfa30,
  boot service `[0x20C]`, key byte `0xC199 = 0x28`).
- **Immobiliser answer path.** At key-on (via CAN `0x380` → `imm_rx_0x380_eval` 0b1344, or `imm_task`):
  `imm_crypto_start` (09b138) seeds the key stream, `imm_crypto_task` (09b190) runs the two cipher passes
  (`imm_cipher_rounds_a/b`, 0e0a30/0e0b2a) over S-box `0x904F2`, and `imm_challenge_gen` (0e0c22) makes the 4 challenge
  bytes from the two NV LCGs. `imm_queue_tx_480`/`_490` (0b1b1a/0b1bec) queue the reply/export tasks. A wrong Car Pass
  in `imm_diag_write_check` triggers `nvm_adapt_block_rewrite` (0b2190) at once, so the lost attempt is flashed.

## New findings

- **The cipher key stream starts with ASCII "OPEL".** `imm_crypto_start` (09b138) copies the 4 bytes at program
  `0x93457..0x9345A` = `4F 50 45 4C` into `0xCCC1..0xCCC4` (the base of the `0xCCC9` key stream built by 09b190).
  This is the same `"OPEL"` constant the CIM uses as its cipher salt (`0x26E6..0x26E9`, [`16_immobiliser.md`](16_immobiliser.md) §5),
  confirming both sides key the challenge-response with it.
- **`nvm_load_ccp_resume` (0ddeee):** +0x4C2 goes to `0xC1A4` and +0x4C3 to `0xC1A5` (0x0ddf08/0x0ddf1e).
- **Challenge-LCG multipliers are in the program at `0x905F2`,** indexed `[r3+]` from base `0x85F2` through DPP2 in
  `imm_challenge_gen` (0x0e0c28).
- **S-box size.** `prog_imm_cipher_sbox` is exactly 256 bytes, `0x904F2..0x905F1` (byte index `r12` 0..255 at
  `[r12+#0x84f2]`), so it ends right where the LCG multipliers begin.
- **`nvm_blk_write` flash key select.** At 0x0e005a it compares the caller's R14 with `0x53AC`: equal → key byte
  `0xF3B7 = 0x96`, else `0xAC`. `nvm_reprog_save` (0e0514) passes R14 = `0xAC53` (≠ `0x53AC`), so the programming-entry
  save uses the `0xAC` key like an ordinary power-down save. (The `0x53AC`/`0x96` branch is reachable but not taken by
  the callers in this image.)
- **Hot-soak flag.** `nvm_load_clutch_learned`/`_store` (0dd60a/0dea64) keep `0xFDC4.1` at adaptive +0x234 (0xAA/0x55).
  Despite their names it is no clutch value: `0d5234` sets it when the engine stood hot ([`44_exhaust_side.md`](44_exhaust_side.md)).

## Program-data rows (context)

`prog_adapt_block_id` (0x92DCE `O7A8001C00`) and `prog_adapt_block_len` (0x92DCC `0x055A`) are the live block id/length;
`prog_reprog_block_id` (0x9005C `6577935656`, part of `prog_id_strings` at 0x9004E) is the deliberately-mismatching id
written by `nvm_reprog_save`, which forces adaptive defaults after a reflash while keeping the id-independent groups.
**Related (notes/40 §5):** the engine-type bytes `0x90110`/`0x90111` are written on the ECU by `$3B FB` after a program
flash; they sit just before `prog_ecu_name` (0x90113) and are not part of this package's rows, but a p2 program flash
must write them too.

## Four rows settled from the program (2026-12-25)

- **`v_reset_reason` (0xE7FC) -> high.** Byte written just before a forced reset, paired with 0xE7FE = its complement
  (0xFF1E is the all-ones constant). Two writers, both in this image: `sys_wdm_error_reset` (09a2fa) writes **0x20** then
  `srst` (0x09a336/0x09a34a) when a monitor/ROM self-test fails and the attempt count 0xE7E2 is still <= 7;
  `sys_tick_isr` (0a1ac8) writes **0x10** then arms the WDT and spins (0x0a1c14/0x0a1c28) when the tick/ADC-stall counter
  0xCEDB reaches 200. Nothing reads it back: not this program, and the boot code in
  the forum dump only writes the two words (0xB30E, 0xB316).
- **`v_sec_boot_delay` (0xC17E) -> high, seconds.** Its countdown task diag_sec_boot_delay is task id 0x4C
  (table 0x92EF8); `sys_scheduler` posts 0x4C once a second (0x09760a) off the /200 divider `v_sched_div1s` 0xF990
  (reloaded 200 = 5 ms base x 200, 0x0975fe). So the initial 11 is ~11 s.
- **`v_crc_status` (0xF3B0) -> high.** Calibration job: request/busy bits 1/2, done bit 3, ok bit 0. Program: 6/7,
  done 8, ok 5. Boot block: 11/12 (bit 12 = restart), done 13, ok 10. `nvm_app_restore_all` starts all three with
  `|= 0x1084` (0x0dcd68); worker 09ad0e advances them and sets the done/ok bits; `sys_idle_crc_hook` (0dbb10) runs while
  mask 0x18C6 is set, and once the done bits are in checks each ok bit and raises 0xE750 (boot 0x80 / program 0x100 /
  cal 0x200) with 0xFD94.5 on a failure, clearing the done bits. Also read by 099b88 and 0c904c.
- **`prog_id_strings` (0x9004E) -> high.** 0x9004E "O758301C" is the program id, read by OBD mode $09 InfoType 04
  (0d7586, 0x0d7592) and by the boot loader at reset (notes/15); 0x90056 "O75830" is compared with cal 0x70008..0x7000D
  by `sys_cal_id_check` (0d4cf0); 0x9005C "6577935656" is the reprog block id. The 0x90440 -> 0x90052 seed pointer is
  used only by the boot block.

## Still open (10 `med` rows)

- **Out-of-area program jump/handler tables** carried forward at `med` with honest markers — they belong to the CAN
  (0x908D2), ADC/injection (0x935B0/0x9365A/0x936B2), ignition (0x935BA), SPI (0x936CA), crank (0x9370C) and
  output-driver (0x93712/0x9371A) areas; per-entry semantics were not re-verified in this NVM/immo pass. The two
  driver-chip config blocks (0x93712/0x9371A) need the driver-chip data sheet.

Nothing here changes the car, a calibration (v1–v7) or program p2 beyond what 13/16 already state. 
