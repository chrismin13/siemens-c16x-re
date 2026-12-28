// eng_crank_init @ 0d98ba  (194 bytes)

/* Runs once when cranking begins (from 0dfba4): 0xCC01 = 1, 0xFDBE = 2, 0xFDC0.14. Start fuel
   factor 0xCBE4 = map 0x927C6 (coolant now and at the start); restart factor 0xCBE2 = map 0x92802
   (coolant, seconds stopped 0xE736) when the engine ran before (0xFDC2.6), else 0xFF. Clears the
   hot-soak mark 0xFDC4.1 below cal 0x70380 (0d98e0). Below cal 0x70394 (-39.75 C) a fuel-cut offset
   0xCC07 = cal 0x70265 for 0xE73E = cal 0x706DA segments. Resets lambda, cruise and catalyst
   warm-up, heals faults 0x69 and 0x74, restarts the brake switch check (0d996c), run time 0xE742 =
   0 */

void eng_crank_init(void)

{
  DAT_00cbe0 = 0;
  DAT_00cbe4 = lib_map2d_u8_x8y8(0xa7c6,v_ect,v_ect_start);
  if (((v_start_gear_flags & 2) != 0) && (v_ect < c_hot_restart_ect)) {
    v_start_gear_flags = v_start_gear_flags & 0xfffd;
  }
  if ((v_eng_flags2 & 0x40) == 0) {
    DAT_00cbe2 = 0xff;
  }
  else {
    DAT_00cbe2 = lib_map2d_u8_x8y16(0xa802,v_ect,v_stop_time_s);
  }
  lam_htr_front_init();
  lam_htr_rear_init();
  lam_crank_diag_init();
  evap_restart_req();
  evap_ctrl_reset_w();
  air_model_init();
  __atomic(1);
  v_eng_flags = v_eng_flags & 0xfffd | 0x3f;
  v_eng_state = 1;
  v_eng_trans_pulse = v_eng_trans_pulse | 0x4000;
  misf_peak_reset();
  misf_peak_clear();
  if (v_ect < c_fc_cold_coolant) {
    v_fc_entry_ofs32 = c_fc_entry_ofs_cold;
    v_fc_cold_hold = c_fc_cold_hold_segs;
  }
  cat_dewpoint_reset();
  cru_init();
  obd_fault_heal(0x69);
  DAT_00fdaa = DAT_00fdaa & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
  obd_fault_heal(0x74);
  DAT_00fdac = DAT_00fdac & 0xffef | ((v_flt_status_tmp & 2) >> 1) << 4;
  lam_start_init();
  drv_brake_plaus_reset();
  v_fc_reinhibit_cnt = 0;
  v_eng_fc_flags = v_eng_fc_flags & 0xffdf;
  v_run_time_100ms = 0;
  return;
}


/* ---- disassembly ----
0d98ba  movb 0xcbe0,0xff1c
0d98be  mov r12,#0xa7c6
0d98c2  movbz r13,0xcb55
0d98c6  movbz r14,0xcb57
0d98ca  calls 0x0a36bc
0d98ce  movb 0xcbe4,RL4
0d98d2  jnb 0xfdc4.0x1,0x0d98e2
0d98d6  movb RL1,0xcb55
0d98da  cmpb RL1,0x380
0d98de  jmpr cc_NC,0x0d98e2
0d98e0  bclr 0xfdc4.0x1
0d98e2  LAB_0d98e2: jnb 0xfdc2.0x6,0x0d98fc
0d98e6  mov r12,#0xa802
0d98ea  movbz r13,0xcb55
0d98ee  mov r14,0xe736
0d98f2  calls 0x0a37e4
0d98f6  movb 0xcbe2,RL4
0d98fa  jmpr cc_UC,0x0d9900
0d98fc  LAB_0d98fc: movb 0xcbe2,0xff1e
0d9900  LAB_0d9900: calls 0x0ca748
0d9904  calls 0x0ca75e
0d9908  calls 0x0c34a8
0d990c  calls 0x0ac2de
0d9910  calls 0x0ab832
0d9914  calls 0x0c493a
0d9918  atomic #0x1
0d991a  bfldl 0xfdbe,#0x2,#0x3f
0d991e  movb RL1,#0x1
0d9920  movb 0xcc01,RL1
0d9924  bset 0xfdc0.0xe
0d9926  calls 0x0c71d8
0d992a  calls 0x0cad16
0d992e  movb RL1,0xcb55
0d9932  cmpb RL1,0x394
0d9936  jmpr cc_NC,0x0d9948
0d9938  movb RL2,0x265
0d993c  movb 0xcc07,RL2
0d9940  mov r12,0x6da
0d9944  mov 0xe73e,r12
0d9948  LAB_0d9948: calls 0x0ce906
0d994c  calls 0x0b3494
0d9950  mov r12,#0x69
0d9954  calls 0x0b7548
0d9958  bmov 0xfdaa.0x9,0xfd9c.0x1
0d995c  mov r12,#0x74
0d9960  calls 0x0b7548
0d9964  bmov 0xfdac.0x4,0xfd9c.0x1
0d9968  calls 0x0d7bc6
0d996c  calls 0x0af0ae
0d9970  movb 0xcc0a,0xff1c
0d9974  bclr 0xfd80.0x5
0d9976  mov 0xe742,0xff1c
0d997a  rets
*/
