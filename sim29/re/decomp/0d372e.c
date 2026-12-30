// sens_ect_run_start @ 0d372e  (8 bytes)

/* Crank-to-run hook (0dde06): starts substitute ECT warmup model (0xE314 = 2) */

void sens_ect_run_start(void)

{
  v_ect_model_state = 2;
  return;
}


/* ---- disassembly ----
0d372e  movb RL4,#0x2
0d3730  movb 0xe314,RL4
0d3734  rets
*/
