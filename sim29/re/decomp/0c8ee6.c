// air_model_mode_set @ 0c8ee6  (8 bytes)

/* Sets air model mode 0xE259 = 1 (called by 0c7d3a) */

void air_model_mode_set(void)

{
  DAT_00e259 = 1;
  return;
}


/* ---- disassembly ----
0c8ee6  movb RL4,#0x1
0c8ee8  movb 0xe259,RL4
0c8eec  rets
*/
