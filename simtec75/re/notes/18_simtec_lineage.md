# 18 — Simtec firmware lineage across models and time (2000–2011)

2026-12-17, static analysis only. Covers **every comparable Siemens Simtec C166 engine ECU image** across all 7 archived GlobalTIS / TIS2000 SPS snapshots (`sps/2010`, `2011`, `ga-2010`, `ga-2011`, `da-2011`, `na-2008`, `na-2009`): **28 unique C166 program binaries and 162 calibrations** spanning **Simtec 71 → 71.1 → 71.5 → 71.6 → 81 / 81.1 → 75.1 → 75.5 → 76.1 / 76.2** (2000–2011). Reproducible with `python3 ecu/simtec75/re/scripts/simtec_compare.py <inventory|diff-75|cals-75|thermal-window|lineage>`.

## 1. Where `A16XER` / `Z16XER` / `A18XER` / `Z18XER` live in SPS

- **Astra-H / Zafira-B (`Z16XER`, `Z18XER`, and Euro 5 MY2011–2012 `A16XER` / `A18XER`):** all run on **Simtec 75.1** (2005–2007 `Z18XER` only, `O656101C`) or **Simtec 75.5** (`O758101C` 2006 → `O758301C` 2008). The MY2011–2012 Euro 5 releases (`55571558` `MU` / `XA58301A.dr`, `55571557` `MT` / `WA58300A.dr`) still carry `Z16XER`/`Z18XER` in their header strings (`S11002`/`S11001`) on the exact same `O758301C` program.
- **Vectra-C / Signum (`Z18XER`):** **Simtec 75.1** (`O676101C`), 3 calibrations.
- **Global A — Chevrolet Cruze / Orlando / Daewoo Lacetti (`1.6L LDE/F16D4` and `1.8L 2H0/F18D4`):** the same Family 1 dual-VVT engines moved to **Simtec 76.1** (7 program versions `O95B2` → `O95G4`, 70 calibrations in `ga-2010`/`ga-2011`), a direct 1 MB C166 descendant of Simtec 75.
- **Global A — Astra-J / Insignia / Meriva-B / Zafira-C (`A16XER` / `A18XER`):** switched away from Siemens to **ACDelco E83** (PowerPC MPC5565, part numbers `12642927`/`12643636`, `55577821.bin` etc. in `ga-2011`). Not comparable to Simtec.
- **North America (`na-2008` / `na-2009`):** zero Simtec binaries present.
- **Older pre-C166 / 56.5 / 70 (`Astra-F`, `Vectra-B`, `Astra-G` `X18XE1`/`X20XEV`):** `565SD*` and `710S*`/`720S*` are earlier generations without the `Oxx...01C` / `0xA001` CRC-16 container and are excluded from the C166 lineage below.

---

## 2. Complete C166 Simtec family tree & memory map (2000–2011)

All **28 programs** share the same Infineon C166/C167 Tasking C architecture, the same reflected **CRC-16 (`0xA001`)** range-list record at program offset `0x00` and calibration `...EE0`/`...FE0` (`"OK"` trailer), the same cooperative scheduler task table, and the same `CAOxxxxx.DAT` calibration container.

```
Simtec 71 (O1026 -> O1084 -> O10D1 -> O10D2)      [2000-2004, K-line, 24 KB cal @ 0x8A000, Z18XE/Z22XE]
   |
   +-- Simtec 71.1 (O4051)                        [2003-2005, K-line, Astra-G/Corsa-C/Meriva/Tigra-B]
   |
   +-- Simtec 71.5 (O15F2)                        [2002-2004, HS-CAN added, 32 KB cal @ 0xF0000, Vectra-C Z18XE]
         |
         +-- Simtec 71.6 (O4543 -> O4550 Vectra-C; O4660 Astra-H)  [2004-2006, Z18XE/Z18XEL]
               |
               +-- Simtec 81 / 81.1 (O20P2 -> O3072 -> O30C1 Vectra-C; O3290 -> O32A1 Zafira-B/Astra-H)
               |                                  [2003-2008, 64 KB cal @ 0xF0000, Z22YH direct injection]
               |
               +-- Simtec 75.1 (O6561 Astra-H/Zafira-B; O6761 Vectra-C)
                     |                            [2006-2007, 64 KB cal @ 0xF0000, Z18XER MAF + dual-VVT]
                     |
                     +-- Simtec 75.5 (O7581 2006 -> O7583 2008, Astra-H/Zafira-B)
                           |                      [2006-2011, 64 KB cal moved to 0x70000, MAP+MAF, Z16/A16/Z18/A18XER]
                           |
                           +-- Simtec 76.1 (O95B2 -> C0 -> C1 -> E0 -> E3 -> E6 -> G4, Cruze/Orlando/Lacetti)
                           |                      [2009-2011, 1 MB flash, 124 KB cal @ 0xE0000, Global A HS-CAN, F16D4/F18D4]
                           +-- Simtec 76.2 (O96C1 -> E1 -> E2, Epica 2.0/2.5 I6)
```

