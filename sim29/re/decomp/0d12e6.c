// FUN_0d12e6 @ 0d12e6  (50 bytes)

void FUN_0d12e6(void)

{
  ushort uVar1;
  
  *(undefined1 *)(uint3)(DAT_00f431 - 0xbca) = 0x18;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == DAT_00f430) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    DAT_00f430 = DAT_00f430 + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0d12e6  movb RL4,#0x18
0d12ea  movbz r5,0xf431
0d12ee  movb [r5+#0xf436],RL4
0d12f2  movb RL4,0xf431
0d12f6  addb RL4,#0x1
0d12f8  andb RL4,#0x1f
0d12fc  movb 0xf431,RL4
0d1300  cmpb RL4,0xf430
0d1304  jmpr cc_NE,0x0d1316
0d1306  bset 0xfd96.0x6
0d1308  movb RL5,0xf430
0d130c  addb RL5,#0x1
0d130e  andb RL5,#0x1f
0d1312  movb 0xf430,RL5
0d1316  LAB_0d1316: rets
*/
