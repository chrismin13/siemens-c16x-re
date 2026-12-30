// obd_dtc_hook_thunk @ 0b17b4  (6 bytes)

/* Thin wrapper calling 0x0AFA92 (called by 0b036a) */

void obd_dtc_hook_thunk(void)

{
  obd_readiness_compute();
  return;
}


/* ---- disassembly ----
0b17b4  calls 0x0afa92
0b17b8  rets
*/
