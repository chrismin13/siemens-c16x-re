// FUN_09adec @ 09adec  (54 bytes)

void FUN_09adec(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00c292;
  DAT_00c880 = uVar1;
  uVar2 = DAT_00c880._1_1_;
  DAT_00e000 = uVar2;
  uVar2 = DAT_00c880._0_1_;
  DAT_00e001 = uVar2;
  uVar3 = DAT_00fd5c;
  if ((uVar3 & 0x20) == 0) {
    FUN_09af66();
    FUN_09afaa();
  }
  DAT_00e003 = 0x80;
  DAT_00e004 = 0x80;
  return;
}


/* ---- disassembly ----
09adec  mov r4,0xc292
09adf0  mov 0xc880,r4
09adf4  movb RL4,0xc881
09adf8  movb 0xe000,RL4
09adfc  movb RL5,0xc880
09ae00  movb 0xe001,RL5
09ae04  jb 0xfd5c.0x5,0x09ae10
09ae08  calls 0x09af66
09ae0c  calls 0x09afaa
09ae10  LAB_09ae10: movb RL4,#0x80
09ae14  movb 0xe003,RL4
09ae18  movb RL5,#0x80
09ae1c  movb 0xe004,RL5
09ae20  rets
*/
