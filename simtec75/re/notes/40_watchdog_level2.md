# Watchdog self-test, Level-2 leftovers, start and stop hooks (package 35, 2026-12-24)

Names, values and units are in [`symbols/35_watchdog_level2.tsv`](../symbols/35_watchdog_level2.tsv). This file only explains how the
parts fit together, what was settled and what is still open. All from the disassembly unless it says otherwise.

## 1. The watchdog questions and answers: why these tables must not be edited

A second chip next to the processor checks that the processor still calculates correctly. It asks 40 questions over a serial link
(`sys_wdm_exchange` `099b88`, every 10 ms): **10 groups (0 to 9) with 4 types each**.

1. Types 0 to 3 each run a processor self-test (`09a3fe`, `09a586`, `09a676`, `09a82a`) on the seed word of the group (`0x9343A`).
2. Type 2 also starts task `0x59` (`0c7344`). It takes **element [group]** of each of the 23 input arrays (`0c738a`) and runs them through
   a **copy of the Level-2 torque monitor**:

   | Step | Self-test | Real monitor |
   |---|---|---|
   | permitted torque | `0c7516` | `0a8634` |
   | actual torque | `0c76ba` | `0a755e` |
   | too much torque? | `0c7858` | `0a58c2` |
   | rpm limit kept? | `0c78d2` | `0a5460` |
   | reaction | `0c7910` | `0a5040` |
   | pack into one word | `0c799c` | - |

3. The result `0xE7C4` = (permitted - actual + unfiltered permitted + demand + torque counter + 256 x rpm counter) XOR (status word & `0xFF00`).
4. Type 3 looks `0xE7C4` up in the 10 answers at `0x716F6` (`09a3da`). The reply is `self-test 3 - group + position found` (`0xFF` if not
   found), so **it is right only if the result equals answer [group]**.

**Checked by running the real firmware** (`0c7344` in `tools/simtec_emu`, all 10 groups): the 10 results equal the 10 words at `0x716F6`
exactly, in stock `SA58300A`, in the other six O7583 files and in custom v1 to v7. Changing one input by 1 changes one or more answers in
most cases. The `TD/TH/TM` files belong to another program and don't match this one.

So the inputs, maps and scalars are **test data with their own values**. The engine never uses them: editing them can't improve anything, and it
makes the reply wrong. The ECU also gives wrong replies on purpose (every 30 questions) to check that the chip notices.

## 2. Facts settled here

| Item | What it is | Evidence |
|---|---|---|
| Maps `0x91F1E` to `0x91F52` | only the self-test's. The monitor has its own maps (`0x7E6E9` to `0x7E916`, `0x73ACE`) | the only reader of each is `0c7516`, `0c76ba` or `0c7858` |
| `0x716F6` to `0x71709` | the 10 expected answers | `09a3da` |
| Ends of the test maps | `0x75A8D`, `0x75C8B`, `0x75F61`, `0x76C1B`, `0x78149`. The items right after them are ordinary ones: port air temperature (`0x75A8E`, `0x75ACE`), knock coolant scale (`0x75C8C`), cam solenoid power (`0x75C94`), cruise start values (`0x75F62`, `0x75F8A`), flap spark corrections (`0x76C1C`, `0x76C4C`), spark curve mix (`0x7814A`), cam tracking limits (`0x78150`, `0x7815C`), idle error filter (`0x78168`) | map sizes in the descriptors |
| Fault `0xFD20.0` (`0a4f88`, `0x73A52`) | compares two readings of **pedal sensor 2**: `0xCF13` is the ECU's own ADC value (`0xF9BA` / 4, latched at `0a1802` to `0a180c`), `0xCF11` is byte 5 of the chip's frame. More than 0.24 V apart for 480 ms gives light limp mode | SPI interrupt `0a1722` |
| `0x73A8C` `c_mon_ign_raw_max` | **upper** limit: the smaller of `0xCAC2` and 16 (6°) is used | `0a7438` |
| `0d53fa` `sys_kl15_on_check` | ignition on (`0xFD8A.11`) and `0xFDE2.10` = 0 | `0d53fa` |
| `0x936BA` `prog_coil_due_idx` | which coil is due | `09da32` indexes the coil states `0xCD2A` |
| `0x701D3` `c_coil_multispark_pause` | pause between repeated sparks, 0.128 ms | `09ff36` |
| `0x904EA` block | the first 8 bytes are used by the boot block's memory test ([58](58_fuel_lambda.md)), the rest is immobiliser and CCP data | `0e0a30`, `0e0c22`, `0a99f0` |
| `0xE7E1` / `0xE7E2` | code of the last error / restart counter | `09a2fa` |
| Fan relay pattern of this car | `0x70832` = `0x0042`: the car is coded with A/C (config word `0xC514`: bit 10 = 1, bit 11 = 0), so `0xFD74.11` = 1 | `0d3e62`, `0d3f38` |

## 3. How the monitor follows the main spark angle

The monitor takes the difference between the main program's best spark angle and its own map `0x7E81C`, limits it to +6° (`0x73A8C`), adds a
limited coolant correction and puts the sum on map `0x7E85C`. In stock both maps are identical, so the monitor uses the main program's angle as
long as that is at most 6° earlier than its own map. If a calibration made the main best-spark maps more than 6° earlier, the monitor would stop
following and would calculate **more** torque than the main program, which uses up the tolerance.

## 4. Coils

The ECU repeats the spark several times during and shortly after a cold start (coolant below 60 °C): charge, spark, 0.128 ms pause
(`0x701D3`), charge again for the time in `0x71E14`. A separate limit (`0xF6EA`) switches a coil off if the spark hasn't come after 1.25 times
the normal charging time (1.0 above 15.6 V).

## 5. Still open

- **What the monitoring chip does after wrong replies.** The code only shows that the ECU sees an error request (`0xFD94.4`), and that it resets itself
  after its own errors, up to 7 times, then goes into the strong reaction. The chip's data sheet or a bench test with one changed answer would settle it.
  "Hardware watchdog resets" in `build.py` is likely but not proven here.
- `0xCF11`: that the chip's byte is its own reading of pedal sensor 2 is inferred from the comparison and from its neighbours (`0xCD82` ECU
  temperature, `0xCD84` fuel level). A log of `0xCF11` and `0xCF13` while pressing the pedal would settle it.
- `0xCE0C` bit 4 (settled 2026-12-24): the variant byte `0x90110` and its complement `0x90111` are blank only in the program *file*. The
  dealer tool writes them after the program (`$3B FB`, [note 15](15_boot.md) step 8). The forum dump, read out of an ECU, holds a valid pair `18 E7`,
  and `18` is what `WA`'s `0x7007F/80` asks for. With `SA` (`31 36`) this car's pair must be `16 E9` (worked out, not read), otherwise check
  `0d3eea` fails, bit 4 stays set and `097fb8` never starts the engine. **A program flash must write this pair too.**
- `0x70830` bits 2 and 3 (`0xFD76.1`): no reader found; off in stock.
- `0x70568`: 100 km per count is inferred from the numbers.
- Output driver set-up digits (`0x93712`, `0x9371A`): need the chip's data sheet.
