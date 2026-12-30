// lam_o2_down_resp_boot_init @ 0ce8d4  (62 bytes)

/* Boot init (0dd90c): copies NVM downstream O2 response scores 0xC356/58 -> 0xD1F0/F2, initializes
   SMs 0xCFD0/E6, resets DTCs 0x75/0x76 via 0ae63c */

void lam_o2_down_resp_boot_init(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  DAT_00f6d6 = 0xffff;
  DAT_00cfd0 = 2;
  uVar1 = DAT_00c356;
  DAT_00d1f0 = uVar1;
  DAT_00cfe6 = 1;
  uVar2 = DAT_00c358;
  DAT_00d1f2 = uVar2;
  uVar3 = v_obd_lam_psp_flags;
  v_obd_lam_psp_flags = uVar3 & 0xffef;
  uVar3 = v_obd_lam_psp_flags;
  v_obd_lam_psp_flags = uVar3 & 0xffdf;
  uVar3 = DAT_00cfce;
  DAT_00cfce = uVar3 & 0xfeff;
  obd_fault_status_clr(0x76);
  obd_fault_status_clr(0x75);
  return;
}


/* ---- disassembly ----
0ce8d4  mov 0xf6d6,0xff1e
0ce8d8  movb RL4,#0x2
0ce8da  movb 0xcfd0,RL4
0ce8de  movb RL5,0xc356
0ce8e2  movb 0xd1f0,RL5
0ce8e6  movb RL3,#0x1
0ce8e8  movb 0xcfe6,RL3
0ce8ec  mov r4,0xc358
0ce8f0  mov 0xd1f2,r4
0ce8f4  bclr 0xfd5e.0x4
0ce8f6  bclr 0xfd5e.0x5
0ce8f8  mov r5,#0xfeff
0ce8fc  and 0xcfce,r5
0ce900  mov r12,#0x76
0ce904  calls 0x0ae63c
0ce908  mov r12,#0x75
0ce90c  calls 0x0ae63c
0ce910  rets
*/
