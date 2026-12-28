// FUN_0a6a9c @ 0a6a9c  (32 bytes)

void FUN_0a6a9c(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd24;
  DAT_00fd24 = uVar1 & 0xffef;
  DAT_00f9c8 = 0x19;
  FUN_0e5ac2((short)&DAT_00f9c8);
  DAT_00e0bd = DAT_001e3a;
  uVar1 = DAT_00fd24;
  DAT_00fd24 = uVar1 & 0xfff7;
  uVar1 = DAT_00fd24;
  DAT_00fd24 = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0a6a9c  bclr 0xfd24.0x4
0a6a9e  movb RL4,#0x19
0a6aa2  movb 0xf9c8,RL4
0a6aa6  mov r12,#0xf9c8
0a6aaa  calls 0x0e5ac2
0a6aae  movb RL4,0x1e3a
0a6ab2  movb 0xe0bd,RL4
0a6ab6  bclr 0xfd24.0x3
0a6ab8  bclr 0xfd24.0x6
0a6aba  rets
*/
