// can_nm_stop @ 0b22a8  (26 bytes)

/* Ignition off (0dfe06): CAN1 supervision off, "message seen" bits 0xD152 = 0, wait timer 0xF642 =
   0, no missing-message faults any more (0xFD36.13 = 0) (0b22a8) */

void can_nm_stop(void)

{
  DAT_00f7de = 0xb;
  can_drv_ctrl_sm(0xf7de);
  DAT_00d152 = 0;
  DAT_00f642 = 0;
  v_can_flags = v_can_flags & 0xdfff;
  return;
}


/* ---- disassembly ----
0b22a8  movb RL1,#0xb
0b22aa  movb 0xf7de,RL1
0b22ae  mov r12,#0xf7de
0b22b2  calls 0x099822
0b22b6  mov 0xd152,0xff1c
0b22ba  mov 0xf642,0xff1c
0b22be  bclr 0xfd36.0xd
0b22c0  rets
*/
