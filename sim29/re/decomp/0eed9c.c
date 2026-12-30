// io_isr_pwm @ 0eed9c  (70 bytes)

/* vec 0x3F PWMIC: hardware 4-ch PWM dispatcher (PWMCON0 bits 12..15 -> TRAP 0x7B PWM0, TRAP 0x78
   PWM1, TRAP 0x76 PWM2, TRAP 0x77 PWM3) */

void io_isr_pwm(void)

{
  ushort uVar1;
  
code_r0x0eed9c:
  do {
    uVar1 = CC3IC;
    CC3IC = uVar1 & 0xff7f;
    uVar1 = PWMCON0;
    if ((uVar1 & 0x1000) != 0) {
      uVar1 = PWMCON0;
      if ((uVar1 & 0x100) != 0) {
        FUN_0001ec();
        uVar1 = PWMCON0;
        PWMCON0 = uVar1 & 0xefff;
        goto code_r0x0eed9c;
      }
      uVar1 = PWMCON0;
      PWMCON0 = uVar1 & 0xefff;
    }
    uVar1 = PWMCON0;
    if ((uVar1 & 0x4000) == 0) {
LAB_0eedc0:
      uVar1 = PWMCON0;
      if ((uVar1 & 0x8000) != 0) {
        uVar1 = PWMCON0;
        if ((uVar1 & 0x800) != 0) {
          FUN_0001dc();
          uVar1 = PWMCON0;
          PWMCON0 = uVar1 & 0x7fff;
          goto code_r0x0eed9c;
        }
        uVar1 = PWMCON0;
        PWMCON0 = uVar1 & 0x7fff;
      }
      uVar1 = PWMCON0;
      if ((uVar1 & 0x2000) == 0) {
        return;
      }
      uVar1 = PWMCON0;
      if ((uVar1 & 0x200) == 0) {
        uVar1 = PWMCON0;
        PWMCON0 = uVar1 & 0xdfff;
        return;
      }
      FUN_0001e0();
      uVar1 = PWMCON0;
      PWMCON0 = uVar1 & 0xdfff;
      goto code_r0x0eed9c;
    }
    uVar1 = PWMCON0;
    if ((uVar1 & 0x400) == 0) {
      uVar1 = PWMCON0;
      PWMCON0 = uVar1 & 0xbfff;
      goto LAB_0eedc0;
    }
    FUN_0001d8();
    uVar1 = PWMCON0;
    PWMCON0 = uVar1 & 0xbfff;
  } while( true );
}


/* ---- disassembly ----
0eed9c  extr #0x1
0eed9e  bclr 0xff7e.0x7
0eeda0  jnb 0xff30.0xc,0x0eedb0
0eeda4  jnb 0xff30.0x8,0x0eedae
0eeda8  trap #0x0001ec
0eedaa  bclr 0xff30.0xc
0eedac  jmpr cc_UC,0x0eed9c
0eedae  LAB_0eedae: bclr 0xff30.0xc
0eedb0  LAB_0eedb0: jnb 0xff30.0xe,0x0eedc0
0eedb4  jnb 0xff30.0xa,0x0eedbe
0eedb8  trap #0x0001d8
0eedba  bclr 0xff30.0xe
0eedbc  jmpr cc_UC,0x0eed9c
0eedbe  LAB_0eedbe: bclr 0xff30.0xe
0eedc0  LAB_0eedc0: jnb 0xff30.0xf,0x0eedd0
0eedc4  jnb 0xff30.0xb,0x0eedce
0eedc8  trap #0x0001dc
0eedca  bclr 0xff30.0xf
0eedcc  jmpr cc_UC,0x0eed9c
0eedce  LAB_0eedce: bclr 0xff30.0xf
0eedd0  LAB_0eedd0: jnb 0xff30.0xd,0x0eede0
0eedd4  jnb 0xff30.0x9,0x0eedde
0eedd8  trap #0x0001e0
0eedda  bclr 0xff30.0xd
0eeddc  jmpr cc_UC,0x0eed9c
0eedde  LAB_0eedde: bclr 0xff30.0xd
0eede0  LAB_0eede0: reti
*/
