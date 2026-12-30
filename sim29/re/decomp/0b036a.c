// obd_dc_end_group @ 0b036a  (34 bytes)

/* Called by 0afc48 on driving-cycle end: runs simcond end (0b188e), 0b0000 (heal/age), 0b0c10
   (MIL), warmup clear (0b214c), 0addac, 0b0c08 & readiness hook (0b17b4) */

void obd_dc_end_group(void)

{
  obd_simcond_sync_all();
  obd_hook_stub_0b159c();
  obd_dc_end_heal_slots();
  obd_mil_sm_eval();
  obd_drive_cycle_end();
  obd_fault_dc_reset_all();
  obd_mil_dc_end_clr();
  obd_dtc_hook_thunk();
  return;
}


/* ---- disassembly ----
0b036a  calls 0x0b188e
0b036e  calls 0x0b159c
0b0372  calls 0x0b0000
0b0376  calls 0x0b0c10
0b037a  calls 0x0b214c
0b037e  calls 0x0addac
0b0382  calls 0x0b0c08
0b0386  calls 0x0b17b4
0b038a  rets
*/
