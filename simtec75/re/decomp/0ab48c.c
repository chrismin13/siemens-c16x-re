// thr_crank_setpoint_clear @ 0ab48c  (6 bytes)

/* CORRECTS fuel_acc_enrich_clear in 05_0aa.tsv: clears crank throttle setpoint 0xCFEC; no fuel
   involved */

void thr_crank_setpoint_clear(void)

{
  v_thr_start_sp = 0;
  return;
}


/* ---- disassembly ----
0ab48c  mov 0xcfec,0xff1c
0ab490  rets
*/
