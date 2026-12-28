# 35. Dormant and variant-gated features (`O758301C` / `SA58300A`)

Package W10 (2026-12-20). Read-only analysis of features that are dormant, variant-gated, or
easily mistaken for dead on this car (`2007 Opel Astra-H Z16XER`, manual gearbox,
no Easytronic, no automatic, ESP fitted per EPC VIN lookup, currently running custom v2).
No calibration or firmware recommendations are made; facts, gating conditions, and risks only.

---

## 1. What the package covers

- Configuration/variant word decoding (`DID 0x2E` = `0xC514`, network config `0xD154`, program
  variant check `0x90110/0x90111`, and calibration overrides `0x70408`/`0x704E2..0x704E4`).
- Easytronic creep and shift intervention (`0d2c24`, `0xFD72.5`, `0xFDC4.6/7`, Level-2 mirror
  `0xD396`/`0xE624` in `0a82d2`).
- TCU intervention (`0d318e`, `0xE634..0xE63A`).
- ESP/ASR (`0d293c`) and ESP/MSR (`0d37e8`) interventions and CAN2 object 1 (`0b276c`, `0xCEDC..0xCEE0`),
  including resolution of the `slow`/`fast` naming open question in [notes/11_tq.md](11_tq.md).
- Auto Drive flag `0xFD30.3` (`0b0b10` `can_rx_382`) and automatic/Easytronic branches across
  idle targets (`0c7eb8`), pedal maps (`0d0814`), load-change damping (`0d1538`), ignition path
  filter (`0d1ed4`), gear torque limits (`0d21bc`), anti-jerk (`0d2758`), loss model (`0d3634`),
  speed/gear calculation (`0d410c`), and fuel-cut exit (`0d997c`).
- Soft-clutch fuel-cut bypass `0xFD7E.11` (`0d997c`, map `0x9281E`).
- Oil Life System (`0xFD74.14`, `0cba82`, `0cc30e`, `0cc3be`, `0d5d02`) — **active on this car**.
- Cylinder-cut (`0d3a22`) and Vmax / rev-limiter variant caps (`0c885c`, `0b852e`).
- Override pedal map `0xFD34.8` / `0x92214` (`0b0c80`, `0d0814`) — **not dead in code**.
- Static unused coordinator limits `0xE500`/`0xE502` (`0d0c6c`, `0d13b6`).

---

## 2. How it works

### 2.1 Configuration and variant words (`0d3cdc`, `0d3eea`, `0d3f38`, `0aff44`, `0b2598`)

This car's coding word read from diagnostic `DID 0x2E` (stored in NVM `+0x9E/+0x9F`, loaded into
`0xE67E` by [0d3cdc](../decomp/0d3cdc.c)) is **`0xC514`** (`traces/2026-12-07_ecu/diag1.log`,
`hscan 7E8#102E6300E4BEC514`). Decoded bit by bit against `0d3d56..0d3ece`:

| `0xE67E` bits | Value (`0xC514`) | Target RAM / flag | Effect on this car |
|---|---|---|---|
| `0..1` (`0x0003`) | `0` | `0xCBBA` (`v_trans_mode`), `0xFDC4.7` | `0` = manual (`0xFDC4.7=0`). `1/3 -> 1` = Easytronic, `2` = automatic. |
| `2..3` (`0x000C`) | `1` | `0xCBBB` | `1`. Combined with `0xCBBA==0`, sets **`0xFD74.10 = 1`** (`0d3e80..0d3e92`). |
| `4` (`0x0010`) | `1` | `0xFD74.8` | Cruise control enabled (retrofitted on this car). |
| `5` (`0x0020`) | `0` | `0xFD74.9` | Set/cleared at `0d3d64`, no other reader in `O758301C`. |
| `6..7` (`0x00C0`) | `0` | — | Not decoded by `0d3cdc`. |
| `8..9` (`0x0300`) | `1` | `0xCBBC` | Written at `0d3e02..0d3e1c`, no other reader in `O758301C`. |
| `10..11` (`0x0C00`) | `1` | `0xCBB9`, `0xFD74.11/.12` | `1` = clutch A/C compressor (`FD74.11=1`, `FD74.12=0`). `3` = variable/PWM. |
| `12` (`0x1000`) | `0` | `0xFD76.0` | **Overridden to `1`** by `0x704E3=1` → `0x70408=1` (`0d3d9c..0d3daa`; decompiler misreads `PSW.Z`). |
| `13` (`0x2000`) | `0` | `0xFD74.15` | Written at `0d3d72`, no other reader in `O758301C`. |
| `14` (`0x4000`) | `1` | `0xFD74.14` | **OLS enabled** (`096668`, `0cbf10`, `0cbf22`). |
| `15` (`0x8000`) | `1` | `0xFD74.13` | **Oil-level sensor enabled** (`096668`, `0c3b70`, `0c3f88`, `0dba2c`). |

