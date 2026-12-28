// can2_nm_bus_off @ 09c2ce  (44 bytes)

/* CAN2 went bus-off: sets the controller up again (code 0x1F), tells the upper layers mode 0x70,
   which stops the answers to the calibration tool, sets 0xFD92.10 "bus-off happened" and state 0x30
   (09c2ce). CORRECTS the old name can2_nm_go_online */

void can2_nm_bus_off(void)

{
  DAT_00fb6c = 0x1f;
  can2_il_request(0xfb6c);
  can2_mode_broadcast(0x70);
  can2_rx_timeout_init();
  if ((DAT_00fd92 & 0x400) == 0) {
    DAT_00fd92 = DAT_00fd92 | 0x400;
  }
  v_can2_nm_state = 0x30;
  return;
}


/* ---- disassembly ----
09c2ce  movb RL1,#0x1f
09c2d2  movb 0xfb6c,RL1
09c2d6  mov r12,#0xfb6c
09c2da  calls 0x09b774
09c2de  mov r12,#0x70
09c2e2  calls 0x09c288
09c2e6  calls 0x09c2b8
09c2ea  jb 0xfd92.0xa,0x09c2f0
09c2ee  bset 0xfd92.0xa
09c2f0  LAB_09c2f0: mov r12,#0x30
09c2f4  mov 0xfb74,r12
09c2f8  rets
*/
