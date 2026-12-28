# 16 — Immobiliser: what the ECU stores, how it talks, and what a spare ECU needs

**Rewritten 2026-12-12** after a verification pass against the disassembly. The first version of this
note had several conclusions that do not survive a closer look: it said a used ECU's Car Pass does not
matter, that the `0xA8A8` "learn door" is a calibration byte, that the CAN learn accepts a block from
anyone who knows the ECU's code, that the Car Pass digits read `"7880"` in the Z18XER forum dump, and that the
exchange could be sniffed on MS-CAN. All five are wrong; the corrected picture is below. Each claim
here gives the address it rests on.

Sources: our own program `O758301C` (master Ghidra project `proj`, `dec.sh`/`dis.sh`), and a Z18XER
full-flash dump found on the NefMoto forum (`../../forum_z18_o7581/`, project `proj_z18`). That dump is
**not** an ECU we own and not the spare we plan to buy; it is called "the forum dump" below. The immobiliser code is the same
in both programs: the `$AE` CPID table (`0x91796`) and its handlers are byte-identical, and
`can_rx_488`, `imm_diag_write_check`, `imm_diag_enable_learn` and `imm_diag_clear_immo_dtcs` differ only
in relocated RAM buffer addresses (`0xD124` vs `0xD122`). So what follows holds for a Z16XER or a
Z18XER Simtec 75 ECU.

Cross-refs: [`13_0dc.md`](13_0dc.md) §4 (adaptive flash block, `nvm_load_imm`), [`05_0aa.md`](05_0aa.md)
(CAN table, `imm_*`), [`06_0b2.md`](06_0b2.md), [`07_0b7.md`](07_0b7.md) (`$3B`/`$AE`),
[`15_boot.md`](15_boot.md) (boot block, `$27`). Tool: `python3 -m tools.simtec_immo <dump.bin>`.

## 1. Short answer: can a second-hand ECU become a spare for this car?

**Yes.** The pairing (code, counter, 40 bytes of secrets) lives only in the adaptation sectors, flash
`0x4000-0x7FFF`. The program and calibration are not involved, so a used ECU of the same hardware can
take our SPS files and then needs only its adaptation data replaced. There are three workable ways to do
that, plus one that only works on an unusual ECU (§8):

1. **Bench clone.** Read our ECU's full 512 KB flash through the C167 bootstrap loader and write it to
   the spare. The spare becomes an exact copy, including the boot-block seed/key, so it should simply
   start. This is also the only way to get a complete backup of our ECU (`$23` cannot read the
   adaptation sectors, §7).
2. **Reset over CAN with the spare's own Car Pass, then learn.** `$AE 6E` with the spare's code wipes
   its stored code (§6). It will then accept a new block on CAN `0x488` (`$3B 63`, §5). That block can
   come from the car's immobiliser unit during a Tech2/OP-COM "program" procedure, or we can send it
   ourselves after exporting it from the original ECU with `$3B 6C` and its Car Pass (§5).

3. **Read the spare's Car Pass over CAN with a patched program, then do route 2** (§8 route D). The spare
   gets our SPS program with one row of the `$23` window table changed, so `$23` can read the adaptation
   sectors. That reveals its Car Pass without opening it. Then flash the stock program and continue as in
   route 2. Everything goes through the ECU's connector on a bench.

So the spare's own Car Pass saves a step, but **a spare without it is still usable** without opening the
case. Brute-forcing the code is not an option (§6: the lockout re-arms at every power-up).

## 2. The parties and the bus

- **The engine ECU is on HS-CAN only.** Its CAN ID list (`0x93178`, 32-bit words, in message-object
  order) is `0x150 0x518 0x382 0x380 0x488 0x7E0 0x101 0x7E8 0x5E8 0x102 0x110 0x120 0x300 0x1A0 0x410
  0x510 0x301 0x480 0x490 0x7DF 0x381`. Of these, **`0x488` is received; `0x480` and `0x490` are
  transmitted** (object indices 17 and 18: `imm_tx_480` sets object `0x11`, and `imm_tx_490` and
  `diag_send_resp_3b_ae` set object `0x12`). `0x380` (received) carries an immobiliser request bit
  (byte 1 bits 6 and 7 → `imm_rx_0x380_eval`).
- So `0x488` is the other side → ECU, `0x490` is ECU → other side (responses and the secret export),
  and `0x480` is the ECU's status + challenge. None of these are on MS-CAN, so the MS-CAN traces having
  no `0x480`/`0x488` tells us nothing. `tools/opcom_mscan.py sniff` supports only `ms`/`ls`.
