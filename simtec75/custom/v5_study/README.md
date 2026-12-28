# v5 design study scripts

> **Archive.** These show how v5 was decided. For new work use the maintained simulator, [docs/CALSIM.md](../../../../docs/CALSIM.md); it replaces
> `sim`, `fin`, `jumpy`, `sport`, `built`, `chk` and `roll`. Only `fuel`, `heat`, `delay` and `start_fit` do something it does not.

Offline replays behind [DESIGN_v5.md](../DESIGN_v5.md). Read-only: recorded drives and calibration files in, printed tables out.
Decoded drives and the tip-in set are cached in the temp folder (`ehuconnect_v5_study`), so run `tip.py` before anything that uses tip-ins.

| Script | What it answers |
|---|---|
| `launch2.py`, `res.py` | rpm drops when setting off, standing and rolling; how far torque trails the request with the air reserve on and off |
| `floor.py`, `cf.py` | anti-stall filter replay (checked against the `$23` reads) and what each version would have requested in those drops |
| `cov.py` | which speed limits give rolling pull-aways the reserve, and how much more driving it covers |
| `tip.py`, `zero.py`, `cut.py` | recorded tip-ins; pedal position where drive begins; effect of the length of the fuel cut |
| `ramp.py`, `sim.py`, `fin.py` | exact `0d1538` ramp replay, then the same foot movements through v2, v3, v4 and the v5 candidates |
| `v5.py`, `chk.py` | the candidate pedal map, its Level-2 margin and how steady it is in neutral |
| `start_fit.py`, `use.py` | engine inertia, request smoothing and air delay; clutch load in recorded starts |
| `roll.py`, `styles.py` | rolling-start model, its check against recorded starts, sensitivity; `roll.html` is the chart (data from `styles.py`) |
| `fuel.py` | fuel and exhaust heat of the setting-off and idle reserves, idle fuel by version |
| `heat.py` | exhaust temperature over the drives from the ECU's own model (`0ce92a`) |
| `delay.py` | recorded presses split into request, ramp, throttle and torque |
| `options.py`, `unified.py` | other reserve shapes: fuel, tip-ins, rolling starts |
| `speed.py` | reserve map C limited by road speed |
| `jumpy.py` | tip-ins out of fuel cut with the spark hand-over; why tip-in zone 1 stayed at v4's value |
| `sport.py` | sizing of the Sport pedal map and ramps |
| `built.py` | final comparison with every v5 value read from the built image |
