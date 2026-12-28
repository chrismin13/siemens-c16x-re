// lib_muldiv_s16_trunc_sat @ 0a48dc  (30 bytes)

/* s16 a * s16 b / s16 c (DIVL, truncated toward zero), saturated by sign(a*b) */

short lib_muldiv_s16_trunc_sat(short param_1,short param_2,short param_3)

{
  short sVar1;
  int iVar2;
  
  iVar2 = ((int)param_1 * (int)param_2) / (int)param_3;
  sVar1 = (short)iVar2;
  if (param_3 != 0 && iVar2 == sVar1) {
    return sVar1;
  }
  if ((bool)((byte)((byte)((ushort)param_1 >> 8) ^ (byte)((ushort)param_2 >> 8)) >> 7)) {
    return -0x8000;
  }
  return 0x7fff;
}


/* ---- disassembly ----
0a48dc  mul r12,r13
0a48de  divl r14
0a48e0  jmpr cc_V,0x0a48e8
0a48e2  mov r4,0xfe0e
0a48e6  rets
0a48e8  LAB_0a48e8: bcmp r12.0xf,r13.0xf
0a48ec  jmpr cc_N,0x0a48f4
0a48ee  mov r4,#0x7fff
0a48f2  rets
0a48f4  LAB_0a48f4: mov r4,#0x8000
0a48f8  rets
*/
