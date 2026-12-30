// lib_clamp_u16 @ 098a20  (20 bytes)

/* clamp u16 x (R12) to [lo R13, hi R14]; hi tested first */

ushort lib_clamp_u16(ushort param_1,ushort param_2,ushort param_3)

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
098a20  cmp r12,r14
098a22  jmpr cc_NC,0x098a2c
098a24  cmp r12,r13
098a26  jmpr cc_C,0x098a30
098a28  mov r4,r12
098a2a  rets
098a2c  LAB_098a2c: mov r4,r14
098a2e  rets
098a30  LAB_098a30: mov r4,r13
098a32  rets
*/
