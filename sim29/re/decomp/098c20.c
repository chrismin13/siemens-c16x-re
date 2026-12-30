// lib_mul_u16_shr16 @ 098c20  (8 bytes)

/* u16 a * u16 b >> 16 (u16 b = 0..1 factor) */

undefined2 lib_mul_u16_shr16(ushort param_1,ushort param_2)

{
  return (short)((uint)param_1 * (uint)param_2 >> 0x10);
}


/* ---- disassembly ----
098c20  mulu r12,r13
098c22  mov r4,0xfe0c
098c26  rets
*/
