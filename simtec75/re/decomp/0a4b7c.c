// lib_mul_u16_shr15_sat @ 0a4b7c  (26 bytes)

/* u16 a * u16 b >> 15, clamp 0xFFFF (0x8000 = x1.0) */

ushort lib_mul_u16_shr15_sat(ushort param_1,ushort param_2)

{
  int iVar1;
  
  iVar1 = (uint)param_1 * (uint)param_2;
  if (iVar1 < 0) {
    return 0xffff;
  }
  return (short)((uint)iVar1 >> 0x10) << 1 | (ushort)iVar1 >> 0xf;
}


/* ---- disassembly ----
0a4b7c  mulu r12,r13
0a4b7e  mov r4,0xfe0c
0a4b82  jmpr cc_N,0x0a4b90
0a4b84  shl r4,#0x1
0a4b86  mov r12,0xfe0e
0a4b8a  bmov r4.0x0,r12.0xf
0a4b8e  rets
0a4b90  LAB_0a4b90: mov r4,#0xffff
0a4b94  rets
*/
