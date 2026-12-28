# 15 — Boot / flash kernel (Z18/O7581 forum dump)

Analyzed 2026-12-12, after the owner reopened the ECU write path (`docs/ECU_SIMTEC75.md` §6). This area covers the
**boot block** (flash `0x00000–0x0FFFF`, CPU segment 8 / `0x80000–0x8FFFF`) that our application-only extraction never
had. Source/provenance: `ecu/simtec75/forum_z18_o7581/`, a dump found on the NefMoto forum (a different ECU, not one we own — Z18XER / O7581 / TM58103A — so the *application*
in segments 9–E is a sibling of our `O758301C`, already reversed in the master DH project; the boot/flash kernel is the
new material). **All 73 functions in segment 8 are now named** (`symbols/15_boot.tsv`, applied to `proj_z18`).

**Our car's boot block is the same code.** On 2026-12-13 `$23` reads of our ECU matched the forum dump bit for bit in
`0x88000–0x8FFFF`, and in `0x0000–0x3EFF` everywhere except our seed/key and its checksum (`16_immobiliser.md` §9). So
everything below describes the boot loader in our car.

## What the boot block is

A complete **self-contained CAN reprogramming bootloader + flash kernel + hardware startup/trap handlers**. It is what
GM SPS / Tech2 talks to during a reflash. There is no separate serial BSL kernel here beyond the C167 on-chip bootstrap
(the `FUN_008004` RAM-magic branch in `sys_reset_init`); reprogramming is done over the on-chip CAN controller.

## Ghidra project

- Image: `~/Code/ghidra/simtec75/simtec75_z18_o7581_full.bin` (1 MB; cal@`0x70000`, boot@`0x80000`, program@`0x90000`).
- Project: `~/Code/ghidra/simtec75/proj_z18` (name `simtec_z18`), language `C166:CS:LE:16:default:tasking`.
- Prep: `scripts/SimPrepBoot.java`; names applied with `ApplySymbols.java symbols/15_boot.tsv` (91 symbols, last applied
  2026-12-18; backup from before that in `proj_z18.bak-2026-12-18`).
- Query helpers (bare-hex args): `dec_z18.sh <addr>`, `dis_z18.sh <start> <end>`, `grep_z18.sh <pat>`. Dump a range with
  `scripts/DumpRange.java <startHex> <endHex> <outfile>`.

## Startup / traps

- `sys_reset_init` (`0x88050`, reset vector `0x80000`): sets `DPP0=0x1C`, `DPP2=0x24` (confirms memory map), external-bus
  `SYSCON`/`ADDRSEL1-4`/`BUSCON0-4`, stack, `WDTCON`. Then: **`if RAM[0]==0xA55A && RAM[2]==0xC956 -> FUN_008004`**
  (warm-boot bootstrap/download entry; `FUN_008004` is the on-chip/ RAM-resident path). Otherwise register and RAM tests
  (`0xF220–0xFDFE`, `0xE000–0xE7FE`, `0xC000–0xD7FE`), then `JMPS 0x88000` (`0x88272`).
- `bl_start_select` (`0x88000`, checked in the disassembly 2026-12-18; Ghidra had no function there before) decides
  between the application and the boot loader:
  1. `nvm_program_valid` ≠ 1 (program marker `0x90000` ≠ `4890 4224`) → error bit `0x2000`;
  2. `nvm_cal_valid` ≠ 1 (calibration marker `0x7EFF0` ≠ `2442 9048`) → `0x4000`;
  3. `nvm_cfg_validate(0xFA00, 0xFC00)` ≠ `0x20` (the three ID blocks below, voted from three copies each) → `0x8000`.

  With no error bits it jumps to the application through `lib_far_jump_r5r4` (`push r5; push r4; rets`) with the pointer at
  `0x90410` (`prog_entry_table[0]` = `sys_main`). With any error bit it sets `0xFD14` bits `0x400` (reprogramming on) and
  `0x800` (arm the `$27` delay) and enters `bl_main_loop`, which never returns. The ECU then answers on CAN in the boot
  loader and can be flashed again. See "What an interrupted flash leaves behind" below.
- `sys_trap_reset` (`0x8B304`, + thunks the hardware trap vectors point to): save `TFR`, force watchdog timeout, software
  reset — the class-B hardware-trap / NMI handler.

## Flash kernel (the write path)

