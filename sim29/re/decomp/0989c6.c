// lib_min_u16 @ 0989c6  (12 bytes)

/* unsigned min(a,b) */

ushort lib_min_u16(ushort param_1,ushort param_2)

{
  if (param_1 <= param_2) {
    return param_1;
  }
  return param_2;
}


/* ---- disassembly ----
0989c6  cmp r12,r13
0989c8  jmpr cc_ULE,0x0989ce
0989ca  mov r4,r13
0989cc  rets
0989ce  LAB_0989ce: mov r4,r12
0989d0  rets
*/
