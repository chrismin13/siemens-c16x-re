// ign_opt_sum_init @ 0b4574  (10 bytes)

/* Cold init (0dd90c): init optimum spark advance sum 0xE174 = 0x3F (63 = TDC) */

void ign_opt_sum_init(void)

{
  v_ign_opt_sum = 0x3f;
  return;
}


/* ---- disassembly ----
0b4574  movb RL4,#0x3f
0b4578  movb 0xe174,RL4
0b457c  rets
*/
