# 03 — Level-2 Torque Monitor (`0x094000–0x097389`)

Complete disassembly-verified reverse engineering of the Ford SIM29 (`7M51BBC.bin`, 1.6L Duratec Ti-VCT Sigma) **Level-2 ("E-Gas") torque monitor** — exact ROM-test region #1 (`0x094000–0x097388`), all **43 functions**, all **14 map descriptors** (`0x93F68–0x93FE8`), all **L2 calibration scalars** (`0xF3F00–0xF3F62`) and **L2 map/axis blocks** (`0xFF542–0xFF7DE`), and all complement-checked safety RAM variables/flags.

Companion symbol table: [`03_l2_mon.tsv`](../symbols/03_l2_mon.tsv) (372 rows, 100% `high` confidence).
Reference sibling: Simtec 75 [`04_0a5.md`](../../../simtec75/re/notes/04_0a5.md) & [`37_level2_monitor.md`](../../../simtec75/re/notes/37_level2_monitor.md).

---

## 1. Modules & Protected ROM/Cal Regions

| Span | Role | Notes |
|---|---|---|
| `0x093F66–0x093FF4` | **L2 ROM-test region #0 (program)**: 14 map descriptors (`0x93F68–0x93FE8`) | Framed by `00 00` markers at `0x93F66` and `0x93FF4`; zero gaps |
| `0x094000–0x097388` | **L2 ROM-test region #1 (program)**: all **43 `mon_*` functions** (`094002–097387`) | Single Level-2 monitor module: debounce helpers, 12 plausibility/torque checks, core comparison, reaction eval, fault/NVRAM freeze reporter, init & 4-slot dispatcher |
| `0x09738A–0x09911C` | **L2 ROM-test region #2 (program)**: math/map library (`01_lib.md`, 131 funcs) | Covered by the same program word sum `0x90280` (`0xBA8CFC13`) |
| `0x0F3F00–0x0F3F62` | **L2 ROM-test cal region #0**: 98 B L2 scalar block | 15 debounce steps, 15 debounce limits, pedal/TPS/RPM/coolant/idle/IIR parameters, framed by `00 00` at `0xF3F00` and `0xF3F62` |
| `0x0FF542–0x0FF7DE` | **L2 ROM-test cal region #1**: 668 B L2 axes & map data | 24 axes (`0xFF544–0xFF5EC`), 14 descriptor maps + 3 L2 split maps (`0xFF6DF`, `0xFF71F`, `0xFF76E`) + **1 L1 soft-limiter offset map (`0xFF74E`, read by `0da866`)**, framed by `00 00` at `0xFF542` and `0xFF7DE` |

### Level-2 Additive ROM Test (`0e7f64` init / `0e8080` task `0x2E` via `0d2928`)
- Region table at `0x90280–0x902B7` (`02_sys.tsv`):
  - **Program** (seed `0xA5A5A5A5` at `0x90284`, 3 regions at `0x90290`): expected sum at `0x90280` = `0xBA8CFC13` (`7M51BBC` / `8U1LAB` / `7M51BGA`).
  - **Calibration** (seed `0xA5A5A5A5` at `0x9028A`, 2 regions at `0x902A8`): expected sum at `0xF3FFC` (`7M51BBC`/`AZB`/`BBB`/`7U1LBA` = `0xA610592D`, Morgan `8U1LAB` = `0xA610470A`).
- Runs 1 chunk every 40 ms (`0xE3C1` prescaler = 3; 466 B prog / 18 B cal per pass → 47 passes ≈ **1.88 s** per full cycle; every 10 ms on first cycle after reset code 8 or 10).
- Mismatch on either sum (unless `c_l2_cal_cks_bypass` `0xF22A0 == 0xA5`; stock is `0x00` in all 6 dumps) sets `0xFD98.14` and calls `0e7796(8)` → logs reset code 8 in `0xE7D6`, increments `0xE7D7`, executes **`SRST` up to 7 times**, then latches permanent **`0xFD9A.3`** (heavy reaction: all 4 injectors cut).

---

## 2. Architecture, Scheduling, Checks & Reactions

### 2.1 Scheduling, Flow Counters & Complement Storage
[`mon_task` (094998)](../decomp/094998.c) is called every **10 ms** from scheduler task `0x0F` (`0d2822`). It cycles through four slots (`v_mon_slot_idx 0xE28D = 0..3`), so **every check runs every 40 ms**:

