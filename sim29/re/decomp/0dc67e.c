// FUN_0dc67e @ 0dc67e  (28 bytes)

void FUN_0dc67e(void)

{
  ushort uVar1;
  
  DAT_00e3a4 = 0;
  if (DAT_0f22d9 != '\0') {
    uVar1 = DAT_00fd8e;
    DAT_00fd8e = uVar1 | 0x20;
  }
  FUN_0dccaa();
  FUN_0dccf2();
  return;
}


/* ---- disassembly ----
0dc67e  movb 0xe3a4,0xff1c
0dc682  extp 0x3c, #0x1
0dc686  movb RL4,0x22d9
0dc68a  cmpb RL4,#0x0
0dc68c  jmpr cc_EQ,0x0dc690
0dc68e  bset 0xfd8e.0x5
0dc690  LAB_0dc690: calla cc_UC,0x0dccaa
0dc694  calla cc_UC,0x0dccf2
0dc698  rets
*/
