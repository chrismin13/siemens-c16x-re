// misf_peak_reset @ 0c71d8  (10 bytes)

/* engine-stop init (0d98ba): clears drive-cycle peak misfire counts 0xE10A and 0xE10C */

void misf_peak_reset(void)

{
  v_misf_cat_peak_dc = 0;
  v_misf_emiss_peak_dc = 0;
  return;
}


/* ---- disassembly ----
0c71d8  mov 0xe10a,0xff1c
0c71dc  mov 0xe10c,0xff1c
0c71e0  rets
*/
