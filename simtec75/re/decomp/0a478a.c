// lib_clamp_u16 @ 0a478a  (20 bytes)

/* clamp u16 x to [lo, hi]; hi tested first */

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
0a478a  cmp r12,r14
0a478c  jmpr cc_NC,0x0a4796
0a478e  cmp r12,r13
0a4790  jmpr cc_C,0x0a479a
0a4792  mov r4,r12
0a4794  rets
0a4796  LAB_0a4796: mov r4,r14
0a4798  rets
0a479a  LAB_0a479a: mov r4,r13
0a479c  rets
*/