Other boot-time configuration calls from `0d3cdc`:
- **Network config (`0b2598` [0b2598](../decomp/0b2598.c)):** reads `0xD154` from NVM `+0xA2/+0xA3`
  (requires ≥ 2 bits set), setting `0xFD36.12` (valid), `.14`, `.15` (TCM present), `0xFD38.0` (ABS),
  `.1`, `.3`.
- **Cal overrides (`0aff44` [0aff44](../decomp/0aff44.c)):** the decompiler misreads `PSW.Z`; the
  disassembly shows:
  - `0xFD36.6 = 0xFD36.15 && (cal 0x704E2 != 0)` (`0x704E2 = 1` in all 7 SPS files).
  - `0xFD36.7 = (cal 0x704E4 != 0)` (`0x704E4 = 1` in all 7 SPS files) → **forces the CAN wheel-speed
    branch in `0cb38c`, `0d410c`, and `0d451c`**, making the hardwired VSS input branch dormant.
- **Program variant check (`0d3eea` [0d3eea](../decomp/0d3eea.c)):** checks program byte `0x90110 == ~0x90111`
  against `{0x16, 0x18, 0x20, 0x22}` and `(0x7007F<<4 | 0x70080&0xF)` (`0x31, 0x36` → `0x16` on Z16XER;
  `WA58300A` has `0x38` → `0x18`) unless `0x9004C == 0xA8`. In the file `O758301C.BIN`, `0x9004C`, `0x90110`
  and `0x90111` are `0xFF`, but on an ECU the dealer tool fills in the pair with `$3B FB` (a failed
  check would block the engine, see [note 40](40_watchdog_level2.md) §5). When it does fail:
  `0xFD74.7 = 0`, `0xCE0C |= 0x10`, and `0dcc36` (`0dcd4e`) sets `0xE750 |= 0x400`.
- **Fan config (`0d3f38` [0d3f38](../decomp/0d3f38.c)):** decodes `0x70830` (`0xA5AE`), `0x7082E` (`0x2010`),
  `0x70832` (`0x0042`), `0x70834` (`0x0021`) into `0xFD76` bits, `0xCBC1`, and `0xE680`.

### 2.2 Easytronic creep and shift intervention (`0d2c24`, `0a82d2`, `0d0a98`)

Called every **20 ms** (alternate passes of task `0x81`, [0ce720](../decomp/0ce720.c) at `0ce736`).
Gated strictly by **`0xFDC4.7`** (`0d2c46`): on manual (`0xCBBA == 0`), `0xFDC4.7 == 0`, so it jumps
to `0d30f8`, clears `0xE622 = 0` and **`0xFD72.5 = 0`**.

When active (`0xFDC4.7 == 1`, Easytronic):
1. **Input-shaft rpm `0xE628`** (`0d2c4e..0d2c80`): uses CAN `0xD134` (from `0b08fe`, `can_rx_150`,
   `(raw16 >> 2)` = 1 rpm/bit) when `0x704B3 == 1 && !0xFD2E.7 && speed >= 0x70452 (0)`. Fallback is
   `map2d_u16_x8y8(0x92548, gear 0xCBC3, speed 0xCBC6) - 0x8000` (column-major 9×2 map: gears `1..5` at
   255 km/h give `22586, 13010, 8637, 6400, 5865` rpm; ratios `1.74 / 1.51 / 1.35 / 1.09`).
2. **Temperature `0xCBB0`** (`0d2c84..0d2c9c`): CAN `0xC77D` when `0x704C7=1 && !0xFD2E.8`, else oil temp `0xCB19`.
3. **Open-loop creep torque target `0xE62C`** (`0d2ca0..0d2d62`): **no closed-loop rpm feedback**.
   - `0xE626 = m_7accc(v_idle_target)` (`[780,850,1000,1150] -> [1.0, 1.0, 0.825, 0.775]`)
   - `0xCBAA = clamp255(round(256 * max(0xE628, 0) / v_idle_target))` (Q8 clutch slip / speed ratio)
   - `u = clamp16((((v_idle_target^2 >> 10) * m_7ab50(temp)) >> 17) * 0xE626 >> 15) * 0x1FE0 >> 8)`
   - `0xE62C = ((u - v_idle_adapt_2_rpm [0xD396]) * m_7acbc(0xCBAA)) >> 15` (`1.00 .. 1.506` multiplier)
   - Evaluated in `SA58300A` (warm, `0xD396 = 0`): **573..862 (`17.9..26.9 Nm` at 1/32 Nm) at 780 rpm**,
     **733..1103 (`22.9..34.5 Nm`) at 1000 rpm**.
