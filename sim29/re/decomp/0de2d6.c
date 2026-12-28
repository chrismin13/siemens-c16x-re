// FUN_0de2d6 @ 0de2d6  (48 bytes)

void FUN_0de2d6(void)

{
  ushort uVar1;
  
  *(undefined1 *)(uint3)(DAT_00f431 - 0xbca) = 6;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == DAT_00f430) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    DAT_00f430 = DAT_00f430 + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0de2d6  movb RL4,#0x6
0de2d8  movbz r5,0xf431
0de2dc  movb [r5+#0xf436],RL4
0de2e0  movb RL4,0xf431
0de2e4  addb RL4,#0x1
0de2e6  andb RL4,#0x1f
0de2ea  movb 0xf431,RL4
0de2ee  cmpb RL4,0xf430
0de2f2  jmpr cc_NE,0x0de304
0de2f4  bset 0xfd96.0x6
0de2f6  movb RL5,0xf430
0de2fa  addb RL5,#0x1
0de2fc  andb RL5,#0x1f
0de300  movb 0xf430,RL5
0de304  LAB_0de304: rets
*/
