// sens_ect_run_to_crank @ 0d3736  (8 bytes)

/* Run-to-crank hook (0dddec): resets substitute ECT model state 0xE314 = 0 */

void sens_ect_run_to_crank(void)

{
  v_ect_model_state = 1;
  return;
}


/* ---- disassembly ----
0d3736  movb RL4,#0x1
0d3738  movb 0xe314,RL4
0d373c  rets
*/