| Slot | Flow counter | Functions (in execution order) | Alive bit |
|---|---|---|---|
| every 10 ms | `0xE3C3` (expect `3`) | dispatcher epilogue | `0xFDBE.0` |
| 0 (40 ms) | `0xE3C4` (expect `0xD0`) | `mon_prep` (`095332`) → `mon_ped2_compare` (`094082`) → `mon_coolant_track` (`0960ce`) → `mon_rpm_check` (`095a22`) → `mon_idle_tq_check` (`096590`) | `0xFDBE.1` |
| 1 (40 ms) | `0xE3C5` (expect `0xD0`) | `mon_pedal_check` (`095c1e`) → `mon_load_plaus_check` (`09464e`) → `mon_min_tq_check` (`096eac`) → `mon_max_tq_check` (`096d64`) | `0xFDBE.2` |
| 2 (40 ms) | `0xE3C6` (expect `0xD0`) | `mon_limp_rpm_check` (`09597e`) → `mon_ext_tq_check` (`09414a`) → `mon_cruise_check` (`0942e6`) → `mon_loss_tq_check` (`096c1c`) | `0xFDBE.3` |
| 3 (40 ms) | `0xE3C7` (expect `0xD0`) | `mon_tq_actual` (`0961b0`) → `mon_perm_tq` (`0970d2`) → `mon_tq_cmp_check` (`096366`) → `mon_reaction_eval` (`094456`) → `mon_fault_report` (`094b90`) (+ `0xE3C9`/`0xE3CA` → `.6`/`.7`) | `0xFDBE.4` |

Every monitored byte/word and bit-flag has a bitwise complement mirror (bit mirrors live in `0xFDEE` and `0xFDF0`, plus `0xFD2C.12`). Any complement mismatch or invalid slot sets **`0xFD9A.7`** / clears **`0xFDF0.14`**, which the WDM task (`0e6ffc`) reports as error 9 → `SRST` up to 7 times → permanent heavy reaction `0xFD9A.3`.

### 2.2 All 14 Monitored Checks, Debounce Timings & Reactions

All checks use [`mon_cnt_inc` (094002)](../decomp/094002.c) (`+step`, clamp `limit`) / [`mon_cnt_dec` (094046)](../decomp/094046.c) (`-1` to `0`). Standard debounce is `1 / 12` = **480 ms** at 40 ms rate.

| Fault bit (~mirror) | Sub-code / DTC | Check (`func`) | Monitor computation & bound | Debounce | Reaction |
|---|---|---|---|---|---|
| `0xFD18.14` (`0xFDEE.0`) | sub 1 / `0x23` | Pedal-2 WDM compare (`094082`) | `\|0xE3D0 - 0xE3CE\| > 0xF3F5B` (`14`) | `1 / 12` (480 ms) | **light** |
| `0xFD5C.4` (`0xFDF0.0`) | sub 2 / `0x23` | RPM plausibility (`095a22`) | `round(937500 / 0xD17A)` vs `0xE2C0`, tol `> 0xF3F3D` (`19` = **608 rpm**; `> 33` if `0xD17A=0xFFFF`) | `1 / 12` (480 ms) | **light** |
| `0xFD84.5` (`0xFDF0.6`) | sub 3 / `0x23` | Idle P/D torque (`096590`) | `max(0xCB26, 0xCB28)` vs `0x93F9C(err) * 0x93FA4(ECT) / 2` + ramp-out (`0xF3F51/52/2E`) / off-idle cap `0xF3F56*32` (`928`) | `1 / 12` (480 ms) | **light** |
| `0xFD84.6` (`0xFDF0.8`) | sub 4 / `0x23` | Idle I torque (`096590`) | `0xCB24` vs ramp-out (`0xF3F4F/2C/57`), idle max `0xF3F50*32` (`928`), off-idle cap `0xF3F54` (`640`), floor `0xF3F57*32` (`224`) | `1 / 12` (480 ms) | **light** |
| `0xFD84.10` (`0xFDF0.11`) | sub 5 / `0x23` | Loss torque (`096c1c`) | `v_tq_loss 0xD376 < ~(m_mon_loss_tq_max(0x93FAC)[rpm,ECT] << 6)` (`41..94` mon units) | `1 / 12` (480 ms) | **light** |
| `0xFD84.12` (`0xFDF0.13`) | sub 6 / `0x23` | Min torque / anti-stall (`096eac`) | `v_tq_min 0xD3A2 > max((0x93FC0(err)+at)*64 + 0xD42A, 0x93FD0 + 0xD440)` (+`0x7FFF` < `1248 rpm` while `!0xFD82.1`) | `1 / 12` (480 ms) | **light** |
| `0xFD84.11` (`0xFDF0.12`) | sub 7 / `0x23` | Max torque (`096d64`) | `v_tq_max 0xD398 > m_mon_tq_max_curve(0x93FB8)[rpm] << 6` (`82..108` mon units) | `1 / 12` (480 ms) | **light** |
| `0xFD64.13` (`0xFDF0.1`) | sub 8 / `0x23` | Dual APP static + dynamic (`095c1e`) | `APP1=(0xD206-6555)*534>>16`, `APP2=(0xC94C-104)*134>>8`; `>512 rpm`: `\|PT1(d1-d2)\|>21` or `\|APP1-APP2\|>max(d1,d2)+17`; degraded clamp `128` (50%) or `0` on brake | `1 / 12` (480 ms) | **light** |
| `0xFD52.3` (`0xFDEE.8`) | sub 9 / `0x23` | TPS1/TPS2 diff (`09464e`) | `\|TPS1 - TPS2\| > 0xF3F5D` (**17** in BBC, **37** in BGA) at all rpm `> 0xF3F43` (`0`) | `1 / 12` (480 ms) | **light** |
| `0xFD52.2` (`0xFDEE.7`) | sub 10 / `0x23` | Load plausibility (`09464e`) | `0xD047 < PT1(m_mon_load_model(0xFF6DF)*m_mon_density(0x93F68), k=0.190) - m_mon_load_tol(0xFF71F)` above `800 rpm` | `1 / 12` (480 ms) | **light** |
| `0xFD22.0` (`0xFDEE.1`) | sub 11 / `0x23` | AT ext torque req (`09414a`) | Gated by `0xFDF4.3` (AT); checks `0xD462==0xD45E`, alive `0xE09D==1`, `ubatt<=10.4 V` or `!0xFDF4.8`, `!0xFD84.13` | `0 / 12` (**disabled on manual**) | zeros `0xE095` (no limp) |
| `0xFD2C.11` (`0xFD2C.12`) | sub 12 / `0x23` | Cruise demand (`0942e6`) | Gated by `0xFD88.5`; checks switches, `ubatt>=10.3 V`, `gear>=3`; holds `0xF3F47` (`15` = 600 ms) after exit | `1 / 5` (**200 ms**) | zeros `0xE0F2` (no limp) |
| `0xFD84.4` (`0xFDF0.5`) | DTC **`0x24`** | **Core torque check** (`096366`) | `sat(actual 0xE350 - perm_hi 0xD46B) > m_mon_tq_tol(0xFF76E)[rpm, perm]` (`25`, or `20` at `perm<=12 & rpm>=1312`) | `1 / 12` (480 ms) | **light** |
| `0xFD5C.3` (`0xFDEE.15`) | DTC **`0x25`** | Limp-home RPM verify (`09597e`) | When `0xFD58.14` (limp req) & `rpm > 0xF3F3F` (**2688 rpm**) & `(0xF54A & 0xF) != 0` (any inj active) | `1 / 12` (480 ms) | **heavy** (+`0xFD9A.8`, NVRAM `0xE7B8=0xA5`) |

