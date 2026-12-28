# 14 — Calibration structure (SA58300A) and the ten factory calibrations

Scope: the calibration side. This covers the structural map of `SA58300A.dr` (0x70000–0x7EFEF), the byte-level
comparison of the other nine SPS calibrations, and a side-by-side comparison of the driveability tables from
`docs/ECU_SIMTEC75.md` §5–§5e. Everything is static and read-only.

Scripts (all in `scripts/`, run from the repo root or anywhere):

| Script | What |
|---|---|
| `cal_xref.py` | Every calibration access in `decomp/*.c`: descriptor calls, split-axis calls, direct/indexed scalar reads (DPP0 or `EXTP`). Fixed in this pass: `caseD_`/`switchD`/`default` labels were not parsed, so instructions in switch cases were missed. |
| `build_cal_map.py` | Builds `cal_map.tsv` (see §1). `--json out.json` also dumps the descriptor list. |
| `cal_variants.py` | `summary`, `diff <variant>` (byte diff → `cal_map` rows), `tdesc` (O7581 files, descriptor-wise), `map <desc> <lib> [variants]` (print one map for every variant). |
| `drv_compare.py` | The driveability tables of §5 for all ten files, grouped by identical content. |
| `pct.awk` | Renders `cal_variants.py map` output of u16 0..65535 maps as percent. |

## 1. Structure of the calibration

### 1.1 How items were found

1. **Descriptors.** The program holds 923 far pointers `(offset16, page 0x1C–0x1F)` in `0x90010–0x93FFF`. 342 descriptors were
   identified: every 16-bit immediate `0x8000–0xBFFF` in the code that points at one of those far pointers is a descriptor start.
   The lib function it is passed to gives its type (backward scan from the `CALLS` for the `R12` writer). Only 2 descriptors were never
   seen in a lib call (typed from structure: `0x920EE`, `0x920FA`). Types found: 2D u8 x8y8 (58), 1D u8 x8 (56), step1d u8 x8 (38),
   1D u16 x8 (30), 2D u16 x16y8 (30, the pedal family), 1D u16 x16 (27), 2D u16 x8y8 (19), the rest < 15 each.
2. **Split-axis maps** (`lib_axis_set_*` + `lib_split*`). Axis and data far pointers are immediates `(R12 off, R13 page)`, or are
   loaded from a program table (`mov r12,[r8+#T]; mov r13,[r8+#T+2]`). The data size comes from the axes set before the call in the same function.
3. **Pointer tables** in the program that are not descriptors (79 far pointers):
   - `0x91E08–0x91EA7`: 20 map pairs (offset and slope of the filling line by cam position and intake flaps, `air_ve_vvt_vis_interp` `0c5e78`, outputs `0xE0BE`/`0xE0C0`, mode index
     `0xCA87 = 4·0xCA86 + 2·FD56.7 + FD56.4`, A axis = load `0x70DE4` (8 pts, input `0xD534`), B axis = rpm, one of
     `0x71498` (16 pts) / `0x714E6` / `0x714D0` / `0x714BA` (10 pts) by mode % 4). These fill `0x78AF8–0x79957` and `0x79AE4–0x7A943` (2 × 3680 bytes).
   - `0x91B74–0x91C66`: parameter blocks of two instances of the same controller (`FUN_0bc4b0`, `0bcb90`, `0bd52a`, set up by
     `0c0d56` for instance 1 and `0c0db4` for instance 2: the intake and exhaust cam phaser). Their maps (`0x7723A–0x773D9`, `0x77BAA–0x77BE9`,
     `0x7D300–0x7D4FF`, …) are read through register-paged `EXTP`, so their sizes are "up to the next item" (`ptrtarget` rows).
   - `0x912D8–0x9147C`: the identification DID table (12-byte entries `{DID, len, flags, far ptr, far fn}`); its cal pointers are the header fields.
4. **Fault records:** the fault path table at `0x90E90` (8 bytes per id `0..0x76`) holds near (DPP0) pointers to **85 distinct 40-byte records at
   `0x72346–0x7308D`** (several ids share a record).
5. **Scalars**: 1 783 direct/indexed reads (DPP0 page `0x70000–0x73FFF`, or `EXTP #page`).
6. One indirect table found by hand: `0x7174A–0x71949`, 256 × u16 rising curve whose far pointer is stored in RAM `0xF69A/0xF69C`
   by `FUN_0943e2` at startup (reader not found statically).

