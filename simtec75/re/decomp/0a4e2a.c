// lib_sub_sat_s16 @ 0a4e2a  (16 bytes)

/* s16 a - s16 b, clamp 0x8000..0x7FFF */

short lib_sub_sat_s16(short param_1,short param_2)

{
  if (SBORROW2(param_1,param_2)) {
    return (param_1 - param_2 >> 0xf) + -0x8000;
  }
  return param_1 - param_2;
}


/* ---- disassembly ----
0a4e2a  mov r4,r12
0a4e2c  sub r4,r13
0a4e2e  jmpr cc_V,0x0a4e32
0a4e30  rets
0a4e32  LAB_0a4e32: ashr r4,#0xf
0a4e34  add r4,#0x8000
0a4e38  rets
*/