| Family | Programs | Cals | Years | Engines | Prog base & code | Cal base & size | DPP0 | DPP2 | Cal CRC | Tasks | Bus |
|---|---|---:|---|---|---|---|---|---|---|---|---|
| **Simtec 71** | `O1026/84/D1/D2` | 25 | 2000–04 | Z18XE, Z22XE | `0x050010`/`0x090010` (191–213 KB) | `0x4A000`/`0x8A000` (`0x5F00`) | `0x22` | `0x24` | `0x5EE0` | 170–184 | K-line |
| **Simtec 71.1** | `O4051` | 18 | 2003–05 | Z18XE | `0x090010` (221 KB) | `0x8A000` (`0x5F00`) | `0x22` | `0x24` | `0x5EE0` | 179 | K-line |
| **Simtec 71.5** | `O15F2` | 5 | 2002–04 | Z18XE | `0x090010` (250 KB) | `0xF0000` (`0x7F00`) | `0x3C` | `0x24` | `0x7EE0` | 198 | HS-CAN (VC) |
| **Simtec 71.6** | `O4543/50`, `O4660` | 11 | 2004–06 | Z18XE/L | `0x090010` (259–262 KB) | `0xF0000` (`0x7F00`) | `0x3C` | `0x24` | `0x7EE0` | 198–201 | HS-CAN (VC/AH) |
| **Simtec 81 / 81.1** | `O20P2`, `O3072/C1`, `O3290/A1` | 10 | 2003–08 | Z22YH (GDI) | `0x090010` (329–348 KB) | `0xF0000` (`0xEFF0`) | `0x3C` | `0x24` | `0x3FE0` | 209–221 | HS-CAN (VC/AH) |
| **Simtec 75.1** | `O6561`, `O6761` | 6 | 2006–07 | Z18XER | `0x090010` (351 KB) | `0xF0000` (`0xEFF0`) | `0x3C` | `0x24` | `0x7EE0` | 225–226 | HS-CAN (AH/VC) |
| **Simtec 75.5** | `O7581`, `O7583` | 10 | 2006–11 | Z16/A16/Z18/A18XER | `0x090010` (351 KB) | `0x70000` (`0xEFF0`) | `0x1C` | `0x24` | `0x3EE0` | 227 | HS-CAN (AH) |
| **Simtec 76.1** | `O95B2/C0/C1/E0/E3/E6/G4` | 70 | 2009–11 | F16D4, F18D4 | `0x110010` (575 KB) | `0xE0000` (`0x1EFE0`) | `0x38` | `0x44` | `0x3EE0` | 235–239 | Global A HS-CAN |
| **Simtec 76.2** | `O96C1/E1/E2` | 8 | 2009–11 | X20D1, X25D1 (I6) | `0x110010` (573–574 KB) | `0xE0000` (`0x1EFE0`) | `0x38` | `0x44` | `0x3EE0` | 230 | Global A HS-CAN |

*(Plus 2 Captiva/Antara `CAO1123`/`CAO1132` blobs in `da-2011` and 3 non-Simtec Daewoo Sirius/D42 `KR77*` families.)*

---

## 3. Exact diff: `O758101C` (2006) → `O758301C` (2008) — our car's 2024 reflash

This car ran `O758101C` (07.08.2006, SW 512) until the dealer reflashed it on 2024-02-23 to `O758301C` (20.05.2008, SW 768).

