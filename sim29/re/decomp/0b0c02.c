// obd_mil_kl15_off_wrap @ 0b0c02  (6 bytes)

/* KL15 off wrapper calling 0b0c10 (obd_mil_sm_eval) */

void obd_mil_kl15_off_wrap(void)

{
  obd_mil_sm_eval();
  return;
}


/* ---- disassembly ----
0b0c02  calls 0x0b0c10
0b0c06  rets
*/
