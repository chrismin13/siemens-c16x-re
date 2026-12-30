// sys_evt11_knock_win @ 0de0d8  (48 bytes)

/* OS event 11 (0x90746): knock/PWM ISR event; queues Q1 task 0x0C (0c12e2) */

void sys_evt11_knock_win(void)

{
  ushort uVar1;
  
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0xc;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0de0d8  movb RL4,#0xc
0de0da  movbz r5,0xf431
0de0de  movb [r5+#0xf436],RL4
0de0e2  movb RL4,0xf431
0de0e6  addb RL4,#0x1
0de0e8  andb RL4,#0x1f
0de0ec  movb 0xf431,RL4
0de0f0  cmpb RL4,0xf430
0de0f4  jmpr cc_NE,0x0de106
0de0f6  bset 0xfd96.0x6
0de0f8  movb RL5,0xf430
0de0fc  addb RL5,#0x1
0de0fe  andb RL5,#0x1f
0de102  movb 0xf430,RL5
0de106  LAB_0de106: rets
*/
