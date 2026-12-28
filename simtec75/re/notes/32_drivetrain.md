# 32 · Drivetrain: clutch, gear, engagement, brake and state-machine edges

Package W6 covers **24 functions**, **23 map descriptors**, **191 calibration scalars/data entries**, and **19 RAM symbols** in [symbols/27_drivetrain.tsv](../symbols/27_drivetrain.tsv) (`high` 146, `med` 91, `low` 20). All claims below are verified against the disassembly listings in `decomp/*.c` and the binaries `ecu/simtec75/sps/SA58300A.dr` (stock), `ecu/simtec75/custom/out/SA58300A_custom_v2.dr` (v2), and `ecu/simtec75/sps/O758301C.BIN` (program).

Cross-references: [notes/06_0b2.md](06_0b2.md), [notes/11_tq.md](11_tq.md), [notes/12_0d6.md](12_0d6.md), [notes/13_0dc.md](13_0dc.md), [notes/24_handover.md](24_handover.md), [notes/26_status.md](26_status.md).

## 1. What this package covers

- Clutch switch debounce (`0b4d7e`), disabled software clutch detector (`0b2c5e`), and cruise cancel conditions (`0b35d2`).
- Cold-start catalyst window timer callback (`0dc7ea`) and who arms `0xF632` / `v_start_gear_flags` bits 0, 12, 13 (`0d997c`).
- Wheel-speed CAN source (`0b293e`, `0b29d0`), speed/ratio/gear calculation (`0d410c`), and P0500 speed-sensor check (`0d451c`).
- Engagement (`0b505e`, `FD40.13`), overrun-decoupled (`FD40.14`), and lift-off flare detection (`0b5368`, `0b5054`, `FD40.15`).
- Brake-switch plausibility (`0af0ae`, `0af176`, `0af322`), brake-booster vacuum model (`0af50c`, `0af5b2`), and brake-override (`0cde9c`).
- Full-load detect (`0d566e`), idle-exit released check (`0b4c56`), cruise fuel-cut gate (`0b3e40`), idle closed-loop enable (`0bbec6`, `FD4E.2`, `0x704A3`), `eng_state_machine` (`0d997c`, including `FD6A.8`), and drag-reached latch (`0d108a`, `0d123e`, `FD6E.13`).

## 2. How it works

### 2.1 Clutch input, debounce, and disabled software detector

- **Debounce — [0b4d7e](../decomp/0b4d7e.c) (`io_switch_inputs_debounce`, 10 ms task `0x1F`)**: 3-sample shift registers require 3 consecutive identical samples (20–30 ms to flip):
  - Clutch P3.3 inverted → `0xC7E8` → `FD40.7` (`0b4d82–0b4db8`).
  - Brake light switch (ADC `0xF99C * 0x30 >> 8`, divided by battery `0xCD3A`: on `> 0x70424 = 128` [50 %], off `< 0x70425 = 38` [15 %]) → `FD40.12` → `0xC7E9` → `FD40.8` (`0b4dba–0b4e40`).
  - Brake test switch P6.6 inverted → `0xC7EA` → `FD40.9` (`0b4e42–0b4e78`).
  - `FD86.2` → `0xC7EB` → `FD40.10` (`0b4e7a–0b4ea4`); P2.11 → `0xC7EE` → `FD52.13` (`0b4ea6–0b4ed0`); generator L P8.3 → `0xC7EF` → `FD40.11` (`0b4ed2–0b4efc`).
  - On manual with `cal 0x7047F = 1` (`0b4efe–0b4f16`): `FDC4.14 = FD40.7` (debounced clutch switch), and `bcmp fdc4.e, fd3a.b; bmov fdc4.5, 0xff10.2` (C166 PSW.C = OR) sets **`FDC4.5 = FD40.7 | FD3A.11`**.
  - `FDC4.4` is debounced from `FD40.10` with `0x70297 = 0`, `0x70330 = 255`, `0x70338 = 255`, enable `0x704BB = 0` (`0b4f1e–0b4f7e`).
- **Software clutch detector — [0b2c5e](../decomp/0b2c5e.c) (`drv_clutch_soft_detect`)**: computes `0xC7B9` (rpm-gradient delta), then checks overrun (`FDBE.4`), `!FD3A.12`, and `CBC6 > cal 0x7042F` (`0b2c86–0b2c96`). Both stock and v2 have **`0x7042F = 255`** and `CBC6` is a `u8` km/h byte, so `CBC6 > 255` is never true. **`FD3A.11` and timer `0xF5F6` are permanently disabled.** Thus `FDC4.5` is strictly the debounced physical clutch switch.
- **Cruise cancel — [0b35d2](../decomp/0b35d2.c) (`cru_cancel_conditions`)**: cancels/inhibits cruise (`FD3C.6/.7/.8`, reason `0xC7C2`) on brake switches, `FDC4.5` (manual clutch), TCS (`0x702DA = 4` passes), `FD34.5` (`0x704B6 = 0`, disabled), faults, speed outside `0x7088C..0x7088A` (20–255 km/h), rpm `> 0x7026E` (213 = 6816 rpm), accel outside `0x708BA..0x708BE` (−92..+230 ≈ −2..+5 m/s²), brake-not-pressed-since-start (`0x70476 = 1`), config mask `0x70530 = 0xE004`.

### 2.2 `v_start_gear_flags` (`0xFDC4`) bits 0, 11, 12, 13 and timer 7 (`0xF632`)

These bits have **no clutch meaning**:
- **`0xFDC4.11`** is set by [0d566e](../decomp/0d566e.c) (`eng_full_load_detect`, `0d5678–0d5686` and `0d56a4–0d56a8`) when pedal `> cal 0x702BC = 102` (40 %) or auto gear selected (`FDC4.6`). It latches to end cold-start catalyst idle mode.
- **100 ms soft timer 7 (`0xF632`)** is armed by **`eng_state_machine` ([0d997c](../decomp/0d997c.c))** on the **crank → run** transition (`0da094–0da14c`), provided all four inhibit flags are **0**: `FD42.11 = 0`, `FD2A.7 = 0` (brake-booster low vacuum from [0aef42](../decomp/0aef42.c)), `FD9E.4 = 0` (no fault id 4), and `FD9E.5 = 0` (no fault id 5). It multiplies `c_catstart_window_time` (`0x78356`, axis `0x70D40`: `[0,0,0,1000,1000,0,0,0]` × 100 ms) by the odometer factor (`0x9280E` manual, flat 255). If nonzero, `0da14a–0da14c` sets **`FDC4.13` and `FDC4.0`**.
- `0da14e–0da1e2` similarly loads `0xF630` from `c_catstart_lean_time` (`0x7840E`, axis `0x70D27`) and sets **`FDC4.12`** if nonzero.
- **[0dc7ea](../decomp/0dc7ea.c) (`catstart_window_timer_cb`)** runs when `0xF632` expires and clears `FDC4.13` and `FDC4.12`. [0d5d46](../decomp/0d5d46.c) clears `FDC4.0` when `FDC4.13` drops (or on MAP/MAF faults); [0aef42](../decomp/0aef42.c) and [0d97a8](../decomp/0d97a8.c) also clear `FDC4.11/.12/.13` and zero `0xF630/0xF632`.

