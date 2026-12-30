// lib_min_s16 @ 098a54  (12 bytes)

/* signed min(a,b) */

short lib_min_s16(short param_1,short param_2)

{
  if (param_1 <= param_2) {
    return param_1;
  }
  return param_2;
}


/* ---- disassembly ----
098a54  cmp r12,r13
098a56  jmpr cc_SLE,0x098a5c
098a58  mov r4,r13
098a5a  rets
098a5c  LAB_098a5c: mov r4,r12
098a5e  rets
*/
