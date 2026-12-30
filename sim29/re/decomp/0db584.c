// obd_vid_diag_boot @ 0db584  (6 bytes)

/* boot init (0dd90c): wrapper calling obd_vid_diag_report (0db590) */

void obd_vid_diag_boot(void)

{
  obd_vid_diag_report();
  return;
}


/* ---- disassembly ----
0db584  calls 0x0db590
0db588  rets
*/