### 2.3 Wheel speed, speed-sensor check, and gear calculation

- **[0b293e](../decomp/0b293e.c) (`can_rx_wheel_speed`)**: walks the 4-byte offset table `cal 0x75207 = {0, 2, 4, 6}` and picks the **first** wheel word at `0xCEE4 + off` whose bit 15 (invalid) is clear (`0b2948–0b2980`). Computes `0xD160 = abs(raw << 1) >> 3`. If none is valid, sets `0xD160 = 0`, `0xC7B5 = 8`. It uses **one wheel**, not an average.
- **[0b29d0](../decomp/0b29d0.c) (`can_rx_wheel_pulses`)**: decodes two 14-bit rolling wheel-pulse pairs (`0xCEF4..0xCEFB`) with fallback and scales increments by `0xC8B4` into `0xD162` and `0xD164`.
- **[0d451c](../decomp/0d451c.c) (`drv_speed_sensor_check`, 1 s task)**: on this CAN-speed car (`FD36.7 = 1`), reports P0500 (id `0x13`) once the 3 s delay `0xE6B2` (300 × 10 ms, counted in `0d410c`) expires (`0d4616–0d4638`), and advances odometer `0xE6A6:0xE6A8` / MIL distance `0xE6AA` from `0xD162/0xD164`. The VSS-pulse path (`0d4528–0d4612`, cals `701D8/702A0/7034B/709C0`) is unused here.
- **[0d410c](../decomp/0d410c.c) (`drv_speed_gear_calc`, 10 ms task `0x2B`)**:
  - Converts `0xD160` to `0xE694` (km/h × 128) and `0xCBC6` (`u8` truncated whole km/h) (`0d432e–0d4362`). Under active P0500 (`FDA0.3`), substitutes `0x70458 = 9 km/h` and gear `0x701BB = 0` (`0d436c–0d437c`, `0d445c–0d4468`).
  - Ratio `0xE692 = (rpm << 8) / CBC6` (integer whole km/h!). PT1-filters into `0xE690` with `lib_lerp_u16(prev, new, 0xFFFF - 0x70538)` (`0d438a–0d43b8`): `0x70538 = 39322`, so gain = `26213 / 65536 = 0.400` per 10 ms pass (τ ≈ 20 ms). `0xCBC4 = 0xE690 >> 8`.
  - Manual gear `0xCBC5` (copied to `0xCBC2` and `0xCBC3` at `0d446c–0d4474`): **0** when cranking, stopped, or `!FD40.13` (`0d4414–0d442e`). Clutch forces gear 0 only if `cal 0x7048C != 0`, which is **0 in all O7583 cals**. Otherwise looks up `0xE690` in step map `0x925A4` (or identical `0x925AC` when `FD74.10`).
  - **Exact `m_gear_from_ratio` (`0x925A4`, axis `0x715B8`, data `0x74DEF`)** via [0a4014](../decomp/0a4014.c) (`axis[i] <= x < axis[i+1] → data[i]`):

| Ratio `0xE690` (raw) | rpm per km/h (`raw / 256`) | `0xCBC5` gear |
|---:|---:|---:|
| `< 6425` | `< 25.10` (axis[0] = 16.06) | `0` |
| `6425..8780` | `25.10..34.30` | `5` |
| `8781..10921` | `34.30..42.66` | `4` |
| `10922..14562` | `42.66..56.89` | `3` |
| `14563..26984` | `56.89..105.41` | `2` |
| `26985..65534` | `105.41..256.0` | `1` |
| `65535` | `>= 256.0` (includes standstill / `FDC4.7`) | `0` |

  - **1-pass lag**: `0d410c` writes `0xCBC5/0xCBC2/0xCBC3` *before* calling `drv_engaged_detect` (`0d44b6`), so a flip of `FD40.13` inside `0b505e` updates `v_gear` on the **next** 10 ms pass.
  - Updates `FD76.10` (vehicle moving) = `CBC6 > cal 0x70437` (2 km/h) (`0d44ba–0d44c8`), and counts down `0xE6B2` (`0d44ca–0d44e2`).

### 2.4 Engagement, decoupled, and lift-off flare (`0b505e`, `0b5368`, `0b5054`)

