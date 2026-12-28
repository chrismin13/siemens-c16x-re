# 01 — Math / interpolation library and common helpers

Scope: every function at `0x0A3000–0x0A57FF` (153 entries) plus the most-called helpers outside that range. Names
are in `symbols/01_lib.tsv`. The 16 functions already named in `00_known.tsv` are renamed here
(old → new): `lib_map2d_w`→`lib_map2d_u16_x16y8`, `lib_map2d_b`→`lib_map2d_u8_x8y8`, `lib_map1d_w`→`lib_map1d_u16_x8`,
`lib_map1d_b_waxis`→`lib_map1d_u8_x16`, `lib_step_b`→`lib_step1d_u8_x8`, `lib_step_waxis`→`lib_step1d_u8_x16`,
`lib_axis_set_a/b`→`lib_axis_set_a_u8/b_u8`, `lib_sat_add`→`lib_add_sat_u16`, `lib_sat_sub`→`lib_sub_sat_u16`,
`lib_lerp16`→`lib_lerp_u16`, `lib_mul_shr8`→`lib_mul_u8_shr8`, `lib_max/min`→`lib_max_s16/min_s16` (they are signed),
`lib_div_round`→`lib_div_s16_u16_rnd`, `lib_smul_shr16`→`lib_mul_s16_u16_shr16`.

Everything below was read from the disassembly. The arguments that Ghidra's decompiler shows for these functions are
often wrong.

## 0. CPU facts needed to read this code

- **Calling convention (Tasking C166):** args go in R12, R13, R14, R15 and then on the stack (R0 is the user stack). The return
  value is in R4, or R5:R4 for 32 bits (R5 = high). A byte argument uses the low byte (RL12…), and a byte result is in RL4. Several
  byte-returning functions leave **RH4 unspecified** on some paths (e.g. `lib_map1d_u8_x8`, `lib_step1d_u8_x8` on the
  clamp path, where RH4 = high byte of the x argument), so callers must zero-extend.
- **MDH = 0xFE0C, MDL = 0xFE0E.** A read of `0xFE0F` (high byte of MDL) gives bits 8..15 of the product. A pattern like
  `movb RH4,MDH.lo ; movb RL4,MDL.hi` gives `(product >> 8) & 0xFFFF`.
- **PSW (0xFF10) bits:** 0 N, 1 C, 2 V, 3 Z, 4 E, 5 MULIP, 6 USR0. Some helpers return a boolean in **PSW.USR0**, which the
  decompiler shows as `(PSW & 0x40) != 0`.
- **0xFF1C = ZEROS (always 0), 0xFF1E = ONES (always 0xFFFF).** `movb x,0xff1c` stores 0, `mov x,0xff1e` stores 0xFFFF, and
  `subb x,0xff1e` increments x by 1.
- **DPP0 = 0x1C** is the default (calibration page `0x70000`). All map/axis functions set DPP0 to the axis page and restore
  **0x1C** on exit.
- Rounding idiom used throughout: `mulu d,f ; add MDL,MDL ; addc r4,MDH`, i.e. `r4 += (d*f + 0x8000) >> 16`.
  Division rounding idiom: `if (divisor - rem <= rem) q++`, i.e. rounds half up in magnitude.

## 1. Map formats

**Axis** (calibration, ascending, unsigned):
- byte axis: `u8 n, u8 a[n]`
- word axis: `u16 n, u16 a[n]`

**Data** has no header. Byte or word, row-major, **rows = x (first axis), columns = y (second axis)**:
`data[ix * ny + iy]`.

**Descriptor** (in the program, passed as a 16-bit DPP2 pointer `0x8xxx/0x9xxx` → `0x92xxx`): far pointers
`(offset16, page16)`:

| +0 | +2 | +4 | +6 | +8 | +10 |
|---|---|---|---|---|---|
| data off | data page | x-axis off | x-axis page | y-axis off | y-axis page |

Data is read with `EXTP page` (offset & 0x3FFF). Axes are read through **DPP0 = page**, so axis offsets must be
`< 0x4000` (they are page-relative, e.g. `0x196A` with page `0x1F` = `0x7D96A`).

