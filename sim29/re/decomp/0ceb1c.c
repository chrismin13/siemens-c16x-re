// lam_o2_down_resp_clear_cb @ 0ceb1c  (94 bytes)

/* Called by 0b1228 (OBD clear): zeros NVM scores 0xC356/58 and downstream O2 response SM RAM
   0xCFD0..E6 */

void lam_o2_down_resp_clear_cb(void)

{
  ushort uVar1;
  
  DAT_00c356 = 0;
  DAT_00f6d6 = 0xffff;
  DAT_00cfd2 = 0;
  DAT_00cfd6 = 0;
  DAT_00cfd7 = 0;
  DAT_00cfd8 = 0;
  DAT_00cfda = 0;
  DAT_00cfdc = 0;
  uVar1 = DAT_00cfce;
  DAT_00cfce = uVar1 & 0xffdf;
  DAT_00cfd0 = 2;
  DAT_00c358 = 0;
  DAT_00cfe2 = 0;
  DAT_00cfe0 = 0;
  DAT_00cfe4 = 0;
  DAT_00cfde = 0;
  DAT_00cfe6 = 1;
  uVar1 = DAT_00cfce;
  DAT_00cfce = uVar1 & 0xffbf;
  uVar1 = v_obd_lam_psp_flags;
  v_obd_lam_psp_flags = uVar1 & 0xffef;
  uVar1 = v_obd_lam_psp_flags;
  v_obd_lam_psp_flags = uVar1 & 0xffdf;
  uVar1 = DAT_00cfce;
  DAT_00cfce = uVar1 & 0xfeff;
  return;
}


/* ---- disassembly ----
0ceb1c  movb 0xc356,0xff1c
0ceb20  mov 0xf6d6,0xff1e
0ceb24  mov 0xcfd2,0xff1c
0ceb28  movb 0xcfd6,0xff1c
0ceb2c  movb 0xcfd7,0xff1c
0ceb30  mov 0xcfd8,0xff1c
0ceb34  movb 0xcfda,0xff1c
0ceb38  mov 0xcfdc,0xff1c
0ceb3c  mov r4,#0xffdf
0ceb40  and 0xcfce,r4
0ceb44  movb RL4,#0x2
0ceb46  movb 0xcfd0,RL4
0ceb4a  mov 0xc358,0xff1c
0ceb4e  mov 0xcfe2,0xff1c
0ceb52  movb 0xcfe0,0xff1c
0ceb56  mov 0xcfe4,0xff1c
0ceb5a  mov 0xcfde,0xff1c
0ceb5e  movb RL5,#0x1
0ceb60  movb 0xcfe6,RL5
0ceb64  mov r4,#0xffbf
0ceb68  and 0xcfce,r4
0ceb6c  bclr 0xfd5e.0x4
0ceb6e  bclr 0xfd5e.0x5
0ceb70  mov r4,#0xfeff
0ceb74  and 0xcfce,r4
0ceb78  rets
*/