- **[0b505e](../decomp/0b505e.c) (`drv_engaged_detect`, 10 ms)**: `cal 0x7048D = 0` disables the alternative air-charge logic (`0b5070–0b50e8`, cals `70245/704C0/70644/709EE`, map `0x90D76` all zero).
  - **Overrun-decoupled `FD40.14`** (`0b50ec–0b51ec`): requires `pedal = 0`, overrun or FC (`FDBE.4/.5`), `speed > 7 km/h` (`0x70457`), coolant `> 0` (`0x7037A`). Switch path (`0x704B1 = 1`, clutch pressed `1..49` passes [`0x7032E = 0`, `0x70328 = 50`], no P0704 `FD9E.10`): needs `CFF2 - E4E6 > 480` (15 Nm, `0x7098C`), `CADB > map 0x90D96 - 0x80` (all 0 → `-128`, always passes unless `-128`), and pedal rate `0xD1B4 < -983` (`0x70956`). Fallback path (no switch, held ≥ 50 passes, or P0704): rpm rise above latch `0xD1B6` + map `0x90D56` (50..300 rpm), `CADB > map 0x90D5E - 0x80` (20..74), and `0xD1B4 < -983` (`0x70958`). Since `cal 0x703E2 = 1`, `FD40.14` clears `FD40.13` but does **not** directly gate fuel cut in `0d997c`.
  - **Engaged `FD40.13`** (`0b51f0–0b5346`):
    - Speed `< 2 km/h` (`0x7044A`): cleared (`0b51f4`, `0b5330`).
    - Idle state (`FDBE.2`) **and** `0xE16C (= idle_target - rpm) > -100` (`0x70936`, i.e., `rpm < idle_target + 100`): **`FD40.13 = !FDC4.5`** (`0b520a`). **This is the only place the clutch switch directly clears `FD40.13`.**
    - **If already engaged**: cleared if **calculated gear changed** (`C7F4 != 0 && CBC2 != C7F4`) **and** (`rpm32 >= 141` [4512 rpm, `0x70246`] **or** `0xE592 <= 4480` [140 Nm, `0x709D2`]) (`0b5216–0b523a`). Large-oscillation disengage needs `pedal < cal 0x702B2 = 0` (impossible, disabled). `FD40.14` clears `FD40.13`.
    - **If not engaged**:
      - Overrun/FC (`FDBE.4/.5`): `CADB > -19` (`0x709EF`, s8 byte `0xED`) increments `0xC7F2` (reset on entry from drive); sets `FD40.13` when `C7F2 >= 30` (`0x70304`), i.e. on the **31st qualifying pass** (~300–310 ms) with **no clutch or gear check**.
      - Drive (not overrun/FC): `pedal > 3` (`0x702B4`, 1.2 %), `CBC4 < 167` (`0x702C7`), and `|0xE5FE| < map 0x90D8E(speed)` (5120@5..3200@120 km/h) increments `0xC7F2` (reset on exit from overrun/FC); sets `FD40.13` when `C7F2 >= 14` (`0x70303`), i.e. on the **15th qualifying pass** (~140–150 ms).
      - Fast oscillation-reversal engage (`0b52ee–0b5320`): `pedal > 49` (`0x702B3`, 19 %) and (`0xE5FE > limit && Δ < -192` [`0x70940`] or `0xE5FE < -limit && Δ > 640` [`0x70942`]) sets `FD40.13` immediately.
- **[0b5368](../decomp/0b5368.c) (`drv_flare_detect`, 10 ms)** and **[0b5054](../decomp/0b5054.c) (`drv_flare_init`)**: disassembly rechecked against [notes/06_0b2.md](06_0b2.md) §3a and [notes/26_status.md](26_status.md) — **confirmed**. `0b5054` seeds `0xC7F8 = 0xC7F6 = 0xFF`. `0xD1B4` decays toward zero using `0x90D9E` (rising: `26,51,241,251`/256) or `0x90DA6` (falling: `13,218,218,230`/256) via signed division toward zero (`0a4970`). Arming (`FD42.0`) needs clutch pressed (or P0704), coolant `> 64` (0 °C, `0x7037B`), `E45A < 17600` (`0x70788`), `CFF2 - E4E6 > 160` (5 Nm, `0x7098E`), and `0xD1B4 < -1638` (`0x7094E`). Trip (`FD40.15`) additionally needs `pedal < 1` (`0x702B6`), `C7F8 > 26` (`0x702EB+1`), single-pass rpm rise `> map 0x90D66` (5..21 rpm/10 ms), and clutch pressed within 26 passes (`0x702D7+1`) or `rpm > arm + map 0x90D6E` (40..300 rpm). Ends after 27 passes (`0x70327+1`), `rpm < 1200` (`0x70684`), or `0xD1B4 > 655` (`0x70950`).

### 2.5 Brake plausibility, booster vacuum model, and brake override

- **[0af0ae](../decomp/0af0ae.c) (`drv_brake_plaus_reset`)**: crank init; reloads timers, moves failed switch bits (`FD2C.9/.10`) to re-check flags (`FD2C.12/.11`), resets pair SM `0xC755`.
- **[0af176](../decomp/0af176.c) (`drv_brake_switch_plaus`)**: faults id 8/9 (P0571/P0703). Enable scalars are **`0x70465`** (stuck on: switch on without a break for `500` passes = 5 s [`0x70702/0x70708`] **between 10 and 90 km/h**, judged when the car passes `0x70436*2 = 90 km/h`; the time restarts below `0x70438*2 = 10 km/h`) and **`0x70466`** (2 hard decelerations [`0x70144/0x70147`] below `0x708C0 = -115` [≈ −2.5 m/s²] above `0x7042E*2 = 50 km/h` for `200` passes [`0x70704/0x7070A`] without switch seen). Calls `0af322`. Sets `FD2C.8` if either fault active.
- **[0af322](../decomp/0af322.c) (`drv_brake_switch_pair`)**: state machine `0xC755` (`0x70467 = 1`). Single-switch disagreement for `250` passes (`0x70700/0x70706`) increments counters against `0x70145 = 20`, `0x70143 = 25`, `0x70148 = 25`, `0x70146 = 25`.
- **[0af50c](../decomp/0af50c.c) (`drv_brake_booster_prep`) & [0af5b2](../decomp/0af5b2.c) (`drv_brake_booster_model`)**: **NOT** a brake-deceleration plausibility check. `0af50c` runs **once at start** (called only from `sys_app_init` `0dcd76`) and picks the **start value** of the **brake-booster pressure** model `0xD10E` per `cal 0x702C9` (`0` fixed `0x70518 = 12060`, **`1` MAP sensor/model `0xD702` [stock/v2]**, `2` ambient, else modelled `0xD110 + 0x704FC`). `0af5b2` (task `0x33`, every 10 ms, in every source mode) then updates the booster pressure model (follows MAP downward through the check valve, moves toward ambient per brake event using peak deceleration `0xD11A` and cals `0x70127/0x7016D..0x70172/0x7045C/0x70564/0x70980`) and road-load residual `0xD112/0xD114` (cals `0x70165/0x70206/0x70534`, map `0x90BD6`). **`0xD10E` is read by `0aef42` (cancels cold-start catalyst window and sets `FD2A.7`), `0aeeb2`, `0aeefe`, `0afb92`, and `0ae5f2` — not by pedal or clutch logic.** The ECU has no booster pressure sensor and no output to the booster: the only stock consequence is the A/C load cut-out `0aeeb2` ([note 25](25_ac_compressor.md)); the cold-start one (`0aef42`) is calibrated off (`0x708E4` = +32767).
- **[0cde9c](../decomp/0cde9c.c) (`sens_pedal_bos`)**: Brake-Override System. With `speed >= 25 km/h` (`0x70454`), valid brake switch pressed, and `pedal_pre_bos > 38` (`0x702B5`, 14.9 %) for `150` passes (1.50 s, `0x70339`), ramps `v_pedal_pos` down toward `38` by `128` per 100 ms (`0x701F5`) and recovers by `13` per 100 ms (`0x701F6`). Brake latch enabled by `0x704BC = 1`.

