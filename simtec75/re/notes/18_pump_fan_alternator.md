# 18: Fuel pump, radiator fan and alternator load

2026-12-17. Where the firmware handles these three and what the drive
recordings say. Symbols: `symbols/18_loads.tsv`. Static reading of
the code; what has been seen on the car is marked as such.

## Short answer

| Item | Where | Names |
|---|---|---|
| Fuel pump | `0d4e32` on, `0d4ecc` off, `0d4e5c` end of prime, called by the power-state hooks `0dfb04..0dfcbc` | `fuel_pump_*` (this is not the main relay) |
| Radiator fan switching | `0b623a` `cool_fan_ctrl`, `0b663c` `cool_fan_output` | `cool_fan_*` |
| Fan load on the engine | `0d3108` `tq_fan_load` | `tq_fan_load` |
| Alternator load on the engine | `0d28a8` `tq_alt_load` | `tq_alt_load` |
| Sum of the loads | `0affe6` `tq_load_sum` → `0xE4BC` → `tq_loss_calc` `0d35fe` | `tq_load_sum` |

## 1. Fuel pump

**Why this is the pump and not the main relay.** The functions drive pin P7.6 and command bit `0xFDE8.14`. The P0230 (fuel pump relay)
check `0da6cc` tests exactly that bit and that pin. The real main relay is the external latch `0xA000` bit 7 with
`0xFDCC.9`. It is set at ignition on (`0dfd7c`) and dropped at the end of the after-run (`0d4ef4`). Seen on the car in
`traces/2026-12-07_ecu/revdrop.log`: with the ignition on and the engine stopped the pump bit is 0 for the 49 s before
the start, and goes to 1 with the first crank movement.

**When the pump runs**

| Event | Pump | Code |
|---|---|---|
| ECU starts up | on for 3 s (the key-on prime) | `0dcd76`, timer `0xF674` |
| Prime time over, engine not turning | off | `0d4e5c` |
| First crank tooth | on | `0dfb04` |
| Crank pulses without sync | on, off 0.2 s after the last pulse | `0dfcbc`, timer `0xF63A` |
| Crank signal lost, or stall | off | `0dfbae`, `0dfbd8` |
| Ignition off with the engine running or cranking | off | `0dfc12`, `0dfb4c` |
| Ignition back on while the engine is still turning down | on | `0dfc80` |
| **Ignition back on during the after-run** | **stays off, no prime** | `0dfc92` |

**The prime belongs to the ECU start, not to the ignition switch.** After ignition off the ECU stays awake for the
after-run, then switches itself off. Ignition on before that moment returns to "engine stopped" without a restart, and
nothing there turns the pump on. The pump then waits for the starter to turn the engine.

After-run time (`0xE6DA`, set while the ignition is on) is the longest of:

- 10 s normally, 30 s with coolant below 9.75 °C, 60 s below 0 °C (map `0x925B4`);
- 10 s (cal `0x706FE`);
- 120 s when the oil is at least 130 °C, or the coolant at least 99.75 °C and the oil 120 °C, or the coolant at least
  110 °C (map `0x90E4C`).

So a normally warm engine gets 10 s. (The oil temperature is 1 °C per step with an offset of 40, see `10_0c9.md`.)

It is cut short when the oil is below 120 °C and the coolant below 102 °C. It can be extended to 120 s when the coolant is
above 99.75 °C and the intake air above 30 °C.

**Owner's complaint M3** ("going back to ignition on doesnt always run the fuel pump … have to completely take the key
out, wait a few seconds"): the missing prime explains the silent pump at ignition on. **It does not explain a no-start by
itself**, because the pump is switched on as soon as the engine turns. Remaining candidate, not proven: **pressure
already lost, and a weak pump while cranking.** Battery voltage was 7.4 V at the start of the crank in `revdrop.log`, so
the pump is slow then. A full ECU restart gives 3 s of pump at about 12 V before cranking. Needs the line to have lost its
pressure (feed/return line fault and weak battery, M2).

