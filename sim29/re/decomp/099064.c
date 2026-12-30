// lib_sub_sat_u8 @ 099064  (12 bytes)

/* u8 a - u8 b, clamp 0 */

short lib_sub_sat_u8(ushort param_1,ushort param_2)

{
  if (param_1 < param_2) {
    return 0;
  }
  return param_1 - param_2;
}


/* ---- disassembly ----
099064  sub r12,r13
099066  jmpr cc_C,0x09906c
099068  mov r4,r12
09906a  rets
09906c  LAB_09906c: movb RL4,#0x0
09906e  rets
*/
