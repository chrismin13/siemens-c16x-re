// lib_mul_s16_u16_shr15_sat @ 0a4a5a  (60 bytes)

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
0a4a5a  jnb r12.0xf,0x0a4a7c
0a4a5e  neg r12
0a4a60  mulu r12,r13
0a4a62  mov r4,0xfe0c
0a4a66  shl r4,#0x1
0a4a68  jmpr cc_N,0x0a4a76
0a4a6a  mov r12,0xfe0e
0a4a6e  bmov r4.0x0,r12.0xf
0a4a72  neg r4
0a4a74  rets
0a4a76  LAB_0a4a76: mov r4,#0x8000
0a4a7a  rets
0a4a7c  LAB_0a4a7c: mulu r12,r13
0a4a7e  mov r4,0xfe0c
0a4a82  shl r4,#0x1
0a4a84  jmpr cc_N,0x0a4a90
0a4a86  mov r12,0xfe0e
0a4a8a  bmov r4.0x0,r12.0xf
0a4a8e  rets
0a4a90  LAB_0a4a90: mov r4,#0x7fff
0a4a94  rets
*/
