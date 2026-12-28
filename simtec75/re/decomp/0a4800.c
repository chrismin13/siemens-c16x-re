// lib_ratelim_s16 @ 0a4800  (36 bytes)

/* s16 rate limiter: target R12 limited to prev R13 +/- step R14 (u16) */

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
0a4800  mov r5,r12
0a4802  cmp r12,r13
0a4804  jmpr cc_SGT,0x0a480c
0a4806  jmpr cc_SLT,0x0a4818
0a4808  LAB_0a4808: mov r4,r5
0a480a  rets
0a480c  LAB_0a480c: sub r12,r13
0a480e  cmp r12,r14
0a4810  jmpr cc_ULE,0x0a4808
0a4812  mov r4,r13
0a4814  add r4,r14
0a4816  rets
0a4818  LAB_0a4818: mov r4,r13
0a481a  sub r13,r12
0a481c  cmp r13,r14
0a481e  jmpr cc_ULE,0x0a4808
0a4820  sub r4,r14
0a4822  rets
*/
