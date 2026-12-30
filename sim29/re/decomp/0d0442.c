// sens_pedal_diag_boot_init @ 0d0442  (6 bytes)

/* Boot init (0dd90c): wrapper calling sens_pedal_diag_reset (0d09b6) */

void sens_pedal_diag_boot_init(void)

{
  sens_pedal_diag_reset();
  return;
}


/* ---- disassembly ----
0d0442  calla cc_UC,0x0d09b6
0d0446  rets
*/
