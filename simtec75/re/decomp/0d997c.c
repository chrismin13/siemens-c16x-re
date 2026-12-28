// eng_state_machine @ 0d997c  (2222 bytes)

/* state 0xCC01 / FDBE.0-5; F614 loaded only at entry to overrun (0d9f00) and zeroed on exit to
   idle/part load; FD6A.8 (both TPS failed, FDA4.12 && FDA4.13) blocks leaving current state and
   forces limp FC rpm 78; crank->run arms F632/F630 and sets FDC4.13/.0/.12; full transition table
   in note 32 s.5 */

void eng_state_machine(void)

{
  undefined1 uVar1;
  ushort uVar2;
  short sVar3;
  undefined2 uVar4;
  
  if (v_trans_mode == '\x01') {
    v_idle_ovr_hyst = c_idle_ovr_hyst_easy;
  }
  else if (v_trans_mode == '\x02') {
    v_idle_ovr_hyst = c_idle_ovr_hyst_auto;
  }
  else {
    v_idle_ovr_hyst = c_idle_ovr_hyst_man;
  }
  if ((v_tps_start_flags & 0x100) == 0) {
    if ((v_ac_flags & 1) == 0) {
      v_fc_exit_rpm32 = v_fc_exit_rpm32_noac;
    }
    else {
      v_fc_exit_rpm32 = v_fc_exit_rpm32_ac;
    }
    if (((((DAT_00fd76 & 0x400) == 0) || ((v_eng_flags & 0x20) == 0)) || ((v_eng_fc_flags & 8) == 0)
        ) || (v_eng_fc_flags = v_eng_fc_flags & 0xfffb, v_trans_mode != '\x01')) {
      v_eng_fc_flags = v_eng_fc_flags & 0xfffb;
    }
    else {
      v_fc_exit_rpm32 = lib_sub_sat_u8(v_fc_exit_rpm32,c_fc_exit_easy_sub);
      if ((((short)(char)(v_rpm_grad ^ v_rpm_grad_prev) & 0x80U) != 0) &&
         ((char)v_rpm_grad_prev < (char)v_rpm_grad)) {
        v_eng_fc_flags = v_eng_fc_flags | 4;
      }
    }
  }
  else {
    v_fc_exit_rpm32 = c_fc_rpm32_limp;
  }
  cru_fuelcut_gate();
  if ((v_rpm32 < c_fc_fastfall_rpm32) && ((char)v_rpm_grad < c_fc_fastfall_grad)) {
    v_eng_flags2 = v_eng_flags2 | 8;
  }
  else {
    v_eng_flags2 = v_eng_flags2 & 0xfff7;
  }
  v_eng_flags3 = v_eng_flags3 & 0xf7ff;
  if (((((v_start_gear_flags & 0x80) == 0) && ((v_cru_flags2 & 0x1000) != 0)) &&
      ((v_drv_misc_flags & 0x800) != 0)) &&
     ((((DAT_00fda0 & 8) == 0 && (c_fc_bypass_min_speed < v_vehicle_speed)) &&
      (uVar2 = lib_map1d_u16_x16(0xa81e,v_rpm), uVar2 < v_air_charge_f)))) {
    v_eng_flags3 = v_eng_flags3 | 0x800;
  }
  if ((((v_eng_flags & 0x10) == 0) && ((v_eng_flags & 0x20) == 0)) ||
     (((v_drv_flags & 0x2000) != 0 || (c_disengaged_fc_off != '\0')))) {
    v_eng_flags3 = v_eng_flags3 & 0x7fff;
  }
  else {
    v_eng_flags3 = v_eng_flags3 | 0x8000;
  }
  if ((v_eng_flags & 8) == 0) {
    if ((v_eng_flags & 0x10) != 0) {
      if (((((v_cru_flags2 & 0x1000) == 0) || ((v_cru_flags2 & 2) == 0)) ||
          ((v_cru_flags2 & 4) != 0)) ||
         ((((v_tps_start_flags & 0x100) != 0 ||
           (((DAT_00fd74 & 1) != 0 && ((v_can_flags & 0x100) == 0)))) ||
          (((v_tq_interv_flags & 0x200) != 0 && ((v_can_flags & 0x200) == 0)))))) {
        __atomic(1);
        uVar2 = v_eng_flags & 0xfff7;
        v_eng_state = 3;
        v_eng_trans_pulse = v_eng_trans_pulse | 0x800;
        v_eng_flags2 = v_eng_flags2 & 0xf7ff;
        v_eng_fc_flags = v_eng_fc_flags | 8;
      }
      else {
        v_eng_flags2 = v_eng_flags2 & 0xf7ff | ((v_eng_flags2 & 8) >> 3) << 0xb;
        if (v_fuelcut_rpm <= v_rpm) {
          if (v_fc_cold_hold == 0) {
            if ((DAT_00fd76 & 0x400) == 0) {
LAB_0d9b76:
              v_fc_entry_ofs32 = lib_step1d_u8_x8(0xa7d2,v_rpm_per_speed_hi);
            }
            else if (v_trans_mode == '\x01') {
              v_fc_entry_ofs32 = lib_step1d_u8_x8(0xa7da,v_tcu_382_b3);
            }
            else {
              if (v_trans_mode != '\x02') goto LAB_0d9b76;
              v_fc_entry_ofs32 = lib_step1d_u8_x8(0xa7e2,v_tcu_382_b3);
            }
          }
          if (((v_eng_fc_flags & 1) == 0) &&
             ((((((v_tq_flags2 & 0x2000) == 0 && ((v_eng_flags3 & 0x8000) == 0)) &&
                ((v_drv_flags & 0x8000) == 0)) ||
               ((((v_eng_fc_flags & 2) == 0 && ((v_eng_flags3 & 0x800) == 0)) &&
                ((v_trans_mode != '\0' ||
                 (((c_flare_detect_en != '\x01' || ((v_drv_flags & 0x8000) == 0)) &&
                  ((c_flare_detect_en != '\x02' || ((v_drv_flags & 0x4000) == 0)))))))))) ||
              ((((v_cru_flags2 & 8) != 0 ||
                ((((((DAT_00fd7a & 0x400) != 0 && ((v_drv_flags & 0x8000) == 0)) &&
                   ((v_drv_flags & 0x4000) == 0)) || (v_fc_reinhibit_cnt != '\0')) ||
                 ((v_rpm32 < c_fc_fastfall_rpm32 &&
                  ((c_fc_fastfall_rpm32 <= v_rpm32 || ((char)v_rpm_grad < c_fc_fastfall_grad))))))))
               || (((ushort)v_rpm32 < (ushort)v_fc_entry_ofs32 + (ushort)v_fc_exit_rpm32 &&
                   (((v_mon_faults_c & 0x40) == 0 ||
                    ((ushort)v_rpm32 < (ushort)c_fc_rpm32_limp + (ushort)v_fc_entry_ofs32))))))))))
          goto LAB_0da224;
          __atomic(1);
          v_eng_flags = v_eng_flags & 0xffdf | 0x3f;
          v_eng_state = 5;
          v_eng_trans_pulse = v_eng_trans_pulse | 0x100;
          if ((c_flare_detect_en == '\x01') &&
             ((c_flare_fc_latch_en == '\x01' && ((v_drv_flags & 0x8000) != 0)))) {
            v_eng_fc_flags = v_eng_fc_flags | 0x20;
          }
          if ((c_cut_ramp_max_rpm32 <= v_rpm32) ||
             ((v_vehicle_speed < c_cut_ramp_min_speed && (v_gear == '\0')))) goto LAB_0d9d48;
          if (v_cut_ramp_mode == '\0') {
            v_cut_ramp_mode = '\x01';
            goto LAB_0d9d3c;
          }
          v_cut_ramp_mode = '\x01';
          v_cut_ramp_steps = '\x04' - v_cut_ramp_steps;
          goto LAB_0d9d54;
        }
        __atomic(1);
        uVar2 = v_eng_flags & 0xfffb;
        v_eng_state = 2;
        v_eng_trans_pulse = v_eng_trans_pulse | 0x80;
      }
      v_eng_flags = uVar2 | 0x3f;
      v_swtmr_fc_delay = 0;
      v_fc_reinhibit_cnt = '\0';
      goto LAB_0da224;
    }
    if ((v_eng_flags & 0x20) != 0) {
      if ((((((v_cru_flags2 & 0x1000) != 0) && ((v_cru_flags2 & 2) != 0)) &&
           ((v_cru_flags2 & 4) == 0)) &&
          (((v_tps_start_flags & 0x100) == 0 &&
           (((DAT_00fd74 & 1) == 0 || ((v_can_flags & 0x100) != 0)))))) &&
         (((v_tq_interv_flags & 0x200) == 0 || ((v_can_flags & 0x200) != 0)))) {
        uVar2 = (v_eng_flags2 & 8) >> 3;
        v_eng_flags2 = v_eng_flags2 & 0xf7ff | uVar2 << 0xb;
        if (v_rpm < v_fuelcut_rpm) {
          if ((((uVar2 != 0) || (v_rpm32 < v_fc_exit_rpm32)) ||
              (((v_mon_faults_c & 0x40) != 0 && (v_rpm32 < c_fc_rpm32_limp)))) ||
             ((DAT_00fd7a & 0x400) != 0)) {
            __atomic(1);
            v_eng_flags = v_eng_flags & 0xfffb | 0x3f;
            v_eng_state = 2;
            v_eng_trans_pulse = v_eng_trans_pulse | 0x1000;
          }
        }
        else if ((((uVar2 != 0) || (v_rpm32 < v_fc_exit_rpm32)) ||
                 ((((v_mon_faults_c & 0x40) != 0 && (v_rpm32 < c_fc_rpm32_limp)) ||
                  ((((((DAT_00fd7a & 0x400) != 0 && ((v_drv_flags & 0x8000) == 0)) &&
                     ((v_drv_flags & 0x4000) == 0)) ||
                    (((v_eng_fc_flags & 0x10) != 0 && ((v_drv_flags & 0x8000) == 0)))) ||
                   ((v_cru_flags2 & 8) != 0)))))) && ((v_eng_fc_flags & 1) == 0)) {
          __atomic(1);
          v_eng_flags = v_eng_flags & 0xffef | 0x3f;
          v_eng_state = 4;
          v_eng_trans_pulse = v_eng_trans_pulse | 0x200;
          if (((v_eng_fc_flags & 0x10) != 0) && ((v_drv_flags & 0x8000) == 0)) {
            v_fc_reinhibit_cnt = c_fc_reinhibit;
          }
        }
        if ((v_eng_flags & 0x20) == 0) {
          v_eng_flags2 = v_eng_flags2 | 0x1000;
          if ((((((v_rpm32 < c_cut_ramp_max_rpm32) && (c_cut_ramp_enable == -0x56)) && (uVar2 == 0))
               && ((v_eng_fc_flags & 0x20) == 0)) &&
              ((((v_eng_trans_pulse & 0x1000) == 0 || (c_reentry_noramp_rpm32 <= v_rpm32)) ||
               (((v_drv_flags & 0x2000) != 0 || (c_reentry_noramp_en != '\x01')))))) &&
             (((c_cut_ramp_min_speed <= v_vehicle_speed || (v_gear != '\0')) &&
              (v_cut_ramp_mode != '\x01')))) {
            v_cut_ramp_mode = '\x02';
            v_cut_ramp_steps = '\x04';
          }
          else {
            v_cut_ramp_mode = '\0';
            v_cut_ramp_steps = '\0';
          }
          v_cut_ramp_hold = 0;
          fuel_cut_pattern();
          v_eng_fc_flags = v_eng_fc_flags & 0xffd7;
        }
        goto LAB_0da224;
      }
      __atomic(1);
      v_eng_flags = v_eng_flags & 0xfff7 | 0x3f;
      v_eng_state = 3;
      v_eng_trans_pulse = v_eng_trans_pulse | 0x2000;
      v_eng_fc_flags = v_eng_fc_flags & 0xffdf;
      v_eng_flags2 = v_eng_flags2 & 0xf7ff | 0x1000;
      if (((v_rpm32 < c_cut_ramp_max_rpm32) && (c_cut_ramp_enable == -0x56)) &&
         (((c_cut_ramp_min_speed <= v_vehicle_speed || (v_gear != '\0')) &&
          (v_cut_ramp_mode != '\x01')))) {
        v_cut_ramp_mode = '\x03';
LAB_0d9d3c:
        v_cut_ramp_steps = '\x04';
      }
      else {
LAB_0d9d48:
        v_cut_ramp_mode = '\0';
        v_cut_ramp_steps = '\0';
      }
LAB_0d9d54:
      v_cut_ramp_hold = 0;
      fuel_cut_pattern();
      goto LAB_0da224;
    }
    if ((v_eng_flags & 4) == 0) {
      if ((v_eng_flags & 2) == 0) {
        if ((v_eng_flags & 1) == 0) {
          if ((v_eng_flags2 & 0x400) != 0) {
            v_eng_state = 6;
          }
        }
        else {
          v_eng_state = 0;
        }
      }
      else if (v_runup_rpm32 <= v_rpm32) {
        if ((((((v_cru_flags2 & 0x1000) == 0) || ((v_cru_flags2 & 2) == 0)) ||
             ((v_cru_flags2 & 4) != 0)) ||
            (((v_tps_start_flags & 0x100) != 0 ||
             (((DAT_00fd74 & 1) != 0 && ((v_can_flags & 0x100) == 0)))))) ||
           (((v_tq_interv_flags & 0x200) != 0 && ((v_can_flags & 0x200) == 0)))) {
          __atomic(1);
          uVar2 = v_eng_flags & 0xfff7;
          v_eng_state = 3;
          v_eng_trans_pulse = v_eng_trans_pulse | 1;
        }
        else {
          __atomic(1);
          uVar2 = v_eng_flags & 0xfffb;
          v_eng_state = 2;
          v_eng_trans_pulse = v_eng_trans_pulse | 4;
        }
        v_eng_flags = uVar2 | 0x3f;
        v_eng_flags2 = v_eng_flags2 | 0x2100;
        v_start_coolant_ase = v_ect;
        v_segs_since_start = 0;
        ac_restart_delay();
        if ((v_start_gear_flags & 2) == 0) {
          v_after_start_enrich0 = lib_map2d_u8_x8y8(0xa7f6,v_iat,v_ect);
          v_eng_flags3 = v_eng_flags3 & 0xbfff;
        }
        else {
          v_after_start_enrich0 = lib_map2d_u8_x8y8(0xa7ea,v_iat,v_ect);
          v_eng_flags3 = v_eng_flags3 | 0x4000;
        }
        v_eng_flags2 = v_eng_flags2 | 2;
        v_swtmr_crank_runup = c_temp_sens_open_dly;
        cat_coldstart_cnt_inc();
        lam_o2h_front_start();
        lam_o2h_rear_start();
        lam_heater_delay_start();
        lam_fc_clear_flag();
        lam_trim_inhibit_inc();
        lam_mon_reset();
        eng_start_hook_empty();
        v_pwr_flags = v_pwr_flags & 0xfdff;
        if ((((v_drv_flags2 & 0x800) == 0) && ((DAT_00fd2a & 0x80) == 0)) &&
           (((v_flt_present_bits & 0x10) == 0 && ((v_flt_present_bits & 0x20) == 0)))) {
          lib_axis_idx_a_u8(0xd40,0x1c,v_ect_start);
          if ((v_start_gear_flags & 0x80) == 0) {
            uVar4 = lib_u32_to_u16_sat(v_odometer_lo >> 8 | v_odometer_hi << 8,v_odometer_hi >> 8);
            uVar1 = lib_map1d_u8_x16(0xa80e,uVar4);
            uVar4 = lib_split1d_step_u16(0x356,0x1e);
            v_tmr_catstart_window = lib_mul_u16_u8_shr8(uVar4,uVar1);
          }
          else {
            uVar4 = lib_u32_to_u16_sat(v_odometer_lo >> 8 | v_odometer_hi << 8,v_odometer_hi >> 8);
            uVar1 = lib_map1d_u8_x16(0xa816,uVar4);
            uVar4 = lib_split1d_step_u16(0x356,0x1e);
            v_tmr_catstart_window = lib_mul_u16_u8_shr8(uVar4,uVar1);
          }
          if (v_tmr_catstart_window != 0) {
            v_start_gear_flags = v_start_gear_flags | 0x2001;
            lib_axis_idx_a_u8(0xd27,0x1c,v_ect_start);
            if ((v_start_gear_flags & 0x80) == 0) {
              uVar4 = lib_u32_to_u16_sat(v_odometer_lo >> 8 | v_odometer_hi << 8,v_odometer_hi >> 8)
              ;
              uVar1 = lib_map1d_u8_x16(0xa80e,uVar4);
              uVar4 = lib_split1d_step_u16(0x40e,0x1e);
              v_tmr_catstart_lean = lib_mul_u16_u8_shr8(uVar4,uVar1);
            }
            else {
              uVar4 = lib_u32_to_u16_sat(v_odometer_lo >> 8 | v_odometer_hi << 8,v_odometer_hi >> 8)
              ;
              uVar1 = lib_map1d_u8_x16(0xa816,uVar4);
              uVar4 = lib_split1d_step_u16(0x40e,0x1e);
              v_tmr_catstart_lean = lib_mul_u16_u8_shr8(uVar4,uVar1);
            }
            if (v_tmr_catstart_lean != 0) {
              v_start_gear_flags = v_start_gear_flags | 0x1000;
            }
          }
        }
        v_crank_inj_cnt = 0;
        v_stop_time_s = 0;
        v_eng_flags2 = v_eng_flags2 | 0x240;
        evap_start_delay_calc();
        fuel_tc_afterstart_gain_init();
        v_eng_fc_flags = v_eng_fc_flags | 0x2000;
        obd_drivecycle_start();
        cool_temp_rat_start();
        cam_sys_start();
        ign_start_ramp_init();
        fuel_start_adapt_arm();
      }
      goto LAB_0da224;
    }
    if ((v_rpm32 < c_stall_rpm32) && ((v_eng_flags & 0x40) == 0)) {
      __atomic(1);
      v_eng_flags = v_eng_flags & 0xfffd | 0x3f;
      v_eng_state = 1;
      v_eng_trans_pulse = v_eng_trans_pulse | 8;
      v_eng_flags2 = v_eng_flags2 & 0xd7fd;
      v_ase_enrich = 0;
      goto LAB_0da224;
    }
    if ((((((v_cru_flags2 & 0x1000) == 0) || ((v_cru_flags2 & 2) == 0)) || ((v_cru_flags2 & 4) != 0)
         ) || ((v_tps_start_flags & 0x100) != 0)) ||
       ((((DAT_00fd74 & 1) != 0 && ((v_can_flags & 0x100) == 0)) ||
        (((v_tq_interv_flags & 0x200) != 0 && ((v_can_flags & 0x200) == 0)))))) {
      __atomic(1);
      v_eng_flags = v_eng_flags & 0xfff7 | 0x3f;
      v_eng_state = 3;
      v_eng_trans_pulse = v_eng_trans_pulse | 0x10;
      if (v_cut_ramp_mode == '\x02') {
        v_cut_ramp_mode = '\x03';
        v_cut_ramp_hold = 0;
        fuel_cut_pattern();
      }
      v_eng_fc_flags = v_eng_fc_flags | 8;
      goto LAB_0da224;
    }
    if (v_idle_ovr_hyst + v_fuelcut_rpm <= v_rpm) {
      __atomic(1);
      v_eng_trans_pulse = v_eng_trans_pulse | 0x40;
      goto LAB_0d9f00;
    }
    if ((v_eng_flags2 & 0x1000) != 0) {
      v_eng_flags2 = v_eng_flags2 & 0xf7ff | ((v_eng_flags2 & 8) >> 3) << 0xb;
      goto LAB_0da224;
    }
  }
  else {
    if (c_stall_rpm32 <= v_rpm32) {
      if ((((((v_cru_flags2 & 0x1000) == 0) || ((v_cru_flags2 & 2) == 0)) ||
           ((v_cru_flags2 & 4) != 0)) ||
          (((v_tps_start_flags & 0x100) != 0 ||
           (((DAT_00fd74 & 1) != 0 && ((v_can_flags & 0x100) == 0)))))) ||
         (((v_tq_interv_flags & 0x200) != 0 && ((v_can_flags & 0x200) == 0)))) goto LAB_0da224;
      if (v_rpm < v_fuelcut_rpm) {
        __atomic(1);
        v_eng_flags = v_eng_flags & 0xfffb | 0x3f;
        v_eng_state = 2;
        v_eng_trans_pulse = v_eng_trans_pulse | 0x20;
        goto LAB_0da224;
      }
      __atomic(1);
      v_eng_trans_pulse = v_eng_trans_pulse | 0x400;
LAB_0d9f00:
      v_eng_flags = v_eng_flags & 0xffef | 0x3f;
      v_eng_state = 4;
      v_eng_fc_flags = v_eng_fc_flags & 0xfffd;
      if ((v_trans_mode != '\x03') || ((DAT_00fd76 & 0x400) == 0)) {
        if ((v_trans_mode == '\x01') && ((DAT_00fd76 & 0x400) != 0)) {
          if (c_fc_delay_easy != 0) {
            v_swtmr_fc_delay = c_fc_delay_easy;
            goto LAB_0da224;
          }
        }
        else {
          lib_axis_set_a_u8(0xd37,0x1c,v_rpm32);
          lib_axis_set_b_u8(0xd49,0x1c,v_gear);
          if ((v_trans_mode == '\x02') && ((DAT_00fd76 & 0x400) != 0)) {
            sVar3 = lib_split2d_u16(0x1670,0x1f);
            if (sVar3 != 0) {
              v_swtmr_fc_delay = lib_split2d_u16(0x1670,0x1f);
              goto LAB_0da224;
            }
          }
          else {
            sVar3 = lib_split2d_u16(0x1600,0x1f);
            if (sVar3 != 0) {
              v_swtmr_fc_delay = lib_split2d_u16(0x1600,0x1f);
              goto LAB_0da224;
            }
          }
        }
        v_eng_fc_flags = v_eng_fc_flags | 2;
      }
      goto LAB_0da224;
    }
    __atomic(1);
    v_eng_flags = v_eng_flags & 0xfffd | 0x3f;
    v_eng_state = 1;
    v_eng_trans_pulse = v_eng_trans_pulse | 2;
    v_eng_flags2 = v_eng_flags2 & 0xdffd;
    v_ase_enrich = 0;
  }
  v_eng_flags2 = v_eng_flags2 & 0xf7ff;
LAB_0da224:
  v_eng_fc_flags = v_eng_fc_flags & 0xffef | (v_drv_flags >> 0xf) << 4;
  return;
}


