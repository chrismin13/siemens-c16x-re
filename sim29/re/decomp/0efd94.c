// cam_in_trap76_pwm2_reload @ 0efd94  (50 bytes)

/* vec 0x76 TRAP 0x76 (PWM2, bank 0xFCA0): reloads intake VVT solenoid PWM2 (PP2=0xFB60, PW2=0xFB5E,
   prescaler 0xF5A9, sync 0xF5A8) */

void cam_in_trap76_pwm2_reload(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  if (DAT_00f5a8 != '\0') {
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 & 0xfffb;
    uVar1 = PWMCON0;
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 & 0xffbf | (DAT_00f5a9 & 1) << 6;
    PT2 = 0;
    uVar1 = DAT_00fb60;
    DAT_00fe3c = uVar1;
    uVar1 = v_vvt_in_pwm2_duty;
    PW2 = uVar1;
    uVar1 = PW2;
    DAT_00fb5c = uVar1;
    DAT_00f5a8 = '\0';
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 | 4;
  }
  return;
}


/* ---- disassembly ----
0efd94  scxt 0xfe10,#0xfca0
0efd98  nop
0efd9a  movbz r0,0xf5a8
0efd9e  jmpr cc_EQ,0x0efdc2
0efda0  bclr 0xff30.0x2
0efda2  movbz r0,0xf5a9
0efda6  bmov 0xff30.0x6,r0.0x0
0efdaa  extr #0x2
0efdac  mov 0xf034,0xff1c
0efdb0  mov 0xfe3c,0xfb60
0efdb4  mov 0xfe34,0xfb5e
0efdb8  mov 0xfb5c,0xfe34
0efdbc  movb 0xf5a8,0xff1c
0efdc0  bset 0xff30.0x2
0efdc2  LAB_0efdc2: pop 0xfe10
0efdc4  reti
*/
