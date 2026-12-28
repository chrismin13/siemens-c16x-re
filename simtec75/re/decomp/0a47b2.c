// lib_ratelim_u16 @ 0a47b2  (36 bytes)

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
0a47b2  mov r5,r12
0a47b4  cmp r12,r13
0a47b6  jmpr cc_UGT,0x0a47be
0a47b8  jmpr cc_C,0x0a47ca
0a47ba  LAB_0a47ba: mov r4,r5
0a47bc  rets
0a47be  LAB_0a47be: sub r12,r13
0a47c0  cmp r12,r14
0a47c2  jmpr cc_ULE,0x0a47ba
0a47c4  mov r4,r13
0a47c6  add r4,r14
0a47c8  rets
0a47ca  LAB_0a47ca: mov r4,r13
0a47cc  sub r13,r12
0a47ce  cmp r13,r14
0a47d0  jmpr cc_ULE,0x0a47ba
0a47d2  sub r4,r14
0a47d4  rets
*/
