// lib_sub_sat_u16 @ 0a4eb2  (12 bytes)

/* u16 a - u16 b, clamp 0 */

short lib_sub_sat_u16(ushort param_1,ushort param_2)

{
  if (param_1 < param_2) {
    return 0;
  }
  return param_1 - param_2;
}


/* ---- disassembly ----
0a4eb2  sub r12,r13
0a4eb4  jmpr cc_C,0x0a4eba
0a4eb6  mov r4,r12
0a4eb8  rets
0a4eba  LAB_0a4eba: mov r4,#0x0
0a4ebc  rets
*/
