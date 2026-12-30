// eng_overrun_tmr_cb @ 0ad0fe  (56 bytes)

/* 10 ms timer 22 callback (0xF7FE): reloads 0xF7FE=1 (10 ms) and queues Q1 task 0x36 (0ad136) */

void eng_overrun_tmr_cb(void)

{
  ushort uVar1;
  
  DAT_00f7fe = 1;
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x36;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0ad0fe  mov r4,#0x1
0ad100  mov 0xf7fe,r4
0ad104  movb RL4,#0x36
0ad108  movbz r5,0xf431
0ad10c  movb [r5+#0xf436],RL4
0ad110  movb RL4,0xf431
0ad114  addb RL4,#0x1
0ad116  andb RL4,#0x1f
0ad11a  movb 0xf431,RL4
0ad11e  cmpb RL4,0xf430
0ad122  jmpr cc_NE,0x0ad134
0ad124  bset 0xfd96.0x6
0ad126  movb RL5,0xf430
0ad12a  addb RL5,#0x1
0ad12c  andb RL5,#0x1f
0ad130  movb 0xf430,RL5
0ad134  LAB_0ad134: rets
*/
