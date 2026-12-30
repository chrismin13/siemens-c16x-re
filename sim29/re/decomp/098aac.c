// lib_max_s16 @ 098aac  (12 bytes)

/* signed max(a,b) */

short lib_max_s16(short param_1,short param_2)

{
  if (param_1 <= param_2) {
    return param_2;
  }
  return param_1;
}


/* ---- disassembly ----
098aac  cmp r12,r13
098aae  jmpr cc_SLE,0x098ab4
098ab0  mov r4,r12
098ab2  rets
098ab4  LAB_098ab4: mov r4,r13
098ab6  rets
*/
