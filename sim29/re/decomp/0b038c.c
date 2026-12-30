// obd_start_to_run_hook @ 0b038c  (6 bytes)

/* Start-to-run hook wrapper calling 0afc38 (obd_dc_start_enter) */

void obd_start_to_run_hook(void)

{
  obd_dc_start_enter();
  return;
}


/* ---- disassembly ----
0b038c  calls 0x0afc38
0b0390  rets
*/
