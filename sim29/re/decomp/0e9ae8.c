// sys_reset_counts_clear @ 0e9ae8  (14 bytes)

/* Clears 32-bit normal-boot counter 0xC380:0xC382 and 16-bit running-reset counter 0xE778 */

void sys_reset_counts_clear(void)

{
  v_boot_cnt_32 = 0;
  DAT_00c382 = 0;
  v_run_reset_cnt = 0;
  return;
}


/* ---- disassembly ----
0e9ae8  mov 0xc380,0xff1c
0e9aec  mov 0xc382,0xff1c
0e9af0  mov 0xe778,0xff1c
0e9af4  rets
*/
