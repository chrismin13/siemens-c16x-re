// lib_clamp_u8 @ 098a74  (20 bytes)

/* clamp u8/u16 x (R12) to [lo R13, hi R14] (identical code to lib_clamp_u16) */

ushort lib_clamp_u8(ushort param_1,ushort param_2,ushort param_3)

{
  if (param_3 <= param_1) {
    return param_3;
  }
  if (param_1 < param_2) {
    return param_2;
  }
  return param_1;
}


/* ---- disassembly ----
098a74  cmp r12,r14
098a76  jmpr cc_NC,0x098a80
098a78  cmp r12,r13
098a7a  jmpr cc_C,0x098a84
098a7c  mov r4,r12
098a7e  rets
098a80  LAB_098a80: mov r4,r14
098a82  rets
098a84  LAB_098a84: mov r4,r13
098a86  rets
*/
