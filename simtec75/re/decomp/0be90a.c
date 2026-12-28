// cam_sol_fault_heal_init @ 0be90a  (28 bytes)

/* init: clear FD50.1 and heal solenoid faults 0x5F/0x5E */

void cam_sol_fault_heal_init(void)

{
  v_cam_flags = v_cam_flags & 0xfffd;
  obd_fault_heal(0x5f);
  v_flt_active_50 = v_flt_active_50 & 0x7fff | ((v_flt_status_tmp & 2) >> 1) << 0xf;
  obd_fault_heal(0x5e);
  v_flt_active_50 = v_flt_active_50 & 0xbfff | ((v_flt_status_tmp & 2) >> 1) << 0xe;
  return;
}


/* ---- disassembly ----
0be90a  bclr 0xfd50.0x1
0be90c  mov r12,#0x5f
0be910  calls 0x0b7548
0be914  bmov 0xfda8.0xf,0xfd9c.0x1
0be918  mov r12,#0x5e
0be91c  calls 0x0b7548
0be920  bmov 0xfda8.0xe,0xfd9c.0x1
0be924  rets
*/
