// crk_fault_heal_timer_start @ 0b3008  (10 bytes)

/* Starts the 2.5 s wait (soft timer 0xF61C = 250 x 10 ms) after the engine stopped or lost sync.
   When it ends, 0b3018 queues task 0x38, which may clear the crank sensor fault (0b304a) */

void crk_fault_heal_timer_start(void)

{
  DAT_00f61c = 0xfa;
  return;
}


/* ---- disassembly ----
0b3008  mov r12,#0xfa
0b300c  mov 0xf61c,r12
0b3010  rets
*/
