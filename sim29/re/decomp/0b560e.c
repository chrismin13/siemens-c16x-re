// imm_diag_session_reset @ 0b560e  (8 bytes)

/* Reset PATS diagnostic session countdown 0xD7E8 = 6 (called by 0a2b54) */

void imm_diag_session_reset(void)

{
  DAT_00d7e8 = 6;
  return;
}


/* ---- disassembly ----
0b560e  movb RL4,#0x6
0b5610  movb 0xd7e8,RL4
0b5614  rets
*/
