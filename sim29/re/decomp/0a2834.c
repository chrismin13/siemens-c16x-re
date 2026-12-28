// FUN_0a2834 @ 0a2834  (50 bytes)

void FUN_0a2834(void)

{
  ushort uVar1;
  
  *(undefined1 *)(uint3)(DAT_00f435 - 0xb2a) = 0x4d;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == DAT_00f434) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    DAT_00f434 = DAT_00f434 + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0a2834  movb RL4,#0x4d
0a2838  movbz r5,0xf435
0a283c  movb [r5+#0xf4d6],RL4
0a2840  movb RL4,0xf435
0a2844  addb RL4,#0x1
0a2846  andb RL4,#0x1f
0a284a  movb 0xf435,RL4
0a284e  cmpb RL4,0xf434
0a2852  jmpr cc_NE,0x0a2864
0a2854  bset 0xfd96.0x8
0a2856  movb RL5,0xf434
0a285a  addb RL5,#0x1
0a285c  andb RL5,#0x1f
0a2860  movb 0xf434,RL5
0a2864  LAB_0a2864: rets
*/
