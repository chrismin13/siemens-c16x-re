// lib_ratelim_u16 @ 098a88  (36 bytes)

/* u16 rate limiter: target R12 limited to prev R13 +/- step R14 */

ushort lib_ratelim_u16(ushort param_1,ushort param_2,ushort param_3)

{
  if (param_2 < param_1) {
    if (param_3 < param_1 - param_2) {
      return param_2 + param_3;
    }
  }
  else if ((param_1 < param_2) && (param_3 < param_2 - param_1)) {
    return param_2 - param_3;
  }
  return param_1;
}


/* ---- disassembly ----
098a88  mov r5,r12
098a8a  cmp r12,r13
098a8c  jmpr cc_UGT,0x098a94
098a8e  jmpr cc_C,0x098aa0
098a90  LAB_098a90: mov r4,r5
098a92  rets
098a94  LAB_098a94: sub r12,r13
098a96  cmp r12,r14
098a98  jmpr cc_ULE,0x098a90
098a9a  mov r4,r13
098a9c  add r4,r14
098a9e  rets
098aa0  LAB_098aa0: mov r4,r13
098aa2  sub r13,r12
098aa4  cmp r13,r14
098aa6  jmpr cc_ULE,0x098a90
098aa8  sub r4,r14
098aaa  rets
*/
