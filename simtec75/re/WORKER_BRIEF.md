# Worker brief: naming one address range of the Simtec 75 program

You are reverse-engineering the Siemens Simtec 75 engine ECU firmware: C167/C166 CPU, Tasking C, program O758301C (2008),
calibration SA58300A (Opel Astra-H, Z16XER 1.6 16V, manual gearbox, cruise control retrofitted). The work is read-only
and nothing is flashed. The owner wants the firmware understood well enough to trust a future *calibration-only*
change: smoother pedal response and load-change damping, uniform behaviour, no performance goals. Your names and notes go into a shared map.

Do the work yourself. Do not start subagents, do not commit to git, and do not edit files other than your two output files.

## Read first
1. `ecu/simtec75/re/README.md`: layout, memory map, naming conventions.
2. `ecu/simtec75/re/notes/01_lib.md`: the math/map library (names already applied in decomp). It also covers C166
   conventions: args in R12–R15, return in R4(/R5), MDH/MDL, PSW.USR0 flags, and fixed-point scales.
3. `docs/ECU_SIMTEC75.md`: what is already known about the torque path, idle, clutch and the engine state machine.
4. `ecu/simtec75/re/symbols/00_known.tsv` and `01_lib.tsv`: existing names.

## Sources
- `ecu/simtec75/re/decomp/<entry>.c`: decompiled C plus full disassembly per function. The decompiler often gets C166
  argument passing wrong, so trust the disassembly. `DAT_00e4ea` style names are RAM. A 16-bit operand in
  `0x0000–0x3FFF` used via DPP0 is calibration `0x70000+x`. A `0x8xxx/0x9xxx` constant passed to a lib_map*
  function is a map descriptor at `0x90000+(x & 0x3FFF)`.
- `ecu/simtec75/re/functions.tsv`: callers, callees and data refs for every function. Find every user of a RAM
  address with `grep -l 'e4be' ecu/simtec75/re/decomp/*.c`.
- `python3 -m tools.simtec_maps <kind> <desc hex>`: dumps a map's axes and data from the calibration.
- `ecu/simtec75/re/ghq.sh <your-id> <Script.java> args`: Ghidra queries on your private project copy (~10 s each).
  Scripts: RefsTo.java <hex>[-<hex>], Callers.java <hex>, Dis.java <start> <end>, Dec.java <hex>.
- The binaries: `ecu/simtec75/sps/O758301C.BIN` (file offset 0 = 0x90010) and `SA58300A.dr` (offset 0 = 0x70000).
- Chip reference: C167CR SFRs (ADC ADDAT/ADCON, CAPCOM CCx/Tx, GPT1/2, PWM, ports P0–P8, S0CON/SSC, CAN module at
  0xEF00, watchdog). Identify peripherals from the SFR addresses you see.

## Task
Go through every function whose entry lies in your range and, for each one:
- Work out what it does.
- Name it using a subsystem prefix from the README.
- Name the RAM variables it **writes**. Whoever writes a variable owns its name. Name variables you only read when
  the meaning is clear, with confidence `med` or `low`.
- Name the calibration scalars and maps it reads, and include units or scales when you can infer them. Dump each map
  with `tools.simtec_maps` and quote the key values in your notes.

Also:
- Gaps inside your range that look like code but have no function, i.e. byte ranges between functions that aren't
  `FF` padding. Find the real function starts and add `func` rows for them. They usually follow a `RETS`
  (`DB 00`) or `RET` (`CB 00`). Say what they do if you can, using `Dis.java`.
- Group your functions into modules or subsystems. The Tasking linker keeps each source file contiguous, so look
  for the boundaries.
- Flag in your notes, prominently:
  (a) anything safety- or protection-related: torque monitoring/plausibility, limp-home, rev limiter, overheat,
      catalyst or knock protection, immobiliser, watchdog;
  (b) anything that a change to the pedal maps, load-change damping, idle or fuel-cut tables would interact with;
  (c) anything relevant to the owner's driveability complaints: pedal lag and dead zone, lift-off jolt, rev hang,
      the clutch "black hole" on downshifts, a second idle point around 500 rpm, weak cold idle, gutless below
      2000 rpm;
  (d) surprises.

Breadth first: give every function in your range at least a low-confidence name and a one-line description before
going deep on any one. Then go deeper on whatever matters most for (a)–(c).

## Deliverables (only these two files)
1. `ecu/simtec75/re/symbols/<NN>_<range>.tsv`: header `kind\taddr\tname\tcomment\tconfidence`. Addresses are hex without 0x:
   functions as 6 digits (`0d0814`), RAM as 5 digits (`0e4be`), calibration as 5 digits physical (`70538`), map
   descriptors as 5 digits physical (`921a4`). The comment is one line. Every function in your range gets a row.
2. `ecu/simtec75/re/notes/<NN>_<range>.md`, in this order:
   - modules found (address span, purpose);
   - per-function table (address, name, one-line description, key RAM/calibration);
   - calibration items read, with values;
   - the flags (a)–(d);
   - open questions;
   - cross-references: things you saw your range use from other ranges, with your guess at what they are.

