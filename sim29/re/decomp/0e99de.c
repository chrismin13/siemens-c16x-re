// sys_cold_counters_reset @ 0e99de  (10 bytes)

/* Cold-start reset counter init: calls 09a410 and sys_reset_counts_clear 0e9ae8 */

void sys_cold_counters_reset(void)

{
  sys_rst_unexp_cnt_clear();
  sys_reset_counts_clear();
  return;
}


/* ---- disassembly ----
0e99de  calls 0x09a410
0e99e2  calls 0x0e9ae8
0e99e6  rets
*/
