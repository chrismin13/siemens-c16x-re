// FUN_0cf520 @ 0cf520  (8 bytes)

void FUN_0cf520(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00cf9a;
  DAT_00cf9a = uVar1 | 8;
  return;
}


/* ---- disassembly ----
0cf520  mov r4,#0x8
0cf522  or 0xcf9a,r4
0cf526  rets
*/
