// ac_ect_overheat_cut @ 09d34e  (22 bytes)

/* Called by 09cc72: returns PSW.C=1 (cutout) if v_ect > c_ac_ect_cut_th (0xF1F33=220 -> 117 C) or
   ECT fault 0xFD72.8 set */

void ac_ect_overheat_cut(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = v_ect;
  if ((bVar1 <= c_ac_ect_cut_th) && (uVar2 = DAT_00fd72, (uVar2 & 0x100) == 0)) {
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf;
    return;
  }
  uVar2 = PSW;
  PSW = uVar2 | 0x40;
  return;
}


/* ---- disassembly ----
09d34e  movb RL4,0xe30e
09d352  cmpb RL4,0x1f33
09d356  jmpr cc_UGT,0x09d35c
09d358  jnb 0xfd72.0x8,0x09d360
09d35c  LAB_09d35c: bset 0xff10.0x6
09d35e  rets
09d360  LAB_09d360: bclr 0xff10.0x6
09d362  rets
*/
