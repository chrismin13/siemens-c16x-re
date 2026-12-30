// cool_fan_exercise_nvm_clr @ 0a7a84  (10 bytes)

/* NVM adapt-clear hook (0dde54): clears cooling fan anti-seize exercise timers 0xC2B4 and 0xC27D */

void cool_fan_exercise_nvm_clr(void)

{
  v_fan_ex_idle_min = 0;
  v_fan_ex_run_min = 0;
  return;
}


/* ---- disassembly ----
0a7a84  mov 0xc2b4,0xff1c
0a7a88  movb 0xc27d,0xff1c
0a7a8c  rets
*/
