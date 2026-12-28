// lam_o2_thresh_calc @ 0ca6b4  (70 bytes)

/* called by sys_slot_dispatch: computes 90% (0xF592) and 10% (0xF594) O2 voltage thresholds between
   0xF4D4 and 0xF4D2 */

void lam_o2_thresh_calc(void)

{
  short sVar1;
  short sVar2;
  
  sVar1 = DAT_00f4d4;
  if (DAT_00f57c == 0) {
    sVar2 = lib_mul_u16_shr16(DAT_00f4d2 - DAT_00f4d4,0xe666);
    DAT_00f592 = (ushort)(sVar1 + sVar2) >> 6;
    sVar2 = lib_mul_u16_shr16(DAT_00f4d2 - sVar1,0x1999);
    DAT_00f594 = (ushort)(sVar1 + sVar2) >> 6;
  }
  return;
}


/* ---- disassembly ----
0ca6b4  mov r12,0xf57c
0ca6b8  jmpr cc_NE,0x0ca6f8
0ca6ba  mov r12,0xf4d4
0ca6be  mov [-r0],r12
0ca6c0  mov r12,0xf4d2
0ca6c4  mov r13,[r0]
0ca6c6  sub r12,r13
0ca6c8  mov r13,#0xe666
0ca6cc  calls 0x0a4b74
0ca6d0  mov r12,[r0]
0ca6d2  add r12,r4
0ca6d4  shr r12,#0x6
0ca6d6  mov 0xf592,r12
0ca6da  mov r12,[r0+]
0ca6dc  mov [-r0],r12
0ca6de  mov r12,0xf4d2
0ca6e2  mov r13,[r0]
0ca6e4  sub r12,r13
0ca6e6  mov r13,#0x1999
0ca6ea  calls 0x0a4b74
0ca6ee  mov r12,[r0+]
0ca6f0  add r12,r4
0ca6f2  shr r12,#0x6
0ca6f4  mov 0xf594,r12
0ca6f8  LAB_0ca6f8: rets
*/
