// lib_max_u16 @ 098a34  (12 bytes)

/* unsigned max(a,b) */

ushort lib_max_u16(ushort param_1,ushort param_2)

{
  if (param_1 <= param_2) {
    return param_2;
  }
  return param_1;
}


/* ---- disassembly ----
098a34  cmp r12,r13
098a36  jmpr cc_ULE,0x098a3c
098a38  mov r4,r12
098a3a  rets
098a3c  LAB_098a3c: mov r4,r13
098a3e  rets
*/
