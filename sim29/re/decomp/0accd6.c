// FUN_0accd6 @ 0accd6  (44 bytes)

void FUN_0accd6(void)

{
  ushort uVar1;
  
  DAT_00e118 = 0;
  uVar1 = DAT_00fd30;
  DAT_00fd30 = uVar1 | 0x100;
  uVar1 = DAT_00fd32;
  DAT_00fd32 = uVar1 | 8;
  DAT_00f800 = 2;
  DAT_00e11e = DAT_001e48;
  if (DAT_001e57 == '\0') {
    DAT_00e11d = 1;
    return;
  }
  DAT_00e11d = DAT_001e57;
  return;
}


/* ---- disassembly ----
0accd6  movb 0xe118,0xff1c
0accda  bset 0xfd30.0x8
0accdc  bset 0xfd32.0x3
0accde  mov r4,#0x2
0acce0  mov 0xf800,r4
0acce4  movb RL4,0x1e48
0acce8  movb 0xe11e,RL4
0accec  movb RL5,0x1e57
0accf0  cmpb RL5,#0x0
0accf2  jmpr cc_ULE,0x0accfa
0accf4  movb 0xe11d,RL5
0accf8  rets
0accfa  LAB_0accfa: movb RL4,#0x1
0accfc  movb 0xe11d,RL4
0acd00  rets
*/
