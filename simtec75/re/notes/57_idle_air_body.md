# 57: Idle, throttle, gear and clutch detection, cruise, A/C, fan, sensors (proof wave)

Package 53: 110 rows, `symbols/53_idle_air_body.tsv`, units in `work_units/53.tsv`. Everything was read in the disassembly.
No emulator run, no recording and no forum dump was used. Values quoted are stock `SA58300A`.

## How the parts fit

- **Throttle.** Every 10 ms `0d06a0` turns the air demand into an angle and limits it (`E4BA` → `E4B8` → `E4B4` → `E4B6` → `E4B2`,
  137.1 counts per degree). Every 5 ms `0ad1b2` picks the target and `0acb62` moves the plate. `0ad024` reads the angle again
  once per half-turn, only for the air model.
- **Idle.** `0c8390` (10 ms) gives the rpm error. `0bb648` (10 ms) makes one fast correction `D3C0`, split by two coolant curves into
  the air part `D3B4` and the spark part `D3B6`. `0bb8d2` (20 ms: `0ce720` does this half every second pass) makes the slow part `D3B8`,
  which goes into the least torque and slowly teaches the learned loss torque (`0bb220`, 100 ms).
- **Two "idle over" delays matter.** `D3C0` ramps out in 20 passes in gear or 5 out of gear; `D3B8` in 2 s in gear or 60 ms out of
  gear. The reserve `D3E0` fades with a filter. None of them drops to 0 at once.
- **State words.** `FD3E.12` is "pedal released" (it opens idle and overrun), `FDC2.10` full load, `FD7E.12` full-load conditions met,
  `FDC2.11` "fuel back at once".

## Smaller facts, with evidence

| Item | What the code does |
|---|---|
| `thr_pos_controller` | every 5 ms: the 2.5 ms interrupt raises event 15 every second time (`0a2146`) |
| Fast idle correction | `D3B4` (air) and `D3B6` (spark) are two shares of `D3C0` and ramp out with it (`0bb6e2`–`0bb864`) |
| `D3E0` | fades with cal `703DD` outside idle (`0bc0f0`, `0bc11e`) |
| Adaptation cells 1 | depend on `FD30.3` (`0bb2a2`, `0bb3de`, `0bb5b4`) |
| `E772` | idle floor for an automatic in gear; `FDC4.6` is always cleared on a manual car (`0d447c` → `0d44b4`) |
| Faults that force fuel cut (`0da22e`) | a fixed list; the speed fault `0x13` (`FDA0.3`) is not in it |
| `FD7E.12` | full-load conditions met (`0d5702`, `0d5720`), read by the coil cut `0baf0a` |
| `FD7E.14` | hot restart after a heat soak (`0da066` with `FDC4.1`, set at `0d534a`) |
| `FD7E.11` map | descriptor `9281E` |
| Crank maps, run-up map | `927C6`, `92802`, `91F72` |
| Fuel level table | calibration `71AA0` |
| `thr_dyn_detect` | feeds monitors, is a full-load condition (`FD28.13`) and starts the state machine pass (`FD28.11`) |
| Fan table byte 1 | 1 = **not** usable (`0b6628`) |
| `v_ubatt` | 0.102 V per count: PID 0x42 uses 26000/255 mV (`0cd8e0`) |
| `C8B6` | cruise limit and working speed limiter in `0c885c` (`0c8886`) |

## Scales settled

- **Air mass meter table `7174A`:** 1/32 kg/h, from the PID 0x10 answer (`0cd84a`).
- **Car weight `70206` and drag `77205`:** 10 kg and 10 N per step. Wheel power is 3.891 W per count and `D180` is the speed change per
  100 ms. This needs cruise control configured; without it `C7BF` stays 0 and `D180` would be per 10 ms (`0b3460`).

## Off on this car

The separate speed sensor on P7.4, intake flap B, the speed-controlled fan, the idle reserve learning, the clutch search from the revs
(armed only above `7042F` = 255 km/h), the warm-up misfire values (`70271` = 0), and all learned idle cells except `D384` and `D38C`.

## For calibrations and program p2

- `E16C` is only updated up to 2500 rpm or with idle control on. Above that it keeps its last value. Don't use it as a live signal there.
- The idle floor `E774` is saved in the ECU. A calibration that lowers the hot end of the idle map (`7D014`) below 780 rpm would still
  be held at the saved value. v7 keeps 780 there, so it is not affected.
- Our tables counting `D3B8` steps need 20 ms per pass, but `D3B4`, `D3B6`, `D3E0` and `E16C` need 10 ms.

## Open

| Item | Open point | What would settle it |
|---|---|---|
| `70568` | one count = 100 km in the dashboard | the remaining distance shown next to raw `E418` |
| `71CAC` | whether it is exhaust back-pressure | a pressure measurement before the catalyst |
| `C74D` | bar per count | a gauge on the A/C line next to raw `C74D` |
| `C7E4` | whether 256 = battery voltage (input divider about 3.9 : 1) | read `C7E4` with the brake pressed |
