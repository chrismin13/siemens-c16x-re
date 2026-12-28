// cam_ex_diag_adapt_reset @ 0bf6a0  (40 bytes)

/* reset exhaust cam diag counters, park target D3F3=cal 0x70103, adapt state and FD4E.7/.8/.10 */

void cam_ex_diag_adapt_reset(void)

{
  v_cam_ex_diag_cnt0 = 0;
  v_cam_ex_diag_cnt1 = 0;
  v_cam_ex_diag_cnt2 = 0;
  DAT_00d3f2._1_1_ = c_cam_ex_park;
  v_cam_ex_park_corr = 0;
  DAT_00d3f4 = 0;
  DAT_00d55d = 0;
  v_idle_cl_flags = v_idle_cl_flags & 0xfa7f;
  return;
}


/* ---- disassembly ----
0bf6a0  movb 0xc94b,0xff1c
0bf6a4  movb 0xc94c,0xff1c
0bf6a8  movb 0xc94d,0xff1c
0bf6ac  movb RL1,0x103
0bf6b0  movb 0xd3f3,RL1
0bf6b4  mov 0xd54a,0xff1c
0bf6b8  mov 0xd3f4,0xff1c
0bf6bc  movb 0xd55d,0xff1c
0bf6c0  bclr 0xfd4e.0x8
0bf6c2  bclr 0xfd4e.0x7
0bf6c4  bclr 0xfd4e.0xa
0bf6c6  rets
*/
