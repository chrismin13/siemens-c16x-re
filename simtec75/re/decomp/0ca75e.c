// lam_htr_rear_init @ 0ca75e  (22 bytes)

/* called by eng_crank_init: resets rear O2 heater monitor state 0xE38A..0xE396 */

void lam_htr_rear_init(void)

{
  v_lam_htr_rear_st = 0;
  DAT_00e38c = 0;
  DAT_00e392 = 0;
  DAT_00e394 = 0;
  DAT_00e396 = 0;
  return;
}


/* ---- disassembly ----
0ca75e  mov 0xe38a,0xff1c
0ca762  mov 0xe38c,0xff1c
0ca766  mov 0xe392,0xff1c
0ca76a  mov 0xe394,0xff1c
0ca76e  mov 0xe396,0xff1c
0ca772  rets
*/
