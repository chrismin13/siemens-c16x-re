// FUN_098b96 @ 098b96  (10 bytes)

ushort FUN_098b96(ushort param_1,ushort param_2,short param_3)

{
  return (ushort)((uint)param_1 * (uint)param_2 >> 0x10) >> param_3;
}


/* ---- disassembly ----
098b96  mulu r12,r13
098b98  mov r4,0xfe0c
098b9c  shr r4,r14
098b9e  rets
*/