- **Light reaction (`0xFD34.10`)**: sets `0xFD58.14` (limp RPM required), caps rev limit `0xE7E0` in `0cd7e6` to **`0xF3F3F << 5 = 2688 rpm`**, disables cruise (`0bbe6a`), forces throttle limp (`0ccee4`).
- **Heavy reaction (`0xFD34.11`)**: triggered by `0xFD5C.3` (limp RPM check failed), `0xFD9A.3` (WDM comm lost / 7 resets), or `0xFD9A.4` (WDM fault). Read by `0b7c06` → **all four injectors cut**.
- **WDM reset DTCs** (in `0950b8` / `095332`): `0x35` when reset count `0xE7D7` or `0xE3CD >= 2`, `0x29` when `>= 8`.

---

## 3. Per-Function Table (`0x094002–0x097388`, 43 Functions)

| Addr | Name | Size | Slot / Rate | Description | S75 Counterpart |
|---|---|---:|---|---|---|
| `094002` | `mon_cnt_inc` | 68 B | helper | Complement-checked byte debounce `+= R14`, clamp `R15`, `PSW.USR0` = limit | `0a4f16` `mon_cnt_inc` |
| `094046` | `mon_cnt_dec` | 46 B | helper | Complement-checked byte debounce `-= 1` down to 0 | `0a4f50` `mon_cnt_dec` |
| `094074` | `mon_ped2_init` | 14 B | init | Clears `0xFD18.14` (~`0xFDEE.0`) and `0xE022` (~`0xE023`) | `0a4f7a` `mon_qa_seq_init` |
| `094082` | `mon_ped2_compare` | 126 B | 0 / 40 ms | `\|0xE3D0 - 0xE3CE\| > 0xF3F5B` (`14`) → `0xFD18.14` (sub 1) | `0a4f88` `mon_ped2_compare` |
| `094100` | `mon_ext_tq_init` | 74 B | init | Clears `0xFD22.0`, `0xE095–0xE097` and complements | `0a5968` `mon_ext_tq_init` |
| `09414a` | `mon_ext_tq_check` | 338 B | 2 / 40 ms | AT (`0xFDF4.3`) ext torque increase check (`0xD462==0xD45E`, `0xE09D==1`, `ubatt`) | `0a5a72` `mon_ext_tq_check` |
| `09429c` | `mon_cruise_init` | 74 B | init | Clears `0xFD2C.11` (~`.12`), `0xE0F2–0xE0F4` and complements | `0a5fa0` `mon_cruise_init` |
| `0942e6` | `mon_cruise_check` | 306 B | 2 / 40 ms | Cruise demand `0xE4A8>>8` → `0xE0F2` (`ubatt>=10.3 V`, `gear>=3`, 600 ms hold) | `0a605e` `mon_cruise_check` |
| `094418` | `mon_reaction_init` | 62 B | init | Clears `0xFD34.9–.12` and `0xFD9A.8` (~`0xFDEE.2–.6`) | `0a5002` `mon_reaction_init` |
| `094456` | `mon_reaction_eval` | 338 B | 3 / 40 ms | OR of 12 faults + WDM `0xFD9A.3/.4` → light (`0xFD34.10`) / heavy (`0xFD34.11`) | `0a5040` `mon_reaction_eval` |
| `0945a8` | `mon_load_plaus_init` | 166 B | init | Clears `0xFD52.2/.3`, `0xE474`, `0xE25E–0xE263` and complements | `0a517e` `mon_load_plaus_init` |
| `09464e` | `mon_load_plaus_check` | 764 B | 1 / 40 ms | TPS1/2 diff (`0xF3F5D`, fallback `0xF3F5C`) + min-load model (`0xFF6DF*0x93F68`) | `0a51e8` `mon_load_plaus_check` |
| `09494a` | `mon_init` | 78 B | boot / DTC | Calls all 19 `mon_*_init` routines (`0dd90c` / `0ddb62`) | `0a63fe` `mon_init` |
| `094998` | `mon_task` | 262 B | task `0x0F` | 10 ms 4-slot dispatcher, flow checks `0xE3C3–0xE3CA`, alive bits `0xFDBE` | `0a644c` `mon_task` |
| `094a9e` | `mon_freeze_init` | 82 B | init | Clears `0xE2A5–0xE2A8`, seeds `0xE2A9–0xE2AB`; reports DTC `0x25` if `0xE7B8==0xA5` | `0a656a` `mon_freeze_init` |
| `094af0` | `mon_freeze_nvram_clear` | 72 B | clear | Clears 5 complement-checked NVRAM freeze bytes `0xE7B4–0xE7B8` (~`0xE7B9–0xE7BD`) | *(SIM29 extra)* |
| `094b38` | `mon_freeze_nvram_check` | 88 B | boot | Verifies complement integrity of `0xE7B4–0xE7B8` vs `0xE7B9–0xE7BD` | *(SIM29 extra)* |
| `094b90` | `mon_fault_report` | 1320 B | 3 / 40 ms | Encodes sub-codes `1..12` + freeze → DTC `0x23`; `0xFD84.4` → `0x24`; `0xFD5C.3` → `0x25` + NVRAM | `0a657c` `mon_fault_report` |
| `0950b8` | `mon_prep_init` | 634 B | init | Clears `0xFD58/5A`, `0xD188/8A`, ign copies, `0xE2B4`, `0xD18C`, `0xE2B9`; WDM DTCs `0x29/0x35` | `0a6856` `mon_prep_init` |
| `095332` | `mon_prep` | 1568 B | 0 / 40 ms | Enable flags `0xFD58/5A`, `0xD188=0xE095<<6`, per-cyl ign `~0xE2AC..AF`, `0xD18C`, `0xE2B4`, WDM DTCs | `0a6a92` `mon_prep` |
| `09595c` | `mon_limp_rpm_init` | 34 B | init | Clears `0xFD5C.3` (~`0xFDEE.15`) and `0xE2CC` (~`0xE2CD`) | `0a543e` `mon_limp_rpm_init` |
| `09597e` | `mon_limp_rpm_check` | 110 B | 2 / 40 ms | Verifies all injectors cut above `2688 rpm` (`0xF3F3F`) when `0xFD58.14` set | `0a5460` `mon_limp_rpm_check` |
| `0959ec` | `mon_rpm_init` | 54 B | init | Clears `0xFD5C.4`, `0xE2CE`, `0xE2CF` and complements | `0a54d0` `mon_rpm_init` |
| `095a22` | `mon_rpm_check` | 294 B | 0 / 40 ms | Independent tooth-period RPM `round(937500/0xD17A)` vs `0xE2C0`, tol `608 rpm` | `0a5506` `mon_rpm_check` |
| `095b48` | `mon_pedal_init` | 214 B | init | Clears `0xFD64.13–.15`, `0xFD66.0`, `0xE2E1–0xE2E7`, `0xD244/46` and complements | `0a55f2` `mon_pedal_init` |
| `095c1e` | `mon_pedal_check` | 1142 B | 1 / 40 ms | Rescales APP1 (`0xD206`) & APP2 (`0xC94C`); static + dynamic PT1 check; clamp `50%` | `0a560c` `mon_pedal_check` |
| `096094` | `mon_err_init` | 6 B | init | Clears `0xFD9A.7` and sets `0xFDF0.14` | `0a54ca` `mon_err_init` |
| `09609a` | `mon_coolant_init` | 52 B | init | Seeds `0xE305 = 0xE30E` (~`0xE307`), clears timer `0xE306` | `0a57da` `mon_coolant_init` |
| `0960ce` | `mon_coolant_track` | 204 B | 0 / 40 ms | Rate-limited coolant copy (`9.75 °C / 1.0 s`) + substitute `0xE7C4` | `0a580a` `mon_coolant_track` |
| `09619a` | `mon_tq_actual_init` | 22 B | init | Clears `0xE350` (~`0xE351`) | `0a7534` `mon_tq_actual_init` |
| `0961b0` | `mon_tq_actual` | 384 B | 3 / 40 ms | `m_mon_tq_from_load(0x93F74) * ign_eff(0x93F8C) * cyl_fac` → `0xE350` | `0a755e` `mon_tq_actual` |
| `096330` | `mon_tq_cmp_init` | 54 B | init | Clears `0xFD84.4`, `0xE35F`, `0xE360` and complements | `0a58b4` `mon_tq_cmp_init` |
| `096366` | `mon_tq_cmp_check` | 222 B | 3 / 40 ms | Core check: `sat(0xE350 - 0xD46B) > m_mon_tq_tol(0xFF76E)` → `0xFD84.4` (DTC `0x24`) | `0a58c2` `mon_tq_cmp_check` |
| `096444` | `mon_idle_tq_init` | 332 B | init | Seeds `0xE364=0x80`, clears `0xFD84.5–.9`, `0xE365–0xE36A`, `0xD428–0xD43E` | `0a7772` `mon_idle_tq_init` |
| `096590` | `mon_idle_tq_check` | 1602 B | 0 / 40 ms | Caps idle target via `0x93F94`; bounds idle P/D (`0xCB26/28`) and I (`0xCB24`) | `0a78ca` `mon_idle_tq_check` |
| `096bd2` | `mon_loss_tq_init` | 74 B | init | Clears `0xFD84.10`, `0xD440`, `0xE372–0xE373` and complements | `0a7e68` `mon_loss_tq_init` |
| `096c1c` | `mon_loss_tq_check` | 254 B | 2 / 40 ms | Copies `0xD376` → `0xD440`; checks `0xD376 >= ~(0x93FAC(rpm,ECT) << 6)` | `0a7ed8` `mon_loss_tq_check` |
| `096d1a` | `mon_max_tq_init` | 74 B | init | Clears `0xFD84.11`, `0xD444`, `0xD446`, `0xE376` and complements | `0a8172` `mon_max_tq_init` |
| `096d64` | `mon_max_tq_check` | 234 B | 1 / 40 ms | Copies `0xD398` → `0xD444`; checks `0xD398 <= 0x93FB8(rpm) << 6` | `0a81a8` `mon_max_tq_check` |
| `096e4e` | `mon_min_tq_init` | 94 B | init | Clears `0xFD84.12`, `0xD44C/4E/50`, `0xE378` and complements | `0a8260` `mon_min_tq_init` |
| `096eac` | `mon_min_tq_check` | 460 B | 1 / 40 ms | Anti-stall/min-tq bound from `0x93FC0`/`0x93FC8`/`0x93FD0` + `0xD42A`/`0xD440` | `0a82d2` `mon_min_tq_check` |
| `097078` | `mon_perm_tq_init` | 90 B | init | Clears `0xD46A`, `0xE37B`, `0xE37D`, seeds hold `0xE37C = 0xF3F4A` (`7`) | `0a85da` `mon_perm_tq_init` |
| `0970d2` | `mon_perm_tq` | 694 B | 3 / 40 ms | Speed-blended L2 pedal maps (`0x93FDC`/`0x93FE8`) + 8-pass hold + 2-tap IIR (`τ=1.31 s`) | `0a8634` `mon_perm_tq` |

