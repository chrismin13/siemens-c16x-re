// lib_add_u16_s16_sat_s16 @ 0a4280  (16 bytes)

/* u16 a + s16 b -> s16, clamp high to 0x7FFF */

short lib_add_u16_s16_sat_s16(short param_1,short param_2)

{
  if (param_1 + param_2 < param_2) {
    return 0x7fff;
  }
  return param_1 + param_2;
}


/* ---- disassembly ----
0a4280  add r12,r13
0a4282  cmp r12,r13
0a4284  jmpr cc_SLT,0x0a428a
0a4286  mov r4,r12
0a4288  rets
0a428a  LAB_0a428a: mov r4,#0x7fff
0a428e  rets
*/
