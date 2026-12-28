// lib_s32_to_s16_sat @ 0a4c66  (20 bytes)

/* s32 (R13:R12) -> s16 saturated */

short lib_s32_to_s16_sat(short param_1,ushort param_2)

{
  if (param_2 != param_1 >> 0xf) {
    return (param_2 >> 0xf) + 0x7fff;
  }
  return param_1;
}


/* ---- disassembly ----
0a4c66  mov r4,r12
0a4c68  ashr r12,#0xf
0a4c6a  cmp r13,r12
0a4c6c  jmpr cc_NE,0x0a4c70
0a4c6e  rets
0a4c70  LAB_0a4c70: mov r4,#0x7fff
0a4c74  shl r13,#0x1
0a4c76  addc r4,#0x0
0a4c78  rets
*/
