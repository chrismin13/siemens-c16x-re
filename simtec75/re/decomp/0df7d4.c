// nvm_store_all @ 0df7d4  (422 bytes)

/* called by nvm_blk_write after the slot header: base 0xE76E = new slot data; first re-inits every
   group whose bit is set in 0xE776/0xE778 (bit14 also obd_dtc_clear(0xFF), bit15 sets 0xFD4A.6),
   then calls every nvm_store_* and the owner writers (0d3ed0 config, 0b269a netcfg, 0b848a VIN,
   0b3548 cruise, 0b83b4/0b866c/0b8558/0b86f4 DIDs, 0cc158, 0c3e9e, 0afb92) */

void nvm_store_all(ushort param_1)

{
  v_nvm_blk_base = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
  v_nvm_blk_base_hi = v_nvm_slot_page >> 2;
  if ((v_nvm_reset_mask_a != 0) || (param_1 = v_nvm_reset_mask_b, v_nvm_reset_mask_b != 0)) {
    if ((v_nvm_reset_mask_a & 1) != 0) {
      nvm_load_knock_adapt(v_nvm_reset_mask_a,param_1);
    }
    if ((v_nvm_reset_mask_a & 2) != 0) {
      nvm_load_e09c_grp();
    }
    if ((v_nvm_reset_mask_a & 4) != 0) {
      nvm_load_lam_ltft();
    }
    if ((v_nvm_reset_mask_a & 0x10) != 0) {
      nvm_load_clutch_learned();
    }
    if ((v_nvm_reset_mask_a & 0x20) != 0) {
      nvm_load_cam_ref();
    }
    if ((v_nvm_reset_mask_a & 0x80) != 0) {
      nvm_load_thr_stops();
    }
    if ((v_nvm_reset_mask_a & 0x100) != 0) {
      nvm_load_idle_floor();
    }
    if ((v_nvm_reset_mask_a & 0x200) != 0) {
      nvm_load_e3ce_grp();
    }
    if ((v_nvm_reset_mask_a & 0x400) != 0) {
      nvm_load_e114();
    }
    if ((v_nvm_reset_mask_a & 0x800) != 0) {
      nvm_load_cb44_temp();
    }
    if ((v_nvm_reset_mask_a & 0x1000) != 0) {
      nvm_load_ccp_resume();
    }
    if ((v_nvm_reset_mask_b & 0x200) != 0) {
      nvm_load_grp_e3d8();
      nvm_load_grp_f5a2();
    }
    if ((v_nvm_reset_mask_b & 0x400) != 0) {
      nvm_load_cam_adapt();
    }
    if ((v_nvm_reset_mask_a & 0x4000) != 0) {
      obd_dtc_clear(0xff);
      v_p0704_cnt = 0;
    }
    if ((v_nvm_reset_mask_a & 0x8000) != 0) {
      v_diag_ign_flags = v_diag_ign_flags | 0x40;
    }
    if ((v_nvm_reset_mask_a & 0x2000) != 0) {
      sens_oil_lvl_nvm_load();
    }
    if ((v_nvm_reset_mask_b & 0x10) != 0) {
      nvm_load_tq_mon_cnt();
    }
    if ((v_nvm_reset_mask_a & 8) != 0) {
      nvm_load_d384_grp();
    }
    if ((v_nvm_reset_mask_b & 0x800) != 0) {
      nvm_load_start_adapt();
    }
  }
  nvm_store_knock_adapt();
  nvm_store_e09c_grp();
  nvm_store_lam_ltft();
  nvm_store_thr_stops();
  nvm_store_cc44();
  nvm_store_clutch_learned();
  nvm_store_cam_ref();
  nvm_store_idle_floor();
  nvm_store_e3ce_grp();
  nvm_store_e114();
  nvm_store_cb44_temp();
  nvm_store_ccp_resume();
  nvm_store_grp_e3d8();
  nvm_store_cam_adapt();
  nvm_store_tq_mon_cnt();
  nvm_store_d384_grp();
  nvm_store_start_adapt();
  nvm_store_imm();
  nvm_store_imm_state();
  nvm_store_imm_cca3();
  sys_config_write();
  can_netcfg_write_flash();
  nvm_vin_write();
  nvm_store_counters();
  nvm_store_pump_prime_cnt();
  nvm_tyre_write();
  nvm_vmax_write();
  cru_store_learned();
  nvm_prog_counter_write();
  nvm_c8b5_write();
  nvm_store_fault_mem();
  nvm_store_fault_frames();
  sys_ols_nvm_store();
  sens_oil_lvl_nvm_save();
  nvm_store_thst_flags();
  drv_brake_decel_eval();
  return;
}


