# Tester controls, mode $06 and lamp control (package 43)

Per-item text is in `symbols/43_diag_obd.tsv`. This note explains how the parts fit.

## Tester controls (`$AE`)

- **Request:** `AE cpid sub ctl d1..d5`. `ctl` 07 takes control, 00 gives back. For on/off outputs `d1` FF = on, 00 = off.
- **Table `0x91796`**, 10 bytes per entry: cpid, sub mask, bit, ctl mask, length, allowed engine states, function. The
  dispatcher `0ade9e` checks the engine state against `v_eng_flags` (0xFDBE) first. If it doesn't fit, it stops every
  test and answers `7F AE E3`.
- **Ending:** give back, `AE 00`, ignition on, or 5.07 s without the tester (`F604`). All of them except "give back" go
  through `diag_devctl_stop_all` (`0b908a`).
- **Stored changes:** only 7A and 7B (oil life), A1 (CAN calibration link, 16 ignition cycles) and 40 (saves what is
  already learned) leave anything behind in the ECU memory.
- **No security access** is needed, except for A1.
- **Refused on this car:** 12, 18, 21/20, 28 (they need factory test mode, FDBE.6) and 3C, 3D (they switch it on, but
  only when boot byte `0x03D00` is 0xFF; here it is 0).

### Not safe to try casually (from the code, none tested on the car)

- **15/08 starter:** on a manual car there is no gear or clutch check.
- **35 fixed spark:** no range check. `stop_all` and the timeout don't clear `FD82.12`, only "35 give back" at idle does.
- **23 fan:** stage 0 holds the fan off with a hot engine, because it replaces the normal request (`0b64f8`).
- **33 idle speed:** no tester timeout.
- **A0 injector click test:** sprays petrol into a standing engine if there is fuel pressure.
- **14 oxygen sensor heaters:** `FD48.14` keeps the normal heater control off. Its only clearing instruction is at the
  start of `0b9aba`, and neither "give back" nor `stop_all` calls that. The repeat timer that should call it (`0xF664`,
  pointer `0x92EC4`) is never started; `0b9afc` writes `0xF6AA` instead. So the heaters stay
  off until the ECU has powered down ([52](52_diag_io.md)).

## Smaller facts

| Item | What it does | Evidence |
|---|---|---|
| `$AE 40` | saves the learned values | `0b98a4` sets both reset masks to 0 before `0e0022`. The reset is `$3B 41` (`0b82d2`), engine stopped, no security |
| `0d54d4` `obd_lamp_ctrl` | switches the engine warning and service lamps | `FD7A.0` drives the output with fault P0650 and gates the lamp distance counter `0d45c0` |
| Mode `$06` table `0x90B28` | rows are `key, 0, far pointer`; the functions are named by their real test number | the records write their own test number |
| `FD8A.11` | ignition on | `0b4ce0` runs at ignition on and off (`0dfdb0`, `0dfe0c`) |
| `c_flt_count_stable` `0x702F9` | 10 = 1.0 s in every file, no effect because nothing reads `0xC81B` | [51](51_obd_faults.md) |
| `FD4A.7-.12` | intake flap spark ramps | readers of these bits |
| `v_isotp_txstate` | also state 1, receiving | `098a56`, `098a88` |

## Open

- **`0xC89C` (boot ID):** no reader by address. Find a diagnostic table pointing there.
- **`$AE A1`:** the CAN handler that uses `F449` was only partly read (`0a93b8`).
- **`FD4A.14`:** set only for transmission type 2.
