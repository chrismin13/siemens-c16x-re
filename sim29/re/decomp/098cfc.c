// lib_mul_s16_u16_shr16 @ 098cfc  (24 bytes)

/* s16 a * u16 b >> 16 toward zero (u16 b = 0..1 factor) */

short lib_mul_s16_u16_shr16(ushort param_1,ushort param_2)

{
  if ((param_1 & 0x8000) == 0) {
    return (short)((uint)param_2 * (uint)param_1 >> 0x10);
  }
  return -(short)((uint)-param_1 * (uint)param_2 >> 0x10);
}


/* ---- disassembly ----
098cfc  jnb r12.0xf,0x098d0c
098d00  neg r12
098d02  mulu r12,r13
098d04  mov r4,0xfe0c
098d08  neg r4
098d0a  rets
098d0c  LAB_098d0c: mulu r13,r12
098d0e  mov r4,0xfe0c
098d12  rets
*/
