// lib_ratelim_up_s16 @ 0989d2  (22 bytes)

/* s16 rate limiter, rising only: min(target, prev+step) */

short lib_ratelim_up_s16(short param_1,short param_2,ushort param_3)

{
  if ((param_2 < param_1) && (param_3 < (ushort)(param_1 - param_2))) {
    return param_2 + param_3;
  }
  return param_1;
}


/* ---- disassembly ----
0989d2  mov r5,r12
0989d4  cmp r12,r13
0989d6  jmpr cc_SGT,0x0989dc
0989d8  LAB_0989d8: mov r4,r5
0989da  rets
0989dc  LAB_0989dc: sub r12,r13
0989de  cmp r12,r14
0989e0  jmpr cc_ULE,0x0989d8
0989e2  mov r4,r13
0989e4  add r4,r14
0989e6  rets
*/
