// FUN_098d92 @ 098d92  (8 bytes)

undefined2 FUN_098d92(ushort param_1,ushort param_2)

{
  return (short)((uint)param_1 * (uint)param_2 >> 0x10);
}


/* ---- disassembly ----
098d92  mulu r12,r13
098d94  mov r4,0xfe0c
098d98  rets
*/
