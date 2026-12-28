// lib_clamp_s16 @ 0a4756  (20 bytes)

/* clamp s16 x(R12) to [lo R13, hi R14]; hi tested first */

short lib_clamp_s16(short param_1,short param_2,short param_3)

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
0a4756  cmp r12,r14
0a4758  jmpr cc_SGE,0x0a4762
0a475a  cmp r12,r13
0a475c  jmpr cc_SLT,0x0a4766
0a475e  mov r4,r12
0a4760  rets
0a4762  LAB_0a4762: mov r4,r14
0a4764  rets
0a4766  LAB_0a4766: mov r4,r13
0a4768  rets
*/
