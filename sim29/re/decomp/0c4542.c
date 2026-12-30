// lam_cat_prot_boot_init @ 0c4542  (10 bytes)

/* Boot init (0dd90c): initialize catalyst protection lambda target 0xD012 = cal[0xF1B30] */

void lam_cat_prot_boot_init(void)

{
  v_lam_cat_prot_tgt = DAT_0f1b30;
  return;
}


/* ---- disassembly ----
0c4542  mov r4,0x1b30
0c4546  mov 0xd012,r4
0c454a  rets
*/
