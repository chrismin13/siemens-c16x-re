// lam_o2_dn_htr_diag_clr @ 0cf216  (64 bytes)

/* Called by 0b1332 (OBD clear): clears downstream O2 heater diag state 0xCFE8..0xCFF4 and resets
   DTC 0x7E via 0ae4fc */

void lam_o2_dn_htr_diag_clr(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  DAT_00cff4 = 0;
  DAT_00cff0 = 0;
  DAT_00cfee = 0;
  DAT_00cfec = 0;
  DAT_00cfea = 0;
  DAT_00cfe8 = 0;
  DAT_00cff2 = 0;
  obd_fault_report_imm(0x7e,0x90,1);
  uVar1 = DAT_00fdf8;
  uVar3 = PSW;
  uVar2 = DAT_00fdf8;
  DAT_00fdf8 = uVar2 & 0xfff7 | ((uVar3 & 0x40) >> 6) << 3;
  obd_fault_report_imm(0x7e,0,1);
  uVar1 = DAT_00fdf8;
  uVar3 = PSW;
  uVar2 = DAT_00fdf8;
  DAT_00fdf8 = uVar2 & 0xfff7 | ((uVar3 & 0x40) >> 6) << 3;
  return;
}


/* ---- disassembly ----
0cf216  movb 0xcff4,0xff1c
0cf21a  mov 0xcff0,0xff1c
0cf21e  mov 0xcfee,0xff1c
0cf222  mov 0xcfec,0xff1c
0cf226  mov 0xcfea,0xff1c
0cf22a  mov 0xcfe8,0xff1c
0cf22e  mov 0xcff2,0xff1c
0cf232  mov r12,#0x7e
0cf236  mov r13,#0x90
0cf23a  mov r14,#0x1
0cf23c  calls 0x0ae4fc
0cf240  bmov 0xfdf8.0x3,0xff10.0x6
0cf244  mov r12,#0x7e
0cf248  mov r13,#0x0
0cf24a  mov r14,#0x1
0cf24c  calls 0x0ae4fc
0cf250  bmov 0xfdf8.0x3,0xff10.0x6
0cf254  rets
*/
