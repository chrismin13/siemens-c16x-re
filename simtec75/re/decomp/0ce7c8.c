// tq_task_85_eff @ 0ce7c8  (10 bytes)

/* task 0x85 (10 ms Q2): lam_cmd_calc, tq_ign_eff_calc */

void tq_task_85_eff(void)

{
  lam_cmd_calc();
  tq_lam_eff_calc();
  return;
}


/* ---- disassembly ----
0ce7c8  calls 0x0da504
0ce7cc  calls 0x0aab24
0ce7d0  rets
*/
