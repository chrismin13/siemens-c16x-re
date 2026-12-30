// lib_absdiff_u8 @ 0990e2  (10 bytes)

/* abs(u8 a - u8 b) -> u8 */

short lib_absdiff_u8(short param_1,short param_2)

{
  param_1 = param_1 - param_2;
  if (param_1 < 0) {
    param_1 = -param_1;
  }
  return param_1;
}


/* ---- disassembly ----
0990e2  sub r12,r13
0990e4  jmpr cc_NN,0x0990e8
0990e6  neg r12
0990e8  LAB_0990e8: mov r4,r12
0990ea  rets
*/
