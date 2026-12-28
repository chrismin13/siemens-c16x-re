// lib_max_u16 @ 0a483c  (12 bytes)

/* unsigned max(a,b) */

ushort lib_max_u16(ushort param_1,ushort param_2)

{
  if (param_1 <= param_2) {
    return param_2;
  }
  return param_1;
}


/* ---- disassembly ----
0a483c  cmp r12,r13
0a483e  jmpr cc_ULE,0x0a4844
0a4840  mov r4,r12
0a4842  rets
0a4844  LAB_0a4844: mov r4,r13
0a4846  rets
*/
