// ac_wot_cutout_active @ 09d32c  (34 bytes)

/* Called by 09cc72: returns PSW.C=1 if WOT cutout timer 0xC8E0 or 0xC8E2 active and cut count
   0xE015 < cal 0xF1907 */

void ac_wot_cutout_active(void)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  
  sVar1 = v_ac_wot_cut_tmr_a;
  if (((sVar1 != 0) || (sVar1 = v_ac_wot_cut_tmr_b, sVar1 != 0)) &&
     (bVar2 = v_ac_wot_cut_cnt, bVar2 < DAT_0f1907)) {
    uVar3 = PSW;
    PSW = uVar3 | 0x40;
    return;
  }
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf;
  return;
}


/* ---- disassembly ----
09d32c  mov r4,0xc8e0
09d330  cmp r4,#0x0
09d332  jmpr cc_NE,0x09d33c
09d334  mov r5,0xc8e2
09d338  cmp r5,#0x0
09d33a  jmpr cc_EQ,0x09d34a
09d33c  LAB_09d33c: movb RL4,0xe015
09d340  cmpb RL4,0x1907
09d344  jmpr cc_NC,0x09d34a
09d346  bset 0xff10.0x6
09d348  rets
09d34a  LAB_09d34a: bclr 0xff10.0x6
09d34c  rets
*/
