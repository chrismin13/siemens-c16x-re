// lib_sub_s8_u8_sat_s8 @ 09908c  (18 bytes)

/* s8 a - u8 b -> s8, clamp low -128 */

short lib_sub_s8_u8_sat_s8(short param_1,short param_2)

{
  if (param_1 - param_2 < -0x80) {
    return 0x80;
  }
  return param_1 - param_2;
}


/* ---- disassembly ----
09908c  sub r12,r13
09908e  cmp r12,#0xff80
099092  jmpr cc_SLT,0x099098
099094  mov r4,r12
099096  rets
099098  LAB_099098: movb RL4,#0x80
09909c  rets
*/