---

## 4. Key Dumped L2 Maps & Focus (`7M51BBC`) vs Morgan (`8U1LAB`) vs Simtec 75 (`SA58300A`)

### 4.1 L2 Pedal Ceiling Maps (`0x93FDC` Standstill & `0x93FE8` Moving) — **ONLY L2 Diff in Morgan 4/4!**
Unlike Simtec 75 (single L2 manual pedal map `0x7E75C`, no speed blend), SIM29 blends **`m_mon_pedal_low`** (`0x93FDC` / `0xFF61F`, standstill) and **`m_mon_pedal_high`** (`0x93FE8` / `0xFF65F`, moving) using speed `0xE2B4` (`> 5` ramps up by `+5/pass` toward moving, `< 6` drops fast by `-102/pass` toward standstill). Both maps share `rpm` axis `0xFF56C` (`[17, 26, 34, 53, 91, 116, 160, 203]` = `544..6496 rpm`) and `pedal` axis `0xFF5B1` (`128 = 100%` torque demand).

**Morgan 4/4 (`8U1LAB`) changed 107 bytes in `0xFF542–0xFF7DE` — 100% of them are in `0xFF5B1` (pedal axis) and `0xFF61F–0xFF69E` (`m_mon_pedal_low` + `m_mon_pedal_high`), and updated `0xF3FFC` (`0xA610592D → 0xA610470A`):**

