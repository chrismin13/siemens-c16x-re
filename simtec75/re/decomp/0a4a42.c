// lib_mul_s16_u16_shr16 @ 0a4a42  (24 bytes)

/* s16 a * u16 b >> 16 toward zero (u16 b = 0..1 factor) */

short lib_mul_s16_u16_shr16(ushort param_1,ushort param_2)

{
  if ((param_1 & 0x8000) == 0) {
    return (short)((uint)param_2 * (uint)param_1 >> 0x10);
  }
  return -(short)((uint)-param_1 * (uint)param_2 >> 0x10);
}


/* ---- disassembly ----
0a4a42  jnb r12.0xf,0x0a4a52
0a4a46  neg r12
0a4a48  mulu r12,r13
0a4a4a  mov r4,0xfe0c
0a4a4e  neg r4
0a4a50  rets
0a4a52  LAB_0a4a52: mulu r13,r12
0a4a54  mov r4,0xfe0c
0a4a58  rets
*/
