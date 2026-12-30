// lib_ratelim_s16 @ 0989fc  (36 bytes)

/* s16 rate limiter: target R12 limited to prev R13 +/- step R14 */

short lib_ratelim_s16(short param_1,short param_2,ushort param_3)

{
  if (param_2 < param_1) {
    if (param_3 < (ushort)(param_1 - param_2)) {
      return param_2 + param_3;
    }
  }
  else if ((param_1 < param_2) && (param_3 < (ushort)(param_2 - param_1))) {
    return param_2 - param_3;
  }
  return param_1;
}


/* ---- disassembly ----
0989fc  mov r5,r12
0989fe  cmp r12,r13
098a00  jmpr cc_SGT,0x098a08
098a02  jmpr cc_SLT,0x098a14
098a04  LAB_098a04: mov r4,r5
098a06  rets
098a08  LAB_098a08: sub r12,r13
098a0a  cmp r12,r14
098a0c  jmpr cc_ULE,0x098a04
098a0e  mov r4,r13
098a10  add r4,r14
098a12  rets
098a14  LAB_098a14: mov r4,r13
098a16  sub r13,r12
098a18  cmp r13,r14
098a1a  jmpr cc_ULE,0x098a04
098a1c  sub r4,r14
098a1e  rets
*/
