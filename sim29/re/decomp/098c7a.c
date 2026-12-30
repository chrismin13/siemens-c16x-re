// lib_mul_s16_u16_shr16n @ 098c7a  (28 bytes)

/* s16 a * u16 b >> (16 + n) toward zero, n=R14 */

ushort lib_mul_s16_u16_shr16n(ushort param_1,ushort param_2,short param_3)

{
  if ((param_1 & 0x8000) == 0) {
    return (ushort)((uint)param_1 * (uint)param_2 >> 0x10) >> param_3;
  }
  return -((ushort)((uint)-param_1 * (uint)param_2 >> 0x10) >> param_3);
}


/* ---- disassembly ----
098c7a  jnb r12.0xf,0x098c8c
098c7e  neg r12
098c80  mulu r12,r13
098c82  mov r4,0xfe0c
098c86  shr r4,r14
098c88  neg r4
098c8a  rets
098c8c  LAB_098c8c: mulu r12,r13
098c8e  mov r4,0xfe0c
098c92  shr r4,r14
098c94  rets
*/
