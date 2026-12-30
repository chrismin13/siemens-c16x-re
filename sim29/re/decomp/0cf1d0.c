// lam_o2_up_htr_diag_clr @ 0cf1d0  (70 bytes)

/* Called by 0b1332 (OBD clear): clears upstream O2 heater diag state 0xCFF6..0xD002 and resets DTC
   0x7D via 0ae4fc */

void lam_o2_up_htr_diag_clr(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  DAT_00d000 = 0;
  DAT_00cffc = 0;
  DAT_00cffa = 0;
  DAT_00cff8 = 0;
  DAT_00cff6 = 0;
  DAT_00cffe = 0;
  DAT_00d002 = 0;
  obd_fault_report_imm(0x7d,0x90,1);
  uVar1 = DAT_00fdf8;
  uVar3 = PSW;
  uVar2 = DAT_00fdf8;
  DAT_00fdf8 = uVar2 & 0xfffb | ((uVar3 & 0x40) >> 6) << 2;
  obd_fault_report_imm(0x7d,0,1);
  uVar1 = DAT_00fdf8;
  uVar3 = PSW;
  uVar2 = DAT_00fdf8;
  DAT_00fdf8 = uVar2 & 0xfffb | ((uVar3 & 0x40) >> 6) << 2;
  return;
}


/* ---- disassembly ----
0cf1d0  mov [-r0],r9
0cf1d2  mov r9,#0x90
0cf1d6  movb 0xd000,0xff1c
0cf1da  mov 0xcffc,0xff1c
0cf1de  mov 0xcffa,0xff1c
0cf1e2  mov 0xcff8,0xff1c
0cf1e6  mov 0xcff6,0xff1c
0cf1ea  mov 0xcffe,0xff1c
0cf1ee  mov 0xd002,0xff1c
0cf1f2  mov r12,#0x7d
0cf1f6  mov r13,r9
0cf1f8  mov r14,#0x1
0cf1fa  calls 0x0ae4fc
0cf1fe  bmov 0xfdf8.0x2,0xff10.0x6
0cf202  mov r12,#0x7d
0cf206  mov r13,#0x0
0cf208  mov r14,#0x1
0cf20a  calls 0x0ae4fc
0cf20e  bmov 0xfdf8.0x2,0xff10.0x6
0cf212  mov r9,[r0+]
0cf214  rets
*/
