// tq_task_84_ect_fc @ 0ce7be  (10 bytes)

/* task 0x84 (10 ms Q2): sens_ect_adc_filter (0cf70c), eng_fc_reinhibit_dec */

void tq_task_84_ect_fc(void)

{
  sens_ect_adc_filter();
  eng_fc_reinhibit_dec();
  return;
}


/* ---- disassembly ----
0ce7be  calls 0x0cf70c
0ce7c2  calls 0x0da2ac
0ce7c6  rets
*/
