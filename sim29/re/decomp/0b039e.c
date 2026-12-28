// FUN_0b039e @ 0b039e  (52 bytes)

void FUN_0b039e(void)

{
  ushort uVar1;
  
  FUN_0afc66();
  FUN_0b2226();
  FUN_0b15aa();
  FUN_0aff10();
  if ((DAT_002239 != '\0') && (uVar1 = DAT_00fd34, (uVar1 & 0x8000) == 0)) {
    FUN_0b03dc(0xffff);
    uVar1 = DAT_00fd34;
    DAT_00fd34 = uVar1 | 0x8000;
    return;
  }
  if (DAT_002239 == '\0') {
    uVar1 = DAT_00fd34;
    DAT_00fd34 = uVar1 & 0x7fff;
  }
  return;
}


/* ---- disassembly ----
0b039e  calls 0x0afc66
0b03a2  calls 0x0b2226
0b03a6  calls 0x0b15aa
0b03aa  calls 0x0aff10
0b03ae  movb RL4,0x2239
0b03b2  cmpb RL4,#0x0
0b03b4  jmpr cc_EQ,0x0b03c6
0b03b6  jb 0xfd34.0xf,0x0b03c6
0b03ba  mov r12,#0xffff
0b03be  calls 0x0b03dc
0b03c2  bset 0xfd34.0xf
0b03c4  rets
0b03c6  LAB_0b03c6: movb RL4,0x2239
0b03ca  cmpb RL4,#0x0
0b03cc  jmpr cc_NE,0x0b03d0
0b03ce  bclr 0xfd34.0xf
0b03d0  LAB_0b03d0: rets
*/