**Axis search** (the same in every function): linear search from the top end downward. x ≥ last point → last point, frac 0.
x ≤ first point → index 0, frac 0. Exact hit → frac 0. Otherwise `i` = largest index with `a[i] < x`, and
`frac = ((x − a[i]) << 16) / (a[i+1] − a[i])` (DIVLU, truncated, 0..65535). All compares are **unsigned**, so a signed input
that is negative is treated as huge.

**Interpolation**: `v = d[i] ± round(|d[i+1] − d[i]| * frac / 65536)`, done in unsigned arithmetic with the sign handled
by branching, so the data is **unsigned** (u8/u16). 2D maps interpolate along **y first** (in row ix and row ix+1) and then along x.

## 2. Descriptor map functions

All have the signature `R4 f(R12 = desc*, R13 = x, R14 = y)`. "x8" means a byte axis with the byte input taken from RL13/RL14, and "x16" means a word axis with a word input.

| addr | name | data | x axis | y axis | notes |
|---|---|---|---|---|---|
| 0a349a | lib_map1d_u8_x8 | u8 | byte | – | interpolated |
| 0a3524 | lib_map1d_u8_x16 | u8 | word | – | interpolated |
| 0a35ae | lib_map1d_u16_x8 | u16 | byte | – | interpolated |
| 0a363a | lib_map1d_u16_x16 | u16 | word | – | interpolated |
| 0a36bc | lib_map2d_u8_x8y8 | u8 | byte | byte | bilinear (`simtec_maps b2`) |
| 0a37e4 | lib_map2d_u8_x8y16 | u8 | byte | word | bilinear |
| 0a390e | lib_map2d_u8_x16y8 | u8 | word | byte | bilinear |
| 0a3a34 | lib_map2d_u8_x16y16 | u8 | word | word | bilinear |
| 0a3b5c | lib_map2d_u16_x8y8 | u16 | byte | byte | bilinear |
| 0a3c84 | lib_map2d_u16_x8y16 | u16 | byte | word | bilinear |
| 0a3da2 | lib_map2d_u16_x16y8 | u16 | word | byte | bilinear (`simtec_maps w2`, pedal maps) |
| 0a3ec4 | lib_map2d_u16_x16y16 | u16 | word | word | bilinear |
| 0a3fdc | lib_step1d_u8_x8 | u8 | byte | – | no interpolation: `d[i]`, i = largest with `a[i] <= x` |
| 0a4014 | lib_step1d_u8_x16 | u8 | word | – | step |
| 0a404a | lib_step1d_u16_x8 | u16 | byte | – | step |
| 0a4084 | lib_step2d_u8_x8y8 | u8 | byte | byte | step |
| 0a40f0 | lib_step2d_u8_x8y16 | u8 | byte | word | step |
| 0a415c | lib_step2d_u16_x8y8 | u16 | byte | byte | step |
| 0a41cc | lib_step2d_u16_x16y16 | u16 | word | word | step |

Note: `tools/simtec_maps.py` maps kind `bb1` to `FUN_0a3fdc`. That function is the *step* lookup. The interpolating byte/byte 1D
function is `0a349a`, and both use the same data layout, so the tool's output is still valid.

## 3. Split-axis protocol (shared axis, several maps)

When several maps share an axis, the code computes the index and fraction once and then reads the data arrays directly.
The axis argument is a far pointer to the axis: R12 = offset, R13 = page. The x value is in R14.

| RAM | name | written by | meaning |
|---|---|---|---|
| `0xCC45` (byte) | v_lib_axis_a_idx | set_a / idx_a | index on axis A (rows) |
| `0xE780` (word) | v_lib_axis_a_frac | set_a | fraction A, 0..65535 |
| `0xCC46` (byte) | v_lib_axis_b_idx | set_b / idx_b | index on axis B (columns) |
| `0xCC47` (byte) | v_lib_axis_b_cnt | set_b / idx_b | point count of axis B = row length |
| `0xE782` (word) | v_lib_axis_b_frac | set_b | fraction B |

