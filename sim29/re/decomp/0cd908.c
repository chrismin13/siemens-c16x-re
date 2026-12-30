// nvm_restore_cnt_clear @ 0cd908  (10 bytes)

/* NVM DTC clear hook (0ddec8): clears warm/cold NVM restore counters 0xE799/0xE79A */

void nvm_restore_cnt_clear(void)

{
  v_nvm_warm_restore_cnt = 0;
  v_nvm_cold_restore_cnt = 0;
  return;
}


/* ---- disassembly ----
0cd908  movb 0xe799,0xff1c
0cd90c  movb 0xe79a,0xff1c
0cd910  rets
*/
