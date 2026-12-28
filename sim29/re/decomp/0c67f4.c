// FUN_0c67f4 @ 0c67f4  (56 bytes)

void FUN_0c67f4(void)

{
  ushort uVar1;
  
  DAT_00f816 = 1;
  *(undefined1 *)(uint3)(DAT_00f433 - 0xbaa) = 0x41;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == DAT_00f432) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x80;
    DAT_00f432 = DAT_00f432 + 1 & 0x7f;
  }
  return;
}


/* ---- disassembly ----
0c67f4  mov r4,#0x1
0c67f6  mov 0xf816,r4
0c67fa  movb RL4,#0x41
0c67fe  movbz r5,0xf433
0c6802  movb [r5+#0xf456],RL4
0c6806  movb RL4,0xf433
0c680a  addb RL4,#0x1
0c680c  andb RL4,#0x7f
0c6810  movb 0xf433,RL4
0c6814  cmpb RL4,0xf432
0c6818  jmpr cc_NE,0x0c682a
0c681a  bset 0xfd96.0x7
0c681c  movb RL5,0xf432
0c6820  addb RL5,#0x1
0c6822  andb RL5,#0x7f
0c6826  movb 0xf432,RL5
0c682a  LAB_0c682a: rets
*/
