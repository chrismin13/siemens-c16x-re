// obd_vid_diag_kl15 @ 0db58a  (6 bytes)

/* KL15-on init (0ddb62): wrapper calling obd_vid_diag_report (0db590) */

void obd_vid_diag_kl15(void)

{
  obd_vid_diag_report();
  return;
}


/* ---- disassembly ----
0db58a  calls 0x0db590
0db58e  rets
*/