- `diag_svc_request_download` (`0x88C3A`) → `diag_svc_transfer_data` (`0x88C8E`, write loop) → `diag_svc_transfer_exit`
  (`0x88D8A`): the `$34`/`$36`/`$37` equivalents. `diag_svc_erase` (`0x88B28`) erases program or calibration.
- All of them funnel to `nvm_program_region` (`0x8866E`) → `nvm_flash_program_block`/`nvm_flash_erase_block` →
  **`nvm_flash_exec_from_ram` (`0x8857E`)**, which copies a flash routine handed to it by the caller into RAM `0xC000`
  (plus a 2-byte command word from boot `0x8943C` into `0xC16E`) and runs it there (`FUN_00c000`). The erase/program
  code must execute from RAM, not the flash being written. `nvm_flash_erase_block` passes the routine at boot
  `0x892CE` (`0x16A` bytes). It uses the standard JEDEC/AMD command set on a 16-bit bus (`AA`→`0x10AAAA`,
  `55`→`0x105554`, `80`/`AA`/`55`/`30` sector erase), which fits a 29F400BB-type bottom-boot flash
  (see `16_immobiliser.md` §8).
- **Table locations.** The tables below (`0x2F8`, `0x310`, `0x338`, `0x3B8`, `0x3F8`, `0x422`, `0x49C`, `0x4A4`) are
  in the **boot flash**: their contents are at flash `0x0xxx` in the dump, while cal `0x70310` holds unrelated
  calibration bytes. Ghidra resolves these accesses through DPP0 to `0x7xxxx`, which is why some symbols in
  `symbols/15_boot.tsv` are typed `cal 0703xx`; read those as boot offsets.
- **Write protection** is `nvm_flash_range_check` (`0x88F7E`): it tests the target against a region table (boot `0x310`)
  and against hard bounds that exclude the boot block and protected sectors, clamps the allowed chunk length, and sets a
  region code in `v_region_code` (`0xC199`). Erase uses an additional allowed-range table and the sector table at cal
  `0x338` (`nvm_erase_sector_table`).
  - Region table `0x310` (10-byte entries `{start32, end32, code, link}`): `0x00003D00-0x00003FFF` code `0x21`;
    **`0x00004000-0x00007FFF` code `0x28` (the two adaptive-NVM sectors — allowed)**; `0x00070000-0x0007EFEF` code
    `0x24` (calibration); `0x00090010-0x000EFFFF` code `0x22` (program). The only flash outside every region — and so
    the real write protection — is the boot code `0x0000-0x3CFF` plus the gaps.
  - Erase-sector table `0x338` (6-byte entries `{addr32, code, region}`) lists only `0x90000…0xE0000` (code `0x02`)
    and `0x70000` (code `0x01`). `diag_svc_erase` (`0x88B28`) selects by the `$36` setup mode (1 → program, 2 → cal),
    so **no diagnostic erase can target the adaptive sectors** — only the application's own `nvm_blk_write` can, via
    the boot services `[0x208]`/`[0x20C]`.
- **Gating:** flash ops require `v_reprog_state` (`0xF454`) `== 2` and `v_bl_flags` (`0xFD14`) bit `0x400`
  (reprogramming enabled), plus the in-RAM signature `v_flash_sig0` (`0xF3B6`) = `'S'/'e'` etc. set by the service
  handlers. `diag_cfg_session_flags` (`0x8A944`) derives `v_reprog_state`/permission from boot-block flags (`0x3FBE`, `0x3D00`).

## Checksums (matches `tools/simtec_cks`)

- `lib_crc16_a001` (`0x88932`): reflected CRC-16, poly `0xA001` — identical to `tools/simtec_cks`.
- `nvm_checksum_statemachine` (`0x886DA`): walks the **program record at `0x90010`** and the **calibration record at
  cal `0x3EE0` (`0x73EE0`)** — same records `tools/simtec_cks` reads — CRCs each listed range and compares to the stored
  value, setting status bits in `0xF3B0`. `nvm_program_valid`/`nvm_cal_valid` check the `0x90000` (`4890 4224`) and
  `0x7EFF0` (`2442 9048`) presence markers. **A flashed image must have correct CRC records and markers or the kernel
  rejects/flags it** — so `tools/simtec_cks fix` must run on any edited image before flashing.

## CAN transport

