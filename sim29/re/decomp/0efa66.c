// cool_isr_cc19_fan_pwm @ 0efa66  (94 bytes)

/* vec 0x33 CC19IC (P8.3, bank 0xFC88): 100.0 Hz (0x0EA6=3750 T8 ticks=10 ms) soft PWM on P8.3 (duty
   0xF7C4); inferred: cooling fan PWM */

void cool_isr_cc19_fan_pwm(void)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  short in_r1;
  
  __atomic(1);
  uVar2 = CCM4;
  CCM4 = uVar2 & 0x8fff;
  uVar2 = DAT_00fd96;
  if ((uVar2 & 2) == 0) {
    uVar2 = CCM4;
    CCM4 = uVar2 & 0x8fff | 0x6000;
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 2;
    uVar2 = v_cool_fan_duty;
    sVar3 = CC19;
    sVar1 = CC19;
    CC19 = sVar1 + uVar2;
    sVar1 = T8;
    if ((ushort)(sVar1 - sVar3) < uVar2) {
      uVar2 = P8;
      P8 = uVar2 & 0xfff7;
    }
    else {
      uVar2 = T5IC;
      T5IC = uVar2 | 0x80;
    }
  }
  else {
    uVar2 = CCM4;
    CCM4 = uVar2 & 0x8fff | 0x6000;
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 & 0xfffd;
    sVar3 = CC19;
    sVar1 = CC19;
    CC19 = sVar1 + (0xea6U - in_r1);
    sVar1 = T8;
    if ((ushort)(sVar1 - sVar3) < 0xea6U - in_r1) {
      uVar2 = P8;
      P8 = uVar2 | 8;
    }
    else {
      uVar2 = T5IC;
      T5IC = uVar2 | 0x80;
    }
  }
  return;
}


/* ---- disassembly ----
0efa66  scxt 0xfe10,#0xfc88
0efa6a  atomic #0x1
0efa6c  bfldh 0xff22,#0x70,#0x0
0efa70  jb 0xfd96.0x1,0x0efa9a
0efa74  bfldh 0xff22,#0x70,#0x60
0efa78  bset 0xfd96.0x1
0efa7a  mov r1,0xf7c4
0efa7e  mov r0,0xfe66
0efa82  add 0xfe66,r1
0efa86  neg r0
0efa88  add r0,0xf052
0efa8c  cmp r0,r1
0efa8e  jmpr cc_C,0x0efa96
0efa90  extr #0x1
0efa92  bset 0xff66.0x7
0efa94  jmpr cc_UC,0x0efac0
0efa96  LAB_0efa96: bclr 0xffd4.0x3
0efa98  jmpr cc_UC,0x0efac0
0efa9a  LAB_0efa9a: bfldh 0xff22,#0x70,#0x60
0efa9e  bclr 0xfd96.0x1
0efaa0  neg r1
0efaa2  add r1,#0xea6
0efaa6  mov r0,0xfe66
0efaaa  add 0xfe66,r1
0efaae  neg r0
0efab0  add r0,0xf052
0efab4  cmp r0,r1
0efab6  jmpr cc_C,0x0efabe
0efab8  extr #0x1
0efaba  bset 0xff66.0x7
0efabc  jmpr cc_UC,0x0efac0
0efabe  LAB_0efabe: bset 0xffd4.0x3
0efac0  LAB_0efac0: pop 0xfe10
0efac2  reti
*/
