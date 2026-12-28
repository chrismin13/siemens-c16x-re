// nvm_app_restore_all @ 0dcc36  (320 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* boot (from sys_main): find newest valid adaptive flash slot with id 0x92DCE (0e047e); valid+same
   id -> 0xE776/0xE778 = 0 and base 0xE76E = slot data; else masks 0xFFFF and base 0x4010 (all
   groups to defaults); then calls every nvm_load_* and owner init; ends with crk state 5, 0xCF29 =
   0xAA, 0xE750 = boot status 0xF3A0 & 0x3F */

void nvm_app_restore_all(void)

{
  nvm_blk_find(0x2dce,0x24);
  if (((v_nvm_flags & 0x10) == 0) || ((v_nvm_flags & 0x40) != 0)) {
    v_nvm_reset_mask_a = 0xffff;
    v_nvm_reset_mask_b = 0xffff;
    v_nvm_blk_base = 0x4010;
    v_nvm_blk_base_hi = 0;
  }
  else {
    v_nvm_reset_mask_a = 0;
    v_nvm_reset_mask_b = 0;
    v_nvm_blk_base = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
    v_nvm_blk_base_hi = v_nvm_slot_page >> 2;
  }
  nvm_load_ccp_resume();
  nvm_vin_read();
  nvm_load_counters();
  nvm_tyre_read();
  nvm_vmax_read();
  nvm_load_imm();
  imm_startup_check();
  nvm_prog_counter_read();
  nvm_c8b5_read();
  nvm_load_grp_e3d8();
  diag_boot_id_init();
  sys_cal_id_check();
  if ((v_sys_mode & 1) == 0) {
    sys_cal_copy_f6b8();
    sys_trans_mode_from_config();
    cru_load_learned();
    nvm_load_pump_prime_cnt();
    nvm_load_fault_mem();
    nvm_load_fault_frames();
    nvm_load_knock_adapt();
    nvm_load_e09c_grp();
    nvm_load_lam_ltft();
    nvm_load_grp_f5a2();
    nvm_load_thr_stops();
    nvm_load_cc44();
    nvm_load_clutch_learned();
    nvm_load_cam_ref();
    nvm_load_idle_floor();
    nvm_load_e3ce_grp();
    nvm_load_e114();
    nvm_load_cb44_temp();
    nvm_calram_patch_check();
    sens_oil_lvl_nvm_load();
    nvm_load_cam_adapt();
    nvm_load_d384_grp();
    nvm_load_tq_mon_cnt();
    nvm_load_start_adapt();
    nvm_load_thst_flags();
    nvm_load_brake_ref();
  }
  v_crk_sync_state = 5;
  v_kl15_edge_marker = 0xaa;
  _v_rom_fault_src = DAT_00f3a0 & 0x3f;
  if (DAT_09004c != -0x58) {
    _v_rom_fault_src = DAT_00f3a0 & 0x3e;
  }
  if ((DAT_00fd74 & 0x80) == 0) {
    _v_rom_fault_src = _v_rom_fault_src | 0x400;
  }
  obd_fault_report_rom();
  DAT_00fda6 = DAT_00fda6 & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
  v_eng_state = 0;
  v_eng_flags = v_eng_flags | 1;
  v_crc_status = v_crc_status | 0x1084;
  sys_egas_reset_latch_chk();
  return;
}


/* ---- disassembly ----
0dcc36  mov r12,#0x2dce
0dcc3a  mov r13,#0x24
0dcc3e  calls 0x0e047e
0dcc42  jnb 0xfd84.0x4,0x0dcc6c
0dcc46  jb 0xfd84.0x6,0x0dcc6c
0dcc4a  mov 0xe776,0xff1c
0dcc4e  mov 0xe778,0xff1c
0dcc52  mov r12,0xf68e
0dcc56  mov r13,0xf690
0dcc5a  mov r14,r13
0dcc5c  shl r14,#0xe
0dcc5e  or r12,r14
0dcc60  shr r13,#0x2
0dcc62  mov 0xe76e,r12
0dcc66  mov 0xe770,r13
0dcc6a  jmpr cc_UC,0x0dcc82
0dcc6c  LAB_0dcc6c: mov 0xe776,0xff1e
0dcc70  mov 0xe778,0xff1e
0dcc74  mov r12,#0x4010
0dcc78  mov r13,#0x0
0dcc7a  mov 0xe76e,r12
0dcc7e  mov 0xe770,r13
0dcc82  LAB_0dcc82: calls 0x0ddeee
0dcc86  calls 0x0b841e
0dcc8a  calls 0x0dd4cc
0dcc8e  calls 0x0b85cc
0dcc92  calls 0x0b84d2
0dcc96  calls 0x0dcfb4
0dcc9a  calls 0x0b0fee
0dcc9e  calls 0x0b8352
0dcca2  calls 0x0b86a8
0dcca6  calls 0x0ddfaa
0dccaa  calls 0x0b7f2c
0dccae  calls 0x0d4cf0
0dccb2  movb RL1,0xce0c
0dccb6  jb r1.0x0,0x0dcd22
0dccba  calls 0x0d4d3e
0dccbe  calls 0x0d3cdc
0dccc2  calls 0x0b34c4
0dccc6  calls 0x0dd5d8
0dccca  calls 0x0dd982
0dccce  calls 0x0ddade
0dccd2  calls 0x0dd85a
0dccd6  calls 0x0dd7e6
0dccda  calls 0x0dd670
0dccde  calls 0x0de14a
0dcce2  calls 0x0dd8da
0dcce6  calls 0x0dd630
0dccea  calls 0x0dd60a
0dccee  calls 0x0ddda2
0dccf2  calls 0x0ddd46
0dccf6  calls 0x0dde34
0dccfa  calls 0x0dde88
0dccfe  calls 0x0ddec4
0dcd02  calls 0x09b32a
0dcd06  calls 0x0c3b70
0dcd0a  calls 0x0de1be
0dcd0e  calls 0x0de348
0dcd12  calls 0x0de322
0dcd16  calls 0x0de452
0dcd1a  calls 0x0de4d6
0dcd1e  calls 0x0de52c
0dcd22  LAB_0dcd22: movb RL1,#0x5
0dcd24  movb 0xf3be,RL1
0dcd28  movb RL2,#0xaa
0dcd2c  movb 0xcf29,RL2
0dcd30  mov r12,0xf3a0
0dcd34  and r12,#0x3f
0dcd38  mov 0xe750,r12
0dcd3c  movb RL3,0x804c
0dcd40  cmpb RL3,#0xa8
0dcd44  jmpr cc_EQ,0x0dcd4e
0dcd46  mov r13,#0xfffe
0dcd4a  and 0xe750,r13
0dcd4e  LAB_0dcd4e: jb 0xfd74.0x7,0x0dcd5a
0dcd52  mov r12,#0x400
0dcd56  or 0xe750,r12
0dcd5a  LAB_0dcd5a: calls 0x0b7248
0dcd5e  bmov 0xfda6.0x8,0xfd9c.0x1
0dcd62  movb 0xcc01,0xff1c
0dcd66  bset 0xfdbe.0x0
0dcd68  mov r12,#0x1084
0dcd6c  or 0xf3b0,r12
0dcd70  calls 0x0ce2a6
0dcd74  rets
*/
