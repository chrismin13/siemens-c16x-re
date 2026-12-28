// mon_prep @ 0a6a92  (2310 bytes)

/* WARNING: Removing unreachable block (ram,0x0a7334) */
/* WARNING: Removing unreachable block (ram,0x0a72de) */
/* WARNING: Removing unreachable block (ram,0x0a7210) */
/* WARNING: Removing unreachable block (ram,0x0a721a) */
/* WARNING: Removing unreachable block (ram,0x0a7200) */
/* WARNING: Removing unreachable block (ram,0x0a7132) */
/* WARNING: Removing unreachable block (ram,0x0a713c) */
/* WARNING: Removing unreachable block (ram,0x0a7104) */
/* WARNING: Removing unreachable block (ram,0x0a6fcc) */
/* WARNING: Removing unreachable block (ram,0x0a6f70) */
/* WARNING: Removing unreachable block (ram,0x0a6e94) */
/* WARNING: Removing unreachable block (ram,0x0a6e6c) */
/* WARNING: Removing unreachable block (ram,0x0a6d54) */
/* WARNING: Removing unreachable block (ram,0x0a6c0c) */
/* WARNING: Removing unreachable block (ram,0x0a6bea) */
/* WARNING: Removing unreachable block (ram,0x0a6bf4) */
/* WARNING: Removing unreachable block (ram,0x0a6b66) */
/* WARNING: Removing unreachable block (ram,0x0a6b70) */
/* WARNING: Removing unreachable block (ram,0x0a6ae0) */
/* WARNING: Removing unreachable block (ram,0x0a6aea) */
/* WARNING: Removing unreachable block (ram,0x0a6b14) */
/* WARNING: Removing unreachable block (ram,0x0a6b1e) */
/* WARNING: Removing unreachable block (ram,0x0a6b92) */
/* WARNING: Removing unreachable block (ram,0x0a6b9c) */
/* WARNING: Removing unreachable block (ram,0x0a6c00) */
/* WARNING: Removing unreachable block (ram,0x0a6cf2) */
/* WARNING: Removing unreachable block (ram,0x0a6dc0) */
/* WARNING: Removing unreachable block (ram,0x0a6de2) */
/* WARNING: Removing unreachable block (ram,0x0a6dec) */
/* WARNING: Removing unreachable block (ram,0x0a6e80) */
/* WARNING: Removing unreachable block (ram,0x0a6eb2) */
/* WARNING: Removing unreachable block (ram,0x0a6f9a) */
/* WARNING: Removing unreachable block (ram,0x0a7090) */
/* WARNING: Removing unreachable block (ram,0x0a7156) */
/* WARNING: Removing unreachable block (ram,0x0a7178) */
/* WARNING: Removing unreachable block (ram,0x0a7182) */
/* WARNING: Removing unreachable block (ram,0x0a7294) */
/* WARNING: Removing unreachable block (ram,0x0a736c) */
/* WARNING: Removing unreachable block (ram,0x0a7388) */
/* slot 0 first (40 ms): sets 0xFD5C (.4 run, .5 limp-rpm needed using 0x73A70/72, .6 active >
   0x73A32, .7 start inhibit using 0x73A6E, .8 brake); 0xCABB from trans-specific pedal map (manual
   0x7E75C); 0xE134 ext inc; 0xE136 floor (+0x73A51<<6 for 0x73A46 passes after rpm < 0x73A37);
   0xE13A idle target capped by 0x909CA (1216) & 0x73A35 (1504); 0xCAC5/0xCAC8 idle monitor states
   (0x73A2B-D, 0x73A34, 0x73A5A); 0xE13E = sum of A/C/fan/alt drag caps (0x73A82/86/84); 0xE140 = 0
   always */