- **The other side is the CIM (`Opel A3300 CIM`, MC9S12DP256, SW `M10.62`/`M20.62`/`M70.62`/`M80.62` in `sps/2011/`).** Verified directly from the CIM firmware (`M10.62`, Ghidra project `~/Code/ghidra/cim/proj` with `HCS12DP` language):
  - CIM HS-CAN TX table (`0xF83F6`, 9 IDs) includes **`0x488`** (index 4, buf `0x2F2F`), **`0x381`** (`0x2F21`), and **`0x380`** (`0x2F19`, ignition/terminal state in byte 1 bits 6–7 via `FUN_0ed9e7`).
  - CIM HS-CAN RX table (`0xF846E`, 24 IDs) includes **`0x490`** (index 5, buf `0x2EE9`) and **`0x480`** (index 6, buf `0x2EE1`).
  - All four `x.62` CIM variants (`M10.62`, `M20.62`, `M70.62`, `M80.62`) have the same CAN IDs, `$3B 60–6D` table, and `0x488`/`0x490` frame builders.

## 3. What is stored

`nvm_load_imm` (`0x0DCFB4`) restores the immobiliser group from data offset `+0x00..+0x9D` of the newest
valid adaptive-NVM slot (flash sectors `0x4000`/`0x6000`, 4 × 2 KB slots each; slot format in
`tools/simtec_immo.py` and [`13_0dc.md`](13_0dc.md) §4).

In the forum dump (the real 512 KB image), sector A (`0x4000`) is erased and sector B holds slots `0x6000`
(counter `0x46A5`) and `0x6800` (`0x46A6`, active). Both pass the slot CRC (CRC-16/ARC, seed `0x000F`,
over `+0..+0x569`, stored at `+0x7E2`). (The 1 MB Ghidra remap pads `0x4000` with `0xFF`; do not check
the adaptation sectors there.)

| field | RAM | layout / example in active slot |
|---|---|---|
| secret 16 B (CIM↔ECU cipher key) | `0xCCAD[16]` | 16-byte per-vehicle symmetric key (byte-reversed into RAM) |
| secret 12 B (transponder key backup A) | `0xCC81[12]` | 12-byte transponder secret A (byte-reversed into RAM) |
| secret 12 B (transponder key backup B) | `0xCC8D[12]` | 12-byte transponder secret B (byte-reversed into RAM) |
| env ID (static, not a counter) | `0xCCEC` | 2-byte static environment ID (e.g. `0x1011`) |
| **code** | `0xCCEE`/`0xCCF0` | 4 ASCII digits stored little-endian in memory, sent in reading order on CAN (below) |
| state | `0xCCA2/0xCCA1/0xCC80/0xCC9F` | e.g. `00 / 22 / 00 / 00`, attempts `0xCCA0 = 0x0A` (10) |
| flags | `0xCCF2` | stored `0x0000` (bits 0/1 forced on at load, then cleared because a code is stored) |
| LCGs | `0xCCF8`/`0xCCFC` | two 32-bit PRNG seeds |
| release | `0xCCA3` | `0xA5` (complement `0x5A` OK) |
| VIN | data `+0xA6` | 17-char ASCII vehicle VIN |

**Voting.** Byte arrays are stored three times as `(v, v+1, v+2)` per byte; the 16-bit counter and the
32-bit code are stored as three whole words/longs `w, w+1, w+2`. Arrays are byte-reversed into RAM.

**The code is four ASCII digits**, which is very unlikely by chance (≈ 2·10⁻⁶). **Digit order (confirmed end-to-end against CIM firmware and OP-COM traces):**
`imm_diag_write_check` (`0x0B1F80`) compares request bytes `[0..1]` (big-endian) with the word `0xCCF0`
and bytes `[2..3]` with `0xCCEE`. `imm_tx_490` sends `0xCCF0` hi, lo, then `0xCCEE` hi, lo. So on the
wire the 4-digit Car Pass is sent in **ASCII reading order** (e.g. `"1234"` → `31 32 33 34` on the bus,
stored little-endian in memory as `34 33 32 31`). In the CIM, `$3B 60` (`FUN_0eaed7`) compares the 4
diagnostic bytes verbatim against `0x2661..0x2664`, and the `0x488` TX builders (`FUN_0f6bbd`, `FUN_0f6f58`)
copy `0x2661..0x2664` verbatim into `0x488[4..7]` with no byte swap, confirming ASCII reading order across
CIM and ECU.