4. **Ramp state machine `0xCBA7` (`0d2f1a..0d30a8`)**, gated by `0xFDC4.6` (set in [0d410c](../decomp/0d410c.c)
   `0d4478..0d44b4`; always `0` on manual!):
   - State `0`: waits `m_777aa(temp)` (`150..15`, shifted by `bVar5=1` idle / `2` non-idle), then enters `1`.
   - State `1`: ramps `0xE622` up by `0xE62C / (m_77b9e(temp) >> bVar5)` (`47..5` divisor) to `0xE62C`, then `2`.
   - State `2`: holds `0xE622 = 0xE62C`.
   - State `3`: drops `0xE622` by `0xE62C / (m_77b96(temp) >> bVar5)` (all `0` in SA58300A → step = `0xE62C`, instant drop!).
5. **Creep idle-target flag `0xFD72.5`** (`0d30b0..0d30fc`): set after `m_777ba(temp) >> bVar5` (`75..0`)
   once `0xFDC4.6 == 1`. Selects the `[900, 900, 880, 825, 780, 780]` base idle table in `0c7eb8`.
6. **Shift-intervention pulse `0xE624`** (`0d2d66..0d2f16`): runs only when `0x704B3=1 && !0xFD2E.7 && 0xFD30.4
   && speed >= 0x70452`. On rising entry of TCU state `0xC780` into `0x0B` or `0x08`, outputs a trapezoidal
   torque pulse added to `0xE62C`:
   - State `0x0B`: delay `[100,55,35,10]`, ramp `[0,0,0,0]` (instant step), hold `[29,29,29,29]`, amp `[704,640,640,640]` (`20..22 Nm`).
   - State `0x08`: delay `[120,90,30,10]`, ramp `[35,35,35,35]`, hold `[49,49,49,49]`, amp `[497,444,384,384]` (`12..15.5 Nm`).
7. **Consumer (`0d0a98` `tq_antistall_floor`, `0d0b12..0d0b3c`):** `0xE622` adds directly into the part-load
   anti-stall floor: `0xE4E0 = (0xE622 - loss_f) * k_sel / 4096 + 0xE622 + idle_tq_i`.
8. **Level-2 monitor (`0a82d2` [0a82d2](../decomp/0a82d2.c), `0a8334..0a83ea`):** clamps `0xD396` to
   `[0x73A7E=0, 0x73A7C=960]` and `0xE624` by `0x73A7A=768`, and only when `0xCABC` (L2 mirror of `0xCBBA`)
   is `1` or `3`, independently checks `0xE622` using `0x90A3E` (6-pt mirror of `0x7AB50`), `0xE13A`, and `0x73A27=193`.

### 2.3 TCU intervention (`0d318e`)

Runs every 10 ms in task `0x83` ([0ce790](../decomp/0ce790.c)). Reads CAN `0x150` (`0b08fe`):
`0xD138/0xD136` (max torque) and `0xD13C/0xD13A` (min torque), gated by `0xFD2E.9..12`.
On this manual car, `0x150` is absent on HS-CAN and `0x700C1 = 0` (`0xFD72.11 = 0`), so state `0xCBB1`
stays `0`: `0xE634 = 0xE636 = 0x7FFF`, `0xE638 = 0xE63A = 0`.
- When active, `0xE634`/`0xE636` are floored by `m_tcu_tq_floor` (`0x9255C`, `[512,736,992,1216 rpm] -> [1600,1280,0,0]`).
- For automatic (`0xCBBA == 2`) only, `0xE644` from `0x92564` (flat `800` in SA, `6400..1920` in WA) is
  added to `0xE636` after `0x702FB = 20` ticks when `0xC77F` leaves nonzero (`0d31f8..0d3252`).
- Min requests (`0xE638`/`0xE63A`) are gated by a PI integrator (`0xE640:42`, offset `0x709CC=320`,
  limit `0x70918=3200`). Ramp-out step in state `3` is `0x7092C = 3200` per 10 ms.

### 2.4 ESP/ASR (`0d293c`), ESP/MSR (`0d37e8`), and CAN2 `0xCEDC` (`0b276c`) — `slow`/`fast` resolved

