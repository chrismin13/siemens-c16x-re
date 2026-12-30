// can1_tx_sched_10ms @ 0a1086  (18 bytes)

/* 10 ms Q1 (task 0x17 0d28e2) CAN1 periodic TX scheduler entry: resets countdown pointer
   0xF5DE=0xF3CD and index 0xF5DC=0, invokes can1_tx_sched_task (0a1098) */

void can1_tx_sched_10ms(void)

{
  v_can1_tx_cnt_ptr = 0xf3cd;
  v_can1_tx_sched_idx = 0;
  can1_tx_sched_task();
  return;
}


/* ---- disassembly ----
0a1086  mov r4,#0xf3cd
0a108a  mov 0xf5de,r4
0a108e  mov 0xf5dc,0xff1c
0a1092  calls 0x0a1098
0a1096  rets
*/
