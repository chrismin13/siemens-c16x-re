// lib_s32_to_u16_sat @ 0a4dc6  (14 bytes)

/* s32 (R13:R12) -> u16: hi=0 -> lo, hi>0 -> 0xFFFF, hi<0 -> 0 */

ushort lib_s32_to_u16_sat(ushort param_1,short param_2)

{
  if (param_2 != 0) {
    return ~(param_2 >> 0xf);
  }
  return param_1;
}


/* ---- disassembly ----
0a4dc6  mov r4,r13
0a4dc8  jmpr cc_NE,0x0a4dce
0a4dca  mov r4,r12
0a4dcc  rets
0a4dce  LAB_0a4dce: ashr r4,#0xf
0a4dd0  cpl r4
0a4dd2  rets
*/
