// tq_cold_drag_win_start @ 09c5fe  (58 bytes)

/* Start hook (0dde06): queues task 0x3F (09c674) into Q2, arms 100 ms soft-timer 18 (0xF82A=1),
   clears completion flag 0xFD14.6 */

void tq_cold_drag_win_start(void)

{
  ushort uVar1;
  
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x3f;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  DAT_00f82a = 1;
  uVar1 = v_tq_revlim_ac_flags;
  v_tq_revlim_ac_flags = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
09c5fe  movb RL4,#0x3f
09c602  movbz r5,0xf433
09c606  movb [r5+#0xf456],RL4
09c60a  movb RL4,0xf433
09c60e  addb RL4,#0x1
09c610  andb RL4,#0x7f
09c614  movb 0xf433,RL4
09c618  cmpb RL4,0xf432
09c61c  jmpr cc_NE,0x09c62e
09c61e  bset 0xfd96.0x7
09c620  movb RL5,0xf432
09c624  addb RL5,#0x1
09c626  andb RL5,#0x7f
09c62a  movb 0xf432,RL5
09c62e  LAB_09c62e: mov r4,#0x1
09c630  mov 0xf82a,r4
09c634  bclr 0xfd14.0x6
09c636  rets
*/
