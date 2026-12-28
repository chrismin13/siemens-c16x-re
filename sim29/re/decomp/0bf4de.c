// FUN_0bf4de @ 0bf4de  (56 bytes)

void FUN_0bf4de(void)

{
  ushort uVar1;
  
  DAT_00e1f9 = 1;
  *(undefined1 *)(uint3)(DAT_00f433 - 0xbaa) = 0x40;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == DAT_00f432) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    DAT_00f432 = DAT_00f432 + 1 & 0x7f;
  }
  return;
}


/* ---- disassembly ----
0bf4de  movb RL4,#0x1
0bf4e0  movb 0xe1f9,RL4
0bf4e4  movb RL5,#0x40
0bf4e8  movbz r4,0xf433
0bf4ec  movb [r4+#0xf456],RL5
0bf4f0  movb RL4,0xf433
0bf4f4  addb RL4,#0x1
0bf4f6  andb RL4,#0x7f
0bf4fa  movb 0xf433,RL4
0bf4fe  cmpb RL4,0xf432
0bf502  jmpr cc_NE,0x0bf514
0bf504  bset 0xfd96.0x7
0bf506  movb RL3,0xf432
0bf50a  addb RL3,#0x1
0bf50c  andb RL3,#0x7f
0bf510  movb 0xf432,RL3
0bf514  LAB_0bf514: rets
*/
