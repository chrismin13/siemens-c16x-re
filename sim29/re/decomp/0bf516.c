// obd_isotp_busy_clr @ 0bf516  (6 bytes)

/* Clears OBD-II ISO-TP pending/busy flag 0xE1ED = 0 (called from KWP/OBD diag init 0a2bd0) */

void obd_isotp_busy_clr(void)

{
  v_obd_isotp_busy = 0;
  return;
}


/* ---- disassembly ----
0bf516  movb 0xe1ed,0xff1c
0bf51a  rets
*/
