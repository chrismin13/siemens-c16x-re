// fuel_soak_temp_nvm_init @ 0d15d2  (18 bytes)

/* Warm-reset NVM init (0dde54): seeds stored stop ECT 0xC284 = 0xF1F6A and stop IAT 0xC285 =
   0xF2004 */

void fuel_soak_temp_nvm_init(void)

{
  v_ect_at_stop = DAT_0f1f6a;
  v_iat_at_stop = DAT_0f2004;
  return;
}


/* ---- disassembly ----
0d15d2  movb RL4,0x1f6a
0d15d6  movb 0xc284,RL4
0d15da  movb RL5,0x2004
0d15de  movb 0xc285,RL5
0d15e2  rets
*/