`09c1b8` ([09c1b8](../decomp/09c1b8.c)) reads **CAN2 object 1** into `0xCEDC..0xCEE3` and sets `0xFD92.5`;
task `0x98` ([0b2742](../decomp/0b2742.c)) calls [0b276c](../decomp/0b276c.c) (`can_rx_esp_torque_req`).
On ESP-equipped Astra-H vehicles (EPC `optionCodes[27]`), ASR/MSR are **live**
when ESP transmits an intervention request (only the forced-test overrides `0x700C0=0` and `0x700C2=0` are off).

- `0b276c` checks 2-bit alive counter (3 errors → `0xC7AF=1`) and checksum `-(byte1<<8|byte2) == cnt + data`
  (10 errors → `0xC7AF=2`). Decodes 12-bit torque as `raw*8 - 0x1900` (`0.25 Nm/bit, offset -200 Nm` if 1/32 Nm).
- **Which value is `fast` (spark) and which `slow` (air):**
  - In [0d13b6](../decomp/0d13b6.c) (`tq_coordinator`), `0xE618` (ASR `0xD158`), `0xE634` (TCU `0xD138`),
    `0xE65A` (MSR `0xD15C`), and `0xE638` (TCU `0xD13C`) all act on **`0xE578` = `v_tq_req_fast` (spark/fast path)**
    and default to current torque `0xE55E` when their individual enable bit is clear.
  - `0xE61A` (ASR `0xD15A`), `0xE636` (TCU `0xD136`), `0xE65C` (MSR `0xD15E`), and `0xE63A` (TCU `0xD13A`)
    all act on **`0xE576` = `v_tq_req_air` (air/slow path)** and default to `0x7FFF` (max) or `0` (min).
  - Consistent with `0b2864..0b2892`: byte 1 (`0xCEDD`) bit 4 = `1` enables **only** `0xD158` (`0xFD38.6`)
    or `0xD15C` (`0xFD38.8`) — the spark/fast intervention alone — whereas bit 4 = `0` enables both paths.

### 2.5 Auto Drive flag `0xFD30.3` and other transmission branches

- **`0xFD30.3`** is written only by [0b0b10](../decomp/0b0b10.c) (`can_rx_382`, byte `0xD126` bit 5).
  CAN ID `0x382` is absent on this car's HS-CAN, so `0xFD30.3` is always `0`. Read by `0a7ed8`,
  `0bb220`, `0bb568`, `0c7eb8` (auto Drive idle table), `0d3634` (`0xCBBA==1 && FD30.3` selects `0xD394`),
  and `0d410c` (`0d4492`, gates `0xFDC4.6` on Easytronic).
- **Idle targets ([0c7eb8](../decomp/0c7eb8.c), `0c8164..0c81be`):** Easytronic creep (`FD72.5`) and Auto
  Drive (`FD30.3`) select `[900,900,880,825,780,780]` rpm tables; manual uses `[1000,1000,1000,900,800,780]` rpm.
- **Pedal maps ([0d0814](../decomp/0d0814.c), `0d0918..0d0a6a`):** separate `0xCBBA` branches for
  Easytronic (`0x921E4/F0/238/244`) and automatic (`0x921FC/208/238?/244?`). Unused on manual.
- **Load-change damping ([0d1538](../decomp/0d1538.c)):** Easytronic (`0x922FC..0x92314`, `0x9238C..0x923A4`,
  `0x923E0`, `0x92404`) and automatic (`0x923EC`, etc.) maps unused. `0x704DD=1` bypasses damping on
  automatic during TCU intervention (`FD72.8`).
- **Ignition-path filter ([0d1ed4](../decomp/0d1ed4.c)):** `0x701AA=128` (manual 1.0), `0x701A8=0` (Easytronic),
  `0x701AB=0` (automatic); `0x704DF=0` (no LP bypass on auto).
- **Gear torque limit ([0d21bc](../decomp/0d21bc.c)):** `0x704DE=0` (enabled), but manual map `0x9249C` is
  **all `65535`** (no limit). Easytronic map `0x924A8` caps at `38208..38528` (`170..180 Nm` indicated).
- **Anti-jerk ([0d2758](../decomp/0d2758.c)):** `0x7045F=0` inhibits active anti-jerk on Easytronic;
  `0x70460=0` inhibits it when drivetrain is not engaged (`0xFD40.13`).
