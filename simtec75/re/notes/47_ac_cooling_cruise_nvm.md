# A/C compressor, thermostat and fan, cruise leftovers, saved values, immobiliser roles (package 42, 2026-12-24)

Rows: [symbols/42_ac_cooling_cruise_nvm.tsv](../symbols/42_ac_cooling_cruise_nvm.tsv), units: `work_units/42.tsv`. Read in the
disassembly; nothing was tried on the car. Stock values.

## Switching the compressor on, in order

The request comes from CAN `0x380` (`0xC741`), the ECU switches the relay itself (`FD74.12` = 0). Counted from the moment
everything allows the compressor:

| Time | What happens |
|---|---|
| 0 | At idle, 15 Nm of air reserve is built up (`0x7096A`, for 2.0 s). Off idle the reserve is 0 (`0x924D0`) |
| 0.3 s | The engine starts counting the compressor load (`FD2A.5`), faded in by `0x924C0` |
| 1.0 s | The relay closes |
| 1.3 s | The counted load peaks at 1.3 times the steady value |
| 2.85 s | The plain map value `0x924B4` is used |

Switching off by the driver's button takes 1.5 s. **Any cut-out opens the relay at once**, and the load is dropped from the
torque sum in one step (`0x924C8` is all 0).

## Which cut-outs can really happen on this car

- **Live:** hot coolant (122 °C), pressure too high or low, revs 200 to 300 rpm below the idle target, pulling away from
  standstill, full throttle below 20 km/h (at least 2 s), weak brake vacuum (4 s).
- **Switched off by stock values:** the full-throttle cut-out (rpm limit 0) and its times.
- **Practically impossible:** the cut-out behind `c_ac_wot_low_*`. It needs full-load enrichment
  (`FDC2.10`) below 512 rpm, and that enrichment only starts from 512 rpm.
- **Only for a compressor on CAN:** `0x7011C/D`, `0x70311/12`, `0x708E0/E2`, `0x924D8`. They would send the climate unit a
  "reduce" or "off" command (`0xC740`) while the compressor torque is high.

## Thermostat and fan

- With high A/C pressure (raw 135) the thermostat target drops from up to 105 °C to 90 °C. That is what lets the fan map
  `0x90E64` ask for stage 1 at 96.75 °C and stage 2 at 99.75 °C.
- Engine off: only the normal after-run (up to 120 s) moves the fan. The extra "very hot" request (`0x70361/62`, `0x706FE`)
  has no relay in the A/C relay pattern `0x7082E` = `0x2010`. Those numbers still take part in how long the ECU stays awake
  (`0d5234`).

## Learned knock retard

Each save (normally each key-off) gives back 3 steps of the learned retard in every cell (`0x701BF`), about 1.1°
(0.375° per step, the cell scale from the knock work in `0c1de4`).

## Immobiliser: roles only

Ignition on: `0b1076` blocks and sends a challenge; `09b190` works out the expected answer; `can_rx_488` compares it and
calls `0b1442` (release) or leaves the block. No answer in 2 s: `0b13fa`. Engine stopped: the release lasts 5 more seconds
(`0b11f8`, `0b1242`), then `0b1452` forgets it.

## Smaller facts

- **Low-rpm full-load cut-out (note 25):** needs full-load enrichment (`FDC2.10`, set in `0d566e`/`0d5720`) below 512 rpm. Its 15 s
  only block new full-throttle and pull-away cut-outs.
- **`0aee80` opens the relay** (`ac_relay_set(0)`); `0aee8e`/`92`/`96`/`ae` clear their bits.
- **`0x706FE` is the longest time** of the extra fan request.
- **`0xC1B2` = 1 means the thermostat check FAILED** (`0b5d5e` makes it fault `0x68`, symptom 4).
- **`0xC1B0` follows outside temperature:** up at once, down in 3 K steps.
- **`0aa0b0` and `0b5db2` belong to the misfire roughness model,** not to cooling.
- **`0x7030E` is for the Easytronic** and only delays a CAN bit.

## Still open

- **Refrigerant pressure scale (`0xC74D`).** The code only gives ADC 13…243 → 5…170. Two factors in the CAN code (×20 in
  `can_rx_380`, ×1.42 in the transmit code) fit about 0.2 bar per count, but that's not proven, so the pressure items
  `0x700D4…E2` stay raw. The pressure at rest (24 raw at 8 °C outside, about 4 bar for R134a) gives about 6 counts per bar instead of 5, so the explain pages say "5 to 6 for every bar, our estimate" and draw the A/C bars with 6. A manifold gauge, or OP-COM's pressure next to raw `0xC74D`, would settle it.