Monotonic alignment of all **1,573** application functions (`simtec_compare.py diff-75`) plus disassembly/decompilation against `proj_z18` (`O758101C`) shows **1,568 functions are 100% logic-identical** (only shifted in RAM/calibration addresses, plus segment-overflow repacking of `imm_cipher_*` from `0xDFD3A` into `0xE0A30` and of 5 small helpers out of the `0xBFF70`/`0xCFF40` end-of-segment gaps).

**Only five functions actually changed in the entire 384 KB program:**

| Function (`O7583` addr) | Size Δ | Exact code change (`O7581` → `O7583`) |
|---|---|---|
| `fuel_start_prime_calc` (`0x0D5DAC`) | 364 → 380 B (+16) | Barometric altitude correction (`0x734D9`) upgraded from a **1D map** (baro only) to a **2D map** (`baro × coolant`, axis B `0x7458E`). |
| `fuel_inj_quantity_calc` (`0x0D5F32`) | 1022 → 1082 B (+60) | Same 1D → 2D `baro × coolant` altitude correction during cranking. Also, when `0xFD6C.15` is set or boot byte `0x003D00 == 0xFF` (freshly flashed / virgin ECU), replaced the flat `v_start_decay = 0xFF` (no cranking decay) with a **dedicated 2D cranking-decay map** `0x73575(segment_count, coolant)`. |
| `idle_tq_adapt` (`0x0BB220`) | 606 → 742 B (+136) | (1) Easytronic adaptation gate changed from `0xFDC4.7` to `(v_trans_mode == 1 \|\| 3) && 0xFD30.3`. (2) Added a **first-start reset block**: when boot byte `0x003D00 == 0xFF` and cranking ends (`v_eng_flags.1` `1 → 0`), initializes all 7 idle-torque adaptation cells (`0xD384..0xD390` + 32-bit accumulators) to `c_idle_adapt_init` (`0x709AC` = −320). |
| `knk_ctrl_task` (`0x0C1DE4`) | 2864 → 2902 B (+38) | Replaced the scalar minimum learned knock-adaptation clamp (`0x701C1`) with a **1D RPM-indexed step table** (`0x74DF7(v_rpm32)`), giving RPM-dependent maximum learned knock retard. |
| `sys_pwr_hook_kl15_on` (`0x0DFD7C`) | 134 → 138 B (+4) | Added one call: `air_ve_clear()` (`0x0C59F2`, zeros `v_air_ve_slope` and `v_air_ve_offset`) on KL15 ignition-on edge. |

Every DID (36 entries), CAN1/CAN2 ID, task-table slot (227 entries), pedal map handler, load-change damping routine, idle controller, immobiliser cipher, and Level-2/Level-3 monitor is unchanged.

---

## 4. Simtec 75.1 (`O6561` / `O6761`) vs Simtec 75.5 (`O7581` / `O7583`)

The two older Simtec 75.1 programs (`O656101C` 18.07.2006 for Astra-H / Zafira-B `Z18XER`; `O676101C` 18.06.2007 for Vectra-C / Signum `Z18XER`, hardware `SIEM 010000001012`) were not included in `notes/14_cal_variants.md`. Comparing them directly against `O7581`/`O7583` (hardware `SIEM 010000051114`) reveals they are **the same ~90%+ codebase** with clean, specific hardware and model splits:

### 4.1 Simtec 75.1 → Simtec 75.5 (why 75.5 exists)

