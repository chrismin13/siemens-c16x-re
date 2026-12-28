// sens_temp_start_relatch @ 0cf726  (46 bytes)

/* called by eng_stop_init_a: re-latches start ECT/IAT/ECT2 (0xCB56/57/54/51/5D/5B) on engine stop
    */

void sens_temp_start_relatch(void)

{
  v_ect_sub = v_ect;
  v_ect_start = v_ect;
  v_ect_plaus_start = v_ect_raw;
  v_iat_start = v_iat;
  v_ect2_start = v_ect2;
  v_ect2_plaus_start = v_ect2_raw;
  return;
}


/* ---- disassembly ----
0cf726  movb RL1,0xcb55
0cf72a  movb 0xcb56,RL1
0cf72e  movb 0xcb57,RL1
0cf732  movb RL2,0xcb53
0cf736  movb 0xcb54,RL2
0cf73a  movb RL3,0xcb4f
0cf73e  movb 0xcb51,RL3
0cf742  movb RL4,0xcb5c
0cf746  movb 0xcb5d,RL4
0cf74a  movb RL5,0xcb5a
0cf74e  movb 0xcb5b,RL5
0cf752  rets
*/
