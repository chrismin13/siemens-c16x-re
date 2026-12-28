// FUN_0bbbea @ 0bbbea  (16 bytes)

void FUN_0bbbea(void)

{
  ushort uVar1;
  
  DAT_00cc66 = 1;
  DAT_00cd7c = 1;
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 | 8;
  return;
}


/* ---- disassembly ----
0bbbea  movb RL4,#0x1
0bbbec  movb 0xcc66,RL4
0bbbf0  movb RL5,#0x1
0bbbf2  movb 0xcd7c,RL5
0bbbf6  bset 0xfd42.0x3
0bbbf8  rets
*/
