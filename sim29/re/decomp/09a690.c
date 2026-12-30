// sys_kl15_off_run_flags @ 09a690  (14 bytes)

/* Sets running-shutdown flags (0xFD9E.3/.4, 0xFDA2.9, 0xFD92.10; clears 0xFD92.8/.9) on KL15-off
   while engine spinning or fuel/ign cut */

void sys_kl15_off_run_flags(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd92;
  DAT_00fd92 = uVar1 & 0xfdff;
  uVar1 = DAT_00fd92;
  DAT_00fd92 = uVar1 & 0xfeff;
  uVar1 = DAT_00fd9e;
  DAT_00fd9e = uVar1 | 8;
  uVar1 = DAT_00fd9e;
  DAT_00fd9e = uVar1 | 0x10;
  uVar1 = DAT_00fda2;
  DAT_00fda2 = uVar1 | 0x200;
  uVar1 = DAT_00fd92;
  DAT_00fd92 = uVar1 | 0x400;
  return;
}


/* ---- disassembly ----
09a690  bclr 0xfd92.0x9
09a692  bclr 0xfd92.0x8
09a694  bset 0xfd9e.0x3
09a696  bset 0xfd9e.0x4
09a698  bset 0xfda2.0x9
09a69a  bset 0xfd92.0xa
09a69c  rets
*/
