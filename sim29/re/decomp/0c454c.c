// lam_cat_prot_run_init @ 0c454c  (10 bytes)

/* Start-to-run init (0dde06): initialize catalyst protection lambda target 0xD012 = cal[0xF1B30] */

void lam_cat_prot_run_init(void)

{
  v_lam_cat_prot_tgt = DAT_0f1b30;
  return;
}


/* ---- disassembly ----
0c454c  mov r4,0x1b30
0c4550  mov 0xd012,r4
0c4554  rets
*/