The owner's later detail (12-17: it was always cranking, and "could very slightly start but then immediately die") fits
the same thing: a little fuel left, then none. So does M2 (trouble cranking after sitting with the ignition on): the pump
stops after the 3 s prime and a leaking line then loses its pressure.

**The immobiliser is ruled out as long as the starter keeps turning.** On the Z16XER the starter relay coil is grounded by
the engine ECU itself (`P11400` K1_X125 pin 85 → `11403` → ECU pin 60, `P11774`). The starter task `0ce35c` neither starts
nor keeps cranking while the immobiliser lock is set (`0xCE0C.1`, set by `0b1430`, cleared only by a correct CIM answer).
If the CIM does not answer within 2 s (`0xF60A` → `0b13fa`) the lock cuts the engine **and** the starter. TIS2000
`si/ar/00301247.html` (Vectra-C) says the same: no starter with an incorrect key.

Ignition on during the last moment of the shutdown is ignored until the ECU restarts (`0xFD96.8`, state 4 in `097fb8`),
then it starts normally with a prime. That window looks short, so it does not explain a lasting no-start either.

Test: warm engine, ignition off, back on after 5 s, listen for the pump. Repeat after 30 s (3 minutes if it was very hot). Expected: silent, then
a 3 s hum. `ecu_log loads` shows the pump command and marks every change.

**Possible change, only if a firmware is built anyway (owner agreed to note it, 2026-12-17; not made).** Prime at every
ignition on: in `0dfc92` (ignition back on during the after-run) set `0xF674` = 3 and call `fuel_pump_on` (`0d4e32`), as
`sys_app_init` does. `0d4e5c` then still stops the pump after 3 s with the engine stopped; that limit must stay (crash or
burst line). This is a program change, not a calibration change. It hides the pressure loss and does not repair it: check
the fuel line for an outside leak first. It does not help when sitting with the ignition on for a long time (M2).
Not worth a flash by itself.

**Longer prime.** `0d4e5c` can add up to 7 s, one second at a time, with a lifetime limit of 200 s (`0xCBD5`, stored in
flash, 44 used on this car). It needs enough fuel in the tank and either a blank boot byte `0x3D00` or `0xFD6C.15`.
No code was found that sets that flag, so this looks like a factory first-fill function. All recordings show the
allowance untouched (7 left).

## 2. Radiator fan

`cool_fan_ctrl` runs every 100 ms and takes the highest of three requests, limited to 2 stages on this calibration
(`0xCBC1`, from cal `0x70830`):

| Request | Stage 1 on / off | Stage 2 on / off |
|---|---|---|
| Coolant (`0x90E2C` / `0x90E3C`) | 110.1 °C / below 108.6 °C | 111.9 °C / below 110.4 °C |
| A/C pressure, raw (`0x90E34` / `0x90E44`) | 65 / 50 | 105 / 90 |
| Coolant above the thermostat target (`0x90E64`) | target up to 99.75 °C: more than 6 °C above; target 105 °C: more than 2 °C above | more than 9 °C above; more than 7.5 °C above |

- The last request only counts above 80.25 °C and is limited by the engine-to-radiator temperature difference
  (`0x90E58`): with a large difference the radiator is already cooling, so the fan stays off.
- The A/C request needs the A/C on (`0xC741` = 1) or pressure above 140 raw. **It is refrigerant pressure, not a temperature.** Scale, estimated from the pressure at rest (24 raw at 8 °C outside, which is
  about 4 bar for R134a): about 6 raw per bar, so 65 ≈ 11 bar and 105 ≈ 17 bar.
- **Thermostat target (checked 2026-12-24 with the real code, `custom/v6_study/cooling.py`).** `c_thst_target_def` (105 °C) counts only while warming up and in standby. Warm and driving, the target comes from the maps
  by gear: 105 °C in easy driving, 90 °C when working hard (after about 15 s). 105 / 90 °C are the original thermostat's own numbers (TIS2000 `00501696`: start of opening thermal 105 °C, electrical 90 °C).
  **This car's thermostat opens at about 96 °C, so at a 105 °C target the ECU simply leaves its heater off (2.5 %, the minimum). That is right.** `c_thst_target_def` = 96 changes nothing once warm;
  `c_thst_target_vnorm` = 96 would heat the thermostat all the time (14 % at 96 °C, 97 % at 99 °C) to pull the coolant lower.
