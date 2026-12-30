// lib_mul_s16_u16_shr15_sat @ 098ba0  (60 bytes)

/* s16 a * u16 b >> 15 toward zero, saturated (0x8000 = x1.0) */

ushort lib_mul_s16_u16_shr15_sat(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  if ((param_1 & 0x8000) != 0) {
    uVar1 = (short)((uint)-param_1 * (uint)param_2 >> 0x10) << 1;
    if ((short)uVar1 < 0) {
      return 0x8000;
    }
    return -(uVar1 | (ushort)((uint)-param_1 * (uint)param_2) >> 0xf);
  }
  uVar1 = (short)((uint)param_1 * (uint)param_2 >> 0x10) << 1;
  if ((short)uVar1 < 0) {
    return 0x7fff;
  }
  return uVar1 | (ushort)((uint)param_1 * (uint)param_2) >> 0xf;
}


/* ---- disassembly ----
098ba0  jnb r12.0xf,0x098bc2
098ba4  neg r12
098ba6  mulu r12,r13
098ba8  mov r4,0xfe0c
098bac  shl r4,#0x1
098bae  jmpr cc_N,0x098bbc
098bb0  mov r12,0xfe0e
098bb4  bmov r4.0x0,r12.0xf
098bb8  neg r4
098bba  rets
098bbc  LAB_098bbc: mov r4,#0x8000
098bc0  rets
098bc2  LAB_098bc2: mulu r12,r13
098bc4  mov r4,0xfe0c
098bc8  shl r4,#0x1
098bca  jmpr cc_N,0x098bd6
098bcc  mov r12,0xfe0e
098bd0  bmov r4.0x0,r12.0xf
098bd4  rets
098bd6  LAB_098bd6: mov r4,#0x7fff
098bda  rets
*/
