// thr_adapt_kl15_off @ 0d51b4  (42 bytes)

/* KL15-off hook (0ddc80): starts post-KL15-off ETC stop-learn countdown 0xF406 = 0xF1E63 (5 s BBC,
   1 s BGA) or enables throttle PWM (io_thr_pwm_init) if running/adapting */

void thr_adapt_kl15_off(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x100) == 0) {
    io_thr_pwm_init();
    uVar1 = PWMCON0;
    PWMCON0 = uVar1 | 0x100;
  }
  else {
    DAT_00f406 = (char)c_thr_postoff_delay_s;
    if ((char)c_thr_postoff_delay_s == '\0') {
      uVar1 = DAT_00fd7a;
      DAT_00fd7a = uVar1 | 0x800;
    }
    uVar1 = DAT_00fd7a;
    if (((uVar1 & 0x200) != 0) || (uVar1 = v_eng_state_flags, (uVar1 & 0x100) == 0)) {
      io_thr_pwm_init();
      uVar1 = PWMCON0;
      PWMCON0 = uVar1 | 0x100;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0d51b4  jnb 0xfd30.0x8,0x0d51d6
0d51b8  movb RL4,0x1e63
0d51bc  movb 0xf406,RL4
0d51c0  cmpb RL4,#0x0
0d51c2  jmpr cc_NE,0x0d51c6
0d51c4  bset 0xfd7a.0xb
0d51c6  LAB_0d51c6: jb 0xfd7a.0x9,0x0d51ce
0d51ca  jb 0xfd30.0x8,0x0d51dc
0d51ce  LAB_0d51ce: calls 0x0e6fc2
0d51d2  bset 0xff30.0x8
0d51d4  rets
0d51d6  LAB_0d51d6: calls 0x0e6fc2
0d51da  bset 0xff30.0x8
0d51dc  LAB_0d51dc: rets
*/
