// lib_clamp_s16 @ 0989e8  (20 bytes)

/* clamp s16 x (R12) to [lo R13, hi R14]; hi tested first */

short lib_clamp_s16(short param_1,short param_2,short param_3)

{
  if (param_3 <= param_1) {
    return param_3;
  }
  if (param_1 < param_2) {
    return param_2;
  }
  return param_1;
}


/* ---- disassembly ----
0989e8  cmp r12,r14
0989ea  jmpr cc_SGE,0x0989f4
0989ec  cmp r12,r13
0989ee  jmpr cc_SLT,0x0989f8
0989f0  mov r4,r12
0989f2  rets
0989f4  LAB_0989f4: mov r4,r14
0989f6  rets
0989f8  LAB_0989f8: mov r4,r13
0989fa  rets
*/