`can_init_mailboxes` (`0x896B2`) sets up the on-chip CAN (C1) message objects at `0xEF10` from boot `0x3B8`;
`can_rx_isr` (`0x89644`) drains them; `can_msg_dispatch` (`0x898B0`) routes to `tp_handler` (`0x89A1C`), a full
**ISO-TP/GMLAN transport** state machine (single/first/consecutive frames, flow control with block size and STmin,
reassembly into `0xC200`). `diag_response_build` (`0x8A566`) and `diag_service_lookup`/`diag_service_check`
(`0x8A4E0`/`0x8A53A`, permission table boot `0x422`) implement the bootloader's own diagnostic services.

## What an interrupted flash leaves behind (verified in the disassembly 2026-12-18)

The question was open in `13_0dc.md` §5.2 because we did not have the boot code then. It is answered now:

1. **The old marker is destroyed before the erase.** `diag_svc_erase` (`0x88B28`), for a valid calibration, first programs
   `0000 0000` over the marker at `0x7EFF0` (`0x88BF2–0x88BF8`, then `nvm_program_region(…, 0x07EFF0, 4)`), and only then
   erases the sector through `nvm_erase_sector_table`. The program path does the same at `0x90000`.
2. **The new marker is written last, and only after a CRC check.** The `0x2442`/`0x9048` and `0x4890`/`0x4224` constants are
   written in exactly one place, `diag_build_status` (`0x88E5A`, `0x88EFA`). It runs from the `$36` mode-5 (verify) request.
   It writes the cal marker only if the marker is still blank (`FFFF FFFF`), the CRC state machine found the calibration
   CRC good (`0xF3B0 & 9 == 9`) and the three ID blocks are intact (`nvm_cfg_validate` = `0x20`). Mode 5 answers NRC `0x31`
   unless both markers and the ID blocks are good (`v_prog_status & 0x80`).
3. **Without a valid marker the application never starts** (`bl_start_select` above). So a power cut, a dropped CAN link, a
   tool crash or a bad CRC at any point between erase and verify leaves the ECU in the boot loader at the next power-up,
   with the previous calibration gone and no injection. The car does not start, but the ECU can be flashed again over the OBD port.
4. **Reflashing a stranded ECU needs nothing new.** `bl_main_loop` arms `bl_sec_delay_arm` (because bit `0x800` is set), so
   the boot `$27` answers NRC `0x37` for about 12 s, then accepts `27 01` / `27 02 <key>` (with `0x3D00 = 0xFF00`, so
   `v_reprog_state` starts at 1 and the `$27` raises it to 2). `diag_session_init` sets `0xFD02` bit 13 and `$34` sets
   `0xFD14` bit 8, the two other conditions `$36` checks. The sequence is the same as phase B below, without `$A5`.
5. **A marker that is only half written** (power lost during the 4-byte write) reads as neither valid nor blank. The
   next erase skips step 1 (`nvm_cal_valid` ≠ 1 jumps straight to the erase) and clears it.
6. **The sector holds nothing else.** In the forum dump `0x7EFF4–0x7FFFF` is all `FF`, and the calibration file covers
   `0x70000–0x7EFEF` (`0xEFF0` bytes), so erasing the cal sector and rewriting the file loses nothing.
7. **The download cannot reach the boot or adaptation sectors.** `diag_svc_request_download` and `diag_svc_transfer_data`
   accept only targets whose region code has bit 1 (program, `0x22`) or bit 2 (calibration, `0x24`). The boot area
   `0x3D00–0x3FFF` (`0x21`) and the immobiliser/adaptation sectors `0x4000–0x7FFF` (`0x28`) are in the region table but
   are refused there, and the erase table holds only `0x70000` (cal) and `0x90000–0xE0000` (program). The one boot-loader
   path into the boot sector is `$3B` DID `1F` (`0x3D22`), which a calibration flash never needs.

What this does **not** cover: a fault in the flash chip itself, a supply dip that corrupts a write without a reset, or a bug in
the boot loader's own CRC state machine (`tools/simtec_cks` reproduces its CRC on all ten stock calibrations, and the garage
reflash on 2024-02-23 ran this same boot loader). The C167 bootstrap loader stays the last resort for those.

## Brownout / watchdog

`bl_main_loop` (`0x8947C`) enables reprogramming, inits Timer T1 and the ADC, then loops: services the watchdog, averages
the programming-voltage ADC into `v_prog_voltage` (`0xC19E`), and **if it falls below `0xD0` it counts down and does a
software reset** — brownout protection during flashing. Relevant to bench recovery: hold a stable supply while flashing.

