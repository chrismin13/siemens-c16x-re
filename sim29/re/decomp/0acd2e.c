// eng_tmr28_100ms_cb @ 0acd2e  (56 bytes)

/* 100 ms timer 2 callback (0xF80A): reloads 0xF80A=1 (100 ms) and queues Q1 task 0x28 (0acd66) */

void eng_tmr28_100ms_cb(void)

{
  ushort uVar1;
  
  DAT_00f80a = 1;
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x28;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0acd2e  mov r4,#0x1
0acd30  mov 0xf80a,r4
0acd34  movb RL4,#0x28
0acd38  movbz r5,0xf431
0acd3c  movb [r5+#0xf436],RL4
0acd40  movb RL4,0xf431
0acd44  addb RL4,#0x1
0acd46  andb RL4,#0x1f
0acd4a  movb 0xf431,RL4
0acd4e  cmpb RL4,0xf430
0acd52  jmpr cc_NE,0x0acd64
0acd54  bset 0xfd96.0x6
0acd56  movb RL5,0xf430
0acd5a  addb RL5,#0x1
0acd5c  andb RL5,#0x1f
0acd60  movb 0xf430,RL5
0acd64  LAB_0acd64: rets
*/
