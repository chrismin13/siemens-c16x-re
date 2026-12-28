// obd_battery_tmr_cb @ 0db732  (56 bytes)

/* End of 100 ms timer 9 (pointer 92e68): queues the battery voltage check 0x3A and starts the timer
   again with 2, so it runs every 200 ms */

void obd_battery_tmr_cb(void)

{
  (&v_sched_q3)[v_sched_q3_wr] = 0x3a;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  DAT_00f636 = 2;
  return;
}


/* ---- disassembly ----
0db732  movb RL1,#0x3a
0db736  movbz r12,0xce12
0db73a  movb [r12+#0xce93],RL1
0db73e  movb RL2,0xce12
0db742  addb RL2,#0x1
0db744  andb RL2,#0x3f
0db748  movb 0xce12,RL2
0db74c  cmpb RL2,0xce11
0db750  jmpr cc_NE,0x0db762
0db752  bset 0xfd96.0xc
0db754  movb RL3,0xce11
0db758  addb RL3,#0x1
0db75a  andb RL3,#0x3f
0db75e  movb 0xce11,RL3
0db762  LAB_0db762: mov r12,#0x2
0db764  mov 0xf636,r12
0db768  rets
*/