### 2.6 Full-load detect, released gate, idle CL enable, drag latch, and `eng_state_machine`

- **[0d566e](../decomp/0d566e.c) (`eng_full_load_detect`)**: sets `FD7A.1` when `pedal >= map 0x925EA` (flat `243` = 95 % at all 16 rpm points) or cruise `FD3E.4` (`0b3e40`, `0x90CDE` flat `32113`). With `FD28.13`, `FD7A.1`, `rpm32 >= 0x70289` (16 = 512 rpm), `speed >= 0x7044C` (0 km/h), and `FD68.3` (warm), immediately sets `FD7E.12` and `FDC2.10 = !FD4C.2` (`0x702FA = 0`; nonzero would arm `0xF638` → callback [0d5720](../decomp/0d5720.c)). **`FDC2.10`/`FD7E.12` is full-load enrichment/open-loop/cam, not a fuel-cut enable.** Also sets `FDC4.11` latch (`0x702BC = 102`, 40 %).
- **[0b4c56](../decomp/0b4c56.c) (`tq_idle_exit_check`)**: sets released demand flag `FD3E.12` at `demand <= max(0, map 0x7ACE4(rpm) - 0x705BC [134])`, clears at `>= map` (`[328, 257, 98]`). Uses `E5EE` normally, or `E4BE` in cruise (`FD3C.14`; copies `FD3E.1` when `E4BE == 0`). `FD28.6` (throttle drive off) forces `FD3E.12 = 0`.
- **[0b3e40](../decomp/0b3e40.c) (`cru_fuelcut_gate`)**: called by `eng_state_machine` (`0d9a0e`). Outside cruise states 1 and 2: `FD3E.1 = 1`, `FD3E.2 = 0`, `FD3E.3 = 0`. State 1: all three set. State 2: `FD3E.1` set when `D18E < 0x705C0` (655), cleared `> 0x705BE` (1311); `FD3E.2` from `D190` (`0x709D8 = -13` / `0x709DA = -26`); `FD3E.3` from `D190` (`0x709DC = -39` / `0x709DE = -144`).
- **[0bbec6](../decomp/0bbec6.c) (`idle_cl_enable`, `FD4E.2`)**: variant `cal 0x704A3 = 1` enables state machine `0xC93F` (if `0`, `FD4E.2` simply mirrors `FDBE.2` at `0bc004`):
  - State 0 (off): clears `FD4E.2`. Transitions to 1 on `crank → idle` (`FD4E.3 && !FDBE.1 && FDBE.2`), else 2 on `FDBE.2`, else 3 on `FDBE.4`.
  - State 1 (after start): if `0x704A2 = 0`, PT1-filters `CADB << 8` into `0xD3DE` (`k = 0x7053C = 6554/65536 = 0.100/pass`). Once falling (`C93E < 0`), sets `FD4E.5` and turns `FD4E.2` on only when `rpm < idle_target + 0x70938 (1000)`. If never fell, turns on only when `rpm > 0x70686 (1400)` **and** `E742 > 0x70326 (30 = 3 s)`.
  - State 2 (idle): turns `FD4E.2` **on** (`0bbfac`).
  - State 3 (overrun): on entry loads `0xD3DC = 0x70712 (200 passes)`, counts down to 0, then turns `FD4E.2` **on only if `speed == 0 || !FD40.13`** (`0bbfe0–0bbff4`).
  - *Disassembly quirk*: state changes (`0bbf36`, `0bbfa8`, `0bbfb4`, etc.) fall through to the **old** state's `FD4E.2` write on the transition pass, so `FD4E.2` updates one pass later.
- **`FD6A.8`** ([0cfb1e](../decomp/0cfb1e.c), `0cfedc–0cfee0`): single writer in the firmware! `bcmp fda4.c, fda4.d; bmov fd6a.8, 0xff10.1` (C166 PSW.V = AND) → **`FD6A.8 = P0120 active AND P0220 active` (both TPS sensors failed)**. In `eng_state_machine` (`0d997c`), `FD6A.8 = 1` makes the released gate `R` **false** (`0d9a9c`, `0d9b0a`, `0d9ce2`, `0d9ea6`, `0d9ff0`), so it blocks leaving part load, idle, overrun, or fuel cut (except stall/pedal), and forces limp FC exit threshold `CC08 = 0x7028F = 78` (2496 rpm) at `0d99a6/0d9a06`.
- **Drag-reached latch `FD6E.13` — [0d108a](../decomp/0d108a.c) (`tq_drag_reached`) & [0d123e](../decomp/0d123e.c) (`tq_min_air_calc`)**:
  - `cal 0x70244 = 3` (mode 3, `0d11bc–0d1202`; modes 0/1/2 are unreachable in stock/v2).
  - **Only ONE set path in mode 3** (`0d11c4–0d11d8`): `E578 <= E550` (fast torque request ≤ min ignition torque) **AND** `E55C <= E552` (predicted base torque ≤ `max(E54E, E4D8) + cal 0x709C2 [352 = 11 Nm]`). There is no other writer of `FD6E.13` anywhere in the firmware.
  - **Clear path** (`0d11dc–0d1200`): requires **both** `E578 > E550 + cal 0x709C4 (48 = 1.5 Nm)` **AND** `E50A + cal 0x70640 (1887) >= D6DE` (air setpoint + margin ≥ predicted charge). If either fails, `FD6E.13` holds.
  - `0d123e` also computes `E554 = max(E54E, E4D8) + cal 0x709C8 (288 = 9 Nm)` for `FD6E.14` (`0d1274`).
  - `0d10e6–0d1116`: while in fuel cut (`FDBE.5`), adds `0x7E14C(rpm)` (`+128` below 1800, `+64` to 2500, `0` above, clamped `>= 0`) into `E54E`.
- **`eng_state_machine` ([0d997c](../decomp/0d997c.c))** — key disassembly-verified facts (the decompiler mangles `bfldl 0xfdbe,#X,#0x3f`):
  - `0xF614` (`v_swtmr_fc_delay`) is loaded from `m_fc_delay` (`0x7D600`, rpm × `CBC5`) **only at `0d9f00`**, reached exclusively from `part load → overrun` (`0d9ae6`) and `idle → overrun` (`0d9efe`). It is **zeroed** on `overrun → idle` (`0d9caa`) and `overrun → part load` (`0d9cc0`). It is **not** reloaded on `FC → overrun` (`0d9da0–0d9dbe`) and does **not** dynamically re-read gear while counting down.
  - On stock, `0x7D600` = `0` in gear 0 and `90` (0.9 s) in gears 1–6; on **v2**, `0x7D600` = **`45` (0.45 s) in all cells** (all gears + gear 0).
  - Unreachable fallback `0da21a`: if none of `FDBE.0..5` is set and `FDC2.10` is set, writes `CC01 = 6`.

