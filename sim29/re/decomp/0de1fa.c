// sys_evt06_crk_gap_sync @ 0de1fa  (10 bytes)

/* OS event 6 (0x9075A): crank gap/sync event; directly calls 09ff36 & 0a0d48 */

void sys_evt06_crk_gap_sync(void)

{
  obd_inh_cam_diag();
  cam_crk_gap_diag();
  return;
}


/* ---- disassembly ----
0de1fa  calls 0x09ff36
0de1fe  calls 0x0a0d48
0de202  rets
*/