**Focus `7M51BBC` `m_mon_pedal_high` (moving, `0xFF65F`, % = raw/1.28)** — axis `0xFF5B1 = [1, 8, 24, 33, 52, 82, 112, 141]` (`0.4% .. 55.3%` pedal!):

| RPM \ Pedal raw (%) | `1` (0.4%) | `8` (3.1%) | `24` (9.4%) | `33` (12.9%) | `52` (20.4%) | `82` (32.2%) | `112` (43.9%) | `141` (55.3%) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **544** | 2.3 | 29.7 | 78.9 | 89.8 | 99.2 | 100.0 | 100.0 | 100.0 |
| **832** | 0.8 | 13.3 | 55.5 | 71.9 | 86.7 | 97.7 | 100.0 | 100.0 |
| **1088** | 0.8 | 7.0 | 35.9 | 51.6 | 72.7 | 90.6 | 100.0 | 100.0 |
| **1696** | 0.8 | 8.6 | 28.1 | 43.0 | 62.5 | 88.3 | 100.0 | 100.8 |
| **2912** | 0.8 | 4.7 | 15.6 | 25.0 | 47.7 | 79.7 | 100.0 | 100.8 |
| **3712** | 0.0 | 3.1 | 10.9 | 18.0 | 35.9 | 70.3 | 96.1 | 103.1 |
| **5120** | 0.0 | 2.3 | 7.8 | 11.7 | 25.0 | 57.8 | 85.9 | 103.1 |
| **6496** | 0.0 | 1.6 | 7.0 | 10.2 | 21.1 | 50.8 | 82.0 | 103.1 |

