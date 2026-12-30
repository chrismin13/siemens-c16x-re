// sys_kl15_on_run_flags @ 09a69e  (28 bytes)

/* Clears running-shutdown flags when KL15 returns while spinning (0xFD92.8=1, .10=0) or engine
   reaches stopped state 0 (clears 0xFD9E.3/.4, 0xFDA2.9) */

void sys_kl15_on_run_flags(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd92;
  if ((uVar2 & 0x400) != 0) {
    cVar1 = v_ecu_state;
    if (cVar1 != '\0') {
      uVar2 = DAT_00fd92;
      DAT_00fd92 = uVar2 | 0x100;
      uVar2 = DAT_00fd92;
      DAT_00fd92 = uVar2 & 0xfbff;
      return;
    }
    uVar2 = DAT_00fd9e;
    DAT_00fd9e = uVar2 & 0xfff7;
    uVar2 = DAT_00fd9e;
    DAT_00fd9e = uVar2 & 0xffef;
    uVar2 = DAT_00fda2;
    DAT_00fda2 = uVar2 & 0xfdff;
    uVar2 = DAT_00fd92;
    DAT_00fd92 = uVar2 | 0x400;
  }
  return;
}


/* ---- disassembly ----
09a69e  jnb 0xfd92.0xa,0x09a6b8
09a6a2  movb RL4,0xc04d
09a6a6  cmpb RL4,#0x0
09a6a8  jmpr cc_EQ,0x09a6b0
09a6aa  bset 0xfd92.0x8
09a6ac  bclr 0xfd92.0xa
09a6ae  rets
09a6b0  LAB_09a6b0: bclr 0xfd9e.0x3
09a6b2  bclr 0xfd9e.0x4
09a6b4  bclr 0xfda2.0x9
09a6b6  bset 0xfd92.0xa
09a6b8  LAB_09a6b8: rets
*/
