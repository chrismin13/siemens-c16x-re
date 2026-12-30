// obd_mode04_post_clear @ 0c0004  (8 bytes)

/* Called by obd_mode04_clear_dtcs (0bda08): invokes 09f256(1) to reset secondary
   readiness/diagnostic monitors */

void obd_mode04_post_clear(void)

{
  diag_hist_on_dtc_clear(1);
  return;
}


/* ---- disassembly ----
0c0004  mov r12,#0x1
0c0006  calls 0x09f256
0c000a  rets
*/
