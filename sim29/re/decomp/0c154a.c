// FUN_0c154a @ 0c154a  (12 bytes)

void FUN_0c154a(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd48;
  DAT_00fd48 = uVar1 | 0x40;
  DAT_00f7da = 0x32;
  return;
}


/* ---- disassembly ----
0c154a  bset 0xfd48.0x6
0c154c  mov r4,#0x32
0c1550  mov 0xf7da,r4
0c1554  rets
*/
