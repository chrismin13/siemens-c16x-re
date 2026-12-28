// obd_mode04_clear @ 0cb6ce  (24 bytes)

/* called by diag_svc_04: clears DTCs (0xFF), fuel-trim flags (0ca0c2), and resets monitor states
   (0c6a56, 0c8da2) */

undefined1 obd_mode04_clear(void)

{
  misf_drivecycle_init();
  lam_trim_flags_clear();
  obd_dtc_clear(0xff);
  obd_readiness_clear_all();
  return 0;
}


/* ---- disassembly ----
0cb6ce  calls 0x0c6a56
0cb6d2  calls 0x0ca0c2
0cb6d6  mov r12,#0xff
0cb6da  calls 0x0b75cc
0cb6de  calls 0x0c8da2
0cb6e2  movb RL4,#0x0
0cb6e4  rets
*/
