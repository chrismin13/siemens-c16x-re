# Simtec 75 Reading, Logging & Calibration Flashing (OP-COM, HS-CAN)

Tools under [`../tools/`](../tools/) communicate directly with the **Siemens VDO Simtec 75** engine ECU on HS-CAN (500 kbps, OBD pins 6/14) through a standard **OP-COM USB V2** adapter (FT232R + PIC18F458, stdlib-only Linux driver in [`../../common/opcom.py`](../../common/opcom.py)).

## 1. Read-Only Reading & Live Logging (`ecu_log`)

```bash
python3 -m simtec75.tools.ecu_log -p /dev/ttyUSB0 ident                      # ECU part number, SW/cal ID, VIN
python3 -m simtec75.tools.ecu_log -p /dev/ttyUSB0 pids                       # Supported OBD mode 01 PIDs
python3 -m simtec75.tools.ecu_log -p /dev/ttyUSB0 probe-mem                  # Read-only $23 ReadMemoryByAddress check
python3 -m simtec75.tools.ecu_log -p /dev/ttyUSB0 log --out traces/drive.log # Live $AA DPID logging
python3 -m simtec75.tools.ecu_log -p /dev/ttyUSB0 drive-diag --out traces/diag.log
python3 -m simtec75.tools.dpid_decode traces/drive.log > drive.csv           # Decode DPID log to CSV
```

## 2. Calibration Flasher (`simtec_flash`)

`python3 -m simtec75.tools.simtec_flash` writes a 61,424-byte (`0xEFF0`, `0x70000–0x7EFEF`) calibration (`.dr`) through the ECU's native CAN boot loader—the same path GM GlobalTIS SPS uses (decoded in [`../re/notes/15_boot.md`](../re/notes/15_boot.md)).

**Built-in safety guardrails:**
- Never erases or writes the application program (`$36` mode 1), never sends `$3B`, never touches the write-protected 64 KB boot block or the immobiliser/adaptation sectors (`0x4000–0x7FFF`), and never sends a `$27` security key twice.
- Refuses any image that fails size, main CRC-16 (`0x73EE0`), Level-2 additive sum (`0x73EDC`), program-ID (`O75830`), or ID-block compatibility checks against the live program read from the car.
- Always makes a full verified backup of the car's current calibration before erasing.

### Commands

```bash
# Read-only checks (run these first!)
python3 -m simtec75.tools.simtec_flash status   -p /dev/ttyUSB0   # application or boot loader, VIN, rpm, volts
python3 -m simtec75.tools.simtec_flash rehearse -p /dev/ttyUSB0   # no writes: tests 240-block OP-COM TX path & speed
python3 -m simtec75.tools.simtec_flash backup   -p /dev/ttyUSB0   # saves current 60 KB calibration to backups/

# Flashing & recovery (pass --sha with the first 8+ hex chars of SHA-256 to prevent flashing the wrong build)
python3 -m simtec75.tools.simtec_flash flash    -p /dev/ttyUSB0 --image simtec75/custom/out/SA58300A_custom_v10_stock_tstat.dr --sha 860e5bd9
python3 -m simtec75.tools.simtec_flash restore  -p /dev/ttyUSB0   # flashes newest backup back (--stock: GlobalTIS SA58300A)
python3 -m simtec75.tools.simtec_flash recover  -p /dev/ttyUSB0 --image <file>  # ECU stuck in boot loader: cold entry & rewrite
python3 -m simtec75.tools.simtec_flash finish   -p /dev/ttyUSB0 --image <file>  # write completed, verify lost: verify only

# Offline simulation & unit tests (no car or adapter needed)
python3 -m simtec75.tools.simtec_flash simulate [--fault power-cut-download|power-cut-erase|lost-reply|noack|lost-frame]
python3 -m unittest simtec75.tools.simtec_flash.test_flash -v
```

### Before You Start

1. Close any other tool using the OP-COM serial port.
2. **Engine OFF, ignition ON**, OP-COM firmly seated in the OBD socket. Connect a battery charger (`simtec_flash` refuses `<11.8 V` and warns `<12.2 V`—the boot loader resets on brownout).
3. Keep the laptop on mains power (`keep_awake.py` automatically inhibits sleep/lid-suspend while running).
4. Run `status`, `rehearse`, and `backup` first (all read-only).

### Protocol Sequence & Timing (~10.5–12 min total at 2 ms OP-COM byte pacing)

| Step | Frames | Notes |
|---|---|---|
| Preflight & `$27` | `$1A 90`, `01 0C`, `$23 00CD3A`, `$27 01/02` | Waits out ~11 s power-up NRC `0x37` delay; computes key via GM variant `0x0A` (`simtec_seedkey`); sends functional `101#FE013E` every 2 s |
| Backup (~2 min) | `$23 070000..07EFF3` (240 B chunks) | Verifies start marker `42 24 48 90`, CRC-16, and Level-2 sum |
| Boot entry | `$28`, `$A5 01`, `$A5 03` | Application jumps to boot loader keeping RAM & security unlocked |
| Erase (~0.6 s) | `$34 00 00 EF F0`, `$36 80 07 00 00 02` | Zeroes old marker first, then erases calibration sector |
| Write (~6 min) | 240 × (`$3E`, `$36 00 <addr> <256 B>`) | Physical `$3E` before every block resets the 5.07 s boot session timer |
| Verify (~8 s) | `$36 80 07 00 00 05` + functional `$3E` every 2 s | ECU CRCs program + cal (takes ~8 s, longer than 5.07 s session, so functional `$3E` is required); writes marker `42 24 48 90` only if valid |
| Restart & verify (~2 min) | `$A2` → `E2 00`, `$20` reset, `$23` read-back | Confirms written bytes and start marker match 100% |

### Recovery if Interrupted

Because the erase destroys the start marker first and only a CRC-verified `$36` mode-5 verify writes it back, an interrupted flash leaves the ECU in its write-protected CAN boot loader (`$A2` = `02`). The car will not start in this state, but **nothing is bricked**: turn ignition ON, wait for the ~12 s cold boot security delay, and run `recover --image <backup-or-image>`. (If all 240 blocks finished and only the verify timed out, run `finish --image <image>`.)

After flashing, leave ignition ON for 30 s without touching the pedal, then start and idle for a minute; clear any lost-communication U-codes logged by other modules while the ECU was silent.

### Other Standalone Utilities

- **`simtec_cks.py`**: verify or recompute both Simtec 75 checksums (`python3 -m simtec75.tools.simtec_cks verify|fix <file>`).
- **`simtec_seedkey.py`**: GM/TIS2000 `$27` seed→key calculator for variant `0x0A` (`python3 -m simtec75.tools.simtec_seedkey <seed>`).
- **`simtec_maps.py`**: decode map descriptors directly from `O758301C.BIN` + `SA58300A.dr`.
- **`simtec_immo.py`**: decode Simtec 75 adaptive-NVM slots (`0x4000–0x7FFF`) from a 512 KB full dump.
- **`sps_utl.py`**: decode GM SPS `.utl` reprogramming bytecode.
- **`BENCH.md`**: bench wiring, pinout, and C167 BSL recovery guide ([`BENCH.md`](BENCH.md)).