- **Fuel-cut exit ([0d997c](../decomp/0d997c.c), `0d9b56..0d9b86`):** selects separate RPM threshold tables
  by `0xCBBA` (`0xA7D2` manual vs `0xA7E2` / TCU gear `0xC781`).

### 2.6 Soft-clutch fuel-cut bypass `0xFD7E.11` (`0d997c`)

At `0d9a2c..0d9a5a`: clears `0xFD7E.11`, then sets it only if `!0xFDC4.7 && 0xFD3E.12 && 0xFD3A.11 &&
!0xFDA0.3 && speed > 0x7044D (10 km/h) && map1d(0x9281E, v_rpm) < 0xD6EC (v_air_charge_f)` (unsigned
carry check `jmpr cc_NC`). Map `0x9281E` (axis `0x70FEA = [704,1600,3200,4224] rpm`, data `0x71C98`) is
**all `0xFFFF` (`65535`)** in both stock and v2, so `0xFD7E.11` can never be set. If set, `0d9b9e`
jumps past the fuel-cut entry gate.

### 2.7 Oil Life System (`0cba82`, `0cc30e`, `0cc3be`, `0d5d02`) — ACTIVE on this car

Because `0xC514` bit 14 is `1` (`0xFD74.14 = 1`), OLS is **not dormant**; v2 modified its limits.
Inspection of [0cba82](../decomp/0cba82.c), [0cc30e](../decomp/0cc30e.c), [0cc3be](../decomp/0cc3be.c),
and [0d5d02](../decomp/0d5d02.c) proves the six limits (correcting `symbols/10_0c9.tsv`):

| Cal addr | Stock (`SA58300A`) | v2 | RAM counter / % byte | True meaning (verified in disasm) |
|---|---|---|---|---|
| `0x7074E` | `720` | `180` | `0xE426` / `0xCB2C` | Calendar days limit (`0xE420` from `0xD14C`) |
| `0x706CE` | `31000` | `11500` | `0xE42E` / `0xCB2F` | Thermal-weighted rev-block limit (`0xE42C` counts `(Δrev * m_ols_temp_penalty<<4)>>8`, decr per `0x706CC=2000`; `0xE6E4:E6E6` increments every 2nd segment in `0d5d02`) |
| `0x7056A` | `35000` | `7500` | `0xE698:9A` / `0xCB2D` | Distance limit 1 in **km** (stored `<<3` = 1/8 km) |
| `0x7056C` | `28000` | `6000` | `0xE69C:9E` / `0xCB2E` | Low-mileage distance limit 2 in **km**: once `days >= 0x70774` (450 stock / 140 v2), if remaining dist `<= 0x7056C<<3`, zeros `0xCB2E` (`0cbc26`) |
| `0x70558` | `4200` | `1050` | `0xE41C` / `0xCB2B` | Short/cold-trip counter (decr when `Δdist >= 0.25 km` and `0xCB32 <= 0x70365=131` [50.25 °C]) |
| `0x70556` | `730` | `180` | `0xE41A` / `0xCB2A` | Cold-start counter (decr once/trip when `0xCB32 <= 0x70364=100` [27 °C], `ECT <= 0x70363=164` [75 °C], `Δdist >= 0.25 km`). Zeroed by overheat (`0x704B4=1` in v2, `0` in stock!) |

Note: `m_ols_temp_penalty` (`0x92040`, data `0x75CFE`, oil temp `[-20..144 °C]`) is `[64,48,48,32,16,16,32,64]`,
i.e., `1x` between `50..120 °C`, `2x..4x` cold or hot. All 7 SPS files share identical OLS defaults.

### 2.8 Override pedal map `0xFD34.8` (`0b0c80`, `0d0814`) — NOT dead in code

`notes/11_tq.md` stated "`0xFD34.8` is never set in this program (dead branch)". That is **incorrect**:
[0b0c80](../decomp/0b0c80.c) (`can_rx_380`, `0b0e1c..0b0e6c`) sets `0xFD34.8` when:
- **Manual (`0xCBBA == 0`):** `0xFD34.7 == 1 && 0xFD34.6 == 0 && !0xFDA8.2`, where `0xFD34.7` is CAN `0x380`
  byte 6 (`0xD12A`) bit 1 (`0x02`) and `0xFD34.6` is byte 6 bit 2 (`0x04`).
- **Non-manual:** `!0xFD30.5 && !0xFD30.4 && (0xC77F==8 || 0xC780==8) && !0xFDA8.4 && !0xFDA8.2`.