- **Flash / calibration relocation:** 75.1 kept calibration at `0x0F0000` (`DPP0 = 0x3C`, CRC at `0x7EE0`), inherited from Simtec 71.5/71.6/81. 75.5 moved calibration to `0x070000` (`DPP0 = 0x1C`, CRC at `0x3EE0`).
- **MAP speed-density air model added for `Z16XER`:** Simtec 75.1 only ran `Z18XER` (MAF sensor). Simtec 75.5 added **exactly 1 task** to the 226-task table — slot 73 **`sens_map_stab_seg_task`** (all tasks 0..72 match 1-to-1 and 74..226 match 75.1's 73..225 1-to-1) — plus `air_upstream_pres_calc` (`0x0C4CC8`), `sens_map_engoff_100ms` (`0x0C680A`), and +39 calibration far pointers (`655 → 694`), enabling one ECU to run both MAP-only `Z16XER` and MAF `Z18XER`.
- **Other 75.5 additions:** `fuel_start_adapt_lowbatt` (`0x0AB298`) and `misf_warmup_blend` (`0x0B5DBC`) added to the 20/40 ms torque task chains; DID `0xC1` shortened from `12` bytes → `4` bytes (all 36 DID numbers identical); CCP CRO/DTO moved from `0x307`/`0x308` → `0x305`/`0x306`.

### 4.2 Astra-H / Zafira-B (`O6561`) vs Vectra-C / Signum (`O6761`) on Simtec 75.1

| Area | Astra-H / Zafira-B (`O6561`) | Vectra-C / Signum (`O6761`) |
|---|---|---|
| Task table | 226 tasks | 225 tasks — **removes slot 131 (`obd_mil_diag`)** (Vectra-C MIL is CAN-driven, no direct pin output diag) |
| CAN1 (21 vs 23 IDs) | `0x382` (TCM) | Replaces `0x382` with **`0x320`**, adds **`0x151`** and **`0x348`** |
| CAN2 RX (ESP/TCS) | `0x140, 0x280, 0x383, 0x290` | Replaces `0x383` with **`0x2F0`** |
| Calibration (`RM` vs `RZ`) | Identical in all 13 pedal maps (`0xB6DC..0xD200`), load-change damping (`0x71FA..0x725A`), and `0xA000..0xEFEF` (only 292 B differ in 20 KB); `0x0000..0x3FFF` shifted by +2 B for one extra Vectra-C scalar |

### 4.3 The 6 Simtec 75.1 calibrations (`RM/RD/RH` Astra-H, `RZ/RE/RG` Vectra-C)

- **OBD pattern B is universal across all Simtec 75:** `RM56101A` (`12992406` `XU`) → `RD56101A` (`55562779`, blank BC) differs in **77 bytes** (`0x62 0x62 → 0x9D 0x9D`, `60 → 3000`, and the exact same 25 DTC MIL/drive-cycle flags as `SA→SD`, `VA→VD`, `TM→TD`). `RZ56101A` (`55355631` `XX`) → `RE56101A` (`55562780`, blank BC) is the exact same pattern (**75 bytes**).
- **`RG56100A` (`55562781`, Vectra-C, blank BC):** combines OBD pattern B with **cold-start catalyst heating completely disabled** (`0x484A` = all `0`), matching `VF58301A` (`55567234`, Z16XER) — confirming both are non-EU / non-Euro-4 export calibrations.
- **`RM56101A` (`S06001`) → `RH56100A` (`55565969` `GW`, `S07008`, 333 B):** minor MY2007 fuel/air/cam calibration update; pedal, damping, and cold-start windows unchanged.
- **Z18XER pedal evolution (75.1 → 75.5):** 12 of 13 pedal maps in `RM`/`RZ` are byte-identical to `WA58300A` (75.5 Z18XER). Only manual normal moving (`0xC000` vs `0xB300`) changed: 2006 75.1 gave only `5–6%` demand at `512–608 rpm` (pedal raw 8) and topped out at `87%` at 44% pedal, whereas 2007–2010 75.5 (`TM`/`WA`) doubled `512–608 rpm` demand to `13–15%` and reached `100%` by 44% pedal.
- **Odometer catalyst-heating code already existed in 75.1 (`O6561` `0x0D4BF4`):** descriptor `0x9242C` (`0x9C85`) is already wired into catalyst-heating spark retard, set flat `[255, 255, 255, 255, 255]` on all `Z18XER` calibrations (both 75.1 and 75.5); GM only populated a non-flat mileage ramp (`0 → 255`) when calibrating `Z16XER` (`SA`/`VA`/`XA`).

---

## 5. Simtec 76.1 (`O95B2` → `O95G4`) & 76.2 (`O96C1` → `O96E2`) vs Simtec 75.5

Chevrolet Cruze / Orlando / Daewoo Lacetti (`1.6L F16D4/LDE` and `1.8L F18D4/2H0`, 2009–2011) run **Simtec 76.1**, a direct 1 MB C166 evolution of Simtec 75.5: **39.3% of `O7583`'s functions appear verbatim** (exact opcode-sequence match) inside `O95B2`–`O95G4`, and **110 of 193** non-trivial tasks align directly to Simtec 75.5 tasks.

- **Doubled flash & maps:** program `0x110010` (`0xCFFF0`, ~575 KB active code, `DPP2 = 0x44`), calibration `0x0E0000` (`0x1EFE0` = 124 KB, `DPP0 = 0x38`, CRC still at `0x3EE0`), `1,301 → 1,324` calibration far pointers (~2× Simtec 75.5), `235 → 239` tasks, and **6-speed gearbox** support (gear axis `[0,0,1,2,3,4,5,6]` at `0x9097`).
- **Global A HS-CAN & diagnostics:** CAN1 switched to Global A IDs (`0x0C9`, `0x191`, `0x199`, `0x19D`, `0x1A1`, `0x1C3`, `0x1F5`, `0x2C3`, `0x3C1`, `0x3C9`, `0x3D1`, `0x3E9`, `0x3F9`, `0x4C1`, `0x4C9`, `0x4D1`, `0x4F1`, `0x772`) while keeping `0x7E0`/`0x7E8`/`0x5E8`/`0x101`/`0x102`/`0x490`/`0x7DF`. DID table grew from `36 → 42` entries (adding Global A DIDs `28, 30–32, 9B–9D, B2–B6, C0, D0–D2, DC, DF`).
- **Pedal maps (18 maps = 3 modes × 3 transmissions × standstill/moving):** on 2010 Cruze 1.6L manual (`O95E3` / `25184429.bin` `J6EE30M1.DR`), GM replaced the crunched low-end pedal axis with uniform 6.3% steps (`[0, 1, 16, 32, 48, 64, 80, 96, ...]`), added a **14% low-rpm moving floor at 800 rpm** (`0x12572`, mirroring the 2010 Z16XER `VA`/`XA` fix), and **eliminated the binary idle-up governor collapse** in the standstill map (`0x11F72`: at 2000 rpm it still tracks smoothly `[0, 12, 19, 35, 51, 68, 87, 99, 100]` instead of dropping to `0–9%` like `SA58300A` `0xAD00`).
- **Program evolution over 2009–2011 (`simtec_compare.py lineage`):**
  - `O95B2` (Feb 2009, 235 tasks) → `O95C0` (Mar 2009, 82.9% identical) → `O95C1` (Nov 2009, **98.6%** identical).
  - `O95B2` → `O95E0` (Apr 2010, 238 tasks, +3 tasks) → `O95E3` (Jul 2010, **99.7%** identical — only 4–5 functions changed).
  - `O95E3` → `O95E6` (Feb 2011, 239 tasks, +1 task) → `O95G4` (Mar 2011, 239 tasks).
  - **Simtec 76.2** (Epica 2.0/2.5L I6: `O96C1` → `O96E1` **99.2%** → `O96E2` **91.3%**) shares **76.3%** of its functions verbatim with `O95G4` (same base firmware compiled for 6 cylinders, 230 tasks).

---

## 6. Nine-year evolution of the cold-start catalyst heating thermal window (2002–2011)

Tracing the exact same step-table mechanism found in `notes/17_emissions_audit.md` across all Simtec generations (`simtec_compare.py thermal-window`) shows **the active start-temperature window progressively narrowed over nine years until it sat tightly on the 20–30 °C NEDC test soak**:

| Year & Family | Program / Cal | Engine / Model | Active start-coolant window | Duration | Notes |
|---|---|---|---|---|---|
| 2002 Simtec 71.5 | `O15F2` / `R2CF200A` | `Z18XE` Vectra-C | **`-9.75` to `< 30.0 °C`** | 60 s (`-9.75..0`), 38 s (`0..30`) | Runs in winter |
| 2004 Simtec 71.6 | `O4550` / `O4660` | `Z18XE` Vectra-C & Astra-H | **`-9.75` to `< 30.0 °C`** | 60 s (`-9.75..0`), 38 s (`0..30`) | Same 8-pt axis as 75 |
| 2006–07 Simtec 75.1 | `O6561` / `O6761` (EU) | `Z18XER` Astra-H & Vectra-C | **`17.25` to `< 39.75 °C`** | 130 s | `-9.75` & `0 °C` bins zeroed |
| 2007 Simtec 75.1 | `O6761` / `RG56100A` | `Z18XER` Vectra-C (export) | **Disabled** | 0 s | Blank BC + OBD pattern B |
| 2006–11 Simtec 75.5 | `O7581` / `O7583` (`TM/WA`) | `Z18XER`/`A18XER` Astra-H | **`17.25` to `< 39.75 °C`** | 130 s | Odometer factor flat 255 |
| 2008–11 Simtec 75.5 | `O7583` (`SA/VA/XA`) | `Z16XER`/`A16XER` Astra-H | **`17.25` to `< 39.75 °C`** | 100 s | Retard scaled by odometer (`0→255`) |
| 2010 Simtec 75.5 | `O7583` / `VF58301A` | `Z16XER` Astra-H (export) | **Disabled** | 0 s | Blank BC + OBD pattern B |
| 2009 Simtec 76.1 | `O95B2` (`J6IB20M4`) | `F16D4` 1.6L Cruze | **`20.25` to `< 30.75 °C`** | 45 s | Tightened to 0.75 °C above 30 °C |
| 2009 Simtec 76.1 | `O95B2` (`J8IB20M4`) | `F18D4` 1.8L Cruze | **`19.5` to `< 31.5 °C`** | 15 s | Companion `0xF0AC` also has 35 s at `-9.75..-3.75 °C` (Type VI `-7 °C`) + 55 s at `19.5..31.5 °C`, `0` at `0 °C` |
| 2010–11 Simtec 76.1 | `O95E3` (all 19) & `O95G4` | `F16D4` 1.6L Cruze/Orlando | **`20.25` to `< 31.5 °C`** | 45 s | Single non-zero step bin (`0xF12E`/`0xF134`); odometer hook `0x1115F0`/`0x1115F8` (0–160k km, flat 255) |
| 2010–11 Simtec 76.1 | `O95E3` (all 19) & `O95G4` | `F18D4` 1.8L Cruze/Orlando | **`19.5` to `< 31.5 °C`** | 15 s | Single non-zero step bin |

---

## 7. Older & cousin generations: Simtec 71.x (`Z18XE`) and Simtec 81.x (`Z22YH`)

- **Simtec 71 / 71.1 (`O1026`, `O1084`, `O10D1`, `O10D2`, `O4051`):** K-line only (no HS-CAN), 24 KB cal (`0x8A000`, except earliest Omega-B `O1026` at `0x4A000` / prog `0x50010`), 170–184 tasks. `O10D1` → `O10D2` is a **10-byte patch** (CRC + version string + two `0x80 → 0x33` immediate bytes at `0x98A38` and `0x98B7E`).
- **Simtec 71.5 (`O15F2` Vectra-C) → Simtec 71.6 (`O4543` → `O4550` Vectra-C, `O4660` Astra-H):** introduced HS-CAN (exact same `0x320` Vectra-C vs `0x382` Astra-H split that persisted through Simtec 81.1 and 75.1), moved cal to `0xF0000` (`32 KB`, CRC @ `0x7EE0`), grew to 198–201 tasks. `O15F2 → O4543 → O4550 → O4660` retain `63–69%` exact opcode-identical functions at each step.
- **Simtec 81 (`O20P2`) → Simtec 81.1 (`O3072` → `O30C1` Vectra-C; `O3290` Zafira-B → `O32A1` Astra-H/Zafira-B):** parallel `Z22YH` direct-injection branch on the 512 KB / `0xF0000` layout (`64 KB` cal, CRC @ `0x3FE0`), `209 → 221` tasks, `1,177 → 1,237` cal far pointers (high-pressure GDI rail + swirl/stratified maps). Notably, `O32A1` (`V8AA110A.dr`) uses the **exact same 16-point pedal axis** `[0, 1, 6, 13, 19, 26, 32, 38, 51, 77, 102, 128, 154, 179, 205, 255]` later copied into our car's `Z16XER` (`SA58300A` `0x4260`).
