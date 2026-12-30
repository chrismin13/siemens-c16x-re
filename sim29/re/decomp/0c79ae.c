// lam_o2_up_ready_tmr_cb @ 0c79ae  (56 bytes)

/* 100 ms soft-timer 6 callback (0xF812): re-arms 0xF812=1 and queues Q3 task 0x47 (0c78a0) */

void lam_o2_up_ready_tmr_cb(void)

{
  ushort uVar1;
  
  *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 0x47;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == v_sched_q3_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
  }
  DAT_00f812 = 1;
  return;
}


/* ---- disassembly ----
0c79ae  movb RL4,#0x47
0c79b2  movbz r5,0xf435
0c79b6  movb [r5+#0xf4d6],RL4
0c79ba  movb RL4,0xf435
0c79be  addb RL4,#0x1
0c79c0  andb RL4,#0x1f
0c79c4  movb 0xf435,RL4
0c79c8  cmpb RL4,0xf434
0c79cc  jmpr cc_NE,0x0c79de
0c79ce  bset 0xfd96.0x8
0c79d0  movb RL5,0xf434
0c79d4  addb RL5,#0x1
0c79d6  andb RL5,#0x1f
0c79da  movb 0xf434,RL5
0c79de  LAB_0c79de: mov r4,#0x1
0c79e0  mov 0xf812,r4
0c79e4  rets
*/