Frame `0x380` **is present** on this car (`449` frames in `traces/2026-12-13_ecu/immo_keyon.log`), with
byte 6 always `0x00` while stationary key-on. When `0xFD34.8 == 1`, `0d0814` (`0d0a80`) bypasses all
standstill/moving/Sport blending and reads single 16×16 map `0x92214` (`0x7B900`). At `pedal = 19` (~7.5%),
`1200 rpm`: `0x7BB00` (man standstill) = `33254`, `0x7C200` (man moving) = `28177`, **`0x7B900` (override) = `17558`**.

### 2.9 Cylinder cut (`0d3a22`), Vmax (`0c885c`, `0b852e`), and `0xE500`/`0xE502`

- **Cylinder cut (`0d3a22` [0d3a22](../decomp/0d3a22.c)):** **active** on this car during hard rev-limit cut
  (`0xFD5E.6` → `0xE668=0` → `0x73A3B=8` events) and ESP/ASR (`0xFD72.1`, `0x70496=0`, unless `0xFD6C.10`),
  soft revlim (`0xFD5E.5`, `0x7049A=0`), and `0xFD6C.3` (`0x70497=0`). Map `0x92594` cuts `8,6,4,2,0` events
  across `0..32768` efficiency. TCU branch (`0xFD72.8`) is disabled (`0x70498=1`, `0x70499=1`, threshold `0x9259C` flat `32000`).
- **Vmax (`0c885c` [0c885c](../decomp/0c885c.c), `0b852e` [0b852e](../decomp/0b852e.c)):** `0x7043B = 0`, so
  `v_vmax_kmh` (`0xC8B6`) comes from NVM `0xC8B7` (min `0x70443=170`) or default `0x70441=240 km/h`.
  VSS-fault cap uses `0x7020D=24` (`24*240=5760 rpm` manual). Easytronic-only caps (`0xCAE8`, `0xCAEC`, `0xCAED`)
  are gated off by `0xFDC4.7=0` (and `0x70281`/`0x7025D`/`0x70435` are all `255` anyway). Per-gear redlines
  `0x91F82/8A/92` are all flat `203` (`6496 rpm`) in SA58300A (`WA58300A` auto `0x91F8A` drops gears 1..3 to `194` = `6208 rpm`).
- **`0xE500` / `0xE502` ([0d0c6c](../decomp/0d0c6c.c), [0d13b6](../decomp/0d13b6.c)):** initialized once to
  `0x7FFF` and never written anywhere else — genuinely unused static max-limit slots in the coordinator.

---

## 3. Per-function table

| Addr | Name | Rate / caller | Dormant on this car? | Key config gate |
|---|---|---|---|---|
| [0d3cdc](../decomp/0d3cdc.c) | `sys_trans_mode_from_config` | boot | active | reads `DID 0x2E` (`0xC514`) |
| [0d3eea](../decomp/0d3eea.c) | `sys_variant_check` | boot (`0d3cdc`) | passes once `$3B FB` was written (blank in the file) | `0x90110/111`, `0x7007F/80` |
| [0d3f38](../decomp/0d3f38.c) | `sys_config_cal_830` | boot (`0d3cdc`) | active | `0x70830/82E/832/834` |
| [0aff44](../decomp/0aff44.c) | `can_flag_fd36_67` | boot (`0d3cdc`) | active | `0x704E2`, `0x704E4` |
| [0b2598](../decomp/0b2598.c) | `can_netcfg_from_flash` | boot (`0d3cdc`) | active | NVM `+0xA2/+0xA3` |
| [0d2c24](../decomp/0d2c24.c) | `tq_easytronic_creep` | 20 ms (`0ce736`) | **yes** | `0xFDC4.7==0` |
| [0d318e](../decomp/0d318e.c) | `tq_tcu_intervention` | 10 ms (`0ce7b0`) | **yes** | no `0x150`, `0x700C1=0` |
| [0d293c](../decomp/0d293c.c) | `tq_esp_asr_intervention` | 10 ms (`0ce7a8`) | live (ESP fitted) | `FD38.6/7`, `0x700C0=0` |
| [0d37e8](../decomp/0d37e8.c) | `tq_esp_msr_intervention` | 10 ms (`0ce7ac`) | live (ESP fitted) | `FD38.8/9`, `0x700C2=0` |
| [0b276c](../decomp/0b276c.c) | `can_rx_esp_torque_req` | CAN2 evt 7 (`0b2742`) | live (ESP fitted) | CAN2 obj 1 (`0xCEDC`) |
| [09c1b8](../decomp/09c1b8.c) | `can2_rx_ind_1` | CAN2 RX ISR | live (ESP fitted) | CAN2 obj 1 |
| [0b0b10](../decomp/0b0b10.c) | `can_rx_382` | CAN RX `0x382` | **yes** | `0x382` absent |
| [0b08fe](../decomp/0b08fe.c) | `can_rx_150` | CAN RX `0x150` | **yes** | `0x150` absent |
| [0b0c80](../decomp/0b0c80.c) | `can_rx_380` | CAN RX `0x380` | live; `FD34.8=0` | `0x380` b6 bit1=1, bit2=0 |
| [0d3a22](../decomp/0d3a22.c) | `tq_cyl_cut_request` | task `0x86` | partial (TCU off) | `FD5E.6`, `FD72.1`, `0x70498=1` |
| [0c885c](../decomp/0c885c.c) | `tq_revlim_arbiter` | 100 ms (`0x76`) | partial (EZT/auto off) | `0xFDC4.7`, `0xCBBA` |
| [0b852e](../decomp/0b852e.c) | `drv_vmax_select` | init/diag | active | `0xFD48.8`, `0x70441/443` |
| [0d21bc](../decomp/0d21bc.c) | `tq_gear_limit` | 100 ms (`0ce822`) | no-op (all `0xFFFF`) | `0x704DE=0`, `0xCBBA` |
| [0d0c6c](../decomp/0d0c6c.c) | `tq_coord_init` | boot | active (`E500/02` unused) | — |
| [0d5d02](../decomp/0d5d02.c) | `fuel_seg_task_16` | segment Q1 | active (`0xE6E4:E6`) | `0xFD8A.11` |

