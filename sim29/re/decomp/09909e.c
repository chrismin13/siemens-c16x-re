// lib_sub_sat_u16 @ 09909e  (12 bytes)

/* u16 a - u16 b, clamp 0 */

short lib_sub_sat_u16(ushort param_1,ushort param_2)

{
  if (param_1 < param_2) {
    return 0;
  }
  return param_1 - param_2;
}


/* ---- disassembly ----
09909e  sub r12,r13
0990a0  jmpr cc_C,0x0990a6
0990a2  mov r4,r12
0990a4  rets
0990a6  LAB_0990a6: mov r4,#0x0
0990a8  rets
*/
