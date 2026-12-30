// can_busoff_timer_cb @ 0e5d88  (50 bytes)

/* 10 ms soft-timer 24 callback (0xF802, table 0x907E8): queues task 0x22 (can_busoff_recover_task
   0e5dba) into Q1 */

void can_busoff_timer_cb(void)

{
  ushort uVar1;
  
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x22;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0e5d88  movb RL4,#0x22
0e5d8c  movbz r5,0xf431
0e5d90  movb [r5+#0xf436],RL4
0e5d94  movb RL4,0xf431
0e5d98  addb RL4,#0x1
0e5d9a  andb RL4,#0x1f
0e5d9e  movb 0xf431,RL4
0e5da2  cmpb RL4,0xf430
0e5da6  jmpr cc_NE,0x0e5db8
0e5da8  bset 0xfd96.0x6
0e5daa  movb RL5,0xf430
0e5dae  addb RL5,#0x1
0e5db0  andb RL5,#0x1f
0e5db4  movb 0xf430,RL5
0e5db8  LAB_0e5db8: rets
*/