`nvm_load_imm` sets `0xCCF2 = stored | 3`, drops bit 0 on a secret or counter vote failure, and **drops
bits 0 and 1 whenever a code is stored** (32-bit value ≠ `0xFFFFFFFF`). Bits 0/1 therefore mean "no
code / relearn pending", and the learn in §5 depends on them.

## 4. Boot-block words that change the immobiliser's behaviour

All three readers use **`extp #0`**, i.e. physical page 0, which is the boot flash (`0x0000-0x3FFF`).
They are **not** calibration addresses (DPP0 = `0x1C` would make a plain `0x3D22` access read
cal `0x73D22`; the `extp #0` overrides that):

```
0b831a diag_3b_did63:          extp 0x0,#1 ; mov r12,0x3d22 ; cmp r12,#0xa8a8
0b1e7c imm_diag_enable_learn:  extp 0x0,#1 ; mov r12,0x3d22 ; cmp r12,#0xa8a8
0b1f80 imm_diag_write_check:   extp 0x0,#1 ; movb RL1,0x3d00 ; cmpb RL1,#0xff
```

Ghidra's decompile of `diag_3b_did63` shows `sRam073d22`; that is a mis-resolution. The other two
decompile to `DAT_003d22`. **Flashing a calibration with `0x73D22 = 0xA8A8` would have no effect.**

| boot word | forum dump | effect |
|---|---|---|
| `0x3D00` (byte) | `0x00` | `0xFF` = unsecured: `imm_diag_write_check` passes without comparing, the `0x488` learn is always accepted, `$27` level 2 auto-unlocks (`diag_init`) |
| `0x3D22` (word) | `0x0000` | `0xA8A8` = **immobiliser optional**: `imm_startup_check` (`0x0B0FEE`) clears `0xFD34.10` only if `v_imm_state == 0xCC` **and** `0x3D22 == 0xA8A8`. `imm_task`, `imm_start_check`, `imm_segment_check` and the `0x66` response all do nothing unless `0xFD34.10` is set, so `0xFD34.10` = "immobiliser active". CPID `0x7F` (sets `0xCC`, clears the immo DTCs) and CPID `0x6F` (sets `0x32`, re-activates) both require `0xA8A8`, as does `$3B DID 0x63`. |
| `0x3FBE` (byte) | `0x00` | `0xFF` = `$27` level 1 auto-unlocked |

So `0xA8A8` is an end-of-line **variant flag for ECUs allowed to run without an immobiliser**, not a
service door. A production ECU with `0x0000` has the immobiliser permanently on. The boot loader's
`$3B` DID `0x1F` writes `0x3D22` (boot DID table `0x4A4`). Flash can only clear bits, though: `0x0000`
cannot become `0xA8A8` without erasing the 16 KB sector that also holds the reset vectors. Only an ECU
that still reads `0xFFFF` there could be changed.

## 5. CAN protocol (`0x380` / `0x480` / `0x488` / `0x490`)

### Every start: challenge and response

1. Another module requests the immobiliser check (`0x380` byte 1 bits 6 and 7, or `imm_task` at
   start).
2. The ECU sends **`0x480`**: counter `0xCCEC` (2 B), status `0xCC9E`, `0xCC9D`, and a 4-byte challenge
   `0xCCBD..0xCCC0` from `imm_challenge_gen` (`0x0E0C22`). The challenge comes from two LCGs salted by a
   start counter burned into flash each start, so it never repeats. In parallel the ECU computes the
   expected answer `0xCCC5..0xCCC8` with its cipher (`imm_crypto_task`, 8-round steps, S-box `0x904F2`,
   key from the stored secrets).
3. The other side answers on **`0x488` as a single frame `07 66 b2 b3 r0 r1 r2 r3`**. If `r0..r3`
   equal the ECU's own result, and `0xCCF2.1` is clear (a code is stored), the ECU sets
   `0xCCA3 = 0xA5`. That releases the engine.

**The secrets never cross the bus during a normal start.** A passive capture of a start gives the
challenge and response, not the block.

### Engine stopped: the `$3B` messages on `0x488`

