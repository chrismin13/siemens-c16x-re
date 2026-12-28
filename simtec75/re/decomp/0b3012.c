// crk_fault_heal_timer_stop @ 0b3012  (6 bytes)

/* Stops the 2.5 s wait of the crank fault check (0xF61C = 0) as soon as crank teeth are good again
   (called from 0dfb04) */

void crk_fault_heal_timer_stop(void)

{
  DAT_00f61c = 0;
  return;
}


/* ---- disassembly ----
0b3012  mov 0xf61c,0xff1c
0b3016  rets
*/
