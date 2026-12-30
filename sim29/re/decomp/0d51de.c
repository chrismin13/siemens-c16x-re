// thr_adapt_stall_hook @ 0d51de  (30 bytes)

/* Engine-stall hook (0ddcb2): stops throttle PWM (io_thr_pwm_stop) if powerdown pending & not
   adapting, loads 0xF406 = 0xF1E63 */

void thr_adapt_stall_hook(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd9e;
  if ((uVar1 & 4) != 0) {
    uVar1 = DAT_00fd7a;
    if ((uVar1 & 0x200) == 0) {
      uVar1 = PWMCON0;
      PWMCON0 = uVar1 & 0xfeff;
      io_thr_pwm_stop();
    }
    DAT_00f406 = (char)c_thr_postoff_delay_s;
    if ((char)c_thr_postoff_delay_s == '\0') {
      uVar1 = DAT_00fd7a;
      DAT_00fd7a = uVar1 | 0x800;
    }
  }
  return;
}


/* ---- disassembly ----
0d51de  jnb 0xfd9e.0x2,0x0d51fa
0d51e2  jb 0xfd7a.0x9,0x0d51ec
0d51e6  bclr 0xff30.0x8
0d51e8  calls 0x0e6fe8
0d51ec  LAB_0d51ec: movb RL4,0x1e63
0d51f0  movb 0xf406,RL4
0d51f4  cmpb RL4,#0x0
0d51f6  jmpr cc_NE,0x0d51fa
0d51f8  bset 0xfd7a.0xb
0d51fa  LAB_0d51fa: rets
*/