| addr | name | operation |
|---|---|---|
| 0a3002 | lib_axis_set_a_u8(off, page, RL14 x) | byte axis → idx/frac A |
| 0a3058 | lib_axis_set_b_u8(off, page, RL14 x) | byte axis → idx/frac B and count |
| 0a30b6 | lib_axis_set_a_u16(off, page, R14 x) | word axis → idx/frac A |
| 0a310a | lib_axis_set_b_u16(off, page, R14 x) | word axis → idx/frac B and count |
| 0a33a8 / 0a3420 | lib_axis_idx_a_u8 / _u16 | index only (largest `a[i] <= x`), **frac is not cleared** |
| 0a33e0 / 0a3458 | lib_axis_idx_b_u8 / _u16 | index and count only |
| 0a3168 | lib_split1d_u8(off, page) | `u8 data[idxA]`, interpolated with frac A |
| 0a31a0 | lib_split1d_u16(off, page) | u16, the same |
| 0a31d8 | lib_split2d_u8(off, page) | `data[idxA*cntB + idxB]`, bilinear (B then A) |
| 0a3296 | lib_split2d_u16(off, page) | u16, the same |
| 0a3358 / 0a3364 | lib_split1d_step_u8 / _u16 | `data[idxA]`, no interpolation |
| 0a3372 / 0a338c | lib_split2d_step_u8 / _u16 | `data[idxA*cntB + idxB]`, no interpolation |

Typical sequence (from `mon_load_plaus_check`): `lib_axis_set_b_u8(0x3AAD,0x1C,x); lib_axis_set_a_u8(0x3AA4,0x1C,rpm);
v = lib_split2d_u8(0x28A0,0x1F);`. Axis A is always the row axis. The scratch variables are global and not reentrant, so
set and read must run in the same task without being preempted by another user. The data readers take `EXTP` pages, so the data can be anywhere.

## 4. Arithmetic helpers

Notation: `a=R12, b=R13, c=R14, n=R14 shift count`. 32-bit operands are `R13:R12` and `R15:R14` (high:low). "sat" means clamp
to the destination range. "toward zero" means the function works on the magnitude and negates afterwards.

### Add / subtract
| addr | name | semantics |
|---|---|---|
| 0a4232 | lib_add_sat_s8 | s8+s8 → [-128,127] |
| 0a4256 | lib_add_u8_s8_sat_s8 | u8+s8 → s8, clamp ≤127 |
| 0a4270 | lib_add_sat_s16 | s16+s16 sat (V flag) |
| 0a4280 | lib_add_u16_s16_sat_s16 | u16+s16 → s16, clamp ≤0x7FFF |
| 0a4290 | lib_add_sat_s32 | s32+s32 sat → R5:R4 |
| 0a42b0 | lib_add_u8_s8_sat_u8 | u8+s8 → [0,255] |
| 0a42ce | lib_add_sat_u8 | u8+u8 ≤255 |
| 0a42e6 | lib_add_sat_u16 | u16+u16 ≤0xFFFF |
| 0a42f4 | lib_add_u16_s16_sat_u16 | u16+s16 → [0,0xFFFF] |
| 0a4308 | lib_add_sat_u32 | u32+u32 ≤0xFFFFFFFF |
| 0a431c | lib_add3_sat_u16 | a+b+c ≤0xFFFF |
| 0a432e | lib_add3_sat_s16 | a+b+c s16 sat |
| 0a4dec | lib_sub_s8_u8_sat_s8 | s8−u8 ≥ −128 |
| 0a4e06 | lib_sub_u8_sat_s8 | u8−u8 → s8 sat |
| 0a4e2a | lib_sub_sat_s16 | s16−s16 sat |
| 0a4e3a | lib_sub_s16_u16_sat_s16 | s16−u16 ≥ 0x8000 |
| 0a4e4a | lib_sub_u16_s16_sat_s16 | u16−s16 ≤ 0x7FFF |
| 0a4e66 | lib_sub_u16_sat_s16 | u16−u16 → s16 sat |
| 0a4e94 | lib_sub_sat_u8 | u8−u8 ≥ 0 |
| 0a4eb2 | lib_sub_sat_u16 | u16−u16 ≥ 0 |
| 0a4ec8 | lib_sub_sat_u32 | u32−u32 ≥ 0 |
| 0a4eda | lib_sub_u16_s16_sat_u16 | u16−s16 → [0,0xFFFF] |
| 0a4ef6 | lib_sub_sat_s32 | s32−s32 sat |
| 0a4e82 / 0a4ea8 / 0a4ebe | lib_absdiff_u8 / _u16 / _s16 | \|a−b\| |
| 0a43c2 | lib_avg_u16 | (a+b+1)>>1, 17-bit |

