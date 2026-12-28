// fuel_start_adapt_load @ 0aacd2  (26 bytes)

/* Start learning back to its starting values: the three learned factors 0xC1DE to 0xC1E0 = 0x701A3
   to 0x701A5 (128 = 1.0). Called by 0de452 when the stored values are to be reset (0xE778.11) */

void fuel_start_adapt_load(void)

{
  DAT_00c1de = c_start_fac_def_first;
  DAT_00c1df = c_start_fac_def_mid;
  DAT_00c1e0 = c_start_fac_def_last;
  return;
}


/* ---- disassembly ----
0aacd2  movb RL1,0x1a3
0aacd6  movb 0xc1de,RL1
0aacda  movb RL2,0x1a4
0aacde  movb 0xc1df,RL2
0aace2  movb RL3,0x1a5
0aace6  movb 0xc1e0,RL3
0aacea  rets
*/
