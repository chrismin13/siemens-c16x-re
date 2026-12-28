// cam_diag_nvm_clear @ 0be9c2  (34 bytes)

/* zero NVM/persistent cam diagnostic error counters for intake and exhaust */

void cam_diag_nvm_clear(void)

{
  DAT_00d3f8 = 0;
  v_cam_in_diag_cnt0 = 0;
  v_cam_in_diag_cnt1 = 0;
  v_cam_in_diag_cnt2 = 0;
  DAT_00d3fa = 0;
  v_cam_ex_diag_cnt0 = 0;
  v_cam_ex_diag_cnt1 = 0;
  v_cam_ex_diag_cnt2 = 0;
  return;
}


/* ---- disassembly ----
0be9c2  mov 0xd3f8,0xff1c
0be9c6  movb 0xc948,0xff1c
0be9ca  movb 0xc949,0xff1c
0be9ce  movb 0xc94a,0xff1c
0be9d2  mov 0xd3fa,0xff1c
0be9d6  movb 0xc94b,0xff1c
0be9da  movb 0xc94c,0xff1c
0be9de  movb 0xc94d,0xff1c
0be9e2  rets
*/
