// FUN_0ccec8 @ 0ccec8  (10 bytes)

void FUN_0ccec8(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd92;
  DAT_00fd92 = uVar1 | 0x4000;
  FUN_0e6fb6();
  uVar1 = DAT_00fd5a;
  DAT_00fd5a = uVar1 & 0xff7f;
  return;
}


/* ---- disassembly ----
0ccec8  bset 0xfd92.0xe
0cceca  calls 0x0e6fb6
0ccece  bclr 0xfd5a.0x7
0cced0  rets
*/
