// FUN_0cc570 @ 0cc570  (24 bytes)

void FUN_0cc570(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00c946;
  if (((uVar1 & 0x10) != 0) && (DAT_002283 != '\0')) {
    uVar1 = DAT_00fd58;
    DAT_00fd58 = uVar1 | 0x10;
    return;
  }
  uVar1 = DAT_00fd58;
  DAT_00fd58 = uVar1 & 0xffef;
  return;
}


/* ---- disassembly ----
0cc570  mov r4,0xc946
0cc574  jnb r4.0x4,0x0cc584
0cc578  movb RL4,0x2283
0cc57c  cmpb RL4,#0x0
0cc57e  jmpr cc_EQ,0x0cc584
0cc580  bset 0xfd58.0x4
0cc582  rets
0cc584  LAB_0cc584: bclr 0xfd58.0x4
0cc586  rets
*/
