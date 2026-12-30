// obd_kl15_off_hook @ 0b0340  (6 bytes)

/* KL15 off hook wrapper calling 0b0c02 -> 0b0c10 */

void obd_kl15_off_hook(void)

{
  obd_mil_kl15_off_wrap();
  return;
}


/* ---- disassembly ----
0b0340  calls 0x0b0c02
0b0344  rets
*/
