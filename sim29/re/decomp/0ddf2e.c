// sys_evt03_crk_first_tooth @ 0ddf2e  (10 bytes)

/* OS event 3 (0x90766): crank 1st-tooth/stall event; directly calls 0d3cd2 & 0ac876 */

void sys_evt03_crk_first_tooth(void)

{
  fuel_crank_first_tooth();
  io_fpump_sm_task();
  return;
}


/* ---- disassembly ----
0ddf2e  calls 0x0d3cd2
0ddf32  calls 0x0ac876
0ddf36  rets
*/
