// obd_kl15_init_group @ 0b0332  (14 bytes)

/* Boot & KL15 init wrapper: calls 0ae02e, 0b0bfe & 0b0c10 (MIL evaluation) */

void obd_kl15_init_group(void)

{
  obd_fault_kl15_init();
  obd_mil_kl15_clr();
  obd_mil_sm_eval();
  return;
}


/* ---- disassembly ----
0b0332  calls 0x0ae02e
0b0336  calls 0x0b0bfe
0b033a  calls 0x0b0c10
0b033e  rets
*/
