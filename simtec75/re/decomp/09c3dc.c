// ccp_crm_send @ 09c3dc  (26 bytes)

/* Task 0x66: sends the prepared CCP answer 0xF9DA (8 bytes) as CAN2 message 0x706, by request
   0x30/0x8C to can2_mode_sm_b (09c3dc, 09c588). Queued by ccp_init 0a8c76 and ccp_cro_handler
   0a97a8. Dormant here: only with a calibration tool on CAN2 */

void ccp_crm_send(void)

{
  DAT_00fb86 = 0x30;
  DAT_00fb88 = 0x8c;
  can2_mode_sm_b(0xfb86);
  return;
}


/* ---- disassembly ----
09c3dc  movb RL1,#0x30
09c3e0  movb 0xfb86,RL1
09c3e4  movb RL2,#0x8c
09c3e8  movb 0xfb88,RL2
09c3ec  mov r12,#0xfb86
09c3f0  calls 0x09c0c0
09c3f4  rets
*/
