// FUN_0d2940 @ 0d2940  (64 bytes)

void FUN_0d2940(void)

{
  undefined2 uVar1;
  
  FUN_09ddba();
  FUN_0d7878();
  FUN_09cb54();
  FUN_0d7978();
  FUN_0ad5d4();
  FUN_0d1410();
  FUN_0ce988();
  FUN_0c6fe4();
  uVar1 = DAT_00fdec;
  if (((byte)((ushort)uVar1 >> 8) & 4) == 4) {
    FUN_0b6184();
  }
  FUN_09d7fa();
  FUN_09d844();
  FUN_09c07e();
  FUN_09ee8e();
  return;
}


/* ---- disassembly ----
0d2940  calls 0x09ddba
0d2944  calls 0x0d7878
0d2948  calls 0x09cb54
0d294c  calls 0x0d7978
0d2950  calls 0x0ad5d4
0d2954  calls 0x0d1410
0d2958  calls 0x0ce988
0d295c  calls 0x0c6fe4
0d2960  movb RL4,#0x0
0d2962  bmov r4.0x0,0xfdec.0xa
0d2966  cmpb RL4,#0x1
0d2968  jmpr cc_NE,0x0d296e
0d296a  calls 0x0b6184
0d296e  LAB_0d296e: calls 0x09d7fa
0d2972  calls 0x09d844
0d2976  calls 0x09c07e
0d297a  calls 0x09ee8e
0d297e  rets
*/
