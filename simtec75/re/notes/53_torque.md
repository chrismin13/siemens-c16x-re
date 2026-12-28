# 53 Torque path, anti-jerk, fuel-cut return (proof wave, package 49)

Rows: [symbols/49_torque.tsv](../symbols/49_torque.tsv). Values are stock `SA58300A`. Torque is X/32 Nm,
losses are negative, factors are X/32768.

## How the parts fit

1. **Losses.** `E64E = E650 + E64A + E64C + D39A + D392`; `E654 = E64E + E4BC (loads) + E4EC (cam)`;
   `E646 = max(E654, E656)`. Crank torque + (−E646) = torque in the cylinders.
2. **Request.** `E4E6` (crank) → `E592` (cylinders, undamped) and `E588` (damped) → `E58E` → `CFFC` (plus air held ready).
3. **Coordinator `0d13b6`.** Air `E576`, spark `E578`: smallest of the limits, raised to `E4E8`/ESP/gearbox minimum,
   capped last by the first-level limiter `E51E`/`E51C`.
4. **Air.** `E518 = E576 + D3B4`, `/E570`, not below `E54E` → `E50C` → air charge.
5. **Spark.** `E506 = min(E578, E516)`, `E50E = max(0, E506 + D3B6 + E5FA)` → `E508`. The branch that takes the held-ready air
   back (`E514`, `E510`) is worked out but never chosen in stock.
6. **Delivered.** `E55C` (best torque of the present air) × spark × share of injections × mixture = `CFF0`; `+ E646` = `CFF2`.
   `E55E` is *not* the delivered torque: it has no deliberate spark retard and no skipped injections in it.

**Anti-jerk sign:** `E5FC` = model speed − real speed (without its slow part). Engine slower than the model → plus → `E5FA` adds torque.
It is locked while no gear is seen (`FD40.13` clear), while injections are skipped and during ESP requests, and works only at
800–6500 rpm outside idle control.

## Checked by running the real code (`tools/simtec_emu`)

- `CADB`: ramps of 320, 1000, −1600 and 3000 rpm/s gave 11, 32, −51 and 93 counts = 32 rpm/s per count, plus = rising.
- Anti-jerk, 100 Nm, 1984 rpm, gear index 2: engine 40 rpm slower than the model → +6.6 Nm; 40 rpm faster → −5.3 Nm.
- Fuel-cut steps: into the cut 0, 0, 3, 5 of 8 skipped, then all; return while coasting 1, 0, 0, 0 of 8; pedal return none.
- First-level limiter: 0x7FFF normally, 3200 (100 Nm) with `FD28.6` set.
- RAM at power-up: the reset code of the *forum dump* leaves all of C000–D7FF, E000–E7FF and F220–FDFF at 0.

## Smaller facts

| Item | What it is |
|---|---|
| map `71972` | worked through from row 0 up to row 3; `CC03` counts 3 → 0 and row = 3 − `CC03` (`0bb15a`, `0bb184`) |
| map `7194a` | the index is only a pattern number; 0, 1, 4, 5, 1, 3, 3, 7, 8 are skipped |
| fuel-cut exit tables | `7709d` `770c7` `7711f` `77149` (not `7309d` and so on, which are cells of other tables, named `x_not_item_…`) |
| ram `cfd6` `v_tq_lam_eff_base` | mixture factor for lambda 1.0 |
| func `0d28a4` | only marks the hold time as over; `0d2758` switches the anti-jerk off |
| ram `e51c`/`e51e` | 100 Nm whenever the limiter may not run, e.g. throttle motor switched off |
| ram `e670` | used by `0d12a2` only with `704AB` ≠ 0 (stock 0) |
| ram `e55e` | torque of the present air at base spark |

**Stock oddity:** map `92594` gives patterns 2, 4, 6, 8 as less torque is wanted, but through `7194a` these skip 4, 1, 3 and 8 of 8.
So between a half and three quarters of the torque *fewer* injections are skipped than just above it. Only the soft rev limiter and ESP
requests get there.

## Open

- `7020c` and the eight Easytronic pulse tables (`777b2` … `7dc7a`): use, unit and sign are proven, the meaning of the CAN `0x382` states
  (`C780` = 0x08/0x0B, `FD30.5`) is not. A recording from an Easytronic car settles it. Dormant here.
- `E4F4`: no writer, so 0 if this car's start block clears RAM as the forum dump's does. One logger read settles it.
