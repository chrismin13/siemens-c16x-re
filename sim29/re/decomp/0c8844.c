// air_adapt_diag_clear @ 0c8844  (22 bytes)

/* Diagnostic reset (09b054): clears NVM throttle-area trims 0xC33A..0xC340 & 0xC280 */

void air_adapt_diag_clear(void)

{
  v_air_area_add_nvm = 0;
  v_air_area_add_lt_nvm = 0;
  v_air_area_mult_nvm = 0;
  v_air_area_mult_w = 0;
  DAT_00c280 = 0;
  return;
}


/* ---- disassembly ----
0c8844  mov 0xc33a,0xff1c
0c8848  mov 0xc33c,0xff1c
0c884c  mov 0xc33e,0xff1c
0c8850  mov 0xc340,0xff1c
0c8854  movb 0xc280,0xff1c
0c8858  rets
*/
