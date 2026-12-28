// FUN_0de17a @ 0de17a  (58 bytes)

void FUN_0de17a(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd2c;
  DAT_00fd2c = uVar1 | 0x4000;
  DAT_00f7d8 = 1;
  *(undefined1 *)(uint3)(DAT_00f433 - 0xbaa) = 0x46;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == DAT_00f432) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    DAT_00f432 = DAT_00f432 + 1 & 0x7f;
  }
  return;
}


/* ---- disassembly ----
0de17a  bset 0xfd2c.0xe
0de17c  mov r4,#0x1
0de17e  mov 0xf7d8,r4
0de182  movb RL4,#0x46
0de186  movbz r5,0xf433
0de18a  movb [r5+#0xf456],RL4
0de18e  movb RL4,0xf433
0de192  addb RL4,#0x1
0de194  andb RL4,#0x7f
0de198  movb 0xf433,RL4
0de19c  cmpb RL4,0xf432
0de1a0  jmpr cc_NE,0x0de1b2
0de1a2  bset 0xfd96.0x7
0de1a4  movb RL5,0xf432
0de1a8  addb RL5,#0x1
0de1aa  andb RL5,#0x7f
0de1ae  movb 0xf432,RL5
0de1b2  LAB_0de1b2: rets
*/
