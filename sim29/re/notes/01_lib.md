# 01 — Math & Map Interpolation Library (`0x09738C–0x09911C`)

Complete disassembly-verified mapping of all **131 library functions** in `0x09738C–0x09911C` (the exact range covered by Level-2 ROM-test region 2 `0x09738A–0x09911C`), plus the 5 split-axis scratch RAM variables (`0xF411–0xF413`, `0xF718`, `0xF71A`).

All 131 functions are **100% high confidence** (`sim29/re/symbols/01_lib.tsv`). The library is the direct Siemens VDO C166/C167 sibling of Simtec 75's `0x0A3002–0x0A4EF6` (`simtec75/re/notes/01_lib.md`), with 78 functions matching instruction-for-instruction (score `1.000`) and the rest differing only in DPP0 restore (`0x3C` vs `0x1C`) and scratch RAM addresses.

## 1. Key Platform Differences vs Simtec 75

| Item | Simtec 75 (`O758301C`) | Ford SIM29 (`7M51BBC`) |
|---|---|---|
| Library address range | `0x0A3002–0x0A4EF6` (136 funcs) | `0x09738C–0x09911C` (131 funcs) |
| Default `DPP0` (restored by all map/axis funcs) | `0x1C` (`0x70000`) | **`0x3C` (`0xF0000`)** |
| Map descriptor pointer DPP | `DPP2 = 0x24` (`0x8xxx/0x9xxx` → `0x90000+`) | **`DPP1 = 0x24` (`0x4xxx..0x7xxx` → `0x90000+`)** |
| Calibration far-pointer pages | `0x1C..0x1F` (`0x70000..0x7FFFF`) | **`0x3C..0x3F` (`0xF0000..0xFFFFF`)** |
| Split-axis A idx / frac RAM | `0xCC45` / `0xE780` | **`0xF411` / `0xF718`** |
| Split-axis B idx / cnt / frac RAM | `0xCC46` / `0xCC47` / `0xE782` | **`0xF412` / `0xF413` / `0xF71A`** |

## 2. Split-Axis & Descriptor Map Lookup Functions

- **Split-axis setters:** `0973ea` (`lib_axis_set_a_u8`), `09738c` (`lib_axis_set_b_u8`), `09749e` (`lib_axis_set_a_u16`), `097440` (`lib_axis_set_b_u16`), `097756` (`lib_axis_idx_a_u8`), `0976e2` (`lib_axis_idx_b_u8`).
- **Split-axis readers:** `0975ec` (`lib_split1d_u8`), `0975b4` (`lib_split1d_u16`), `097624` (`lib_split2d_u8`), `0974f2` (`lib_split2d_u16`), `097722` (`lib_split1d_step_u8`), `097748` (`lib_split1d_step_u16`), `09772e` (`lib_split2d_step_u8`).
- **Descriptor 1D/2D interpolated maps (`R12` = DPP1 descriptor `0x4xxx..0x7xxx`):**
  - `0979ca` `lib_map1d_u8_x8`, `098116` `lib_map1d_u8_x16`, `09808a` `lib_map1d_u16_x8`, `097dbc` `lib_map1d_u16_x16`
  - `0978a6` `lib_map2d_u8_x8y8`, `097a54` `lib_map2d_u8_x8y16`, `097f66` `lib_map2d_u8_x16y8`, `0981a0` `lib_map2d_u8_x16y16`
  - `097e3e` `lib_map2d_u16_x8y8`, `097b7c` `lib_map2d_u16_x8y16`, `097c9a` `lib_map2d_u16_x16y8`, `09778e` `lib_map2d_u16_x16y16`
- **Descriptor 1D/2D step lookups:** `09836c` `lib_step1d_u8_x8`, `0982fc` `lib_step1d_u8_x16`, `098332` `lib_step1d_u16_x8`, `0983a4` `lib_step2d_u8_x8y8`, `098410` `lib_step2d_u16_x8y8`.

## 3. Arithmetic, Filter & Rate-Limit Helpers (`098480–09911C`)

Includes exact counterparts of Simtec 75's saturating add/sub/mul/div, `lib_lerp_u16` (`098580`), `lib_lerp_s16` (`0985e2`), `lib_pt1_hl32` (`0985b8`), `lib_pt1_hl32_u16` (`09861a`, SIM29 unsigned variant), `lib_ratelim_*` (`0989d2`, `0989fc`, `098a40`, `098a88`), `lib_clamp_*` (`0989e8`, `098a20`, `098a60`, `098a74`), plus SIM29 extras `lib_mul_s32_u16_sat` (`098d44`), `lib_mul_s16_u16_shr16n` (`098c7a`), `lib_shl4_sat_s16` (`098fd0`), `lib_abs_s16_sat` (`098fee`), and `lib_sub_u32_sat_u16` (`099032`).
