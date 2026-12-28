// lib_ratelim_dn_s16 @ 0a47ec  (20 bytes)

/* s16 rate limiter, falling only: max(target, prev-step) */

short lib_ratelim_dn_s16(short param_1,short param_2,ushort param_3)

{
  if ((param_1 < param_2) && (param_3 < (ushort)(param_2 - param_1))) {
    return param_2 - param_3;
  }
  return param_1;
}


/* ---- disassembly ----
0a47ec  cmp r13,r12
0a47ee  jmpr cc_SGT,0x0a47f4
0a47f0  LAB_0a47f0: mov r4,r12
0a47f2  rets
0a47f4  LAB_0a47f4: mov r4,r13
0a47f6  sub r13,r12
0a47f8  cmp r13,r14
0a47fa  jmpr cc_ULE,0x0a47f0
0a47fc  sub r4,r14
0a47fe  rets
*/
