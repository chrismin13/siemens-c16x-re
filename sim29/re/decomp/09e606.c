// FUN_09e606 @ 09e606  (68 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_09e606(void)

{
  ushort uVar1;
  
  DAT_00f7ec = 3;
  *(undefined1 *)(uint3)(DAT_00f435 - 0xb2a) = 0x4f;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == DAT_00f434) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    DAT_00f434 = DAT_00f434 + 1 & 0x1f;
  }
  DAT_00e42a = _DAT_002138 << 6;
  uVar1 = DAT_00fd1a;
  DAT_00fd1a = uVar1 | 0x400;
  return;
}


/* ---- disassembly ----
09e606  mov r4,#0x3
09e608  mov 0xf7ec,r4
09e60c  movb RL4,#0x4f
09e610  movbz r5,0xf435
09e614  movb [r5+#0xf4d6],RL4
09e618  movb RL4,0xf435
09e61c  addb RL4,#0x1
09e61e  andb RL4,#0x1f
09e622  movb 0xf435,RL4
09e626  cmpb RL4,0xf434
09e62a  jmpr cc_NE,0x09e63c
09e62c  bset 0xfd96.0x8
09e62e  movb RL5,0xf434
09e632  addb RL5,#0x1
09e634  andb RL5,#0x1f
09e638  movb 0xf434,RL5
09e63c  LAB_09e63c: mov r4,0x2138
09e640  shl r4,#0x6
09e642  mov 0xe42a,r4
09e646  bset 0xfd1a.0xa
09e648  rets
*/
