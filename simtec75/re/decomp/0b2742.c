// can_rx_chassis_dispatch @ 0b2742  (42 bytes)

/* Event task 7 (table entry 0x93158), raised by the four CAN2 receive callbacks: for each frame
   that came in it clears the bit and runs the decoder: 0xFD92.5 -> ESP torque request 0b276c, .6 ->
   wheel speed 0b293e, .7 -> ESP status 0b29a4, .8 -> wheel pulses 0b29d0 (0b2742). CORRECTS "task
   0x98" */

void can_rx_chassis_dispatch(void)

{
  if ((DAT_00fd92 & 0x20) != 0) {
    DAT_00fd92 = DAT_00fd92 & 0xffdf;
    can_rx_esp_torque_req();
  }
  if ((DAT_00fd92 & 0x40) != 0) {
    DAT_00fd92 = DAT_00fd92 & 0xffbf;
    can_rx_wheel_speed();
  }
  if ((DAT_00fd92 & 0x80) != 0) {
    DAT_00fd92 = DAT_00fd92 & 0xff7f;
    can_rx_esp_status();
  }
  if ((DAT_00fd92 & 0x100) != 0) {
    DAT_00fd92 = DAT_00fd92 & 0xfeff;
    can_rx_wheel_pulses();
  }
  return;
}


/* ---- disassembly ----
0b2742  jnb 0xfd92.0x5,0x0b274c
0b2746  bclr 0xfd92.0x5
0b2748  calls 0x0b276c
0b274c  LAB_0b274c: jnb 0xfd92.0x6,0x0b2756
0b2750  bclr 0xfd92.0x6
0b2752  calls 0x0b293e
0b2756  LAB_0b2756: jnb 0xfd92.0x7,0x0b2760
0b275a  bclr 0xfd92.0x7
0b275c  calls 0x0b29a4
0b2760  LAB_0b2760: jnb 0xfd92.0x8,0x0b276a
0b2764  bclr 0xfd92.0x8
0b2766  calls 0x0b29d0
0b276a  LAB_0b276a: rets
*/
