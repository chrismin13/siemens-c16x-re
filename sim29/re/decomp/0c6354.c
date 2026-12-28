// FUN_0c6354 @ 0c6354  (28 bytes)

void FUN_0c6354(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  DAT_00e24a = 1;
  DAT_00e24b = DAT_001ee4;
  uVar1 = DAT_00cf10;
  DAT_00d038 = uVar1;
  uVar2 = DAT_00fd4a;
  DAT_00fd4a = uVar2 & 0xfeff;
  uVar2 = DAT_00fd4a;
  DAT_00fd4a = uVar2 | 0x200;
  return;
}


/* ---- disassembly ----
0c6354  movb RL4,#0x1
0c6356  movb 0xe24a,RL4
0c635a  movb RL5,0x1ee4
0c635e  movb 0xe24b,RL5
0c6362  mov r4,0xcf10
0c6366  mov 0xd038,r4
0c636a  bclr 0xfd4a.0x8
0c636c  bset 0xfd4a.0x9
0c636e  rets
*/
