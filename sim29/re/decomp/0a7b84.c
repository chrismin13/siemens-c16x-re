// cool_fan_ctrl_100ms @ 0a7b84  (2128 bytes)

/* WARNING: Removing unreachable block (ram,0x0a8066) */
/* 100 ms (0d29d4, 2128B): full cooling fan controller arbitrating 5 demands (ECT PID 0xE0C7, ACPS
   0xE0CD, IAT soak 0xE0DE, AT oil 0xE0CE, exercise 0xE0CF + after-run 0xE0D0); drives P7.6 CC30 PWM
   (1000 Hz soft-start / 110 Hz run) or relay mode (0a84e8) */

undefined2 cool_fan_ctrl_100ms(void)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  char cVar7;
  byte bVar8;
  byte bVar9;
  undefined1 extraout_RL4;
  undefined1 extraout_RL4_00;
  undefined1 extraout_RL4_01;
  undefined2 uVar10;
  undefined2 uVar11;
  byte extraout_RH4;
  ushort uVar12;
  short sVar13;
  undefined1 extraout_RH4_00;
  undefined1 extraout_RH4_01;
  undefined1 extraout_RH4_02;
  char cVar14;
  
  uVar12 = DAT_00fdaa;
  if ((((uVar12 & 0x4000) != 0) && (uVar12 = v_fan_flags_fd26, (uVar12 & 0x800) == 0)) &&
     (uVar12 = v_can_rx_flags_a, (uVar12 & 1) != 0)) {
    uVar11 = v_fan_ex_idle_min;
    uVar10 = DAT_00c962;
    uVar11 = lib_add_sat_u16(uVar11,uVar10);
    uVar11 = lib_min_u16(uVar11,DAT_0f1e5c);
    v_fan_ex_idle_min = uVar11;
    uVar12 = v_fan_flags_fd26;
    v_fan_flags_fd26 = uVar12 | 0x800;
  }
  bVar8 = DAT_00e105;
  if (bVar8 < DAT_0f1f62) {
    uVar6 = DAT_00e0c9;
    uVar6 = lib_lerp_u16(uVar6,0,(ushort)DAT_0f199f << 8);
    DAT_00e0c9 = uVar6;
  }
  else {
    uVar6 = DAT_00e105;
    uVar5 = lib_sub_sat_u8(uVar6,DAT_0f1f62);
    uVar6 = DAT_00e0c9;
    uVar6 = lib_lerp_u16(uVar6,uVar5,(ushort)DAT_0f199e << 8);
    DAT_00e0c9 = uVar6;
  }
  bVar9 = v_ect;
  bVar8 = DAT_00e0c9;
  sVar13 = ((ushort)bVar9 - (ushort)c_fan_ect_setpoint) - (ushort)bVar8;
  if (sVar13 < -0x80) {
    DAT_00e0c8 = 0x80;
  }
  else if (sVar13 < 0x80) {
    DAT_00e0c8 = (char)sVar13;
  }
  else {
    DAT_00e0c8 = 0x7f;
  }
  uVar11 = v_fan_ect_filt;
  uVar10 = DAT_00d280;
  uVar10 = lib_lerp_u16(uVar11,uVar10,(ushort)DAT_0f19a0 << 8);
  v_fan_ect_filt = uVar10;
  uVar11 = DAT_00d280;
  uVar11 = lib_sub_u16_sat_s16(uVar11,uVar10);
  DAT_00c97a = uVar11;
  cVar7 = DAT_00e0c8;
  cVar14 = lib_mul_s16_u16_s32(cVar7 * 3,DAT_0f1a1d);
  cVar7 = DAT_00e0cb;
  cVar7 = lib_add_sat_s8((short)cVar7,(short)(char)(extraout_RH4 >> 3 | cVar14 << 5));
  DAT_00e0ca = cVar7;
  if (cVar7 < DAT_0f1a1e) {
    cVar7 = DAT_00e0ca;
    if (DAT_0f1a1f < cVar7) {
      uVar6 = DAT_00e0ca;
      DAT_00e0cb = uVar6;
    }
    else {
      DAT_00e0cb = DAT_0f1a1f;
    }
  }
  else {
    DAT_00e0cb = DAT_0f1a1e;
  }
  uVar12 = DAT_00fd72;
  if ((uVar12 & 0x100) == 0) {
    bVar8 = v_ect;
    if (bVar8 < c_fan_ect_d_min) {
      DAT_00e0cc = 0;
    }
    else {
      sVar13 = DAT_00c97a;
      cVar7 = lib_map1d_u8_x16(0x5d3e,sVar13 + -0x8000);
      DAT_00e0cc = cVar7 + -0x80;
    }
    cVar7 = DAT_00e0c8;
    uVar12 = lib_map1d_u8_x8(0x5d46,cVar7 + -0x80);
    cVar14 = DAT_00e0cc;
    cVar7 = DAT_00e0cb;
    sVar13 = (short)((uVar12 & 0xff) + (short)cVar14 + (short)cVar7 + -0x80) >> 2;
    if ((short)(ushort)DAT_0f1a26 < sVar13) {
      if (sVar13 < (short)(ushort)DAT_0f1a25) {
        v_fan_dem_ect = (char)sVar13;
      }
      else {
        v_fan_dem_ect = DAT_0f1a25;
      }
    }
    else {
      v_fan_dem_ect = DAT_0f1a26;
    }
  }
  else {
    v_fan_dem_ect = 0x1f;
  }
  uVar12 = v_eng_state_flags;
  if ((uVar12 & 0x100) == 0) {
    uVar12 = DAT_00fd72;
    if ((uVar12 & 0x100) == 0) {
      uVar6 = v_ect;
      DAT_00e0d2 = uVar6;
    }
    else {
      DAT_00e0d2 = DAT_0f1f42;
    }
  }
  else {
    uVar6 = v_ect_at_stop;
    DAT_00e0d2 = uVar6;
  }
  uVar11 = v_fan_afterrun_tmr;
  uVar6 = DAT_00e0d2;
  uVar6 = lib_map2d_u8_x16y8(0x5d4e,uVar11,uVar6);
  DAT_00e0d1 = uVar6;
  uVar12 = v_eng_state_flags;
  if ((uVar12 & 0x100) != 0) goto LAB_0a7e7c;
  bVar8 = v_iat;
  if (DAT_0f1a29 < bVar8) {
    uVar6 = v_amb_temp;
    sVar13 = lib_sub_u16_sat_s16(bVar8,uVar6);
    if (((sVar13 + 0x40 <= (short)(ushort)DAT_0f1a1c) || (bVar8 = v_vss_kmh, DAT_0f1a2d <= bVar8))
       || (uVar12 = DAT_00fd78, (uVar12 & 2) != 0)) goto LAB_0a7da4;
    uVar12 = v_fan_flags_fd26;
    v_fan_flags_fd26 = uVar12 | 0x2000;
  }
  else {
LAB_0a7da4:
    uVar12 = v_fan_flags_fd26;
    v_fan_flags_fd26 = uVar12 & 0xdfff;
  }
  bVar9 = v_iat;
  bVar8 = v_amb_temp;
  sVar13 = (((ushort)bVar9 - (ushort)bVar8) - (ushort)DAT_0f1a2c) + 0x40;
  if (sVar13 < -0x80) {
    DAT_00e0e0 = 0x80;
  }
  else if (sVar13 < 0x80) {
    DAT_00e0e0 = (char)sVar13;
  }
  else {
    DAT_00e0e0 = 0x7f;
  }
  uVar6 = v_fan_dem_soak;
  bVar8 = lib_sub_sat_u8(uVar6,DAT_0f1a2a);
  uVar12 = v_fan_flags_fd26;
  if ((uVar12 & 0x2000) == 0) {
    if (bVar8 == 0) {
      v_fan_dem_soak = 0;
    }
    else {
      v_fan_dem_soak = bVar8;
    }
  }
  else {
    cVar7 = DAT_00e0e0;
    bVar9 = lib_map1d_u8_x8((short)&m_cat_heat_t_max_data,cVar7 + -0x80);
    if (bVar9 < 0x80) {
      DAT_00e0df = 0;
    }
    else {
      cVar7 = DAT_00e0e0;
      cVar7 = lib_map1d_u8_x8((short)&m_cat_heat_t_max_data,cVar7 + -0x80);
      DAT_00e0df = cVar7 + -0x80;
    }
    bVar9 = v_fan_dem_soak;
    bVar2 = DAT_00e0df;
    bVar3 = DAT_00e0df;
    if (bVar9 == bVar3 || bVar9 < bVar2) {
      uVar6 = v_fan_dem_soak;
      bVar9 = lib_add_sat_u8(uVar6,DAT_0f1a2b);
      bVar8 = DAT_00e0df;
      if (bVar9 < bVar8) {
        v_fan_dem_soak = bVar9;
      }
      else {
        uVar6 = DAT_00e0df;
        v_fan_dem_soak = uVar6;
      }
    }
    else {
      bVar9 = DAT_00e0df;
      if (bVar8 < bVar9) {
        uVar6 = DAT_00e0df;
        v_fan_dem_soak = uVar6;
      }
      else {
        v_fan_dem_soak = bVar8;
      }
    }
  }