## 3. Key answers

### 3.1 Shift through neutral (e.g. 3rd → neutral → 2nd) and neutral-vs-in-gear differences

Owner question (`traces/drives/2026-12-19_1842_v2/transcript.md` 18:48:30): *"When you're like going right between neutral and third gear, for example, is that gonna work?"*

**Timeline through a 3rd → neutral → 2nd shift (stock/v2):**
1. **Clutch pressed (physical → `FDC4.5 = 1`)**: 20–30 ms debounce in `0b4d7e` (3 × 10 ms samples).
2. **`FD40.13` (engaged) does NOT clear just because the clutch was pressed.** It clears only if:
   - idle state (`FDBE.2`) **and** `rpm < idle_target + 100` (880 rpm warm), **or**
   - `speed < 2 km/h`, **or**
   - `FD40.14` tripped (fast lift `0xD1B4 < -983`, torque gap `> 15 Nm`, speed `> 7 km/h`, clutch held 1..49 passes), **or**
   - **gear-change rule**: `0xE690` (filtered `rpm*256/whole_km/h`, τ ≈ 20 ms) crosses a `m_gear_from_ratio` boundary (`16.06/25.10/34.30/42.66/56.89/105.41`) **and** (`rpm >= 4512` **or** `0xE592 <= 140 Nm`).
   - One extra 10 ms pass later, `0d410c` writes `0xCBC5 = 0xCBC2 = 0xCBC3 = 0`.
3. **Through neutral with clutch in/out**: while `FD40.13 = 0`, `0xCBC5 = 0` regardless of whether the lever is in neutral or a gear.
4. **Re-engagement after clutch released in 2nd**:
   - In **drive** (`pedal > 3`, ratio byte `< 167`, `|0xE5FE| < 3200..5120`): **15 qualifying passes (~140–150 ms)** before `FD40.13 = 1` (+10 ms for `0xCBC5` to become `2`). Immediate if oscillation reverses sharply with `pedal > 19 %`.
   - In **overrun/FC** (`CADB > -19`): **31 qualifying passes (~300–310 ms)** before `FD40.13 = 1` (+10 ms for `0xCBC5`). **No clutch-switch or gear check** — `FD40.13` can re-set even while the clutch is held down in neutral!
   - If idle drops to `rpm < idle_target + 100` with clutch up: immediate `FD40.13 = 1` (+10 ms for `0xCBC5`).

**Code paths and maps that STILL differ between neutral (`0xCBC5 = 0` / `FD40.13 = 0`) and in-gear (`0xCBC5 > 0` / `FD40.13 = 1`) even on gear-independent calibration:**

*Hard-coded `FD40.13` branches (cannot be flattened by calibration alone):*
- `0d410c` (`0d441c`): `!FD40.13` forces `0xCBC5 = 0xCBC2 = 0xCBC3 = 0`.
- `0d997c` (`0d9a64`): `!FD40.13` sets `FD7E.15` (disengaged-overrun FC allowed without waiting for `FD6E.13`, `0x70495 = 0`).
- `0d997c` (`0d9e1a`): `cal 0x7027C/0x704B8` re-entry ramp skip (inactive: both 0).
- `0d997c` (`0d9c6c`/`0d9d28`/`0d9e30`): `CBC5 == 0` with `speed < 4 km/h` (`0x70453`) skips cut/re-entry ramps.
- `0bbec6` (`0bbfe6`): in overrun, idle closed-loop `FD4E.2` turns **on** after `200` passes when `!FD40.13` (or `speed == 0`), but stays **off** when `FD40.13 = 1`.
- `0d2758` (`0d2770`): `!FD40.13` inhibits active anti-jerk (`FD70.13 = 1`, `cal 0x70460 = 0`).
- `0d0bde` (`0d0c28`), `0d1ed4` (`0d1ef0`/`0d1efe`), `0bb648` (`0bb6ec`/`0bb758`), `0bb8d2` (`0bb8d6`/`0bba48`), `0bbcca` (`0bbcde`/`0bbd1e`), `0af5b2` (`0af69c`): direct `FD40.13` branches in torque demand floor, target/idle-torque, idle PI/PD control, and booster/road-load model.

*Maps that STILL differ between column 0 (`CBC5 = 0`) and in-gear columns on **v2** (confirmed by scanning `simtec75_O7583.json` against `SA58300A_custom_v2.dr`):*
- **Load-change damping** (`0d1538`): `0x7755A` (`m_tipout_z2_man`, 12 vs 10), `0x7765A` (`m_tipout_z3_man`, 12 vs 10/8), `0x7771A` (`m_tipout_idle`, 0 in cols 0–2 vs 25 in cols 3–7), `0x77B0A` (`m_tipin_idle`, 0 in cols 0–2 vs 8 in cols 3–7). Note: axis `0x742D0` is `[0,0,0,1,2,3,4,5]`!
- **Fuel-cut exit offset** (`0c8390`): `0x7CE68` (`m_fuelcut_rpm_offset`, 80 °C row: `[700, 700, 600, 550, 550, 550, 700]`).
- **Idle PD gain by gear** (`0bb648`): `0x782BA` (`m_idle_pd_gear`, `[32768,32768,32768,32768,22938,20972,20972,19660]`).
- **Active anti-jerk** (`0d23ee`): `0x7829A` (`inv_inertia_man`), `0x782DA` (`obs_fb_man`), `0x7AB9C`/`0x7AC3C` (`gain`/`gain_sport`), `0x7E546`/`0x7E566` (`thr_neg`/`thr_pos`).
- **Cruise** (`0b39dc`): `0x74C4F` (`kgear_man`), `0x75F8A` (`i_init_man`).
- **Thermostat target**: `0x77C06`/`0x77C16` (`g2`/`g3`).
- (Already **flat** across gear columns on v2: `0x7D600` `m_fc_delay` = 45, `0x770F5`/`0x77073` `m_fc_exit_rpm32` warm = 40, `0x7745A`/`0x7749A`/`0x7759A`/`0x7769A`/`0x7784A`/`0x7788A`/`0x7794A`/`0x7798A`/`0x77A4A`/`0x77A8A`, `0x7849C` `tq_gear_limit_man`.)

