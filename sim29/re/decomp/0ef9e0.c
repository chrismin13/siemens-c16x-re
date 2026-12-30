// alt_trap78_pwm1_reload @ 0ef9e0  (36 bytes)

/* vec 0x78 TRAP 0x78 (PWM1, bank 0xFC80): reloads Smart Charge ALT_COM PWM1 (PP1=0xF79A,
   PW1=0xF79A-0xF79C, PT1=0, clears PWMCON0.9) */

void alt_trap78_pwm1_reload(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  
  uVar3 = PWMCON0;
  PWMCON0 = uVar3 & 0xfffd;
  sVar1 = v_alt_pwm1_per;
  PP1 = sVar1;
  sVar2 = DAT_00f79c;
  PW1 = sVar1 - sVar2;
  PT1 = 0;
  uVar3 = PWMCON0;
  PWMCON0 = uVar3 | 2;
  uVar3 = PWMCON0;
  PWMCON0 = uVar3 & 0xfdff;
  return;
}


/* ---- disassembly ----
0ef9e0  scxt 0xfe10,#0xfc80
0ef9e4  nop
0ef9e6  bclr 0xff30.0x1
0ef9e8  mov r0,0xf79a
0ef9ec  mov 0xf03a,r0
0ef9f0  sub r0,0xf79c
0ef9f4  mov 0xfe32,r0
0ef9f8  mov 0xf032,0xff1c
0ef9fc  bset 0xff30.0x1
0ef9fe  bclr 0xff30.0x9
0efa00  pop 0xfe10
0efa02  reti
*/
