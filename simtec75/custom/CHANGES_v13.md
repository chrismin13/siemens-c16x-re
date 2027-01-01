# Simtec 75 custom calibration v13

> **Built and simulated 2027-01-01; ready to flash.** Target: `O758301C` + `SA58300A`, 2007 Astra-H `Z16XER` manual, petrol (95 & 98 RON) and LPG.
> - **96 °C thermostat build (this car):** `out/SA58300A_custom_v13.dr`, SHA-256 `08e54624…`, CRC `0x658d`, L2 sum `0xa65b9823` ([DIFF_v13.md](DIFF_v13.md), `compare_v13.html`).
> - **Generic stock 105 °C thermostat build (any Z16XER):** `out/SA58300A_custom_v13_stock_tstat.dr`, SHA-256 `d04bf35f…`, CRC `0x4679` ([DIFF_v13_stock_tstat.md](DIFF_v13_stock_tstat.md), `compare_v13_stock_tstat.html`).
> - **Custom program `p3` companions:** `../program/out/SA58300A_v13_p3.dr` and `SA58300A_v13_stock_tstat_p3.dr` (leaving `v12` and `v12_p3` untouched).

**Surgical hot-IAT knock safety & GM 2010 Euro-4 factory-bugfix polish on top of `v12`.** Every pedal, ramp, idle, rolling-idle, VVT, cooling, cruise, A/C, alternator, and 95 RON base-spark setting from `v12` stays **byte-for-byte identical**.

## What changed vs `v12` (4 targeted edits)

| # | Item | `v12` | **`v13`** | Why |
|---|---|---|---|---|
| 1 | **Hot-IAT/ECT spark-retard load axis + opt-neg weight** (`0x743F0`, `0x76CBC`) | Stock `SA` axis `[26, 37, 48, 61, 68, 110]` with `VA` `0x765CC` data (shifted 1 column too high!) | **GM 2010 Euro-4 `VA58301A` matched trio** (`[13, 26, 37, 48, 61, 68]` + `0x765CC` + `0x76CBC`) | `v11`/`v12` copied `VA58301A`'s `0x765CC` weights onto `SA58300A`'s older load axis, zeroing hot-IAT retard up to load `26` and weakening load `37` by `4.2–5.4°` — matching the load-`37` knock logged on `2026-12-30_1836_v12` (`47.2 °C` peak IAT, `177` knock samples). Cold/positive maps `0x765FC`/`0x76CEC` are flat `128`, so cold timing is 100% untouched. |
| 2 | **Overrun fuel-cut ramp tags** (`0x71976`, `0x71980`, `0x71986`) | `0x4040`, `0x5089`, `0x306E` (legacy `SA` tags) | **`0x1040`, `0x3089`, `0x506E`** (tags `1, 3, 5`) | Aligns upper-nibble skip counts with `v9–v12`'s monotonic `0x7194A` masks so the exhaust/catalyst temp model (`0ce92a`) sees true skip fractions; physical low-byte injector masks (`0x40`, `0x89`, `0x6E`) are unchanged. |
| 3 | **Fast-fall fuel-cut rescue** (`0x70275`, `0x709ED`) | Stock `992 rpm` / `-512 rpm/s` | **GM 2010 Euro-4 `VA58301A`: `1,152 rpm` / `-608 rpm/s`** | Cancels/inhibits overrun fuel cut `160 rpm` sooner during rapid clutch-in RPM plunges without affecting gentle in-gear braking. |
| 4 | **Rear-O2 catalyst-aging trim cutoff** (`0x7011A`) | Stock `64` | **GM 2010 Euro-4 `VA58301A`: `24`** | Stops rear-O2 switching-delay trim learning sooner as a catalyst ages so degraded O2 storage cannot skew long-term fuel trims (same Euro-4 `Z16XER` family as `SA58300A`, not Euro 5 `XA58301A`). |
