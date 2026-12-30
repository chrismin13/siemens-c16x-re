// lib_add_sat_s16 @ 0984b2  (16 bytes)

/* s16 a + s16 b, clamp 0x8000..0x7FFF */

short lib_add_sat_s16(short param_1,short param_2)

{
  if (SCARRY2(param_1,param_2)) {
    return (param_1 + param_2 >> 0xf) + -0x8000;
  }
  return param_1 + param_2;
}


/* ---- disassembly ----
0984b2  mov r4,r12
0984b4  add r4,r13
0984b6  jmpr cc_V,0x0984ba
0984b8  rets
0984ba  LAB_0984ba: ashr r4,#0xf
0984bc  add r4,#0x8000
0984c0  rets
*/
