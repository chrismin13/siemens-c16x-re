// FUN_0a6964 @ 0a6964  (8 bytes)

void FUN_0a6964(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00c948;
  DAT_00c948 = uVar1 | 8;
  return;
}


/* ---- disassembly ----
0a6964  mov r4,#0x8
0a6966  or 0xc948,r4
0a696a  rets
*/
