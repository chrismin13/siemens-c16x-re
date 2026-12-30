// evap_isr_cc21_pwm @ 0eb10c  (98 bytes)

/* vec 0x35 CC21IC (P8.5, bank 0xFBD2): variable-period soft PWM on P8.5 via T8 (period 0xF7A8, on
   0xF7AA, cal 0xF18BB=16 Hz EVAP purge); lock 0xFD94.13 */

void evap_isr_cc21_pwm(void)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  ushort in_r1;
  ushort in_r2;
  
  __atomic(1);
  uVar2 = CCM5;
  CCM5 = uVar2 | 0x70;
  uVar2 = DAT_00fd94;
  if ((uVar2 & 0x4000) == 0) {
    uVar2 = CCM5;
    CCM5 = uVar2 & 0xff9f | 0x70;
    uVar2 = DAT_00fd94;
    DAT_00fd94 = uVar2 | 0x4000;
    uVar2 = DAT_00fd94;
    if ((uVar2 & 0x2000) == 0) {
      in_r1 = DAT_00f7aa;
    }
    sVar3 = CC21;
    sVar1 = CC21;
    CC21 = sVar1 + in_r1;
    sVar1 = T8;
    if ((ushort)(sVar1 - sVar3) < in_r1) {
      uVar2 = P8;
      P8 = uVar2 & 0xffdf;
    }
    else {
      uVar2 = CRIC;
      CRIC = uVar2 | 0x80;
    }
  }
  else {
    uVar2 = CCM5;
    CCM5 = uVar2 & 0xff9f | 0x70;
    uVar2 = DAT_00fd94;
    DAT_00fd94 = uVar2 & 0xbfff;
    sVar3 = CC21;
    sVar1 = CC21;
    CC21 = sVar1 + in_r2;
    sVar1 = T8;
    if ((ushort)(sVar1 - sVar3) < in_r2) {
      uVar2 = P8;
      P8 = uVar2 | 0x20;
    }
    else {
      uVar2 = CRIC;
      CRIC = uVar2 | 0x80;
    }
  }
  return;
}


/* ---- disassembly ----
0eb10c  scxt 0xfe10,#0xfbd2
0eb110  atomic #0x1
0eb112  bfldl 0xff24,#0x0,#0x70
0eb116  jb 0xfd94.0xe,0x0eb14a
0eb11a  bfldl 0xff24,#0x60,#0x70
0eb11e  bset 0xfd94.0xe
0eb120  jb 0xfd94.0xd,0x0eb12e
0eb124  mov r1,0xf7aa
0eb128  mov r2,0xf7a8
0eb12c  sub r2,r1
0eb12e  LAB_0eb12e: mov r0,0xfe6a
0eb132  add 0xfe6a,r1
0eb136  neg r0
0eb138  add r0,0xf052
0eb13c  cmp r0,r1
0eb13e  jmpr cc_C,0x0eb146
0eb140  extr #0x1
0eb142  bset 0xff6a.0x7
0eb144  jmpr cc_UC,0x0eb16a
0eb146  LAB_0eb146: bclr 0xffd4.0x5
0eb148  jmpr cc_UC,0x0eb16a
0eb14a  LAB_0eb14a: bfldl 0xff24,#0x60,#0x70
0eb14e  bclr 0xfd94.0xe
0eb150  mov r0,0xfe6a
0eb154  add 0xfe6a,r2
0eb158  neg r0
0eb15a  add r0,0xf052
0eb15e  cmp r0,r2
0eb160  jmpr cc_C,0x0eb168
0eb162  extr #0x1
0eb164  bset 0xff6a.0x7
0eb166  jmpr cc_UC,0x0eb16a
0eb168  LAB_0eb168: bset 0xffd4.0x5
0eb16a  LAB_0eb16a: pop 0xfe10
0eb16c  reti
*/
