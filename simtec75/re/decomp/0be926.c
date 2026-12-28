// cam_fault_heal_clear @ 0be926  (46 bytes)

/* DTC-clear hook: heal 0x5F/0x5E and clear cam mechanical fault latches and FD50.1/.8 */

void cam_fault_heal_clear(void)

{
  obd_fault_heal(0x5f);
  v_flt_active_50 = v_flt_active_50 & 0x7fff | ((v_flt_status_tmp & 2) >> 1) << 0xf;
  obd_fault_heal(0x5e);
  v_flt_active_50 = v_flt_active_50 & 0xbfff | ((v_flt_status_tmp & 2) >> 1) << 0xe;
  DAT_00d4de = 0;
  DAT_00d612 = 0;
  DAT_00d4df = 0;
  DAT_00d613 = 0;
  v_cam_flags = v_cam_flags & 0xfefd;
  return;
}


/* ---- disassembly ----
0be926  mov r12,#0x5f
0be92a  calls 0x0b7548
0be92e  bmov 0xfda8.0xf,0xfd9c.0x1
0be932  mov r12,#0x5e
0be936  calls 0x0b7548
0be93a  bmov 0xfda8.0xe,0xfd9c.0x1
0be93e  movb 0xd4de,0xff1c
0be942  movb 0xd612,0xff1c
0be946  movb 0xd4df,0xff1c
0be94a  movb 0xd613,0xff1c
0be94e  bclr 0xfd50.0x1
0be950  bclr 0xfd50.0x8
0be952  rets
*/
