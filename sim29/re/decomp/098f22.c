// lib_s32_to_s16_sat @ 098f22  (20 bytes)

/* s32 (R13:R12) -> s16 saturated */

short lib_s32_to_s16_sat(short param_1,ushort param_2)

{
  if (param_2 != param_1 >> 0xf) {
    return (param_2 >> 0xf) + 0x7fff;
  }
  return param_1;
}


/* ---- disassembly ----
098f22  mov r4,r12
098f24  ashr r12,#0xf
098f26  cmp r13,r12
098f28  jmpr cc_NE,0x098f2c
098f2a  rets
098f2c  LAB_098f2c: mov r4,#0x7fff
098f30  shl r13,#0x1
098f32  addc r4,#0x0
098f34  rets
*/
