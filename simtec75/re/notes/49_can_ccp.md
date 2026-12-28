# CAN1, CAN2, CCP, ISO-TP and wheel data (package 45, 2026-12-25)

Rows: `symbols/45_can_ccp.tsv`. Everything here was read in the disassembly; the wheel sides come from our recordings.

## How the parts fit

**CAN1 (0xEF00, HS-CAN of the car).** `can_isr` 09de58 only notes what happened (0xF7EE) and raises event 13.
`can_drv_process` 098d26 moves frames, `can_isotp` 098546 splits and joins long diagnostic messages, `can_api_request` 0981f2 is
the front door for the application. Message table 0x93274 (16 bytes each), identifiers at 0x93178. `can_drv_ctrl_sm` 099822 watches
bus-off and the 250 ms limit of 0x382 (gearbox) and 0x380 (body). Missing messages count as faults from 3 s after ignition on.

**CAN2 (0xEE00, chassis bus).** Same idea, event 12. Object table 0x9347C, message table 0x934C2:

| ID | Direction | Content |
|---|---|---|
| 0x140 | in | ESP/traction control torque request |
| 0x280 | in | four wheel speeds |
| 0x383 | in | ESP status, also the "ABS is there" sign (250 ms) |
| 0x290 | in | pulse counters of the two rear wheels |
| 0x705 | in | CCP command |
| 0x706 / 0x707 | out | CCP answer / CCP measuring data |

**CCP** is the calibration tool interface. Commands go through the jump table 0x908D2 in `ccp_cro_handler`. Six measuring lists: 0 to 3 once per
ignition of cylinder n, 4 and 5 every 10 ms. The lists, their tables and the four tag bytes 0xC300 can be stored in flash 0x7F004
(list 0x908A4) and restored at boot. Calibrating while running also needs enough RAM: `sys_memcfg_probe` 097bcc sets 0xFD84.0 when the
RAM repeats itself (097c46), then only measuring is offered (0a8c14). Without a tool on CAN2 all of this is dormant.

## Smaller facts

- **0x908D2** `prog_jt_ccp_cmd` is the CCP command table (read 0a8d3a). `can_drv_process` compares its codes one by one (098dc0).
- **0981bc** `can_rx_timeout_tick`: receive time limit for messages 2 and 3 of table 0x93274.
- **0xF7D6:** bit 0 = sent, served by 09bdc6 `can2_tx_confirmation`; bit 1 = received, served by 09be14 `can2_rx_frame_indication` (0a2176).
- **0xFB74** (09bfb6, 09c2ce `can2_nm_bus_off`): 0x30 is bus-off, 0x20 is running.
- **0997d6** `can_arb_to_id` turns registers into an identifier.
- **0a9850** returns 1 = done, 0 = something left.
- **09c21c** receives the ESP status, not wheel speeds.
- **0xC300** `v_ccp_user_tag` is read by the station identification through pointer table 0x90602 (0a99c4).
- **0xC7AE** `v_can_busoff_hold` is a 110 ms wait after bus-off.
- **0xC781** (and 0x927DA, 0x927E2, 0x750A8, 0x750AE) is not the gear, which is 0xC77F. The columns 0, 21, 28, 42, 68, 119 look like rpm per km/h.
- **09c1a2, 09c338** have no caller, jump or pointer: unused. **0997ae** is only reached by code 0x32, which nobody sends.

## Which wheel is which

0x410 carries 0xD162 and 0xD164. In 13 of 13 drives with a phone gyro 0xD162 rolls less in left turns (wheel-path difference gives a track of about
1.5 m). Engine turns per wheel turn rise with torque by 2.08, 1.03 and 0.66 % per 100 Nm in 2nd, 3rd and 4th (6,442 sections), so these are the wheels
that do not drive. **0xD162 = left rear, 0xD164 = right rear**, 1/64 m per count. The values move at all, so CAN2 0x290 does arrive on this car.

## Still open

| What | What would settle it |
|---|---|
| 0x70166 / 0xC773 (byte 2 of 0x301): meaning for the receiver | the decoder in the cluster or display; a recording alone would only show the constant 75 |
| 0xFD3A.1 / .2 (ESP status, 0b29a4) | CAN2 recording with ESP switched off and with braking |
| 0xC781 | 0x382 from an Easytronic car |

All raw logs in `traces/` were searched for identifiers (text logs, 28 VAUX-COM sessions, 9 raw captures). HS-CAN holds 0x101, 0x110, 0x120, 0x1A0,
0x300, 0x380, 0x381, 0x410, 0x480, 0x488, 0x5E8, 0x7E0 and 0x7E8. **0x300 is there 281,866 times in 25 drives** (checked in note 26), 0x301 and 0x510 never,
and neither are the CAN2 messages 0x140, 0x280, 0x290 and 0x383. The adapter only records six chosen identifiers, so their absence proves nothing.

## Settled later from the program

- **0x380/0x381 "not valid" bits:** 0xFD32.8 outside temperature, 0xFD32.9 A/C compressor load, 0xFD34.4 fuel level. At start they are on, so nothing is
  used before the first body message. In the ignition-on recording of 2026-12-13, 0x381 starts with level 0 and the bit on, then 0x72 with the bit off.
- **0xFD36.0** = wrong Car Pass given, code P1611, until a right one or the next ignition on.
- **0xFD36.5** = restart inside the 5 s grace. After a stop the start release lives on for 5 s (timer 0xF60C = 500 x 10 ms, set 0b1232 and 0b1264; its end
  runs 0b1452). Ignition on inside that time stops the timer and sets the bit (0b11e4), so no new immobiliser answer is needed.
