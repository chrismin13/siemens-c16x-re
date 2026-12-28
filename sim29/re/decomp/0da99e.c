// FUN_0da99e @ 0da99e  (32 bytes)

void FUN_0da99e(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd84;
  DAT_00fd84 = uVar1 & 0xdfff;
  DAT_00d45e = 0;
  DAT_00d460 = 0x7fff;
  DAT_00d462 = 0;
  DAT_00d464 = 0x7fff;
  DAT_00d466 = 0;
  return;
}


/* ---- disassembly ----
0da99e  bclr 0xfd84.0xd
0da9a0  mov 0xd45e,0xff1c
0da9a4  mov r4,#0x7fff
0da9a8  mov 0xd460,r4
0da9ac  mov 0xd462,0xff1c
0da9b0  mov r5,#0x7fff
0da9b4  mov 0xd464,r5
0da9b8  mov 0xd466,0xff1c
0da9bc  rets
*/
