// at_tc_tq_20ms_tmr_cb @ 0d82ec  (56 bytes)

/* 10 ms soft-timer 16 (0xF7F2) callback: pushes task 0x21 (0d8324) to Q2 ring 0xF456 and reloads
   0xF7F2 = 2 (20 ms) */

void at_tc_tq_20ms_tmr_cb(void)

{
  ushort uVar1;
  
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x21;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  DAT_00f7f2 = 2;
  return;
}


/* ---- disassembly ----
0d82ec  movb RL4,#0x21
0d82f0  movbz r5,0xf433
0d82f4  movb [r5+#0xf456],RL4
0d82f8  movb RL4,0xf433
0d82fc  addb RL4,#0x1
0d82fe  andb RL4,#0x7f
0d8302  movb 0xf433,RL4
0d8306  cmpb RL4,0xf432
0d830a  jmpr cc_NE,0x0d831c
0d830c  bset 0xfd96.0x7
0d830e  movb RL5,0xf432
0d8312  addb RL5,#0x1
0d8314  andb RL5,#0x7f
0d8318  movb 0xf432,RL5
0d831c  LAB_0d831c: mov r4,#0x2
0d831e  mov 0xf7f2,r4
0d8322  rets
*/
