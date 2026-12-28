// FUN_0cc44a @ 0cc44a  (56 bytes)

void FUN_0cc44a(void)

{
  ushort uVar1;
  
  DAT_00f7fa = 5;
  *(undefined1 *)(uint3)(DAT_00f431 - 0xbca) = 0x1a;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == DAT_00f430) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    DAT_00f430 = DAT_00f430 + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
0cc44a  mov r4,#0x5
0cc44c  mov 0xf7fa,r4
0cc450  movb RL4,#0x1a
0cc454  movbz r5,0xf431
0cc458  movb [r5+#0xf436],RL4
0cc45c  movb RL4,0xf431
0cc460  addb RL4,#0x1
0cc462  andb RL4,#0x1f
0cc466  movb 0xf431,RL4
0cc46a  cmpb RL4,0xf430
0cc46e  jmpr cc_NE,0x0cc480
0cc470  bset 0xfd96.0x6
0cc472  movb RL5,0xf430
0cc476  addb RL5,#0x1
0cc478  andb RL5,#0x1f
0cc47c  movb 0xf430,RL5
0cc480  LAB_0cc480: rets
*/
