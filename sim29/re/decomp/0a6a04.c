// FUN_0a6a04 @ 0a6a04  (44 bytes)

void FUN_0a6a04(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd24;
  DAT_00fd24 = uVar1 | 0x10;
  DAT_00f9c8 = 0x18;
  FUN_0e5ac2((short)&DAT_00f9c8);
  FUN_0a76ce();
  FUN_0a4ebe();
  FUN_0a6964();
  DAT_00e0bd = DAT_001e3a;
  uVar1 = DAT_00fd24;
  DAT_00fd24 = uVar1 & 0xfff7;
  uVar1 = DAT_00fd24;
  DAT_00fd24 = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0a6a04  bset 0xfd24.0x4
0a6a06  movb RL4,#0x18
0a6a0a  movb 0xf9c8,RL4
0a6a0e  mov r12,#0xf9c8
0a6a12  calls 0x0e5ac2
0a6a16  calla cc_UC,0x0a76ce
0a6a1a  calls 0x0a4ebe
0a6a1e  calls 0x0a6964
0a6a22  movb RL4,0x1e3a
0a6a26  movb 0xe0bd,RL4
0a6a2a  bclr 0xfd24.0x3
0a6a2c  bset 0xfd24.0x6
0a6a2e  rets
*/