Everything below requires **`0xFDBE.0` = engine stopped** (ignition on, engine not running; meaning
established in [`06_0b2.md`](06_0b2.md)). The frames are ISO-TP-style. The first frame is
`10 30 3B <type> c0 c1 c2 c3` (48-byte payload, `3B` = WriteDataByIdentifier), followed by consecutive
frames `21..26`. Single frames are `07 3B <type> …`. Responses (`7B …` / `7F 3B nrc`) go out on `0x490`.

| type | direction | what the ECU does |
|---|---|---|
| `0x61` verify | → ECU, 48 B | Code `c0..c3` goes through `imm_diag_write_check` (counts as an attempt). Then env ID `0xCCEC`, `0xCC81[12]`, `0xCC8D[12]`, and `0xCCAD[16]` (`0xCCAD..0xCCBC`, reversed per array) are compared byte by byte with the ECU's own block. All equal → `7B` response bit `0x20` and a `0x480`. Nothing is changed. |
| `0x63` **learn** | → ECU, 48 B | Frames are buffered at `0xC27F`. On the last frame the block is adopted only if **`0xCCF2 & 3 ≠ 0` (no code stored) or boot `0x3D00 == 0xFF`**, otherwise it is refused (response bit 4) without any compare. When accepted, `imm_diag_write_check` passes trivially (stored code = `0xFFFFFFFF`), then `imm_load_secret_block` (`0x0B1ED6`) takes **code, env ID and all secrets from the frame**, clears `0xCCF2.0/1`, and the block is saved with the next NVM write. |
| `0x6C` **export** | → ECU, single frame, code in bytes 4..7 | `imm_diag_write_check` on the code. If it passes, `imm_tx_490` sends **the whole block on `0x490`**: `10 30 3B 6C <code>`, then `21..26` with `0xCCEC`, `0xCC81[12]`, `0xCC8D[12]`, `0xCCAD[16]`, in the same layout as a `0x61`/`0x63` request. |
| `0x66` | → ECU, single frame | The start response above (not gated on `0xFDBE.0`; needs `0xFD34.10`). |

### CIM side (`M10.62`, verified in Ghidra)

- **RAM secret block (`0x2246..0x226F`, 42 B, EEPROM block `0x37`) and Car Pass (`0x2661..0x2664`, EEPROM block `0x48`):**
  - `0x226E..0x226F` = 2-byte ECU Environment ID (= ECU `0xCCEC`). **Neither CIM nor ECU ever increments it.** On each `0x480`, `FUN_0f6b70` compares `0x480[0..1]` against `0x226E..0x226F` and mirrors mismatch into `DAT_002640` bit 7 (`0x488` byte 3), which does not block engine release (`can_rx_488` stores it in `0xCC9B` only).
  - `0x225E..0x226D` (16 B) = ECU `0xCCAD[16]` reversed. This is the **only** secret used by the CIM↔ECU challenge-response cipher (`FUN_0ecfa8`, with 4-byte challenge `0x480[4..7]` and ASCII salt `"OPEL"` at `0x26E6..0x26E9`).
  - `0x2252..0x225D` (12 B = ECU `0xCC81[12]` reversed) and `0x2246..0x2251` (12 B = ECU `0xCC8D[12]` reversed) = transponder (Hitag2/PCF7946) keys (`FUN_0e948f`), backed up in the ECU solely so a replacement CIM can recover them via `$3B 6C` without re-cutting keys.
