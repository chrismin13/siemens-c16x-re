// lib_ratelim_up_s16 @ 0a47d6  (22 bytes)

/* s16 rate limiter, rising only: min(target, prev+step) */

short lib_ratelim_up_s16(short param_1,short param_2,ushort param_3)

{
  if ((param_2 < param_1) && (param_3 < (ushort)(param_1 - param_2))) {
    return param_2 + param_3;
  }
  return param_1;
}


/* ---- disassembly ----
0a47d6  mov r5,r12
0a47d8  cmp r12,r13
0a47da  jmpr cc_SGT,0x0a47e0
0a47dc  LAB_0a47dc: mov r4,r5
0a47de  rets
0a47e0  LAB_0a47e0: sub r12,r13
0a47e2  cmp r12,r14
0a47e4  jmpr cc_ULE,0x0a47dc
0a47e6  mov r4,r13
0a47e8  add r4,r14
0a47ea  rets
*/
