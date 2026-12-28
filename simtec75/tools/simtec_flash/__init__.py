"""Calibration flasher for the Simtec 75 engine ECU (Z16XER `DH`, program `O758301C`) over the OP-COM on HS-CAN.

Writes only the calibration sector (`0x70000-0x7EFEF`, the 61,424-byte `.dr` file) through the ECU's own CAN boot
loader, the same path GM SPS uses. It never sends a program download, never sends `$3B`, and never touches the boot
block or the immobiliser/adaptation sectors. The protocol comes from the boot code (`ecu/simtec75/re/notes/15_boot.md`,
our car's boot block matches it), and `docs/SIMTEC75_FLASH.md` explains how to use it and what can go wrong.

    python3 -m tools.simtec_flash status   -p /dev/ttyUSB0          # read-only
    python3 -m tools.simtec_flash rehearse -p /dev/ttyUSB0          # no writes: OP-COM transmit test and speed
    python3 -m tools.simtec_flash backup   -p /dev/ttyUSB0          # read-only: save the car's calibration
    python3 -m tools.simtec_flash flash    -p /dev/ttyUSB0 --image ecu/simtec75/custom/out/SA58300A_custom_v2.dr
    python3 -m tools.simtec_flash restore  -p /dev/ttyUSB0          # flash the saved original back
    python3 -m tools.simtec_flash recover  -p /dev/ttyUSB0 --image <file>   # ECU stuck in the boot loader
    python3 -m tools.simtec_flash simulate --image <file> [--fault ...]     # whole flow against the simulator
    python3 -m unittest tools.simtec_flash.test_flash -v
"""
