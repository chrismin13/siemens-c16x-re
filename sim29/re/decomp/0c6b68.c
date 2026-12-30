// lam_htr1_duty_task @ 0c6b68  (6 bytes)

/* Task 0x50 (Q3 via 10 ms timer 7 0c6b6e): calls lam_htr1_duty_calc (0c6bb2) */

void lam_htr1_duty_task(void)

{
  lam_htr1_duty_calc();
  return;
}


/* ---- disassembly ----
0c6b68  calla cc_UC,0x0c6bb2
0c6b6c  rets
*/
