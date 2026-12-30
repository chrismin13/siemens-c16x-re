// lib_muldiv_s16_trunc_sat @ 098dd2  (30 bytes)

/* s16 a * s16 b / s16 c (DIVL, truncated toward zero), saturated */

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
098dd2  mul r12,r13
098dd4  divl r14
098dd6  jmpr cc_V,0x098dde
098dd8  mov r4,0xfe0e
098ddc  rets
098dde  LAB_098dde: bcmp r12.0xf,r13.0xf
098de2  jmpr cc_N,0x098dea
098de4  mov r4,#0x7fff
098de8  rets
098dea  LAB_098dea: mov r4,#0x8000
098dee  rets
*/
