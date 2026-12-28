// lib_sub_s16_u16_sat_s16 @ 0a4e3a  (16 bytes)

/* s16 a - u16 b -> s16, clamp low 0x8000 */

short lib_sub_s16_u16_sat_s16(short param_1,short param_2)

{
  if (param_1 < param_1 - param_2) {
    return -0x8000;
  }
  return param_1 - param_2;
}


/* ---- disassembly ----
0a4e3a  mov r4,r12
0a4e3c  sub r4,r13
0a4e3e  cmp r12,r4
0a4e40  jmpr cc_SLT,0x0a4e44
0a4e42  rets
0a4e44  LAB_0a4e44: mov r4,#0x8000
0a4e48  rets
*/
