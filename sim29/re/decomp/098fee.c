// lib_abs_s16_sat @ 098fee  (12 bytes)

/* abs(s16) saturated (0x8000 -> 0x7FFF) */

short lib_abs_s16_sat(short param_1)

{
  if (param_1 < 0) {
    if (param_1 == 0 || param_1 == -0x8000) {
      param_1 = param_1 + 1;
    }
    param_1 = -param_1;
  }
  return param_1;
}


/* ---- disassembly ----
098fee  mov r4,r12
098ff0  jmpr cc_NN,0x098ff8
098ff2  jmpr cc_NET,0x098ff6
098ff4  add r4,#0x1
098ff6  LAB_098ff6: neg r4
098ff8  LAB_098ff8: rets
*/
