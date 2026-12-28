// FUN_098c60 @ 098c60  (26 bytes)

ushort FUN_098c60(ushort param_1,ushort param_2)

{
  int iVar1;
  
  iVar1 = (uint)param_1 * (uint)param_2;
  if (iVar1 < 0) {
    return 0xffff;
  }
  return (short)((uint)iVar1 >> 0x10) << 1 | (ushort)iVar1 >> 0xf;
}


/* ---- disassembly ----
098c60  mulu r12,r13
098c62  mov r4,0xfe0c
098c66  jmpr cc_N,0x098c74
098c68  shl r4,#0x1
098c6a  mov r12,0xfe0e
098c6e  bmov r4.0x0,r12.0xf
098c72  rets
098c74  LAB_098c74: mov r4,#0xffff
098c78  rets
*/
