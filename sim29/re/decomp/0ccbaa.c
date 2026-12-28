// FUN_0ccbaa @ 0ccbaa  (12 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0ccbaa(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd5a;
  DAT_00fd5a = uVar1 & 0xffef;
  DAT_00f6d2 = _DAT_001f00;
  return;
}


/* ---- disassembly ----
0ccbaa  bclr 0xfd5a.0x4
0ccbac  mov r4,0x1f00
0ccbb0  mov 0xf6d2,r4
0ccbb4  rets
*/
