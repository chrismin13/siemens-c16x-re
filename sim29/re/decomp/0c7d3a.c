// air_ve_mode_init_1s @ 0c7d3a  (10 bytes)

/* 1 s (0d2aac) & init (0c7dd4): calls 0ac614 (VE refresh) and 0c8ee6 (0xE259=1) */

void air_ve_mode_init_1s(void)

{
  air_ve_baro_corr_calc();
  air_model_mode_set();
  return;
}


/* ---- disassembly ----
0c7d3a  calls 0x0ac614
0c7d3e  calls 0x0c8ee6
0c7d42  rets
*/
