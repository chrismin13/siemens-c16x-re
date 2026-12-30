// tq_l1_softlim_cnt_clear @ 0da82a  (6 bytes)

/* NVM/DTC clear hook (0dde54): zeros L1 soft-limiter intervention counter v_tq_l1_cnt (0xC370) (S75
   0d0ec4) */

void tq_l1_softlim_cnt_clear(void)

{
  v_tq_l1_cnt = 0;
  return;
}


/* ---- disassembly ----
0da82a  mov 0xc370,0xff1c
0da82e  rets
*/
