// eng_overrun_exit_chk @ 0ad362  (32 bytes)

/* Called by 0acd88: checks v_rpm_u8 > 0xF1CE9 or signed RPM gradient 0xE2C1 >= 0xF1CCD -> PSW.C */

void eng_overrun_exit_chk(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  
  bVar1 = v_rpm_u8;
  if (DAT_0f1ce9 < bVar1) {
    uVar3 = PSW;
    PSW = uVar3 | 0x40;
    return;
  }
  cVar2 = v_rpm_accel_s8;
  if (cVar2 < DAT_0f1ccd) {
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf;
    return;
  }
  uVar3 = PSW;
  PSW = uVar3 | 0x40;
  return;
}


/* ---- disassembly ----
0ad362  movb RL4,0xe2c0
0ad366  cmpb RL4,0x1ce9
0ad36a  jmpr cc_UGT,0x0ad37e
0ad36c  movb RL5,0xe2c1
0ad370  cmpb RL5,0x1ccd
0ad374  jmpr cc_SLT,0x0ad37a
0ad376  bset 0xff10.0x6
0ad378  rets
0ad37a  LAB_0ad37a: bclr 0xff10.0x6
0ad37c  rets
0ad37e  LAB_0ad37e: bset 0xff10.0x6
0ad380  rets
*/
