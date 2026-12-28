# 45: air path, throttle and temperature/fuel-level sensors (package 40)

Stock values, read in the disassembly. Rows: `symbols/40_air_throttle_sensors.tsv`, units: `work_units/40.tsv`.

## How the parts fit together

**P0068, air-leak check (0caa78, every 100 ms).** The model corrects the throttle area until the calculated manifold
pressure matches the sensor. P0068 watches that total correction E39C (quick part D6F6, learned share D754, learned
offset D752 relative to the area; filtered about 2 s). Above +70 % or below -70 % for about 1.6 s sets the fault. It
looks only at 1504 to 6016 rpm, manifold at 0.32 to 0.45 of outside pressure and pressure steady within ±5.8 kPa/s, with
MAP active and the two throttle sensors agreeing. It is enabled on this car. A leak has to be very large to set it, so
no P0068 does not mean no leak. After the fault the area correction is switched off.

**Throttle area or outside pressure.** Below 0.68 of outside pressure the sensor corrects the throttle area (0c4eb4),
above it the assumed outside pressure (0c5008). `c_air_pi_decay_step` and `c_baro_pi_decay_step` fade out the side that
is not in use.

**Throttle setpoint (0d06a0, 0d06e0, every 10 ms).** Clamp 0 to 81°, at most 10° per pass, then 0.2° per pass when
approaching a stop (opening above 80°, closing below 0.4°). After cranking the setpoint walks to the model's angle in
the steps of map 7D8EA. At key-off with the engine running the plate follows curve 720FE for 0.3 s, then the motor goes
off. Factory test 704C9/707F6 is locked by program byte 0x9004C (0xFF, needs 0xA8).

**Petrol level (0b7a94).** `7048B` = 1: the level comes from CAN as a byte (C78D, higher = emptier) through table
71AA0, is smoothed (705CE) and used for the pump prime, the misfire limit and the scan-tool percentage. Everything for a
sender on the engine ECU (703EE/703EF, 7C84C, 7C85C) is unused here.

**Oil-level check (0c3c64).** Switched on for this car (coding word 0xC514, bit 15, notes/35). 708B4/708B6 limit it to
steady driving (±1 m/s²); 75153 would delay it after start and is all 0.

## Smaller facts

| Item | What the code does |
|---|---|
| Cal 705F2 `c_air_pi_decay_step` | its only reader is 0c4eb4. The immobiliser multipliers are at program address 0x905F2 (0e0c28 loads `#0x85f2` through DPP2) |
| 70333, 70348 | 70333 loads CAD9 = motor drive at its limit (P2101), 70348 loads CAD8 = return spring (P2119). 0c7a84 |
| 702AC to 702AF | slow the map blend: the timer falls by dt·(1 - ratio·gain/256), 0c621a to 0c62fa |
| `c_thr_keyoff_time`, `m_thr_keyoff_curve` | run-down after key-off: 0ad0e8 is called only from 0dfc12 |
| `m_fuel_lvl_tank_wired/_can` | fuel tank tables. The scan-tool code only takes the first value as "full" |
| `m_air_flow_dp` | D700 is read only by the pumping loss (0d3634) and the residual-gas correction (0c5df8), not by throttle flow |
| `m_ect2_change_min` | read in 0cef58 for the radiator-outlet sensor; all 0 means any change is accepted |
| Scan-tool fuel level | in %, 255·level/full (0cc570) |
| CB32 | coolant at start, copied from CB55 in 0cbf22 (0cc142) |

## Scales without a unit name yet

Proposals, if `units_data.py` gets new units:

- kPa/s = X·0.25305: `c_p0068_dp_max/min`, `c_baro_adapt_dp_max` (40 = 10.1).
- litres = X/655.36: `c_fuel_lvl_low_flag`, `c_pump_prime_fuel_min`, `m_fuel_lvl_slosh_thr`, `m_fuel_lvl_tank_wired/_can`.
  Reasons in [58](58_fuel_lambda.md).
- litres = X·0.003693: `m_air_vman_*` (1500 = 5.5 L effective manifold volume).
- kg/h per kPa = X·0.0018402: all `m_ve_slp_*`.
- % of area per kPa = X·8.985e-5 (`m_air_pi_map_kp`), per kPa·s = X·3.4277e-4 (`m_air_pi_map_ki`).
- mm² ≈ X/11.19: `m_air_thr_to_area`, `c_air_adapt_add_max/min`. Inferred from choked flow.

`c_baro_pi_kp_maf`, `c_baro_pi_ki_maf` and `m_air_pi_maf_*` belong to the air-mass meter and were left without a unit.

## Still open

- **71CAC as exhaust back-pressure.** Up to 46 kPa above outside pressure at full flow fits nothing on the intake side
  of this engine. An exhaust pressure measurement would settle the source; the effect on loss torque is certain.
