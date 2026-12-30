// lib_muldiv_s16_u16_u16_trunc_sat @ 098b66  (48 bytes)

/* s16 a * u16 b / u16 c toward zero, saturated */

short lib_muldiv_s16_u16_u16_trunc_sat(ushort param_1,ushort param_2,ushort param_3)

{
  short sVar1;
  uint uVar2;
  
  if ((param_1 & 0x8000) != 0) {
    uVar2 = ((uint)-param_1 * (uint)param_2) / (uint)param_3;
    sVar1 = (short)uVar2;
    if ((param_3 != 0 && uVar2 < 0x10000) && (-1 < sVar1)) {
      return -sVar1;
    }
    return -0x8000;
  }
  uVar2 = ((uint)param_1 * (uint)param_2) / (uint)param_3;
  sVar1 = (short)uVar2;
  if ((param_3 != 0 && uVar2 < 0x10000) && (-1 < sVar1)) {
    return sVar1;
  }
  return 0x7fff;
}


/* ---- disassembly ----
098b66  jnb r12.0xf,0x098b82
098b6a  neg r12
098b6c  mulu r12,r13
098b6e  divlu r14
098b70  jmpr cc_V,0x098b7c
098b72  mov r4,0xfe0e
098b76  jmpr cc_N,0x098b7c
098b78  neg r4
098b7a  rets
098b7c  LAB_098b7c: mov r4,#0x8000
098b80  rets
098b82  LAB_098b82: mulu r12,r13
098b84  divlu r14
098b86  jmpr cc_V,0x098b90
098b88  mov r4,0xfe0e
098b8c  jmpr cc_N,0x098b90
098b8e  rets
098b90  LAB_098b90: mov r4,#0x7fff
098b94  rets
*/
