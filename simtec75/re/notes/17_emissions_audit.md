# 17: Is there a defeat device? Emissions audit of O758301C + SA58300A

2026-12-17. Question: does this ECU have a hidden second profile, test detection, or conditions that point to
emissions cheating? Method: static reading of the decompiled program (checked in the disassembly where it matters),
the calibration values of all ten GlobalTIS files, and the existing drive logs. Nothing was sent to the car.

## Verdict

- **No test-bench detection and no hidden second engine map were found.** Nothing recognises a dyno or a test cycle.
- **The cold-start catalyst mode only exists inside a narrow start-temperature window (17.25 to below 39.75 °C)** that
  contains the 20-30 °C soak of the official test. At 16 °C it is completely off. This is the same kind of design as the
  diesel "thermal window", and the strongest finding here.
- **Catalyst heating depends on the odometer**: off up to 4,992 km, full from 75,008 km. It gets *cleaner* with age, which
  looks like compensation for catalyst ageing. A new or lightly run-in car gets none.
- **A dormant feature** can hold off protective enrichment by time and speed. It is switched off in all ten calibrations.

The code shows conditions, not intent. Nothing here measures how much the tailpipe emissions change.

## 1. Inputs a test detector would need

| Input | In this ECU |
|---|---|
| Steering angle | Not received. No handler decodes it. CAN1 RX: `0x150` TCM, `0x382` TCM, `0x380`/`0x381` body (A/C request, ambient temperature, fuel level, Sport), `0x518`, `0x488` immobiliser, diagnostics. CAN2 RX: `0x140`, `0x280`, `0x383`, `0x290` (ESP torque, wheel speed, ESP status, wheel pulses) plus CCP |
| Driven vs undriven wheels | Not compared. `0b293e` takes the **first valid** wheel from the order list `0x75207`; the pulses (`0b29d0`) only feed distance |
| Yaw, lateral acceleration, bonnet switch | Not received |
| Distance in this trip | None reaches an actuator. Distance feeds the odometer, MIL distance and oil life |
| Time since start (`0xE742`) | 12 users. Besides catalyst heating (§2) and the purge delay (§4) they are start-up delays and diagnostics. No timer near 1,180 s, 780 s or 400 s drives an actuator; the long ones are diagnostic (600 s coolant plausibility, 100 s misfire recovery) |
| Diagnostic session / tester present | `0xFD2A.1` only affects fault reporting and the coil diagnosis. `0d54d4` results go to the MIL, CAN and DPIDs, not to fuel, spark or cams. `$AE` controls are explicit actuator tests |
| Barometric pressure / altitude | Only physical corrections and OBD limits. `0aef42` could cancel the cold-start mode on low brake vacuum, but its offset `0x708E4` = +32767, so it never does |
| Ambient temperature (`0xCB44`) | Idle floors, A/C, temperature models, diagnostics. No fuel, spark or cam switch |
| Vehicle speed (`0xCBC6`) | 26 readers: driver demand, idle, gear, cruise, brakes, diagnostics. The emission-related ones: fuel cut inhibited when the catalyst model is > 880 °C at speed (catalyst protection), thermostat 90 °C target above 160 km/h, the dormant hold-off (§3) |

**Sport** (`0xFD32.14`) is the only selectable second profile. It reaches the pedal maps, load-change damping and anti-jerk. It
does not select other lambda, spark or cam maps.

## 2. Cold-start catalyst mode (`0xFDC4.0`, `.12`, `.13`)

Armed once, in `eng_state_machine` `0d997c` when the engine reaches run-up speed.

Duration = **step table** `0x78356` / `0x7840E` (`lib_split1d_step_u16`: no interpolation) over start coolant, axis `0x70D40` / `0x70D27`:

| Start coolant °C | -15.75 | -9.75 | 0 | **17.25** | **30** | 39.75 | 45 | 50.25 |
|---|---|---|---|---|---|---|---|---|
| Duration, s | 0 | 0 | 0 | **100** | **100** | 0 | 0 | 0 |

So 17.25 °C gives 100 s and 16.5 °C gives nothing. While it is on:

| Action | Where | SA58300A |
|---|---|---|
| Leaner mixture | `0d655a` -> `0xE6EC`, maps `0x733F5` (part load), `0x736EB` (idle), weight `0xCBE3` (coolant: 0 at ≤ 9.8 °C, full 17.25-35 °C, 0 at 45 °C) | up to -12.5 % part load, -5.5 % idle. Subtracted from the after-start enrichment factor, so it is not the final lambda. Ends early when closed-loop lambda starts (`0da456` clears `.12`) |
| Idle raised | `0c7eb8`, map `0x91F5A` | +50 rpm until the first pedal press |
| Spark retard with air reserve | `0d2ae2`, see below | up to 793 units at idle (about 25 Nm at 1/32 Nm), 128 off idle |
| Knock adaptation paused | `0c1de4` | protection stays on |
| Cam offsets | `0c0ec2` | supported, all 0 |

Spark-retard heating = `rpm x torque map` x `time x start-coolant map` x `odometer map`:

