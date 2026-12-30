// ign_vct_corr_init @ 0b39f4  (8 bytes)

/* Cold init (0dd90c): set Ti-VCT spark-offset state 0xE170 = 1 */

void ign_vct_corr_init(void)

{
  v_ign_vct_mode = 1;
  return;
}


/* ---- disassembly ----
0b39f4  movb RL4,#0x1
0b39f6  movb 0xe170,RL4
0b39fa  rets
*/
