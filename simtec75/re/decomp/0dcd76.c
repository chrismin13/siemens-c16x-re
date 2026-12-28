// sys_app_init @ 0dcd76  (574 bytes)

/* Starts all program parts once (task 0x1B, pointer 0x92F64): calls the start routine of each
   function, starts the endless timers 0xF600, 0xF636, 0xF63C, takes the lowest idle target 0xE17E
   from 8 idle maps at the warmest point of axis 0x70EF6 (0x7D014, 7D008, 7CFFC, 7CFDC, 7CFD0,
   7CFC4, 7CFE8, 7D020), and as its last step sets FDC6.3, which lets the 10, 100 and 1000 ms work
   begin */

void sys_app_init(void)

{
  ushort uVar1;
  
  DAT_00cbd4 = 0;
  obd_fault_id_flags_init();
  obd_drivecycle_reset();
  mon_init();
  imm_lockout_start();
  v_app_flags = v_app_flags | 0x5000;
  sens_temp_boot_init();
  v_iat = c_iat_def_warm;
  sens_iat_task();
  sens_temp_tables_task();
  sens_temp_tables_task();
  sens_temp_tables_task();
  sens_temp_tables_task();
  sens_temp_tables_task();
  sens_temp_start_latch();
  sys_slot_loop();
  sys_set_e6da_10();
  sys_ols_init();
  cat_temp_init();
  knk_ctrl_init();
  sens_pedal_init();
  thr_init();
  tq_init_all();
  ign_init_all();
  thr_crank_setpoint_clear();
  cool_oil_temp_init();
  v_cut_ramp_mode = 0;
  v_cut_ramp_steps = 0;
  catstart_window_seg();
  switchD_0a0736::evap_ctrl_init();
  evap_phase_clear();
  fuel_inj_calc_init();
  sys_ubatt_coil_init();
  fuel_cons_init();
  v_fuel_level_raw2 = (ushort)DAT_00ceda << 1;
  lam_boot_init();
  v_swtmr_1s = 0x168;
  DAT_00f600 = 1;
  DAT_00f636 = 1;
  DAT_00f63c = 1;
  obd_outdiag_tmr_init();
  drv_flare_init();
  io_gen_lamp_check_init();
  air_runner_out_init_a();
  air_intake_switch_clear();
  cool_fan_init();
  lib_axis_set_a_u8(0xef6,0x1c,0xff);
  DAT_00e17e = lib_split1d_u16(0x1014,0x1f);
  uVar1 = lib_split1d_u16(0x1008,0x1f);
  if (DAT_00e17e <= uVar1) {
    uVar1 = DAT_00e17e;
  }
  DAT_00e17e = uVar1;
  uVar1 = lib_split1d_u16(0xffc,0x1f);
  if (DAT_00e17e <= uVar1) {
    uVar1 = DAT_00e17e;
  }
  DAT_00e17e = uVar1;
  uVar1 = lib_split1d_u16(0xfdc,0x1f);
  if (DAT_00e17e <= uVar1) {
    uVar1 = DAT_00e17e;
  }
  DAT_00e17e = uVar1;
  uVar1 = lib_split1d_u16(0xfd0,0x1f);
  if (DAT_00e17e <= uVar1) {
    uVar1 = DAT_00e17e;
  }
  DAT_00e17e = uVar1;
  uVar1 = lib_split1d_u16(0xfc4,0x1f);
  if (DAT_00e17e <= uVar1) {
    uVar1 = DAT_00e17e;
  }
  DAT_00e17e = uVar1;
  uVar1 = lib_split1d_u16(0xfe8,0x1f);
  if (DAT_00e17e <= uVar1) {
    uVar1 = DAT_00e17e;
  }
  DAT_00e17e = uVar1;
  uVar1 = lib_split1d_u16(0x1020,0x1f);
  if (DAT_00e17e <= uVar1) {
    uVar1 = DAT_00e17e;
  }
  DAT_00e17e = uVar1;
  v_idle_floor_vbatt = DAT_00e17e;
  fuel_tc_thresh_init();
  air_maf_minmax_init();
  air_model_init();
  air_upstream_pres_calc();
  air_path_adapt_1s();
  air_ve_init();
  air_baro_density_1s();
  misf_init();
  misf_drivecycle_init();
  can_tx_init();
  sys_stub_0b2272();
  diag_init();
  diag_dpid_ring_init();
  diag_dpid_sched_reset();
  ccp_init();
  sens_amb_temp_init();
  drv_brake_plaus_init();
  obd_fuel_level_init();
  obd_inhibit_init();
  sys_ols_nvm_load();
  if ((DAT_00fd76 & 1) != 0) {
    cool_thst_diag_init();
    cool_thst_init();
  }
  obd_heal_2b();
  cam_sys_init();
  cam_evt_enable();
  cam_sol_fault_heal_init();
  obd_heal_33();
  obd_heal_36_38();
  fuel_start_adapt_boot_init();
  fuel_start_adapt_init_w();
  v_pump_prime_left = lib_sub_sat_u8(c_pump_prime_max,3);
  v_pump_prime_tmr = 3;
  fuel_pump_on();
  eng_stop_init();
  drv_brake_booster_prep();
  v_app_flags = v_app_flags | 8;
  return;
}


