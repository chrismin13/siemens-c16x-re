// FUN_0a26a6 @ 0a26a6  (40 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0a26a6(void)

{
  ushort uVar1;
  
  DAT_00f818 = 0;
  FUN_0e9a18();
  FUN_0e99de();
  FUN_0e99e8();
  uVar1 = DAT_00fd06;
  DAT_00fd06 = uVar1 | 0x10;
  FUN_0df536();
  return;
}


/* ---- disassembly ----
0a26a6  mov 0xf818,0xff1c
0a26aa  calls 0x0e9a18
0a26ae  calls 0x0e99de
0a26b2  calls 0x0e99e8
0a26b6  bset 0xfd06.0x4
0a26b8  extp 0x0, #0x1
0a26bc  mov r4,0x202
0a26c0  extp 0x0, #0x1
0a26c4  mov r5,0x204
0a26c8  calls 0x0df536
0a26cc  rets
*/