- **No rolling-counter / LCG tracking on CIM:** `FUN_0f6fdb` only compares `0x480[4..7]` against the previous challenge in RAM (`0x2E82..0x2E85`), which is zeroed at every boot (`FUN_0f70c3`) and immo reset (`FUN_0eab3b`). EEPROM block `0x53` is written once after `$3B 6C` import and never checked at start. **A stale bench clone (Route A) will therefore start normally.**
- **CIM diagnostic `$3B 60–6D` table (`0xE1D90`, dispatched via `0xE239A` → `FUN_0eb633`):**
  - `3B 60 <pin4>` (`FUN_0eaed7`, no security gate): verifies 4-byte Car Pass against `0x2661..0x2664` (10 attempts in `0x2633` / EEPROM `0x61`, lockout timer in `FUN_0eabc6`). On match, clears `0x2636.6` and sets `0x2635.0` (unlocking `sec=1` services).
  - `3B 61` (`FUN_0eb1ad`, `sec=1`): puts CIM in `DAT_002e62 = 3`, `DAT_0025cb = 8` → `FUN_0f6bbd` sends `0x488` `$3B 61` verify (7 frames) to the ECU and reports `0x490` status. Read-only check.
  - `3B 63` (`FUN_0eb1e9`, `sec=1`, engine stopped): puts CIM in `DAT_002e62 = 3`, `DAT_0025cb = 6` → `FUN_0f6bbd` sends `0x488` `$3B 63` learn (7 frames) with CIM's Car Pass and 42-byte secret block to marry a virgin/reset ECU. **Confirms Route B'.**
  - `3B 6C` (`FUN_0eb23b`, `sec=1`, engine stopped): puts CIM in `DAT_002e62 = 3`, `DAT_0025cb = 7` → `FUN_0f6f58` sends `0x488` `07 3B 6C 00 <pin4>`, receives the ECU's 7-frame export on `0x490` (`FUN_0f6d55`), and writes it to EEPROM `0x48`/`0x37` (for replacing the CIM while keeping the existing ECU).
  - `3B 62 <pin4>` (`FUN_0eaf89`): programs Car Pass into a virgin CIM (`0x2641.1 == 0`).
  - `3B 6D` (`0xEB9D4`): resets CIM Car Pass (`0x48` erased, `0x2661..0x2664 = FF`).
  - `3B 66` (`0xEB874`): re-transmits current `0x488` TX buffer (`0x2E66`). `3B 67`/`69` (`FUN_0eae86`): transponder learn; `3B 68` (`FUN_0eb079`): erase all keys.
- **No non-invasive CIM path for a locked used ECU without its Car Pass:** the CIM never sends `$AE 6E` (reset) to the ECU and has no service to clear or read a locked ECU's secrets without its code. Routes A (BSL) or D (patched `$23` read) remain necessary only when a used ECU arrives un-reset and without its Car Pass.

So **a used ECU cannot be re-learned over CAN while it still holds a code.** The learn only works on a
virgin ECU or after the code has been wiped (§6). The export means that anyone with an ECU's code can
read that ECU's secret block over CAN, without opening it.

## 6. The code check, and the `$AE` immobiliser controls

### `imm_diag_write_check` (`0x0B1F80`)

- Passes without comparing if boot `0x3D00 == 0xFF` or if no code is stored (`0xFFFFFFFF`).
- During a lockout (`0xCC9D.2`) it refuses without counting: NRC `0xA4` via `$AE`, response bit 3 via
  `0x488`.
- **Mismatch:** `v_imm_attempts` (`0xCCA0`, starts at 10) is decremented, the lockout timer `0xF676` is
  loaded from table `0x90C0C[attempts]`, `0xFD34.15` and `0xCCF2.2` are set, and
  **`nvm_adapt_block_rewrite` (`0x0B2190`) rewrites the adaptation flash block straight away** (NRC
  `0x78` "pending" while it does) so the lost attempt survives a power cycle. **A wrong guess is a flash
  write, not a read.**
- Match: attempts back to 10, lockout bit cleared. RAM only, no flash write.

Lockout table `0x90C0C` (index = attempts left after the failure), in timer `0x44` ticks (1 s according
to its symbol, low confidence): attempts 10..8 → `0x000F` (15), 7 → 300, 6 → 600, 5 → 1200, 4 → 2400,
3 → 4800, 2 → 9600, 1 → 19200, 0 → 38400 (≈ 10.7 h). `imm_lockout_timer_cb` reloads the timer once
before ending the lockout, so the real wait may be up to twice these values.

**The lockout re-arms at every power-up.** `sys_app_init` calls `imm_lockout_start` (`0x0B13B2`)
unconditionally (`0x0DCD88`). That loads the timer from the table for the current attempt count and sets
`0xCC9D.2`, so code checks are refused (NRC `0xA4`) for the first 15–30 s after every power-on even on a
healthy ECU, and power cycling never skips a lockout. Brute force is therefore out: once the attempts
reach 0, every guess waits about 10.7 h (or twice that) of powered time; 10 000 codes would take years.

The "flash rewrite" on a wrong code is the normal adaptation-block write that also happens at every
power-down (after-run save) and, for the start bit, at every start. It is not unusual wear; the real cost
of a wrong code is the lost attempt and the lockout.

### `$AE` CPIDs (`diag_svc_ae` `0x0ADE9E`, table `0x91796`)