### Multiply (shift = fixed-point scale of b)
| addr | name | semantics |
|---|---|---|
| 0a4ad0 | lib_mul_u8_shr8 | u8·u8 >>8 |
| 0a4ae0 | lib_mul_u8_shr7_sat | u8·u8 >>7, ≤255 |
| 0a4abc | lib_mul_u8_u16_shr8_sat | u8·u16 >>8, ≤255 |
| 0a4b1a | lib_mul_u16_u8_shr8 | u16·u8 >>8 (bits 8..23) |
| 0a4b2a | lib_mul_u16_u8_shr7_sat | u16·u8 >>7, ≤0xFFFF |
| 0a4b02 | lib_mul_u16_shr8_sat | u16·u16 >>8, ≤0xFFFF |
| 0a4b7c | lib_mul_u16_shr15_sat | u16·u16 >>15, ≤0xFFFF |
| 0a4b74 / 0a4afa | lib_mul_u16_shr16 / _dup | u16·u16 >>16 (identical code) |
| 0a4b48 | lib_mul_u16_shr16n | u16·u16 >> (16+n) |
| 0a4b52 / 0a4d2e | lib_mul_u16_shrn_sat / _b | u16·u16 >> n, ≤0xFFFF (n word / byte) |
| 0a4bfa | lib_mul_sat_u16 | u16·u16 ≤0xFFFF |
| 0a4b96 | lib_mul_u32_u16_sat | u32·u16 → u32 sat |
| 0a4884 | lib_mul_s8_u8_shr8 | s8·u8 >>8 toward zero |
| 0a48a4 | lib_mul_s8_u8_shr7_sat | s8·u8 >>7 sat |
| 0a4854 | lib_mul_s8_u16_shr8_sat | s8·u16 >>8 → s8 sat |
| 0a4970 | lib_mul_s16_u8_shr8 | s16·u8 >>8 toward zero |
| 0a4996 | lib_mul_s16_u8_shr7_sat | s16·u8 >>7 sat |
| 0a4a42 | lib_mul_s16_u16_shr16 | s16·u16 >>16 toward zero |
| 0a4a5a | lib_mul_s16_u16_shr15_sat | s16·u16 >>15 sat |
| 0a4d58 | lib_mul_s16_u16_shrn_sat | s16·u16 >> n sat |
| 0a49da | lib_mul_s16_u16_sat | s16·u16 sat (integer) |
| 0a4a96 | lib_mul_s16_u16_s32 | s16·u16 → s32 |
| 0a4950 | lib_mul_s16_shr8_sat | s16·s16 >>8 (floor) sat |
| 0a48fa | lib_mul_q15_sat | s16·s16 >>15 toward zero, sat (Q15) |
| 0a492e | lib_mul_q14_sat | s16·s16 /16384 toward zero, sat (Q14) |

