// lib_abs_s16 @ 098f44  (10 bytes)

/* abs(s16) (0x8000 stays 0x8000) */

short lib_abs_s16(short param_1)

{
  if (param_1 < 0) {
    return -param_1;
  }
  return param_1;
}


/* ---- disassembly ----
098f44  mov r4,r12
098f46  jmpr cc_N,0x098f4a
098f48  rets
098f4a  LAB_098f4a: neg r4
098f4c  rets
*/