## Security access (`$27`) — analysed 2026-12-12, cross-referenced with the forum dump's boot block

**The boot/flash kernel contains no seed→key.** The flash kernel's gate is purely session flags (`v_reprog_state==2`,
`0xFD14` bit `0x400`) + the address-range tables. Security access (`$27`) is enforced by the **application** diag layer,
which sets those flags once a level is unlocked.

The `$27` handler is `diag_svc_27` (`0x0ADA2C`, master DH project `proj`, our own `O758301C`), decompiled in full. It is
**not an algorithm — it is a static stored challenge/response**:
- A level table in the boot block: level sub-function IDs at `0x49C`/`0x49D`, seed lengths at `0x49E`/`0x49F`, and two
  16-bit far pointers at `0x4A0`/`0x4A2`. Each pointer addresses a `[seed bytes][key bytes]` pair (each `len` long) in
  the boot block (seg 0, `0x0000–0xFFFF`).
- `27 01` (request): copies the stored **seed** to the response. `27 02` (send key): compares the received key byte-wise
  against the stored **key** (the bytes right after the seed). The ECU itself does **not compute** the key — it stores a
  precomputed response. But that stored response is **not arbitrary: it equals `f(seed)` of the GM/TIS2000 seed→key
  algorithm** (recovered below, 2026-12-12), so the key is fully derivable from the seed on the PC side. Each production ECU always
  returns its own fixed 2-byte seed, and therefore always expects the same derived 2-byte key.
- Wrong key → NRC `0x35`; attempt counter `0xF3BB` then lockout `0xF3BA` (NRC `0x37` until a delay): effectively **2 tries
  per window**, so brute force of the 2-byte key (~65536) is impractical.
- Special levels: `27 A9` → level 1 via `0xFD2A.2`; `27 AA` → 4-byte key, byte `i` compared with `[0xCCEE] + i`
  (the last Car Pass digit + `i`, e.g. `34 35 36 37` for `"1234"`). It grants the same mask `0x04` as `27 01`, so it adds
  nothing (`16_immobiliser.md` §7).
- Whether the ECU is secured at all is decided at init (`diag_init 0x0AD4BA`) from boot bytes: `0x03FBE == 0xFF` → level 1
  auto-unlocked, `0x03D00 == 0xFF` → level 2 auto-unlocked. Production ECUs are secured (returning a non-zero seed,
  which `diag_svc_27` only does when the level is *not* already unlocked), so these bytes are not `0xFF`.

**Reference full-dump cross-reference (boot block contains the stored pairs):**
- Each ECU stores its own per-ECU `27 01` (2-byte seed + 2-byte key) and `0xFD` (4-byte seed + 4-byte key) pairs in the boot block.
- Testing a real Z18XER full dump's stored `(seed, key)` pair against TIS2000's `DllSecurity.dll` identified the exact GM algorithm variant (`0x0A`, below), verified independently on a live Z16XER ECU.

### Seed→key RECOVERED (2026-12-12) — read-only, from `DllSecurity.dll`

The GM/TIS2000 seed→key algorithm lives in **`cosids/bin/DllSecurity.dll`** (the component TIS2000's *Security Access
(Enable Programming)* uses; the Tech2 card image explicitly delegates to it). Extracted from the OP-COM XP image
([[opcom-xp-vm]]) and reversed. The exported method is
`long CSecurity::SetSeedAndGetKey(unsigned short seed, unsigned short variant, unsigned short *key)`.

It is a tiny **table-driven opcode VM**. The `variant` selects a 13-byte row in one of two 256-row tables in `.data`
(`0x10003011` for variant high-byte ≠ 3, `0x10003d11` for high-byte == 3; **row = variant low byte**). Each row is four
3-byte micro-ops `[opcode][operand:BE16]` applied to a running 16-bit value seeded with `seed`. Opcodes seen: `0x14`
add, `0x98` sub, `0x52` or, `0x37` and, `0x05` byteswap, `0x75`/`0xf8` add/sub of byteswapped operand, `0x6b` ror,
`0x2a` not/negate, `0x7e` swap-then-add, `0x4c` rotate (implemented with `pow`/`_ftol`, threshold `2^15`, modulus
`2^16`); unknown bytes are NOP.

**Method:** emulated the DLL faithfully with Unicorn (calling the internal worker at RVA `0x10e2` directly, hooking only
`pow`/`_ftol`), then **brute-forced `variant` against a known `(seed, key)` pair from a full dump**. Exactly one row matches:
**variant `0x0A`** (Simtec 75 family — the forum dump is a Simtec 75, as is our DH). That row decodes to:

