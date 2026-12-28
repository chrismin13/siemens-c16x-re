// lib_add_sat_s16 @ 0a4270  (16 bytes)

/* s16 a + s16 b, clamp 0x8000..0x7FFF (V flag) */

short lib_add_sat_s16(short param_1,short param_2)

{
  if (SCARRY2(param_1,param_2)) {
    return (param_1 + param_2 >> 0xf) + -0x8000;
  }
  return param_1 + param_2;
}


/* ---- disassembly ----
0a4270  mov r4,r12
0a4272  add r4,r13
0a4274  jmpr cc_V,0x0a4278
0a4276  rets
0a4278  LAB_0a4278: ashr r4,#0xf
0a427a  add r4,#0x8000
0a427e  rets
*/
