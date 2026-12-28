// lib_muldiv_s16_u16_u16_trunc_sat @ 0a4a12  (48 bytes)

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
0a4a12  jnb r12.0xf,0x0a4a2e
0a4a16  neg r12
0a4a18  mulu r12,r13
0a4a1a  divlu r14
0a4a1c  jmpr cc_V,0x0a4a28
0a4a1e  mov r4,0xfe0e
0a4a22  jmpr cc_N,0x0a4a28
0a4a24  neg r4
0a4a26  rets
0a4a28  LAB_0a4a28: mov r4,#0x8000
0a4a2c  rets
0a4a2e  LAB_0a4a2e: mulu r12,r13
0a4a30  divlu r14
0a4a32  jmpr cc_V,0x0a4a3c
0a4a34  mov r4,0xfe0e
0a4a38  jmpr cc_N,0x0a4a3c
0a4a3a  rets
0a4a3c  LAB_0a4a3c: mov r4,#0x7fff
0a4a40  rets
*/
