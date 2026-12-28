// lib_mul_u16_shr16n @ 0a4b48  (10 bytes)

/* u16 a * u16 b >> (16 + n), n=R14 */

ushort lib_mul_u16_shr16n(ushort param_1,ushort param_2,short param_3)

{
  return (ushort)((uint)param_1 * (uint)param_2 >> 0x10) >> param_3;
}


/* ---- disassembly ----
0a4b48  mulu r12,r13
0a4b4a  mov r4,0xfe0c
0a4b4e  shr r4,r14
0a4b50  rets
*/
