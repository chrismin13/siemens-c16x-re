# Forum full-flash dump: Simtec 75 Z18XER / O7581

A full 512 KB flash dump of a **sibling** Simtec 75 ECU, found on a forum (NefMoto, "Disassembling Simtec 75.5").
It is research material only: **not an ECU we own**, and not the spare ECU we plan to buy. (The directory was called
`donor_z18_o7581` until 2026-12-12; older notes may say "donor" for this dump.)
Its value is the **boot / flash kernel** (flash `0x00000–0x0FFFF`), which our GlobalTIS SPS extraction never
contained — our own Ghidra project (`ecu/simtec75/re/`) is application-only (program + calibration).

**This is NOT our car's firmware.** It is a different engine and program version:

| | This dump | Our car |
|---|---|---|
| Engine | **Z18XER** (1.8) | Z16XER (1.6) |
| Program | **O758101C** (the 2006 program) | O758301C (2008) |
| Calibration | **TM58103A** family (`FQ`, part `55564081`, `S07006`) | SA58300A (`DH`, `55559394`, `S07004`) |
| Boot kernel id | `O7A3002C` / `O7A8001C` | `O7A3002C` (verified identical code on Z16XER) |
| VIN (adaptation slots, flash `0x60B6`/`0x68B6`) | `W0L0AHL4882067765` | *(per-vehicle)* |

The program (`O758101C`) and calibration (`TM58103A`) regions are different-engine versions of files we already
have fully from GlobalTIS SPS (`../sps/O758101C.BIN`, `../sps/TM58103A.dr`) and already reverse-engineered as the
`O7583` sibling. The genuinely new material is the boot block.

## Files

| File | Size | What |
|---|---|---|
| `simtec75_512.bin` | 512 KB (`0x80000`) | Full flash dump (boot + program + calibration). |
| `boot_simtec75_5.bin` | 64 KB (`0x10000`) | Boot block alone = `simtec75_512.bin[0x00000:0x10000]`. |
| `all_simtec75_5.bin` | 448 KB (`0x70000`) | Program + calibration = `simtec75_512.bin[0x10000:0x80000]`. |
| `simtek_75_5.bin` | 512 KB | The forum's second upload, **byte-identical** to `simtec75_512.bin` (same SHA-256). Kept as uploaded. |
| `nefmoto_simtec75_thread.png` | 322 KB | Screenshot of the NefMoto thread (provenance; four copies were sent, all identical). |

All four `.bin` files and the screenshot are kept as received (2026-12-12). `SHA256SUMS.txt` has the
hashes of every stored file.

## Flash layout (within `simtec75_512.bin`)

| Flash offset | Size | Content |
|---|---|---|
| `0x00000–0x0FFFF` | 64 KB | **Boot / flash kernel**: hardware vector table + Siemens boot code. |
| `0x10010–0x6FFFF` | ~384 KB | Program `O758101C` (`SIMTEC75`; our `../sps/O758101C.BIN` mid-chunk matches at flash `0x18010`). |
| `0x70000–0x7FFFF` | 64 KB | Calibration `TM58103A` (matches `../sps/TM58103A.dr` at flash `0x70000`). |

Within the boot block:

| Flash offset | Content |
|---|---|
| `0x00000–0x001FF` | Hardware interrupt/trap **vector table**, 4-byte `JMPS seg:addr` entries. Reset (`0x00000`) → CPU `0x88050` (flash `0x08050`). Most other vectors trampoline into the program at CPU `0x9021x+`. |
| `0x0049C–0x004A3` | `$27` level table: sub-function ids `FD 01`, seed/key lengths `04 02`, far pointers `3F5C` (4-byte level) / `3D02` (2-byte level). |
| `0x03D06` / `0x03D16` | `SIEM 0100051114` (hardware id), `O7A3002C` (boot-kernel id), Siemens SW-Team credit string. |
| `0x03F00–0x03FFF` | Factory traceability (`6577935404`, `111O7A201`, dates) **and the 4-byte seed/key at `0x3F5C`**. This is the one range `$23` needs the level-1 key for. |
| `0x04000–0x05FFF` | Adaptive NVM sector A — erased (`0xFF`) in this dump. |
| `0x06000–0x07FFF` | Adaptive NVM sector B — **populated**: slots at `0x6000` and `0x6800`, block id `O7A8001C00`, that car's VIN, and the **immobiliser block** (secrets + counter + the 4-digit code, `"0887"` in wire/Car Pass order; memory bytes `37 38 38 30`). Decode with `python3 -m tools.simtec_immo`; see `../re/notes/16_immobiliser.md`. |
| `0x08000–0x0BFFF` | ~14 KB of dense boot/flash-kernel **code** (reset handler at `0x08050`, low-level handlers, `$27`/`$34`/`$36`/`$3B` handlers). |

## CPU address mapping (confirms `docs/ECU_SIMTEC75.md` §2 and `../re/README.md`)

Flash is visible in the C166 CPU address space (empirically, from the reset vector and the known program address):

| CPU address | Flash offset | Region |
|---|---|---|
| `0x70000–0x7FFFF` | `0x70000` | calibration |
| `0x80000–0x8FFFF` | `0x00000` | **boot / flash kernel** |
| `0x90000–0xEFFFF` | `0x10000` | program |

So reset lands at CPU `0x88050` (flash `0x08050`) and the program begins at CPU `0x90010` (flash `0x10010`) — the
`+0x10` header offset we already deduced for `O758301C`. In the master DH image (`~/Code/ghidra/simtec75/simtec75_dh_768.bin`)
the `0x80000` boot slot is empty (all `0xFF`); this dump is the first time we have anything to put there.

## Ghidra

A separate, internally-consistent 1 MB image is built from this dump (boot+program+cal from the *same* ECU, so
boot→program references resolve correctly — not mixed with our DH program):

- Image: `~/Code/ghidra/simtec75/simtec75_z18_o7581_full.bin` (cal@`0x70000`, boot@`0x80000`, program@`0x90000`).
- Project: `~/Code/ghidra/simtec75/proj_z18` (name `simtec_z18`), language `C166:CS:LE:16:default`.
- Prep: `scripts/SimPrepBoot.java` sets the DPP context and seeds the boot vector table + CALLS targets in segments 8–E.
- Query helpers: `dis_z18.sh` / `dec_z18.sh` / `grep_z18.sh` (same as the master `dis.sh`/`dec.sh`/`grep.sh` but against `proj_z18`).

Analysis of the boot/flash kernel is tracked in `../re/notes/15_boot.md`.
