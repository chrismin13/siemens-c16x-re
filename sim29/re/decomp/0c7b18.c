// FUN_0c7b18 @ 0c7b18  (10 bytes)

void FUN_0c7b18(void)

{
  ushort uVar1;
  
  DAT_00f812 = 1;
  uVar1 = DAT_00fd4c;
  DAT_00fd4c = uVar1 | 0x400;
  return;
}


/* ---- disassembly ----
0c7b18  mov r4,#0x1
0c7b1a  mov 0xf812,r4
0c7b1e  bset 0xfd4c.0xa
0c7b20  rets
*/
