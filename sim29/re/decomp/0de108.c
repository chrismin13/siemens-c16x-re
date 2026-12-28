// FUN_0de108 @ 0de108  (114 bytes)

void FUN_0de108(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  *(undefined1 *)(uint3)(DAT_00f431 - 0xbca) = 0x19;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == DAT_00f430) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    DAT_00f430 = DAT_00f430 + 1 & 0x1f;
  }
  uVar2 = DAT_00fd96;
  if ((((byte)((ushort)uVar2 >> 8) & 2) == 2) && (DAT_001c11 == '\x01')) {
    *(undefined1 *)(uint3)(DAT_00f431 - 0xbca) = 7;
    DAT_00f431 = DAT_00f431 + 1 & 0x1f;
    if (DAT_00f431 == DAT_00f430) {
      uVar1 = DAT_00fd96;
      DAT_00fd96 = uVar1 | 0x40;
      DAT_00f430 = DAT_00f430 + 1 & 0x1f;
    }
  }
  return;
}


/* ---- disassembly ----
0de108  movb RL4,#0x19
0de10c  movbz r5,0xf431
0de110  movb [r5+#0xf436],RL4
0de114  movb RL4,0xf431
0de118  addb RL4,#0x1
0de11a  andb RL4,#0x1f
0de11e  movb 0xf431,RL4
0de122  cmpb RL4,0xf430
0de126  jmpr cc_NE,0x0de138
0de128  bset 0xfd96.0x6
0de12a  movb RL5,0xf430
0de12e  addb RL5,#0x1
0de130  andb RL5,#0x1f
0de134  movb 0xf430,RL5
0de138  LAB_0de138: movb RL4,#0x0
0de13a  bmov r4.0x0,0xfd96.0x9
0de13e  cmpb RL4,#0x1
0de140  jmpr cc_NE,0x0de178
0de142  movb RL4,0x1c11
0de146  cmpb RL4,#0x1
0de148  jmpr cc_NE,0x0de178
0de14a  movb RL5,#0x7
0de14c  movbz r4,0xf431
0de150  movb [r4+#0xf436],RL5
0de154  movb RL4,0xf431
0de158  addb RL4,#0x1
0de15a  andb RL4,#0x1f
0de15e  movb 0xf431,RL4
0de162  cmpb RL4,0xf430
0de166  jmpr cc_NE,0x0de178
0de168  bset 0xfd96.0x6
0de16a  movb RL3,0xf430
0de16e  addb RL3,#0x1
0de170  andb RL3,#0x1f
0de174  movb 0xf430,RL3
0de178  LAB_0de178: rets
*/
