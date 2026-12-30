// lib_shl2_sat_s16 @ 098e9a  (30 bytes)

/* s16 x << 2, saturated */

short lib_shl2_sat_s16(short param_1)

{
  if (param_1 < -0x2000) {
    return -0x8000;
  }
  if (param_1 < 0x2000) {
    return param_1 << 2;
  }
  return 0x7fff;
}


/* ---- disassembly ----
098e9a  cmp r12,#0xe000
098e9e  jmpr cc_SGE,0x098ea6
098ea0  mov r4,#0x8000
098ea4  rets
098ea6  LAB_098ea6: cmp r12,#0x2000
098eaa  jmpr cc_SLT,0x098eb2
098eac  mov r4,#0x7fff
098eb0  rets
098eb2  LAB_098eb2: shl r12,#0x2
098eb4  mov r4,r12
098eb6  rets
*/