### 1.2 Coverage

`cal_map.tsv` columns `start end kind descriptor lib_func dims readers note` (addresses inclusive, 5-hex physical). Kinds: `map2d`, `map1d`,
`axis`, `scalar`, `table` (indexed bases, fault records, the 256-entry curve), `ptrtarget` (data reached only through a program pointer table,
extent up to the next item), `map?` (split data whose axes were set elsewhere), `header`, `checksum`, `filler` (0xFF runs ≥ 4 bytes), `unknown`.
`note` starts with `name=` where `symbols/*.tsv` names the item.

| | bytes | % of 61 424 |
|---|---|---|
| map2d (366 rows) | 38 894 | 63.3 |
| map1d (378) | 3 793 | 6.2 |
| axis (582) | 6 297 | 10.3 |
| scalar (1 783) | 2 446 | 4.0 |
| table (125) | 4 373 | 7.1 |
| ptrtarget (24) + map? (1) | 1 101 | 1.8 |
| header + checksum | 178 | 0.3 |
| **attributed** | **57 082** | **92.9** |
| filler (0xFF) | 4 064 | 6.6 |
| unknown (44 small gaps, largest 64 bytes) | 278 | 0.5 |

Uncertainty: `table` extents for indexed bases are guessed up to the next known item; scalar widths follow the instruction (a byte read of
a word cal shows as u8). Split maps whose axes were set in a different function appear as `map?`/`unknown`.

### 1.3 Layout (by 1 KB block)

| Range | Content |
|---|---|
| `0x70000–0x70097` | ID header (§2) |
| `0x70098–0x7083F` | scalars (DPP0 direct reads: flags, thresholds, filter constants) |
| `0x70840–0x715FF` | axes and small tables for split-axis maps (DPP0) |
| `0x71600–0x72345` | split-axis map data (u16) |
| `0x72346–0x7308D` | 85 fault (DTC) records, 40 bytes each |
| `0x7308E–0x73ADF` | split-axis map data (u8), scalars at the end (`0x739xx–0x73ADF`) |
| `0x73AE0–0x73EDB` | 0xFF; `0x73EDC` 4 bytes (differ per file, not CRC-covered); `0x73EE0` CRC record; `0x73EFE` "OK" |
| `0x74000–0x748FF` | descriptor axes (shared pedal/rpm axes at `0x74260–0x742A3`) |
| `0x74900–0x7E9BB` | descriptor and split map data (pedal maps `0x7AD00–0x7C7FF`, VVT sets `0x78AF8–0x7A943`) |
| `0x7E9BC–0x7EFEF` | 2 zero bytes then 0xFF (outside the CRC range `0x74000–0x7E9BD`) |

## 2. Identification / config bytes at the start of the file

Field ↔ DID from the program's DID table (`0x912D8`):

| Offset | SA58300A | DID / meaning |
|---|---|---|
| `0x00` | `SA58300A` | DID 0x74 calibration ID (8) |
| `0x08` | `O7583000111` | program ID / compatibility (O7583; T* files: `O7581…`) |
| `0x13` | 3 × `O750083000000111` | boot/program compatibility IDs |
| `0x40` | `CAO75830.DAT` | calibration file name (T*: `CAO75810.DAT`) |
| `0x50` | `00 00 03 00` | DID 0xC1 (4). Byte 2: SA 3, SD/VA/VD/VF 2, WA/XA/TD 1 |
| `0x54` | `6577935870  ` | DID 0xC3 (12). Last digit per file: SA 0, SD 4, VA 6, XA 7, VD 8, VF 9, WA "80", TD 66, TH 65, TM 64 |
| `0x69` | `0F 81` | DID 0x9A (2). `81` = Z16XER/O7583 2008, `83` XA, `84` WA, `82` T* |
| `0x6B` | `03 00` | DID 0x95 (2) |
| `0x6D` | `03 4F C4 E2` | DID 0xCB, end-model part number, u32 BE = **55559394** |
| `0x71` | `DH` | DID 0xDB broadcast code (SD/VD/VF/TD: blank) |
| `0x73` | `55559394 DH` | part number + code as text |
| `0x7E` | `Z16XER` | DID 0x97 engine |
| `0x84` | `S07004` | DID 0x96 (S07004 Z16XER 2008, S11002 XA, S11001 WA, S07006/7 T*; blank in SD/VD/VF) |
| `0x8A` | `3300A_3.00` | DID 0x75 |
| `0x94` | `D+ 00 00` | end of the ID block |

