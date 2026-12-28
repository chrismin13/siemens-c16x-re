// lam_htr_front_init @ 0ca748  (22 bytes)

/* called by eng_crank_init: resets front O2 heater monitor state 0xE37E..0xE398 */

void lam_htr_front_init(void)

{
  v_lam_htr_front_st = 0;
  DAT_00e380 = 0;
  DAT_00e386 = 0;
  DAT_00e388 = 0;
  DAT_00e398 = 0;
  return;
}


/* ---- disassembly ----
0ca748  mov 0xe37e,0xff1c
0ca74c  mov 0xe380,0xff1c
0ca750  mov 0xe386,0xff1c
0ca754  mov 0xe388,0xff1c
0ca758  mov 0xe398,0xff1c
0ca75c  rets
*/