---

## 4. Key calibration items (stock vs v2 vs SPS / Z18XER)

- **Config/enable bytes (all 7 SPS files match unless noted):** `0x7007F=0x31`, `0x70080=0x36` (`WA=0x38`),
  `0x700C0/C1/C2=0`, `0x70408=1`, `0x704E2=1`, `0x704E3=1`, `0x704E4=1`, `0x704B3=1`, `0x704C7=1`, `0x70452=0`,
  `0x70450=1`, `0x7044D=10`, `0x7043B=0`, `0x704DD=1`, `0x704DE=0`, `0x704DF=0`, `0x7045F=0`, `0x70460=0`.
- **Easytronic creep (`0d2c24`):** `0x748BC/0x7ACCC` (`[780..1150] -> [1.0..0.775]`, WA tail `0.4`),
  `0x74377/0x7AB50` (`[4700..3966]`, WA differs), `0x7436E/0x7ACBC` (`[1.0..1.506]`, WA decreases `0.7..0.02`),
  `0x777AA` on-delay (`[150..15]`, WA all `10`), `0x77B9E` ramp-up (`[47..5]`), `0x77B96` ramp-down (all `0`,
  WA all `18`), `0x777BA` `FD72.5` delay (`[75..0]`), shift pulses `0x777B2/C2/77B92/7DC72` (`0x0B`) and
  `0x777B6/C6/77BA6/7DC7A` (`0x08`). Unchanged in v2.
- **TCU (`0d318e`):** `0x700B4/B6/B8/BA=0`, `0x702E9=0`, `0x702FB=20`, `0x70918=3200`, `0x7092C=3200`,
  `0x709CC=320`, `0x9255C` (`[1600,1280,0,0]`), `0x92564` (flat `800`, WA `6400..1920`). Unchanged in v2.
- **ESP/MSR (`0d293c`, `0d37e8`):** `0x700B0/B2/BC/BE=0`, `0x702E8=10`, `0x7092E=320`, `0x7091A=8000`,
  `0x709D0=320`. Unchanged in v2.
- **Soft-clutch FC bypass (`0d997c`):** `0x9281E` (`0x71C98`) all `65535` (unchanged in v2, all SPS).
- **OLS (`0cba82`/`0cc30e`/`0cc3be`):** v2 lowered `0x7074E` (`720->180`), `0x706CE` (`31000->11500`),
  `0x7056A` (`35000->7500`), `0x7056C` (`28000->6000`), `0x70558` (`4200->1050`), `0x70556` (`730->180`),
  `0x70774` (`450->140`), `0x70568` (`350->75`), and enabled `0x704B4` (`0->1`, `0x702A8` `253->223`).
- **Cylinder cut / Vmax:** `0x73A3B=8`, `0x92594=[8,6,4,2,0]`, `0x9259C=flat 32000`, `0x70441=240`, `0x70443=170`,
  `0x7020C/D=24`, `0x70439=10`, `0x7069E=1500`, `0x706A0=26214`, `0x708A6=58982`, `0x708AC=32768`.

