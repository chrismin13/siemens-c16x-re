// sys_evt04_ccp_comm @ 0de2a6  (48 bytes)

/* OS event 4 (0x90762): CAN2 CCP RX/TX callback event; queues Q1 task 0x05 (0a49ba) */

void sys_evt04_ccp_comm(void)

{
  ushort uVar1;
  
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 5;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0de2a6  movb RL4,#0x5
0de2a8  movbz r5,0xf431
0de2ac  movb [r5+#0xf436],RL4
0de2b0  movb RL4,0xf431
0de2b4  addb RL4,#0x1
0de2b6  andb RL4,#0x1f
0de2ba  movb 0xf431,RL4
0de2be  cmpb RL4,0xf430
0de2c2  jmpr cc_NE,0x0de2d4
0de2c4  bset 0xfd96.0x6
0de2c6  movb RL5,0xf430
0de2ca  addb RL5,#0x1
0de2cc  andb RL5,#0x1f
0de2d0  movb 0xf430,RL5
0de2d4  LAB_0de2d4: rets
*/