```
v = (seed + 0x42C4) & 0xFFFF      # op 0x14
v = (v    - 0xB6BC) & 0xFFFF      # op 0x98
v = rol16(v, 5)                   # op 0x4c  (count 5, thresh 2^15, mod 2^16)
key = (swap(v) + 0x302C) & 0xFFFF # op 0x7e  (swap = byteswap; operand hi>=lo → +0x302C)
```

A pure-Python reimplementation of this closed form is **byte-exact identical to the DLL over all 65536 seeds** (0
mismatches). Tool: `python3 -m tools.simtec_seedkey` (default variant
`0x0A`; `--emulate <dll>` re-runs the DLL to re-verify; `--find-variant SEED KEY` re-derives the row).

This pure PC-side computation overturns the earlier "not derivable" note (which only tried simple
constant-free transforms; the real `f` is this 4-op program with embedded constants) and was verified live on a Z16XER ECU (`27 02 <key>` → `67 02` on the first try).

## The full SPS reprogramming sequence (app + bootloader) — decoded 2026-12-12

Reprogramming is **two phases in two different pieces of firmware**, and the two SPS scripts we have
(`sps/o7516_a3.utl`, `sps/o7518_a1.utl`, byte-identical; decode with `python3 -m tools.sps_utl`) are GM's high-level
recipe for the **calibration** job. The `.utl` is a 16-byte-record bytecode (`idx, opcode, params, next-idx,
fd<ok>/ff<err>` branches); its params reference GM's parameter DB, so it gives the **service order**, not the literal
CAN frames. The frames come from the ECU handlers reversed above and in `notes/05_0aa.md`.

**Phase A — application (engine ECU running its normal `O758301C`):**
1. **Power-up delay:** `$27` is refused with NRC `0x37` for the first ~11 s after KL15-on (`diag_sec_boot_lock`/
   `diag_sec_boot_delay` set `0xF3BA` 1→2→4; `diag_svc_27` returns `0x37` until `0xF3BA & 4`). The `.utl` handles this:
   record `[03]` `$27` branches on `0x37` to the retry loop `[04]`.
2. **`$27` SecurityAccess** (`diag_svc_27 @ 0x0ADA2C`): `27 01` → `<seed>`; `27 02 <key>` → unlock
   (`tools/simtec_seedkey`). Wrong key: 1st → counter `0xF3BB`, 2nd → lockout `0xF3BA` + NRC `0x35`/`0x37`
   (**two tries per window**). A successful unlock sets `v_diag_sec_state` and, together with the programming
   counter `0xC8A1`/boot flag `0x3D00`, promotes `v_reprog_state` (`0xF454`) toward `2`.
3. **`$A5 03` enableProgrammingMode** → `sys_reprog_enter (0x0DFA10)`: **only if the engine is stopped**
   (`v_crk_sync_state` 0 or 5; else `v_reprog_refused=1`). It sets `ADDRSEL2=0x402` and calls `sys_hw_shutdown`
   (all injectors/outputs off), then far-jumps through the boot vector `[0x200]` into `bl_main_loop` (no reset: RAM, the security state and the download enable survive, see 13_0dc.md §5.1). `nvm_reprog_save (0x0E0514)` writes an
   entry marker to NVM. Note the application's own `$34` is a stub — `diag_svc_34 (0x0ADDF4)` **always** returns
   NRC `0x22` — so the download cannot happen here; you must be in the boot loader.

**Phase B — boot loader (segment 8, the forum dump is our window into it):**
4. **Security in the boot loader uses the SAME key.** The boot loader has its own full diagnostic stack — service
   table at boot `0x422` (13 entries, 6 bytes each: `<handler far ptr:4><svc><perm>`, count at `0x470`): `1A 20 28 27
   34 36 3B 3E A2 A5 31 3D AE`. Its **`$27` (handler `0x8A984`) is structurally identical to the app's and reads the
   same level table at `0x49C`/`0x4A0`/`0x4A2`**, so the same per-ECU seed/key pair. `$34` (handler `0x8AC66`)
   carries permission `0x04` = **security level index 1 = the `27 01` level** (level ids `fd 01` at `0x49C`: index 0 =
   id `0xFD`/4-byte immobiliser key, index 1 = id `0x01`/2-byte, seed/key via variant `0x0A`). So the same `27 01` key
   unlocks exactly the level `$34` needs — confirmed from both the app and the boot `$27`. (The `stub_ret1_a..d`
   functions are a *separate*, disabled per-variant algorithm hook, not the security gate.) The `.utl` does `$27` once
   (`[03]`); whether the unlock must be repeated after the `$A5 03` reset (RAM is preserved on the warm-boot path, so
   likely not) is the one live-confirm item here.