/* ---- disassembly ----
0dcd76  mov [-r0],r8
0dcd78  movb 0xcbd4,0xff1c
0dcd7c  calls 0x0b6b2c
0dcd80  calls 0x0c91e0
0dcd84  calls 0x0a63fe
0dcd88  calls 0x0b13b2
0dcd8c  bset 0xfdc6.0xe
0dcd8e  bset 0xfdc6.0xc
0dcd90  calls 0x0ced5a
0dcd94  movb RL1,0x3bb
0dcd98  movb 0xcb4f,RL1
0dcd9c  calls 0x0cee90
0dcda0  calls 0x0cf418
0dcda4  calls 0x0cf418
0dcda8  calls 0x0cf418
0dcdac  calls 0x0cf418
0dcdb0  calls 0x0cf418
0dcdb4  calls 0x0cee62
0dcdb8  calls 0x0d5430
0dcdbc  calls 0x0d5444
0dcdc0  calls 0x0cbf10
0dcdc4  calls 0x0ce8e8
0dcdc8  calls 0x0c1d5a
0dcdcc  calls 0x0cdd5a
0dcdd0  calls 0x0acf2e
0dcdd4  calls 0x0ce88e
0dcdd8  calls 0x0ce878
0dcddc  calls 0x0ab48c
0dcde0  calls 0x0cf966
0dcde4  movb 0xcc02,0xff1c
0dcde8  movb 0xcc03,0xff1c
0dcdec  calls 0x0d5d46
0dcdf0  calls 0x0ab814
0dcdf4  calls 0x0ac2b6
0dcdf8  calls 0x0d5d62
0dcdfc  calls 0x0dc7a6
0dce00  calls 0x0b67e4
0dce04  movbz r8,0xceda
0dce08  shl r8,#0x2
0dce0a  shr r8,#0x1
0dce0c  mov 0xd33a,r8
0dce10  calls 0x0d7be8
0dce14  mov r8,#0x168
0dce18  mov 0xf66a,r8
0dce1c  mov r12,#0x1
0dce1e  mov 0xf600,r12
0dce22  mov 0xf636,r12
0dce26  mov 0xf63c,r12
0dce2a  calls 0x0daeca
0dce2e  calls 0x0b5054
0dce32  calls 0x0b4f8e
0dce36  calls 0x0d69ec
0dce3a  calls 0x0d572e
0dce3e  calls 0x0b61ae
0dce42  mov r12,#0xef6
0dce46  mov r13,#0x1c
0dce4a  mov r14,#0xff
0dce4e  calls 0x0a3002
0dce52  mov r12,#0x1014
0dce56  mov r13,#0x1f
0dce5a  calls 0x0a31a0
0dce5e  mov 0xe17e,r4
0dce62  mov r12,#0x1008
0dce66  mov r13,#0x1f
0dce6a  calls 0x0a31a0
0dce6e  mov r8,r4
0dce70  cmp r8,0xe17e
0dce74  jmpr cc_NC,0x0dce7a
0dce76  mov 0xe17e,r8
0dce7a  LAB_0dce7a: mov r12,#0xffc
0dce7e  mov r13,#0x1f
0dce82  calls 0x0a31a0
0dce86  mov r8,r4
0dce88  cmp r8,0xe17e
0dce8c  jmpr cc_NC,0x0dce92
0dce8e  mov 0xe17e,r8
0dce92  LAB_0dce92: mov r12,#0xfdc
0dce96  mov r13,#0x1f
0dce9a  calls 0x0a31a0
0dce9e  mov r8,r4
0dcea0  cmp r8,0xe17e
0dcea4  jmpr cc_NC,0x0dceaa
0dcea6  mov 0xe17e,r8
0dceaa  LAB_0dceaa: mov r12,#0xfd0
0dceae  mov r13,#0x1f
0dceb2  calls 0x0a31a0
0dceb6  mov r8,r4
0dceb8  cmp r8,0xe17e
0dcebc  jmpr cc_NC,0x0dcec2
0dcebe  mov 0xe17e,r8
0dcec2  LAB_0dcec2: mov r12,#0xfc4
0dcec6  mov r13,#0x1f
0dceca  calls 0x0a31a0
0dcece  mov r8,r4
0dced0  cmp r8,0xe17e
0dced4  jmpr cc_NC,0x0dceda
0dced6  mov 0xe17e,r8
0dceda  LAB_0dceda: mov r12,#0xfe8
0dcede  mov r13,#0x1f
0dcee2  calls 0x0a31a0
0dcee6  mov r8,r4
0dcee8  cmp r8,0xe17e
0dceec  jmpr cc_NC,0x0dcef2
0dceee  mov 0xe17e,r8
0dcef2  LAB_0dcef2: mov r12,#0x1020
0dcef6  mov r13,#0x1f
0dcefa  calls 0x0a31a0
0dcefe  mov r8,r4
0dcf00  cmp r8,0xe17e
0dcf04  jmpr cc_NC,0x0dcf0a
0dcf06  mov 0xe17e,r8
0dcf0a  LAB_0dcf0a: mov r8,0xe17e
0dcf0e  mov 0xe17c,r8
0dcf12  calls 0x0d4712
0dcf16  calls 0x0c46e8
0dcf1a  calls 0x0c493a
0dcf1e  calls 0x0c4cc8
0dcf22  calls 0x0c4cf2
0dcf26  calls 0x0c59fc
0dcf2a  calls 0x0c5c16
0dcf2e  calls 0x0cab8a
0dcf32  calls 0x0c6a56
0dcf36  calls 0x0aff14
0dcf3a  calls 0x0b2272
0dcf3e  calls 0x0ad4ba
0dcf42  calls 0x0ad678
0dcf46  calls 0x0b8812
0dcf4a  calls 0x0a8c00
0dcf4e  calls 0x0ce612
0dcf52  calls 0x0af112
0dcf56  calls 0x0db846
0dcf5a  calls 0x0b5ea0
0dcf5e  calls 0x0cbf22
0dcf62  jnb 0xfd76.0x0,0x0dcf6e
0dcf66  calls 0x0a9af2
0dcf6a  calls 0x0b5574
0dcf6e  LAB_0dcf6e: calls 0x0da6be
0dcf72  calls 0x0c0a00
0dcf76  calls 0x0bfcda
0dcf7a  calls 0x0be90a
0dcf7e  calls 0x0da688
0dcf82  calls 0x0da696
0dcf86  calls 0x0cf840
0dcf8a  calls 0x0aacc2
0dcf8e  movbz r12,0x30a
0dcf92  mov r13,#0x3
0dcf94  calls 0x0a4e94
0dcf98  movb 0xcbd3,RL4
0dcf9c  mov r8,#0x3
0dcf9e  mov 0xf674,r8
0dcfa2  calls 0x0d4e32
0dcfa6  calls 0x0d97a8
0dcfaa  calls 0x0af50c
0dcfae  bset 0xfdc6.0x3
0dcfb0  mov r8,[r0+]
0dcfb2  rets
*/
