// FUN_0c572e @ 0c572e  (14 bytes)

void FUN_0c572e(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00ce28;
  DAT_00ce28 = uVar1 | 0x100;
  return;
}


/* ---- disassembly ----
0c572e  mov r4,0xce28
0c5732  or r4,#0x100
0c5736  mov 0xce28,r4
0c573a  rets
*/
