// io_pwm_stop @ 0e859c  (44 bytes)

/* Stop soft-PWM compares CC21 (P8.5), CC18 (P8.2), CC23 (P8.7), clears PWMCON0.8, and stops
   throttle PWM0 via io_thr_pwm_stop 0e6fe8 */

void io_pwm_stop(void)

{
  ushort uVar1;
  
  __atomic(1);
  uVar1 = CCM5;
  CCM5 = uVar1 | 0xf0;
  uVar1 = CRIC;
  CRIC = uVar1 & 0xffbf;
  uVar1 = P8;
  P8 = uVar1 | 0x20;
  __atomic(1);
  uVar1 = CCM4;
  CCM4 = uVar1 & 0xf0ff;
  uVar1 = T4IC;
  T4IC = uVar1 & 0xffbf;
  uVar1 = P8;
  P8 = uVar1 | 4;
  __atomic(1);
  uVar1 = CCM5;
  CCM5 = uVar1 & 0xfff;
  uVar1 = S0RIC;
  S0RIC = uVar1 & 0xffbf;
  uVar1 = P8;
  P8 = uVar1 | 0x80;
  uVar1 = PWMCON0;
  PWMCON0 = uVar1 & 0xfeff;
  io_thr_pwm_stop();
  return;
}


/* ---- disassembly ----
0e859c  atomic #0x1
0e859e  bfldl 0xff24,#0x0,#0xf0
0e85a2  extr #0x1
0e85a4  bclr 0xff6a.0x6
0e85a6  bset 0xffd4.0x5
0e85a8  atomic #0x1
0e85aa  bfldh 0xff22,#0xf,#0x0
0e85ae  extr #0x1
0e85b0  bclr 0xff64.0x6
0e85b2  bset 0xffd4.0x2
0e85b4  atomic #0x1
0e85b6  bfldh 0xff24,#0xf0,#0x0
0e85ba  extr #0x1
0e85bc  bclr 0xff6e.0x6
0e85be  bset 0xffd4.0x7
0e85c0  bclr 0xff30.0x8
0e85c2  calls 0x0e6fe8
0e85c6  rets
*/