- No other function takes the target as the real temperature: it goes to the heater, the "above target" fan request and a diagnostic value. All other functions use the measured coolant.
- **Forced open works:** above 105.75 °C (v2 and later; stock 117.75) the heater is at 97 % within 3 s and the "above target" request asks for fan stage 2.
- **Recorded:** on the stock calibration the coolant reached 108 °C standing still with no coolant request for the fan (stock 110). Since v2: 101 °C at most in 21 recordings, stage 1 on at 99, off at 96 after about 40 s,
  stage 2 never seen (winter, 15 to 45 °C intake air). The fan with the A/C on is separate: 94 to 97 raw at idle with 27 °C outside gave stage 1 at 97 °C coolant (VAUX-COM logs 21 and 23), so a hotter day reaches 105 raw and
  stage 2 whatever the coolant does (E19).
- The stage changes by one step per second (cal `0x70309`).

## 3. What the ECU does about the load

`tq_load_sum` adds three load torques. `tq_loss_calc` puts the sum into the engine's loss torque, so a load makes the
ECU ask for more torque. Units are 1/32 Nm (medium confidence, see `11_tq.md`).

**Fan (`tq_fan_load`, every 100 ms).** A fixed value per stage: stage 1 = 124 units (3.9 Nm), stage 2 = 278 units
(8.7 Nm), applied within 100 to 200 ms after the stage changes. So the ECU does know about the fan.

- It follows the stage, so it starts after the relay is commanded, not before.
- It is the same at every engine speed and battery voltage.
- It has no extra amount for the current surge when the motor starts.

**Alternator (`tq_alt_load`, every 10 ms).** There is no alternator current or load signal. The ECU guesses from the
battery voltage, filtered over about 3.3 s:

| Filtered voltage | Load torque added |
|---|---|
| 13.49 V and above | 0 |
| 13.25 V | 2.0 Nm |
| 12.85 V | 5.0 Nm |
| 12.35 V | 6.0 Nm |
| 11.85 V and below | 0 |

It is 0 in the first 3 s after the start. In the recordings the voltage with the engine running sits at 13.6 to 14.1 V,
so this amount is normally **zero**. In `revdrop2.log` it was below 13.45 V for 4 % of the time.

Separately, battery voltage below 10.8 V for 10 s raises the idle target by up to 200 rpm (`0d5062`, `0c8544`).

**Measured on v2 (updated 2026-12-22):** three stage 1 starts at idle drop the rpm by 35 to 65 and then overshoot, so the
torque comes late rather than too small ([PROGRAM_CHANGES.md §2](../../custom/PROGRAM_CHANGES.md)). Stage 2 is not recorded. For E19 in `docs/OWNER_COMPLAINTS.md`.

## 4. Recording it

```
python3 -m tools.ecu_log -p /dev/ttyUSB1 loads --out traces/<date>_ecu/loads.log
```

Not run on the car yet; tested by replaying `revdrop.log`. That recording got 4 to 10 samples per second with the
same kind of stream, so expect about that. It records rpm, idle target, battery voltage, fan stage, A/C compressor, pump command, pedal,
throttle, torque and coolant, plus the three load torques in turn. Fan, compressor and pump changes are marked
automatically. `drive-diag` now also has the voltage and fan stage in every sample (estimated 1.7 s each, was 1.5 s) and the load torques,
A/C and coolant in turn.

Useful values: DPID 03 byte 1 = fan (`0xC806`), DPID 04 byte 1 bit 2 = pump, DPID 10 byte 1 = battery voltage,
DPID 11 byte 7 = A/C pressure.

## Open

- `0xFD6C.15`: who sets it.
- `0xCBD7` / `0xFD78.2`: a counter from pump on to the first driver event (45 to 52 x 10 ms here), read by `0c6b3a`.
