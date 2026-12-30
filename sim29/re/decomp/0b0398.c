// obd_powerdown_hook @ 0b0398  (6 bytes)

/* Powerdown hook wrapper calling 0afc60 -> 0b0392 */

void obd_powerdown_hook(void)

{
  obd_dc_powerdown_wrap();
  return;
}


/* ---- disassembly ----
0b0398  calls 0x0afc60
0b039c  rets
*/
