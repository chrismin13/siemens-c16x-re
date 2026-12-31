# Simtec 75 (Z16XER) — Bench Wiring & Bring-Up Guide

Authoritative pinout verified from TIS2000 MY2007 Astra-H wiring diagrams (`P11773`, `P11774`, `64011_RI2780`, `64010_RI2782`, `1001_RI3035`).

Interactive visual diagram: [simtec75_bench_pinout.html](simtec75_bench_pinout.html)

---

## 1. Power Supply: Can I use an old 12 V ATX PC PSU?

**Yes — easily.** Verified directly from the Simtec 75 firmware:

- **Bootloader brownout threshold (`bl_main_loop` @ `0x08947C`):** monitors ADC ch14 (`v_prog_voltage` `0xC19E`) and only resets below **`0xD0` (`208`)**.
- **Battery ADC scaling (`io_ubatt_eval` @ `0x0941FE`):** `v_ubatt = raw10 * 242 / 1024` (full-scale `1024 = 24.2 V`), so `0xD0` is **`~4.9–5.6 V`** (including input diode drop).
- **Normal app battery thresholds:** `c_ubatt_flag13_v = 8.8 V`, `c_ubatt_ok_hi = 9.8 V`.
- **Bench current draw:** ~0.2–0.5 A with no injectors or ignition coils connected.

An old ATX computer PSU's **+12 V rail (yellow wire, ~11.8–12.2 V)** has plenty of headroom.

### ATX PSU prep
1. **Turn-on jumper:** connect the **Green (`PS_ON#`, pin 16)** wire on the 24-pin ATX plug to any **Black (`GND`)** wire (use a toggle switch if you want a master bench switch).
2. **Inline fuse (strongly recommended):** put a **3 A or 5 A blade fuse** on the **Yellow (`+12 V`)** lead. An ATX PSU can dump 20–40 A into a short and instantly melt jumper wires.
3. **Old group-regulated PSUs:** if your PSU measures below 11.5 V with no load on `+5 V`, hang a small dummy load (e.g. a 10 Ω / 5 W resistor or an old case fan) on the Red (`+5 V`) rail. Modern ATX PSUs don't need this.

---

## 2. Exact Bench Pinout (All 6 Signal/Power Pins on `XC100` + Case Ground `XC102`)

The Simtec 75 (`A84`) has two 64-pin sockets side by side plus a chassis ground lug:
- **`XC100`** (`ZFW 64-8`, Gray/Black plug, Body / Transmission side — marked **`K`** on the housing): **all 6 bench pins are here.**
- **`XC101`** (`ZFW 64-7`, Black plug, Engine side — marked **`M`**): **leave completely unconnected on the bench.**
- **`XC102 / 1P`** (`S 6.3-1`, metal bolt lug on the aluminum ECU housing): **ECU ground (Terminal 31).**

> Corner pin numbers (`1`, `16`, `17`, `32`, `33`, `48`, `49`, `64`) are molded into the plastic inside the socket rim. Count carefully along each 16-pin row.

| ECU Pin | Factory Wire | TIS2000 Signal (`P11773` / `P11774`) | Bench Connection |
|---|---|---|---|
| **`XC100 / 32`** | RD (Red) | Constant `+12 V` (Terminal 30, `FE22` 7.5 A) | ATX **+12 V** (Yellow, after fuse) — constant |
| **`XC100 / 64`** | BK (Black) | Ignition `+12 V` (Terminal 15, `FE30` 7.5 A) | ATX **+12 V** via **KL15 Ignition Switch** |
| **`XC100 / 31`** | RD (Red) | Powertrain Main Relay Supply (`FE21` 20 A) | ATX **+12 V** via **KL15 Ignition Switch** *(tie to pin 47)* |
| **`XC100 / 47`** | RD (Red) | Powertrain Main Relay Supply (`FE21` 20 A) | ATX **+12 V** via **KL15 Ignition Switch** *(tie to pin 31)* |
| **`XC100 / 38`** | BU (Blue) | High Speed GMLAN Serial Data (+) (`HSCAN-H`) | MKS CANable **`CAN-H`** |
| **`XC100 / 6`** | GN (Green) | High Speed GMLAN Serial Data (−) (`HSCAN-L`) | MKS CANable **`CAN-L`** |
| **`XC102 / 1P`** | BN (Brown 4 mm²) | Ground (Terminal 31 — ECU aluminum housing lug) | ATX **`GND`** (Black) **+** CANable **`GND`** |