### 3.2 Walkthrough of the two marked clutch-press shocks (`2026-12-19_1725_v2`, petrol)

Both events occurred during the spoken petrol window (`18:05:48–18:29:05`). Times are EET adapter receipt times from `traces/drives/2026-12-19_1725_v2/ecu.log`.

#### Shock 1: `18:09:12.313` (mark `18:09:23.104`, 1st gear, ~1700 rpm, 13 → 12 km/h)
- `18:09:12.103`: `eng_state = 3` (part load), `pedal = 31`, `rpm = 1697`, `tq_target = +17.25`, `tq_actual = +17.0 Nm`. `aj_inhibit=0, aj_allowed=1, aj_active=1` at `12.173`.
- `18:09:12.289–12.313`: fast lift; pedal drops to `0` at `12.313` (`rpm = 1700`, `tq_target = −18.5`, `tq_actual = +4.5 → +2.75`, `antijerk_osc = 14`). `damp_dir=2, damp_zone=2` at `12.384`. `E58A` falls `+17.53 (11.944) → +0.12 (12.243) → −21.06 Nm (12.533)`.
- `18:09:12.603`: `eng_state = 4` (**overrun**, because `1550 rpm > E740` ≈ 1330–1480), last `can_clutch = 0`, `tq_actual = −14.75 Nm`.
- `18:09:12.649`: first **`can_clutch = 1`** (46 ms bracket; physical press debounced 20–30 ms earlier in `0b4d7e`), `speed = 12 km/h`, `can_idle = 0`, `can_cut = 0`.
- `18:09:12.673`: diagnostic confirms **`clutch = 1`, `engaged (FD40.13) = 1`, `flare (FD40.15) = 0`**. `FD40.13` stays `1` because state is overrun (not idle `< 880 rpm`), `FD40.14` didn't trip (`min D1B4 = −55`, needs `< −983`), and ratio was `125–138 rpm/(km/h)` (still inside gear 1 `105.41–256.0`).
- `18:09:12.743`: `aj_active = 1, aj_allowed = 1, aj_inhibit = 0` — anti-jerk stayed **active** right across the press. `idle_cl (FD4E.2) = 0` at `12.892` (overrun with `FD40.13 = 1`).
- `18:09:12.939`: `can_idle = 1` (confirmed `eng_state = 2` at `13.032`).
- `18:09:13.218`: `rpm = 1230`, `speed = 12` → `rpm/spd = 102.5`, **crossing below `105.41` (gear 1 → 2)**. That triggers the gear-change rule (`0b5216–0b523a`) while rpm is still well above `880` → clears `FD40.13` → **`gear_ecu = 0` at `13.242`** → **`aj_inhibit = 1, aj_allowed = 0, aj_active = 0` at `13.311`** → `engaged = 0` confirmed at `13.544`. `can_cut = 0` throughout.

#### Shock 2: `18:15:35.728` (mark `18:15:40.066`, ~1231 rpm, 9 km/h, coolant 98 °C)
- `18:15:35.437`: `eng_state = 3` (part load), `aj_inhibit=0, aj_allowed=1, aj_active=1`. `E58A = +21.75 Nm` at `35.578`. `damp_dir=2, damp_zone=3` at `35.647`.
- `18:15:35.728`: pedal first hits `0` at `1231 rpm` (**below** warm `E740` ≈ 1330–1480), `tq_target = −3.5`, `tq_actual = +15.25 Nm`.
- `18:15:35.787`: `can_idle = 1` (**part load → idle directly, skipping overrun!**), `clutch = 0`, `engaged = 1`, `flare = 0`.
- `18:15:35.857`: `E58A = −10.19 Nm`. `15:35.903`: last `can_clutch = 0`, `tq_actual = −11.75 Nm`, `rpm = 1170`.
- `18:15:35.928`: **`idle_cl (FD4E.2) = 1`** (already ON, from state 2 of `0bbec6`).
- `18:15:35.939`: first **`can_clutch = 1`** (36 ms bracket).
- `18:15:35.997`: `aj_inhibit = 0, aj_allowed = 0, aj_active = 0` — anti-jerk dropped solely because `FD4E.2 = 1` clears `FD70.12` (`0d27e8`), **not** because `FD40.13` cleared.
- `18:15:36.686`: diagnostic confirms **`clutch = 1`, `engaged = 1`, `flare = 0`** (even in idle, because `rpm = 952 > 780 + 100 = 880`!).
- `18:15:36.977`: rpm crosses below `880` (`897 → 849`). Idle rule (`0b520a`) clears `FD40.13` → `gear_ecu = 0` at `37.265` → `aj_inhibit = 1` at `37.335` → `engaged = 0` at `37.615`. `can_cut = 0` throughout.

**Summary of both shocks**: at the instant the clutch switch pressed, the ECU took **no** state/engagement/flare/fuel-cut action (`FD40.13 = 1`, `FD40.15 = 0`, `FD40.14 = 0`, `can_cut = 0`). The engine was already in negative torque (`CFF2 = −14.75` / `−11.75 Nm`, `E58A = −21.06` / `−10.19 Nm`), while `idle_cl` was in **opposite** states (`0` vs `1`). Both shocks share rapid unloading of negative driveline torque across the clutch edge; actual clutch plate travel and mechanical backlash/noise source are unmeasured.

### 3.3 All transitions into/out of idle, overrun, and fuel cut on lift-off

Let **`R`** (released gate in `0d997c`) = `FD3E.12 && FD3E.1 && !FD3E.2 && !FD6A.8 && !(FD74.0 && !FD36.8) && !(FD72.9 && !FD36.9)`.
`E740` = idle target `E16A` + `m_fuelcut_rpm_offset` (`0x7CE68`). `CC08` = `CC05` (A/C) or `CC06` (no A/C), or `78` (2496 rpm) when `FD6A.8`.