*(Focus `m_mon_pedal_low` `0xFF61F` standstill gives much higher launch headroom at `1` (0.4%) pedal: `38.3%` @ 544 rpm, `24.2%` @ 832 rpm, `18.0%` @ 1088 rpm, `10.9%` @ 1696 rpm, `5.5%` @ 2912–6496 rpm.)*

**Morgan 4/4 `8U1LAB` `m_mon_pedal_high` (moving, `0xFF65F`, % = raw/1.28)** — axis `0xFF5B1 = [1, 6, 16, 31, 58, 101, 161, 244]` (`0.4% .. 95.7%` pedal!):

| RPM \ Pedal raw (%) | `1` (0.4%) | `6` (2.4%) | `16` (6.3%) | `31` (12.2%) | `58` (22.7%) | `101` (39.6%) | `161` (63.1%) | `244` (95.7%) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **544** | 1.6 | 18.0 | 53.9 | 74.2 | 89.8 | 99.2 | 103.1 | 103.1 |
| **832** | 0.8 | 10.2 | 32.0 | 50.0 | 71.1 | 91.4 | 103.1 | 103.1 |
| **1088** | 0.8 | 9.4 | 27.3 | 43.8 | 67.2 | 89.1 | 103.1 | 103.1 |
| **1696** | 0.8 | 7.0 | 16.4 | 28.9 | 52.3 | 82.0 | 100.8 | 103.1 |
| **2912** | 0.8 | 3.9 | 10.2 | 19.5 | 39.8 | 72.7 | 96.9 | 103.1 |
| **3712** | 0.8 | 3.9 | 10.2 | 15.6 | 35.2 | 68.0 | 93.8 | 103.1 |
| **5120** | 0.0 | 2.3 | 7.0 | 10.9 | 24.2 | 56.2 | 85.9 | 103.1 |
| **6496** | 0.0 | 2.3 | 6.2 | 10.2 | 21.9 | 51.6 | 82.8 | 103.1 |

**Key contrast:** Focus saturates its L2 pedal ceiling at `55%` pedal (just like Simtec 75 `0x7E75C` which reaches 100% by `45%` pedal), whereas Morgan 4/4 stretches the entire L2 pedal axis out to `95.7%` pedal for progressive sports-car modulation.

