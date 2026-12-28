// FUN_0e6f74 @ 0e6f74  (60 bytes)

void FUN_0e6f74(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = DAT_00fd98;
  DAT_00fd98 = uVar1 & 0xfeff;
  DAT_00f85a = 0;
  DAT_00f858 = 0;
  DAT_00f85c = 0;
  DAT_00f864 = 0;
  DAT_00f86a = 0;
  DAT_00f85e = 0;
  DAT_00f860 = 0;
  DAT_00f868 = 0;
  DAT_00f866 = 0x57aa;
  DAT_00f50b = 0xf0;
  uVar2 = DAT_00fdc4;
  FUN_0e6ab2(uVar2);
  return;
}


/* ---- disassembly ----
0e6f74  bclr 0xfd98.0x8
0e6f76  mov 0xf85a,0xff1c
0e6f7a  mov 0xf858,0xff1c
0e6f7e  mov 0xf85c,0xff1c
0e6f82  mov 0xf864,0xff1c
0e6f86  mov 0xf86a,0xff1c
0e6f8a  mov 0xf85e,0xff1c
0e6f8e  mov 0xf860,0xff1c
0e6f92  mov 0xf868,0xff1c
0e6f96  mov r4,#0x57aa
0e6f9a  mov 0xf866,r4
0e6f9e  movb RL4,#0xf0
0e6fa2  movb 0xf50b,RL4
0e6fa6  mov r12,0xfdc4
0e6faa  calls 0x0e6ab2
0e6fae  rets
*/
