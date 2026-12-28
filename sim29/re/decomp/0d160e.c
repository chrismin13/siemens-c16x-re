// FUN_0d160e @ 0d160e  (32 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0d160e(void)

{
  ushort uVar1;
  
  DAT_00e2f0 = DAT_001e53;
  DAT_00e2f1 = DAT_001e56;
  DAT_00e494 = _DAT_001e4e;
  uVar1 = DAT_00fd68;
  DAT_00fd68 = uVar1 | 0x2000;
  uVar1 = DAT_00fd68;
  DAT_00fd68 = uVar1 | 0x200;
  uVar1 = DAT_00fd68;
  DAT_00fd68 = uVar1 | 0x100;
  return;
}


/* ---- disassembly ----
0d160e  movb RL4,0x1e53
0d1612  movb 0xe2f0,RL4
0d1616  movb RL5,0x1e56
0d161a  movb 0xe2f1,RL5
0d161e  mov r4,0x1e4e
0d1622  mov 0xe494,r4
0d1626  bset 0xfd68.0xd
0d1628  bset 0xfd68.0x9
0d162a  bset 0xfd68.0x8
0d162c  rets
*/
