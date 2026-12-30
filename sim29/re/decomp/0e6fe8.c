// io_thr_pwm_stop @ 0e6fe8  (20 bytes)

/* Stop throttle H-bridge PWM0: clears PWMCON0/PWMCON1 ch0 bits, drives P7.0 & P6.5 low, clears
   0xFD94.1, PW0=0 */

void io_thr_pwm_stop(void)

{
  ushort uVar1;
  
  uVar1 = PWMCON0;
  PWMCON0 = uVar1 & 0xeeee;
  uVar1 = PWMCON1;
  PWMCON1 = uVar1 & 0xffee;
  uVar1 = P7;
  P7 = uVar1 & 0xfffe;
  uVar1 = P6;
  P6 = uVar1 & 0xffdf;
  uVar1 = DAT_00fd94;
  DAT_00fd94 = uVar1 & 0xfffd;
  PW0 = 0;
  return;
}


/* ---- disassembly ----
0e6fe8  and 0xff30,#0xeeee
0e6fec  and 0xff32,#0xffee
0e6ff0  bclr 0xffd0.0x0
0e6ff2  bclr 0xffcc.0x5
0e6ff4  bclr 0xfd94.0x1
0e6ff6  mov 0xfe30,#0x0
0e6ffa  rets
*/
