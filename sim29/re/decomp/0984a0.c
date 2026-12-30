// lib_add_u8_s8_sat_s8 @ 0984a0  (18 bytes)

/* u8 a + s8 b -> s8, clamp high to 127 */

short lib_add_u8_s8_sat_s8(short param_1,short param_2)

{
  if (0x7f < param_1 + param_2) {
    return 0x7f;
  }
  return param_1 + param_2;
}


/* ---- disassembly ----
0984a0  add r12,r13
0984a2  cmp r12,#0x7f
0984a6  jmpr cc_SGT,0x0984ac
0984a8  mov r4,r12
0984aa  rets
0984ac  LAB_0984ac: movb RL4,#0x7f
0984b0  rets
*/
