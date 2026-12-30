// can2_ccp_dto_task @ 0e3f42  (26 bytes)

/* Task 0x03 (queued by CCP handler 0a381a/0a38b6): sends code 0x30/0x8C to can2_mode_sm_b 0e3cb4 to
   transmit CCP DTO response on 0x7EA */

void can2_ccp_dto_task(void)

{
  DAT_00e6e6 = 0x30;
  DAT_00e6e8 = 0x8c;
  can2_mode_sm_b(0xe6e6);
  return;
}


/* ---- disassembly ----
0e3f42  movb RL4,#0x30
0e3f46  movb 0xe6e6,RL4
0e3f4a  movb RL5,#0x8c
0e3f4e  movb 0xe6e8,RL5
0e3f52  mov r12,#0xe6e6
0e3f56  calls 0x0e3cb4
0e3f5a  rets
*/
