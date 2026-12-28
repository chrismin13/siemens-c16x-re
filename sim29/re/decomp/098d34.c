// FUN_098d34 @ 098d34  (16 bytes)

undefined2 FUN_098d34(ushort param_1,ushort param_2)

{
  if (0xffff < (uint)param_1 * (uint)param_2) {
    return 0xffff;
  }
  return (short)((uint)param_1 * (uint)param_2);
}


/* ---- disassembly ----
098d34  mulu r12,r13
098d36  jmpr cc_V,0x098d3e
098d38  mov r4,0xfe0e
098d3c  rets
098d3e  LAB_098d3e: mov r4,#0xffff
098d42  rets
*/
