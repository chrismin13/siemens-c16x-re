// io_main_rly_tmr21_cb @ 0a0c50  (56 bytes)

/* 10 ms soft-timer 21 callback (0xF7FC): reloads 13 (130 ms) and pushes task 0x3C (0a0af2) onto Q2
    */

void io_main_rly_tmr21_cb(void)

{
  ushort uVar1;
  
  DAT_00f7fc = 0xd;
  *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x3c;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == v_sched_q2_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
  }
  return;
}


/* ---- disassembly ----
0a0c50  mov r4,#0xd
0a0c52  mov 0xf7fc,r4
0a0c56  movb RL4,#0x3c
0a0c5a  movbz r5,0xf433
0a0c5e  movb [r5+#0xf456],RL4
0a0c62  movb RL4,0xf433
0a0c66  addb RL4,#0x1
0a0c68  andb RL4,#0x7f
0a0c6c  movb 0xf433,RL4
0a0c70  cmpb RL4,0xf432
0a0c74  jmpr cc_NE,0x0a0c86
0a0c76  bset 0xfd96.0x7
0a0c78  movb RL5,0xf432
0a0c7c  addb RL5,#0x1
0a0c7e  andb RL5,#0x7f
0a0c82  movb 0xf432,RL5
0a0c86  LAB_0a0c86: rets
*/
