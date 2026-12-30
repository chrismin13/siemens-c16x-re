// lib_clamp_s8 @ 098a60  (20 bytes)

/* clamp s8/s16 x (R12) to [lo R13, hi R14] (identical code to lib_clamp_s16) */

short lib_clamp_s8(short param_1,short param_2,short param_3)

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
098a60  cmp r12,r14
098a62  jmpr cc_SGE,0x098a6c
098a64  cmp r12,r13
098a66  jmpr cc_SLT,0x098a70
098a68  mov r4,r12
098a6a  rets
098a6c  LAB_098a6c: mov r4,r14
098a6e  rets
098a70  LAB_098a70: mov r4,r13
098a72  rets
*/