### Divide / mul-div (all saturate; "rnd" = round half up in magnitude, otherwise truncate)
| addr | name | semantics |
|---|---|---|
| 0a449e | lib_div_s16_u16_rnd | s16/u16 rnd; /0 → 0x7FFF/0x8000 |
| 0a444a | lib_div_s16_u16_rnd_l | the same via DIVLU (near-duplicate) |
| 0a4400 | lib_div_s32_s16_rnd_sat | s32/s16 → s16 rnd |
| 0a4528 | lib_div_u32_u16_rnd_sat | u32/u16 → u16 rnd |
| 0a46ce | lib_div_u32_u16_rnd_u32 | u32/u16 → u32 rnd |
| 0a44e6 | lib_div_shl8_sat_u8 | round(a·256/b) → u8 (ratio, 256 = 1.0) |
| 0a4504 | lib_div_shl16_rnd_sat | round(a·65536/b) → u16 (ratio, 65536 = 1.0) |
| 0a461a | lib_muldiv_u16_rnd_sat | round(a·b/c) u16 |
| 0a4640 | lib_muldiv_u16_u32_sat | floor(a·b / u32 c) |
| 0a4550 | lib_muldiv_s16_u16_s16_rnd_sat | round(s·u/s) |
| 0a45be | lib_muldiv_u16_s16_u16_rnd_sat | round(u·s/u) |
| 0a4702 | lib_muldiv_s16_s16_u16_rnd_sat | round(s·s/u) |
| 0a4a12 | lib_muldiv_s16_u16_u16_trunc_sat | trunc(s·u/u) |
| 0a48dc | lib_muldiv_s16_trunc_sat | trunc(s·s/s) via DIVL |

### Limit, min/max, convert, shift
| addr | name | semantics |
|---|---|---|
| 0a4824 / 0a483c | lib_min_u16 / lib_max_u16 | unsigned |
| 0a4830 / 0a4848 | lib_min_s16 / lib_max_s16 | signed |
| 0a4756 / 0a476a / 0a478a | lib_clamp_s16 / _u8 / _u16 | `clamp(x=R12, lo=R13, hi=R14)`, hi tested first |
| 0a4744 | lib_limit_s16_signed | b≥0: min(a,b); b<0: max(a,b) (e.g. ±160 limits) |
| 0a4d24 | lib_abs_s16 | abs |
| 0a4ca2 | lib_s16_max0 | max(x,0) |
| 0a4c94 | lib_u16_to_u8_sat | ≤255 |
| 0a4c7a | lib_s16_shr2_to_u8_sat | x>>2 → [0,255] |
| 0a4d0e | lib_s16_to_s8_sat | |
| 0a4c66 | lib_s32_to_s16_sat | |
| 0a4cae | lib_u32_to_u16_sat | |
| 0a4dc6 | lib_s32_to_u16_sat | hi<0 → 0 |
| 0a4c2a / 0a4c48 / 0a4db0 | lib_shl2/3/6_sat_s16 | saturating left shift |
| 0a4dd4 | lib_shl_sat_u16 | x<<n ≤0xFFFF |
| 0a4cbc / 0a4cf8 | lib_shr_s32 / lib_shr_u32 | 32-bit >> (n & 15) |
| 0a4cd2 | lib_shr_u32_to_u16_sat | u32>>n → u16 sat |
| 0a4c0a | lib_argmax_u16(u16 *arr, RL13 count) | index of max, ties → last |
| 0ae07a | lib_bitset_u32(lo, hi, n) | (R13:R12) \| 1<<n → R5:R4 |

## 5. Filters, ramps, blends

| addr | name | use |
|---|---|---|
| 0a438a | **lib_lerp_u16(a, b, f)** | `a + round((b−a)·f/65536)`, but moves **at least 1 LSB** toward b when the product is non-zero. As a blend, f = 0..65535 (e.g. standstill/moving, sport). As a **PT1 filter**, it is `y = lerp(y, x, k)` with k = cal coefficient (×/65536 per pass). The minimum step means the filter always converges exactly to x. |
| 0a4352 | lib_lerp_s16(a, b, f) | the same, with a signed difference |
| 0a43d6 | lib_pt1_hl32(lo, hi, x, k) | PT1 with a 32-bit state (hi = s16 value, lo = fraction): `state += (x−hi)·k`. If x == hi, lo is set to 0x8000. Returns R5:R4, and the caller stores both words (e.g. `0xE6C0/0xE6C2`). |
| 0a4bba | lib_blend_u8_q5(a, b, c) | `b + (a−b)·c/32` with an s8 gain c (32 = a, can extrapolate), clamped to 0..255 |
| 0a47b2 / 0a4800 | lib_ratelim_u16 / _s16(target, prev, step) | `clamp(target, prev−step, prev+step)` |
| 0a47d6 / 0a47ec | lib_ratelim_up_s16 / _dn_s16 | one-sided (up: min(target, prev+step); dn: max(target, prev−step)) |
| 0a479e | lib_ratelim_dn_u16 | max(target, prev−step) without underflow |

