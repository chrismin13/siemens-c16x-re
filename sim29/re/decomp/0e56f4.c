// can_isotp_timeout_cb @ 0e56f4  (50 bytes)

/* 10 ms soft-timer 9 callback (0xF7E4, table 0x907AC): queues task 0x4B (can_isotp_timeout_task
   0e5726) into Q3 (S75 0994a2) */

void can_isotp_timeout_cb(void)

{
  ushort uVar1;
  
  *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 0x4b;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == v_sched_q3_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0e56f4  movb RL4,#0x4b
0e56f8  movbz r5,0xf435
0e56fc  movb [r5+#0xf4d6],RL4
0e5700  movb RL4,0xf435
0e5704  addb RL4,#0x1
0e5706  andb RL4,#0x1f
0e570a  movb 0xf435,RL4
0e570e  cmpb RL4,0xf434
0e5712  jmpr cc_NE,0x0e5724
0e5714  bset 0xfd96.0x8
0e5716  movb RL5,0xf434
0e571a  addb RL5,#0x1
0e571c  andb RL5,#0x1f
0e5720  movb 0xf434,RL5
0e5724  LAB_0e5724: rets
*/
