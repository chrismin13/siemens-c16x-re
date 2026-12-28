// eng_stop_init @ 0d97a8  (274 bytes)

/* Sets everything to "engine stopped": 0xCC01 = 0, state word 0xFDBE = 1, 0xFDC2 and 0x0051 (keeps
   bits 0, 4, 6; 0d97b6), 0xFDC0.15, and clears the after-start, fuel cut, clutch, torque, lambda,
   A/C and ignition states with many start routines (0xE6EA, 0xE6EC, 0xE6EE, 0xCC0A, 0xF630, 0xF632
   = 0). Runs at power-up (from 0dcd76) and from the ignition state routines when the engine stops
   (0dfbae, 0dfbd8, 0dfc24, 0dfd6e). With the ignition off it also closes the diagnosis drive cycle
   (0d9856) */

void eng_stop_init(void)

{
  v_eng_state = 0;
  __atomic(1);
  v_eng_flags = v_eng_flags & 0xfffe | 0x3f;
  v_eng_flags2 = v_eng_flags2 & 0x51;
  v_eng_trans_pulse = v_eng_trans_pulse | 0x8000;
  sens_cadb_filter_init();
  drv_clutch_soft_reset();
  crk_fault_heal_check();
  DAT_00cd31 = 0xc0;
  DAT_00cd30 = 0xc0;
  DAT_00cd2f = 0xc0;
  DAT_00cd2e = 0xc0;
  v_start_gear_flags = v_start_gear_flags & 0xc7fe;
  v_tmr_catstart_window = 0;
  v_tmr_catstart_lean = 0;
  v_catstart_lean_ofs = 0;
  v_ase_enrich = 0;
  v_eng_flags2 = v_eng_flags2 & 0xfdfd;
  DAT_00e6ee = 0;
  v_pwr_flags = v_pwr_flags & 0xfdff;
  v_fullload_enrich = 0;
  fuel_inj_calc_init();
  lam_trim_mon_stop();
  tq_esp_init_b();
  tq_msr_init_b();
  tq_tcu_init_b();
  DAT_00cbe0 = 0;
  v_air_charge_pred = 0;
  v_air_flow_ref = 0;
  v_idle_err = 0;
  v_air_p_man = v_air_p_amb;
  v_eng_flags2 = v_eng_flags2 & 0xf3ff;
  v_eng_flags3 = v_eng_flags3 & 0xafff;
  v_nvm_wr_counter = 0;
  fuel_transient_comp_reset();
  lam_stop_init();
  v_swtmr_crank_runup = 0;
  v_start_gear_flags = v_start_gear_flags & 0xffbf;
  v_cru_flags2 = v_cru_flags2 & 0xefff;
  air_runner_out_init_b();
  air_intake_switch_init();
  v_eng_flags3 = v_eng_flags3 & 0xdfff;
  if ((v_pwr_flags & 0x800) == 0) {
    obd_drivecycle_end_heal();
    obd_fault_aging();
    obd_drivecycle_reset();
    v_app_flags = v_app_flags & 0xfbff;
  }
  knk_ctrl_init();
  ac_restart_delay_clear();
  sens_map_puls_reset();
  ign_coil_diag_init();
  misf_engstop_init();
  thr_diag_engstop();
  air_mass_int_init();
  air_p0068_heal();
  sens_ect_diag_reset();
  cam_park_dwell_reset();
  cam_sys_stop();
  cam_unstick_stop_reset();
  tq_cyl_cut_init();
  ign_flap_corr_init();
  ign_clr_fd82_11();
  misf_rough_blend_init();
  v_eng_flags3 = v_eng_flags3 & 0x7fff;
  v_fc_reinhibit_cnt = 0;
  v_eng_fc_flags = v_eng_fc_flags & 0xffdf;
  fuel_start_adapt_stop();
  fuel_start_adapt_reset_init();
  return;
}


/* ---- disassembly ----
0d97a8  movb 0xcc01,0xff1c
0d97ac  atomic #0x1
0d97ae  bfldl 0xfdbe,#0x1,#0x3f
0d97b2  mov r12,#0x51
0d97b6  and 0xfdc2,r12
0d97ba  bset 0xfdc0.0xf
0d97bc  bclr 0xfdc2.0xd
0d97be  calls 0x0d4e24
0d97c2  calls 0x0b2d00
0d97c6  calls 0x0b304a
0d97ca  movb RL1,#0xc0
0d97ce  movb 0xcd31,RL1
0d97d2  movb 0xcd30,RL1
0d97d6  movb 0xcd2f,RL1
0d97da  movb 0xcd2e,RL1
0d97de  bclr 0xfdc4.0xd
0d97e0  bclr 0xfdc4.0xc
0d97e2  bclr 0xfdc4.0x0
0d97e4  bclr 0xfdc4.0xb
0d97e6  mov 0xf632,0xff1c
0d97ea  mov 0xf630,0xff1c
0d97ee  mov 0xe6ec,0xff1c
0d97f2  bclr 0xfdc2.0x1
0d97f4  mov 0xe6ea,0xff1c
0d97f8  bclr 0xfdc2.0x9
0d97fa  mov 0xe6ee,0xff1c
0d97fe  bclr 0xfd8a.0x9
0d9800  mov 0xe6fc,0xff1c
0d9804  calls 0x0d5d62
0d9808  calls 0x0ca062
0d980c  calls 0x0d292a
0d9810  calls 0x0d37ce
0d9814  calls 0x0d3162
0d9818  movb 0xcbe0,0xff1c
0d981c  bclr 0xfd7e.0xe
0d981e  mov 0xd6de,0xff1c
0d9822  mov 0xd6e4,0xff1c
0d9826  mov 0xe170,0xff1c
0d982a  mov r12,0xd706
0d982e  mov 0xd702,r12
0d9832  bclr 0xfdc2.0xb
0d9834  bclr 0xfdc2.0xa
0d9836  bclr 0xfd7e.0xc
0d9838  mov 0xf67e,0xff1c
0d983c  calls 0x0d4738
0d9840  calls 0x0d7bb0
0d9844  mov 0xf634,0xff1c
0d9848  bclr 0xfdc4.0x6
0d984a  bclr 0xfd3e.0xc
0d984c  calls 0x0d6a02
0d9850  calls 0x0d5738
0d9854  bclr 0xfd7e.0xd
0d9856  jb 0xfd8a.0xb,0x0d9868
0d985a  calls 0x0c904c
0d985e  calls 0x0b7364
0d9862  calls 0x0c91e0
0d9866  bclr 0xfdc6.0xa
0d9868  LAB_0d9868: calls 0x0c1d5a
0d986c  calls 0x0aefbe
0d9870  calls 0x0c672e
0d9874  calls 0x0ba0bc
0d9878  calls 0x0c6a40
0d987c  calls 0x0c7a66
0d9880  calls 0x0c48ac
0d9884  calls 0x0caa68
0d9888  calls 0x0cf754
0d988c  calls 0x0bf272
0d9890  calls 0x0c0ac4
0d9894  calls 0x0c150a
0d9898  calls 0x0d3a12
0d989c  calls 0x0ba15c
0d98a0  calls 0x0dbc5a
0d98a4  calls 0x0aa0b0
0d98a8  bclr 0xfd7e.0xf
0d98aa  movb 0xcc0a,0xff1c
0d98ae  bclr 0xfd80.0x5
0d98b0  calls 0x0cf860
0d98b4  calls 0x0aacc8
0d98b8  rets
*/