`$AE` needs **no `$27`** (service table mask `07`, [`05_0aa.md`](05_0aa.md)). Every immobiliser CPID has
condition byte `0x01` = `0xFDBE.0` (engine stopped) and accepts any mask byte. Request length includes
the SID (CPID `0x30`, the idle-speed control, has length 5 = `AE 30 <mask> <ctl> <rpm/16>`).

| CPID | len | request | handler | effect |
|---|---|---|---|---|
| `0x60` | 7 | `AE 60 00 d1 d2 d3 d4` | `0x0B9906` | code check only (positive response if it matches) |
| `0x65` | 2 | `AE 65` | `0x0B993C` | queues `imm_tx_480` (the ECU sends a `0x480`) |
| **`0x6E`** | 7 | `AE 6E 00 d1 d2 d3 d4` | `0x0B9948` | code check, then **`imm_secret_clear`** (`0x0B1DFE`): code := `0xFFFFFFFF`, `0xCCF2 \|= 2`. This is the **immobiliser reset**; the ECU will then accept a `0x488` learn. |
| `0x6F` | 7 | `AE 6F 00 d1 d2 d3 d4` | `0x0B9982` | code check, then `imm_diag_enable_learn` (needs boot `0x3D22 == 0xA8A8`) |
| `0x7F` | 7 | `AE 7F 00 d1 d2 d3 d4` | `0x0B99BC` | code check, then `imm_diag_clear_immo_dtcs` (needs `0xA8A8` and `0xCCF2.0`; switches the immobiliser off and clears P1611, P1613-P1616) |

`d1..d4` are the Car Pass digits in ASCII, in reading order (§3). **`AE 6E` must never be sent to the
car's own ECU:** after the reset `0xCCF2.1` is set, the `0x66` start response is ignored, and the car will
not start until a block is learned again.

## 7. `$27` and `$23`

The boot-block level table (`0x49C` ids, `0x49E` lengths, `0x4A0` pointers):

| sub-function | len | `{seed,key}` at | sets in `0xF433` |
|---|---|---|---|
| `0xFD` | 4 | `0x3F5C` | bit 1 (mask `0x02`) |
| `0x01` | 2 | `0x3D02` | bit 2 (mask `0x04`) |

`27 01` returns the ECU's stored 2-byte seed; the matching key is computed via GM variant `0x0A`
(`tools/simtec_seedkey`). `27 AA <4>` compares key byte `i` with `[0xCCEE] + i` (`0x0ADCDA`:
`movbz r1,0xccee; add r1,r12`). `[0xCCEE]` is the **last** Car Pass digit, so for `"1234"` the key is
`34 35 36 37`. It grants the same mask `0x04` as `27 01`, so it adds nothing. Wrong `$27` keys only
touch RAM (`0xF3BB`/`0xF3BA`).

`$23` windows (`0x9148E`, checked against the binary): boot `0x000000-0x003EFF` mask `0x06`;
`0x003F00-0x003FFF` mask `0x02`; boot alias `0x080000-0x08FFFF` `0x06`; RAM `0x00C000-0x00CC80` and
`0x00CCFC-0x00FFFF` `0x07`; cal `0x070000-0x07FFFF` `0x06`; program `0x090000-0x0EFFFF` `0x06`;
`0x040000-0x043FFF` `0x07`. The immobiliser RAM shadow `0xCC81-0xCCFB` and the adaptation flash
`0x4000-0x7FFF` are deliberately left out, and no DID points at them. So `$23` (after `27 01`/`02`)
reads the boot words of §4 but never the pairing. Over CAN the only read path is the `$3B 6C` export
(§5), which needs the code.

## 8. Getting a spare running

**Hardware.** TIS2000 (`01201601`) describes the Z18XER's Simtec 75.1, and the forum dump (Z18XER) runs
the same immobiliser code as our Z16XER program. Our hardware id is `SIEM 010000051114` (SPS); the forum
dump's boot block says `SIEM 0100051114` at `0x3D06`. Match the hardware number on any candidate's label. The
flash is a 16-bit-wide part with the standard JEDEC/AMD command set. The erase routine copied to RAM
from boot `0x892CE` (`0x16A` bytes) writes `AA` to `0x10AAAA`, `55` to `0x105554`, then `80`/`AA`/`55`/
`30` sector erase, i.e. word addresses `0x5555`/`0x2AAA`. With the sector layout (16 KB at `0x0000`, 8 KB
at `0x4000` and `0x6000`, 32 KB at `0x8000`, then 64 KB sectors) this fits a 29F400BB-type
bottom-boot chip. The chip marking is not confirmed.