void mon_prep(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  undefined1 uVar4;
  ushort uVar5;
  ushort uVar6;
  undefined2 uVar7;
  short sVar8;
  short sVar9;
  
  if ((bool)((byte)((v_mon_enable & 0x10) >> 4) ^ (byte)((v_mon_faults_cpl2 & 0x40) >> 6) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((bool)((byte)((v_mon_enable & 0x20) >> 5) ^ (byte)((v_mon_faults_cpl2 & 0x80) >> 7) ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  bVar2 = (byte)(v_mon_faults_cpl2 >> 8);
  if ((bool)((byte)((v_mon_enable & 0x40) >> 6) ^ bVar2 & 1 ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((bool)((byte)((v_mon_enable & 0x80) >> 7) ^ (bVar2 & 2) >> 1 ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((v_pwr_flags & 0x800) == 0) {
    v_mon_enable = v_mon_enable & 0xffef;
    v_mon_faults_cpl2 = v_mon_faults_cpl2 | 0x40;
  }
  else {
    v_mon_enable = v_mon_enable | 0x10;
    v_mon_faults_cpl2 = v_mon_faults_cpl2 & 0xffbf;
  }
  if (((((v_eng_flags & 0x40) == 0) || ((v_mon_faults_c & 0x80) == 0)) ||
      (c_mon_start_inh_ped_adc <= v_pedal1_adc)) ||
     (c_mon_start_inh_ped_adc <= (ushort)(v_pedal2_adc * 2))) {
    v_mon_enable = v_mon_enable & 0xff7f;
    v_mon_faults_cpl2 = v_mon_faults_cpl2 | 0x200;
  }
  else {
    v_mon_enable = v_mon_enable | 0x80;
    v_mon_faults_cpl2 = v_mon_faults_cpl2 & 0xfdff;
  }
  if ((((((v_mon_enable & 0x10) == 0) || ((v_mon_faults_a & 0x1000) != 0)) ||
       ((v_thr_limp_level & 0x10) != 0)) ||
      (((v_mon_faults_c & 0x40) != 0 &&
       (((c_mon_limp_tps1_adc_max < (DAT_00f9c0 & 0x3ff) ||
         ((DAT_00f9be & 0x3ff) < c_mon_limp_tps2_adc_min)) || (v_mon_pedal == '\0')))))) ||
     ((v_mon_enable & 0x80) != 0)) {
    v_mon_enable = v_mon_enable | 0x20;
    v_mon_faults_cpl2 = v_mon_faults_cpl2 & 0xff7f;
  }
  else {
    v_mon_enable = v_mon_enable & 0xffdf;
    v_mon_faults_cpl2 = v_mon_faults_cpl2 | 0x80;
  }
  if (((((v_mon_enable & 0x10) == 0) || ((v_mon_faults_c & 0x40) != 0)) ||
      (v_mon_rpm < c_mon_active_rpm_min)) || ((v_mon_enable & 0x80) != 0)) {
    v_mon_enable = v_mon_enable & 0xffbf;
    v_mon_faults_cpl2 = v_mon_faults_cpl2 | 0x100;
  }
  else {
    v_mon_enable = v_mon_enable | 0x40;
    v_mon_faults_cpl2 = v_mon_faults_cpl2 & 0xfeff;
  }
  bVar1 = (byte)(v_mon_faults_cpl2 >> 8);
  bVar2 = (byte)(v_mon_enable >> 8);
  if ((bool)(bVar2 & 1 ^ (bVar1 & 4) >> 2 ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((bool)((bVar2 & 2) >> 1 ^ (bVar1 & 8) >> 3 ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  uVar5 = (v_mon_faults_cpl2 & 0x1000) >> 0xc ^ 1;
  if ((bool)((bVar2 & 4) >> 2 ^ (byte)uVar5)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  uVar5 = PSW & 0xffbf | uVar5 << 6;
  if ((((DAT_00fd86 & 1) == 0) &&
      (uVar6 = (PSW & 8) >> 3 ^ 1, PSW = PSW & 0xffbf | uVar6 << 6, uVar5 = PSW, uVar6 == 0)) &&
     ((DAT_00fd2c & 0x100) == 0)) {
    v_mon_enable = v_mon_enable & 0xfeff;
    v_mon_faults_cpl2 = v_mon_faults_cpl2 | 0x400;
  }
  else {
    PSW = uVar5;
    v_mon_enable = v_mon_enable | 0x100;
    v_mon_faults_cpl2 = v_mon_faults_cpl2 & 0xfbff;
  }
  uVar5 = v_mon_enable & 63999;
  v_mon_faults_cpl2 = v_mon_faults_cpl2 | 0x1800;
  uVar6 = v_mon_enable & 0x40;
  v_mon_enable = uVar5;
  if (uVar6 != 0) {
    if (v_mon_pedal_demand != (byte)~DAT_00cacc) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (v_mon_trans_mode != (byte)~DAT_00cac9) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (v_mon_trans_mode == 0) {
      lib_axis_set_a_u8(0x2613,0x1f,v_mon_rpm);
      lib_axis_set_b_u8(0x261c,0x1f,v_mon_pedal);
      v_mon_pedal_demand = lib_split2d_u8((short)&DAT_07275c,0x1f);
    }
    else if (v_mon_trans_mode == 2) {
      lib_axis_set_a_u8(0x2601,0x1f,v_mon_rpm);
      lib_axis_set_b_u8(0x260a,0x1f,v_mon_pedal);
      v_mon_pedal_demand = lib_split2d_u8((short)&DAT_07279c,0x1f);
    }
    else {
      lib_axis_set_a_u8((short)&DAT_072625,0x1f,v_mon_rpm);
      lib_axis_set_b_u8(0x262e,0x1f,v_mon_pedal);
      v_mon_pedal_demand = lib_split2d_u8(0x271c,0x1f);
    }
    DAT_00cacc = ~v_mon_pedal_demand;
    if (v_mon_tq_ext_inc != ~DAT_00e142) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (v_mon_tq_floor != ~DAT_00e144) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    bVar2 = v_mon_esp_tq_inc;
    if (v_mon_esp_tq_inc <= v_mon_tcu_tq_inc) {
      bVar2 = v_mon_tcu_tq_inc;
    }
    v_mon_pedal_demand_raw = v_mon_pedal_demand;
    if (bVar2 == 0) {
      v_mon_tq_ext_inc = 0;
    }
    else {
      v_mon_tq_ext_inc = lib_sub_sat_s16((ushort)bVar2 * 0x40,v_mon_tq_loss);
    }
    bVar2 = v_mon_rpm;
    DAT_00e142 = ~v_mon_tq_ext_inc;
    uVar5 = lib_map2d_u16_x8y8(0x89aa,v_mon_rpm,v_mon_coolant);
    if ((short)v_tq_min_ind <= (short)uVar5) {
      uVar5 = v_tq_min_ind;
    }
    if (bVar2 < c_mon_low_rpm_floor_rpm) {
      uVar6 = (ushort)c_mon_low_rpm_floor_hold;
    }
    else if (v_mon_low_rpm_floor_tmr == 0) {
      uVar6 = 0;
    }
    else {
      uVar6 = v_mon_low_rpm_floor_tmr - 1;
    }
    v_mon_low_rpm_floor_tmr = (byte)uVar6;
    if (uVar6 != 0) {
      uVar5 = lib_add_sat_s16(uVar5,(ushort)c_mon_low_rpm_floor_add << 6);
    }
    if ((short)uVar5 < 1) {
      uVar5 = 0;
    }
    DAT_00e144 = ~uVar5;
    v_mon_tq_floor = uVar5;
  }
  if ((v_mon_enable & 0x40) != 0) {
    PSW = PSW & 0xffbf;
    if ((bool)(((byte)(v_mon_enable >> 8) & 0x20) >> 5 ^ (byte)DAT_00fdfe & 1 ^ 1)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if ((v_cru_flags2 & 0x1000) == 0) {
      v_mon_enable = v_mon_enable & 0xdfff;
      DAT_00fdfe = DAT_00fdfe | 1;
    }
    else {
      v_mon_enable = v_mon_enable | 0x2000;
      DAT_00fdfe = DAT_00fdfe & 0xfffe;
    }
  }
  uVar5 = v_mon_faults_cpl2 >> 0xf ^ 1;
  PSW = PSW & 0xffbf | uVar5 << 6;
  if ((bool)((byte)(v_mon_enable >> 0xf) ^ (byte)uVar5)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_idle_err_f != (byte)~DAT_00cad0) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_idle_target != ~DAT_00e14a) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_rpm_ratio != ~DAT_00e14c) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_idle_err != (byte)~DAT_00cad1) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((v_mon_enable & 0x40) != 0) {
    if ((v_mon_enable & 0x8000) == 0) {
      v_mon_idle_err_f = 0x80;
      DAT_00cad0 = 0x7f;
      v_mon_idle_target = 0;
      DAT_00e14a = 0xffff;
      v_mon_rpm_ratio = 0;
      DAT_00e14c = 0xffff;
      v_mon_idle_err = 0x80;
      DAT_00cad1 = 0x7f;
      v_mon_idle_target_b = (byte)(v_idle_target >> 5);
    }
    bVar2 = lib_map1d_u8_x8(0x89ca,v_mon_coolant);
    uVar5 = v_idle_target;
    uVar6 = lib_sub_sat_u16(v_idle_target,(ushort)v_mon_idle_target_b << 5);
    if ((ushort)c_mon_idle_target_step * 0x20 < uVar6) {
      v_mon_idle_target = (ushort)v_mon_idle_target_b * 0x20;
      if ((ushort)bVar2 * 0x20 <= (ushort)v_mon_idle_target_b * 0x20) {
        v_mon_idle_target = (ushort)bVar2 * 0x20;
      }
    }
    else {
      v_mon_idle_target = uVar5;
      if ((ushort)bVar2 * 0x20 <= uVar5) {
        v_mon_idle_target = (ushort)bVar2 * 0x20;
      }
    }
    v_mon_idle_target_b = (byte)(v_mon_idle_target >> 5);
    if ((v_thr_limp_level == 8) &&
       ((((v_ped_start_cat_flags & 2) != 0 ||
         ((((DAT_00fda4 & 0x200) != 0 || ((DAT_00fda4 & 0x800) != 0)) &&
          (((v_flt_present_bits & 0x100) != 0 && ((v_flt_present_bits & 0x200) != 0)))))) &&
        (v_mon_idle_target = uVar5, (ushort)c_mon_idle_target_limp * 0x20 <= uVar5)))) {
      v_mon_idle_target = (ushort)c_mon_idle_target_limp * 0x20;
    }
    DAT_00e14a = ~v_mon_idle_target;
    v_mon_rpm_ratio = lib_div_u32_u16_rnd_sat(0,(ushort)v_mon_rpm << 2,v_mon_idle_target);
    DAT_00e14c = ~v_mon_rpm_ratio;
    cVar3 = lib_sub_u8_sat_s8(v_mon_idle_target >> 5,v_mon_rpm);
    v_mon_idle_err = lib_add_u8_s8_sat_u8(0x80,(short)cVar3);
    DAT_00cad1 = ~v_mon_idle_err;
    sVar8 = v_idle_ovr_err_f >> 5;
    sVar9 = sVar8;
    if (sVar8 <= c_mon_idle_ovr_err_min) {
      sVar9 = (short)c_mon_idle_ovr_err_min;
    }
    if (sVar9 < 1) {
      if (sVar8 <= c_mon_idle_ovr_err_min) {
        sVar8 = (short)c_mon_idle_ovr_err_min;
      }
    }
    else {
      sVar8 = 0;
    }
    uVar5 = sVar8 + 0x80;
    if ((short)uVar5 < 0xff) {
      if ((short)uVar5 < 1) {
        uVar5 = 0;
      }
    }
    else {
      uVar5 = 0xff;
    }
    uVar7 = lib_mul_s16_u8_shr8((uVar5 & 0xff) - 0x80,c_mon_idle_ovr_err_k);
    uVar7 = lib_sub_u16_s16_sat_u16(v_mon_idle_err,uVar7);
    uVar4 = lib_u16_to_u8_sat(uVar7);
    bVar2 = v_mon_idle_err_f;
    if (v_mon_idle_err_f != (byte)~DAT_00cad0) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    sVar8 = lib_map1d_u8_x8(0x89d2,uVar4);
    v_mon_idle_err_f = lib_lerp_u16(bVar2,uVar4,sVar8 << 8);
    DAT_00cad0 = ~v_mon_idle_err_f;
  }
  bVar2 = (byte)(v_mon_enable >> 8);
  if ((bool)((bVar2 & 8) >> 3 ^ ((byte)(v_mon_faults_cpl2 >> 8) & 0x20) >> 5 ^ 1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  uVar5 = (v_mon_faults_cpl2 & 0x4000) >> 0xe ^ 1;
  PSW = PSW & 0xffbf | uVar5 << 6;
  if ((bool)((bVar2 & 0x10) >> 4 ^ (byte)uVar5)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (DAT_00cac3 != (byte)~DAT_00cacd) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (DAT_00cac4 != (byte)~DAT_00cace) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_idle_state != (byte)~DAT_00cacf) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((v_mon_enable & 0x40) != 0) {
    DAT_00cac3 = v_idle_pd_ramp_hist;
    DAT_00cacd = ~v_idle_pd_ramp_hist;
    if (((((v_mon_enable & 0x8000) == 0) && ((v_idle_pd_ramp_hist & 1) != 0)) ||
        ((v_idle_pd_ramp_hist & 0x11) == 1)) ||
       (((v_idle_pd_ramp_hist & 0x11) == 0x11 && ((v_idle_pd_ramp_hist & 0xe) < 0xe)))) {
      v_mon_enable = v_mon_enable | 0x800;
      v_mon_faults_cpl2 = v_mon_faults_cpl2 & 0xdfff;
    }
    else {
      v_mon_enable = v_mon_enable & 0xf7ff;
      v_mon_faults_cpl2 = v_mon_faults_cpl2 | 0x2000;
    }
    DAT_00cac4 = v_idle_i_ramp_hist;
    DAT_00cace = ~v_idle_i_ramp_hist;
    if ((((v_mon_enable & 0x8000) == 0) && ((v_idle_i_ramp_hist & 1) != 0)) ||
       (((v_idle_i_ramp_hist & 5) == 1 || ((v_idle_i_ramp_hist & 7) == 5)))) {
      v_mon_enable = v_mon_enable | 0x1000;
      v_mon_faults_cpl2 = v_mon_faults_cpl2 & 0xbfff;
    }
    else {
      v_mon_enable = v_mon_enable & 0xefff;
      v_mon_faults_cpl2 = v_mon_faults_cpl2 | 0x4000;
    }
    if (v_mon_idle_err != (byte)~DAT_00cad1) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if ((((v_eng_flags & 4) == 0) || ((v_mon_enable & 0x2000) == 0)) ||
       (v_mon_idle_err < c_mon_idle_err_state1)) {
      if ((((v_mon_enable & 0x2000) == 0) || (v_idle_overrun_delay != 0)) ||
         ((short)((c_mon_idle_err_state1 + 0x80) - (ushort)c_mon_idle_err_ofs_hyst) <=
          (short)(ushort)v_mon_idle_err)) {
        if ((((v_mon_enable & 0x2000) == 0) && (c_mon_idle_err_state3 < v_mon_idle_err)) &&
           (v_mon_idle_target >> 5 < (ushort)c_mon_idle_state3_tgt_max)) {
          v_mon_idle_state = 3;
        }
        else {
          v_mon_idle_state = 0;
        }
      }
      else {
        v_mon_idle_state = 2;
      }
    }
    else {
      v_mon_idle_state = 1;
    }
    DAT_00cacf = ~v_mon_idle_state;
  }
  if ((v_mon_enable & 0x40) == 0) {
    v_mon_enable = v_mon_enable & 0x7fff;
    v_mon_faults_cpl2 = v_mon_faults_cpl2 | 0x8000;
  }
  else {
    v_mon_enable = v_mon_enable | 0x8000;
    v_mon_faults_cpl2 = v_mon_faults_cpl2 & 0x7fff;
  }
  if (v_mon_tq_reserve != ~DAT_00e14e) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((v_mon_enable & 0x40) != 0) {
    v_mon_ac_drag_cap = c_mon_ac_drag_min;
    if (c_mon_ac_drag_min <= v_ac_torque) {
      v_mon_ac_drag_cap = v_ac_torque;
    }
    v_mon_fan_drag_cap = c_mon_fan_drag_min;
    if (c_mon_fan_drag_min <= v_tq_fan_load) {
      v_mon_fan_drag_cap = v_tq_fan_load;
    }
    uVar7 = lib_add_sat_s16(v_mon_ac_drag_cap,v_mon_fan_drag_cap);
    v_mon_alt_drag_cap = c_mon_alt_drag_min;
    if (c_mon_alt_drag_min <= v_tq_alt_load) {
      v_mon_alt_drag_cap = v_tq_alt_load;
    }
    v_mon_tq_reserve = lib_add_sat_s16(uVar7,v_mon_alt_drag_cap);
    DAT_00e14e = ~v_mon_tq_reserve;
  }
  if (v_mon_min_tq_ofs_zero != ~DAT_00e150) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_idle_mode != (byte)~DAT_00cad2) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  uVar5 = (DAT_00fdfe & 2) >> 1 ^ 1;
  PSW = PSW & 0xffbf | uVar5 << 6;
  if ((bool)(((byte)(v_mon_enable >> 8) & 0x40) >> 6 ^ (byte)uVar5)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((v_mon_enable & 0x40) != 0) {
    v_mon_min_tq_ofs_zero = 0;
    DAT_00e150 = 0xffff;
    if (v_mon_idle_err != (byte)~DAT_00cad1) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if ((((v_mon_enable & 0x2000) == 0) || (v_mon_idle_state == 1)) ||
       (((c_mon_idle_mode_fc_en != '\0' &&
         (((v_eng_flags & 0x20) == 0 || (0x7f < v_mon_cyl_factor)))) ||
        ((short)((c_mon_idle_err_state1 + 0x80) - (ushort)c_mon_idle_err_ofs_hyst) <=
         (short)(ushort)v_mon_idle_err)))) {
      if ((((v_mon_enable & 0x2000) == 0) || (c_mon_idle_err_state1 <= v_mon_idle_err)) ||
         (((v_mon_enable & 0x2000) != 0 &&
          ((c_mon_idle_mode_fc_en != '\0' &&
           ((short)(ushort)v_mon_idle_err <
            (short)((c_mon_idle_err_state1 + 0x80) - (ushort)c_mon_idle_err_ofs_hyst))))))) {
        v_mon_enable = v_mon_enable & 0xbfff;
        DAT_00fdfe = DAT_00fdfe | 2;
        v_mon_idle_mode = 1;
      }
      else {
        v_mon_idle_mode = 2;
      }
    }
    else {
      v_mon_enable = v_mon_enable | 0x4000;
      DAT_00fdfe = DAT_00fdfe & 0xfffd;
      v_mon_idle_mode = 0;
    }
    DAT_00cad2 = ~v_mon_idle_mode;
  }
  return;
}


/* ---- disassembly ----
0a6a92  mov [-r0],r9
0a6a94  mov [-r0],r8
0a6a96  mov [-r0],r6
0a6a98  sub r0,#0xc
0a6a9c  bmovn 0xff10.0x6,0xfdfc.0x6
0a6aa0  bcmp 0xfd5c.0x4,0xff10.0x6
0a6aa4  jmpr cc_NN,0x0a6aaa
0a6aa6  bset 0xfd94.0x7
0a6aa8  bclr 0xfdfe.0xb
0a6aaa  LAB_0a6aaa: bmovn 0xff10.0x6,0xfdfc.0x7
0a6aae  bcmp 0xfd5c.0x5,0xff10.0x6
0a6ab2  jmpr cc_NN,0x0a6ab8
0a6ab4  bset 0xfd94.0x7
0a6ab6  bclr 0xfdfe.0xb
0a6ab8  LAB_0a6ab8: bmovn 0xff10.0x6,0xfdfc.0x8
0a6abc  bcmp 0xfd5c.0x6,0xff10.0x6
0a6ac0  jmpr cc_NN,0x0a6ac6
0a6ac2  bset 0xfd94.0x7
0a6ac4  bclr 0xfdfe.0xb
0a6ac6  LAB_0a6ac6: bmovn 0xff10.0x6,0xfdfc.0x9
0a6aca  bcmp 0xfd5c.0x7,0xff10.0x6
0a6ace  jmpr cc_NN,0x0a6ad4
0a6ad0  bset 0xfd94.0x7
0a6ad2  bclr 0xfdfe.0xb
0a6ad4  LAB_0a6ad4: jnb 0xfd8a.0xb,0x0a6ae2
0a6ad8  bset 0xfd5c.0x4
0a6ada  bclr 0xfdfc.0x6
0a6adc  jb 0xfd5c.0x4,0x0a6aee
0a6ae0  jmpr cc_UC,0x0a6aea
0a6ae2  LAB_0a6ae2: bclr 0xfd5c.0x4
0a6ae4  bset 0xfdfc.0x6
0a6ae6  jnb 0xfd5c.0x4,0x0a6aee
0a6aea  LAB_0a6aea: bset 0xfd94.0x7
0a6aec  bclr 0xfdfe.0xb
0a6aee  LAB_0a6aee: jnb 0xfdbe.0x6,0x0a6b16
0a6af2  jnb 0xfd28.0x7,0x0a6b16
0a6af6  mov r8,0xe43e
0a6afa  cmp r8,0x3a6e
0a6afe  jmpr cc_NC,0x0a6b16
0a6b00  mov r9,0xe440
0a6b04  shl r9,#0x1
0a6b06  cmp r9,0x3a6e
0a6b0a  jmpr cc_NC,0x0a6b16
0a6b0c  bset 0xfd5c.0x7
0a6b0e  bclr 0xfdfc.0x9
0a6b10  jb 0xfd5c.0x7,0x0a6b22
0a6b14  jmpr cc_UC,0x0a6b1e
0a6b16  LAB_0a6b16: bclr 0xfd5c.0x7
0a6b18  bset 0xfdfc.0x9
0a6b1a  jnb 0xfd5c.0x7,0x0a6b22
0a6b1e  LAB_0a6b1e: bset 0xfd94.0x7
0a6b20  bclr 0xfdfe.0xb
0a6b22  LAB_0a6b22: jnb 0xfd5c.0x4,0x0a6b5e
0a6b26  jb 0xfd20.0xc,0x0a6b5e
0a6b2a  movb RL6,0xc804
0a6b2e  jb r6.0x4,0x0a6b5e
0a6b32  jnb 0xfd28.0x6,0x0a6b5a
0a6b36  mov r8,0xf9c0
0a6b3a  and r8,#0x3ff
0a6b3e  cmp r8,0x3a70
0a6b42  jmpr cc_UGT,0x0a6b5e
0a6b44  mov r8,0xf9be
0a6b48  and r8,#0x3ff
0a6b4c  cmp r8,0x3a72
0a6b50  jmpr cc_C,0x0a6b5e
0a6b52  movb RL1,0xc1eb
0a6b56  cmpb RL1,#0x0
0a6b58  jmpr cc_EQ,0x0a6b5e
0a6b5a  LAB_0a6b5a: jnb 0xfd5c.0x7,0x0a6b68
0a6b5e  LAB_0a6b5e: bset 0xfd5c.0x5
0a6b60  bclr 0xfdfc.0x7
0a6b62  jb 0xfd5c.0x5,0x0a6b74
0a6b66  jmpr cc_UC,0x0a6b70
0a6b68  LAB_0a6b68: bclr 0xfd5c.0x5
0a6b6a  bset 0xfdfc.0x7
0a6b6c  jnb 0xfd5c.0x5,0x0a6b74
0a6b70  LAB_0a6b70: bset 0xfd94.0x7
0a6b72  bclr 0xfdfe.0xb
0a6b74  LAB_0a6b74: jnb 0xfd5c.0x4,0x0a6b94
0a6b78  jb 0xfd28.0x6,0x0a6b94
0a6b7c  movb RL6,0xc1e6
0a6b80  cmpb RL6,0x3a32
0a6b84  jmpr cc_C,0x0a6b94
0a6b86  jb 0xfd5c.0x7,0x0a6b94
0a6b8a  bset 0xfd5c.0x6
0a6b8c  bclr 0xfdfc.0x8
0a6b8e  jb 0xfd5c.0x6,0x0a6ba0
0a6b92  jmpr cc_UC,0x0a6b9c
0a6b94  LAB_0a6b94: bclr 0xfd5c.0x6
0a6b96  bset 0xfdfc.0x8
0a6b98  jnb 0xfd5c.0x6,0x0a6ba0
0a6b9c  LAB_0a6b9c: bset 0xfd94.0x7
0a6b9e  bclr 0xfdfe.0xb
0a6ba0  LAB_0a6ba0: bmovn 0xff10.0x6,0xfdfc.0xa
0a6ba4  bcmp 0xfd5c.0x8,0xff10.0x6
0a6ba8  jmpr cc_NN,0x0a6bae
0a6baa  bset 0xfd94.0x7
0a6bac  bclr 0xfdfe.0xb
0a6bae  LAB_0a6bae: bmovn 0xff10.0x6,0xfdfc.0xb
0a6bb2  bcmp 0xfd5c.0x9,0xff10.0x6
0a6bb6  jmpr cc_NN,0x0a6bbc
0a6bb8  bset 0xfd94.0x7
0a6bba  bclr 0xfdfe.0xb
0a6bbc  LAB_0a6bbc: bmovn 0xff10.0x6,0xfdfc.0xc
0a6bc0  bcmp 0xfd5c.0xa,0xff10.0x6
0a6bc4  jmpr cc_NN,0x0a6bca
0a6bc6  bset 0xfd94.0x7
0a6bc8  bclr 0xfdfe.0xb
0a6bca  LAB_0a6bca: jb 0xfd86.0x0,0x0a6be2
0a6bce  mov r8,#0x0
0a6bd0  bmov r8.0x0,0xffcc.0x6
0a6bd4  xor r8,#0x1
0a6bd6  bmovn 0xff10.0x6,0xff10.0x3
0a6bda  jb 0xff10.0x6,0x0a6be2
0a6bde  jnb 0xfd2c.0x8,0x0a6bec
0a6be2  LAB_0a6be2: bset 0xfd5c.0x8
0a6be4  bclr 0xfdfc.0xa
0a6be6  jb 0xfd5c.0x8,0x0a6bf8
0a6bea  jmpr cc_UC,0x0a6bf4
0a6bec  LAB_0a6bec: bclr 0xfd5c.0x8
0a6bee  bset 0xfdfc.0xa
0a6bf0  jnb 0xfd5c.0x8,0x0a6bf8
0a6bf4  LAB_0a6bf4: bset 0xfd94.0x7
0a6bf6  bclr 0xfdfe.0xb
0a6bf8  LAB_0a6bf8: bclr 0xfd5c.0x9
0a6bfa  bset 0xfdfc.0xb
0a6bfc  jnb 0xfd5c.0x9,0x0a6c04
0a6c00  bset 0xfd94.0x7
0a6c02  bclr 0xfdfe.0xb
0a6c04  LAB_0a6c04: bclr 0xfd5c.0xa
0a6c06  bset 0xfdfc.0xc
0a6c08  jnb 0xfd5c.0xa,0x0a6c10
0a6c0c  bset 0xfd94.0x7
0a6c0e  bclr 0xfdfe.0xb
0a6c10  LAB_0a6c10: jb 0xfd5c.0x6,0x0a6c18
0a6c14  jmpa cc_UC,0x0a6dc4
0a6c18  LAB_0a6c18: movb RL6,0xcabb
0a6c1c  movb RL1,0xcacc
0a6c20  cplb RL1
0a6c22  cmpb RL6,RL1
0a6c24  jmpr cc_EQ,0x0a6c2a
0a6c26  bset 0xfd94.0x7
0a6c28  bclr 0xfdfe.0xb
0a6c2a  LAB_0a6c2a: movb RL6,0xcabc
0a6c2e  movb RL1,0xcabc
0a6c32  movb RL2,0xcac9
0a6c36  cplb RL2
0a6c38  cmpb RL1,RL2
0a6c3a  jmpr cc_EQ,0x0a6c40
0a6c3c  bset 0xfd94.0x7
0a6c3e  bclr 0xfdfe.0xb
0a6c40  LAB_0a6c40: cmpb RL6,#0x0
0a6c42  jmpr cc_NE,0x0a6c76
0a6c44  mov r12,#0x2613
0a6c48  mov r13,#0x1f
0a6c4c  movbz r14,0xc1e6
0a6c50  calls 0x0a3002
0a6c54  mov r12,#0x261c
0a6c58  mov r13,#0x1f
0a6c5c  movbz r14,0xc1eb
0a6c60  calls 0x0a3058
0a6c64  mov r12,#0x275c
0a6c68  mov r13,#0x1f
0a6c6c  calls 0x0a31d8
0a6c70  movbz r8,RL4
0a6c72  mov r6,r8
0a6c74  jmpr cc_UC,0x0a6cdc
0a6c76  LAB_0a6c76: cmpb RL6,#0x2
0a6c78  jmpr cc_NE,0x0a6cac
0a6c7a  mov r12,#0x2601
0a6c7e  mov r13,#0x1f
0a6c82  movbz r14,0xc1e6
0a6c86  calls 0x0a3002
0a6c8a  mov r12,#0x260a
0a6c8e  mov r13,#0x1f
0a6c92  movbz r14,0xc1eb
0a6c96  calls 0x0a3058
0a6c9a  mov r12,#0x279c
0a6c9e  mov r13,#0x1f
0a6ca2  calls 0x0a31d8
0a6ca6  movbz r8,RL4
0a6ca8  mov r6,r8
0a6caa  jmpr cc_UC,0x0a6cdc
0a6cac  LAB_0a6cac: mov r12,#0x2625
0a6cb0  mov r13,#0x1f
0a6cb4  movbz r14,0xc1e6
0a6cb8  calls 0x0a3002
0a6cbc  mov r12,#0x262e
0a6cc0  mov r13,#0x1f
0a6cc4  movbz r14,0xc1eb
0a6cc8  calls 0x0a3058
0a6ccc  mov r12,#0x271c
0a6cd0  mov r13,#0x1f
0a6cd4  calls 0x0a31d8
0a6cd8  movbz r8,RL4
0a6cda  mov r6,r8
0a6cdc  LAB_0a6cdc: movb 0xcad4,RL6
0a6ce0  movb 0xcabb,RL6
0a6ce4  movb RL1,RL6
0a6ce6  cplb RL1
0a6ce8  movb 0xcacc,RL1
0a6cec  cmpb RL6,0xcabb
0a6cf0  jmpr cc_EQ,0x0a6cf6
0a6cf2  bset 0xfd94.0x7
0a6cf4  bclr 0xfdfe.0xb
0a6cf6  LAB_0a6cf6: mov r8,0xe134
0a6cfa  mov r9,0xe142
0a6cfe  cpl r9
0a6d00  cmp r8,r9
0a6d02  jmpr cc_EQ,0x0a6d08
0a6d04  bset 0xfd94.0x7
0a6d06  bclr 0xfdfe.0xb
0a6d08  LAB_0a6d08: mov r8,0xe136
0a6d0c  mov r9,0xe144
0a6d10  cpl r9
0a6d12  cmp r8,r9
0a6d14  jmpr cc_EQ,0x0a6d1a
0a6d16  bset 0xfd94.0x7
0a6d18  bclr 0xfdfe.0xb
0a6d1a  LAB_0a6d1a: movb RL6,0xc796
0a6d1e  cmpb RL6,0xc798
0a6d22  jmpr cc_ULE,0x0a6d2a
0a6d24  movbz r9,0xc796
0a6d28  jmpr cc_UC,0x0a6d2e
0a6d2a  LAB_0a6d2a: movbz r9,0xc798
0a6d2e  LAB_0a6d2e: shl r9,#0x6
0a6d30  mov r8,r9
0a6d32  cmp r8,#0x0
0a6d34  jmpr cc_SLE,0x0a6d42
0a6d36  mov r12,r8
0a6d38  mov r13,0xe5be
0a6d3c  calls 0x0a4e2a
0a6d40  mov r8,r4
0a6d42  LAB_0a6d42: mov 0xe134,r8
0a6d46  mov r9,r8
0a6d48  cpl r9
0a6d4a  mov 0xe142,r9
0a6d4e  cmp r8,0xe134
0a6d52  jmpr cc_EQ,0x0a6d58
0a6d54  bset 0xfd94.0x7
0a6d56  bclr 0xfdfe.0xb
0a6d58  LAB_0a6d58: movb RL6,0xc1e6
0a6d5c  mov r12,#0x89aa
0a6d60  movbz r13,RL6
0a6d62  movbz r14,0xc1f1
0a6d66  calls 0x0a3b5c
0a6d6a  mov r12,r4
0a6d6c  cmp r12,0xe54e
0a6d70  jmpr cc_SGE,0x0a6d74
0a6d72  jmpr cc_UC,0x0a6d78
0a6d74  LAB_0a6d74: mov r12,0xe54e
0a6d78  LAB_0a6d78: mov r8,r12
0a6d7a  movbz r9,0xcad6
0a6d7e  cmpb RL6,0x3a37
0a6d82  jmpr cc_NC,0x0a6d8a
0a6d84  movbz r9,0x3a46
0a6d88  jmpr cc_UC,0x0a6d90
0a6d8a  LAB_0a6d8a: cmp r9,#0x0
0a6d8c  jmpr cc_EQ,0x0a6d90
0a6d8e  sub r9,#0x1
0a6d90  LAB_0a6d90: mov r6,r9
0a6d92  movb 0xcad6,RL6
0a6d96  cmp r9,#0x0
0a6d98  jmpr cc_EQ,0x0a6da8
0a6d9a  mov r12,r8
0a6d9c  movbz r13,0x3a51
0a6da0  shl r13,#0x6
0a6da2  calls 0x0a4270
0a6da6  mov r8,r4
0a6da8  LAB_0a6da8: cmp r8,#0x0
0a6daa  jmpr cc_SGT,0x0a6dae
0a6dac  mov r8,#0x0
0a6dae  LAB_0a6dae: mov 0xe136,r8
0a6db2  mov r9,r8
0a6db4  cpl r9
0a6db6  mov 0xe144,r9
0a6dba  cmp r8,0xe136
0a6dbe  jmpr cc_EQ,0x0a6dc4
0a6dc0  bset 0xfd94.0x7
0a6dc2  bclr 0xfdfe.0xb
0a6dc4  LAB_0a6dc4: jnb 0xfd5c.0x6,0x0a6df0
0a6dc8  bmovn 0xff10.0x6,0xfdfe.0x0
0a6dcc  bcmp 0xfd5c.0xd,0xff10.0x6
0a6dd0  jmpr cc_NN,0x0a6dd6
0a6dd2  bset 0xfd94.0x7
0a6dd4  bclr 0xfdfe.0xb
0a6dd6  LAB_0a6dd6: jnb 0xfd3e.0xc,0x0a6de4
0a6dda  bset 0xfd5c.0xd
0a6ddc  bclr 0xfdfe.0x0
0a6dde  jb 0xfd5c.0xd,0x0a6df0
0a6de2  jmpr cc_UC,0x0a6dec
0a6de4  LAB_0a6de4: bclr 0xfd5c.0xd
0a6de6  bset 0xfdfe.0x0
0a6de8  jnb 0xfd5c.0xd,0x0a6df0
0a6dec  LAB_0a6dec: bset 0xfd94.0x7
0a6dee  bclr 0xfdfe.0xb
0a6df0  LAB_0a6df0: bmovn 0xff10.0x6,0xfdfc.0xf
0a6df4  bcmp 0xfd5c.0xf,0xff10.0x6
0a6df8  jmpr cc_NN,0x0a6dfe
0a6dfa  bset 0xfd94.0x7
0a6dfc  bclr 0xfdfe.0xb
0a6dfe  LAB_0a6dfe: movb RL6,0xcac6
0a6e02  movb RL1,0xcad0
0a6e06  cplb RL1
0a6e08  cmpb RL6,RL1
0a6e0a  jmpr cc_EQ,0x0a6e10
0a6e0c  bset 0xfd94.0x7
0a6e0e  bclr 0xfdfe.0xb
0a6e10  LAB_0a6e10: mov r8,0xe13a
0a6e14  mov r9,0xe14a
0a6e18  cpl r9
0a6e1a  cmp r8,r9
0a6e1c  jmpr cc_EQ,0x0a6e22
0a6e1e  bset 0xfd94.0x7
0a6e20  caseD_79: bclr 0xfdfe.0xb
0a6e22  LAB_0a6e22: mov r8,0xe13c
0a6e26  mov r9,0xe14c
0a6e2a  cpl r9
0a6e2c  cmp r8,r9
0a6e2e  jmpr cc_EQ,0x0a6e34
0a6e30  bset 0xfd94.0x7
0a6e32  bclr 0xfdfe.0xb
0a6e34  LAB_0a6e34: movb RL6,0xcac7
0a6e38  movb RL1,0xcad1
0a6e3c  cplb RL1
0a6e3e  cmpb RL6,RL1
0a6e40  jmpr cc_EQ,0x0a6e46
0a6e42  bset 0xfd94.0x7
0a6e44  bclr 0xfdfe.0xb
0a6e46  LAB_0a6e46: jb 0xfd5c.0x6,0x0a6e4e
0a6e4a  jmpa cc_UC,0x0a7094
0a6e4e  LAB_0a6e4e: jb 0xfd5c.0xf,0x0a6ec2
0a6e52  movb RL6,#0x80
0a6e56  movb 0xcac6,RL6
0a6e5a  movb RL1,#0x7f
0a6e5e  movb 0xcad0,RL1
0a6e62  movb RL2,0xcac6
0a6e66  cmpb RL2,#0x80
0a6e6a  jmpr cc_EQ,0x0a6e70
0a6e6c  bset 0xfd94.0x7
0a6e6e  bclr 0xfdfe.0xb
0a6e70  LAB_0a6e70: mov 0xe13a,0xff1c
0a6e74  mov 0xe14a,0xff1e
0a6e78  mov r8,0xe13a
0a6e7c  cmp r8,#0x0
0a6e7e  jmpr cc_EQ,0x0a6e84
0a6e80  bset 0xfd94.0x7
0a6e82  bclr 0xfdfe.0xb
0a6e84  LAB_0a6e84: mov 0xe13c,0xff1c
0a6e88  mov 0xe14c,0xff1e
0a6e8c  mov r8,0xe13c
0a6e90  cmp r8,#0x0
0a6e92  jmpr cc_EQ,0x0a6e98
0a6e94  bset 0xfd94.0x7
0a6e96  bclr 0xfdfe.0xb
0a6e98  LAB_0a6e98: movb RL6,#0x80
0a6e9c  movb 0xcac7,RL6
0a6ea0  movb RL1,#0x7f
0a6ea4  movb 0xcad1,RL1
0a6ea8  movb RL2,0xcac7
0a6eac  cmpb RL2,#0x80
0a6eb0  jmpr cc_EQ,0x0a6eb6
0a6eb2  bset 0xfd94.0x7
0a6eb4  bclr 0xfdfe.0xb
0a6eb6  LAB_0a6eb6: mov r8,0xe16a
0a6eba  shr r8,#0x5
0a6ebc  mov r6,r8
0a6ebe  movb 0xcad3,RL6
0a6ec2  LAB_0a6ec2: mov r12,#0x89ca
0a6ec6  movbz r13,0xc1f1
0a6eca  calls 0x0a349a
0a6ece  movb RL6,RL4
0a6ed0  mov r8,0xe16a
0a6ed4  mov r12,r8
0a6ed6  movbz r13,0xcad3
0a6eda  shl r13,#0x5
0a6edc  calls 0x0a4eb2
0a6ee0  mov r9,r4
0a6ee2  movbz r12,0x3a33
0a6ee6  shl r12,#0x5
0a6ee8  cmp r12,r9
0a6eea  jmpr cc_NC,0x0a6f0c
0a6eec  movbz r12,0xcad3
0a6ef0  shl r12,#0x5
0a6ef2  mov [r0+#0xa],r12
0a6ef6  movbz r6,RL6
0a6ef8  shl r6,#0x5
0a6efa  mov [r0],r6
0a6efc  cmp r12,r6
0a6efe  jmpr cc_NC,0x0a6f06
0a6f00  mov r6,[r0+#0xa]
0a6f04  jmpr cc_UC,0x0a6f08
0a6f06  LAB_0a6f06: mov r6,[r0]
0a6f08  LAB_0a6f08: mov r9,r6
0a6f0a  jmpr cc_UC,0x0a6f22
0a6f0c  LAB_0a6f0c: movbz r6,RL6
0a6f0e  shl r6,#0x5
0a6f10  mov [r0+#0x8],r6
0a6f14  cmp r8,r6
0a6f16  jmpr cc_NC,0x0a6f1c
0a6f18  mov r6,r8
0a6f1a  jmpr cc_UC,0x0a6f20
0a6f1c  LAB_0a6f1c: mov r6,[r0+#0x8]
0a6f20  LAB_0a6f20: mov r9,r6
0a6f22  LAB_0a6f22: mov r6,r9
0a6f24  shr r6,#0x5
0a6f26  movb 0xcad3,RL6
0a6f2a  movb RL1,0xc804
0a6f2e  cmpb RL1,#0x8
0a6f32  jmpr cc_NE,0x0a6f5e
0a6f34  jb 0xfd66.0x1,0x0a6f48
0a6f38  jb 0xfda4.0x9,0x0a6f40
0a6f3c  jnb 0xfda4.0xb,0x0a6f5e
0a6f40  LAB_0a6f40: jnb 0xfd9e.0x8,0x0a6f5e
0a6f44  jnb 0xfd9e.0x9,0x0a6f5e
0a6f48  LAB_0a6f48: movbz r6,0x3a35
0a6f4c  shl r6,#0x5
0a6f4e  mov [r0+#0x4],r6
0a6f52  cmp r8,r6
0a6f54  jmpr cc_NC,0x0a6f58
0a6f56  jmpr cc_UC,0x0a6f5c
0a6f58  LAB_0a6f58: mov r8,[r0+#0x4]
0a6f5c  LAB_0a6f5c: mov r9,r8
0a6f5e  LAB_0a6f5e: mov 0xe13a,r9
0a6f62  mov r8,r9
0a6f64  cpl r8
0a6f66  mov 0xe14a,r8
0a6f6a  cmp r9,0xe13a
0a6f6e  jmpr cc_EQ,0x0a6f74
0a6f70  bset 0xfd94.0x7
0a6f72  bclr 0xfdfe.0xb
0a6f74  LAB_0a6f74: movbz r12,0xc1e6
0a6f78  mov r13,r12
0a6f7a  shl r13,#0x2
0a6f7c  mov r12,0xff1c
0a6f80  mov r14,r9
0a6f82  calls 0x0a4528
0a6f86  mov r9,r4
0a6f88  mov 0xe13c,r9
0a6f8c  mov r8,r9
0a6f8e  cpl r8
0a6f90  mov 0xe14c,r8
0a6f94  cmp r9,0xe13c
0a6f98  jmpr cc_EQ,0x0a6f9e
0a6f9a  bset 0xfd94.0x7
0a6f9c  bclr 0xfdfe.0xb
0a6f9e  LAB_0a6f9e: mov r9,0xe13a
0a6fa2  mov r12,r9
0a6fa4  shr r12,#0x5
0a6fa6  movbz r13,0xc1e6
0a6faa  calls 0x0a4e06
0a6fae  movbs r13,RL4
0a6fb0  mov r12,#0x80
0a6fb4  calls 0x0a42b0
0a6fb8  movb RL6,RL4
0a6fba  movb 0xcac7,RL6
0a6fbe  movb RL1,RL6
0a6fc0  cplb RL1
0a6fc2  movb 0xcad1,RL1
0a6fc6  cmpb RL6,0xcac7
0a6fca  jmpr cc_EQ,0x0a6fd0
0a6fcc  bset 0xfd94.0x7
0a6fce  bclr 0xfdfe.0xb
0a6fd0  LAB_0a6fd0: mov r9,0xe176
0a6fd4  ashr r9,#0x5
0a6fd6  movbs r6,0x3a8d
0a6fda  mov [r0+#0x2],r6
0a6fde  cmp r9,r6
0a6fe0  jmpr cc_SLE,0x0a6fea
0a6fe2  mov r9,0xe176
0a6fe6  ashr r9,#0x5
0a6fe8  jmpr cc_UC,0x0a6fee
0a6fea  LAB_0a6fea: movbs r9,0x3a8d
0a6fee  LAB_0a6fee: cmp r9,#0x0
0a6ff0  jmpr cc_SLE,0x0a6ff6
0a6ff2  mov r9,#0x0
0a6ff4  jmpr cc_UC,0x0a7012
0a6ff6  LAB_0a6ff6: mov r9,0xe176
0a6ffa  ashr r9,#0x5
0a6ffc  mov [r0+#0x6],r9
0a7000  mov r6,[r0+#0x2]
0a7004  cmp r9,r6
0a7006  jmpr cc_SLE,0x0a700e
0a7008  mov r9,[r0+#0x6]
0a700c  jmpr cc_UC,0x0a7012
0a700e  LAB_0a700e: movbs r9,0x3a8d
0a7012  LAB_0a7012: add r9,#0x80
0a7016  mov r8,r9
0a7018  cmp r8,#0xff
0a701c  jmpr cc_SLT,0x0a7024
0a701e  movb RL6,#0xff
0a7022  jmpr cc_UC,0x0a702e
0a7024  LAB_0a7024: cmp r8,#0x0
0a7026  jmpr cc_SGT,0x0a702c
0a7028  movb RL6,#0x0
0a702a  jmpr cc_UC,0x0a702e
0a702c  LAB_0a702c: mov r6,r8
0a702e  LAB_0a702e: movbz r12,RL6
0a7030  sub r12,#0x80
0a7034  movbz r13,0x3a2a
0a7038  calls 0x0a4970
0a703c  mov r13,r4
0a703e  movbz r12,0xcac7
0a7042  calls 0x0a4eda
0a7046  mov r12,r4
0a7048  calls 0x0a4c94
0a704c  movb RL6,RL4
0a704e  movbz r9,0xcac6
0a7052  movb RL1,0xcac6
0a7056  movb RL2,0xcad0
0a705a  cplb RL2
0a705c  cmpb RL1,RL2
0a705e  jmpr cc_EQ,0x0a7064
0a7060  bset 0xfd94.0x7
0a7062  bclr 0xfdfe.0xb
0a7064  LAB_0a7064: mov r12,#0x89d2
0a7068  movbz r13,RL6
0a706a  calls 0x0a349a
0a706e  movbz r14,RL4
0a7070  shl r14,#0x8
0a7072  mov r1,r9
0a7074  movbz r12,RL1
0a7076  movbz r13,RL6
0a7078  calls 0x0a438a
0a707c  movb RL6,RL4
0a707e  movb 0xcac6,RL6
0a7082  movb RL1,RL6
0a7084  cplb RL1
0a7086  movb 0xcad0,RL1
0a708a  cmpb RL6,0xcac6
0a708e  jmpr cc_EQ,0x0a7094
0a7090  bset 0xfd94.0x7
0a7092  bclr 0xfdfe.0xb
0a7094  LAB_0a7094: bmovn 0xff10.0x6,0xfdfc.0xd
0a7098  bcmp 0xfd5c.0xb,0xff10.0x6
0a709c  jmpr cc_NN,0x0a70a2
0a709e  bset 0xfd94.0x7
0a70a0  bclr 0xfdfe.0xb
0a70a2  LAB_0a70a2: bmovn 0xff10.0x6,0xfdfc.0xe
0a70a6  bcmp 0xfd5c.0xc,0xff10.0x6
0a70aa  jmpr cc_NN,0x0a70b0
0a70ac  bset 0xfd94.0x7
0a70ae  bclr 0xfdfe.0xb
0a70b0  LAB_0a70b0: movb RL6,0xcac3
0a70b4  movb RL1,0xcacd
0a70b8  cplb RL1
0a70ba  cmpb RL6,RL1
0a70bc  jmpr cc_EQ,0x0a70c2
0a70be  bset 0xfd94.0x7
0a70c0  bclr 0xfdfe.0xb
0a70c2  LAB_0a70c2: movb RL6,0xcac4
0a70c6  movb RL1,0xcace
0a70ca  cplb RL1
0a70cc  cmpb RL6,RL1
0a70ce  jmpr cc_EQ,0x0a70d4
0a70d0  bset 0xfd94.0x7
0a70d2  bclr 0xfdfe.0xb
0a70d4  LAB_0a70d4: movb RL6,0xcac5
0a70d8  movb RL1,0xcacf
0a70dc  cplb RL1
0a70de  cmpb RL6,RL1
0a70e0  jmpr cc_EQ,0x0a70e6
0a70e2  bset 0xfd94.0x7
0a70e4  bclr 0xfdfe.0xb
0a70e6  LAB_0a70e6: jb 0xfd5c.0x6,0x0a70ee
0a70ea  jmpa cc_UC,0x0a7204
0a70ee  LAB_0a70ee: movb RL6,0xc935
0a70f2  movb 0xcac3,RL6
0a70f6  movb RL1,RL6
0a70f8  cplb RL1
0a70fa  movb 0xcacd,RL1
0a70fe  cmpb RL6,0xcac3
0a7102  jmpr cc_EQ,0x0a7108
0a7104  bset 0xfd94.0x7
0a7106  bclr 0xfdfe.0xb
0a7108  LAB_0a7108: jb 0xfd5c.0xf,0x0a7110
0a710c  jb r6.0x0,0x0a712a
0a7110  LAB_0a7110: movbz r12,RL6
0a7112  and r12,#0x11
0a7116  cmp r12,#0x1
0a7118  jmpr cc_EQ,0x0a712a
0a711a  cmp r12,#0x11
0a711e  jmpr cc_NE,0x0a7134
0a7120  and r6,#0xe
0a7124  cmp r6,#0xe
0a7128  jmpr cc_SGE,0x0a7134
0a712a  LAB_0a712a: bset 0xfd5c.0xb
0a712c  bclr 0xfdfc.0xd
0a712e  jb 0xfd5c.0xb,0x0a7140
0a7132  jmpr cc_UC,0x0a713c
0a7134  LAB_0a7134: bclr 0xfd5c.0xb
0a7136  bset 0xfdfc.0xd
0a7138  jnb 0xfd5c.0xb,0x0a7140
0a713c  LAB_0a713c: bset 0xfd94.0x7
0a713e  bclr 0xfdfe.0xb
0a7140  LAB_0a7140: movb RL6,0xc936
0a7144  movb 0xcac4,RL6
0a7148  movb RL1,RL6
0a714a  cplb RL1
0a714c  movb 0xcace,RL1
0a7150  cmpb RL6,0xcac4
0a7154  jmpr cc_EQ,0x0a715a
0a7156  bset 0xfd94.0x7
0a7158  bclr 0xfdfe.0xb
0a715a  LAB_0a715a: jb 0xfd5c.0xf,0x0a7162
0a715e  jb r6.0x0,0x0a7170
0a7162  LAB_0a7162: movb RL1,RL6
0a7164  and r1,#0x5
0a7166  cmp r1,#0x1
0a7168  jmpr cc_EQ,0x0a7170
0a716a  and r6,#0x7
0a716c  cmp r6,#0x5
0a716e  jmpr cc_NE,0x0a717a
0a7170  LAB_0a7170: bset 0xfd5c.0xc
0a7172  bclr 0xfdfc.0xe
0a7174  jb 0xfd5c.0xc,0x0a7186
0a7178  jmpr cc_UC,0x0a7182
0a717a  LAB_0a717a: bclr 0xfd5c.0xc
0a717c  bset 0xfdfc.0xe
0a717e  jnb 0xfd5c.0xc,0x0a7186
0a7182  LAB_0a7182: bset 0xfd94.0x7
0a7184  bclr 0xfdfe.0xb
0a7186  LAB_0a7186: movb RL6,0xcac7
0a718a  movb RL1,0xcac7
0a718e  movb RL2,0xcad1
0a7192  cplb RL2
0a7194  cmpb RL1,RL2
0a7196  jmpr cc_EQ,0x0a719c
0a7198  bset 0xfd94.0x7
0a719a  bclr 0xfdfe.0xb
0a719c  LAB_0a719c: jnb 0xfdbe.0x2,0x0a71ae
0a71a0  jnb 0xfd5c.0xd,0x0a71ae
0a71a4  cmpb RL6,0x3a2c
0a71a8  jmpr cc_C,0x0a71ae
0a71aa  movb RL6,#0x1
0a71ac  jmpr cc_UC,0x0a71ee
0a71ae  LAB_0a71ae: jnb 0xfd5c.0xd,0x0a71d0
0a71b2  mov r8,0xd3dc
0a71b6  jmpr cc_NE,0x0a71d0
0a71b8  movbz r9,0x3a2c
0a71bc  add r9,#0x80
0a71c0  movbz r12,0x3a2d
0a71c4  sub r9,r12
0a71c6  movbz r12,RL6
0a71c8  cmp r9,r12
0a71ca  jmpr cc_SLE,0x0a71d0
0a71cc  movb RL6,#0x2
0a71ce  jmpr cc_UC,0x0a71ee
0a71d0  LAB_0a71d0: jb 0xfd5c.0xd,0x0a71ec
0a71d4  cmpb RL6,0x3a2b
0a71d8  jmpr cc_ULE,0x0a71ec
0a71da  mov r8,0xe13a
0a71de  shr r8,#0x5
0a71e0  movbz r9,0x3a34
0a71e4  cmp r8,r9
0a71e6  jmpr cc_NC,0x0a71ec
0a71e8  movb RL6,#0x3
0a71ea  jmpr cc_UC,0x0a71ee
0a71ec  LAB_0a71ec: movb RL6,#0x0
0a71ee  LAB_0a71ee: movb 0xcac5,RL6
0a71f2  movb RL1,RL6
0a71f4  cplb RL1
0a71f6  movb 0xcacf,RL1
0a71fa  cmpb RL6,0xcac5
0a71fe  jmpr cc_EQ,0x0a7204
0a7200  bset 0xfd94.0x7
0a7202  bclr 0xfdfe.0xb
0a7204  LAB_0a7204: jnb 0xfd5c.0x6,0x0a7212
0a7208  bset 0xfd5c.0xf
0a720a  bclr 0xfdfc.0xf
0a720c  jb 0xfd5c.0xf,0x0a721e
0a7210  jmpr cc_UC,0x0a721a
0a7212  LAB_0a7212: bclr 0xfd5c.0xf
0a7214  bset 0xfdfc.0xf
0a7216  jnb 0xfd5c.0xf,0x0a721e
0a721a  LAB_0a721a: bset 0xfd94.0x7
0a721c  bclr 0xfdfe.0xb
0a721e  LAB_0a721e: mov r8,0xe13e
0a7222  mov r9,0xe14e
0a7226  cpl r9
0a7228  cmp r8,r9
0a722a  jmpr cc_EQ,0x0a7230
0a722c  bset 0xfd94.0x7
0a722e  bclr 0xfdfe.0xb
0a7230  LAB_0a7230: jnb 0xfd5c.0x6,0x0a7298
0a7234  mov r8,0xe5f6
0a7238  cmp r8,0x3a82
0a723c  jmpr cc_SGE,0x0a7242
0a723e  mov r8,0x3a82
0a7242  LAB_0a7242: mov 0xe152,r8
0a7246  mov r12,0xe632
0a724a  cmp r12,0x3a86
0a724e  jmpr cc_SGE,0x0a7254
0a7250  mov r12,0x3a86
0a7254  LAB_0a7254: mov 0xe154,r12
0a7258  mov r9,r12
0a725a  mov r12,r8
0a725c  mov r13,r9
0a725e  calls 0x0a4270
0a7262  mov r8,r4
0a7264  mov r12,0xe614
0a7268  cmp r12,0x3a84
0a726c  jmpr cc_SGE,0x0a7272
0a726e  mov r12,0x3a84
0a7272  LAB_0a7272: mov 0xe156,r12
0a7276  mov r9,r12
0a7278  mov r12,r8
0a727a  mov r13,r9
0a727c  calls 0x0a4270
0a7280  mov r8,r4
0a7282  mov 0xe13e,r8
0a7286  mov r9,r8
0a7288  cpl r9
0a728a  mov 0xe14e,r9
0a728e  cmp r8,0xe13e
0a7292  jmpr cc_EQ,0x0a7298
0a7294  bset 0xfd94.0x7
0a7296  bclr 0xfdfe.0xb
0a7298  LAB_0a7298: mov r8,0xe140
0a729c  mov r9,0xe150
0a72a0  cpl r9
0a72a2  cmp r8,r9
0a72a4  jmpr cc_EQ,0x0a72aa
0a72a6  bset 0xfd94.0x7
0a72a8  bclr 0xfdfe.0xb
0a72aa  LAB_0a72aa: movb RL6,0xcac8
0a72ae  movb RL1,0xcad2
0a72b2  cplb RL1
0a72b4  cmpb RL6,RL1
0a72b6  jmpr cc_EQ,0x0a72bc
0a72b8  bset 0xfd94.0x7
0a72ba  bclr 0xfdfe.0xb
0a72bc  LAB_0a72bc: bmovn 0xff10.0x6,0xfdfe.0x1
0a72c0  bcmp 0xfd5c.0xe,0xff10.0x6
0a72c4  jmpr cc_NN,0x0a72ca
0a72c6  bset 0xfd94.0x7
0a72c8  bclr 0xfdfe.0xb
0a72ca  LAB_0a72ca: jnb 0xfd5c.0x6,0x0a738c
0a72ce  mov 0xe140,0xff1c
0a72d2  mov 0xe150,0xff1e
0a72d6  mov r8,0xe140
0a72da  cmp r8,#0x0
0a72dc  jmpr cc_EQ,0x0a72e2
0a72de  bset 0xfd94.0x7
0a72e0  bclr 0xfdfe.0xb
0a72e2  LAB_0a72e2: movb RL6,0xcac7
0a72e6  movb RL1,0xcac7
0a72ea  movb RL2,0xcad1
0a72ee  cplb RL2
0a72f0  cmpb RL1,RL2
0a72f2  jmpr cc_EQ,0x0a72f8
0a72f4  bset 0xfd94.0x7
0a72f6  bclr 0xfdfe.0xb
0a72f8  LAB_0a72f8: jnb 0xfd5c.0xd,0x0a733c
0a72fc  movb RL1,0xcac5
0a7300  cmpb RL1,#0x1
0a7302  jmpr cc_EQ,0x0a733c
0a7304  movb RL1,0x3a5a
0a7308  jmpr cc_EQ,0x0a7318
0a730a  jnb 0xfdbe.0x5,0x0a733c
0a730e  movb RL2,0xcb6e
0a7312  cmpb RL2,#0x80
0a7316  jmpr cc_NC,0x0a733c
0a7318  LAB_0a7318: movbz r8,0x3a2c
0a731c  add r8,#0x80
0a7320  movbz r9,0x3a2d
0a7324  sub r8,r9
0a7326  movbz r9,RL6
0a7328  cmp r8,r9
0a732a  jmpr cc_SLE,0x0a733c
0a732c  bset 0xfd5c.0xe
0a732e  bclr 0xfdfe.0x1
0a7330  jb 0xfd5c.0xe,0x0a7338
0a7334  bset 0xfd94.0x7
0a7336  bclr 0xfdfe.0xb
0a7338  LAB_0a7338: movb RL6,#0x0
0a733a  jmpr cc_UC,0x0a7376
0a733c  LAB_0a733c: jnb 0xfd5c.0xd,0x0a7364
0a7340  cmpb RL6,0x3a2c
0a7344  jmpr cc_NC,0x0a7364
0a7346  jnb 0xfd5c.0xd,0x0a7374
0a734a  movb RL1,0x3a5a
0a734e  jmpr cc_EQ,0x0a7374
0a7350  movbz r8,0x3a2c
0a7354  add r8,#0x80
0a7358  movbz r9,0x3a2d
0a735c  sub r8,r9
0a735e  movbz r9,RL6
0a7360  cmp r8,r9
0a7362  jmpr cc_SLE,0x0a7374
0a7364  LAB_0a7364: bclr 0xfd5c.0xe
0a7366  bset 0xfdfe.0x1
0a7368  jnb 0xfd5c.0xe,0x0a7370
0a736c  bset 0xfd94.0x7
0a736e  bclr 0xfdfe.0xb
0a7370  LAB_0a7370: movb RL6,#0x1
0a7372  jmpr cc_UC,0x0a7376
0a7374  LAB_0a7374: movb RL6,#0x2
0a7376  LAB_0a7376: movb 0xcac8,RL6
0a737a  movb RL1,RL6
0a737c  cplb RL1
0a737e  movb 0xcad2,RL1
0a7382  cmpb RL6,0xcac8
0a7386  jmpr cc_EQ,0x0a738c
0a7388  bset 0xfd94.0x7
0a738a  bclr 0xfdfe.0xb
0a738c  LAB_0a738c: add r0,#0xc
0a7390  mov r6,[r0+]
0a7392  mov r8,[r0+]
0a7394  mov r9,[r0+]
0a7396  rets
*/
