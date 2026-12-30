// ac_sm_timer_cb @ 09d156  (56 bytes)

/* 10 ms soft-timer 2 callback (0xF7D6, table 0x90790): queues task 0x29 (ac_clutch_sm_task 09cc72)
   into Q2 and reloads 0xF7D6=10 (100 ms default) */

void ac_sm_timer_cb(void)

{
  ushort uVar1;
  
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x29;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  DAT_00f7d6 = 10;
  return;
}


/* ---- disassembly ----
09d156  movb RL4,#0x29
09d15a  movbz r5,0xf433
09d15e  movb [r5+#0xf456],RL4
09d162  movb RL4,0xf433
09d166  addb RL4,#0x1
09d168  andb RL4,#0x7f
09d16c  movb 0xf433,RL4
09d170  cmpb RL4,0xf432
09d174  jmpr cc_NE,0x09d186
09d176  bset 0xfd96.0x7
09d178  movb RL5,0xf432
09d17c  addb RL5,#0x1
09d17e  andb RL5,#0x7f
09d182  movb 0xf432,RL5
09d186  LAB_09d186: mov r4,#0xa
09d188  mov 0xf7d6,r4
09d18c  rets
*/
