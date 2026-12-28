// FUN_098c20 @ 098c20  (8 bytes)

undefined2 FUN_098c20(ushort param_1,ushort param_2)

{
  return (short)((uint)param_1 * (uint)param_2 >> 0x10);
}


/* ---- disassembly ----
098c20  mulu r12,r13
098c22  mov r4,0xfe0c
098c26  rets
*/