/* ---- disassembly ----
0d997c  movb RL1,0xcbba
0d9980  cmpb RL1,#0x1
0d9982  jmpr cc_EQ,0x0d998a
0d9984  cmpb RL1,#0x2
0d9986  jmpr cc_EQ,0x0d9994
0d9988  jmpr cc_UC,0x0d999e
0d998a  LAB_0d998a: movb RL1,0x262
0d998e  movb 0xcc09,RL1
0d9992  jmpr cc_UC,0x0d99a6
0d9994  LAB_0d9994: movb RL1,0x263
0d9998  movb 0xcc09,RL1
0d999c  jmpr cc_UC,0x0d99a6
0d999e  LAB_0d999e: movb RL1,0x261
0d99a2  movb 0xcc09,RL1
0d99a6  LAB_0d99a6: jb 0xfd6a.0x8,0x0d9a06
0d99aa  jnb 0xfd9a.0x0,0x0d99b8
0d99ae  movb RL1,0xcc05
0d99b2  movb 0xcc08,RL1
0d99b6  jmpr cc_UC,0x0d99c0
0d99b8  LAB_0d99b8: movb RL1,0xcc06
0d99bc  movb 0xcc08,RL1
0d99c0  LAB_0d99c0: jnb 0xfd76.0xa,0x0d9a02
0d99c4  jnb 0xfdbe.0x5,0x0d9a02
0d99c8  jnb 0xfd80.0x3,0x0d9a02
0d99cc  bclr 0xfd80.0x2
0d99ce  movb RL1,0xcbba
0d99d2  cmpb RL1,#0x1
0d99d4  jmpr cc_NE,0x0d9a02
0d99d6  movbz r12,0xcc08
0d99da  movbz r13,0x25c
0d99de  calls 0x0a4e94
0d99e2  movb 0xcc08,RL4
0d99e6  movbs r12,0xcadb
0d99ea  movbs r13,0xcadc
0d99ee  xor r12,r13
0d99f0  jnb r12.0x7,0x0d9a0e
0d99f4  movb RL1,0xcadb
0d99f8  cmpb RL1,0xcadc
0d99fc  jmpr cc_SLE,0x0d9a0e
0d99fe  bset 0xfd80.0x2
0d9a00  jmpr cc_UC,0x0d9a0e
0d9a02  LAB_0d9a02: bclr 0xfd80.0x2
0d9a04  jmpr cc_UC,0x0d9a0e
0d9a06  LAB_0d9a06: movb RL1,0x28f
0d9a0a  movb 0xcc08,RL1
0d9a0e  LAB_0d9a0e: calls 0x0b3e40
0d9a12  movb RL1,0xcada
0d9a16  cmpb RL1,0x275
0d9a1a  jmpr cc_NC,0x0d9a2a
0d9a1c  movb RL2,0xcadb
0d9a20  cmpb RL2,0x9ed
0d9a24  jmpr cc_SGE,0x0d9a2a
0d9a26  bset 0xfdc2.0x3
0d9a28  jmpr cc_UC,0x0d9a2c
0d9a2a  LAB_0d9a2a: bclr 0xfdc2.0x3
0d9a2c  LAB_0d9a2c: bclr 0xfd7e.0xb
0d9a2e  jb 0xfdc4.0x7,0x0d9a5c
0d9a32  jnb 0xfd3e.0xc,0x0d9a5c
0d9a36  jnb 0xfd3a.0xb,0x0d9a5c
0d9a3a  jb 0xfda0.0x3,0x0d9a5c
0d9a3e  movb RL1,0xcbc6
0d9a42  cmpb RL1,0x44d
0d9a46  jmpr cc_ULE,0x0d9a5c
0d9a48  mov r12,#0xa81e
0d9a4c  mov r13,0xe15a
0d9a50  calls 0x0a363a
0d9a54  cmp r4,0xd6ec
0d9a58  jmpr cc_NC,0x0d9a5c
0d9a5a  bset 0xfd7e.0xb
0d9a5c  LAB_0d9a5c: jb 0xfdbe.0x4,0x0d9a64
0d9a60  jnb 0xfdbe.0x5,0x0d9a72
0d9a64  LAB_0d9a64: jb 0xfd40.0xd,0x0d9a72
0d9a68  movb RL1,0x495
0d9a6c  jmpr cc_NE,0x0d9a72
0d9a6e  bset 0xfd7e.0xf
0d9a70  jmpr cc_UC,0x0d9a74
0d9a72  LAB_0d9a72: bclr 0xfd7e.0xf
0d9a74  LAB_0d9a74: jnb 0xfdbe.0x3,0x0d9aea
0d9a78  movb RL1,0xcada
0d9a7c  cmpb RL1,0x255
0d9a80  jmpa cc_C,0x0d9fb4
0d9a84  jb 0xfd3e.0xc,0x0d9a8c
0d9a88  jmpa cc_UC,0x0da224
0d9a8c  LAB_0d9a8c: jb 0xfd3e.0x1,0x0d9a94
0d9a90  jmpa cc_UC,0x0da224
0d9a94  LAB_0d9a94: jnb 0xfd3e.0x2,0x0d9a9c
0d9a98  jmpa cc_UC,0x0da224
0d9a9c  LAB_0d9a9c: jnb 0xfd6a.0x8,0x0d9aa4
0d9aa0  jmpa cc_UC,0x0da224
0d9aa4  LAB_0d9aa4: jnb 0xfd74.0x0,0x0d9ab0
0d9aa8  jb 0xfd36.0x8,0x0d9ab0
0d9aac  jmpa cc_UC,0x0da224
0d9ab0  LAB_0d9ab0: jnb 0xfd72.0x9,0x0d9abc
0d9ab4  jb 0xfd36.0x9,0x0d9abc
0d9ab8  jmpa cc_UC,0x0da224
0d9abc  LAB_0d9abc: mov r12,0xe15a
0d9ac0  cmp r12,0xe740
0d9ac4  jmpr cc_NC,0x0d9ad8
0d9ac6  atomic #0x1
0d9ac8  bfldl 0xfdbe,#0x4,#0x3f
0d9acc  movb RL1,#0x2
0d9ace  movb 0xcc01,RL1
0d9ad2  bset 0xfdc0.0x5
0d9ad4  jmpa cc_UC,0x0da224
0d9ad8  LAB_0d9ad8: atomic #0x1
0d9ada  bfldl 0xfdbe,#0x10,#0x3f
0d9ade  movb RL1,#0x4
0d9ae0  movb 0xcc01,RL1
0d9ae4  bset 0xfdc0.0xa
0d9ae6  jmpa cc_UC,0x0d9f00
0d9aea  LAB_0d9aea: jb 0xfdbe.0x4,0x0d9af2
0d9aee  jmpa cc_UC,0x0d9cce
0d9af2  LAB_0d9af2: jb 0xfd3e.0xc,0x0d9afa
0d9af6  jmpa cc_UC,0x0d9cb0
0d9afa  LAB_0d9afa: jb 0xfd3e.0x1,0x0d9b02
0d9afe  jmpa cc_UC,0x0d9cb0
0d9b02  LAB_0d9b02: jnb 0xfd3e.0x2,0x0d9b0a
0d9b06  jmpa cc_UC,0x0d9cb0
0d9b0a  LAB_0d9b0a: jnb 0xfd6a.0x8,0x0d9b12
0d9b0e  jmpa cc_UC,0x0d9cb0
0d9b12  LAB_0d9b12: jnb 0xfd74.0x0,0x0d9b1e
0d9b16  jb 0xfd36.0x8,0x0d9b1e
0d9b1a  jmpa cc_UC,0x0d9cb0
0d9b1e  LAB_0d9b1e: jnb 0xfd72.0x9,0x0d9b2a
0d9b22  jb 0xfd36.0x9,0x0d9b2a
0d9b26  jmpa cc_UC,0x0d9cb0
0d9b2a  LAB_0d9b2a: bmov 0xfdc2.0xb,0xfdc2.0x3
0d9b2e  mov r12,0xe15a
0d9b32  cmp r12,0xe740
0d9b36  jmpa cc_C,0x0d9c9c
0d9b3a  mov r13,0xe73e
0d9b3e  jmpr cc_NE,0x0d9b86
0d9b40  jnb 0xfd76.0xa,0x0d9b76
0d9b44  movb RL1,0xcbba
0d9b48  cmpb RL1,#0x1
0d9b4a  jmpr cc_EQ,0x0d9b52
0d9b4c  cmpb RL1,#0x2
0d9b4e  jmpr cc_EQ,0x0d9b64
0d9b50  jmpr cc_UC,0x0d9b76
0d9b52  LAB_0d9b52: mov r12,#0xa7da
0d9b56  movbz r13,0xc781
0d9b5a  calls 0x0a3fdc
0d9b5e  movb 0xcc07,RL4
0d9b62  jmpr cc_UC,0x0d9b86
0d9b64  LAB_0d9b64: mov r12,#0xa7e2
0d9b68  movbz r13,0xc781
0d9b6c  calls 0x0a3fdc
0d9b70  movb 0xcc07,RL4
0d9b74  jmpr cc_UC,0x0d9b86
0d9b76  LAB_0d9b76: mov r12,#0xa7d2
0d9b7a  movbz r13,0xcbc4
0d9b7e  calls 0x0a3fdc
0d9b82  movb 0xcc07,RL4
0d9b86  LAB_0d9b86: jb 0xfd80.0x0,0x0d9c32
0d9b8a  jb 0xfd6e.0xd,0x0d9b9a
0d9b8e  jb 0xfd7e.0xf,0x0d9b9a
0d9b92  jb 0xfd40.0xf,0x0d9b9a
0d9b96  jmpa cc_UC,0x0da224
0d9b9a  LAB_0d9b9a: jb 0xfd80.0x1,0x0d9bc8
0d9b9e  jb 0xfd7e.0xb,0x0d9bc8
0d9ba2  movb RL1,0xcbba
0d9ba6  jmpa cc_NE,0x0da224
0d9baa  movb RL2,0x3e2
0d9bae  cmpb RL2,#0x1
0d9bb0  jmpr cc_NE,0x0d9bb6
0d9bb2  jb 0xfd40.0xf,0x0d9bc8
0d9bb6  LAB_0d9bb6: movb RL1,0x3e2
0d9bba  cmpb RL1,#0x2
0d9bbc  jmpa cc_NE,0x0da224
0d9bc0  jb 0xfd40.0xe,0x0d9bc8
0d9bc4  jmpa cc_UC,0x0da224
0d9bc8  LAB_0d9bc8: jnb 0xfd3e.0x3,0x0d9bd0
0d9bcc  jmpa cc_UC,0x0da224
0d9bd0  LAB_0d9bd0: jnb 0xfd7a.0xa,0x0d9be0
0d9bd4  jb 0xfd40.0xf,0x0d9be0
0d9bd8  jb 0xfd40.0xe,0x0d9be0
0d9bdc  jmpa cc_UC,0x0da224
0d9be0  LAB_0d9be0: movb RL1,0xcc0a
0d9be4  jmpa cc_NE,0x0da224
0d9be8  movb RL2,0xcada
0d9bec  cmpb RL2,0x275
0d9bf0  jmpr cc_NC,0x0d9c06
0d9bf2  cmpb RL2,0x275
0d9bf6  jmpa cc_NC,0x0da224
0d9bfa  movb RL3,0xcadb
0d9bfe  cmpb RL3,0x9ed
0d9c02  jmpa cc_SLT,0x0da224
0d9c06  LAB_0d9c06: movbz r12,0xcc07
0d9c0a  movbz r13,0xcc08
0d9c0e  add r12,r13
0d9c10  mov r13,r12
0d9c12  movbz r12,0xcada
0d9c16  cmp r13,r12
0d9c18  jmpr cc_ULE,0x0d9c32
0d9c1a  jb 0xfd28.0x6,0x0d9c22
0d9c1e  jmpa cc_UC,0x0da224
0d9c22  LAB_0d9c22: movbz r13,0x28f
0d9c26  movbz r14,0xcc07
0d9c2a  add r13,r14
0d9c2c  cmp r13,r12
0d9c2e  jmpa cc_UGT,0x0da224
0d9c32  LAB_0d9c32: atomic #0x1
0d9c34  bfldl 0xfdbe,#0x20,#0x3f
0d9c38  movb RL1,#0x5
0d9c3a  movb 0xcc01,RL1
0d9c3e  bset 0xfdc0.0x8
0d9c40  movb RL2,0x3e2
0d9c44  cmpb RL2,#0x1
0d9c46  jmpr cc_NE,0x0d9c56
0d9c48  movb RL3,0x4b7
0d9c4c  cmpb RL3,#0x1
0d9c4e  jmpr cc_NE,0x0d9c56
0d9c50  jnb 0xfd40.0xf,0x0d9c56
0d9c54  bset 0xfd80.0x5
0d9c56  LAB_0d9c56: movb RL1,0xcada
0d9c5a  cmpb RL1,0x280
0d9c5e  jmpa cc_NC,0x0d9d48
0d9c62  movb RL2,0xcbc6
0d9c66  cmpb RL2,0x453
0d9c6a  jmpr cc_NC,0x0d9c74
0d9c6c  movb RL3,0xcbc5
0d9c70  jmpa cc_EQ,0x0d9d48
0d9c74  LAB_0d9c74: movb RL1,0xcc02
0d9c78  jmpr cc_NE,0x0d9c84
0d9c7a  movb RL2,#0x1
0d9c7c  movb 0xcc02,RL2
0d9c80  jmpa cc_UC,0x0d9d3c
0d9c84  LAB_0d9c84: movb RL1,#0x1
0d9c86  movb 0xcc02,RL1
0d9c8a  movb 0xcc04,0xff1c
0d9c8e  movb RL2,#0x4
0d9c90  subb RL2,0xcc03
0d9c94  movb 0xcc03,RL2
0d9c98  jmpa cc_UC,0x0d9d54
0d9c9c  LAB_0d9c9c: atomic #0x1
0d9c9e  bfldl 0xfdbe,#0x4,#0x3f
0d9ca2  movb RL1,#0x2
0d9ca4  movb 0xcc01,RL1
0d9ca8  bset 0xfdc0.0x7
0d9caa  mov 0xf614,0xff1c
0d9cae  jmpr cc_UC,0x0d9cc6
0d9cb0  LAB_0d9cb0: atomic #0x1
0d9cb2  bfldl 0xfdbe,#0x8,#0x3f
0d9cb6  movb RL1,#0x3
0d9cb8  movb 0xcc01,RL1
0d9cbc  bset 0xfdc0.0xb
0d9cbe  bclr 0xfdc2.0xb
0d9cc0  mov 0xf614,0xff1c
0d9cc4  bset 0xfd80.0x3
0d9cc6  LAB_0d9cc6: movb 0xcc0a,0xff1c
0d9cca  jmpa cc_UC,0x0da224
0d9cce  LAB_0d9cce: jb 0xfdbe.0x5,0x0d9cd6
0d9cd2  jmpa cc_UC,0x0d9e68
0d9cd6  LAB_0d9cd6: jnb 0xfd3e.0xc,0x0d9cf6
0d9cda  jnb 0xfd3e.0x1,0x0d9cf6
0d9cde  jb 0xfd3e.0x2,0x0d9cf6
0d9ce2  jb 0xfd6a.0x8,0x0d9cf6
0d9ce6  jnb 0xfd74.0x0,0x0d9cee
0d9cea  jnb 0xfd36.0x8,0x0d9cf6
0d9cee  LAB_0d9cee: jnb 0xfd72.0x9,0x0d9d5c
0d9cf2  jb 0xfd36.0x9,0x0d9d5c
0d9cf6  LAB_0d9cf6: atomic #0x1
0d9cf8  bfldl 0xfdbe,#0x8,#0x3f
0d9cfc  movb RL1,#0x3
0d9cfe  movb 0xcc01,RL1
0d9d02  bset 0xfdc0.0xd
0d9d04  bclr 0xfdc2.0xb
0d9d06  bclr 0xfd80.0x5
0d9d08  bset 0xfdc2.0xc
0d9d0a  movb RL2,0xcada
0d9d0e  cmpb RL2,0x280
0d9d12  jmpr cc_NC,0x0d9d48
0d9d14  movb RL3,0x2a9
0d9d18  cmpb RL3,#0xaa
0d9d1c  jmpr cc_NE,0x0d9d48
0d9d1e  movb RL4,0xcbc6
0d9d22  cmpb RL4,0x453
0d9d26  jmpr cc_NC,0x0d9d2e
0d9d28  movb RL5,0xcbc5
0d9d2c  jmpr cc_EQ,0x0d9d48
0d9d2e  LAB_0d9d2e: movb RL1,0xcc02
0d9d32  cmpb RL1,#0x1
0d9d34  jmpr cc_EQ,0x0d9d48
0d9d36  movb RL2,#0x3
0d9d38  movb 0xcc02,RL2
0d9d3c  LAB_0d9d3c: movb 0xcc04,0xff1c
0d9d40  movb RL1,#0x4
0d9d42  movb 0xcc03,RL1
0d9d46  jmpr cc_UC,0x0d9d54
0d9d48  LAB_0d9d48: movb 0xcc02,0xff1c
0d9d4c  movb 0xcc04,0xff1c
0d9d50  movb 0xcc03,0xff1c
0d9d54  LAB_0d9d54: calls 0x0bb0dc
0d9d58  jmpa cc_UC,0x0da224
0d9d5c  LAB_0d9d5c: bmov 0xfdc2.0xb,0xfdc2.0x3
0d9d60  mov r12,0xe15a
0d9d64  cmp r12,0xe740
0d9d68  jmpa cc_C,0x0d9dc0
0d9d6c  jb 0xfdc2.0xb,0x0d9d9c
0d9d70  movb RL1,0xcada
0d9d74  cmpb RL1,0xcc08
0d9d78  jmpr cc_C,0x0d9d9c
0d9d7a  jnb 0xfd28.0x6,0x0d9d84
0d9d7e  cmpb RL1,0x28f
0d9d82  jmpr cc_C,0x0d9d9c
0d9d84  LAB_0d9d84: jnb 0xfd7a.0xa,0x0d9d90
0d9d88  jb 0xfd40.0xf,0x0d9d90
0d9d8c  jnb 0xfd40.0xe,0x0d9d9c
0d9d90  LAB_0d9d90: jnb 0xfd80.0x4,0x0d9d98
0d9d94  jnb 0xfd40.0xf,0x0d9d9c
0d9d98  LAB_0d9d98: jnb 0xfd3e.0x3,0x0d9dea
0d9d9c  LAB_0d9d9c: jb 0xfd80.0x0,0x0d9dea
0d9da0  atomic #0x1
0d9da2  bfldl 0xfdbe,#0x10,#0x3f
0d9da6  movb RL1,#0x4
0d9da8  movb 0xcc01,RL1
0d9dac  bset 0xfdc0.0x9
0d9dae  jnb 0xfd80.0x4,0x0d9dea
0d9db2  jb 0xfd40.0xf,0x0d9dea
0d9db6  movb RL2,0x2f6
0d9dba  movb 0xcc0a,RL2
0d9dbe  jmpr cc_UC,0x0d9dea
0d9dc0  LAB_0d9dc0: jb 0xfdc2.0xb,0x0d9ddc
0d9dc4  movb RL1,0xcada
0d9dc8  cmpb RL1,0xcc08
0d9dcc  jmpr cc_C,0x0d9ddc
0d9dce  jnb 0xfd28.0x6,0x0d9dd8
0d9dd2  cmpb RL1,0x28f
0d9dd6  jmpr cc_C,0x0d9ddc
0d9dd8  LAB_0d9dd8: jnb 0xfd7a.0xa,0x0d9dea
0d9ddc  LAB_0d9ddc: atomic #0x1
0d9dde  bfldl 0xfdbe,#0x4,#0x3f
0d9de2  movb RL1,#0x2
0d9de4  movb 0xcc01,RL1
0d9de8  bset 0xfdc0.0xc
0d9dea  LAB_0d9dea: jnb 0xfdbe.0x5,0x0d9df2
0d9dee  jmpa cc_UC,0x0da224
0d9df2  LAB_0d9df2: bset 0xfdc2.0xc
0d9df4  movb RL1,0xcada
0d9df8  cmpb RL1,0x280
0d9dfc  jmpr cc_NC,0x0d9e50
0d9dfe  movb RL2,0x2a9
0d9e02  cmpb RL2,#0xaa
0d9e06  jmpr cc_NE,0x0d9e50
0d9e08  jb 0xfdc2.0xb,0x0d9e50
0d9e0c  jb 0xfd80.0x5,0x0d9e50
0d9e10  jnb 0xfdc0.0xc,0x0d9e26
0d9e14  cmpb RL1,0x27c
0d9e18  jmpr cc_NC,0x0d9e26
0d9e1a  jb 0xfd40.0xd,0x0d9e26
0d9e1e  movb RL3,0x4b8
0d9e22  cmpb RL3,#0x1
0d9e24  jmpr cc_EQ,0x0d9e50
0d9e26  LAB_0d9e26: movb RL1,0xcbc6
0d9e2a  cmpb RL1,0x453
0d9e2e  jmpr cc_NC,0x0d9e36
0d9e30  movb RL2,0xcbc5
0d9e34  jmpr cc_EQ,0x0d9e50
0d9e36  LAB_0d9e36: movb RL1,0xcc02
0d9e3a  cmpb RL1,#0x1
0d9e3c  jmpr cc_EQ,0x0d9e50
0d9e3e  movb RL2,#0x2
0d9e40  movb 0xcc02,RL2
0d9e44  movb 0xcc04,0xff1c
0d9e48  movb RL1,#0x4
0d9e4a  movb 0xcc03,RL1
0d9e4e  jmpr cc_UC,0x0d9e5c
0d9e50  LAB_0d9e50: movb 0xcc02,0xff1c
0d9e54  movb 0xcc04,0xff1c
0d9e58  movb 0xcc03,0xff1c
0d9e5c  LAB_0d9e5c: calls 0x0bb0dc
0d9e60  bclr 0xfd80.0x3
0d9e62  bclr 0xfd80.0x5
0d9e64  jmpa cc_UC,0x0da224
0d9e68  LAB_0d9e68: jb 0xfdbe.0x2,0x0d9e70
0d9e6c  jmpa cc_UC,0x0d9fd0
0d9e70  LAB_0d9e70: movb RL1,0xcada
0d9e74  cmpb RL1,0x255
0d9e78  jmpr cc_NC,0x0d9e9a
0d9e7a  jb 0xfdbe.0x6,0x0d9e9a
0d9e7e  atomic #0x1
0d9e80  bfldl 0xfdbe,#0x2,#0x3f
0d9e84  movb RL2,#0x1
0d9e86  movb 0xcc01,RL2
0d9e8a  bset 0xfdc0.0x3
0d9e8c  bclr 0xfdc2.0xd
0d9e8e  bclr 0xfdc2.0xb
0d9e90  bclr 0xfdc2.0x1
0d9e92  mov 0xe6ea,0xff1c
0d9e96  jmpa cc_UC,0x0da224
0d9e9a  LAB_0d9e9a: jnb 0xfd3e.0xc,0x0d9eba
0d9e9e  jnb 0xfd3e.0x1,0x0d9eba
0d9ea2  jb 0xfd3e.0x2,0x0d9eba
0d9ea6  jb 0xfd6a.0x8,0x0d9eba
0d9eaa  jnb 0xfd74.0x0,0x0d9eb2
0d9eae  jnb 0xfd36.0x8,0x0d9eba
0d9eb2  LAB_0d9eb2: jnb 0xfd72.0x9,0x0d9ee2
0d9eb6  jb 0xfd36.0x9,0x0d9ee2
0d9eba  LAB_0d9eba: atomic #0x1
0d9ebc  bfldl 0xfdbe,#0x8,#0x3f
0d9ec0  movb RL1,#0x3
0d9ec2  movb 0xcc01,RL1
0d9ec6  bset 0xfdc0.0x4
0d9ec8  movb RL2,0xcc02
0d9ecc  cmpb RL2,#0x2
0d9ece  jmpr cc_NE,0x0d9edc
0d9ed0  movb 0xcc02,RL1
0d9ed4  movb 0xcc04,0xff1c
0d9ed8  calls 0x0bb0dc
0d9edc  LAB_0d9edc: bset 0xfd80.0x3
0d9ede  jmpa cc_UC,0x0da224
0d9ee2  LAB_0d9ee2: movbz r12,0xcc09
0d9ee6  add r12,0xe740
0d9eea  cmp r12,0xe15a
0d9eee  jmpa cc_UGT,0x0d9fa8
0d9ef2  atomic #0x1
0d9ef4  bfldl 0xfdbe,#0x10,#0x3f
0d9ef8  movb RL1,#0x4
0d9efa  movb 0xcc01,RL1
0d9efe  bset 0xfdc0.0x6
0d9f00  LAB_0d9f00: bclr 0xfd80.0x1
0d9f02  movb RL1,0xcbba
0d9f06  cmpb RL1,#0x3
0d9f08  jmpr cc_NE,0x0d9f12
0d9f0a  jnb 0xfd76.0xa,0x0d9f12
0d9f0e  jmpa cc_UC,0x0da224
0d9f12  LAB_0d9f12: movb RL1,0xcbba
0d9f16  cmpb RL1,#0x1
0d9f18  jmpr cc_NE,0x0d9f2e
0d9f1a  jnb 0xfd76.0xa,0x0d9f2e
0d9f1e  mov r12,0x744
0d9f22  jmpa cc_EQ,0x0d9fa2
0d9f26  mov 0xf614,r12
0d9f2a  jmpa cc_UC,0x0da224
0d9f2e  LAB_0d9f2e: mov r12,#0xd37
0d9f32  mov r13,#0x1c
0d9f36  movbz r14,0xcada
0d9f3a  calls 0x0a3002
0d9f3e  mov r12,#0xd49
0d9f42  mov r13,#0x1c
0d9f46  movbz r14,0xcbc5
0d9f4a  calls 0x0a3058
0d9f4e  movb RL1,0xcbba
0d9f52  cmpb RL1,#0x2
0d9f54  jmpr cc_NE,0x0d9f7e
0d9f56  jnb 0xfd76.0xa,0x0d9f7e
0d9f5a  mov r12,#0x1670
0d9f5e  mov r13,#0x1f
0d9f62  calls 0x0a3296
0d9f66  cmp r4,#0x0
0d9f68  jmpr cc_EQ,0x0d9fa2
0d9f6a  mov r12,#0x1670
0d9f6e  mov r13,#0x1f
0d9f72  calls 0x0a3296
0d9f76  mov 0xf614,r4
0d9f7a  jmpa cc_UC,0x0da224
0d9f7e  LAB_0d9f7e: mov r12,#0x1600
0d9f82  mov r13,#0x1f
0d9f86  calls 0x0a3296
0d9f8a  cmp r4,#0x0
0d9f8c  jmpr cc_EQ,0x0d9fa2
0d9f8e  mov r12,#0x1600
0d9f92  mov r13,#0x1f
0d9f96  calls 0x0a3296
0d9f9a  mov 0xf614,r4
0d9f9e  jmpa cc_UC,0x0da224
0d9fa2  LAB_0d9fa2: bset 0xfd80.0x1
0d9fa4  jmpa cc_UC,0x0da224
0d9fa8  LAB_0d9fa8: jnb 0xfdc2.0xc,0x0d9fca
0d9fac  bmov 0xfdc2.0xb,0xfdc2.0x3
0d9fb0  jmpa cc_UC,0x0da224
0d9fb4  LAB_0d9fb4: atomic #0x1
0d9fb6  bfldl 0xfdbe,#0x2,#0x3f
0d9fba  movb RL1,#0x1
0d9fbc  movb 0xcc01,RL1
0d9fc0  bset 0xfdc0.0x1
0d9fc2  bclr 0xfdc2.0xd
0d9fc4  bclr 0xfdc2.0x1
0d9fc6  mov 0xe6ea,0xff1c
0d9fca  LAB_0d9fca: bclr 0xfdc2.0xb
0d9fcc  jmpa cc_UC,0x0da224
0d9fd0  LAB_0d9fd0: jb 0xfdbe.0x1,0x0d9fd8
0d9fd4  jmpa cc_UC,0x0da210
0d9fd8  LAB_0d9fd8: movb RL1,0xcada
0d9fdc  cmpb RL1,0xcb4d
0d9fe0  jmpa cc_C,0x0da224
0d9fe4  jnb 0xfd3e.0xc,0x0da004
0d9fe8  jnb 0xfd3e.0x1,0x0da004
0d9fec  jb 0xfd3e.0x2,0x0da004
0d9ff0  jb 0xfd6a.0x8,0x0da004
0d9ff4  jnb 0xfd74.0x0,0x0d9ffc
0d9ff8  jnb 0xfd36.0x8,0x0da004
0d9ffc  LAB_0d9ffc: jnb 0xfd72.0x9,0x0da014
0da000  jb 0xfd36.0x9,0x0da014
0da004  LAB_0da004: atomic #0x1
0da006  bfldl 0xfdbe,#0x8,#0x3f
0da00a  movb RL1,#0x3
0da00c  movb 0xcc01,RL1
0da010  bset 0xfdc0.0x0
0da012  jmpr cc_UC,0x0da022
0da014  LAB_0da014: atomic #0x1
0da016  bfldl 0xfdbe,#0x4,#0x3f
0da01a  movb RL1,#0x2
0da01c  movb 0xcc01,RL1
0da020  bset 0xfdc0.0x2
0da022  LAB_0da022: bset 0xfdc2.0xd
0da024  bset 0xfdc2.0x8
0da026  movb RL1,0xcb55
0da02a  movb 0xcbe5,RL1
0da02e  mov 0xe73a,0xff1c
0da032  calls 0x0aef9e
0da036  jb 0xfdc4.0x1,0x0da052
0da03a  mov r12,#0xa7f6
0da03e  movbz r13,0xcb4f
0da042  movbz r14,0xcb55
0da046  calls 0x0a36bc
0da04a  movb 0xcbe1,RL4
0da04e  bclr 0xfd7e.0xe
0da050  jmpr cc_UC,0x0da068
0da052  LAB_0da052: mov r12,#0xa7ea
0da056  movbz r13,0xcb4f
0da05a  movbz r14,0xcb55
0da05e  calls 0x0a36bc
0da062  movb 0xcbe1,RL4
0da066  bset 0xfd7e.0xe
0da068  LAB_0da068: bset 0xfdc2.0x1
0da06a  mov r12,0x776
0da06e  mov 0xf634,r12
0da072  calls 0x0ce900
0da076  calls 0x0c4336
0da07a  calls 0x0c3fe2
0da07e  calls 0x0d8b38
0da082  calls 0x0c34a0
0da086  calls 0x0ca036
0da08a  calls 0x0c98f2
0da08e  calls 0x0d87f4
0da092  bclr 0xfd8a.0x9
0da094  jnb 0xfd42.0xb,0x0da09c
0da098  jmpa cc_UC,0x0da1e4
0da09c  LAB_0da09c: jnb 0xfd2a.0x7,0x0da0a4
0da0a0  jmpa cc_UC,0x0da1e4
0da0a4  LAB_0da0a4: jnb 0xfd9e.0x4,0x0da0ac
0da0a8  jmpa cc_UC,0x0da1e4
0da0ac  LAB_0da0ac: jnb 0xfd9e.0x5,0x0da0b4
0da0b0  jmpa cc_UC,0x0da1e4
0da0b4  LAB_0da0b4: mov r12,#0xd40
0da0b8  mov r13,#0x1c
0da0bc  movbz r14,0xcb57
0da0c0  calls 0x0a33a8
0da0c4  jnb 0xfdc4.0x7,0x0da106
0da0c8  mov r12,0xe6a6
0da0cc  mov r13,0xe6a8
0da0d0  mov r14,r13
0da0d2  shr r12,#0x8
0da0d4  shr r13,#0x8
0da0d6  shl r14,#0x8
0da0d8  or r12,r14
0da0da  calls 0x0a4cae
0da0de  mov r13,r4
0da0e0  mov r12,#0xa816
0da0e4  calls 0x0a3524
0da0e8  movbz r12,RL4
0da0ea  mov [-r0],r12
0da0ec  mov r12,#0x356
0da0f0  mov r13,#0x1e
0da0f4  calls 0x0a3364
0da0f8  mov r12,r4
0da0fa  mov r13,[r0+]
0da0fc  calls 0x0a4b1a
0da100  mov 0xf632,r4
0da104  jmpr cc_UC,0x0da142
0da106  LAB_0da106: mov r12,0xe6a6
0da10a  mov r13,0xe6a8
0da10e  mov r14,r13
0da110  shr r12,#0x8
0da112  shr r13,#0x8
0da114  shl r14,#0x8
0da116  or r12,r14
0da118  calls 0x0a4cae
0da11c  mov r13,r4
0da11e  mov r12,#0xa80e
0da122  calls 0x0a3524
0da126  movbz r12,RL4
0da128  mov [-r0],r12
0da12a  mov r12,#0x356
0da12e  mov r13,#0x1e
0da132  calls 0x0a3364
0da136  mov r12,r4
0da138  mov r13,[r0+]
0da13a  calls 0x0a4b1a
0da13e  mov 0xf632,r4
0da142  LAB_0da142: mov r12,0xf632
0da146  jmpa cc_EQ,0x0da1e4
0da14a  bset 0xfdc4.0xd
0da14c  bset 0xfdc4.0x0
0da14e  mov r12,#0xd27
0da152  mov r13,#0x1c
0da156  movbz r14,0xcb57
0da15a  calls 0x0a33a8
0da15e  jnb 0xfdc4.0x7,0x0da1a0
0da162  mov r12,0xe6a6
0da166  mov r13,0xe6a8
0da16a  mov r14,r13
0da16c  shr r12,#0x8
0da16e  shr r13,#0x8
0da170  shl r14,#0x8
0da172  or r12,r14
0da174  calls 0x0a4cae
0da178  mov r13,r4
0da17a  mov r12,#0xa816
0da17e  calls 0x0a3524
0da182  movbz r12,RL4
0da184  mov [-r0],r12
0da186  mov r12,#0x40e
0da18a  mov r13,#0x1e
0da18e  calls 0x0a3364
0da192  mov r12,r4
0da194  mov r13,[r0+]
0da196  calls 0x0a4b1a
0da19a  mov 0xf630,r4
0da19e  jmpr cc_UC,0x0da1dc
0da1a0  LAB_0da1a0: mov r12,0xe6a6
0da1a4  mov r13,0xe6a8
0da1a8  mov r14,r13
0da1aa  shr r12,#0x8
0da1ac  shr r13,#0x8
0da1ae  shl r14,#0x8
0da1b0  or r12,r14
0da1b2  calls 0x0a4cae
0da1b6  mov r13,r4
0da1b8  mov r12,#0xa80e
0da1bc  calls 0x0a3524
0da1c0  movbz r12,RL4
0da1c2  mov [-r0],r12
0da1c4  mov r12,#0x40e
0da1c8  mov r13,#0x1e
0da1cc  calls 0x0a3364
0da1d0  mov r12,r4
0da1d2  mov r13,[r0+]
0da1d4  calls 0x0a4b1a
0da1d8  mov 0xf630,r4
0da1dc  LAB_0da1dc: mov r12,0xf630
0da1e0  jmpr cc_EQ,0x0da1e4
0da1e2  bset 0xfdc4.0xc
0da1e4  LAB_0da1e4: bset 0xfdc2.0x6
0da1e6  mov 0xe738,0xff1c
0da1ea  mov 0xe736,0xff1c
0da1ee  bset 0xfdc2.0x9
0da1f0  calls 0x0ac2bc
0da1f4  calls 0x0d477c
0da1f8  bset 0xfd80.0xd
0da1fa  calls 0x0c8e44
0da1fe  calls 0x0a9d2c
0da202  calls 0x0c0ab6
0da206  calls 0x0dbc48
0da20a  calls 0x0cf85c
0da20e  jmpr cc_UC,0x0da224
0da210  LAB_0da210: jnb 0xfdbe.0x0,0x0da21a
0da214  movb 0xcc01,0xff1c
0da218  jmpr cc_UC,0x0da224
0da21a  LAB_0da21a: jnb 0xfdc2.0xa,0x0da224
0da21e  movb RL1,#0x6
0da220  movb 0xcc01,RL1
0da224  LAB_0da224: bmov 0xfd80.0x4,0xfd40.0xf
0da228  rets
*/
