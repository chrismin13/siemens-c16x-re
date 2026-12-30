// ign_adv_sum_init @ 0b4040  (10 bytes)

/* Cold init (0dd90c): init base spark advance sum 0xE171 = 0x3F (63 = TDC) */

void ign_adv_sum_init(void)

{
  v_ign_base_sum = 0x3f;
  return;
}


/* ---- disassembly ----
0b4040  movb RL4,#0x3f
0b4044  movb 0xe171,RL4
0b4048  rets
*/
