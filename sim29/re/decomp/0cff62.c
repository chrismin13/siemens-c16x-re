// FUN_0cff62 @ 0cff62  (14 bytes)

void FUN_0cff62(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00d4f8;
  DAT_00e48c = uVar1 & 0x3ff;
  return;
}


/* ---- disassembly ----
0cff62  mov r4,0xd4f8
0cff66  and r4,#0x3ff
0cff6a  mov 0xe48c,r4
0cff6e  rets
*/
