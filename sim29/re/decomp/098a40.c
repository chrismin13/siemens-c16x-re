// lib_ratelim_dn_s16 @ 098a40  (20 bytes)

/* s16 rate limiter, falling only: max(target, prev-step) */

short lib_ratelim_dn_s16(short param_1,short param_2,ushort param_3)

{
  if ((param_1 < param_2) && (param_3 < (ushort)(param_2 - param_1))) {
    return param_2 - param_3;
  }
  return param_1;
}


/* ---- disassembly ----
098a40  cmp r13,r12
098a42  jmpr cc_SGT,0x098a48
098a44  LAB_098a44: mov r4,r12
098a46  rets
098a48  LAB_098a48: mov r4,r13
098a4a  sub r13,r12
098a4c  cmp r13,r14
098a4e  jmpr cc_ULE,0x098a44
098a50  sub r4,r14
098a52  rets
*/
