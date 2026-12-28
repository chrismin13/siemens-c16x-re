// lib_u32_to_u16_sat @ 0a4cae  (14 bytes)

/* u32 (R13:R12) -> u16, clamp 0xFFFF */

undefined2 lib_u32_to_u16_sat(undefined2 param_1,short param_2)

{
  if (param_2 != 0) {
    return 0xffff;
  }
  return param_1;
}


/* ---- disassembly ----
0a4cae  or r13,r13
0a4cb0  jmpr cc_NE,0x0a4cb6
0a4cb2  mov r4,r12
0a4cb4  rets
0a4cb6  LAB_0a4cb6: mov r4,#0xffff
0a4cba  rets
*/