## 6. Fixed-point conventions seen

- **0..65535 = 0..1**: blend/filter factors (lerp f, PT1 k), split-axis fractions, `lib_mul_u16_shr16` /
  `lib_mul_s16_u16_shr16` gains, `lib_div_shl16` ratios.
- **0x8000 = 1.0**: `_shr15` multiplies (u16 or s16 operand with a u16 factor up to ×2).
- **256 = 1.0**: `_shr8` multiplies (u8 factor 255 ≈ ×1; e.g. pedal-factor maps `×N/256`).
- **128 = 1.0**: `_shr7` multiplies with a **u8 gain**, which covers ×0..×2 (`lib_mul_u16_u8_shr7_sat` etc.).
- **u8 percent**: 0..255 = 0..100 % (pedal `0xCB35`, map outputs). Q15/Q14 signed products exist but are rare.
- 10-bit ADC readings are masked with `& 0x3FF` before use.
- The library's division helpers round, but its multiply helpers truncate (toward zero for signed). The map interpolators round.

## 7. Helpers outside the library range

| addr | name | semantics |
|---|---|---|
| 0bfff8 | sys_call_far_r4r5 | `push r5; push r4; rets`: far jump to segment R5 : offset R4. Used for every function-pointer call (scheduler task table, fault clear callbacks, boot services). |
| 0dfa30 | nvm_flash_write(R13:R12 addr32, R14 src, R15 len) | copies the args to `0xF3A2..0xF3A8`, key `0xC199 = 0x28`, calls the boot-block service whose pointer is at `0x00020C`. If `0xFD14` bit 12 is clear afterwards it sets `0xFD84` bit 7. Callers write adaptive values to `base(0xE76E/0xE770) + offset` (base default `0x4010`). |
| 0dfa60 | nvm_flash_erase(R13:R12 addr32) | the same mechanism with the service pointer at `0x000208` (probably erase) |
| 09b0d8 | knk_window_off | CC12IC and CCM3 CC12 mode = 0, then P2.12 is driven low (`EXTR` clears ODP2.12, P2.12 = 0, DP2.12 = 1). Counterpart `09b0a0 knk_window_on`: CC12 compare mode 5, int 0x59, per-cylinder tooth table `0xCDE3/0xCDE7 = 0x13/0x1A + 30·cyl`. P2.12 is the knock window signal to the knock chip (`0a1e7e`, notes/03). |
| 0ae094 | diag_devctl_abort_e3 | `diag_devctl_stop_all` (0b908a), then the GMLAN negative response `7F AE E3 00 03` (DeviceControl, limits exceeded) is placed in `0xD0CA` (len 5) `..0xD0CF`. 17 callers are device-control limit checks. |
| 0981f2 | can_api_request(R12 req*) | CAN interface request dispatcher. Request block `{code, -, msg idx, len, data…}`. Codes: 0x13 start (state `0xF908 = 0x20`), 0x14 stop, 0x15 read status, 0x16 read received data, 0x18 transmit with data, 0x19 transmit, 0x23–0x27 and 0x31 indications from the driver. Message table at `0x93282` (16 bytes per message); per-message state at `0xCD5F[]`; rx buffers at `0xF88A + 10·idx`; invalid requests count in `0xCD76`. |

### Fault memory (obd_)