| route | what it takes | spare's Car Pass? | notes |
|---|---|---|---|
| **A. Bench clone** | BSL read of our ECU and of the spare (keep both images), write ours to the spare | no | Exact copy: same seed/key, block and env ID (`0xCCEC`). Also gives the real backup of our ECU. **Confirmed from CIM firmware:** a stale clone will start (no rolling counter or challenge history is tracked across boots). Unverified: BSL pads and entry on this PCB. |
| **B. Reset + inject** | `AE 6E` with the spare's code, then send the car's block to it on `0x488` as `$3B 63` | **yes** | No bench. The car's block comes from its ECU via `$3B 6C` with its Car Pass (§5), or from a bench dump. Needs raw HS-CAN transmit on `0x488`. The spare also needs matching SPS program/cal (using its own seed→key via `tools/simtec_seedkey`). |
| **B'. Reset + dealer learn** | `AE 6E` with the spare's code, fit it, then Tech2/OP-COM CIM immobiliser "program" (`$3B 60` + `$3B 63`) with the car's Car Pass | **yes** | **Confirmed from CIM firmware:** CIM `$3B 63` (`FUN_0eb1e9` → `FUN_0f6bbd`) sends the full 7-frame `0x488` `$3B 63` learn block to the ECU; CIM `$3B 61` verifies it read-only. No raw `0x488` tool needed. |
| C. `$3B DID 0x63` | boot `0x3D22 == 0xA8A8` on that ECU | no | Production ECUs have `0x0000`; such an ECU is an immobiliser-optional variant (§4). Not a real option. |
| **D. Patched program, then B or B'** | SPS-flash a patched `O758301C` that lets `$23` read the adaptation sectors, read its Car Pass, flash the stock program, then route B or B' | **no** (read over CAN) | No bench opening. Needs our SPS write path to work, which is untested by us (the 2024 dealer reflash proves the ECU side). Doing it on the spare is the flash test we want anyway. Details below. |

### Route D: reading the adaptation sectors with a patched program

The `$23` window table is program data at `0x9148E` (10-byte rows `{start32, end32, mask, index}`):

| row | start | end | mask |
|---|---|---|---|
| 0 | `0x000000` | `0x003EFF` | `06` |
| 1 | `0x003F00` | `0x003FFF` | `02` |
| **2** | **`0x088000`** | `0x08FFFF` | `06` |
| 3 | `0x00C000` | `0x00CC80` | `07` |
| 4 | `0x00CCFC` | `0x00FFFF` | `07` |
| 5 | `0x070000` | `0x07FFFF` | `06` |
| 6 | `0x090000` | `0x0EFFFF` | `06` |
| 7 | `0x040000` | `0x043FFF` | `07` |

Row 2 is the boot-flash alias. The flash is decoded with 19 address lines and repeats through the
address space: the boot code runs at `0x80000` (= flash `0x0000`), the program at `0x90000` (= flash
`0x10000`), and the flash routine sends commands to `0x10AAAA` (= flash `0xAAAA`). So CPU `0x84000-0x87FFF`
is flash `0x4000-0x7FFF`, the adaptation sectors. **Changing row 2's start from `0x088000` to `0x084000`**
lets `$23` (after `27 01`/`02`) read them. The table lies inside the program CRC range
`0x90210-0x9FFF9`, so `tools/simtec_cks fix` re-signs it. Tested on a copy of `O758301C.BIN`: the patched
file differs in exactly 3 bytes (`0x914A3`: `0x80` → `0x40`; CRC at `0x90010` `0xC160` → `0x1791`) and
verifies OK.

Sequence on the bench (power, ground, ignition and HS-CAN through the ECU's own connector):

1. `27 01` → the spare's seed; `python3 -m tools.simtec_seedkey <seed>` → its key; `27 02 <key>`.
2. SPS-flash the patched program and our `SA58300A` calibration (`15_boot.md` sequence).
3. `$23` reads of `0x084000-0x087FFF` (16 KB, about 65 requests of up to 251 bytes). Save the 16 KB and run
   `python3 -m tools.simtec_immo` on it (it accepts the bare window): it prints the spare's Car Pass and its
   whole block.
4. SPS-flash the stock `O758301C` (optional; the patch only adds a key-protected read window).
5. Wait out the power-up lockout, then `AE 6E 00 <its code>` → immobiliser reset. Continue as route B or B'.

The same patched program would also give a complete OBD backup of **our** ECU (adaptation sectors and
boot block below `0x3F00`). It means flashing the car's ECU twice, so only consider it after route D has
worked end to end on the spare.

**Car Pass for a used ECU.** It cannot be derived from anything in the ECU. It can be read from a bench
dump (`tools/simtec_immo` prints it in wire order), or a dealer can issue it for the original car's VIN (which is
in the slot at `+0xA6`) to someone who can prove ownership. Ask the seller for the original Car Pass.

