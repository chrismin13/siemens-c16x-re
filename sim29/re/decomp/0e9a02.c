// sys_warm_counters_reset @ 0e9a02  (10 bytes)

/* Warm-start coil diagnostic reset: calls 09a3da and ign_coil_diag_accum_reset 0e6514 */

void sys_warm_counters_reset(void)

{
  sys_rst_log_clear();
  ign_coil_diag_accum_reset();
  return;
}


/* ---- disassembly ----
0e9a02  calls 0x09a3da
0e9a06  calls 0x0e6514
0e9a0a  rets
*/
