// sys_wdm_shutdown_req @ 09a2be  (60 bytes)

/* Asks the monitoring chip to shut down before the ECU switches off or writes its flash (0d4ef4,
   0b2190, tool requests). Sends frame type 0x3B; result in 0xF3B2: 1 = asked, 2 = chip already
   agreed (0xFD94.1), 3 = no agreement after more than 6 frames */

void sys_wdm_shutdown_req(void)

{
  if ((v_mon_status & 2) == 0) {
    if ((v_wdm_shutdown_state == 1) || (v_wdm_shutdown_state == 3)) {
      if (6 < DAT_00cf28) {
        v_wdm_shutdown_state = 3;
      }
    }
    else {
      v_wdm_shutdown_state = 1;
      v_mon_status = v_mon_status | 0x400;
    }
  }
  else {
    v_wdm_shutdown_state = 2;
  }
  v_mon_status = v_mon_status | 0x1000;
  v_wdm_state = 0x3b;
  return;
}


/* ---- disassembly ----
09a2be  jnb 0xfd94.0x1,0x09a2ca
09a2c2  mov r12,#0x2
09a2c4  mov 0xf3b2,r12
09a2c8  jmpr cc_UC,0x09a2ee
09a2ca  LAB_09a2ca: mov r12,0xf3b2
09a2ce  cmp r12,#0x1
09a2d0  jmpr cc_EQ,0x09a2d6
09a2d2  cmp r12,#0x3
09a2d4  jmpr cc_NE,0x09a2e6
09a2d6  LAB_09a2d6: movb RL1,0xcf28
09a2da  cmpb RL1,#0x6
09a2dc  jmpr cc_ULE,0x09a2ee
09a2de  mov r12,#0x3
09a2e0  mov 0xf3b2,r12
09a2e4  jmpr cc_UC,0x09a2ee
09a2e6  LAB_09a2e6: mov r12,#0x1
09a2e8  mov 0xf3b2,r12
09a2ec  bset 0xfd94.0xa
09a2ee  LAB_09a2ee: bset 0xfd94.0xc
09a2f0  movb RL1,#0x3b
09a2f4  movb 0xcf27,RL1
09a2f8  rets
*/
