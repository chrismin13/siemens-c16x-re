// io_thr_pwm_init @ 0e6fc2  (38 bytes)

/* Init throttle H-bridge PWM0 on P7.0 (dir P6.5): PW0=0, PT0=0, PP0=0xBB7F (47999 -> 500 Hz @ 24
   MHz; changed to 0x5DBF = 1000 Hz in 7M51BGA MY2008.25!), enables PWMCON0.0/PWMCON1.0 */

void io_thr_pwm_init(void)

{
  ushort uVar1;
  
  PW0 = 0;
  uVar1 = DAT_00fd94;
  DAT_00fd94 = uVar1 & 0xfffd;
  uVar1 = P6;
  P6 = uVar1 & 0xffdf;
  uVar1 = P7;
  P7 = uVar1 | 1;
  uVar1 = DP7;
  DP7 = uVar1 & 0xfffe;
  uVar1 = DP7;
  DP7 = uVar1 | 1;
  PW0 = 0;
  DAT_00fe38 = 47999;
  uVar1 = PWMCON0;
  PWMCON0 = uVar1 | 1;
  uVar1 = PWMCON1;
  PWMCON1 = uVar1 | 1;
  return;
}


/* ---- disassembly ----
0e6fc2  mov 0xfe30,#0x0
0e6fc6  bclr 0xfd94.0x1
0e6fc8  bclr 0xffcc.0x5
0e6fca  bset 0xffd0.0x0
0e6fcc  extr #0x1
0e6fce  bclr 0xffd2.0x0
0e6fd0  bset 0xffd2.0x0
0e6fd2  extr #0x1
0e6fd4  mov 0xfe30,#0x0
0e6fd8  extr #0x1
0e6fda  mov 0xfe38,#0xbb7f
0e6fde  or 0xff30,#0x1
0e6fe2  or 0xff32,#0x1
0e6fe6  rets
*/
