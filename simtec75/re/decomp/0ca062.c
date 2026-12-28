// lam_trim_mon_stop @ 0ca062  (52 bytes)

/* called by eng_stop_init: clears 0xFDBC/0xF5C0..0xF5C6 and reports P0169 (0x75) pass if monitor
   ran */

void lam_trim_mon_stop(void)

{
  DAT_00fdbc = 0;
  DAT_00f5c0 = 0;
  DAT_00f5c6 = 0;
  v_lam_trim_hi_cnt = 0;
  v_lam_trim_lo_cnt = 0;
  if ((((v_pwr_flags & 0x800) == 0) && ((DAT_00e338 & 0x10) == 0)) && ((DAT_00e338 & 0x20) != 0)) {
    obd_fault_report(0x75,0);
    DAT_00fdac = DAT_00fdac & 0xffdf | ((v_flt_status_tmp & 2) >> 1) << 5;
  }
  return;
}


/* ---- disassembly ----
0ca062  mov 0xfdbc,0xff1c
0ca066  mov 0xf5c0,0xff1c
0ca06a  mov 0xf5c6,0xff1c
0ca06e  mov 0xf5c2,0xff1c
0ca072  mov 0xf5c4,0xff1c
0ca076  jb 0xfd8a.0xb,0x0ca094
0ca07a  movb RL1,0xe338
0ca07e  jb r1.0x4,0x0ca094
0ca082  jnb r1.0x5,0x0ca094
0ca086  mov r12,#0x75
0ca08a  mov r13,#0x0
0ca08c  calls 0x0b6f98
0ca090  bmov 0xfdac.0x5,0xfd9c.0x1
0ca094  LAB_0ca094: rets
*/
