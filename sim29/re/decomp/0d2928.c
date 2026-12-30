// sys_task_2e_10ms_rom_knk @ 0d2928  (10 bytes)

/* Task 0x2E (10 ms Q2 L2 ROM test & knock): sys_l2_romtest_step 0e8080, knk_timers_10ms 0c144c */

void sys_task_2e_10ms_rom_knk(void)

{
  sys_l2_romtest_step();
  knk_timers_10ms();
  return;
}


/* ---- disassembly ----
0d2928  calls 0x0e8080
0d292c  calls 0x0c144c
0d2930  rets
*/
