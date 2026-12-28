# Changed ECU program, version p2 (built and simulated, **not flashed**)

A second track next to the calibration-only versions in [../custom](../custom). The program (`O758301C`) is changed once, so that
later tuning is still only a calibration. State of 2026-12-22: runs in an emulator, has never run on an ECU.

## In short

p2 = p1 (air lead, pump prime) plus the owner's wish list of 2026-12-22. It sits on calibration v5.

| | What it does | Simulated result | Switch |
|---|---|---|---|
| **Air lead** (p1) | throttle opens further for a moment to fill the intake sooner. No calibration value can do this ([note 29 §2.4](../re/notes/29_air_path.md)) | torque follows the request after 130 ms instead of 250 | `0x77CB0` = 1 |
| **Idle control under a light pedal** | idle control used to switch off at any touch of the pedal. Now torque is added whenever the revs fall below the idle speed | bare touch plus a sudden 12 Nm load: lowest 753 rpm instead of 611 | `0x77CFA` = 1 |
| **Overheat warning** | chime every 10 s and flashing engine lamp from 109.5 °C | correct frames sent; sound not tried on the car | `0x77CD7` = 1 |
| **Cruise: hold to jump in tens** | holding + or − goes to the next multiple of 10 km/h (real speed), then one more every second. Clicks are 2 km/h as stock (the build puts v5's 10 back to 2) | 83 held: 90, 100, 110; click: 85 | `0x77D08` = 1 |
| **Clutch to start** | the starter needs the clutch pedal. Holding the key 3 s starts without it | see below | `0x77D0A` = 1 |
| **Torque before the fan** | fan relay closes 0.3 s after its torque is added | dip 66 → 55 rpm: **small** | `0x77CD6` = 3 |
| **Fast log** | 8 RAM values every 10 ms in two CAN frames, without asking | frames correct | `0x77CE7` = 2 |
| **Pump prime** (p1) | 3 s prime also when the ECU was still awake (M3) | runs | `0x77CD0` = 1 |

About 1,500 bytes of new code in free flash, 18 replaced instructions, one checksum. **A switch byte left blank is the stock behaviour**, and it is blank in every
existing calibration. So p2 with v4 or v5 drives like the stock program, and going back needs only a calibration flash.

Not in p2: anything that cycles the A/C (owner's decision), separate LPG trims and shake control from wheel speed ([PROGRAM_CHANGES.md](../custom/PROGRAM_CHANGES.md)).

## New in p2

### Idle control under a light pedal (`idle_support`, hooks `0ce7da` and `0ce782`)
- A slow part (like idle control's I) and a quick part (for revs that are low or falling), each at most 20 Nm. Both only ever **add** torque and only near or below the idle
  speed. At 60 rpm above it the slow part starts to go.
- Taking over from idle control and handing back is without a step. With the foot off the pedal, idle control itself works exactly as before.
- **All of it goes into the least torque `E4D6`, not into idle control's own P and D.** The Level-2 monitor allows no P or D while idle control is off: the first version did that
  and set the "idle P/D" fault in the emulator. On the least torque it allows 50 Nm over its own estimate.
- Same for every gear, for neutral and for both fuels.

`simulate_idle.py light`, lowest rpm (v5 → v5 p2):

| Foot | As modelled | LPG, 8 % less torque | 6 Nm more drag |
|---|---:|---:|---:|
| Neutral, 1 %, sudden 12 Nm load | 611 → **753** | 589 → **741** | 558 → **716** |
| After revving, falling onto 1 % | 862 → 864 | 796 → 826 | 620 → **797** |
| 1st gear, 4 %, clutch at 25 Nm | 664 → **744** | 606 → **721** | 586 → **708** |
| 1st gear, 2 %, clutch at 15 Nm | 563 → 605 | 528 → 592 | 518 → 597 |
| 1st gear, 8 %, clutch at 40 Nm | 691 → 699 | 625 → 648 | 572 → 628 |
| Foot off, sudden 12 Nm load (stock idle control, for comparison) | 694 → 694 | 682 → 682 | 691 → 691 |

- **Price:** with 6 Nm *less* drag than the ECU believes, 1st gear at 8 % dips 32 rpm deeper (860 → 828).
- `simulate_idle.py stress` dumps the clutch against the brakes, in four cars and nine manoeuvres: Level-2 excess at most 1529 of 1600, no fault. With limits of 25 Nm instead of 20 it
  reached 1832, so do not raise `ls_imax` / `ls_pdmax` above 640. The margin at 1529 is thin (2 Nm); a longer time over the limit would mean limp mode.

### Overheat warning (`heat_and_log`, hooks `0b0080`, `0b0798`, `0b087e`)
- On from 109.5 °C for 2 s, off below 106.5 °C, only with the engine running. Since v2 the fan stages come at 100 and 105 °C and the A/C goes off at 112 °C, so 109.5 °C means that both fan
  stages are not enough. Highest in the v2 and v3 recordings (December): 101 °C.
- Chime: request `279 # 20 03 3C 05 7F` to the steering column module, [format](../../cim/re/notes/01_audio_and_chimes.md). Taken from firmware M:10.62; this car has M:10.57.
  Try it any time: `python3 -m tools.cim_audio -p PORT chime` (ignition on, parked).
- Engine lamp: the flash code in byte 7 of `0x300`. It flashes like a misfire warning, so the chime tells them apart.
- **The red coolant lamp needs no program change:** its temperature is an IPC setting, already lowered on this car from 124/122 °C to **107/104 °C** on 2026-12-24 ([IPC_CONFIG.md](../../../docs/IPC_CONFIG.md), [APPLIED_MODIFICATIONS.md §11](../../../docs/APPLIED_MODIFICATIONS.md)).
- A coolant *leak* can fool any of these: a sensor in steam or air can read low.

### Cruise: hold to jump in tens (`cruise_snap`, hooks `0b4bac`, `0b4bb4`, `0b44de`, `0b4520`)
- A press counts as a hold after 0.3 s, as before. The first jump comes then, the next ones 1 s apart: count the seconds, the car shows no set speed. On release the target stays at the last multiple
  (stock: speeds up or slows down for as long as you hold, and keeps the speed you let go at).
- A jump more than 35 km/h from the real speed is ignored (stock limit 20, `0x70894`), so about three jumps ahead of the car. Limits 25 and 238 km/h, SET and RESUME unchanged. Note that the ECU works in **true road speed** (scaled from stored `v_tyre_circ_cm` `0xC8B3`), so snapping to 100 km/h matches GPS while the cluster needle reads ~104–105 km/h.
- Within 0.5 km/h of a multiple counts as being on it. Items: grid `0x77CD2` (km/h × 128), time between jumps `0x77D09` (10 ms). `cs_on` (`0x77CD1`, now 0) = 1 makes clicks go to multiples too.
- Run through the real button decoder, command latch and state machine (`0b4600`, `0b3ed2`, `0b440e`), with the press at every phase of their 100 ms rhythm.

### Clutch to start (`clutch_start`, hooks `0ce35e`, `0ce4ae`, `0ce43a`)

| In the real starter task `0ce35c` | Result |
|---|---|
| Clutch pressed, key held or flicked | as in v5: cranks at once, a flick cranks up to 2 s |
| Clutch up, key flicked | nothing |
| Clutch up, key held | cranks after 3 s (`ct_hold`, `0x77D0C`, 10 ms), and only while the key stays held |
| Clutch pressed with the key already held | cranks at once |
| Clutch let up during a one-touch start | stops at once, so keep it down until the engine runs. With the key held it goes on |
| Clutch switch fault P0704 stored | key held cranks at once, one-touch still needs the switch |
| Switch stuck "pressed" | no protection, starts as today |

**The switch trips near the top of the pedal** ([ECU_SIMTEC75.md §5e](../../../docs/ECU_SIMTEC75.md)). It proves a foot on the clutch, not a clutch that is fully down. With the pedal only half down and a gear in, the starter can still push the car.
Nothing tells the driver why the starter stays silent. A chime could be added once the overheat chime has been heard on the car.

### Torque before the fan (`fan_lead`, hooks `0b65a8`, `0b6744`, `0b674e`)
The stage and its torque change as before, only a rising relay waits 0.3 s. Dip 66 → 55 rpm with a fan that costs 5 Nm plus 4 Nm while it spins up (this reproduces the recorded 35 to 65 rpm), 41 → 30 with a smaller one.
The rest of the dip comes from the extra torque of the spin-up, which the ECU's table does not contain. Under a light pedal: no difference. A longer wait gains a few rpm at stage 1 and loses them at stage 2.

### Fast log
`7F0`: rpm `E15A`, wanted torque `E4E6`, torque of the present air `E55E` (not the delivered torque: it leaves out deliberate spark retard and skipped injections; `CFF2` is the delivered one, [note 53](../re/notes/53_torque.md)), least torque `E4D6`. `7F1`: idle P `D3B4`, the new slow part `D788`, pedal `CB34`, engine state `FDBE`. Little-endian words. The addresses are calibration
values (`tl_a`, `tl_b`) and **must be even**: the CPU restarts on a word read at an odd address. The first version had one; the build now refuses it, the code clears the bit and the emulator reports it.
Before use check that nothing else on this bus sends `7F0` / `7F1`.

## Air lead in detail

Air lead, new calibration items (free space `0x77CAF`–`0x77FFF`, inside the calibration checksum):

| Address | Item | Now | Why |
|---|---|---|---|
| `0x77CB2` | `al_cap`, most flow added | 1500 | bounds the effect if a sensor value is wrong; not reached in normal presses |
| `0x77CB4` | `al_rpm`, rpm / 32 | 25 38 50 63 94 125 156 188 | 800 to 6000 rpm |
| `0x77CBE` | `al_up`, gain × 32 | 48 48 44 38 20 8 0 0 | 1.5 at 800 rpm to 0 at 5000: large where filling is slow. A third more gain gained only 30 ms and overshoots more if the intake is faster than modelled |
| `0x77CC6` | `al_dn`, the same when less air is wanted | all 0 | in lift-offs the plate is already on its stop within 50 to 100 ms, so there is nothing to gain |

- By rpm only, nothing depends on the gear. The same on petrol and LPG: it works on air, before fuel is chosen.
- It ends by itself when the wanted flow is reached, so steady driving, consumption and throttle position do not change.
- Off in idle, while starting and with the engine stopped. Idle stays bit for bit the stock behaviour (tested).
- `out/SA58300A_v5_p2.dr` is v5 plus these items plus Normal tip-in ramps × 1.4 (zones 1 to 3). Sport ramps unchanged and not simulated.

## Results

`simulate.py drives`, before 2026-12-25: 177 presses, 50 blips and 331 lift-offs recorded on this car. The jerk rows come from a driveline model that has since been removed: it ranked the versions unlike the car did ([CALSIM.md](../../../docs/CALSIM.md#what-it-does-not-judge)). Do not decide by them. Torque is what is in the cylinders, not the ECU's estimate.

| | v4 (on the car) | v5 | v5 + air lead | **v5 p2** |
|---|---:|---:|---:|---:|
| Torque behind the smoothed request, ms | 230 | 250 | 130 | **130** |
| Until the engine pulls, ms | 590 | 460 | 360 | **380** |
| … light press (under 15 %) | 980 | 665 | 540 | **550** |
| … 1900 rpm and up | 650 | 510 | 420 | **430** |
| … firm press (40 % and up) | 250 | 205 | 170 | **210** |
| Modelled jerk, median / roughest 10 % | 3.4 / 14.5 | 3.7 / 11.8 | 4.5 / 12.1 | **4.3 / 10.3** |
| … brisk press (15 to 40 %) | 4.0 / 5.5 | 4.2 / 5.6 | 4.9 / 8.8 | **4.9 / 7.8** |
| Downshift blip: revs its torque can add | 754 | 1095 | 1226 | **1050** |
| Lift-off, modelled jerk | 2.3 | 2.6 | 2.9 | **2.9** |

**The price: brisk presses at low revs get rougher** (7.8 against 5.6 in the worst tenth). The slack in the drivetrain is crossed faster. Ramp shape
around zero torque is the next thing to work on; × 1.4 everywhere is a first value, not a tuned one.

`simulate.py starts`, lowest revs in first gear:

| | v4 | v5 | v5 p2 |
|---|---:|---:|---:|
| Gas and clutch together, from standstill | 768 | 768 | **906** |
| Gas and clutch together, rolling at 3 km/h | 578 | 768 | **940** |
| Light foot, from standstill | 740 | 744 | 763 |
| Revs first, then clutch | 838 | 844 | 844 |

At fixed revs a step from 22 to 60 Nm takes (63 %, this car's plate offset): 540 → 280 ms at 800 rpm, 380 → 150 at 1200, 320 → 130 at 1600, 270 → 130 at 2000,
120 → 100 at 4500.

### By complaint

| Complaint | Effect of p2 |
|---|---|
| E1, E4, V9 (lag, random-feeling delay) | the main target. The delay was not random: air behind the request, by an amount that depends on revs and on how far the torque has to climb |
| E9, V10 (pulling away with a little gas) | clear, when gas and clutch come together. Little if the revs are up first |
| E15, E14 (blips) | either more revs for the same dab (ramps as in v5) or v5's revs with softer ramps. p2 has the second |
| V4, V7 (jostling when getting on the gas) | possible, through ramps that finally act directly. Firm presses better, brisk ones worse so far |
| M3 (pump silent at ignition on) | should fix the silent pump (the code path runs in the emulator). It covers up a pressure loss and does not repair it |
| E5, E6, E9 (load or clutch with the foot barely on the gas) | clear, by the new idle support |
| E21 (moving on the clutch alone, no gas) | no change: idle control itself is untouched |
| E11, V2 (lift-off), E13 (slow rev drop) | no change: the plate is already closed |
| E19 (fan) | about 10 rpm less dip |
| A1, A2 (air conditioning) | no change |

## How sure is this

- **The real code runs, not a copy of it.** `tools/simtec_emu` executes the program file itself (throttle task every 10 ms, air model every half
  turn) against a simulated intake. Instruction decoding agrees with Ghidra on over 90,000 instructions.
- **The stock program in that loop describes this car** with nothing fitted to the air's timing (`python3 -m tools.simtec_emu.replay`): throttle plate within 0.7 points of the recorded one
  (median of 177 presses), torque within 3.6 Nm, drop in revs in 120 clutch starts within 49 rpm (calsim, which was fitted to them: 38).
- **Wrong assumptions were tried** (`simulate.py steps`): intake 30 % slower or faster, slow throttle motor, 15 % more or less throttle area, 10 % worse
  breathing. Always about twice as fast as stock. Overshoot stays under 1.3 Nm, except 3.6 Nm if the intake fills 30 % faster than the ECU believes.
- **It does not feed surging:** with ±40 rpm at 1 and 3.6 Hz and ±25 rpm at 12 Hz the torque swing is the same as on stock or smaller.
- **Switched off it is stock:** every byte of firmware RAM equal over 300 steps of the air path (stock calibration and v5) and over 7 s of the whole torque path with idle control, fan, cruise and
  Level 2 running.
- **Idle, light pedal, stalls and fan** run in `tools/simtec_emu/engineloop.py`: all torque tasks and the complete Level-2 monitor drive a simulated engine, clutch and car. It idles at 785 rpm with 21.5 Nm
  loss and no Level-2 fault, like the car. Friction, sudden loads and fan torque in it are assumptions.
- **Level-2 load check** (the real one, run alongside): smallest margin 9 counts as on stock, never counted. Level-2 and Level-3 code untouched.
- **Fuelling:** charge used for the fuel against charge drawn one revolution later: 13 % rich and 2 % lean at the 90 % mark, stock 12 and 6. A rough
  measure, without wall film.

**Not covered**
- How much the car shakes.
- Presses come from drives with other calibrations. A driver who gets torque sooner will press less.
- The ECU's own torque estimate reads up to 16 Nm above an instant step for a moment (stock 6). Level-2 allows 50 Nm for 0.5 s. ESP intervention, real cold
  starts, limp modes and altitude were not run.
- No interrupts and no timing in the emulator. The new code reads the value that can change under it only once, for that reason. p2 adds about 230 instructions to some 15,400 every 10 ms.
- It needs three more call levels on the system stack and 64 bytes of RAM (`D780`–`D7BF`) that nothing in the program refers to. Check both on the car before any flash, engine running, after a drive:
  `python3 -m tools.ecu_log -p PORT program-room` (read-only). Expected: RAM unchanged, at least 40 bytes of stack left.
- Camshafts were held still, no purge.

## Looked at and left out

| Idea | Why not |
|---|---|
| Anti-stall floor that looks 0.2 s ahead while revs fall | 2 to 16 rpm. The air lead does the job |
| More air than the smoothed request, held back by spark | not needed once the air keeps up, and it burns fuel for nothing |
| Air lead when closing | no authority, plate already on its stop |
| Anti-jerk in idle control | biggest unknown, see [PROGRAM_CHANGES.md](../custom/PROGRAM_CHANGES.md) |
| Idle support above 20 + 20 Nm | gets past the Level-2 limit |
| Launch control, pops and bangs | wear and heat for no use |
| Automatic rev matching | the ECU cannot know the next gear, and it would be gear-specific |

## Before it can go on a car

1. **A bench ECU.** `tools/simtec_flash` writes only the calibration. Writing the program (`$36` mode 1) is not written yet and must be tried on the spare
   ECU, including a deliberately interrupted flash. **After the program it must also write the engine-type pair `0x90110` = `16 E9`** (`$3B FB`): it is
   blank in `O758301C.BIN` and in our p2 file, and without it the program never starts the engine ([note 40](../re/notes/40_watchdog_level2.md) §5). Read the
   pair from the spare ECU first to confirm the value and the method.
2. p2 with all switches off on the bench: starts up, no fault codes, checksums accepted, communication as before.
3. One switch at a time on the bench, then in the car: all off, pump prime, cruise, clutch to start (clutch up, half down, unplugged switch), log, overheat (with `oh_hi` lowered for one test), fan, idle support at half limits
   (`ls_imax`, `ls_pdmax` 320), air lead at half gain (`al_up` 24 24 22 19 10 4 0 0).
4. After each: check drive, fault codes, `program-room`.
5. Rebase `p2`'s companion calibration onto the latest settled calibration (`v9`+ once road-tested; `build.py` currently still sits on `v5` as a frozen build baseline) and re-tune `al_up` + ramps on top of it so calibration issues are never confused with program changes.

## Files

`patches.py` source of the changes, `build.py` puts them in and checks every replaced byte, `simulate.py` (recorded drives) and `simulate_idle.py` (idle, light pedal, Level-2 stress, fan) the comparisons, `ghidra_check.sh` second
opinion on the machine code, `out/` the two images. Emulator, assembler and tests: [tools/simtec_emu](../../../tools/simtec_emu).

```bash
python3 ecu/simtec75/program/build.py
python3 -m unittest tools.simtec_emu.test_emu
python3 ecu/simtec75/program/simulate_idle.py light
python3 ecu/simtec75/program/simulate.py drives --set al_up=24,24,22,19,10,4,0,0 --ramps 1.2
```
To try another change: a new `Patch` in `patches.py` with its own switch byte.