Part numbers: SA 55559394 `DH`, SD 55566684, VA 55568735 `LJ`, VD 55567235, VF 55567234, XA 55571558 `MU`, WA 55571557 `MT`
(Z18XER), TD 55566078, TH 55565492 `GN`, TM 55564081 `FQ`. Configuration (transmission, cruise) is **not** in the calibration: it
comes from the EEPROM config word (DID 0x2E, §5 of the doc), which is why every file carries manual, Easytronic and automatic pedal maps.

## 3. Variant comparison

### 3.1 Families

| Family | Files | Bytes ≠ SA | Notes |
|---|---|---|---|
| Z16XER 2008, O7583 | **SA** (this car), SD | 77 | SD = SA + "OBD pattern B" (below) |
| Z16XER 2010, O7583 | VA, VD, VF | 2 625 / 2 687 / 2 872 | VD = VA + OBD pattern B (73 bytes); VF = VD + 210 bytes |
| Z16XER Euro 5 2011, O7583 | XA | 3 035 | VA + 446 bytes |
| Z18XER, O7583 | WA | 23 841 (722 items) | different engine: nearly every engine table differs |
| Z18XER, O7581 | TD, TH, TM | layout differs | see §3.5 |

**OBD pattern B** (exactly the same bytes in SA→SD, VA→VD, and TM→TD in the T family): files without a broadcast code carry it.
- 49 bytes in 25 fault records (DTC bases P0030, P0036, P0100, P0105, P0115, P0130 ×3, P0134 ×2, P0135, P0136 ×2, P0141, P0170, P0201,
  P0315, P0335, P0340, P0351, P0420, P0443, P0560, P0650, P0700). Per-symptom flag bytes (record +0x10…+0x14): `19→33` and `09→23`
  (bits 0x02 and 0x20, the MIL bits, set; 0x08/0x10 cleared), `1B→13`/`1B→11` and `09→01` (bit 0x08 cleared), `09→00` and one `49→03`
  (symptom disabled/changed); record +7 (drive-cycle limit) `0→3` on 4 records. So pattern B changes which DTCs request the MIL and how
  they confirm. Low-confidence reading: an OBD/market variant (e.g. a market with different MIL rules); the car-relevant calibration is identical.
