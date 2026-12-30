// ac_pulse_timer_cb @ 09d1ae  (64 bytes)

/* 10 ms soft-timer 1 callback (0xF7D4, table 0x9078C): while 0xE019!=0 queues task 0x2A (09d19e)
   into Q2 and reloads 0xF7D4=2 (20 ms) */

void ac_pulse_timer_cb(void)

{
  char cVar1;
  ushort uVar2;
  
  cVar1 = v_ac_pulse_tick_cnt;
  if (cVar1 != '\0') {
    *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x2a;
    DAT_00f433 = DAT_00f433 + 1 & 0x7f;
    if (DAT_00f433 == v_sched_q2_head) {
      uVar2 = DAT_00fd96;
      DAT_00fd96 = uVar2 | 0x80;
      v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
    }
    DAT_00f7d4 = 2;
  }
  return;
}


/* ---- disassembly ----
09d1ae  movb RL4,0xe019
09d1b2  cmpb RL4,#0x0
09d1b4  jmpr cc_ULE,0x09d1ec
09d1b6  movb RL5,#0x2a
09d1ba  movbz r4,0xf433
09d1be  movb [r4+#0xf456],RL5
09d1c2  movb RL4,0xf433
09d1c6  addb RL4,#0x1
09d1c8  andb RL4,#0x7f
09d1cc  movb 0xf433,RL4
09d1d0  cmpb RL4,0xf432
09d1d4  jmpr cc_NE,0x09d1e6
09d1d6  bset 0xfd96.0x7
09d1d8  movb RL3,0xf432
09d1dc  addb RL3,#0x1
09d1de  andb RL3,#0x7f
09d1e2  movb 0xf432,RL3
09d1e6  LAB_09d1e6: mov r4,#0x2
09d1e8  mov 0xf7d4,r4
09d1ec  LAB_09d1ec: rets
*/
