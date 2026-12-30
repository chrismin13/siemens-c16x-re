// lam_o2_down_resp_kl15_init @ 0ce912  (118 bytes)

/* KL15 init (0ddb62): restores 0xD1F0/F2 -> 0xC356/58, clears downstream O2 response SM RAM
   0xCFD2..E6, resets DTCs 0x75/0x76 via 0ae63c */

void lam_o2_down_resp_kl15_init(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  
  DAT_00f6d6 = 0xffff;
  uVar2 = DAT_00d1f0;
  DAT_00c356 = uVar2;
  DAT_00cfd2 = 0;
  DAT_00cfd6 = 0;
  DAT_00cfd7 = 0;
  DAT_00cfd8 = 0;
  DAT_00cfda = 0;
  DAT_00cfdc = 0;
  uVar1 = DAT_00cfce;
  DAT_00cfce = uVar1 & 0xffdf;
  DAT_00cfd0 = 2;
  uVar3 = DAT_00d1f2;
  DAT_00c358 = uVar3;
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
  obd_fault_status_clr(0x76);
  obd_fault_status_clr(0x75);
  return;
}


/* ---- disassembly ----
0ce912  mov 0xf6d6,0xff1e
0ce916  movb RL4,0xd1f0
0ce91a  movb 0xc356,RL4
0ce91e  mov 0xcfd2,0xff1c
0ce922  movb 0xcfd6,0xff1c
0ce926  movb 0xcfd7,0xff1c
0ce92a  mov 0xcfd8,0xff1c
0ce92e  movb 0xcfda,0xff1c
0ce932  mov 0xcfdc,0xff1c
0ce936  mov r4,#0xffdf
0ce93a  and 0xcfce,r4
0ce93e  movb RL4,#0x2
0ce940  movb 0xcfd0,RL4
0ce944  mov r4,0xd1f2
0ce948  mov 0xc358,r4
0ce94c  mov 0xcfe2,0xff1c
0ce950  movb 0xcfe0,0xff1c
0ce954  mov 0xcfe4,0xff1c
0ce958  mov 0xcfde,0xff1c
0ce95c  movb RL4,#0x1
0ce95e  movb 0xcfe6,RL4
0ce962  mov r4,#0xffbf
0ce966  and 0xcfce,r4
0ce96a  bclr 0xfd5e.0x4
0ce96c  bclr 0xfd5e.0x5
0ce96e  mov r4,#0xfeff
0ce972  and 0xcfce,r4
0ce976  mov r12,#0x76
0ce97a  calls 0x0ae63c
0ce97e  mov r12,#0x75
0ce982  calls 0x0ae63c
0ce986  rets
*/
