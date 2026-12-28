// FUN_0d2714 @ 0d2714  (42 bytes)

void FUN_0d2714(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd30;
  if ((uVar1 & 0x100) != 0) {
    uVar1 = DAT_00fd92;
    if ((uVar1 & 0x40) == 0) {
      FUN_09a416();
    }
    FUN_0ddde6();
  }
  FUN_0cd060();
  FUN_0e6a5a();
  FUN_0c8fb6();
  uVar1 = DAT_00fd32;
  if ((uVar1 & 8) != 0) {
    FUN_0acd88();
  }
  FUN_0b69bc();
  return;
}


/* ---- disassembly ----
0d2714  jnb 0xfd30.0x8,0x0d2724
0d2718  jb 0xfd92.0x6,0x0d2720
0d271c  calls 0x09a416
0d2720  LAB_0d2720: calls 0x0ddde6
0d2724  LAB_0d2724: calls 0x0cd060
0d2728  calls 0x0e6a5a
0d272c  calls 0x0c8fb6
0d2730  jnb 0xfd32.0x3,0x0d2738
0d2734  calls 0x0acd88
0d2738  LAB_0d2738: calls 0x0b69bc
0d273c  rets
*/