LAB_0a7e7c:
  uVar12 = v_can_rx_flags_a;
  if ((uVar12 & 0x4000) == 0) {
    sVar13 = DAT_00c97c;
    if (sVar13 == 0) {
      uVar12 = v_fan_flags_fd26;
      v_fan_flags_fd26 = uVar12 & 0xfeff;
    }
    else {
      DAT_00c97c = sVar13 + -1;
    }
  }
  else {
    uVar12 = v_fan_flags_fd26;
    v_fan_flags_fd26 = uVar12 | 0x100;
    DAT_00c97c = DAT_0f1904;
  }
  uVar12 = v_fan_flags_fd26;
  if ((uVar12 & 0x100) == 0) {
    v_fan_dem_ac = 0;
  }
  else if (c_ac_tq_mode == '\0') {
    uVar12 = v_mon_flags_fd18;
    if (((uVar12 & 0x100) == 0) || (uVar12 = v_can_rx_flags_a, (uVar12 & 0x4000) == 0)) {
      v_fan_dem_ac = DAT_0f1a21;
    }
    else {
      v_fan_dem_ac = 0x1f;
    }
  }
  else {
    bVar8 = v_ac_press;
    if ((DAT_0f17b6 < bVar8) && (uVar12 = v_can_rx_flags_a, (uVar12 & 0x4000) != 0)) {
      v_fan_dem_ac = 0x1f;
    }
    else {
      uVar11 = v_fan_ac_press_filt;
      bVar8 = v_ac_press;
      uVar12 = lib_lerp_u16(uVar11,(ushort)bVar8 << 4,(ushort)DAT_0f17b5 << 8);
      v_fan_ac_press_filt = uVar12;
      uVar6 = v_ac_press;
      uVar6 = lib_sub_sat_u8(uVar6,uVar12 >> 4);
      DAT_00e0dd = uVar6;
      uVar11 = v_fan_ac_press_filt;
      uVar5 = lib_map1d_u8_x16(0x5d6a,uVar11);
      uVar6 = DAT_00e0dd;
      uVar6 = lib_map1d_u8_x8(0x5d72,uVar6);
      bVar8 = lib_add_sat_u8(uVar5,uVar6);
      if (bVar8 < 0x20) {
        v_fan_dem_ac = bVar8;
      }
      else {
        v_fan_dem_ac = 0x1f;
      }
    }
  }
  uVar12 = v_sys_cfg_flags;
  if ((uVar12 & 8) == 0) {
    v_fan_dem_tcm = 0;
  }
  else {
    uVar6 = DAT_00e0a5;
    uVar12 = lib_muldiv_u16_rnd_sat(uVar6,0x1f,100);
    if (uVar12 < 0x1f) {
      v_fan_dem_tcm = (char)uVar12;
    }
    else {
      v_fan_dem_tcm = 0x1f;
    }
  }
  cVar7 = DAT_00e0d1;
  uVar12 = v_eng_state_flags;
  if (((uVar12 & 0x100) == 0) && (uVar12 = v_eng_state_flags, (uVar12 & 0x200) == 0)) {
    uVar12 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar12 & 8) >> 3 ^ 1) << 6;
    uVar4 = PSW;
    uVar12 = v_fan_flags_fd26;
    v_fan_flags_fd26 = uVar12 & 0xfff7 | ((uVar4 & 0x40) >> 6 ^ 1) << 3;
  }
  uVar12 = v_eng_state_flags;
  if ((uVar12 & 0x100) != 0) {
    uVar12 = v_fan_flags_fd26;
    if ((uVar12 & 8) == 0) {
      if (cVar7 == '\0') {
        uVar12 = PSW;
        PSW = uVar12 | 0x40;
      }
      else {
        uVar12 = PSW;
        PSW = uVar12 & 0xffbf;
      }
      uVar12 = PSW;
      if (((((uVar12 & 0x40) == 0) && (uVar12 = v_fan_afterrun_tmr, uVar12 <= c_fan_afterrun_max))
          && (uVar12 = v_fan_evap_flags_fd28, (uVar12 & 1) == 0)) &&
         (uVar12 = v_thst_fpump_flags, (uVar12 & 0x400) == 0)) {
        v_fan_dem_afterrun = cVar7;
        uVar12 = v_fan_flags_fd26;
        v_fan_flags_fd26 = uVar12 | 0x200;
        sVar13 = v_fan_afterrun_tmr;
        if (sVar13 != -1) {
          v_fan_afterrun_tmr = sVar13 + 1;
        }
      }
      else {
        v_fan_dem_afterrun = 0;
        uVar12 = v_fan_flags_fd26;
        v_fan_flags_fd26 = uVar12 & 0xfdff;
        uVar12 = v_fan_flags_fd26;
        v_fan_flags_fd26 = uVar12 | 8;
      }
    }
    else {
      v_fan_afterrun_tmr = 0;
      v_fan_dem_afterrun = 0;
      uVar12 = v_fan_flags_fd26;
      v_fan_flags_fd26 = uVar12 & 0xfdff;
    }
  }
  uVar12 = DAT_00fdaa;
  if (((uVar12 & 0x4000) == 0) && (uVar12 = v_fan_flags_fd26, (uVar12 & 8) != 0)) {
    uVar12 = DAT_00fd96;
    if ((uVar12 & 4) == 0) {
      __atomic(1);
      uVar12 = CCM7;
      CCM7 = uVar12 & 0xf0ff;
      uVar12 = CC10IC;
      CC10IC = uVar12 & 0xffbf;
      uVar12 = P7;
      P7 = uVar12 | 0x40;
    }
    else {
      __atomic(1);
      uVar12 = CCM7;
      CCM7 = uVar12 & 0xf0ff;
      uVar12 = CC10IC;
      CC10IC = uVar12 & 0xffbf;
      uVar12 = P7;
      P7 = uVar12 | 0x40;
    }
  }
  uVar12 = v_eng_state_flags;
  if ((((uVar12 & 0x100) == 0) && (uVar12 = v_eng_state_flags, (uVar12 & 0x200) == 0)) ||
     (uVar12 = v_fan_flags_fd26, (uVar12 & 0x200) != 0)) {
    uVar12 = v_fan_flags_fd26;
    if ((uVar12 & 0x200) == 0) {
      bVar9 = v_fan_dem_tcm;
      v_fan_dem_max = bVar9;
      bVar8 = v_fan_dem_ect;
      if (bVar9 < bVar8) {
        uVar6 = v_fan_dem_ect;
        v_fan_dem_max = uVar6;
      }
      bVar9 = v_fan_dem_max;
      bVar8 = v_fan_dem_ac;
      if (bVar9 < bVar8) {
        uVar6 = v_fan_dem_ac;
        v_fan_dem_max = uVar6;
      }
      bVar8 = v_fan_dem_soak;
      bVar8 = bVar8 >> 2;
      bVar9 = v_fan_dem_max;
      bVar2 = v_fan_dem_max;
      if (bVar8 != bVar2 && bVar9 <= bVar8) {
        v_fan_dem_max = bVar8;
      }
      bVar9 = v_fan_dem_max;
      bVar8 = v_fan_dem_exercise;
      if (bVar9 < bVar8) {
        uVar6 = v_fan_dem_exercise;
        v_fan_dem_max = uVar6;
      }
      uVar6 = lib_map1d_u8_x8(0x5d5a,0);
      uVar12 = v_fan_flags_fd26;
      if ((uVar12 & 8) == 0) {
        uVar5 = v_fan_dem_max;
        uVar6 = lib_max_u16(uVar5,uVar6);
        v_fan_dem_max = uVar6;
      }
      uVar6 = v_vss_kmh;
      bVar9 = lib_map1d_u8_x8(0x5d5a,uVar6);
      sVar13 = lib_sub_u16_sat_s16(bVar9,DAT_0f1a28);
      bVar8 = v_fan_dem_max;
      if ((short)(ushort)bVar8 < sVar13) {
        uVar12 = v_fan_flags_fd26;
        v_fan_flags_fd26 = uVar12 | 0x400;
      }
      else {
        bVar8 = v_fan_dem_max;
        if (bVar9 <= bVar8) {
          uVar12 = v_fan_flags_fd26;
          v_fan_flags_fd26 = uVar12 & 0xfbff;
        }
      }
      uVar12 = v_fan_flags_fd26;
      if ((uVar12 & 0x400) != 0) {
        v_fan_dem_max = 0;
      }
    }
    else {
      uVar6 = v_fan_dem_afterrun;
      v_fan_dem_max = uVar6;
    }
  }
  else {
    v_fan_dem_max = 0;
  }
  if (DAT_0f2262 == '\0') {
    uVar12 = DAT_00cab0;
    if ((uVar12 & 0x80) == 0) {
      uVar6 = DAT_00e0d4;
      bVar8 = lib_add_sat_u8(uVar6,DAT_0f1a20 / 10);
      DAT_00e0d6 = bVar8;
      if (0x7f < bVar8) {
        DAT_00e0d6 = 0x7f;
      }
      uVar6 = DAT_00e0d4;
      uVar6 = lib_sub_sat_u8(uVar6,DAT_0f1a24 / 10);
      DAT_00e0d7 = uVar6;
      bVar8 = v_fan_dem_max;
      bVar9 = DAT_00e0d6;
      if ((ushort)bVar8 * 4 < (ushort)bVar9) {
        bVar9 = DAT_00e0d7;
        if ((ushort)bVar9 < (ushort)bVar8 * 4) {
          cVar7 = v_fan_dem_max;
          DAT_00e0d8 = cVar7 << 2;
        }
        else {
          uVar6 = DAT_00e0d7;
          DAT_00e0d8 = uVar6;
        }
      }
      else {
        uVar6 = DAT_00e0d6;
        DAT_00e0d8 = uVar6;
      }
      uVar6 = DAT_00e0d4;
      uVar5 = DAT_00e0d8;
      uVar6 = lib_lerp_u16(uVar6,uVar5,(ushort)DAT_0f1a23 << 8);
      DAT_00e0d4 = uVar6;
    }
    else {
      uVar12 = DAT_00cae0;
      DAT_00e0d4 = (char)(uVar12 >> 1);
    }
  }
  else {
    DAT_00e0d4 = DAT_0f1a27;
  }
  bVar8 = DAT_00e0d4;
  v_fan_stage_cmd = bVar8 >> 2;
  if ((bVar8 >> 2 < 0x1f) && (bVar8 = DAT_00e0d4, (bVar8 & 3) == 3)) {
    cVar7 = v_fan_stage_cmd;
    v_fan_stage_cmd = cVar7 + '\x01';
  }
  uVar6 = 0;
  if (((c_fan_hw_mode == '\0') && (uVar12 = v_diag_hist_flags, (uVar12 & 1) != 0)) ||
     (c_fan_hw_mode == '\x03')) {
    uVar12 = DAT_00fd96;
    DAT_00fd96 = uVar12 & 0xfffb;
  }
  else {
    uVar12 = DAT_00fd96;
    DAT_00fd96 = uVar12 | 4;
  }
  cVar7 = v_fan_stage_cmd;
  if ((cVar7 == '\0') || (cVar7 = DAT_00e0da, cVar7 != '\0')) {
    uVar12 = v_fan_flags_fd26;
    v_fan_flags_fd26 = uVar12 & 0xfffb;
    DAT_00e0db = 0;
    v_fan_duty_ramp = 0;
  }
  else {
    uVar12 = v_fan_flags_fd26;
    if ((uVar12 & 4) == 0) {
      v_fan_duty_ramp = c_fan_softstart_init;
      DAT_00e0d9 = DAT_0f1e51;
      v_fan_pwm_freq = 1000;
    }
    uVar12 = v_fan_flags_fd26;
    v_fan_flags_fd26 = uVar12 | 4;
    uVar6 = v_fan_stage_cmd;
    uVar6 = lib_map1d_u8_x8(0x5d62,uVar6);
    DAT_00e0db = uVar6;
    cVar7 = DAT_00e0d9;
    if (cVar7 == '\0') {
      v_fan_pwm_freq = 0x6e;
      bVar8 = v_fan_duty_ramp;
      bVar9 = DAT_00e0db;
      bVar2 = DAT_00e0db;
      if (bVar8 == bVar2 || bVar8 < bVar9) {
        bVar9 = DAT_00e0db;
        bVar8 = v_fan_duty_ramp;
        if ((short)(ushort)c_fan_slew_up < (short)((ushort)bVar9 - (ushort)bVar8)) {
          uVar6 = v_fan_duty_ramp;
          lib_add_sat_u8(uVar6,c_fan_slew_up);
          v_fan_duty_ramp = extraout_RL4_01;
          uVar6 = extraout_RH4_02;
        }
        else {
          uVar5 = DAT_00e0db;
          uVar6 = (undefined1)((ushort)bVar9 - (ushort)bVar8 >> 8);
          v_fan_duty_ramp = uVar5;
        }
      }
      else {
        bVar9 = DAT_00e0db;
        if ((short)(ushort)c_fan_slew_dn < (short)((ushort)bVar8 - (ushort)bVar9)) {
          uVar6 = v_fan_duty_ramp;
          lib_sub_sat_u8(uVar6,c_fan_slew_dn);
          v_fan_duty_ramp = extraout_RL4_00;
          uVar6 = extraout_RH4_01;
        }
        else {
          uVar5 = DAT_00e0db;
          uVar6 = (undefined1)((ushort)bVar8 - (ushort)bVar9 >> 8);
          v_fan_duty_ramp = uVar5;
        }
      }
    }
    else {
      DAT_00e0d9 = cVar7 + -1;
      uVar6 = v_fan_duty_ramp;
      lib_add_sat_u8(uVar6,DAT_0f1995);
      v_fan_duty_ramp = extraout_RL4;
      uVar6 = extraout_RH4_00;
    }
  }
  uVar12 = v_fan_evap_flags_fd28;
  if ((((uVar12 & 1) != 0) && (uVar12 = v_eng_state_flags, (uVar12 & 0x200) == 0)) &&
     (cVar7 = v_fan_duty_ramp, cVar7 != '\0')) {
    v_fan_duty_ramp = DAT_0f199b;
  }
  bVar8 = v_fan_duty_ramp;
  v_fan_pwm_duty = bVar8;
  if (bVar8 < DAT_0f199d) {
    v_fan_pwm_duty = DAT_0f199d;
  }
  else {
    bVar8 = v_fan_pwm_duty;
    if (c_fan_duty_max < bVar8) {
      v_fan_pwm_duty = c_fan_duty_max;
    }
  }
  uVar12 = DAT_00fd96;
  if ((uVar12 & 4) == 0) {
    uVar12 = v_fan_pwm_freq;
    DAT_00f7b0 = uVar12;
    DAT_00f7b2 = 0;
    uVar4 = DAT_00f7b4;
    sVar13 = DAT_00f7b6;
    if (-sVar13 == (ushort)(uVar12 < uVar4) && uVar12 == uVar4) {
      uVar12 = v_cc30_pwm_per;
      bVar8 = v_fan_pwm_duty;
      iVar1 = (uint)uVar12 * (uint)bVar8 * 0x100;
      uVar11 = (undefined2)iVar1;
      DAT_00f7ba = (short)((uint)iVar1 >> 0x10);
    }
    else {
      uVar12 = DAT_00f7b0;
      uVar4 = DAT_00f7b2;
      if ((uVar4 - 5 != (ushort)(uVar12 < 0xb8d8) || uVar12 != 0xb8d8) &&
          (4 < uVar4 && (uVar4 != 5 || uVar12 >= 0xb8d8))) {
        DAT_00f7b0 = 0xb8d8;
        DAT_00f7b2 = 5;
      }
      uVar12 = DAT_00f7b0;
      sVar13 = DAT_00f7b2;
      if (sVar13 == 0 && uVar12 < 6) {
        DAT_00f7b0 = 6;
        DAT_00f7b2 = 0;
      }
      uVar12 = DAT_00fd94;
      DAT_00fd94 = uVar12 | 0x8000;
      uVar12 = DAT_00f7b0;
      uVar12 = (short)(0x5b8d8 / (uint)uVar12) - 1;
      v_cc30_pwm_per = uVar12;
      bVar8 = v_fan_pwm_duty;
      DAT_00f7ba = (short)((uint)uVar12 * (uint)bVar8 * 0x100 >> 0x10);
      uVar12 = DAT_00fd94;
      DAT_00fd94 = uVar12 & 0x7fff;
      uVar11 = DAT_00f7b0;
      uVar10 = DAT_00f7b2;
      DAT_00f7b4 = uVar11;
      DAT_00f7b6 = uVar10;
    }
  }
  else {
    bVar8 = v_fan_duty_ramp;
    uVar11 = CONCAT11(uVar6,bVar8);
    if (bVar8 < c_fan_relay_on_thr) {
      uVar11 = lib_sub_sat_u8(c_fan_relay_on_thr,DAT_0f1993);
      bVar8 = v_fan_duty_ramp;
      bVar9 = v_fan_duty_ramp;
      if ((byte)uVar11 != bVar9 && bVar8 <= (byte)uVar11) {
        uVar12 = v_fan_flags_fd26;
        v_fan_flags_fd26 = uVar12 & 0xffbf;
      }
    }
    else {
      uVar12 = v_fan_flags_fd26;
      if ((uVar12 & 0x40) == 0) {
        uVar12 = v_fan_flags_fd26;
        v_fan_flags_fd26 = uVar12 | 0x40;
        uVar11 = 1;
        DAT_00f7f8 = 1;
      }
    }
  }
  return uVar11;
}


