// FUN_0ac80a @ 0ac80a  (52 bytes)

void FUN_0ac80a(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 | 0x800;
  *(undefined1 *)(uint3)(DAT_00f431 - 0xbca) = 0x44;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == DAT_00f430) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    DAT_00f430 = DAT_00f430 + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0ac80a  bset 0xfd2e.0xb
0ac80c  movb RL4,#0x44
0ac810  movbz r5,0xf431
0ac814  movb [r5+#0xf436],RL4
0ac818  movb RL4,0xf431
0ac81c  addb RL4,#0x1
0ac81e  andb RL4,#0x1f
0ac822  movb 0xf431,RL4
0ac826  cmpb RL4,0xf430
0ac82a  jmpr cc_NE,0x0ac83c
0ac82c  bset 0xfd96.0x6
0ac82e  movb RL5,0xf430
0ac832  addb RL5,#0x1
0ac834  andb RL5,#0x1f
0ac838  movb 0xf430,RL5
0ac83c  LAB_0ac83c: rets
*/
