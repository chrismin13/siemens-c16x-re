// thr_tps_diag_init @ 0cfb08  (22 bytes)

/* called by thr_init: zeroes TPS plausibility counter 0xCB6C and integrators 0xE4A4..0xE4AA */

void thr_tps_diag_init(void)

{
  v_tps_plaus_cnt = 0;
  v_tps1_plaus_sum = 0;
  v_tps2_plaus_sum = 0;
  v_tps1_plaus_filt = 0;
  v_tps2_plaus_filt = 0;
  return;
}


/* ---- disassembly ----
0cfb08  movb 0xcb6c,0xff1c
0cfb0c  mov 0xe4a4,0xff1c
0cfb10  mov 0xe4a6,0xff1c
0cfb14  mov 0xe4a8,0xff1c
0cfb18  mov 0xe4aa,0xff1c
0cfb1c  rets
*/
