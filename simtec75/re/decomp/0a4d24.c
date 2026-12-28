// lib_abs_s16 @ 0a4d24  (10 bytes)

/* abs(s16) (0x8000 stays 0x8000) */

short lib_abs_s16(short param_1)

{
  if (param_1 < 0) {
    return -param_1;
  }
  return param_1;
}


/* ---- disassembly ----
0a4d24  mov r4,r12
0a4d26  jmpr cc_N,0x0a4d2a
0a4d28  rets
0a4d2a  LAB_0a4d2a: neg r4
0a4d2c  rets
*/
