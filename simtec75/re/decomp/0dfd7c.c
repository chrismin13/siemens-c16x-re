// sys_pwr_hook_kl15_on @ 0dfd7c  (138 bytes)

/* Ignition on: holds the main relay (FDCC.9, FDCA.9, FD06.7), marks 0xCF29 = 0x55, clears 0xE7D0
   and starts the parts that begin fresh with every ignition cycle, among them the safety monitor
   (0a63fe, skipped while 0xCE0C.0 is set) */

void sys_pwr_hook_kl15_on(void)

{
  DAT_00fdcc = DAT_00fdcc | 0x200;
  v_odrvA_out = v_odrvA_out | 0x200;
  DAT_00a000 = v_ext_latch | 0x80;
  __atomic(3);
  v_kl15_edge_marker = 0x55;
  v_afterrun_nokl15_cnt = 0;
  v_ext_latch = DAT_00a000;
  sens_pedal_faults_heal();
  fuel_cyl_disable_mask();
  tq_damp_reset();
  sys_starter_kl15_on();
  obd_blink_init();
  obd_o2_release_init();
  lam_diag_clear_done();
  sens_oil_lvl_init();
  cam_faults_heal();
  cam_diag_heal_all();
  cam_fault_heal_clear();
  air_ve_clear();
  drv_brake_plaus_init_b();
  tq_revlim_clear_drpm();
  if ((v_sys_mode & 1) == 0) {
    can_nm_start();
    sys_config_cal_830();
    obd_fault_id_flags_init();
    mon_init();
    cru_init();
    imm_task();
    idle_ctrl_reset();
  }
  diag_devctl_stop_all();
  cru_devctl_inhibit_start();
  misf_warmup_blend_init();
  return;
}


/* ---- disassembly ----
0dfd7c  bset 0xfdcc.0x9
0dfd7e  bset 0xfdca.0x9
0dfd80  bset 0xfd06.0x7
0dfd82  atomic #0x3
0dfd84  mov r12,0xfd06
0dfd88  extp 0x2, #0x1
0dfd8c  mov 0x2000,r12
0dfd90  movb RL1,#0x55
0dfd94  movb 0xcf29,RL1
0dfd98  mov 0xe7d0,0xff1c
0dfd9c  calls 0x0ce05a
0dfda0  calls 0x0baece
0dfda4  calls 0x0d1512
0dfda8  calls 0x0ce322
0dfdac  calls 0x0b6924
0dfdb0  calls 0x0b4ce0
0dfdb4  calls 0x0c350c
0dfdb8  calls 0x0c3f88
0dfdbc  calls 0x0b2ff0
0dfdc0  calls 0x0bf28c
0dfdc4  calls 0x0be926
0dfdc8  calls 0x0c59f2
0dfdcc  calls 0x0af144
0dfdd0  calls 0x0c8580
0dfdd4  movb RL1,0xce0c
0dfdd8  jb r1.0x0,0x0dfdf8
0dfddc  calls 0x0b2274
0dfde0  calls 0x0d3f38
0dfde4  calls 0x0b6b2c
0dfde8  calls 0x0a63fe
0dfdec  calls 0x0b3494
0dfdf0  calls 0x0b1076
0dfdf4  calls 0x0bb62a
0dfdf8  LAB_0dfdf8: calls 0x0b908a
0dfdfc  calls 0x0b35ba
0dfe00  calls 0x0b5db2
0dfe04  rets
*/