> **Why power pins 31 and 47?** In the car, the ECU pulls `XC100 / 62` low to close the underhood Main Relay (`K2_X125`), which feeds `+12 V` back into `XC100 / 31` and `47`. With no relay on the bench, feeding `+12 V` to pins `31`, `47`, and `64` through a single KL15 toggle switch simulates turning the ignition on and off cleanly while keeping pin `32` (Terminal 30) alive.

### `XC100` 4×16 Pin Grid (Looking into the Connector)

```text
Row 1:  [ 1][ 2][ 3][ 4][ 5][*6*][ 7][ 8][ 9][10][11][12][13][14][15][16]   (*6*  = CAN-L)
Row 2:  [17][18][19][20][21][22][23][24][25][26][27][28][29][30][*31*][*32*] (*31* = Main +12V, *32* = Const +12V)
Row 3:  [33][34][35][36][37][*38*][39][40][41][42][43][44][45][46][*47*][48] (*38* = CAN-H, *47* = Main +12V)
Row 4:  [49][50][51][52][53][54][55][56][57][58][59][60][61][62][63][*64*]   (*64* = Ignition KL15 +12V)
```

*(Always check the molded corner numbers `1/17/33/49` vs `16/32/48/64` on the socket itself to confirm left-to-right orientation before inserting pins!)*

---

## 3. CAN Adapter & Termination Checklist

- **Bitrate:** **500 kbps** (standard 11-bit CAN, TX `0x7E0`, RX `0x7E8`).
- **Using an OP-COM USB V2 on the bench (before/without a CANable):**
  - Connect an OBD-II female breakout (or jumpers) to the OP-COM's OBD plug:
    - **OBD pin 6** → `XC100 / 38` (`HSCAN-H`)
    - **OBD pin 14** → `XC100 / 6` (`HSCAN-L`)
    - **OBD pin 4 & 5** → `XC102` (ATX `GND`)
    - **OBD pin 16** → ATX `+12 V` (OP-COM needs `+12 V` on pin 16 to power its CAN transceiver & relays)
  - Add a **120 Ω resistor** across `CAN-H` / `CAN-L` if unpowered resistance across `XC100 / 6` and `38` reads open-circuit.
  - Talk to it directly with `python3 -m tools.simtec_flash status -p /dev/ttyUSB0`, `rehearse`, `flash-program`, `read-immo`, and `immo-reset`.
- **Using an MKS CANable V2.0 (`120 Ω` jumper):**
  - **On the bench → `ON`**. (Check unpowered resistance across `XC100 / 6` and `XC100 / 38` first: if the ECU has an internal 120 Ω terminator you'll see ~60 Ω with jumper ON; if open, 120 Ω alone is fine on short < 1 m bench wires.)
  - **In the car → `OFF`** (the car's HS-CAN already has both factory 120 Ω terminators).
  - Connect CANable **`GND`** to **`XC102`** (ATX `GND`), especially on isolated CANable Pro boards.
- **Pin-contact tip:** if the spare ECU comes with its harness plugs and wire tails attached, connect the bench wires to those tails (identify pins by the numbers moulded on the `K` housing and the colours above). Never push DuPont headers or probes onto the ECU's own male pins.

---

## 4. First Bring-Up Test (Read-Only)

1. Double-check polarity and that you're on **`XC100` (`K`)**, not `XC101` (`M`).
2. Power ATX PSU ON (`XC100 / 32` gets `+12 V`), then flip the KL15 switch ON (`XC100 / 64, 31, 47` get `+12 V`).
3. Bring up SocketCAN on Linux:
   ```bash
   sudo ip link set can0 up type can bitrate 500000
   candump can0
   ```
   You should immediately see periodic ECU HS-CAN frames (e.g. `0x110`, `0x120`, `0x300`, `0x480` immobiliser challenge).
4. Read VIN and SW version (no unlock needed):
   ```bash
   cansend can0 7E0#021A900000000000   # VIN
   cansend can0 7E0#021A730000000000   # Program ID (O758101C / O758301C)
   ```
5. Remember the **~11 s power-up delay** after KL15-on before `$27 01` accepts security access (otherwise NRC `0x37`), and **~15–30 s** before `$AE 60`/`6E` accepts a Car Pass check (otherwise NRC `0xA4`).
