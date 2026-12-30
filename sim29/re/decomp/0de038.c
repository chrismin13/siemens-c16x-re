// sys_evt10_cam_intake @ 0de038  (106 bytes)

/* OS event 10 (0x9074A): intake cam ISR event; calls 0bca1c & 0bca66, queues Q2 tasks 0x37 & 0x38
    */

void sys_evt10_cam_intake(void)

{
  ushort uVar1;
  
  cam_alt_bank_sched();
  cam_in_edge_decode();
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x37;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x38;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  return;
}


/* ---- disassembly ----
0de038  calls 0x0bca1c
0de03c  calls 0x0bca66
0de040  movb RL4,#0x37
0de044  movbz r5,0xf433
0de048  movb [r5+#0xf456],RL4
0de04c  movb RL4,0xf433
0de050  addb RL4,#0x1
0de052  andb RL4,#0x7f
0de056  movb 0xf433,RL4
0de05a  cmpb RL4,0xf432
0de05e  jmpr cc_NE,0x0de070
0de060  bset 0xfd96.0x7
0de062  movb RL5,0xf432
0de066  addb RL5,#0x1
0de068  andb RL5,#0x7f
0de06c  movb 0xf432,RL5
0de070  LAB_0de070: movb RL4,#0x38
0de074  movbz r5,0xf433
0de078  movb [r5+#0xf456],RL4
0de07c  movb RL4,0xf433
0de080  addb RL4,#0x1
0de082  andb RL4,#0x7f
0de086  movb 0xf433,RL4
0de08a  cmpb RL4,0xf432
0de08e  jmpr cc_NE,0x0de0a0
0de090  bset 0xfd96.0x7
0de092  movb RL5,0xf432
0de096  addb RL5,#0x1
0de098  andb RL5,#0x7f
0de09c  movb 0xf432,RL5
0de0a0  LAB_0de0a0: rets
*/
