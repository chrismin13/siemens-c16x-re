// FUN_0e5d88 @ 0e5d88  (50 bytes)

void FUN_0e5d88(void)

{
  ushort uVar1;
  
  *(undefined1 *)(uint3)(DAT_00f431 - 0xbca) = 0x22;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == DAT_00f430) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    DAT_00f430 = DAT_00f430 + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0e5d88  movb RL4,#0x22
0e5d8c  movbz r5,0xf431
0e5d90  movb [r5+#0xf436],RL4
0e5d94  movb RL4,0xf431
0e5d98  addb RL4,#0x1
0e5d9a  andb RL4,#0x1f
0e5d9e  movb 0xf431,RL4
0e5da2  cmpb RL4,0xf430
0e5da6  jmpr cc_NE,0x0e5db8
0e5da8  bset 0xfd96.0x6
0e5daa  movb RL5,0xf430
0e5dae  addb RL5,#0x1
0e5db0  andb RL5,#0x1f
0e5db4  movb 0xf430,RL5
0e5db8  LAB_0e5db8: rets
*/