---

## 5. Implications for owner's complaints and calibration changes (facts and risks only)

- **Easytronic creep vs E21 (crawling on the clutch without gas) / E6 (idle sag under load):**
  `tq_easytronic_creep` is **open-loop feedforward** (`idle_target^2`, ~`18..34 Nm` net), **not** an rpm
  regulator, and relies on the Easytronic TCU driving `0xFDC4.6` (clutch bite/engaged timing) and `0xD134`
  (input-shaft rpm). On a manual car, `0xFDC4.6` is hard-cleared (`0d447c`) and `0x382`/`0x150` are absent;
  the ECU has no clutch-bite position sensor (only a binary pedal switch). Switching `DID 0x2E` to Easytronic
  would also switch pedal maps, damping maps, `0x924A8` torque cap, `0xFD72.5` idle target, inhibit active
  anti-jerk (`0x7045F=0`), activate Level-2 creep checks (`0a82d2`, `0xCABC==1/3`), and expect absent TCU
  CAN messages (`0x150`/`0x382`).
- **ESP/ASR/MSR vs ~1.4 Hz rocking / tip-in / lift-off:** ESP/MSR are live when ESP actually sends requests
  over CAN2; they do not activate during normal straight-line driving unless wheel slip triggers them.
- **Soft-clutch FC bypass (`0xFD7E.11`) vs E16 (fuel-cut re-entry jolt) / E11 (lift-off):** disabled purely
  by `0x9281E` being all `0xFFFF` (and requires `speed > 10 km/h`, `0xFD3E.12`, `0xFD3A.11`, `!0xFDA0.3`).
  Because `0x9281E` is in the calibration sector, any edit affects checksums only (no Level-2 check found
  on `0xFD7E.11`), though holding fuel on at low air charge changes deceleration engine braking and emissions.
- **Override pedal map (`0xFD34.8`, `0x92214`):** cannot trigger from stock hardware unless CAN `0x380`
  byte 6 bit 1 is set (observed `0x00` stationary key-on).
- **OLS (`0xFD74.14=1`):** already active and updated in v2; lowering the 6 limits was meant to bring
  `InSP` forward, but the cluster was read on 2026-12-24 and is in **fixed** mode (30,000 km / 52 weeks), where it uses only its own limits
  ([IPC_CONFIG.md §2](../../../../docs/IPC_CONFIG.md)). Note `0x7056C` (`6000 km` in v2) is only checked once `days >= 0x70774` (`140 d`).

---

## 6. Which external torque limits act on which path

- `0xE618`/`0xE634`/`0xE638`/`0xE65A` (and `0x700B0`/`0x700BC`, `0xD15C`) act on `0xE578` (`v_tq_req_fast`, **spark path**).
- `0xE61A`/`0xE636`/`0xE63A`/`0xE65C` (and `0x700B2`/`0x700BE`, `0xD15E`) act on `0xE576` (`v_tq_req_air`, **air path**).

Decompiler trap: `0aff44` (`0x704E2`/`0x704E4`), `0d3cdc` (`0x704E3`/`0x70408`) and `0d318e`/`0d37e8`/`0d293c`
(`0x700C1`/`0x700C2`/`0x700C0`) read calibration bytes where the C output shows `PSW.Z`.

## 7. Open questions

1. **Exact HS-CAN ID of CAN2 object 1 (`0xCEDC..0xCEE0`, `0b276c`):** needs reading the CAN2 hardware
   message-object initialization table (`can2_drv_api` init caller) and checking whether any driving trace
   captures ESP intervention frames.
2. **Meaning of `0x380` byte 6 bits 1–2 (`0xFD34.7/.6`):** only stationary `immo_keyon.log` contains `0x380`
   (byte 6 = `0x00`); a driving HS-CAN log containing `0x380` (e.g. with A/C, brake, ESP, or Cruise active)
   would confirm whether the car ever toggles byte 6.
3. **Exact physical scaling of `0x700B0..0x700BE`, `0x70918/91A`, `0x709CC/9D0`, and `0x7DC72/7DC7A`:**
   consistent with `1/32 Nm` (matches `0b276c`'s `raw*8 - 0x1900`), not yet confirmed by a CAN/DPID log.
4. **What sets `0xFD6C.3/.4/.5/.6/.8/.10` in `tq_cyl_cut_request` (`0d3a22`):** out of scope for W10;
   tracing their writers would complete the cylinder-cut enable matrix.
