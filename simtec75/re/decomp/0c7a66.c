// thr_diag_engstop @ 0c7a66  (30 bytes)

/* engine-stop init (0d97a8): heals fault 0x3F (P2101), reloads 0xCAD7 and 0xCAD9 */

void thr_diag_engstop(void)

{
  obd_fault_heal(0x3f);
  DAT_00fda4 = DAT_00fda4 & 0x7fff | ((v_flt_status_tmp & 2) >> 1) << 0xf;
  v_thr_pos_err_deb = c_thr_deb_pos_err;
  v_thr_ctrl_err_deb = c_thr_deb_ctrl_effort;
  return;
}


/* ---- disassembly ----
0c7a66  mov r12,#0x3f
0c7a6a  calls 0x0b7548
0c7a6e  bmov 0xfda4.0xf,0xfd9c.0x1
0c7a72  movb RL1,0x346
0c7a76  movb 0xcad7,RL1
0c7a7a  movb RL2,0x333
0c7a7e  movb 0xcad9,RL2
0c7a82  rets
*/