- Scalars `0x70419` and `0x7041A` 98→157: lower thresholds on `0xCD3A` in two twin monitor functions (`0ca8f0`, `0ca774`, which also compare
  `0xE458` with `0x792/0x794` / `0x78C/0x78E`; probably the two O2-sensor monitors' enable window).
- Scalars `0x7065E`/`0x70660` 70→3000 (u16): loaded into `0xE112` by `0c6a56`, choice by clutch flag `0xFDC4` bit 7.
- Plus header (20 bytes) and CRC (2 bytes): 20 + 49 + 6 + 2 = **77 bytes**. Nothing in the torque, pedal, idle or fuel paths differs between SA and SD.

### 3.2 VA/VD/VF/XA (2010–2011 Z16XER) vs SA, common changes (~2 600 bytes)

- **Pedal maps**: row 0 (0 rpm) of every pedal map is zeroed; the four Easytronic maps (`0xAF00`, `0xB500`, `0xBD00`, `0xC400`) are
  **re-calibrated with new shapes** (100 % at 400 rpm, then smooth progressive curves, e.g. normal moving `0xB500` at 800 rpm:
  1/8/16/23/31/36/40/49/66 % at 0.4/2/5/7/10/13/15/20/30 % pedal). Manual **moving** map `0xB300` rows 400–1000 rpm changed (see §4.1).
  Manual standstill and Sport maps and all automatic maps are unchanged except row 0.
- Torque/air path: `0x71E34` (6×8, `0d5f32`), `0x73545` (8×6, `0d5f32`, cells 0→77..86), `0x71294` axis, `0x715B8` axis of desc `0x925A4`
  (`0d410c`, the gear/speed function), `0x7DCAA` (12×8 u16, `0bb8d2`, 89/96 cells ±2000), `0x7E18C`/`0x7E27C` (12×4, read by
  `tq_drag_reached` `0d108a` and `tq_antistall_floor` `0d0a98`: `0x7E27C` rows go 0→160/224, i.e. a larger part-load minimum torque at some points).
- Monitoring module (`0a6a92`, `0a82d2`, level-2 E-Gas checks): axes `0x7E5F0…0x7E636` and maps `0x7E71C`, `0x7E79C`, `0x7E95C`, `0x7E98C`
  re-shaped (large changes). These follow the torque model changes.
- Others: `0x7D600` (8×7, engine state machine `0d997c`, 90→45), `0x77C92` (`0d997c`), `0x71F0E/0x71F8E/0x71FEE` (`0cf9a8`),
  `0x73617–0x737AE` (`0d4786`), `0x765CC`/`0x76CBC` (`0aa110`), scalars `0x7011A` 64→24, `0x70275` 31→36, `0x7054E` 197→655, `0x70766` 1→6000, `0x709ED` 240→237.
- **Unchanged** in every Z16XER file: all load-change damping maps, zone thresholds, gap/rate factors, idle-state ramps, anti-stall map and
  scalars, idle target tables, fuel-cut table, standstill/moving thresholds, clutch/engaged scalars (§4).

### 3.3 VF vs VD (210 bytes)

`0x733F5` and `0x736EB` (6×6 u8, `0d655a`), `0x75EA1` (desc `0x9251C`, `0d2ae2`), `0x7DA42`/`0x7DAC2` (8×8 u16, `0d2ae2`), `0x78356`/`0x7840E`
(step tables, ±1000), `0x7CFF4` (desc `0x91F5A`, idle_target_rpm `0c7eb8`, 50→100), `0x7E8E2`, scalars `0x701F1`, `0x70269`, `0x70634`,
`0x70952/0x70954`. No driveability table.

### 3.4 XA (Euro 5) vs VA (446 bytes)

Cold-start/warm-up: maps `0x78000`/`0x78040` (8×8 u8, two temperature axes `0x70EA5` × `0x70E79`, read by `0cf418`; cold corner 231→131)
and `0x70D9E`/`0x71374` axes (`0c2b8a`) — leaner/softer cold behaviour, consistent with Euro 5. `0x74BD0` (8×12 step map, `0c0ec2`, 40→10,
95 of 96 cells), `0x7DA42`/`0x7DAC2` and axes `0x74878/0x7489C/0x748C6/0x745B6` (`0d2ae2`/`0d28a8`), `0x75EC5`, `0x7CFF4`, scalars
`0x7011B`, `0x7037F` 91→24, `0x70428/9` 64→45, `0x7054C` 197→6554, `0x706EE` 30→0, `0x706F6` 30→120, `0x70836` 30247→35288.
Again **no** pedal/damping/idle/fuel-cut table changes beyond VA.

### 3.5 O7581 files (TD, TH, TM)

The O7581 program has the **same 923 far pointers at the same program addresses**, but 716 of them point elsewhere (common shifts −7, −16, −22,
−26, −64 bytes). A byte diff against SA is meaningless (42 7xx bytes differ). They were compared map by map through the descriptors
(`cal_variants.py tdesc`): of 336 descriptor maps, 153 equal SA, 89 have the same axes with other data, 94 have other axes. Against **WA**
(Z18XER on O7583) 288 are equal, 36 differ in data, 12 in axes, so the T files are older Z18XER calibrations close to WA.
TD vs TM = the same OBD pattern B as SA vs SD; TH differs from TM in ~270 bytes (desc `0x91AC0` axis, tables `0x74C60–0x74D4F`, `0x76579`, `0x76C69`, `0x7C884`).
Scalars and split-axis maps of the T files were **not** compared (their addresses are in the O7581 code, not in descriptor tables).

### 3.6 WA (Z18XER on O7583)

23 841 bytes, spread over the whole file (map2d 21 628 bytes, axes 799, scalars 241, map1d 1 094). The 85 fault records are identical. It is a
different engine calibration rather than a variant. For driveability it is useful as a **second, factory-proven damping/pedal calibration on the same
program** (§4).

## 4. Driveability tables across all variants

`python3 ecu/simtec75/re/scripts/drv_compare.py` prints all of these. Summary of identity groups:

| Item | Groups |
|---|---|
| Pedal maps (13) | {SA, SD} · {VA, VD, VF, XA} · {WA, TD, TH, TM}; manual Sport moving `0xC200` is equal in all six Z16XER files |
| Tip-in / tip-out zone maps, Sport tip-in, idle-state ramps, zone thresholds, gap factor, pedal factors 2/3, anti-stall map | {all six Z16XER} · {WA, TD, TH, TM} |
| Pedal factor 1 `0xA344` | {Z16XER} · {WA} · {TD, TH, TM} |
| Rate factor `0xA444` | identical in all ten |
| Idle exit `0xACE4`, fuel-cut `0xCE68`, idle `0xCFC4` | identical in all seven O7583 files (T*: not comparable) |
| Idle `0xD014`, `0xCFDC`, `0xCFFC`; scalars `0x12B`, `0x696`, `0x45D`, `0x29B`, `0x538`, `0x44A`, `0x246`, `0x303`, `0x5AA` | {Z16XER} · {WA} |
| `0x45E`, `0x48C`, `0x47F`, `0x3E2`, `0x5BC`, `0x808`, `0x3E0`, `0x304`, `0x42F` | identical in all O7583 files |

### 4.1 Pedal maps

**Manual normal moving `0xB300`**, rows that differ (percent of demand; columns are pedal raw 1/6/13/19/26/32/38/51/77 = 0.4/2/5/7/10/13/15/20/30 %):

| rpm | SA, SD (2008) | VA, VD, VF, XA (2010–2011) |
|---|---|---|
| 400 | 2 13 26 36 47 55 62 77 100 | **55 57 60 63 66 69 72 79 100** |
| 600 | 2 10 21 29 36 43 50 65 91 | **34 35 38 41 44 48 52 65 91** |
| 800 | 2 6 13 18 24 30 36 49 75 | **13 14 17 21 27 32 39 52 78** |
| 1000 | 2 6 13 18 24 30 35 48 74 | **7 10 13 18 24 30 36 48 74** |
| ≥ 1200 | identical | identical |

So GM's own 2010 update of this engine added a **low-rpm floor to the moving map**: at 600–800 rpm a barely pressed pedal asks for 13–34 %
instead of 2 %, fading out by 1200 rpm. This is exactly the region of the owner's "rolling slowly feels dull / second idle point" complaint, and
it brings the moving map closer to the standstill map at idle speeds (standstill 0.4 % pedal: 21 % at 800, 44 % at 600 rpm). It is the most
direct factory-proven alternative for `0xB300`.

The other manual maps (`0xAD00`, `0xBB00`, `0xC200`) only lost row 0 (0 rpm → 0 %) in 2010, which is below any running speed.

**Z18XER (WA, TD, TH, TM)** uses a different shape and its own axes (pedal axis 0,1,8,13,18,23,38,64,87,113,154,…; moving-map rpm axis
512…6016). Manual moving, percent, selected cells:

| rpm \ pedal raw | 1 | 8 | 13 | 18 | 23 | 38 | 64 | 87 | 113 |
|---|---|---|---|---|---|---|---|---|---|
| 608 | 2 | 13 | 20 | 27 | 32 | 50 | 78 | 95 | 100 |
| 800 | 2 | 8 | 13 | 17 | 21 | 36 | 62 | 86 | 100 |
| 1504 | 2 | 8 | 12 | 16 | 20 | 34 | 58 | 81 | 98 |
| 3008 | 1 | 5 | 8 | 11 | 13 | 23 | 47 | 67 | 86 |
| 4512 | 1 | 3 | 5 | 7 | 9 | 14 | 33 | 53 | 73 |

It is about as linear at low pedal as the Z16XER map but has no low-rpm floor; the Z18XER standstill map is as jumpy as the Z16XER one
(97 % at 400 rpm, 72 % at 720 rpm for 0.4 % pedal). Z18XER Sport moving (`0xC200`) has a **dead band**: 0 % for pedal raw 1 at all rpm and for raw ≤ 8 (3 %) below 800 rpm.
The 2010+ Easytronic moving maps are another factory example of a smooth, nearly linear low-pedal curve on this program.
Map `0xB900` (desc `0x92214`) is used alone, without the blends, when `0xFD34` bit 8 is set (purpose open).

### 4.2 Load-change damping (passes per zone; rows rpm 800…4000, columns gear 0/0/0/1/2/3/4/5)

| Map | Z16XER (all six) | Z18XER (WA, TD, TH, TM) |
|---|---|---|
| Tip-in z1 `0xA2D8` | 1 / 5 / 10 | 0 / 4 / 6 / 9 (2–3 in 3rd above 2000 rpm, 12 in 4th–5th above 3000) |
| Tip-in z2 `0xA2E4` | 1 / 20–25 (10 above 3000) / 18 | 0 / 16 all gears (10 from 2000 rpm) |
| Tip-in z3 `0xA2F0` | 1 / 100–120 / 82–120 | 0 / 77–93 (1st) / 68–73 (2nd) / 24–85 (3rd) / 19–95 (4th) / 9–100 (5th); **24/19/9 in 3rd/4th/5th at 800 rpm** |
| Sport tip-in z1/z2/z3 | 0 / 10 / 52–90 | 1–3 / 4–6 / 21–79 |
| Tip-out z1 `0xA368` | 5 / 100 (1st < 2000) 50 | 5 / 11–21 at 800 rpm, 32–80 at 1000–2400 rpm, 1–22 at 3000–4000 rpm |
| Tip-out z2 `0xA374` | 0 / 15–30 | 0 / 0–23, mostly ≤ 20, 0–2 above 2400 in 2nd–5th |
| Tip-out z3 `0xA380` | **0 everywhere (instant)** | **2–38, non-zero in gears 1–3**: 1st 2–22, 2nd 9–38, 3rd 5–29, 4th–5th 0–12 |
| Idle-state tip-in `0xA3F8` | 0 / 20 (< 1000 rpm) / 100 | 0 / 30 (60 at 1500 rpm) in 1st–3rd / **0 in 4th–5th** |
| Idle-state tip-out `0xA3D4` | 0 / 0 below ~1000, 150 at 1200, **250 from 1500 rpm** | 0 / 90–100 at 800, 45–100 to 1500, 10–43 at 2000, **0 from 2400 rpm** |

Zone thresholds: Z18XER places the tip-out zone (`0xA42C`/`0xA434`) higher (32 288–32 928 / 33 568–34 208 vs 31 488–31 648 / 33 088–33 408)
and makes the tip-in thresholds fall continuously with rpm. Gap factor `0xA44C`: Z18XER 230/207 for large negative gaps (vs 156/87), 11–14
around zero (vs 15–26), 230 for large positive gaps (vs 255). Pedal factors 2/3: Z18XER 230–255 at low pedal (vs 192–230). Rate factor identical.

### 4.3 Idle, fuel cut, anti-stall

| Item | Z16XER (all six) | WA (Z18XER) |
|---|---|---|
| Idle base `0xD014` (coolant raw 24/44/64/97/131/171 ≈ −30/−15/0/25/50/80 °C) | 1000 1000 1000 900 800 780 | 1000 1000 **900** 900 **780** 780 |
| Idle `0xCFDC` | 1000 1000 1000 900 850 850 | 1000 1000 900 900 850 850 |
| Idle `0xCFFC` | 900 900 880 825 780 780 | 900 900 880 **850** 780 780 |
| Idle `0xCFC4` | 900 900 880 825 780 780 | same |
| Idle target rate `0x29B` | 2 | **8** |
| Idle exit `0xACE4` | 328 / 257 / 98 | same |
| Fuel-cut offset `0xCE68` (gear 0…5,6) | +800 cold; warm +700/700/600/550/550/550 | same |
| Anti-stall add-on `0xA274` (ratio 0.5→1.0) | 36864 → 32768 (+4096) | 40960 → 32768 (**+8192**) |
| Anti-stall filter `0x12B` | 3/256 | **10/256** (≈ 3× faster) |
| Unfiltered below ratio `0x696` | 4915/8192 = 0.6 | **0** (never bypassed) |
| Standstill→moving `0x45D` / blend step `0x5AA` | 7 km/h / 328 | **5 km/h / 459** |
| Moving→standstill `0x45E` | 3 km/h | same |
| Gear-ratio filter `0x538` | 39322 | 60293 |
| Engaged: min speed `0x44A`, keep-rpm `0x246`, passes `0x303`/`0x304` | 2 km/h, 141 (4512 rpm), 14/30 | 4 km/h, 63 (2016 rpm), 20/30 |
| `0x48C` clutch→gear 0, `0x47F`, `0x3E2` flare detector | 0, 1, 1 | same |

The fuel-cut table and the clutch/engaged logic switches are the same in every O7583 calibration, so there is no factory precedent for `0x48C = 1`.

## 5. Factory-proven reference values for a future edit (observations)

1. **Pedal, moving map at idle speeds:** the 2010–2011 Z16XER calibrations (VA/VD/VF/XA, same engine, same program) raise `0xB300` rows
   400–1000 rpm (13–17 % at 800 rpm for ≤ 5 % pedal instead of 2–13 %). Copying those four rows is a GM-validated change that reduces the
   standstill/moving difference at walking pace without touching anything above 1200 rpm.
2. **Lift-off jolt:** every Z16XER calibration has tip-out zone 3 = 0 (instant drop to the lash zone). The Z18XER calibrations on the same
   program use **2–38 passes** in gears 1–3 (`0xA380` table above). That is a factory precedent for a non-zero zone 3 tip-out.
3. **Rev hang / slow fall to idle:** Z18XER idle-state tip-out `0xA3D4` is **0 from 2400 rpm** and 10–43 at 2000 rpm, vs 250 passes from 1500 rpm in
   Z16XER; tip-out zone 1 falls to 1–22 passes above 3000 rpm (vs 50). Both shorten the time to fuel cut.
4. **Tip-in in higher gears at low rpm:** Z18XER zone 3 tip-in is much shorter in 3rd–5th at 800 rpm (24/19/9 passes vs 90/82/82), and zone 2 is 16
   in all gears (vs 20–25 in 1st). Note that the Z18XER also has a different torque curve and zone thresholds, so its pass counts are not a
   drop-in copy; they show the range GM accepted on this software.
5. **Anti-stall handover (the "second idle point"):** Z18XER filters the anti-stall add-on ≈ 3× faster (`0x12B` = 10) with a larger add-on (+8192
   at half the idle target), and never switches to the unfiltered path (`0x696` = 0). Its idle target also moves 4× faster (`0x29B` = 8).
6. **Standstill/moving switch:** WA switches to the moving maps at 5 km/h (vs 7) with a 40 % faster blend (`0x5AA` 459 vs 328).
7. Nothing in the factory set flattens the gap/rate factors: the rate factor `0xA444` is identical in all ten files, so flattening it would be
   new territory.

## 6. Open questions

- What `0xFD34` bit 8 means (the condition that selects pedal map `0xB900`).
- Exact meaning of the fault-record flag bits 0x08/0x10 (pattern B), and what `0xCD3A`/`0xE112` are (the other SD scalars).
- The two controller instances behind `0x91B74–0x91C66` (cam phasers?) and the reader of the 256-entry curve `0x7174A`.
- The T-file scalars and split maps need the O7581 code to locate them (descriptor maps only were compared).
- `0x73EDC` (4 bytes before the CRC record) differs in every file and is outside the CRC ranges; maybe a build stamp.

## 7. Cross-references for other workers

Readers seen for changed tables (names to be set by the range owners): `0d5f32`/`0d655a` (air/torque model, `0xE6E8…`, `0xFD7A/7E`),
`0d4786` (writes `0xE6B4–0xE6D2`), `0cf9a8` (writes `0xCB19/1A/67–69`, `0xE488`), `0d2ae2` → `0xE61C/E/20`, `0d28a8` → `0xE614/6`,
`0bb8d2`/`0bb648` (`0xD3B4–0xD3D4`, `0xFD4C`), `0aa110` (`0xC1B4/5`), `0a6a92`/`0a82d2` (level-2 monitoring, `0xCAxx`, `0xE5D6–E8`),
`0cf418`/`0cef58` (idle/start state machine, `0xCB52–64`, `0xE46C…`), `0c5e78` (filling maps, `0xE0BE/0xE0C0`), `0c0ec2` (`0xD51E–0xD533`).
The pedal-map rpm inputs are the filtered `0xE4C6` (standstill maps) and `0xE4C8` (moving maps): PT1 of `0xE15A` with factors cal `0x1B7–0x1B9`
(all 255 = effectively unfiltered) switched by `|rpm − filtered| > 0x672` (200).
