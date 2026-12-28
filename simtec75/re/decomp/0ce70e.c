// tq_task_80_idle_tgt @ 0ce70e  (18 bytes)

/* task 0x80 (10 ms Q2): idle_load_timers, idle_target_rpm, 0c8390 (idle err), idle_tq_reserve */

void tq_task_80_idle_tgt(void)

{
  idle_load_timers();
  idle_target_rpm();
  idle_err_and_fc_rpm();
  idle_tq_reserve();
  return;
}


/* ---- disassembly ----
0ce70e  calls 0x0bbd96
0ce712  calls 0x0c7eb8
0ce716  calls 0x0c8390
0ce71a  calls 0x0bc00a
0ce71e  rets
*/
