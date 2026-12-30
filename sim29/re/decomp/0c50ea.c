// lam_postcat_nvm_clear @ 0c50ea  (18 bytes)

/* Cold/NVM reset (0c4afc): clears post-cat trim state 0xCE88, 0xCE94, 0xCE96, sets 0xCE98 = 0xFFFF
    */

void lam_postcat_nvm_clear(void)

{
  DAT_00ce94 = 0;
  DAT_00ce96 = 0;
  DAT_00ce98 = 0xffff;
  v_lam_postcat_trim_lt = 0;
  return;
}


/* ---- disassembly ----
0c50ea  mov 0xce94,0xff1c
0c50ee  mov 0xce96,0xff1c
0c50f2  mov 0xce98,0xff1e
0c50f6  mov 0xce88,0xff1c
0c50fa  rets
*/