5. **`$34` RequestDownload** — exact frame `34 00 <size24-BE>`: request length 5, byte 0 must be `0x00` (format =
   uncompressed, else NRC `0x12`), bytes 1..3 = 24-bit **total size** → `0xF390/F391/F392`. Core `diag_svc_request_download
   0x88C3A` range-checks and sets `0xF3BD`.
6. **`$36` TransferData — two frame forms** (wrapper `0x8ACDC`):
   - **Setup/erase frame `36 80 <addr24-BE> <mode>`**: byte 0 = `0x80` (address present); bytes 1..3 = 24-bit start
     **address** → `0xF44C/F44D/F44E`; byte 4 = `mode` **1 = program region, 2 = calibration, 5 = verify/checksum**.
     It then **erases** that region (`diag_svc_erase 0x88B28`) and arms the download (`diag_svc_request_download`,
     sets `fd14.9`). Long erase → NRC `0x78` "response pending". Note: `diag_svc_36_boot` swaps the number before the
     erase (frame mode `1` → `diag_svc_erase(2)` = program sectors, frame mode `2` → `diag_svc_erase(1)` = the cal sector,
     matching the erase-table codes `0x02`/`0x01`). So in the frame, **2 = calibration**; a frame with mode `1` erases the
     whole program. The address in the same frame selects the write region separately, so a flasher must send both
     correctly (mode `2` with address `0x070000`).
   - **Data frame `36 00 <addr-echo:3> <data…>`**: byte 0 must be `0x00` (frame type = data; `0x80` would be another
     setup), bytes 1..3 are **ignored by the ECU** (it programs from its own running address counter `0xF44C`, so these
     are just a redundant address echo), data starts at offset +4, payload length = `len − 5`, checked against the
     remaining size. Programs via `diag_svc_transfer_data 0x88C8E` → `nvm_program_region 0x8866E` →
     `nvm_flash_program_block` → `nvm_flash_exec_from_ram 0x8857E`, which **copies the caller's flash routine and the command word
     (boot `0x8943C`) into RAM, services the watchdog, runs it (`FUN_00C000`) and wipes the RAM copy** — erase/
     program must execute out of RAM, not the flash being written. Writes the `0x53 'S'` / `0xAC` / `0xCA` flash
     signature. When the remaining size hits 0, clears `fd14.9` and finalizes (`diag_svc_transfer_exit 0x88D8A`).
7. **Write protection is enforced, not optional:** `nvm_flash_range_check (0x88F7E)` clamps every chunk to the allowed
   region table (boot `0x310`) and **excludes the boot block and protected sectors** — a stray address is rejected with
   NRC `0x31`, it cannot brick the boot loader. Brownout: `bl_main_loop` resets if programming voltage `0xC19E` < `0xD0`,
   so **hold a stable ≥ ~12 V supply** throughout.
8. **`$3B` WriteDataByIdentifier** — boot handler `0x8AEA4` looks the DID up in a 6-byte-entry table at boot `0x4A4`
   (`<DID><len><addr32>`, `0xFF` terminator) and writes the payload to that **fixed program-area flash address** via
   `nvm_program_region`. The entries: `1E`→`0x9004C` (1B, the program-valid flag just before the `"O758301C"` id
   string), `FB`→`0x90110` (2B), `98`→`0x9012B` (10B), `99`→`0x90135` (4B) — i.e. the program id / compatibility /
   marker fields. DIDs `1F`→`0x3D22` (2B, boot block) also exists but isn't in the `.utl`. The `.utl`'s second routine
   DIDs `90`/`41` are **not** in the boot table — `90` is the GMLAN VIN DID, written in the *application* context after
   programming (app `$3B`), not by the boot loader.
9. **`$1A` ReadDataByIdentifier** (`.utl` `[17]`, DID `1D`): read-back **verify**.
10. **Checksums/markers:** `nvm_checksum_statemachine (0x886DA)` CRCs the program record (`0x90010`) and calibration
    record (`0x73EE0`) and checks the `0x90000`/`0x7EFF0` presence markers; a bad CRC/marker is rejected. So any edited
    image **must** be run through `tools/simtec_cks fix` first.

