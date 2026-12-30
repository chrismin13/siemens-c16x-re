// lam_nvm_diag_clear @ 0c4cb6  (42 bytes)

/* Diagnostic reset (09b054): clears LTFT & post-cat trim NVM variables 0xCE3E..0xCE98 and
   0xC32E..0xC338 */

void lam_nvm_diag_clear(void)

{
  v_lam_postcat_trim_lt = 0;
  DAT_00ce98 = 0xffff;
  v_lam_postcat_trim_nvm = 0;
  DAT_00c338 = 0xffff;
  DAT_00ce3e = 0;
  DAT_00ce48 = 0;
  DAT_00ce4a = 0;
  v_lam_ltft_add_nvm = 0;
  v_lam_ltft_mult_a_nvm = 0;
  v_lam_ltft_mult_b_nvm = 0;
  return;
}


/* ---- disassembly ----
0c4cb6  mov 0xce88,0xff1c
0c4cba  mov 0xce98,0xff1e
0c4cbe  mov 0xc336,0xff1c
0c4cc2  mov 0xc338,0xff1e
0c4cc6  mov 0xce3e,0xff1c
0c4cca  mov 0xce48,0xff1c
0c4cce  mov 0xce4a,0xff1c
0c4cd2  mov 0xc334,0xff1c
0c4cd6  mov 0xc32e,0xff1c
0c4cda  mov 0xc330,0xff1c
0c4cde  rets
*/