- Start coolant (`0x9251C`): 0 at ≤ 10 °C, full at 20-40 °C, 0 at 70 °C, from about 5 s to 70 s.
- **A/C on (`0x92534`): all 0**, so no retard heating with the A/C running.
- **Odometer (`0x92540`)**, `0xE6A6:0xE6A8` in 1/8 km, `>> 8` = 32 km per step:

| km | 0 | 4,992 | 24,992 | 49,984 | 75,008 |
|---|---|---|---|---|---|
| Factor /256 | 0 | 0 | 92 (36 %) | 181 (71 %) | 255 (100 %) |

**It is an odometer.** `0d451c` counts it from wheel pulses and it is
stored three times in NVM. DPID `1A` in `traces/2026-12-07_ecu/revdrop2.log` reads `01FCC9` = **130,249 km**, with
207,564 operating minutes next to it (37.7 km/h average). It rises during the drives (130,242 -> 130,253). This car is
past 75,008 km, so it gets the full factor.

### Across the calibrations

| File | Window s (17.25 / 30 °C) | Odometer factor | Retard with A/C on |
|---|---|---|---|
| SA (this car), SD, VA, VD | 100 / 100 | 0, 0, 92, 181, 255 | none |
| VF (55567234) | 0 / 0, **mode disabled** | same table, unused | none |
| XA (Z16XER Euro 5) | 100 / 100 | 26, 96, 136, 166, 166 (0 to 56,000 km) | none |
| WA (Z18XER, O7583) | 130 / 130 | 255 at any mileage | yes |
| TD, TH, TM (Z18XER, O7581; tables at `0x78316`/`0x783CE`) | 130 / 130, same temperature axis | 255 at any mileage | none |

In TD/TH/TM the start-temperature map itself is narrower: full at 18-32.2 °C, 0 at 15 °C and 33.8 °C.

### How to read it

- *Suspicious:* the edges sit just outside the 20-30 °C test soak, the lower edge is a step rather than a fade, and
  typical European cold starts below 17 °C get none of it. The EU Court held a 15-33 °C window (diesel EGR, C-128/20) to be
  a defeat device in principle, under Regulation 715/2007. That ruling is about other cars and NOx control.
- *Innocent:* running lean and retarded on a colder engine risks misfire and stalling (more HC), and above 40 °C there is
  less need. Such limits are normal engineering; their closeness to the test range is what stands out.
- *Odometer:* a fresh catalyst lights off earlier, so this fits ageing compensation. Side effect: a test car with few
  kilometres runs without retard heating, which also saves fuel. The lean and idle parts do not depend on mileage.

## 3. Dormant enrichment hold-off (`fuel_comp_protect_enrich` `0d636c`)

Above about 970 °C modelled catalyst temperature the ECU enriches to protect it. `0xFD7C.1` can block that for a set time
(`0x70726`) above one speed (`0x7042A`), until a second speed (`0x7042B`) is exceeded. That would suit a drive cycle with a
known top speed. Enables `0x70464/0x704AC/0x704AD` = 0 and time = 0 in all seven O7583 files; the same at the shifted
addresses (`0x465/0x4AD/0x4AE`, `0x728`, `0x42B/0x42C`) in the three O7581 files. **It never runs.**

## 4. Checked and ordinary

- **Full-load enrichment** (`0d566e`, `0x736DB`): pedal ≥ 95.3 %, coolant ≥ 75 °C, no speed condition, no delay. +12..25 %.
- **Closed loop** starts as soon as the front O2 sensor is ready, at any temperature (`0x77BF2/BF8` = no minimum rise).
- **EVAP purge** (`0ab814-0acb40`): after 60 s (start < 20 °C) or 30 s, coolant ≥ 62 °C. The same on every drive.
- **Cam maps** change with coolant only (cold up to 50 °C, warm from 80 °C).
- **OBD monitors** have temperature, speed and altitude enable windows, which the OBD rules allow.

## 5. Names in this area

- `0xE6A6/E6A8`: odometer. `0x92540`, `0x9280E`, `0x92816` are odometer maps.
- `evap_*` at `0ab7c6-0acb40` is the **canister purge controller** (P0443 healed and checked, `$AE` purge duty override, PWM
  `0xF720`, flow subtracted from the fuel). The real catalyst heating is `0d2ae2`.
- `0xFDC4` is a mixed word. Bit 0 is the cold-start mode, so `0x7CFF4` is the cold-start idle raise; the clutch is bit 5.
- Timer tables are at `0x78356` / `0x7840E` (page `0x1E`).

## 6. Limits and a possible live check

Static analysis only; indirect accesses through pointers (lambda and cam objects) were followed by hand, not exhaustively. The
64 KB boot block was not audited here. To confirm on the car, compare a cold start at 18-30 °C coolant with one below 17 °C,
reading with `$23` (read-only): `0xCB57` start coolant, `0xFDC4`, `0xF632` timer, `0xE6EC` lean offset, `0xE61E` retard.
Prediction: below 17.25 °C `0xFDC4` bits 0/12/13 stay 0.

Sources for the legal context: [CJEU press release, C-128/20 etc.](https://curia.europa.eu/jcms/jcms/p1_3820019),
[judgment C-128/20](https://www.bailii.org/eu/cases/EUECJ/2022/C12820.html).