**The three open questions are now resolved (2026-12-12):**
- **`$36` data-frame header** — it is `36 00 <3-byte address echo>`; the ECU ignores the echo and programs from its own
  `0xF44C` counter. Fully accounted for.
- **`$3B` DID payloads** — the boot DID table at `0x4A4` maps each DID to a fixed program-area flash address (step 8);
  they are program id / marker fields, not anything that affects the calibration we would edit.
- **`$27` after the reset** — there is *no* RAM-wiping reset in the normal programming entry. The warm-boot magic
  (`A55A`/`C956` at `RAM[0]/[2]`) that `sys_reset_init` checks is **never written by the app or by diagnostics**
  (only an on-chip-BSL / recovery path sets it). Segment 8 is a **resident kernel**: at reset it runs the RAM test and
  `bl_main_loop` (called at `0x88048`), which runs the application via `prog_entry_table` and handles programming in the
  same RAM context. `$27` sets `v_diag_sec_state 0xF433`, which **both** the app and boot `$27` read — so security is
  granted **once** and persists; `$34`'s permission check sees it. The `.utl` issuing `$27` a single time is consistent.

**Completeness sweep of the boot block (segment 8) — nothing material missed:**
- All 73 segment-8 functions are named (`symbols/15_boot.tsv`), plus (2026-12-18) the ten boot service handlers that had
  no Ghidra function: `$1A` `0x8A86A`, `$20` `0x8A92C`, `$28` `0x8AC32`, `$3B` `0x8AEA4`, `$3E` `0x8AF7A`, `$A2` `0x8AFAC`,
  `$A5` `0x8B002`, `$3D` `0x8B06A`, `$31` `0x8B126`, `$AE` `0x8B1D4` (see "Boot service handlers" below). `0x88000` has no function in
  Ghidra and is the start decision `bl_start_select`; `lib_far_jump_r5r4` is the jump into the application;
  `bl_sec_delay_arm`/`_tick` are the `$27` power-up delay. Empty: `diag_nop`, `nvm_finalize_nop` (both a bare
  `rets`) and `stub_ret1_*` (`movb RL4,#1; rets`).
- `stub_ret1_a..d (0x89140..)` are a **disabled** per-variant algorithm hook (always return 1) — not a security gate.
- `cal_variant_check (0x8B1FC)` is a calibration-compatibility guard (the forum dump looks for its own `MT`/Z18XER
  broadcast code, CRCs a range, runs a RAM routine). It has **no callers** in the forum dump — not in the active flash
  path here. Our DH boot block would gate on DH-compatible cals; since we would only ever flash matching DH files, this
  is not a concern, but it is why flashing a *wrong-variant* calibration would be rejected.
- The `0x904EA` block (406 B, "high-entropy, unreferenced") is **byte-identical between the forum dump and our `O758301C`**,
  so it is a **family-constant** table/routine, **not** per-ECU key material. (Also confirms our program file loads at
  `0x90010`.)
- Flash write mechanism fully traced end to end: `diag_svc_transfer_data → nvm_program_region (0x8866E) →
  nvm_flash_program_block → nvm_flash_exec_from_ram (0x8857E)` → RAM routine `FUN_00C000`, with the write-protection
  range check and brownout monitor as described above.

**Backup implication:** a true un-brick backup needs both a full read (our car's boot block included — needs the `$23`
security unlock we now have, or a bench read) **and** a proven restore path. Phase B above *is* the restore path (SPS),
so a verified backup + this sequence + the C167 bootstrap as last resort is the recovery plan. For a calibration-only
flash the backup is simply the stock `SA58300A.dr` from SPS: the flash never touches the program, the boot block or the
adaptation/immobiliser sectors, and an interrupted flash leaves the ECU in the boot loader (section above).

## Boot service handlers (disassembled 2026-12-18)

The boot loader's own service table (boot `0x422`, `<handler:4><svc><perm>`). Only `$27 $28 $A5 $34 $36 $A2 $3E $20` are
used by a calibration flash (`tools/simtec_flash`, [docs/SIMTEC75_FLASH.md](../../../../docs/SIMTEC75_FLASH.md)).

