// misf_flywheel_cnt_diag_clr @ 0cc588  (6 bytes)

/* Called by sys_adapt_reset_all (09b054): clears flywheel adaptation cycle counter 0xC354=0 */

void misf_flywheel_cnt_diag_clr(void)

{
  DAT_00c354 = 0;
  return;
}


/* ---- disassembly ----
0cc588  mov 0xc354,0xff1c
0cc58c  rets
*/
