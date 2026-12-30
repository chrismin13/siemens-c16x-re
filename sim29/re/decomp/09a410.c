// sys_rst_unexp_cnt_clear @ 09a410  (6 bytes)

/* Clears unexpected-reset counter byte 0xC1FE to 0 (called by sys_cold_counters_reset 0e99de) */

void sys_rst_unexp_cnt_clear(void)

{
  DAT_00c1fe = 0;
  return;
}


/* ---- disassembly ----
09a410  movb 0xc1fe,0xff1c
09a414  rets
*/