### 4.2 Idle-Target Cap, Torque Tolerance, Anti-Stall, Fall Filter & Limp RPM — Side-by-Side Comparison

| Feature | Focus (`7M51BBC`) & Morgan (`8U1LAB`) | Simtec 75 (`SA58300A`) |
|---|---|---|
| **L2 Idle-Target Cap** (`0x93F94` / `0xFF721`) | Coolant-dependent: **`1280 rpm`** (≤20 °C) → `1248` (30 °C) → **`1088 rpm`** (≥60 °C) (`[40,40,39,34,34]`) | Flat **`1216 rpm`** (`38 × 32`) at all coolant temps (`0x7E8E2`) |
| **Core Torque Tolerance** (`0xFF76E`) | **`25`** mon units everywhere, tightening to **`20`** at `perm ≤ 12` & `rpm ≥ 1312` (`[40,41,94,125]` × `[12,13,25,75]`) | **`25`** mid-range, loosening to **`100/75`** at `≤ 704 rpm` and **`75`** at `perm ≥ 100` (`0x73ACE`) |
| **L1 Soft-Limiter Offset** (`0xFF74E`, inside L2 sum!) | Read by `0da866` (`+2560` @ `perm≤12`, `+1600` @ `≤1280 rpm`, **`+1120` = `17.5` mon units** @ `≥1312 rpm`) — clamps main torque 7.5 mon units *before* L2 hard trip | Not present inside L2 cal block |
| **Permitted-Torque Fall Filter** (`0970d2`) | Hold `0xF3F4A = 7` (+1 from `b0=0` = **320 ms**), 2-tap IIR `b1 = 492, a1 = -15892` → **`τ = 1,312 ms` (1.31 s!)** | Hold `0x73A45 = 7` (**320 ms**), 2-tap IIR `b1 = 2671, a1 = -13713` → **`τ = 224.8 ms`** (5.8× faster!) |
| **Anti-Stall / Min-Torque Bound** (`096eac`) | Direct idle-error table **`0x93FC0` (`[128,132,140,145]` → `[6, 27, 106, 232]` mon units)** + idle I `0xD42A`; `0x93FC8` (AT) & `0x93FD0` (min comb) all 0; open below **`1248 rpm`** (`0xF3F42`) only while `!0xFD82.1` | Full duplicated `tq_antistall_floor` PT1 (`0x73A23`), ratio map (`0x90A36`), min-comb (`0x90A46`), `+1600` margin (`0x73A88`); open `< 832 rpm` while `!0xFD6C.0` |
| **L2 Max-Torque Curve** (`0x93FB8` / `0xFF743`) | `[82, 100, 106, 108, 107, 100]` mon units (`544..6496 rpm`); `v_tq_max` checked directly without adding loss | `[105, 113, 124, 130, 139, 134, 127]` mon units (`32..6500 rpm`) `+ v_mon_loss_tq` (`0x90A2E`) |
| **L2 Limp-Home RPM Cap** (`0xF3F3F`) | **`2688 rpm`** (`84 × 32`) — single scalar for both light-reaction rev cap (`0cd7e6`) AND heavy-reaction verify (`09597e`) | **`1504 rpm`** (`0x73A2E=47`) light-reaction limit + **`1760 rpm`** (`0x73A2F=55`) heavy verify |
| **L2 RPM Plausibility Tol** (`0xF3F3D`) | **`608 rpm`** (`19 × 32`); tooth factor `937500 / 0xD17A` (36-1 crank) | **`352 rpm`** (`11 × 32`); tooth factor `703125 / 0xF744` (60-2 crank) |
| **Degraded Pedal Clamp** (`0xF3F44`) | **`128` (50.2%)**; dual static + dynamic rate-of-change APP check | **`172` (67.5%)**; static map `0x7E8E7` only |

---

## 5. Deep Dive: `0xF3F5C` / `0xF3F5D` and the `7M51BGA` L2 Checksum Anomaly

Comparing `7M51BBC` (Focus MY2008, `MASK F19J00`, 2008-03-17) against `7M51BGA` (Focus MY2008.25, `MASK F19K00`, 2008-05-23):
1. **What `0xF3F5C` (`BBC=0x11F0`, `BGA=0x25F0`) actually is:** Two adjacent `u8` scalars read by [`mon_load_plaus_check` (09464e)](../decomp/09464e.c):
   - **`0xF3F5C` (`c_mon_tps_fallback`)** = `0xF0` (`240`) in **all 6 dumps** (`094766: movbz r14, 0x3f5c`) — substitute TPS angle passed to `m_mon_load_model` when both TPS1 & TPS2 fault bits (`0xFD7C.12` and `0xFD7C.11`) are set.
   - **`0xF3F5D` (`c_mon_tps_diff_tol`)** = **`0x11` (`17`)** in `7M51AZB/BBB/BBC`, `7U1LBA`, `8U1LAB`, widened to **`0x25` (`37`)** in **`7M51BGA`** (`0947f4: cmpb RL4, 0x3f5d`) — the `|TPS1 - TPS2|` plausibility threshold. Notably, the only code change in `7M51BGA` (`0x9B864`: `0xBB80 → 0x5DC0`, `0xE6FDC`: `0xBB7F → 0x5DBF`) **doubles the throttle H-bridge PWM frequency** (period 48000 → 24000 ticks), and `0xF3F5D` was widened alongside that throttle-control update.
