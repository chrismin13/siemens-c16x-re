// cat_coldstart_cnt_clr @ 0ce8fa  (6 bytes)

/* called by nvm_load_cc44: zeroes cold-start dew-point counter 0xCB4A */

void cat_coldstart_cnt_clr(void)

{
  v_cat_coldstart_cnt = 0;
  return;
}


/* ---- disassembly ----
0ce8fa  movb 0xcb4a,0xff1c
0ce8fe  rets
*/
