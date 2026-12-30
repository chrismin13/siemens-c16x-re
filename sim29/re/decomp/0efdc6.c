// cam_ex_trap77_pwm3_reload @ 0efdc6  (50 bytes)

/* vec 0x77 TRAP 0x77 (PWM3, bank 0xFCA2): reloads exhaust VVT solenoid PWM3 (PP3=0xFB76,
   PW3=0xFB74, prescaler 0xF5AE, sync 0xF5AD) */

void cam_ex_trap77_pwm3_reload(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  if (DAT_00f5ad != '\0') {
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 & 0xfff7;
    uVar1 = PWMCON0;
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 & 0xff7f | (DAT_00f5ae & 1) << 7;
    PT3 = 0;
    uVar1 = DAT_00fb76;
    DAT_00fe3e = uVar1;
    uVar1 = v_vvt_ex_pwm3_duty;
    PW3 = uVar1;
    uVar1 = PW3;
    DAT_00fb72 = uVar1;
    DAT_00f5ad = '\0';
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 | 8;
  }
  return;
}


/* ---- disassembly ----
0efdc6  scxt 0xfe10,#0xfca2
0efdca  nop
0efdcc  movbz r0,0xf5ad
0efdd0  jmpr cc_EQ,0x0efdf4
0efdd2  bclr 0xff30.0x3
0efdd4  movbz r0,0xf5ae
0efdd8  bmov 0xff30.0x7,r0.0x0
0efddc  extr #0x2
0efdde  mov 0xf036,0xff1c
0efde2  mov 0xfe3e,0xfb76
0efde6  mov 0xfe36,0xfb74
0efdea  mov 0xfb72,0xfe36
0efdee  movb 0xf5ad,0xff1c
0efdf2  bset 0xff30.0x3
0efdf4  LAB_0efdf4: pop 0xfe10
0efdf6  reti
*/
