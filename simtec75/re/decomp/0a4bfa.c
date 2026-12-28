// lib_mul_sat_u16 @ 0a4bfa  (16 bytes)

/* u16 a * u16 b, clamp 0xFFFF */

undefined2 lib_mul_sat_u16(ushort param_1,ushort param_2)

{
  if (0xffff < (uint)param_1 * (uint)param_2) {
    return 0xffff;
  }
  return (short)((uint)param_1 * (uint)param_2);
}


/* ---- disassembly ----
0a4bfa  mulu r12,r13
0a4bfc  jmpr cc_V,0x0a4c04
0a4bfe  mov r4,0xfe0e
0a4c02  rets
0a4c04  LAB_0a4c04: mov r4,#0xffff
0a4c08  rets
*/
