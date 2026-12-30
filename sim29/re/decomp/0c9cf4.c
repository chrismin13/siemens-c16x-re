// misf_rev_cnt_clear @ 0c9cf4  (6 bytes)

/* Zeroes misfire engine-rev counter 0xD164 (called by 0b1332) */

void misf_rev_cnt_clear(void)

{
  v_misf_rev_cnt = 0;
  return;
}


/* ---- disassembly ----
0c9cf4  mov 0xd164,0xff1c
0c9cf8  rets
*/
