// obd_dc_powerdown_wrap @ 0afc60  (6 bytes)

/* Powerdown hook wrapper calling 0b0392 (obd_dc_end_hook) */

void obd_dc_powerdown_wrap(void)

{
  obd_dc_end_hook();
  return;
}


/* ---- disassembly ----
0afc60  calls 0x0b0392
0afc64  rets
*/