| Svc | Handler | Perm | What it does |
|---|---|---|---|
| `1A` | `0x8A86A` | 07 | DID table at boot `0x472` (`{did,len,ptr32}`, same in our boot and the forum dump): `1C` = 189-byte "Siemens SIMTEC SW-Team: …" credits string, `1D` (2 B), `92` = `SIEM 0100`, `B0` = `11` (the ECU's diagnostic address, as in the `.utl`'s `11 F1`), `C2` = 12 B at `0x3FDA`, `CC` = `0000C7AA`. Unknown DID → NRC 31. |
| `20` | `0x8A92C` | 07 | Download enabled (`0xFD02` bit 13) → software reset, no reply; otherwise NRC 22. |
| `28` | `0x8AC32` | 07 | Sets `0xFD02` bit 15, reloads the session timer, `68`. |
| `27` | `0x8A984` | 07 | Same seed/key as the application; NRC 37 until the power-up delay ran out (cold boot loader ~12 s). |
| `34` | `0x8AC66` | 04 | Needs bit 13 and security; `34 00 <size24>` → `74`. |
| `36` | `0x8ACDC` | 07 | Setup/erase `36 80 <addr24> <mode>` (2 = calibration, 1 = program, 5 = verify) and data `36 00 <echo3> <data>`. |
| `3B` | `0x8AEA4` | 07 | DID table at boot `0x4A4`; programs flash. `1F` → `0x3D22` is in the boot sector: never send it. |
| `3E` | `0x8AF7A` | 07 | Reloads the 5.07 s session timer, `7E`; no reply to the functional form on `0x101`. |
| `A2` | `0x8AFAC` | 07 | `E2 00` both valid, `E2 01` program invalid, `E2 02` calibration invalid. |
| `A5` | `0x8B002` | 07 | Needs `$28`. `01`/`02` → `E5`; `03` (after `01`/`02`) enables download, no reply. |
| `31` | `0x8B126` | 02 | Routine `FA`: with reprogramming active runs `cal_variant_check` (a RAM routine loaded with `$3D`), otherwise far-jumps through `[0x8434]`. |
| `3D` | `0x8B06A` | 02 | Writes RAM `0xC300-0xC705` only (NRC 22 outside, 79 on a length mismatch). |
| `AE` | `0x8B1D4` | 04 | Only `AE A1 xx`: sets `0xF449 = 0xAA`. |

**Session timer and the erase.** The 10 ms session tick (`0xC17C`) and the 1 ms time base live in `bl_main_loop`
(`0x8947C`), which polls the 16-bit Timer T1 and catches up one 1 ms step per pass. A handler that blocks (the sector
erase runs from RAM until the flash reports done) stops the loop, and afterwards the 16-bit difference lets it catch up
at most ~0.17 s. So the 5.07 s session cannot run out during an erase, however long it takes. The verify CRC
(`nvm_checksum_statemachine`, called once per loop pass) is incremental, so the session timer does run during it.

## Seen on the car during the first flash (2026-12-18)

- `$A5 03` from the application: the boot loader answered about 2.5 s later (`7F 01 11` to OBD `01 00`, `7E` to `$3E`), with
  security kept and `$A2 = 00`.
- Boot `$A5 01` answers `E5 01` (echoes the sub-function); the application answers a bare `E5`.
- Erase of the calibration sector: one `7F 36 78`, `76` after 0.62 s. Flow control for `$36` data is `30 00 00`.
- **The verify CRC takes 8.0 s** (`$36 … 05` → `78` at +0.01 s, `76` at +8.04 s), longer than the 5.07 s session. When nothing keeps
  the session alive, it expires during the CRC, `diag_session_init` (`0x8A6D2`) zeroes `0xFD02` (pending bit 2 and download
  enable bit 13), and the verify never answers: the marker stays blank, `$A2 = 02`, and `$36`/`$20` then get NRC 22. A functional
  `101#FE013E` every 2 s keeps the session alive **and leaves the pending verify alone**: the `76` then comes by itself. (Reading
  `0x8A566` alone suggested that a new request replaces the pending SID; for the functional `$3E` it does not, probably through the
  one-slot functional buffer in the transport code at `0x089F4x`, `0xF419`/`0x73420`.)
- After a session expiry the written data stays in flash and the CRC flags in `0xF3B0` survive. Security, `$28`, `$A5 01/03` and
  `$34` re-arm the state the verify needs (`0xFD02` bit 13, `0xFD14` bit 8) without erasing, and the verify then marks the existing
  data valid if its CRC is right (`tools.simtec_flash finish`).

