// FUN_0ac83e @ 0ac83e  (56 bytes)

void FUN_0ac83e(void)

{
  ushort uVar1;
  
  DAT_00f806 = 2;
  *(undefined1 *)(uint3)(DAT_00f435 - 0xb2a) = 0x44;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == DAT_00f434) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    DAT_00f434 = DAT_00f434 + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0ac83e  mov r4,#0x2
0ac840  mov 0xf806,r4
0ac844  movb RL4,#0x44
0ac848  movbz r5,0xf435
0ac84c  movb [r5+#0xf4d6],RL4
0ac850  movb RL4,0xf435
0ac854  addb RL4,#0x1
0ac856  andb RL4,#0x1f
0ac85a  movb 0xf435,RL4
0ac85e  cmpb RL4,0xf434
0ac862  jmpr cc_NE,0x0ac874
0ac864  bset 0xfd96.0x8
0ac866  movb RL5,0xf434
0ac86a  addb RL5,#0x1
0ac86c  andb RL5,#0x1f
0ac870  movb 0xf434,RL5
0ac874  LAB_0ac874: rets
*/