2. **Why `0xF3FFC` stayed `0xA610592D` in `7M51BGA` (Disassembly Proof):**
   - Exact instruction-level simulation of `0e7f64` + `0e8080` + `0e827e` over `0x902A8` (`0xF3F00..0xF3F62`, 49 LE16 words) + `0x902B0` (`0xFF542..0xFF7DE`, 334 LE16 words) proves **`0xF3F5C..0xF3F5D` IS word #46 of region #0 and IS unconditionally summed** (`rem = 8` on chunk 6 → sums `0xF3F5A`, `0xF3F5C`, `0xF3F5E`, `0xF3F60`).
   - All 5 other factory dumps match `0xF3FFC` to the single bit (`7M51AZB/BBB/BBC/7U1LBA = 0xA610592D`, Morgan `8U1LAB = 0xA610470A` after 107 L2 pedal byte edits).
   - In **`7M51BGA.PHF`** (whose Ford PHF `FILE CHECKSUM> 0x407E` and main cal checksum `0xFF7F0` are both valid and updated, proving the file was not corrupted in transit), `0x0E8080`, `0x0E7F64`, `0x90280–0x902B7`, and task `0x2E` (`0d2928`, queued unconditionally every 10 ms by `0993ac`) are **bit-for-bit identical to `7M51BBC`**, and the bypass byte `0xF22A0` is **`0x00` (not `0xA5`)**.
   - Therefore **`7M51BGA` has a genuine un-recomputed L2 calibration checksum at `0xF3FFC`**: `0e8080` computes **`0xA6106D2D`** vs stored **`0xA610592D`** (exact `+0x1400` from `0x11F0 → 0x25F0`), which fails the check at `0e81fc`, misses `0xF22A0 == 0xA5` at `0e8206`, and invokes `0e7796(8)` → 7× `SRST` → permanent injector cut `0xFD9A.3` ~1.88 s after key-on! Siemens/Ford's build pipeline updated the main calibration checksum (`0xFF7F0`) and `.PHF` file checksum (`0x407E`) for the initial `-BGA` revision without re-running the L2 checksum tool on `0xF3FFC` (likely why `7M51-12A650-BGA` was rapidly superseded by `-BGB`/`-BGC`/`-BGD`).

---

## 6. Safety & Driveability Takeaways for SIM29 Tuning

- **Two checksums must be maintained:** Any edit inside `0xF3F00–0xF3F62` or `0xFF542–0xFF7DE` (including the L1 soft-limiter `0xFF74E`!) requires updating **`0xF3FFC`** (`(0xA5A5A5A5 + Σ LE16(0xF3F00..0xF3F60) + Σ LE16(0xFF542..0xFF7DC)) & 0xFFFFFFFF`), in addition to the main calibration checksum at `0xFF7F0`.
- **Huge tip-out damping headroom:** With `τ = 1.31 s` (`0xF3F34=492, 0xF3F36=-15892`) plus 320 ms dead hold (`0xF3F4A=7`), SIM29 tolerates much slower tip-out / dashpot ramps than Simtec 75 (`τ = 0.225 s`) before `mon_tq_cmp_check` (`096366`) or the L1 soft-limiter (`0da866`) intervenes.
- **Pedal tuning:** Focus's L2 moving pedal map `0xFF65F` hits 100% by `55%` pedal (`0xFF5B1` max = `141`), leaving plenty of room for linearizing/softening pedal response (as Morgan 4/4 `8U1LAB` did by stretching `0xFF5B1` to `244` and updating `0xF3FFC`).
- **Warm idle target ceiling is tighter than Simtec 75:** `m_mon_idle_target_max` (`0xFF721`) drops to **`1088 rpm`** at ≥60 °C (vs Simtec 75's flat `1216 rpm`). Raising warm idle target above `1088 rpm` without raising `0xFF721` (and `0xF3FFC`) will skew `v_mon_idle_err 0xE364` and risk `mon_idle_tq_check` (`096590`) / `mon_min_tq_check` (`096eac`).
- **Zero open questions** within `0x094000–0x097389`; all 43 functions, 14 descriptors, 98 scalar bytes, and 668 map/axis bytes are 100% verified against disassembly.
