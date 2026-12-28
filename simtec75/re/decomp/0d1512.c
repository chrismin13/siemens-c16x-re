// tq_damp_reset @ 0d1512  (38 bytes)

/* Clears the memory of the load-change damping: 0xE58E, 0xE594, 0xE5A4, 0xE5A6, 0xE5A8, 0xE5AA and
   0xCB8E = 0, 0xCB8D = 0x7F. Called when the ignition is switched on (0dfda4) */

void tq_damp_reset(void)

{
  DAT_00e5a8 = 0;
  DAT_00e5a6 = 0;
  v_tq_ind_req_b = 0;
  DAT_00e5aa = 0;
  v_tq_req_lp = 0;
  v_tq_ign_blend = 0;
  v_pedal_delta = 0x7f;
  v_pedal_prev_cb8e = 0;
  return;
}


/* ---- disassembly ----
0d1512  mov 0xe5a8,0xff1c
0d1516  mov 0xe5a6,0xff1c
0d151a  mov 0xe58e,0xff1c
0d151e  mov 0xe5aa,0xff1c
0d1522  mov 0xe594,0xff1c
0d1526  mov 0xe5a4,0xff1c
0d152a  movb RL1,#0x7f
0d152e  movb 0xcb8d,RL1
0d1532  movb 0xcb8e,0xff1c
0d1536  rets
*/
