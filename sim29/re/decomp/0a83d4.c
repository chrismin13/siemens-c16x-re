// FUN_0a83d4 @ 0a83d4  (58 bytes)

void FUN_0a83d4(void)

{
  ushort uVar1;
  
  DAT_00f838 = 0x3c;
  *(undefined1 *)(uint3)(DAT_00f433 - 0xbaa) = 0x45;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == DAT_00f432) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    DAT_00f432 = DAT_00f432 + 1 & 0x7f;
  }
  return;
}


/* ---- disassembly ----
0a83d4  mov r4,#0x3c
0a83d8  mov 0xf838,r4
0a83dc  movb RL4,#0x45
0a83e0  movbz r5,0xf433
0a83e4  movb [r5+#0xf456],RL4
0a83e8  movb RL4,0xf433
0a83ec  addb RL4,#0x1
0a83ee  andb RL4,#0x7f
0a83f2  movb 0xf433,RL4
0a83f6  cmpb RL4,0xf432
0a83fa  jmpr cc_NE,0x0a840c
0a83fc  bset 0xfd96.0x7
0a83fe  movb RL5,0xf432
0a8402  addb RL5,#0x1
0a8404  andb RL5,#0x7f
0a8408  movb 0xf432,RL5
0a840c  LAB_0a840c: rets
*/
