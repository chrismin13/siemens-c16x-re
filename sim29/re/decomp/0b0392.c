// obd_dc_end_hook @ 0b0392  (6 bytes)

/* Boot / KL15 / powerdown hook wrapper calling 0afc48 (obd_dc_end_eval) */

void obd_dc_end_hook(void)

{
  obd_dc_end_eval();
  return;
}


/* ---- disassembly ----
0b0392  calls 0x0afc48
0b0396  rets
*/