/* ---- disassembly ----
0df7d4  mov r12,0xf68e
0df7d8  mov r13,0xf690
0df7dc  mov r14,r13
0df7de  shl r14,#0xe
0df7e0  or r12,r14
0df7e2  shr r13,#0x2
0df7e4  mov 0xe76e,r12
0df7e8  mov 0xe770,r13
0df7ec  mov r14,0xe776
0df7f0  jmpr cc_NE,0x0df7fa
0df7f2  mov r15,0xe778
0df7f6  jmpa cc_EQ,0x0df8e8
0df7fa  LAB_0df7fa: mov r12,0xe776
0df7fe  jnb r12.0x0,0x0df806
0df802  calls 0x0dd85a
0df806  LAB_0df806: mov r12,0xe776
0df80a  jnb r12.0x1,0x0df812
0df80e  calls 0x0dd7e6
0df812  LAB_0df812: mov r12,0xe776
0df816  jnb r12.0x2,0x0df81e
0df81a  calls 0x0dd670
0df81e  LAB_0df81e: mov r12,0xe776
0df822  jnb r12.0x4,0x0df82a
0df826  calls 0x0dd60a
0df82a  LAB_0df82a: mov r12,0xe776
0df82e  jnb r12.0x5,0x0df836
0df832  calls 0x0ddda2
0df836  LAB_0df836: mov r12,0xe776
0df83a  jnb r12.0x7,0x0df842
0df83e  calls 0x0dd8da
0df842  LAB_0df842: mov r12,0xe776
0df846  jnb r12.0x8,0x0df84e
0df84a  calls 0x0ddd46
0df84e  LAB_0df84e: mov r12,0xe776
0df852  jnb r12.0x9,0x0df85a
0df856  calls 0x0dde34
0df85a  LAB_0df85a: mov r12,0xe776
0df85e  jnb r12.0xa,0x0df866
0df862  calls 0x0dde88
0df866  LAB_0df866: mov r12,0xe776
0df86a  jnb r12.0xb,0x0df872
0df86e  calls 0x0ddec4
0df872  LAB_0df872: mov r12,0xe776
0df876  jnb r12.0xc,0x0df87e
0df87a  calls 0x0ddeee
0df87e  LAB_0df87e: mov r12,0xe778
0df882  jnb r12.0x9,0x0df88e
0df886  calls 0x0ddfaa
0df88a  calls 0x0de14a
0df88e  LAB_0df88e: mov r12,0xe778
0df892  jnb r12.0xa,0x0df89a
0df896  calls 0x0de1be
0df89a  LAB_0df89a: mov r12,0xe776
0df89e  jnb r12.0xe,0x0df8ae
0df8a2  mov r12,#0xff
0df8a6  calls 0x0b75cc
0df8aa  movb 0xcc0e,0xff1c
0df8ae  LAB_0df8ae: mov r12,0xe776
0df8b2  jnb r12.0xf,0x0df8b8
0df8b6  bset 0xfd4a.0x6
0df8b8  LAB_0df8b8: mov r12,0xe776
0df8bc  jnb r12.0xd,0x0df8c4
0df8c0  calls 0x0c3b70
0df8c4  LAB_0df8c4: mov r12,0xe778
0df8c8  jnb r12.0x4,0x0df8d0
0df8cc  calls 0x0de322
0df8d0  LAB_0df8d0: mov r12,0xe776
0df8d4  jnb r12.0x3,0x0df8dc
0df8d8  calls 0x0de348
0df8dc  LAB_0df8dc: mov r12,0xe778
0df8e0  jnb r12.0xb,0x0df8e8
0df8e4  calls 0x0de452
0df8e8  LAB_0df8e8: calls 0x0debce
0df8ec  calls 0x0dec28
0df8f0  calls 0x0deaf4
0df8f4  calls 0x0dec8e
0df8f8  calls 0x0dea92
0df8fc  calls 0x0dea64
0df900  calls 0x0df1be
0df904  calls 0x0df18c
0df908  calls 0x0df214
0df90c  calls 0x0df246
0df910  calls 0x0df278
0df914  calls 0x0df292
0df918  calls 0x0df2ee
0df91c  calls 0x0df4d6
0df920  calls 0x0df62c
0df924  calls 0x0df646
0df928  calls 0x0df6f0
0df92c  calls 0x0de556
0df930  calls 0x0de82e
0df934  calls 0x0de91c
0df938  calls 0x0d3ed0
0df93c  calls 0x0b269a
0df940  calls 0x0b848a
0df944  calls 0x0de95a
0df948  calls 0x0dea4a
0df94c  calls 0x0b866c
0df950  calls 0x0b8558
0df954  calls 0x0b3548
0df958  calls 0x0b83b4
0df95c  calls 0x0b86f4
0df960  calls 0x0ded1c
0df964  calls 0x0dee54
0df968  calls 0x0cc158
0df96c  calls 0x0c3e9e
0df970  calls 0x0df77e
0df974  calls 0x0afb92
0df978  rets
*/
