// lib_mul_u16_shr16 @ 0a4b74  (8 bytes)

/* u16 a * u16 b >> 16 (u16 b = 0..1 factor) */

undefined2 lib_mul_u16_shr16(ushort param_1,ushort param_2)

{
  return (short)((uint)param_1 * (uint)param_2 >> 0x10);
}


/* ---- disassembly ----
0a4b74  mulu r12,r13
0a4b76  mov r4,0xfe0c
0a4b7a  rets
*/
