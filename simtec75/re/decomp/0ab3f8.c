// fuel_start_adapt_init @ 0ab3f8  (66 bytes)

/* 0xC1CC = 1.0, band factors from learned or fixed value */

void fuel_start_adapt_init(void)

{
  if ((c_start_adapt_off == '\0') && ((v_tps_start_flags & 2) == 0)) {
    v_start_enrich_fac = 0x80;
    v_start_adapt_warm = DAT_00c1de;
    v_start_adapt_mild = DAT_00c1df;
    v_start_adapt_cold = DAT_00c1e0;
    return;
  }
  v_start_adapt_cold = c_start_fac_fixed;
  v_start_adapt_mild = c_start_fac_fixed;
  v_start_adapt_warm = c_start_fac_fixed;
  v_start_enrich_fac = c_start_fac_fixed;
  return;
}


/* ---- disassembly ----
0ab3f8  movb RL1,0x4c6
0ab3fc  jmpr cc_NE,0x0ab402
0ab3fe  jnb 0xfd6a.0x1,0x0ab418
0ab402  LAB_0ab402: movb RL1,0x19c
0ab406  movb 0xc1d9,RL1
0ab40a  movb 0xc1d8,RL1
0ab40e  movb 0xc1d7,RL1
0ab412  movb 0xc1cc,RL1
0ab416  ret
0ab418  LAB_0ab418: movb RL1,#0x80
0ab41c  movb 0xc1cc,RL1
0ab420  movb RL2,0xc1de
0ab424  movb 0xc1d7,RL2
0ab428  movb RL3,0xc1df
0ab42c  movb 0xc1d8,RL3
0ab430  movb RL4,0xc1e0
0ab434  movb 0xc1d9,RL4
0ab438  ret
*/