## 9. Live hardware verification (read-only)

All four behaviours were verified live on a production MY2007 Astra-H Z16XER Simtec 75 ECU (2026-12-13):

1. **`$27 01` → `$27 02`:** Variant `0x0A` key derived from the ECU's fixed 2-byte seed unlocked (`67 02`) on the first try.
2. **Boot header `$23 003D00..003D2F`:**
   - `[3D00] = 0xFF00`, stored 4-byte `[3D02] = <seed><key>`, hardware ID `SIEM 0100051114`, boot kernel `O7A3002C`, `[3D22] = 0x0000` (production immo-active ECU).
   - Full readable boot dump (`0x000000–0x003EFF` + `0x088000–0x08FFFF`) vs the Z18XER reference boot block: `0x088000–0x08FFFF` is **32,768/32,768 bytes bit-for-bit identical**, and `0x000000–0x003EFF` differs in only **6 bytes** (per-ECU seed/key at `0x3D02..0x3D05` and 2-byte checksum at `0x3D34..0x3D35`).
3. **19-bit flash aliasing:**
   - `$23 084000` (4 B) → `7F 23 31` (stock window rejects it as expected).
   - `$23 088000` (251 B) → **251/251 match** boot block `[0x8000:+251]`, proving 19-bit flash aliasing (`0x08xxxx` → flash `0x00xxxx`) on real hardware and validating Route D's `0x084000` patch.
   - `$23 090010` (251 B) → 250/251 match `O758301C.BIN` (sole difference `0x9004C = 0x00` vs `0xFF`, the `$3B 1E` SPS programming byte written during a dealer reflash).
4. **Passive HS-CAN key-on handshake:**
   - `0x480` transmits static Environment ID, status `04`, and a 4-byte random challenge.
   - CIM (`VALEO A3300 CIM`, SW `M:10.57`) replies on `0x488` stepping `07 66 02` → `1E 0B` → `0E` → `06` while authenticating the transponder, then sends `07 66 42 00 <4-byte cipher response>`.
   - 100 ms later `0x480` switches status `04` → **`08`** (engine released) and the exchange completes.

**Not read-only, do not run casually:**

- `AE 60 00 <4 ASCII digits>` (code check) and the `0x488` `$3B 6C` export: harmless if the code
  and digit order are right. If not, each costs an attempt, a lockout and an adaptation-flash rewrite.
- `AE 6E` on a fitted ECU: **never**. It wipes the code and the car will not start until re-learned.

## 10. What the dealer tools contain

None of them holds the secrets or a learn algorithm. GlobalTIS SPS (`com.eoos.gm.tis2web.sps.*`) flashes
program and calibration only and never touches the adaptation sectors. GlobalTIS SAS
(`com.eoos.gm.tis2web.sas.*`) is a stub for online authorisation (VIN/operator → token). TIS2000
`DllSecurity.dll` computes the `$27` seed→key only ([`15_boot.md`](15_boot.md)). The TIS2000 documents
have no Astra-H immobiliser learn procedure beyond "Reset/Program with TECH 2". Tech2 drives the
procedure; the ECU side above is the authoritative end.

## 11. Open

- Route D end to end on a spare: the SPS write path, then the `$23` read of `0x084000`.
- C167 BSL access on this PCB (pads, `P0L.4`, ASC0), and confirming the flash chip from its marking.
- The ECU lockout timer tick (1 s?) and whether the lockout is one or two table periods.
- *(Closed 2026-12-13 via CIM firmware)* Car Pass wire order (ASCII reading order), `0x380`/`0x488` sender (CIM), Route B' (`$3B 63` from CIM), and stale bench clone startability (`0xCCEC` is a static env ID, CIM tracks no rolling state).
- *(Closed 2026-12-13 live on car)* `$27 01/02` (variant `0x0A`), 19-bit flash aliasing (`0x088000`), full readable boot-block match vs reference dump (0 code diffs), and live `0x480`/`0x488` key-on handshake capture.
