// lib_add_u16_s16_sat_s16 @ 098570  (16 bytes)

/* u16 a + s16 b -> s16, clamp high to 0x7FFF */

short lib_add_u16_s16_sat_s16(short param_1,short param_2)

{
  if (param_1 + param_2 < param_2) {
    return 0x7fff;
  }
  return param_1 + param_2;
}


/* ---- disassembly ----
098570  add r12,r13
098572  cmp r12,r13
098574  jmpr cc_SLT,0x09857a
098576  mov r4,r12
098578  rets
09857a  LAB_09857a: mov r4,#0x7fff
09857e  rets
*/
