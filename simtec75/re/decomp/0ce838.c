// tq_task_8b_slow_1s @ 0ce838  (40 bytes)

/* task 0x8B (100 ms Q3, mod-10 counter 0xCB48 -> 1 s): step 0 tq_ign_opt_coolant_corr, step 1
   obd_dtc_clear_by_cal */

void tq_task_8b_slow_1s(void)

{
  if (v_tq_task8b_div == '\0') {
    tq_lam_opt_coolant_corr();
  }
  else if (v_tq_task8b_div == '\x01') {
    obd_dtc_clear_by_cal();
  }
  v_tq_task8b_div = v_tq_task8b_div + 1;
  if (9 < v_tq_task8b_div) {
    v_tq_task8b_div = 0;
  }
  return;
}


/* ---- disassembly ----
0ce838  movb RL1,0xcb48
0ce83c  jmpr cc_EQ,0x0ce848
0ce83e  cmpb RL1,#0x1
0ce840  jmpr cc_NE,0x0ce84c
0ce842  calls 0x0b7700
0ce846  jmpr cc_UC,0x0ce84c
0ce848  LAB_0ce848: calls 0x0aac38
0ce84c  LAB_0ce84c: subb 0xcb48,0xff1e
0ce850  movb RL1,0xcb48
0ce854  cmpb RL1,#0x9
0ce858  jmpr cc_ULE,0x0ce85e
0ce85a  movb 0xcb48,0xff1c
0ce85e  LAB_0ce85e: rets
*/