/* ---- disassembly ----
0a7b84  mov [-r0],r9
0a7b86  mov [-r0],r8
0a7b88  mov [-r0],r7
0a7b8a  mov [-r0],r6
0a7b8c  jnb 0xfdaa.0xe,0x0a7bb8
0a7b90  jb 0xfd26.0xb,0x0a7bb8
0a7b94  mov r4,0xc946
0a7b98  jnb r4.0x0,0x0a7bb8
0a7b9c  mov r12,0xc2b4
0a7ba0  mov r13,0xc962
0a7ba4  calls 0x09854e
0a7ba8  mov r12,r4
0a7baa  mov r13,0x1e5c
0a7bae  calls 0x0989c6
0a7bb2  mov 0xc2b4,r4
0a7bb6  bset 0xfd26.0xb
0a7bb8  LAB_0a7bb8: movb RL4,0xe105
0a7bbc  cmpb RL4,0x1f62
0a7bc0  jmpr cc_NC,0x0a7bd8
0a7bc2  movbz r12,0xe0c9
0a7bc6  mov r13,#0x0
0a7bc8  movbz r14,0x199f
0a7bcc  shl r14,#0x8
0a7bce  calls 0x098580
0a7bd2  movb 0xe0c9,RL4
0a7bd6  jmpr cc_UC,0x0a7bfa
0a7bd8  LAB_0a7bd8: movbz r12,0xe105
0a7bdc  movbz r13,0x1f62
0a7be0  calls 0x099064
0a7be4  movb RL7,RL4
0a7be6  movbz r12,0xe0c9
0a7bea  movbz r13,RL7
0a7bec  movbz r14,0x199e
0a7bf0  shl r14,#0x8
0a7bf2  calls 0x098580
0a7bf6  movb 0xe0c9,RL4
0a7bfa  LAB_0a7bfa: movbz r9,0xe30e
0a7bfe  movbz r4,0x19a2
0a7c02  sub r9,r4
0a7c04  movbz r4,0xe0c9
0a7c08  sub r9,r4
0a7c0a  cmp r9,#0xff80
0a7c0e  jmpr cc_SGE,0x0a7c1a
0a7c10  movb RL4,#0x80
0a7c14  movb 0xe0c8,RL4
0a7c18  jmpr cc_UC,0x0a7c30
0a7c1a  LAB_0a7c1a: cmp r9,#0x7f
0a7c1e  jmpr cc_SLE,0x0a7c2a
0a7c20  movb RL4,#0x7f
0a7c24  movb 0xe0c8,RL4
0a7c28  jmpr cc_UC,0x0a7c30
0a7c2a  LAB_0a7c2a: mov r4,r9
0a7c2c  movb 0xe0c8,RL4
0a7c30  LAB_0a7c30: mov r12,0xc978
0a7c34  mov r13,0xd280
0a7c38  movbz r14,0x19a0
0a7c3c  shl r14,#0x8
0a7c3e  calls 0x098580
0a7c42  mov 0xc978,r4
0a7c46  mov r12,0xd280
0a7c4a  mov r13,r4
0a7c4c  calls 0x098ffa
0a7c50  mov 0xc97a,r4
0a7c54  movbs r5,0xe0c8
0a7c58  mov r12,r5
0a7c5a  shl r12,#0x2
0a7c5c  sub r12,r5
0a7c5e  movbz r13,0x1a1d
0a7c62  calls 0x098bfa
0a7c66  mov r2,r5
0a7c68  shr r4,#0xb
0a7c6a  ashr r5,#0xb
0a7c6c  shl r2,#0x5
0a7c6e  or r4,r2
0a7c70  movbs r13,RL4
0a7c72  movbs r12,0xe0cb
0a7c76  calls 0x0984c2
0a7c7a  movb 0xe0ca,RL4
0a7c7e  cmpb RL4,0x1a1e
0a7c82  jmpr cc_SLT,0x0a7c8e
0a7c84  movb RL5,0x1a1e
0a7c88  movb 0xe0cb,RL5
0a7c8c  jmpr cc_UC,0x0a7caa
0a7c8e  LAB_0a7c8e: movb RL4,0xe0ca
0a7c92  cmpb RL4,0x1a1f
0a7c96  jmpr cc_SGT,0x0a7ca2
0a7c98  movb RL5,0x1a1f
0a7c9c  movb 0xe0cb,RL5
0a7ca0  jmpr cc_UC,0x0a7caa
0a7ca2  LAB_0a7ca2: movb RL4,0xe0ca
0a7ca6  movb 0xe0cb,RL4
0a7caa  LAB_0a7caa: jnb 0xfd72.0x8,0x0a7cb8
0a7cae  movb RL4,#0x1f
0a7cb2  movb 0xe0c7,RL4
0a7cb6  jmpr cc_UC,0x0a7d32
0a7cb8  LAB_0a7cb8: movb RL4,0xe30e
0a7cbc  cmpb RL4,0x19a1
0a7cc0  jmpr cc_NC,0x0a7cc8
0a7cc2  movb 0xe0cc,0xff1c
0a7cc6  jmpr cc_UC,0x0a7ce0
0a7cc8  LAB_0a7cc8: mov r12,#0x5d3e
0a7ccc  mov r13,0xc97a
0a7cd0  add r13,#0x8000
0a7cd4  calls 0x098116
0a7cd8  subb RL4,#0x80
0a7cdc  movb 0xe0cc,RL4
0a7ce0  LAB_0a7ce0: mov r12,#0x5d46
0a7ce4  movb RL4,0xe0c8
0a7ce8  addb RL4,#0x80
0a7cec  movbz r13,RL4
0a7cee  calls 0x0979ca
0a7cf2  movbz r9,RL4
0a7cf4  movbs r4,0xe0cc
0a7cf8  add r9,r4
0a7cfa  movbs r4,0xe0cb
0a7cfe  add r9,r4
0a7d00  sub r9,#0x80
0a7d04  mov r1,r9
0a7d06  ashr r1,#0x2
0a7d08  movbz r4,0x1a26
0a7d0c  cmp r1,r4
0a7d0e  jmpr cc_SGT,0x0a7d1a
0a7d10  movb RL4,0x1a26
0a7d14  movb 0xe0c7,RL4
0a7d18  jmpr cc_UC,0x0a7d32
0a7d1a  LAB_0a7d1a: movbz r4,0x1a25
0a7d1e  cmp r1,r4
0a7d20  jmpr cc_SLT,0x0a7d2c
0a7d22  movb RL4,0x1a25
0a7d26  movb 0xe0c7,RL4
0a7d2a  jmpr cc_UC,0x0a7d32
0a7d2c  LAB_0a7d2c: mov r4,r1
0a7d2e  movb 0xe0c7,RL4
0a7d32  LAB_0a7d32: jnb 0xfd30.0x8,0x0a7d40
0a7d36  movb RL4,0xc284
0a7d3a  movb 0xe0d2,RL4
0a7d3e  jmpr cc_UC,0x0a7d56
0a7d40  LAB_0a7d40: jnb 0xfd72.0x8,0x0a7d4e
0a7d44  movb RL4,0x1f42
0a7d48  movb 0xe0d2,RL4
0a7d4c  jmpr cc_UC,0x0a7d56
0a7d4e  LAB_0a7d4e: movb RL4,0xe30e
0a7d52  movb 0xe0d2,RL4
0a7d56  LAB_0a7d56: mov r12,#0x5d4e
0a7d5a  mov r13,0xc97e
0a7d5e  movbz r14,0xe0d2
0a7d62  calls 0x097f66
0a7d66  movb 0xe0d1,RL4
0a7d6a  jnb 0xfd30.0x8,0x0a7d72
0a7d6e  jmpa cc_UC,0x0a7e7c
0a7d72  LAB_0a7d72: movb RL5,0xe311
0a7d76  cmpb RL5,0x1a29
0a7d7a  jmpr cc_ULE,0x0a7da4
0a7d7c  movbz r12,RL5
0a7d7e  movbz r13,0xe02f
0a7d82  calls 0x098ffa
0a7d86  add r4,#0x40
0a7d8a  movbz r5,0x1a1c
0a7d8e  cmp r4,r5
0a7d90  jmpr cc_SLE,0x0a7da4
0a7d92  movb RL4,0xe39e
0a7d96  cmpb RL4,0x1a2d
0a7d9a  jmpr cc_NC,0x0a7da4
0a7d9c  jb 0xfd78.0x1,0x0a7da4
0a7da0  bset 0xfd26.0xd
0a7da2  jmpr cc_UC,0x0a7da6
0a7da4  LAB_0a7da4: bclr 0xfd26.0xd
0a7da6  LAB_0a7da6: movbz r9,0xe311
0a7daa  movbz r4,0xe02f
0a7dae  sub r9,r4
0a7db0  movbz r4,0x1a2c
0a7db4  sub r9,r4
0a7db6  add r9,#0x40
0a7dba  cmp r9,#0xff80
0a7dbe  jmpr cc_SGE,0x0a7dca
0a7dc0  movb RL4,#0x80
0a7dc4  movb 0xe0e0,RL4
0a7dc8  jmpr cc_UC,0x0a7de0
0a7dca  LAB_0a7dca: cmp r9,#0x7f
0a7dce  jmpr cc_SLE,0x0a7dda
0a7dd0  movb RL4,#0x7f
0a7dd4  movb 0xe0e0,RL4
0a7dd8  jmpr cc_UC,0x0a7de0
0a7dda  LAB_0a7dda: mov r4,r9
0a7ddc  movb 0xe0e0,RL4
0a7de0  LAB_0a7de0: movbz r12,0xe0de
0a7de4  movbz r13,0x1a2a
0a7de8  calls 0x099064
0a7dec  movb RL7,RL4
0a7dee  jb 0xfd26.0xd,0x0a7e02
0a7df2  cmpb RL7,#0x0
0a7df4  jmpr cc_ULE,0x0a7dfc
0a7df6  movb 0xe0de,RL7
0a7dfa  jmpr cc_UC,0x0a7e7c
0a7dfc  LAB_0a7dfc: movb 0xe0de,0xff1c
0a7e00  jmpr cc_UC,0x0a7e7c
0a7e02  LAB_0a7e02: mov r12,#0x5d7a
0a7e06  movb RL4,0xe0e0
0a7e0a  addb RL4,#0x80
0a7e0e  movbz r13,RL4
0a7e10  calls 0x0979ca
0a7e14  cmpb RL4,#0x7f
0a7e18  jmpr cc_ULE,0x0a7e36
0a7e1a  mov r12,#0x5d7a
0a7e1e  movb RL4,0xe0e0
0a7e22  addb RL4,#0x80
0a7e26  movbz r13,RL4
0a7e28  calls 0x0979ca
0a7e2c  subb RL4,#0x80
0a7e30  movb 0xe0df,RL4
0a7e34  jmpr cc_UC,0x0a7e3a
0a7e36  LAB_0a7e36: movb 0xe0df,0xff1c
0a7e3a  LAB_0a7e3a: movb RL4,0xe0de
0a7e3e  cmpb RL4,0xe0df
0a7e42  jmpr cc_ULE,0x0a7e5a
0a7e44  cmpb RL7,0xe0df
0a7e48  jmpr cc_NC,0x0a7e54
0a7e4a  movb RL5,0xe0df
0a7e4e  movb 0xe0de,RL5
0a7e52  jmpr cc_UC,0x0a7e7c
0a7e54  LAB_0a7e54: movb 0xe0de,RL7
0a7e58  jmpr cc_UC,0x0a7e7c
0a7e5a  LAB_0a7e5a: movbz r12,0xe0de
0a7e5e  movbz r13,0x1a2b
0a7e62  calls 0x09853e
0a7e66  movb RL6,RL4
0a7e68  cmpb RL6,0xe0df
0a7e6c  jmpr cc_NC,0x0a7e74
0a7e6e  movb 0xe0de,RL6
0a7e72  jmpr cc_UC,0x0a7e7c
0a7e74  LAB_0a7e74: movb RL4,0xe0df
0a7e78  movb 0xe0de,RL4
0a7e7c  LAB_0a7e7c: mov r4,0xc946
0a7e80  jnb r4.0xe,0x0a7e90
0a7e84  bset 0xfd26.0x8
0a7e86  mov r5,0x1904
0a7e8a  mov 0xc97c,r5
0a7e8e  jmpr cc_UC,0x0a7ea2
0a7e90  LAB_0a7e90: mov r4,0xc97c
0a7e94  cmp r4,#0x0
0a7e96  jmpr cc_EQ,0x0a7ea0
0a7e98  sub r4,#0x1
0a7e9a  mov 0xc97c,r4
0a7e9e  jmpr cc_UC,0x0a7ea2
0a7ea0  LAB_0a7ea0: bclr 0xfd26.0x8
0a7ea2  LAB_0a7ea2: jnb 0xfd26.0x8,0x0a7f4c
0a7ea6  movb RL4,0x2225
0a7eaa  cmpb RL4,#0x0
0a7eac  jmpr cc_NE,0x0a7ece
0a7eae  jnb 0xfd18.0x8,0x0a7ec4
0a7eb2  mov r4,0xc946
0a7eb6  jnb r4.0xe,0x0a7ec4
0a7eba  movb RL4,#0x1f
0a7ebe  movb 0xe0cd,RL4
0a7ec2  jmpr cc_UC,0x0a7f50
0a7ec4  LAB_0a7ec4: movb RL4,0x1a21
0a7ec8  movb 0xe0cd,RL4
0a7ecc  jmpr cc_UC,0x0a7f50
0a7ece  LAB_0a7ece: movb RL4,0xe01b
0a7ed2  cmpb RL4,0x17b6
0a7ed6  jmpr cc_ULE,0x0a7eea
0a7ed8  mov r4,0xc946
0a7edc  jnb r4.0xe,0x0a7eea
0a7ee0  movb RL4,#0x1f
0a7ee4  movb 0xe0cd,RL4
0a7ee8  jmpr cc_UC,0x0a7f50
0a7eea  LAB_0a7eea: mov r12,0xc982
0a7eee  movbz r13,0xe01b
0a7ef2  shl r13,#0x4
0a7ef4  movbz r14,0x17b5
0a7ef8  shl r14,#0x8
0a7efa  calls 0x098580
0a7efe  mov 0xc982,r4
0a7f02  movbz r12,0xe01b
0a7f06  mov r13,r4
0a7f08  shr r13,#0x4
0a7f0a  calls 0x099064
0a7f0e  movb 0xe0dd,RL4
0a7f12  mov r12,#0x5d6a
0a7f16  mov r13,0xc982
0a7f1a  calls 0x098116
0a7f1e  movb RL7,RL4
0a7f20  mov r12,#0x5d72
0a7f24  movbz r13,0xe0dd
0a7f28  calls 0x0979ca
0a7f2c  movbz r13,RL4
0a7f2e  movbz r12,RL7
0a7f30  calls 0x09853e
0a7f34  movb RL7,RL4
0a7f36  cmpb RL7,#0x1f
0a7f3a  jmpr cc_ULE,0x0a7f46
0a7f3c  movb RL4,#0x1f
0a7f40  movb 0xe0cd,RL4
0a7f44  jmpr cc_UC,0x0a7f50
0a7f46  LAB_0a7f46: movb 0xe0cd,RL7
0a7f4a  jmpr cc_UC,0x0a7f50
0a7f4c  LAB_0a7f4c: movb 0xe0cd,0xff1c
0a7f50  LAB_0a7f50: jnb 0xfdf4.0x3,0x0a7f7e
0a7f54  movbz r12,0xe0a5
0a7f58  mov r13,#0x1f
0a7f5c  mov r14,#0x64
0a7f60  calls 0x098794
0a7f64  mov r8,r4
0a7f66  cmp r8,#0x1f
0a7f6a  jmpr cc_C,0x0a7f76
0a7f6c  movb RL4,#0x1f
0a7f70  movb 0xe0ce,RL4
0a7f74  jmpr cc_UC,0x0a7f82
0a7f76  LAB_0a7f76: mov r4,r8
0a7f78  movb 0xe0ce,RL4
0a7f7c  jmpr cc_UC,0x0a7f82
0a7f7e  LAB_0a7f7e: movb 0xe0ce,0xff1c
0a7f82  LAB_0a7f82: movbz r8,0xe0d1
0a7f86  jb 0xfd30.0x8,0x0a7f98
0a7f8a  jb 0xfd30.0x9,0x0a7f98
0a7f8e  cmp r8,#0x0
0a7f90  bmovn 0xff10.0x6,0xff10.0x3
0a7f94  bmovn 0xfd26.0x3,0xff10.0x6
0a7f98  LAB_0a7f98: jnb 0xfd30.0x8,0x0a7ff0
0a7f9c  jnb 0xfd26.0x3,0x0a7fac
0a7fa0  mov 0xc97e,0xff1c
0a7fa4  movb 0xe0d0,0xff1c
0a7fa8  bclr 0xfd26.0x9
0a7faa  jmpr cc_UC,0x0a7ff0
0a7fac  LAB_0a7fac: cmp r8,#0x0
0a7fae  jmpr cc_NE,0x0a7fb6
0a7fb0  jmpr cc_UC,0x0a7fb2
0a7fb2  LAB_0a7fb2: bset 0xff10.0x6
0a7fb4  jmpr cc_UC,0x0a7fb8
0a7fb6  LAB_0a7fb6: bclr 0xff10.0x6
0a7fb8  LAB_0a7fb8: jb 0xff10.0x6,0x0a7fce
0a7fbc  mov r4,0xc97e
0a7fc0  cmp r4,0x1e5e
0a7fc4  jmpr cc_UGT,0x0a7fce
0a7fc6  jb 0xfd28.0x0,0x0a7fce
0a7fca  jnb 0xfd2e.0xa,0x0a7fd8
0a7fce  LAB_0a7fce: movb 0xe0d0,0xff1c
0a7fd2  bclr 0xfd26.0x9
0a7fd4  bset 0xfd26.0x3
0a7fd6  jmpr cc_UC,0x0a7ff0
0a7fd8  LAB_0a7fd8: mov r4,r8
0a7fda  movb 0xe0d0,RL4
0a7fde  bset 0xfd26.0x9
0a7fe0  mov r4,0xc97e
0a7fe4  cmp r4,#0xffff
0a7fe8  jmpr cc_NC,0x0a7ff0
0a7fea  add r4,#0x1
0a7fec  mov 0xc97e,r4
0a7ff0  LAB_0a7ff0: jb 0xfdaa.0xe,0x0a8016
0a7ff4  jnb 0xfd26.0x3,0x0a8016
0a7ff8  jnb 0xfd96.0x2,0x0a800a
0a7ffc  atomic #0x1
0a7ffe  bfldh 0xff28,#0xf,#0x0
0a8002  extr #0x1
0a8004  bclr 0xff8c.0x6
0a8006  bset 0xffd0.0x6
0a8008  jmpr cc_UC,0x0a8016
0a800a  LAB_0a800a: atomic #0x1
0a800c  bfldh 0xff28,#0xf,#0x0
0a8010  extr #0x1
0a8012  bclr 0xff8c.0x6
0a8014  bset 0xffd0.0x6
0a8016  LAB_0a8016: jb 0xfd30.0x8,0x0a801e
0a801a  jnb 0xfd30.0x9,0x0a8028
0a801e  LAB_0a801e: jb 0xfd26.0x9,0x0a8028
0a8022  movb 0xe0d3,0xff1c
0a8026  jmpr cc_UC,0x0a80e2
0a8028  LAB_0a8028: jnb 0xfd26.0x9,0x0a8036
0a802c  movb RL4,0xe0d0
0a8030  movb 0xe0d3,RL4
0a8034  jmpr cc_UC,0x0a80e2
0a8036  LAB_0a8036: movb RL4,0xe0ce
0a803a  movb 0xe0d3,RL4
0a803e  cmpb RL4,0xe0c7
0a8042  jmpr cc_NC,0x0a804c
0a8044  movb RL5,0xe0c7
0a8048  movb 0xe0d3,RL5
0a804c  LAB_0a804c: movb RL4,0xe0d3
0a8050  cmpb RL4,0xe0cd
0a8054  jmpr cc_NC,0x0a805e
0a8056  movb RL5,0xe0cd
0a805a  movb 0xe0d3,RL5
0a805e  LAB_0a805e: movb RL4,0xe0d3
0a8062  cmpb RL4,#0x0
0a8064  jmpr cc_NC,0x0a806a
0a8066  movb 0xe0d3,0xff1c
0a806a  LAB_0a806a: movbz r4,0xe0de
0a806e  shr r4,#0x2
0a8070  movb RL7,RL4
0a8072  cmpb RL7,0xe0d3
0a8076  jmpr cc_ULE,0x0a807c
0a8078  movb 0xe0d3,RL7
0a807c  LAB_0a807c: movb RL4,0xe0d3
0a8080  cmpb RL4,0xe0cf
0a8084  jmpr cc_NC,0x0a808e
0a8086  movb RL5,0xe0cf
0a808a  movb 0xe0d3,RL5
0a808e  LAB_0a808e: mov r12,#0x5d5a
0a8092  mov r13,#0x0
0a8094  calls 0x0979ca
0a8098  movbz r8,RL4
0a809a  jb 0xfd26.0x3,0x0a80ac
0a809e  movbz r12,0xe0d3
0a80a2  mov r13,r8
0a80a4  calls 0x098a34
0a80a8  movb 0xe0d3,RL4
0a80ac  LAB_0a80ac: mov r12,#0x5d5a
0a80b0  movbz r13,0xe39e
0a80b4  calls 0x0979ca
0a80b8  movbz r8,RL4
0a80ba  mov r12,r8
0a80bc  movbz r13,0x1a28
0a80c0  calls 0x098ffa
0a80c4  movbz r5,0xe0d3
0a80c8  cmp r5,r4
0a80ca  jmpr cc_SGE,0x0a80d0
0a80cc  bset 0xfd26.0xa
0a80ce  jmpr cc_UC,0x0a80da
0a80d0  LAB_0a80d0: movbz r4,0xe0d3
0a80d4  cmp r4,r8
0a80d6  jmpr cc_C,0x0a80da
0a80d8  bclr 0xfd26.0xa
0a80da  LAB_0a80da: jnb 0xfd26.0xa,0x0a80e2
0a80de  movb 0xe0d3,0xff1c
0a80e2  LAB_0a80e2: movb RL4,0x2262
0a80e6  cmpb RL4,#0x0
0a80e8  jmpr cc_EQ,0x0a80f4
0a80ea  movb RL5,0x1a27
0a80ee  movb 0xe0d4,RL5
0a80f2  jmpr cc_UC,0x0a819e
0a80f4  LAB_0a80f4: mov r4,0xcab0
0a80f8  jnb r4.0x7,0x0a810a
0a80fc  mov r8,0xcae0
0a8100  shr r8,#0x1
0a8102  mov r4,r8
0a8104  movb 0xe0d4,RL4
0a8108  jmpr cc_UC,0x0a819e
0a810a  LAB_0a810a: movbz r12,0xe0d4
0a810e  movbz r4,0x1a20
0a8112  mov r5,#0xa
0a8114  mov 0xfe0e,r4
0a8118  divu r5
0a811a  mov r4,0xfe0e
0a811e  mov r13,r4
0a8120  calls 0x09853e
0a8124  movb 0xe0d6,RL4
0a8128  cmpb RL4,#0x7f
0a812c  jmpr cc_ULE,0x0a8136
0a812e  movb RL5,#0x7f
0a8132  movb 0xe0d6,RL5
0a8136  LAB_0a8136: movbz r12,0xe0d4
0a813a  movbz r4,0x1a24
0a813e  mov r5,#0xa
0a8140  mov 0xfe0e,r4
0a8144  divu r5
0a8146  mov r4,0xfe0e
0a814a  mov r13,r4
0a814c  calls 0x099064
0a8150  movb 0xe0d7,RL4
0a8154  movbz r1,0xe0d3
0a8158  shl r1,#0x2
0a815a  movbz r4,0xe0d6
0a815e  cmp r1,r4
0a8160  jmpr cc_SLT,0x0a816c
0a8162  movb RL4,0xe0d6
0a8166  movb 0xe0d8,RL4
0a816a  jmpr cc_UC,0x0a8188
0a816c  LAB_0a816c: movbz r4,0xe0d7
0a8170  cmp r1,r4
0a8172  jmpr cc_SGT,0x0a817e
0a8174  movb RL4,0xe0d7
0a8178  movb 0xe0d8,RL4
0a817c  jmpr cc_UC,0x0a8188
0a817e  LAB_0a817e: movbz r4,0xe0d3
0a8182  shl r4,#0x2
0a8184  movb 0xe0d8,RL4
0a8188  LAB_0a8188: movbz r12,0xe0d4
0a818c  movbz r13,0xe0d8
0a8190  movbz r14,0x1a23
0a8194  shl r14,#0x8
0a8196  calls 0x098580
0a819a  movb 0xe0d4,RL4
0a819e  LAB_0a819e: movbz r4,0xe0d4
0a81a2  shr r4,#0x2
0a81a4  movb 0xe0d5,RL4
0a81a8  cmpb RL4,#0x1e
0a81ac  jmpr cc_UGT,0x0a81bc
0a81ae  movbz r4,0xe0d4
0a81b2  and r4,#0x3
0a81b4  cmp r4,#0x3
0a81b6  jmpr cc_NE,0x0a81bc
0a81b8  subb 0xe0d5,0xff1e
0a81bc  LAB_0a81bc: movb RL4,0x1992
0a81c0  cmpb RL4,#0x0
0a81c2  jmpr cc_NE,0x0a81c8
0a81c4  jb 0xfdf2.0x0,0x0a81d0
0a81c8  LAB_0a81c8: movb RL4,0x1992
0a81cc  cmpb RL4,#0x3
0a81ce  jmpr cc_NE,0x0a81d4
0a81d0  LAB_0a81d0: bclr 0xfd96.0x2
0a81d2  jmpr cc_UC,0x0a81d6
0a81d4  LAB_0a81d4: bset 0xfd96.0x2
0a81d6  LAB_0a81d6: movb RL4,0xe0d5
0a81da  cmpb RL4,#0x0
0a81dc  jmpr cc_EQ,0x0a82a0
0a81de  movb RL5,0xe0da
0a81e2  cmpb RL5,#0x0
0a81e4  jmpr cc_NE,0x0a82a0
0a81e6  jb 0xfd26.0x2,0x0a8202
0a81ea  movb RL3,0x1998
0a81ee  movb 0xe0c6,RL3
0a81f2  movb RL2,0x1e51
0a81f6  movb 0xe0d9,RL2
0a81fa  mov r4,#0x3e8
0a81fe  mov 0xc980,r4
0a8202  LAB_0a8202: bset 0xfd26.0x2
0a8204  mov r12,#0x5d62
0a8208  movbz r13,0xe0d5
0a820c  calls 0x0979ca
0a8210  movb 0xe0db,RL4
0a8214  movb RL5,0xe0d9
0a8218  cmpb RL5,#0x0
0a821a  jmpr cc_EQ,0x0a8234
0a821c  subb RL5,#0x1
0a821e  movb 0xe0d9,RL5
0a8222  movbz r12,0xe0c6
0a8226  movbz r13,0x1995
0a822a  calls 0x09853e
0a822e  movb 0xe0c6,RL4
0a8232  jmpr cc_UC,0x0a82aa
0a8234  LAB_0a8234: mov r4,#0x6e
0a8238  mov 0xc980,r4
0a823c  movb RL4,0xe0c6
0a8240  cmpb RL4,0xe0db
0a8244  jmpr cc_ULE,0x0a8272
0a8246  movbz r4,RL4
0a8248  movbz r5,0xe0db
0a824c  sub r4,r5
0a824e  movbz r5,0x1999
0a8252  cmp r4,r5
0a8254  jmpr cc_SLE,0x0a8268
0a8256  movbz r12,0xe0c6
0a825a  movbz r13,0x1999
0a825e  calls 0x099064
0a8262  movb 0xe0c6,RL4
0a8266  jmpr cc_UC,0x0a82aa
0a8268  LAB_0a8268: movb RL4,0xe0db
0a826c  movb 0xe0c6,RL4
0a8270  jmpr cc_UC,0x0a82aa
0a8272  LAB_0a8272: movbz r4,0xe0db
0a8276  movbz r5,0xe0c6
0a827a  sub r4,r5
0a827c  movbz r5,0x199a
0a8280  cmp r4,r5
0a8282  jmpr cc_SLE,0x0a8296
0a8284  movbz r12,0xe0c6
0a8288  movbz r13,0x199a
0a828c  calls 0x09853e
0a8290  movb 0xe0c6,RL4
0a8294  jmpr cc_UC,0x0a82aa
0a8296  LAB_0a8296: movb RL4,0xe0db
0a829a  movb 0xe0c6,RL4
0a829e  jmpr cc_UC,0x0a82aa
0a82a0  LAB_0a82a0: bclr 0xfd26.0x2
0a82a2  movb 0xe0db,0xff1c
0a82a6  movb 0xe0c6,0xff1c
0a82aa  LAB_0a82aa: jnb 0xfd28.0x0,0x0a82c2
0a82ae  jb 0xfd30.0x9,0x0a82c2
0a82b2  movb RL4,0xe0c6
0a82b6  cmpb RL4,#0x0
0a82b8  jmpr cc_EQ,0x0a82c2
0a82ba  movb RL5,0x199b
0a82be  movb 0xe0c6,RL5
0a82c2  LAB_0a82c2: movb RL4,0xe0c6
0a82c6  movb 0xe0dc,RL4
0a82ca  cmpb RL4,0x199d
0a82ce  jmpr cc_NC,0x0a82da
0a82d0  movb RL5,0x199d
0a82d4  movb 0xe0dc,RL5
0a82d8  jmpr cc_UC,0x0a82ec
0a82da  LAB_0a82da: movb RL4,0xe0dc
0a82de  cmpb RL4,0x199c
0a82e2  jmpr cc_ULE,0x0a82ec
0a82e4  movb RL5,0x199c
0a82e8  movb 0xe0dc,RL5
0a82ec  LAB_0a82ec: jnb 0xfd96.0x2,0x0a831e
0a82f0  movb RL4,0xe0c6
0a82f4  cmpb RL4,0x1994
0a82f8  jmpr cc_C,0x0a8308
0a82fa  jb 0xfd26.0x6,0x0a83ca
0a82fe  bset 0xfd26.0x6
0a8300  mov r4,#0x1
0a8302  mov 0xf7f8,r4
0a8306  jmpr cc_UC,0x0a83ca
0a8308  LAB_0a8308: movbz r12,0x1994
0a830c  movbz r13,0x1993
0a8310  calls 0x099064
0a8314  cmpb RL4,0xe0c6
0a8318  jmpr cc_ULE,0x0a83ca
0a831a  bclr 0xfd26.0x6
0a831c  jmpr cc_UC,0x0a83ca
0a831e  LAB_0a831e: mov r4,0xc980
0a8322  mov r5,#0x0
0a8324  mov 0xf7b0,r4
0a8328  mov 0xf7b2,r5
0a832c  sub r4,0xf7b4
0a8330  subc r5,0xf7b6
0a8334  jmpr cc_EQ,0x0a83b2
0a8336  mov r4,0xf7b0
0a833a  mov r5,0xf7b2
0a833e  sub r4,#0xb8d8
0a8342  subc r5,#0x5
0a8344  jmpr cc_ULE,0x0a8354
0a8346  mov r4,#0xb8d8
0a834a  mov r5,#0x5
0a834c  mov 0xf7b0,r4
0a8350  mov 0xf7b2,r5
0a8354  LAB_0a8354: mov r4,0xf7b0
0a8358  mov r5,0xf7b2
0a835c  sub r4,#0x6
0a835e  subc r5,#0x0
0a8360  jmpr cc_NC,0x0a836c
0a8362  mov r4,#0x6
0a8364  mov 0xf7b0,r4
0a8368  mov 0xf7b2,0xff1c
0a836c  LAB_0a836c: bset 0xfd94.0xf
0a836e  mov r4,0xf7b0
0a8372  mov 0xfe0c,#0x5
0a8376  mov 0xfe0e,#0xb8d8
0a837a  divlu r4
0a837c  mov r4,0xfe0e
0a8380  mov r5,0xfe0e
0a8384  sub r5,#0x1
0a8386  mov 0xf7b8,r5
0a838a  movbz r2,0xe0dc
0a838e  shl r2,#0x8
0a8390  mulu r5,r2
0a8392  mov r5,0xfe0c
0a8396  mov r4,0xfe0e
0a839a  mov 0xf7ba,0xfe0c
0a839e  bclr 0xfd94.0xf
0a83a0  mov r4,0xf7b0
0a83a4  mov r5,0xf7b2
0a83a8  mov 0xf7b4,r4
0a83ac  mov 0xf7b6,r5
0a83b0  jmpr cc_UC,0x0a83ca
0a83b2  LAB_0a83b2: mov r4,0xf7b8
0a83b6  movbz r2,0xe0dc
0a83ba  shl r2,#0x8
0a83bc  mulu r4,r2
0a83be  mov r5,0xfe0c
0a83c2  mov r4,0xfe0e
0a83c6  mov 0xf7ba,0xfe0c
0a83ca  LAB_0a83ca: mov r6,[r0+]
0a83cc  mov r7,[r0+]
0a83ce  mov r8,[r0+]
0a83d0  mov r9,[r0+]
0a83d2  rets
*/