Your final reply should be 8–15 lines: the modules found, the most important findings for (a)–(d), and how many
functions are left at low confidence.

## Save as you go
Usage limits can cut a run short. Write both output files early, after the first ~15 functions, and rewrite them
as you progress, so partial work survives. If your output files already exist from an earlier interrupted run,
read them first and continue from where they stop.

## Facts established by wave 1 (2026-12-07), so you don't have to rediscover them
- **Time base** (`notes/02_sys.md` §2 has the full task table, task id → function → rate):
  - The hardware tick is 1 ms (CC26), the scheduler tick 5 ms, and the rate groups are 10 ms, 100 ms and 1 s.
  - The torque chain is tasks 0x80–0x88 every 10 ms, so one "pass" of `tq_loadchange_damping` or
    `tq_antistall_floor` is 10 ms.
  - `eng_state_machine` runs on the first crank segment after each 10 ms tick.
- **Pointers:** the decompiler shows near pointers as `DAT_07xxxx`, which are RAM or SFRs, not calibration.
  For example, `DAT_0735ee` = RAM 0xF5EE and `DAT_072f00` = CAN register 0xEF00. Check the disassembly.
- **Level-2 torque monitor** (`notes/04_0a5.md`):
  - Its calibration has an extra additive checksum at cal 0x73EDC.
  - It keeps copies of some main values: anti-stall 0x73A23/0x73A68/0x73A66, and an idle-target cap of 1216 rpm at 0x7E8E2.
- **Diagnostics** (`notes/05_0aa.md`):
  - `tools/dpid_decode.py` decodes the 0x5E8 DPID stream in real captures into named variables. The captures are
    in `traces/2026-12-07_ecu/revdrop2.log` and `traces/2026-12-06_ecu/drive.log`.
  - `$23` reads any RAM with the 24-bit form, no security needed.
  - The ECU broadcasts rpm, pedal, throttle and torque on HS-CAN 0x110/0x120 every 10 ms.
- **Torque path** (`notes/11_tq.md`):
  - The full chain is documented there. Downstream of the damping, consumers read 0xE588.
  - **Light-pedal rpm fall-through:** with the ECU pedal byte > 0 the engine is in part load. There the idle
    governor, idle reserve and falling-rpm damper are inactive, and only the slow anti-stall floor (cal 0x12B)
    protects against stalling.
- **Clutch and cruise** (`notes/06_0b2.md`):
  - `0b39dc` is `cru_speed_controller`. The cruise max-select is `0d2220` (`tq_demand_cruise_maxsel`).
  - The software clutch detector is disabled by calibration.
  - Fault ids → DTC table is in that file.
- **Calibration map** (`cal_map.tsv`, `notes/14_cal_variants.md`): every calibration byte is attributed to a
  map/scalar and its readers. Use it.

## Facts established by wave 2a (2026-12-07)
- **Crank/cam/ignition/injection ISRs** (`notes/03_099.md`):
  - External watchdog Q/A is task 0x32 (`099b88`); level-2 ROM test is task 0x57 (`09aada`); incremental CRC is `09ad0e`.
  - Second CAN controller (CAN2 at 0xEE00) carries ESP/TCS torque requests (`0xCEDC`); knock-chip SPI frame is `0xCD78`.
  - `0xF744` (T5) / `0xF730` (T1) are 180 °CA crank periods; main rpm `0xE15A` uses T1; coil/injector cuts are `0xCD26` / `0xFD88.0–3`.
- **Idle speed control & cam phaser** (`notes/07_0b7.md`):
  - `0bb220–0bc156` is the full idle controller (P `0xD3B4`, D `0xD3B6`, I `0xD3B8` added into anti-stall floor `0xE4D6`, reserve `0bc00a`, adaptation `0bb220/0bb568` into the loss model).
  - Warm min-combustion torque `0x7E27C` = 0 and warm I-preload `0x78102` = 0 (at ≥ 60 °C).
  - `0bc1b2–0be5d2` is the cam phaser (VVT) release/adaptation/position controller (tasks 0x7C/0x7D, 0x7A, 0x1B).
- **Engine state machine & fuel cut** (`notes/12_0d6.md`):
  - `eng_state_machine` (`0d997c`, `0xCC01`: 2=idle, 3=part load, 4=overrun, 5=fuel cut) runs per crank segment gated by 10 ms; fuel-cut delay `0x7D600` = flat 90 (0.9 s); fuel-cut continues below idle target down to `0xCC08`; catalyst overheat (`0xFD7A.10`) inhibits fuel cut ≥ 60 km/h.
- **NVM, ignition efficiency & reprogramming** (`notes/13_0dc.md`):
  - `0dc484` is spark efficiency (task 0x88); `0dccxx–0dfxxx` is adaptive flash block EEPROM emulation (`nvm_app_restore_all` / `nvm_store_all`); knock adaptation `0xC96A..0xCA59` persists across key cycles (0x80 = no retard).
  - `0dfxxx–0e0c22` holds `crk_sync_mgr` power-state hooks (`0xF3BE`), reprogramming entry, and immobiliser cipher.