| Transition | Condition (clutch pressed vs released difference in *italics*) |
|---|---|
| Part load → Idle | `R && rpm < E740` (`0d9abc–0d9ad4`). Same for clutch pressed/released. |
| Part load → Overrun | `R && rpm >= E740` (`0d9ad8–0d9ae6`). Loads `0xF614` from `0x7D600(rpm, CBC5)`. *Stock: 0 in gear 0, 90 in gears 1–6; v2: 45 in all.* |
| Idle → Overrun | `R && rpm >= E740 + cal 0x70261 (255)` (`0d9ee2–0d9efe`). Loads `0xF614` as above. |
| Overrun → Idle | `R && rpm < E740` (`0d9b2e–0d9b36`, `0d9c9c`). Zeros `0xF614`. |
| Overrun/Idle → Part load | `!R` (`0d9cb0`, `0d9eba`). Zeros `0xF614` from overrun. |
| **Overrun → Fuel cut** | `FD80.0` (fault) bypasses all. Otherwise **ALL** of: (1) `FD6E.13` (drag reached) **∨** `FD7E.15` (*`!FD40.13`, disengaged*) **∨** `FD40.15` (*flare, needs clutch pressed or P0704*); (2) `FD80.1` (`0xF614` expired) **∨** `FD7E.11` (off) **∨** (`0x703E2==1 && FD40.15`); (3) `!FD3E.3`; (4) `!(FD7A.10 && !FD40.15 && !FD40.14)`; (5) `CC0A == 0`; (6) not (`rpm32 < 31 && grad < -16`); (7) `rpm32 >= CC07 + CC08` (`0d9b86–0d9c32`). |
| Fuel cut → Part load | `!R` (`0d9cf6`). **Immediate**, `CC02 = 3` (all-zero skip masks on v2). |
| Fuel cut → Idle | `R && rpm < E740` and (`FDC2.11` ∨ `rpm32 < CC08` ∨ (`FD28.6 && rpm32 < 78`) ∨ `FD7A.10`) (`0d9dc0–0d9de8`). |
| Fuel cut → Overrun | `R && rpm >= E740` and `!FD80.0` and (`FDC2.11` ∨ `rpm32 < CC08` ∨ (`FD28.6 && rpm32 < 78`) ∨ (`FD7A.10 && !FD40.15 && !FD40.14`) ∨ (`FD80.4 && !FD40.15`) ∨ `FD3E.3`) (`0d9d6c–0d9dbe`). |

### 3.4 RAM variables to read with `$23`

| Addr | Type | Name / why useful |
|---|---|---|
| `0xFD40` | u16 | `v_drv_flags`: `.7` clutch sw, `.8/.9` brake sw, `.13` engaged, `.14` decoupled, `.15` flare |
| `0xFDC4` | u16 | `v_start_gear_flags`: `.5` clutch OR soft, `.11` pedal > 40 % latch, `.0/.12/.13` cat-start flags |
| `0xFDBE` / `0xCC01` | u16 / u8 | one-hot engine state / state index |
| `0xFD4E` / `0xC93F` | u16 / u8 | `FD4E.2` idle CL active, `0xC93F` idle CL state machine |
| `0xFD6E` | u16 | `.13` drag reached, `.14` near min |
| `0xFD6A` | u16 | `.8` both TPS failed |
| `0xFD7E` / `0xFD80` | u16 | `FD7E.12` full load, `.15` disengaged-FC; `FD80.0/.1/.4/.5` FC fault/timer/prev-flare/latch |
| `0xFD3E` | u16 | `.12` released demand, `.1/.2/.3/.4` cruise gates |
| `0xCBC5` / `0xCBC4` | u8 | calculated gear / ratio byte (`0xE690` u16 for full precision) |
| `0xE694` / `0xD160` | u16 | fine speed (km/h × 128) / raw single-wheel speed |
| `0xD1B4` / `0xC7F2` / `0xC7F3` | s16 / u8 / u8 | filtered pedal rate / engage pass counter / clutch-press pass counter |
| `0xF614` / `0xF632` | u16 | FC delay soft timer / cat-start window timer |
| `0xE578` / `0xE550` / `0xE55C` / `0xE552` | s16 | drag-latch inputs (`tq_req_fast`, `tq_min_ign`, `tq_act_base`, `tq_min_air`) |
| `0xD10E` | u16 | modelled brake-booster pressure (only starts from `0xD702` MAP; see §2.5) |

## 4. Per-function table

| Addr | Name | Rate / callers | Summary |
|---|---|---|---|
| `0af0ae` | `drv_brake_plaus_reset` | crank init | resets brake plausibility timers and pair SM |
| `0af176` | `drv_brake_switch_plaus` | 10 ms | P0571/P0703 stuck-active & hard-decel checks (`0x70465`/`0x70466`) |
| `0af322` | `drv_brake_switch_pair` | from `0af176` | `0xC755` switch disagreement counter SM |
| `0af50c` | `drv_brake_booster_prep` | once at start (`0dcd76`) | start value of booster pressure `0xD10E` (`0x702C9`) |
| `0af5b2` | `drv_brake_booster_model` | 10 ms | models booster vacuum & road-load residual |
| `0b293e` | `can_rx_wheel_speed` | CAN rx | first valid of 4 wheel speeds (`0x75207`) → `0xD160` |
| `0b29d0` | `can_rx_wheel_pulses` | CAN rx | 14-bit wheel pulses → `0xD162/0xD164` |
| `0b2c5e` | `drv_clutch_soft_detect` | segment | software clutch detector `FD3A.11` (disabled: `0x7042F = 255`) |
| `0b35d2` | `cru_cancel_conditions` | 10 ms | cruise cancel/inhibit logic |
| `0b3e40` | `cru_fuelcut_gate` | from `0d997c` | `FD3E.1–4` cruise fuel-cut/full-load gates |
| `0b4c56` | `tq_idle_exit_check` | 10 ms | `FD3E.12` released-demand hysteresis |
| `0b4d7e` | `io_switch_inputs_debounce` | 10 ms task `0x1F` | 3-sample debounce for 6 switches; `FDC4.5 = FD40.7 \| FD3A.11` |
| `0b5054` | `drv_flare_init` | init | seeds `0xC7F8 = 0xC7F6 = 0xFF` |
| `0b505e` | `drv_engaged_detect` | from `0d410c` | `FD40.13` engaged & `FD40.14` overrun-decoupled |
| `0b5368` | `drv_flare_detect` | 10 ms task `0x81` | `FD40.15` lift-off flare detector (rechecked, confirmed) |
| `0bbec6` | `idle_cl_enable` | 10 ms | `FD4E.2` idle CL state machine `0xC93F` (`0x704A3 = 1`) |
| `0cde9c` | `sens_pedal_bos` | pedal path | Brake-Override ramp down/up |
| `0d108a` | `tq_drag_reached` | 10 ms | `FD6E.13` drag latch (mode `0x70244 = 3`) |
| `0d123e` | `tq_min_air_calc` | from `0d108a` | `0xE552` (+11 Nm), `0xE554` (+9 Nm) |
| `0d410c` | `drv_speed_gear_calc` | 10 ms task `0x2B` | speed, ratio `0xE690`, gear `0xCBC5` (1-pass lag), calls `0b505e` |
| `0d451c` | `drv_speed_sensor_check` | 1 s | P0500 (CAN) + odometer/MIL distance |
| `0d566e` | `eng_full_load_detect` | segment | `FD7A.1`, `FD7E.12`/`FDC2.10` full load, `FDC4.11` latch |
| `0d997c` | `eng_state_machine` | first seg/10 ms | `0xCC01`/`FDBE.0–5`, `0xF614`, `0xF632`/`0xF630` |
| `0dc7ea` | `catstart_window_timer_cb` | timer 7 (`0xF632`) | clears `FDC4.12/.13` |