The fault path table is at `0x90E90` (DPP2 `0x8E90`), 8 bytes per fault id `0..0x76`: +0 near pointer to a cal record (DPP0),
+2/+4 far pointer to the id's clear callback, +6 DTC-number offset byte. Cal record fields: +0/+1 DTC base (hi, lo), +2 debounce step,
+3 debounce limit, +4 …, +5 symptom mask, +7 drive-cycle limit, `+0x0F+symptom` per-symptom flags (bit0 enabled, 0x02/0x20 MIL, 0x08,
0x10).

Fault memory is at `0xD1FA`: up to 10 entries × 32 bytes, count `0xC81A`. Entry: +0 id, +1 byte from table `0x91248`, +2 symptom,
+3 symptom byte from the cal record, +4 status (0x02 active, 0x10 stored, 0x80 MIL request, 0x40/0x08 set when confirmed), +5 bit0 drive
cycle counted, +6 debounce counter, +7 drive-cycle counter, +8 occurrence counter, +9 priority (cal `0x702CC/0x702CD`), +0x0B/+0x0C DTC number,
+0x0D/+0x0E snapshot of `0xD1F6`. On every report the merged status goes to `0xFD9C`.

| addr | name | call |
|---|---|---|
| 0b6b68 | obd_fault_report_deb(id, symptom) | symptom 1..8 = failed, 0 = passed. Up/down counter (+step per failing call, −1 per passing call), test-complete debounce in `0xE24F[id*2]`. **45 callers.** |
| 0b6f98 | obd_fault_report(id, symptom) | the same, but no debounce (fail = limit at once, pass = 0). 34 callers. |
| 0b7548 | obd_fault_heal(id) | clears the active state of a stored id |
| 0b75cc | obd_dtc_clear(id / 0xFF) | 0xFF clears everything, calls each id's clear callback, re-inits the monitoring (`0a63fe`), `0ce2d6`, `0d0ec4` |
| 0b7460 | obd_fault_get_symptom(id) | entry +2, or 0 |
| 0b7484 | obd_fault_get_entry_ptr(id) | &entry[+6], or `0xFF1C` (ZEROS) |
| 0b74aa | obd_fault_symptom_flags(id) | OR of the per-symptom flag bytes |
| 0b7412 / 0b7850 / 0b7964 / 0b79d4 / 0b7720 | find slot / alloc slot / delete slot / count active (`0xC81C`) / MIL condition | internal |

## 8. Level-2 monitoring module at 0xA4F16–0xA57FF

The tail of the scope is **not** library code. It is the start of the E-Gas level-2 monitoring module (init `0a63fe`, cyclic
`0a644c`, which runs one of 4 slots per call through `0xCA9E`). Its own conventions:
- Each safety variable is stored together with its bitwise complement (byte `x`/`~x`, or a flag bit in `0xFD20/0xFD22/0xFD28` with its
  complement in `0xFDFA`). Any mismatch sets **`0xFD94` bit 7** and clears **`0xFDFE` bit 11**, the global monitoring error.
- `mon_cnt_inc(cnt*, ~cnt*, inc, limit)` / `mon_cnt_dec` are complement-checked debounce counters. The return value is in
  PSW.USR0.
- Program-flow check: per-slot counters `0xCF05..0xCF08` are advanced with fixed add/shift steps by each check. `0a644c` expects
  `0xD0` at the end of the slot and then toggles the `0xFDEE` alive bits.
- The checks in scope are rpm (`0a5506`: tooth period `0xF744` → `703125/T` vs `0xCADA`), pedal 1/2 (`0a560c`), throttle/load
  (`0a51e8`), a condition check (`0a5460`), a sequence check (`0a4f88`, `0xCF11` vs `0xCF13`) and the reaction evaluator (`0a5040`, bits 11–14 of `0xFD20`).
  These names are low/med confidence. The module continues past `0x0A57FF` (`0a580a`, `0a58c2`, `0a5968`, `0a5a72`, …).

## 9. Open points

- Whether the boot services at `0x208`/`0x20C` are erase/write. The boot block (segment 0) is not in the image.
- The exact meaning of fault status bits 0x08/0x40 and the per-id flags `0xC81D`.
- `sys_mon_*` semantics need a dedicated pass over `0a580a…0a8634`.
