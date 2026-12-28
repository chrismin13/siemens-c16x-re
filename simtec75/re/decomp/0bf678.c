// cam_in_diag_adapt_reset @ 0bf678  (40 bytes)

/* reset intake cam diag counters, park target D3EF=cal 0x70104, adapt state and FD4E.7/.8/.10 */

void cam_in_diag_adapt_reset(void)

{
  v_cam_in_diag_cnt0 = 0;
  v_cam_in_diag_cnt1 = 0;
  v_cam_in_diag_cnt2 = 0;
  DAT_00d3ee._1_1_ = c_cam_in_park;
  v_cam_in_park_corr = 0;
  DAT_00d3f0 = 0;
  DAT_00d429 = 0;
  v_idle_cl_flags = v_idle_cl_flags & 0xfa7f;
  return;
}


/* ---- disassembly ----
0bf678  movb 0xc948,0xff1c
0bf67c  movb 0xc949,0xff1c
0bf680  movb 0xc94a,0xff1c
0bf684  movb RL1,0x104
0bf688  movb 0xd3ef,RL1
0bf68c  mov 0xd416,0xff1c
0bf690  mov 0xd3f0,0xff1c
0bf694  movb 0xd429,0xff1c
0bf698  bclr 0xfd4e.0x8
0bf69a  bclr 0xfd4e.0x7
0bf69c  bclr 0xfd4e.0xa
0bf69e  rets
*/
