// lib_mul_u16_shr16_dup @ 0a4afa  (8 bytes)

/* u16 a * u16 b >> 16 (duplicate of 0a4b74) */

undefined2 lib_mul_u16_shr16_dup(ushort param_1,ushort param_2)

{
  return (short)((uint)param_1 * (uint)param_2 >> 0x10);
}


/* ---- disassembly ----
0a4afa  mulu r12,r13
0a4afc  mov r4,0xfe0c
0a4b00  rets
*/
