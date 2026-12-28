// lib_min_u16 @ 0a4824  (12 bytes)

/* unsigned min(a,b) */

ushort lib_min_u16(ushort param_1,ushort param_2)

{
  if (param_1 <= param_2) {
    return param_1;
  }
  return param_2;
}


/* ---- disassembly ----
0a4824  cmp r12,r13
0a4826  jmpr cc_ULE,0x0a482c
0a4828  mov r4,r13
0a482a  rets
0a482c  LAB_0a482c: mov r4,r12
0a482e  rets
*/