## 5. Key calibration values (stock vs v2, GM variants)

All W6 scalar values are **identical between stock `SA58300A` and v2**; the only W6 table modified in v2 is `m_fc_delay` (`0x7D600`: stock `0` in gear 0 / `90` in gears 1–6 → v2 `45` in all cells).

| Addr | Name | Stock / v2 | GM variant diff |
|---|---|---|---|
| `0x7042F` | `c_clutch_soft_vmin` | `255` (disabled) | all same |
| `0x7047F` / `0x7048C` / `0x7048D` | clutch OR / forces gear 0 / alt logic | `1 / 0 / 0` | all same |
| `0x7044A` / `0x70437` | engaged min km/h / moving km/h | `2 / 2` | WA differs |
| `0x70246` / `0x709D2` | keep-engaged rpm32 / tq | `141` (4512) / `4480` (140 Nm) | WA differs |
| `0x70303` / `0x70304` | engage passes drive / overrun | `14` (15th) / `30` (31st) | `70303`: WA differs |
| `0x70936` / `0x709EF` | idle band / overrun grad s8 | `-100 / -19` | WA differs |
| `0x70538` | `c_gear_ratio_filt_k` | `39322` (0.400/pass) | WA differs |
| `0x703E2` / `0x704B1` | flare enable / switch decouple | `1 / 1` | all same |
| `0x7094E` / `0x70956` / `0x70958` | pedal rate arm / decouple | `-1638 / -983 / -983` | `7094E`: WA differs |
| `0x7098C` / `0x7098E` | decouple / flare tq gap | `480` (15 Nm) / `160` (5 Nm) | WA differs |
| `0x704A3` / `0x704A2` / `0x7053C` | idle CL SM / grad off / k | `1 / 0 / 6554` (0.1/pass) | all same |
| `0x70938` / `0x70686` / `0x70326` / `0x70712` | start ofs / max / time / ovr delay | `1000 / 1400 / 30 / 200` | `70938`: WA differs |
| `0x70244` / `0x70640` / `0x709C2` / `0x709C4` / `0x709C8` | drag mode / air / ofs / hyst / ofs_b | `3 / 1887 / 352 / 48 / 288` | WA differs (except `70640`) |
| `0x70261` / `0x70275` / `0x709ED` / `0x7028F` | ovr hyst / fastfall rpm32 / grad / limp | `255 / 31 / -16 / 78` | `70275/709ED`: VA,VD,VF,XA,WA |
| `0x702C9` / `0x70518` | booster model start value / fixed p | `1` (MAP) / `12060` | all same |
| `0x70465` / `0x70466` / `0x70467` | brake plaus stuck / decel / pair en | `1 / 1 / 1` | all same |
| `0x702BC` / `0x702FA` / `0x70289` / `0x7044C` | launch thr / fl delay / rpm32 / spd | `102 / 0 / 16 / 0` | all same |
| `0x70530` | `c_cru_config` | `0xE004` | all same |
| `0x7D600` | `m_fc_delay` | stock `0/90` → **v2 `45` flat** | — |
| `0x74DEF` / `0x715B8` | `m_gear_from_ratio` | `[0,5,4,3,2,1,0,0]` at `16.06..256` | — |

## 6. Implications for owner complaints and calibration

- **Marked clutch-press shocks (E11/V7, `18:09:12` & `18:15:35`)**: neither shock coincides with an ECU action on the clutch switch; both happen after torque has already fallen negative (`E58A`/`CFF2`), while `FD40.13` remains `1`.
- **Neutral vs in-gear consistency (18:48:30, AGENTS.md)**: even with `m_fc_delay` and `m_fc_exit_rpm32` flattened in v2, **hard-coded `FD40.13` branches** (overrun `FD7E.15`, idle CL `FD4E.2` in overrun, anti-jerk inhibit, torque floor/idle PD) and several **still-varied gear-indexed maps** (`0x7755A/0x7765A/0x7771A/0x77B0A`, `0x7CE68`, `0x782BA`, anti-jerk tables) continue to behave differently between `CBC5 = 0` and `CBC5 > 0`. Note also that flattening `m_fc_delay` to 45 removed stock's 0-tick delay in gear 0, and `0xF614` is latched only on entry to overrun.
- **Level-2 / checksum implications**: `0b4d7e`, `0b505e`, `0b5368`, `0d410c`, `0d997c`, `0d108a` are all Level-1 calibration logic; changing their scalars/maps requires updating the calibration CRC ranges (`python3 -m tools.simtec_mappack check --fix`). No Level-2 pedal mirror or immobiliser bytes are touched here.

## 7. Open questions

- Which physical wheel corner maps to each offset `{0, 2, 4, 6}` in `cal 0x75207` (would require spinning one wheel on a lift while reading `0xCEE4..0xCEEB` with `$23`).
- Exact scaling/purpose of the 11 `low`-confidence brake-booster/road-load model coefficients (`0x70165`, `0x7016D..0x70172`, `0x70206`, `0x70534`, `0x70564`, `0x90BD6`, `0xD114`). They are live in stock: `0x702C9 = 1` only sets the start value. Their only effect is the A/C load cut-out ([note 25](25_ac_compressor.md)).
- `FDC4.4` / `FD86.2` hardware meaning (`0x70297/0x70330/0x70338/0x704BB`).
- `0x704B6` (`FD34.5` cruise cancel source flag meaning).
- Exact clutch plate bite/separation timing during the two marked shocks (requires clutch travel sensor or audio/accelerometer alignment beyond the binary switch).
