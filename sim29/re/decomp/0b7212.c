// idle_pi_ctrl_10ms @ 0b7212  (1956 bytes)

/* 10 ms task 0x11 (0d284a): idle speed PI controller reading five 12x8 u16 maps
   (0x92DDE/DF6/DEA/E02/E0E) over rpm_err x rpm_grad, gear/ECT/boost curves -> 0xCB44/46/22/24 */

void idle_pi_ctrl_10ms(void)

{
  short sVar1;
  byte bVar2;
  undefined1 uVar3;
  char cVar4;
  short sVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  short sVar9;
  ushort uVar10;
  ushort uVar11;
  short sVar12;
  undefined4 uVar13;
  
  idle_ctrl_enable_state();
  if (DAT_0f22c3 == '\0') {
    uVar11 = v_idle_flags;
    if ((((uVar11 & 0x1000) != 0) && (uVar11 = v_idle_flags, (uVar11 & 0x800) != 0)) &&
       (uVar11 = v_eng_run_time_100ms, DAT_0f1e76 < uVar11)) {
      uVar11 = v_idle_flags;
      v_idle_flags = uVar11 & 0xf7ff;
    }
    uVar11 = v_idle_flags;
    uVar10 = v_idle_flags;
    v_idle_flags = uVar10 & 0xfeff | ((uVar11 & 0x2000) >> 0xd) << 8;
    uVar11 = v_eng_state_flags;
    if ((((uVar11 & 0x400) == 0) || (uVar11 = v_idle_flags, (uVar11 & 0x800) == 0)) &&
       (((uVar11 = v_idle_flags, (uVar11 & 0x4000) == 0 ||
         (uVar11 = v_idle_flags, (uVar11 & 0x800) != 0)) ||
        (((DAT_0f224d != '\0' && (uVar11 = v_baro_hist_flags, (uVar11 & 0x1000) == 0)) &&
         (bVar2 = v_vss_kmh, DAT_0f1a92 < bVar2)))))) {
      uVar11 = v_idle_flags;
      v_idle_flags = uVar11 & 0xdfff;
    }
    else {
      uVar11 = v_idle_flags;
      v_idle_flags = uVar11 | 0x2000;
    }
    uVar11 = v_idle_flags;
    if ((uVar11 & 0x2000) == 0) {
      uVar11 = v_idle_flags;
      v_idle_flags = uVar11 & 0xffdf;
    }
    else {
      sVar5 = v_idle_rpm_err_eff;
      cVar4 = v_rpm_accel_s8;
      sVar5 = lib_map2d_u16_x16y8(0x6dde,sVar5 + -0x8000,cVar4 + -0x80);
      v_idle_air_tq = sVar5 + -0x8000;
      sVar5 = v_idle_rpm_err_eff;
      cVar4 = v_rpm_accel_s8;
      sVar5 = lib_map2d_u16_x16y8(0x6df6,sVar5 + -0x8000,cVar4 + -0x80);
      v_idle_spark_tq = sVar5 + -0x8000;
      v_idle_spark_tq = sVar5 + -0x8000 >> 4;
      sVar5 = v_idle_air_tq;
      v_idle_air_tq = sVar5 >> 4;
      uVar11 = v_sys_cfg_flags;
      if ((uVar11 & 8) == 0) {
        uVar3 = v_gear_mt;
        uVar6 = lib_step1d_u16_x8(0x6e1a,uVar3);
        uVar7 = v_idle_air_tq;
        uVar7 = lib_mul_s16_u16_shr15_sat(uVar7,uVar6);
        v_idle_air_tq = uVar7;
        uVar3 = v_gear_mt;
        uVar6 = lib_step1d_u16_x8(0x6e1a,uVar3);
        uVar7 = v_idle_spark_tq;
        uVar7 = lib_mul_s16_u16_shr15_sat(uVar7,uVar6);
        v_idle_spark_tq = uVar7;
      }
      else {
        uVar3 = v_gear_at;
        uVar6 = lib_step1d_u16_x8(0x6e22,uVar3);
        uVar7 = v_idle_air_tq;
        uVar7 = lib_mul_s16_u16_shr15_sat(uVar7,uVar6);
        v_idle_air_tq = uVar7;
        uVar3 = v_gear_at;
        uVar6 = lib_step1d_u16_x8(0x6e22,uVar3);
        uVar7 = v_idle_spark_tq;
        uVar7 = lib_mul_s16_u16_shr15_sat(uVar7,uVar6);
        v_idle_spark_tq = uVar7;
      }
      uVar7 = v_psp_hold_tmr;
      uVar6 = lib_sub_sat_u16(c_psp_hold_20ms,uVar7);
      uVar8 = lib_map1d_u16_x16(0x6e5e,uVar6);
      uVar7 = v_idle_air_tq;
      uVar7 = lib_mul_s16_u16_shr15_sat(uVar7,uVar8);
      v_idle_air_tq = uVar7;
      uVar7 = lib_shl4_sat_s16(uVar7);
      DAT_00cb32 = uVar7;
      uVar6 = lib_map1d_u16_x16(0x6e5e,uVar6);
      uVar7 = v_idle_spark_tq;
      uVar7 = lib_mul_s16_u16_shr15_sat(uVar7,uVar6);
      v_idle_spark_tq = uVar7;
      uVar6 = lib_shl4_sat_s16(uVar7);
      DAT_00cb30 = uVar6;
      uVar7 = DAT_00cb32;
      sVar9 = lib_max_s16(uVar7,uVar6);
      DAT_00cb2e = sVar9;
      sVar5 = v_idle_p_tq;
      sVar12 = v_idle_p_tq;
      if (sVar9 != sVar12 && sVar9 - sVar12 < 0 == SBORROW2(sVar9,sVar5)) {
        uVar11 = v_idle_flags;
        v_idle_flags = uVar11 | 0x20;
      }
    }
    uVar11 = v_idle_flags;
    if (((uVar11 & 0x20) == 0) &&
       ((uVar11 = v_baro_hist_flags, (uVar11 & 0x1000) != 0 ||
        (uVar11 = v_idle_flags, (uVar11 & 0x2000) == 0)))) {
      uVar11 = v_idle_flags;
      if ((uVar11 & 0x40) == 0) {
        uVar7 = v_idle_spark_tq;
        uVar7 = lib_shl4_sat_s16(uVar7);
        DAT_00cb34 = uVar7;
        uVar7 = v_idle_air_tq;
        uVar7 = lib_shl4_sat_s16(uVar7);
        DAT_00cb36 = uVar7;
        uVar11 = v_baro_hist_flags;
        if ((uVar11 & 0x1000) == 0) {
          uVar7 = DAT_00cb34;
          uVar7 = lib_sub_sat_s16(0,uVar7);
          uVar7 = lib_div_s16_u16_rnd(uVar7,DAT_0f1ede);
          DAT_00cb2a = uVar7;
          uVar7 = DAT_00cb36;
          uVar7 = lib_sub_sat_s16(0,uVar7);
          uVar7 = lib_div_s16_u16_rnd(uVar7,DAT_0f1ede);
          DAT_00cb2c = uVar7;
        }
        else {
          uVar7 = DAT_00cb34;
          uVar7 = lib_sub_sat_s16(0,uVar7);
          uVar7 = lib_div_s16_u16_rnd(uVar7,DAT_0f1edc);
          DAT_00cb2a = uVar7;
          uVar7 = DAT_00cb36;
          uVar7 = lib_sub_sat_s16(0,uVar7);
          uVar7 = lib_div_s16_u16_rnd(uVar7,DAT_0f1edc);
          DAT_00cb2c = uVar7;
        }
        sVar5 = DAT_00cb34;
        if (sVar5 < 1) {
          sVar5 = DAT_00cb2a;
          if (sVar5 < 2) {
            DAT_00cb2a = 1;
          }
        }
        else {
          sVar5 = DAT_00cb2a;
          if (-2 < sVar5) {
            DAT_00cb2a = 0xffff;
          }
        }
        sVar5 = DAT_00cb36;
        if (sVar5 < 1) {
          sVar5 = DAT_00cb2c;
          if (sVar5 < 2) {
            DAT_00cb2c = 1;
          }
        }
        else {
          sVar5 = DAT_00cb2c;
          if (-2 < sVar5) {
            DAT_00cb2c = 0xffff;
          }
        }
        uVar11 = v_idle_flags;
        v_idle_flags = uVar11 & 0xffef;
        uVar11 = v_idle_flags;
        v_idle_flags = uVar11 & 0xffdf;
        uVar11 = v_idle_flags;
        v_idle_flags = uVar11 | 0x40;
      }
      sVar5 = DAT_00cb2a;
      if (sVar5 < 0) {
        sVar5 = DAT_00cb2a;
        uVar11 = -sVar5;
      }
      else {
        uVar11 = DAT_00cb2a;
      }
      sVar5 = DAT_00cb34;
      if (sVar5 < 0) {
        sVar5 = DAT_00cb34;
        uVar10 = -sVar5;
      }
      else {
        uVar10 = DAT_00cb34;
      }
      if (uVar10 < uVar11) {
        DAT_00cb34 = 0;
        uVar11 = v_idle_flags;
        v_idle_flags = uVar11 & 0xfff7;
      }
      else {
        uVar6 = DAT_00cb34;
        uVar7 = DAT_00cb2a;
        uVar7 = lib_add_sat_s16(uVar6,uVar7);
        DAT_00cb34 = uVar7;
        uVar11 = v_idle_flags;
        v_idle_flags = uVar11 | 8;
      }
      sVar5 = DAT_00cb34;
      v_idle_spark_tq = sVar5 >> 4;
      sVar5 = DAT_00cb2c;
      if (sVar5 < 0) {
        sVar5 = DAT_00cb2c;
        uVar11 = -sVar5;
      }
      else {
        uVar11 = DAT_00cb2c;
      }
      sVar5 = DAT_00cb36;
      if (sVar5 < 0) {
        sVar5 = DAT_00cb36;
        uVar10 = -sVar5;
      }
      else {
        uVar10 = DAT_00cb36;
      }
      if (uVar10 < uVar11) {
        DAT_00cb36 = 0;
        uVar11 = v_idle_flags;
        v_idle_flags = uVar11 & 0xfff7;
      }
      else {
        uVar6 = DAT_00cb36;
        uVar7 = DAT_00cb2c;
        uVar7 = lib_add_sat_s16(uVar6,uVar7);
        DAT_00cb36 = uVar7;
        uVar11 = v_idle_flags;
        v_idle_flags = uVar11 | 8;
      }
      sVar5 = DAT_00cb36;
      v_idle_air_tq = sVar5 >> 4;
    }
    else {
      uVar11 = v_idle_flags;
      v_idle_flags = uVar11 & 0xfff7;
      uVar11 = v_idle_flags;
      v_idle_flags = uVar11 | 0x10;
      uVar11 = v_idle_flags;
      if ((uVar11 & 0x40) != 0) {
        uVar11 = v_idle_flags;
        v_idle_flags = uVar11 & 0xffbf;
      }
      uVar11 = v_baro_hist_flags;
      if ((uVar11 & 0x1000) == 0) {
        uVar3 = v_ect;
        uVar7 = v_eng_run_time_100ms;
        uVar3 = lib_map2d_u8_x8y16(0x6e32,uVar3,uVar7);
        DAT_00e183 = uVar3;
        cVar4 = v_rpm_accel_s8;
        cVar4 = lib_mul_s8_u8_shr7_sat((short)cVar4,uVar3);
        sVar5 = v_idle_rpm_err_eff;
        sVar5 = lib_map2d_u16_x16y8(0x6dea,sVar5 + -0x8000,cVar4 + -0x80);
        DAT_00cb36 = sVar5 + -0x8000;
        sVar5 = v_idle_rpm_err_eff;
        sVar5 = lib_map2d_u16_x16y8(0x6e02,sVar5 + -0x8000,cVar4 + -0x80);
        DAT_00cb34 = sVar5 + -0x8000;
        v_idle_spark_tq = sVar5 + -0x8000 >> 4;
        sVar5 = DAT_00cb36;
        v_idle_air_tq = sVar5 >> 4;
        uVar7 = v_psp_hold_tmr;
        uVar6 = lib_sub_sat_u16(c_psp_hold_20ms,uVar7);
        uVar8 = lib_map1d_u16_x16(0x6e4e,uVar6);
        uVar7 = v_idle_air_tq;
        uVar7 = lib_mul_s16_u16_shr15_sat(uVar7,uVar8);
        v_idle_air_tq = uVar7;
        uVar6 = lib_map1d_u16_x16(0x6e56,uVar6);
        uVar7 = v_idle_spark_tq;
        uVar7 = lib_mul_s16_u16_shr15_sat(uVar7,uVar6);
        v_idle_spark_tq = uVar7;
      }
    }
    uVar7 = v_idle_air_tq;
    uVar6 = lib_shl4_sat_s16(uVar7);
    uVar7 = v_idle_spark_tq;
    uVar7 = lib_shl4_sat_s16(uVar7);
    uVar7 = lib_max_s16(uVar7,uVar6);
    v_idle_p_tq = uVar7;
    uVar3 = v_ect;
    uVar8 = lib_map1d_u16_x8(0x6e3e,uVar3);
    uVar7 = v_idle_spark_tq;
    uVar6 = DAT_00e4e4;
    uVar7 = lib_mul_s16_u16_shr15_sat(uVar7,uVar6);
    uVar7 = lib_muldiv_s16_u16_u16_trunc_sat(uVar7,uVar8,0x4000);
    DAT_00cb26 = uVar7;
    uVar7 = lib_shl4_sat_s16(uVar7);
    DAT_00cb26 = uVar7;
    uVar3 = v_ect;
    uVar6 = lib_map1d_u16_x8(0x6e46,uVar3);
    uVar7 = v_idle_air_tq;
    uVar7 = lib_mul_s16_u16_shr15_sat(uVar7,uVar6);
    DAT_00cb28 = uVar7;
    uVar7 = lib_shl4_sat_s16(uVar7);
    DAT_00cb28 = uVar7;
  }
  else {
    v_idle_p_tq = 0;
    DAT_00cb26 = 0;
    DAT_00cb28 = 0;
    uVar11 = v_idle_flags;
    v_idle_flags = uVar11 & 0xfff7;
  }
  cVar4 = DAT_00e182;
  DAT_00e182 = cVar4 << 1;
  DAT_00e182 = cVar4 << 1 & 0x1f;
  uVar11 = v_idle_flags;
  bVar2 = DAT_00e182;
  DAT_00e182 = bVar2 | (byte)((uVar11 & 8) >> 3);
  uVar11 = PSW;
  if ((uVar11 & 1) != 0) {
    uVar11 = v_idle_flags;
    v_idle_flags = uVar11 & 0xff7f;
  }
  uVar11 = v_idle_flags;
  uVar10 = v_idle_flags;
  v_idle_flags = uVar10 & 0xfeff | ((uVar11 & 0x2000) >> 0xd) << 8;
  uVar11 = v_baro_hist_flags;
  if ((uVar11 & 0x1000) == 0) {
    sVar5 = v_psp_hold_tmr;
    sVar12 = DAT_0f20c4;
    sVar9 = DAT_0f2092;
    if (sVar5 == 0) {
      sVar12 = DAT_0f20c2;
      sVar9 = DAT_0f2090;
    }
  }
  else {
    sVar5 = v_psp_hold_tmr;
    sVar12 = DAT_0f20c0;
    sVar9 = DAT_0f208e;
    if (sVar5 == 0) {
      sVar12 = DAT_0f20be;
      sVar9 = DAT_0f208c;
    }
  }
  uVar11 = v_idle_flags;
  if ((uVar11 & 0x2000) == 0) {
    uVar11 = v_tq_revlim_ac_flags;
    if ((uVar11 & 0x8000) == 0) {
      DAT_00cb3c = DAT_0f20ba;
    }
    else {
      DAT_00cb3c = DAT_0f20b8;
    }
    uVar11 = v_idle_flags;
    if ((uVar11 & 0x80) != 0) {
      sVar5 = DAT_00cb3a;
      sVar12 = DAT_00cb3c;
      if (sVar5 == sVar12) goto LAB_0b7926;
    }
    uVar11 = v_idle_flags;
    v_idle_flags = uVar11 | 0x80;
    uVar11 = v_baro_hist_flags;
    if ((uVar11 & 0x1000) == 0) {
      uVar6 = DAT_00cb3c;
      uVar7 = v_idle_i_tq;
      uVar7 = lib_sub_sat_s16(uVar6,uVar7);
      uVar7 = lib_div_s16_u16_rnd(uVar7,DAT_0f1eda);
      DAT_00cb38 = uVar7;
    }
    else {
      uVar6 = DAT_00cb3c;
      uVar7 = v_idle_i_tq;
      uVar7 = lib_sub_sat_s16(uVar6,uVar7);
      uVar7 = lib_div_s16_u16_rnd(uVar7,DAT_0f1ed8);
      DAT_00cb38 = uVar7;
    }
    sVar5 = v_idle_i_tq;
    sVar12 = DAT_00cb3c;
    sVar9 = DAT_00cb3c;
    if (sVar5 == sVar9 || sVar5 - sVar9 < 0 != SBORROW2(sVar5,sVar12)) {
      sVar5 = DAT_00cb38;
      if (sVar5 < 2) {
        DAT_00cb38 = 1;
      }
    }
    else {
      sVar5 = DAT_00cb38;
      if (-2 < sVar5) {
        DAT_00cb38 = 0xffff;
      }
    }
    uVar7 = DAT_00cb3c;
    DAT_00cb3a = uVar7;
  }
  else if (DAT_0f22c2 == '\0') {
    uVar11 = v_baro_hist_flags;
    if ((uVar11 & 0x1000) == 0) {
      sVar5 = v_idle_rpm_err_eff;
      cVar4 = v_rpm_accel_s8;
      sVar5 = lib_map2d_u16_x16y8(0x6e0e,sVar5 + -0x8000,cVar4 + -0x80);
      DAT_00cb42 = sVar5 + -0x8000;
    }
    else {
      sVar5 = v_idle_rpm_err_eff;
      sVar5 = lib_map1d_u16_x16(0x6e2a,sVar5 + -0x8000);
      DAT_00cb42 = sVar5 + -0x8000;
    }
    uVar11 = v_idle_flags;
    uVar10 = v_idle_flags;
    v_idle_flags = uVar10 & 0xfbff | ((uVar11 & 0x200) >> 9) << 10;
    sVar5 = v_idle_i_tq;
    sVar1 = v_idle_i_tq;
    if (sVar12 - sVar1 < 0 == SBORROW2(sVar12,sVar5)) {
      sVar5 = v_idle_i_tq;
      sVar1 = v_idle_i_tq;
      if (sVar9 == sVar1 || sVar9 - sVar1 < 0 != SBORROW2(sVar9,sVar5)) {
        uVar11 = v_idle_flags;
        v_idle_flags = uVar11 | 0x200;
        uVar11 = v_idle_flags;
        v_idle_flags = uVar11 & 0xff7f;
        uVar7 = DAT_00cb3e;
        uVar6 = DAT_00cb40;
        uVar11 = DAT_00cb42;
        uVar13 = lib_add_sat_s32(uVar7,uVar6,uVar11 << 8,((short)uVar11 >> 0xf) << 8 | uVar11 >> 8);
        DAT_00cb3e = (short)uVar13;
        DAT_00cb40 = (short)((uint)uVar13 >> 0x10);
        sVar5 = DAT_00cb40;
        sVar1 = DAT_00cb40;
        if (sVar12 - sVar1 < 0 == SBORROW2(sVar12,sVar5)) {
          sVar5 = DAT_00cb40;
          sVar12 = DAT_00cb40;
          if (sVar9 == sVar12 || sVar9 - sVar12 < 0 != SBORROW2(sVar9,sVar5)) {
            uVar7 = DAT_00cb40;
            v_idle_i_tq = uVar7;
          }
          else {
            v_idle_i_tq = sVar9;
            DAT_00cb40 = sVar9;
            DAT_00cb3e = 0;
          }
        }
        else {
          v_idle_i_tq = sVar12;
          DAT_00cb40 = sVar12;
          DAT_00cb3e = 0;
        }
        goto LAB_0b7926;
      }
    }
    uVar11 = v_idle_flags;
    v_idle_flags = uVar11 & 0xfdff;
    uVar11 = v_idle_flags;
    v_idle_flags = uVar11 | 0x80;
    uVar11 = v_idle_flags;
    if ((uVar11 & 0x400) != 0) {
      uVar11 = v_baro_hist_flags;
      if ((uVar11 & 0x1000) == 0) {
        sVar5 = v_idle_i_tq;
        sVar1 = v_idle_i_tq;
        if (sVar12 - sVar1 < 0 == SBORROW2(sVar12,sVar5)) {
          uVar7 = v_idle_i_tq;
          uVar7 = lib_sub_sat_s16(sVar9,uVar7);
          sVar5 = lib_div_s16_u16_rnd(uVar7,DAT_0f1eda);
          DAT_00cb38 = sVar5;
          if (sVar5 < 2) {
            DAT_00cb38 = 1;
          }
          DAT_00cb3a = sVar9;
        }
        else {
          uVar7 = v_idle_i_tq;
          uVar7 = lib_sub_sat_s16(sVar12,uVar7);
          sVar5 = lib_div_s16_u16_rnd(uVar7,DAT_0f1eda);
          DAT_00cb38 = sVar5;
          if (-2 < sVar5) {
            DAT_00cb38 = 0xffff;
          }
          DAT_00cb3a = sVar12;
        }
      }
      else {
        sVar5 = v_idle_i_tq;
        sVar1 = v_idle_i_tq;
        if (sVar12 - sVar1 < 0 == SBORROW2(sVar12,sVar5)) {
          uVar7 = v_idle_i_tq;
          uVar7 = lib_sub_sat_s16(sVar9,uVar7);
          sVar5 = lib_div_s16_u16_rnd(uVar7,DAT_0f1ed8);
          DAT_00cb38 = sVar5;
          if (sVar5 < 2) {
            DAT_00cb38 = 1;
          }
          DAT_00cb3a = sVar9;
        }
        else {
          uVar7 = v_idle_i_tq;
          uVar7 = lib_sub_sat_s16(sVar12,uVar7);
          sVar5 = lib_div_s16_u16_rnd(uVar7,DAT_0f1ed8);
          DAT_00cb38 = sVar5;
          if (-2 < sVar5) {
            DAT_00cb38 = 0xffff;
          }
          DAT_00cb3a = sVar12;
        }
      }
    }
  }
  else {
    DAT_00cb42 = 0;
  }
LAB_0b7926:
  uVar11 = v_idle_flags;
  if ((uVar11 & 0x80) != 0) {
    uVar6 = DAT_00cb3a;
    uVar7 = v_idle_i_tq;
    uVar11 = lib_absdiff_s16(uVar6,uVar7);
    sVar5 = DAT_00cb38;
    if (sVar5 < 0) {
      sVar5 = DAT_00cb38;
      uVar10 = -sVar5;
    }
    else {
      uVar10 = DAT_00cb38;
    }
    if (uVar10 < uVar11) {
      uVar7 = v_idle_i_tq;
      uVar6 = DAT_00cb38;
      uVar7 = lib_add_sat_s16(uVar7,uVar6);
      v_idle_i_tq = uVar7;
    }
    else {
      uVar7 = DAT_00cb3a;
      v_idle_i_tq = uVar7;
      uVar11 = v_idle_flags;
      v_idle_flags = uVar11 & 0xff7f;
    }
    uVar7 = v_idle_i_tq;
    DAT_00cb40 = uVar7;
    DAT_00cb3e = 0;
  }
  uVar11 = v_idle_flags;
  if ((uVar11 & 0x2000) == 0) {
    sVar5 = v_idle_i_tq;
    sVar12 = DAT_00cb3c;
    if (sVar5 != sVar12) {
      uVar11 = v_idle_flags;
      v_idle_flags = uVar11 | 4;
      goto LAB_0b7990;
    }
  }
  uVar11 = v_idle_flags;
  v_idle_flags = uVar11 & 0xfffb;
LAB_0b7990:
  cVar4 = DAT_00e181;
  DAT_00e181 = cVar4 << 1;
  DAT_00e181 = cVar4 << 1 & 0x1f;
  uVar11 = v_idle_flags;
  bVar2 = DAT_00e181;
  DAT_00e181 = bVar2 | (byte)((uVar11 & 4) >> 2);
  return;
}


/* ---- disassembly ----
0b7212  mov [-r0],r9
0b7214  mov [-r0],r8
0b7216  mov [-r0],r7
0b7218  mov [-r0],r6
0b721a  calls 0x0b79c2
0b721e  movb RL4,0x22c3
0b7222  cmpb RL4,#0x0
0b7224  jmpr cc_EQ,0x0b7238
0b7226  mov 0xcb22,0xff1c
0b722a  mov 0xcb26,0xff1c
0b722e  mov 0xcb28,0xff1c
0b7232  bclr 0xfd3c.0x3
0b7234  jmpa cc_UC,0x0b7690
0b7238  LAB_0b7238: jnb 0xfd3c.0xc,0x0b724c
0b723c  jnb 0xfd3c.0xb,0x0b724c
0b7240  movbz r4,0x1e76
0b7244  cmp r4,0xc92a
0b7248  jmpr cc_NC,0x0b724c
0b724a  bclr 0xfd3c.0xb
0b724c  LAB_0b724c: bmov 0xfd3c.0x8,0xfd3c.0xd
0b7250  jnb 0xfd30.0xa,0x0b7258
0b7254  jb 0xfd3c.0xb,0x0b7276
0b7258  LAB_0b7258: jnb 0xfd3c.0xe,0x0b727a
0b725c  jb 0xfd3c.0xb,0x0b727a
0b7260  movb RL4,0x224d
0b7264  cmpb RL4,#0x0
0b7266  jmpr cc_EQ,0x0b7276
0b7268  jb 0xfd1c.0xc,0x0b7276
0b726c  movb RL5,0xe39e
0b7270  cmpb RL5,0x1a92
0b7274  jmpr cc_UGT,0x0b727a
0b7276  LAB_0b7276: bset 0xfd3c.0xd
0b7278  jmpr cc_UC,0x0b727c
0b727a  LAB_0b727a: bclr 0xfd3c.0xd
0b727c  LAB_0b727c: jb 0xfd3c.0xd,0x0b7284
0b7280  jmpa cc_UC,0x0b73b0
0b7284  LAB_0b7284: mov r12,#0x6dde
0b7288  mov r13,0xd1b2
0b728c  add r13,#0x8000
0b7290  movb RL4,0xe2c1
0b7294  addb RL4,#0x80
0b7298  movbz r14,RL4
0b729a  calls 0x097c9a
0b729e  add r4,#0x8000
0b72a2  mov 0xcb46,r4
0b72a6  mov r12,#0x6df6
0b72aa  mov r13,0xd1b2
0b72ae  add r13,#0x8000
0b72b2  movb RL4,0xe2c1
0b72b6  addb RL4,#0x80
0b72ba  movbz r14,RL4
0b72bc  calls 0x097c9a
0b72c0  add r4,#0x8000
0b72c4  mov 0xcb44,r4
0b72c8  ashr r4,#0x4
0b72ca  mov 0xcb44,r4
0b72ce  mov r5,0xcb46
0b72d2  ashr r5,#0x4
0b72d4  mov 0xcb46,r5
0b72d8  jb 0xfdf4.0x3,0x0b7312
0b72dc  mov r12,#0x6e1a
0b72e0  movbz r13,0xe062
0b72e4  calls 0x098332
0b72e8  mov r13,r4
0b72ea  mov r12,0xcb46
0b72ee  calls 0x098ba0
0b72f2  mov 0xcb46,r4
0b72f6  mov r12,#0x6e1a
0b72fa  movbz r13,0xe062
0b72fe  calls 0x098332
0b7302  mov r13,r4
0b7304  mov r12,0xcb44
0b7308  calls 0x098ba0
0b730c  mov 0xcb44,r4
0b7310  jmpr cc_UC,0x0b7346
0b7312  LAB_0b7312: mov r12,#0x6e22
0b7316  movbz r13,0xe063
0b731a  calls 0x098332
0b731e  mov r13,r4
0b7320  mov r12,0xcb46
0b7324  calls 0x098ba0
0b7328  mov 0xcb46,r4
0b732c  mov r12,#0x6e22
0b7330  movbz r13,0xe063
0b7334  calls 0x098332
0b7338  mov r13,r4
0b733a  mov r12,0xcb44
0b733e  calls 0x098ba0
0b7342  mov 0xcb44,r4
0b7346  LAB_0b7346: mov r12,0x1ed4
0b734a  mov r13,0xe48e
0b734e  calls 0x09909e
0b7352  mov r9,r4
0b7354  mov r12,#0x6e5e
0b7358  mov r13,r9
0b735a  calls 0x097dbc
0b735e  mov r13,r4
0b7360  mov r12,0xcb46
0b7364  calls 0x098ba0
0b7368  mov 0xcb46,r4
0b736c  mov r12,r4
0b736e  calls 0x098fd0
0b7372  mov 0xcb32,r4
0b7376  mov r12,#0x6e5e
0b737a  mov r13,r9
0b737c  calls 0x097dbc
0b7380  mov r13,r4
0b7382  mov r12,0xcb44
0b7386  calls 0x098ba0
0b738a  mov 0xcb44,r4
0b738e  mov r12,r4
0b7390  calls 0x098fd0
0b7394  mov 0xcb30,r4
0b7398  mov r12,0xcb32
0b739c  mov r13,r4
0b739e  calls 0x098aac
0b73a2  mov 0xcb2e,r4
0b73a6  cmp r4,0xcb22
0b73aa  jmpr cc_SLE,0x0b73b2
0b73ac  bset 0xfd3c.0x5
0b73ae  jmpr cc_UC,0x0b73b2
0b73b0  LAB_0b73b0: bclr 0xfd3c.0x5
0b73b2  LAB_0b73b2: jb 0xfd3c.0x5,0x0b73be
0b73b6  jb 0xfd1c.0xc,0x0b7482
0b73ba  jnb 0xfd3c.0xd,0x0b7482
0b73be  LAB_0b73be: bclr 0xfd3c.0x3
0b73c0  bset 0xfd3c.0x4
0b73c2  jnb 0xfd3c.0x6,0x0b73c8
0b73c6  bclr 0xfd3c.0x6
0b73c8  LAB_0b73c8: jnb 0xfd1c.0xc,0x0b73d0
0b73cc  jmpa cc_UC,0x0b761a
0b73d0  LAB_0b73d0: mov r12,#0x6e32
0b73d4  movbz r13,0xe30e
0b73d8  mov r14,0xc92a
0b73dc  calls 0x097a54
0b73e0  movb 0xe183,RL4
0b73e4  movbs r12,0xe2c1
0b73e8  movbz r13,RL4
0b73ea  calls 0x098d9a
0b73ee  movb RL6,RL4
0b73f0  mov r12,#0x6dea
0b73f4  mov r13,0xd1b2
0b73f8  add r13,#0x8000
0b73fc  movb RL4,#0x80
0b7400  addb RL4,RL6
0b7402  movbz r14,RL4
0b7404  calls 0x097c9a
0b7408  add r4,#0x8000
0b740c  mov 0xcb36,r4
0b7410  mov r12,#0x6e02
0b7414  mov r13,0xd1b2
0b7418  add r13,#0x8000
0b741c  movb RL4,#0x80
0b7420  addb RL4,RL6
0b7422  movbz r14,RL4
0b7424  calls 0x097c9a
0b7428  add r4,#0x8000
0b742c  mov 0xcb34,r4
0b7430  ashr r4,#0x4
0b7432  mov 0xcb44,r4
0b7436  mov r5,0xcb36
0b743a  ashr r5,#0x4
0b743c  mov 0xcb46,r5
0b7440  mov r12,0x1ed4
0b7444  mov r13,0xe48e
0b7448  calls 0x09909e
0b744c  mov r9,r4
0b744e  mov r12,#0x6e4e
0b7452  mov r13,r9
0b7454  calls 0x097dbc
0b7458  mov r13,r4
0b745a  mov r12,0xcb46
0b745e  calls 0x098ba0
0b7462  mov 0xcb46,r4
0b7466  mov r12,#0x6e56
0b746a  mov r13,r9
0b746c  calls 0x097dbc
0b7470  mov r13,r4
0b7472  mov r12,0xcb44
0b7476  calls 0x098ba0
0b747a  mov 0xcb44,r4
0b747e  jmpa cc_UC,0x0b761a
0b7482  LAB_0b7482: jnb 0xfd3c.0x6,0x0b748a
0b7486  jmpa cc_UC,0x0b756a
0b748a  LAB_0b748a: mov r12,0xcb44
0b748e  calls 0x098fd0
0b7492  mov 0xcb34,r4
0b7496  mov r12,0xcb46
0b749a  calls 0x098fd0
0b749e  mov 0xcb36,r4
0b74a2  jnb 0xfd1c.0xc,0x0b74d8
0b74a6  mov r12,#0x0
0b74a8  mov r13,0xcb34
0b74ac  calls 0x09904a
0b74b0  mov r12,r4
0b74b2  mov r13,0x1edc
0b74b6  calls 0x0987fa
0b74ba  mov 0xcb2a,r4
0b74be  mov r12,#0x0
0b74c0  mov r13,0xcb36
0b74c4  calls 0x09904a
0b74c8  mov r12,r4
0b74ca  mov r13,0x1edc
0b74ce  calls 0x0987fa
0b74d2  mov 0xcb2c,r4
0b74d6  jmpr cc_UC,0x0b7508
0b74d8  LAB_0b74d8: mov r12,#0x0
0b74da  mov r13,0xcb34
0b74de  calls 0x09904a
0b74e2  mov r12,r4
0b74e4  mov r13,0x1ede
0b74e8  calls 0x0987fa
0b74ec  mov 0xcb2a,r4
0b74f0  mov r12,#0x0
0b74f2  mov r13,0xcb36
0b74f6  calls 0x09904a
0b74fa  mov r12,r4
0b74fc  mov r13,0x1ede
0b7500  calls 0x0987fa
0b7504  mov 0xcb2c,r4
0b7508  LAB_0b7508: mov r4,0xcb34
0b750c  cmp r4,#0x0
0b750e  jmpr cc_SLE,0x0b7524
0b7510  mov r5,0xcb2a
0b7514  cmp r5,#0xffff
0b7518  jmpr cc_SGE,0x0b751e
0b751a  jmpr cc_UC,0x0b751c
0b751c  LAB_0b751c: jmpr cc_UC,0x0b7522
0b751e  LAB_0b751e: mov 0xcb2a,0xff1e
0b7522  LAB_0b7522: jmpr cc_UC,0x0b7536
0b7524  LAB_0b7524: mov r4,0xcb2a
0b7528  cmp r4,#0x1
0b752a  jmpr cc_SLE,0x0b7530
0b752c  jmpr cc_UC,0x0b752e
0b752e  LAB_0b752e: jmpr cc_UC,0x0b7536
0b7530  LAB_0b7530: mov r4,#0x1
0b7532  mov 0xcb2a,r4
0b7536  LAB_0b7536: mov r4,0xcb36
0b753a  cmp r4,#0x0
0b753c  jmpr cc_SLE,0x0b7552
0b753e  mov r5,0xcb2c
0b7542  cmp r5,#0xffff
0b7546  jmpr cc_SGE,0x0b754c
0b7548  jmpr cc_UC,0x0b754a
0b754a  LAB_0b754a: jmpr cc_UC,0x0b7550
0b754c  LAB_0b754c: mov 0xcb2c,0xff1e
0b7550  LAB_0b7550: jmpr cc_UC,0x0b7564
0b7552  LAB_0b7552: mov r4,0xcb2c
0b7556  cmp r4,#0x1
0b7558  jmpr cc_SLE,0x0b755e
0b755a  jmpr cc_UC,0x0b755c
0b755c  LAB_0b755c: jmpr cc_UC,0x0b7564
0b755e  LAB_0b755e: mov r4,#0x1
0b7560  mov 0xcb2c,r4
0b7564  LAB_0b7564: bclr 0xfd3c.0x4
0b7566  bclr 0xfd3c.0x5
0b7568  bset 0xfd3c.0x6
0b756a  LAB_0b756a: mov r4,0xcb2a
0b756e  cmp r4,#0x0
0b7570  jmpr cc_SGE,0x0b757c
0b7572  jmpr cc_UC,0x0b7574
0b7574  LAB_0b7574: mov r4,0xcb2a
0b7578  neg r4
0b757a  jmpr cc_UC,0x0b7580
0b757c  LAB_0b757c: mov r4,0xcb2a
0b7580  LAB_0b7580: mov [-r0],r4
0b7582  mov r4,0xcb34
0b7586  cmp r4,#0x0
0b7588  jmpr cc_SGE,0x0b7594
0b758a  jmpr cc_UC,0x0b758c
0b758c  LAB_0b758c: mov r4,0xcb34
0b7590  neg r4
0b7592  jmpr cc_UC,0x0b7598
0b7594  LAB_0b7594: mov r4,0xcb34
0b7598  LAB_0b7598: mov r5,[r0+]
0b759a  cmp r5,r4
0b759c  jmpr cc_ULE,0x0b75a6
0b759e  mov 0xcb34,0xff1c
0b75a2  bclr 0xfd3c.0x3
0b75a4  jmpr cc_UC,0x0b75b8
0b75a6  LAB_0b75a6: mov r12,0xcb34
0b75aa  mov r13,0xcb2a
0b75ae  calls 0x0984b2
0b75b2  mov 0xcb34,r4
0b75b6  bset 0xfd3c.0x3
0b75b8  LAB_0b75b8: mov r4,0xcb34
0b75bc  ashr r4,#0x4
0b75be  mov 0xcb44,r4
0b75c2  mov r5,0xcb2c
0b75c6  cmp r5,#0x0
0b75c8  jmpr cc_SGE,0x0b75d4
0b75ca  jmpr cc_UC,0x0b75cc
0b75cc  LAB_0b75cc: mov r4,0xcb2c
0b75d0  neg r4
0b75d2  jmpr cc_UC,0x0b75d8
0b75d4  LAB_0b75d4: mov r4,0xcb2c
0b75d8  LAB_0b75d8: mov [-r0],r4
0b75da  mov r4,0xcb36
0b75de  cmp r4,#0x0
0b75e0  jmpr cc_SGE,0x0b75ec
0b75e2  jmpr cc_UC,0x0b75e4
0b75e4  LAB_0b75e4: mov r4,0xcb36
0b75e8  neg r4
0b75ea  jmpr cc_UC,0x0b75f0
0b75ec  LAB_0b75ec: mov r4,0xcb36
0b75f0  LAB_0b75f0: mov r5,[r0+]
0b75f2  cmp r5,r4
0b75f4  jmpr cc_ULE,0x0b75fe
0b75f6  mov 0xcb36,0xff1c
0b75fa  bclr 0xfd3c.0x3
0b75fc  jmpr cc_UC,0x0b7610
0b75fe  LAB_0b75fe: mov r12,0xcb36
0b7602  mov r13,0xcb2c
0b7606  calls 0x0984b2
0b760a  mov 0xcb36,r4
0b760e  bset 0xfd3c.0x3
0b7610  LAB_0b7610: mov r4,0xcb36
0b7614  ashr r4,#0x4
0b7616  mov 0xcb46,r4
0b761a  LAB_0b761a: mov r12,0xcb46
0b761e  calls 0x098fd0
0b7622  mov [-r0],r4
0b7624  mov r12,0xcb44
0b7628  calls 0x098fd0
0b762c  mov r12,r4
0b762e  mov r13,[r0+]
0b7630  calls 0x098aac
0b7634  mov 0xcb22,r4
0b7638  mov r12,#0x6e3e
0b763c  movbz r13,0xe30e
0b7640  calls 0x09808a
0b7644  mov [-r0],r4
0b7646  mov r12,0xcb44
0b764a  mov r13,0xe4e4
0b764e  calls 0x098ba0
0b7652  mov r12,r4
0b7654  mov r14,#0x4000
0b7658  mov r13,[r0+]
0b765a  calls 0x098b66
0b765e  mov 0xcb26,r4
0b7662  mov r12,r4
0b7664  calls 0x098fd0
0b7668  mov 0xcb26,r4
0b766c  mov r12,#0x6e46
0b7670  movbz r13,0xe30e
0b7674  calls 0x09808a
0b7678  mov r13,r4
0b767a  mov r12,0xcb46
0b767e  calls 0x098ba0
0b7682  mov 0xcb28,r4
0b7686  mov r12,r4
0b7688  calls 0x098fd0
0b768c  mov 0xcb28,r4
0b7690  LAB_0b7690: movbz r4,0xe182
0b7694  shl r4,#0x1
0b7696  movb 0xe182,RL4
0b769a  andb RL4,#0x1f
0b769e  movb 0xe182,RL4
0b76a2  movb RL5,#0x0
0b76a4  bmov r5.0x0,0xfd3c.0x3
0b76a8  orb 0xe182,RL5
0b76ac  bcmp 0xfd3c.0xd,0xfd3c.0x8
0b76b0  jnb 0xff10.0x0,0x0b76b6
0b76b4  bclr 0xfd3c.0x7
0b76b6  LAB_0b76b6: bmov 0xfd3c.0x8,0xfd3c.0xd
0b76ba  jnb 0xfd1c.0xc,0x0b76da
0b76be  mov r4,0xe48e
0b76c2  cmp r4,#0x0
0b76c4  jmpr cc_EQ,0x0b76d0
0b76c6  mov r7,0x20c0
0b76ca  mov r8,0x208e
0b76ce  jmpr cc_UC,0x0b76f4
0b76d0  LAB_0b76d0: mov r7,0x20be
0b76d4  mov r8,0x208c
0b76d8  jmpr cc_UC,0x0b76f4
0b76da  LAB_0b76da: mov r4,0xe48e
0b76de  cmp r4,#0x0
0b76e0  jmpr cc_EQ,0x0b76ec
0b76e2  mov r7,0x20c4
0b76e6  mov r8,0x2092
0b76ea  jmpr cc_UC,0x0b76f4
0b76ec  LAB_0b76ec: mov r7,0x20c2
0b76f0  mov r8,0x2090
0b76f4  LAB_0b76f4: jb 0xfd3c.0xd,0x0b76fc
0b76f8  jmpa cc_UC,0x0b788e
0b76fc  LAB_0b76fc: movb RL4,0x22c2
0b7700  cmpb RL4,#0x0
0b7702  jmpr cc_EQ,0x0b770c
0b7704  mov 0xcb42,0xff1c
0b7708  jmpa cc_UC,0x0b7926
0b770c  LAB_0b770c: jnb 0xfd1c.0xc,0x0b772a
0b7710  mov r12,#0x6e2a
0b7714  mov r13,0xd1b2
0b7718  add r13,#0x8000
0b771c  calls 0x097dbc
0b7720  add r4,#0x8000
0b7724  mov 0xcb42,r4
0b7728  jmpr cc_UC,0x0b774c
0b772a  LAB_0b772a: mov r12,#0x6e0e
0b772e  mov r13,0xd1b2
0b7732  add r13,#0x8000
0b7736  movb RL4,0xe2c1
0b773a  addb RL4,#0x80
0b773e  movbz r14,RL4
0b7740  calls 0x097c9a
0b7744  add r4,#0x8000
0b7748  mov 0xcb42,r4
0b774c  LAB_0b774c: bmov 0xfd3c.0xa,0xfd3c.0x9
0b7750  cmp r7,0xcb24
0b7754  jmpr cc_SLT,0x0b77be
0b7756  cmp r8,0xcb24
0b775a  jmpr cc_SGT,0x0b77be
0b775c  bset 0xfd3c.0x9
0b775e  bclr 0xfd3c.0x7
0b7760  mov r12,0xcb3e
0b7764  mov r13,0xcb40
0b7768  mov r14,0xcb42
0b776c  mov r15,r14
0b776e  ashr r15,#0xf
0b7770  mov r4,r14
0b7772  shl r14,#0x8
0b7774  shl r15,#0x8
0b7776  shr r4,#0x8
0b7778  or r15,r4
0b777a  calls 0x098480
0b777e  mov 0xcb3e,r4
0b7782  mov 0xcb40,r5
0b7786  cmp r7,0xcb40
0b778a  jmpr cc_SGE,0x0b779c
0b778c  mov 0xcb24,r7
0b7790  mov 0xcb40,r7
0b7794  mov 0xcb3e,0xff1c
0b7798  jmpa cc_UC,0x0b7926
0b779c  LAB_0b779c: cmp r8,0xcb40
0b77a0  jmpr cc_SLE,0x0b77b2
0b77a2  mov 0xcb24,r8
0b77a6  mov 0xcb40,r8
0b77aa  mov 0xcb3e,0xff1c
0b77ae  jmpa cc_UC,0x0b7926
0b77b2  LAB_0b77b2: mov r4,0xcb40
0b77b6  mov 0xcb24,r4
0b77ba  jmpa cc_UC,0x0b7926
0b77be  LAB_0b77be: bclr 0xfd3c.0x9
0b77c0  bset 0xfd3c.0x7
0b77c2  jb 0xfd3c.0xa,0x0b77ca
0b77c6  jmpa cc_UC,0x0b7926
0b77ca  LAB_0b77ca: jnb 0xfd1c.0xc,0x0b7830
0b77ce  cmp r7,0xcb24
0b77d2  jmpr cc_SGE,0x0b7802
0b77d4  mov r12,r7
0b77d6  mov r13,0xcb24
0b77da  calls 0x09904a
0b77de  mov r12,r4
0b77e0  mov r13,0x1ed8
0b77e4  calls 0x0987fa
0b77e8  mov 0xcb38,r4
0b77ec  cmp r4,#0xffff
0b77f0  jmpr cc_SGE,0x0b77f6
0b77f2  jmpr cc_UC,0x0b77f4
0b77f4  LAB_0b77f4: jmpr cc_UC,0x0b77fa
0b77f6  LAB_0b77f6: mov 0xcb38,0xff1e
0b77fa  LAB_0b77fa: mov 0xcb3a,r7
0b77fe  jmpa cc_UC,0x0b7926
0b7802  LAB_0b7802: mov r12,r8
0b7804  mov r13,0xcb24
0b7808  calls 0x09904a
0b780c  mov r12,r4
0b780e  mov r13,0x1ed8
0b7812  calls 0x0987fa
0b7816  mov 0xcb38,r4
0b781a  cmp r4,#0x1
0b781c  jmpr cc_SLE,0x0b7822
0b781e  jmpr cc_UC,0x0b7820
0b7820  LAB_0b7820: jmpr cc_UC,0x0b7828
0b7822  LAB_0b7822: mov r4,#0x1
0b7824  mov 0xcb38,r4
0b7828  LAB_0b7828: mov 0xcb3a,r8
0b782c  jmpa cc_UC,0x0b7926
0b7830  LAB_0b7830: cmp r7,0xcb24
0b7834  jmpr cc_SGE,0x0b7862
0b7836  mov r12,r7
0b7838  mov r13,0xcb24
0b783c  calls 0x09904a
0b7840  mov r12,r4
0b7842  mov r13,0x1eda
0b7846  calls 0x0987fa
0b784a  mov 0xcb38,r4
0b784e  cmp r4,#0xffff
0b7852  jmpr cc_SGE,0x0b7858
0b7854  jmpr cc_UC,0x0b7856
0b7856  LAB_0b7856: jmpr cc_UC,0x0b785c
0b7858  LAB_0b7858: mov 0xcb38,0xff1e
0b785c  LAB_0b785c: mov 0xcb3a,r7
0b7860  jmpr cc_UC,0x0b7926
0b7862  LAB_0b7862: mov r12,r8
0b7864  mov r13,0xcb24
0b7868  calls 0x09904a
0b786c  mov r12,r4
0b786e  mov r13,0x1eda
0b7872  calls 0x0987fa
0b7876  mov 0xcb38,r4
0b787a  cmp r4,#0x1
0b787c  jmpr cc_SLE,0x0b7882
0b787e  jmpr cc_UC,0x0b7880
0b7880  LAB_0b7880: jmpr cc_UC,0x0b7888
0b7882  LAB_0b7882: mov r4,#0x1
0b7884  mov 0xcb38,r4
0b7888  LAB_0b7888: mov 0xcb3a,r8
0b788c  jmpr cc_UC,0x0b7926
0b788e  LAB_0b788e: jnb 0xfd14.0xf,0x0b789c
0b7892  mov r4,0x20b8
0b7896  mov 0xcb3c,r4
0b789a  jmpr cc_UC,0x0b78a4
0b789c  LAB_0b789c: mov r4,0x20ba
0b78a0  mov 0xcb3c,r4
0b78a4  LAB_0b78a4: jnb 0xfd3c.0x7,0x0b78b2
0b78a8  mov r4,0xcb3a
0b78ac  cmp r4,0xcb3c
0b78b0  jmpr cc_EQ,0x0b7926
0b78b2  LAB_0b78b2: bset 0xfd3c.0x7
0b78b4  jnb 0xfd1c.0xc,0x0b78d4
0b78b8  mov r12,0xcb3c
0b78bc  mov r13,0xcb24
0b78c0  calls 0x09904a
0b78c4  mov r12,r4
0b78c6  mov r13,0x1ed8
0b78ca  calls 0x0987fa
0b78ce  mov 0xcb38,r4
0b78d2  jmpr cc_UC,0x0b78ee
0b78d4  LAB_0b78d4: mov r12,0xcb3c
0b78d8  mov r13,0xcb24
0b78dc  calls 0x09904a
0b78e0  mov r12,r4
0b78e2  mov r13,0x1eda
0b78e6  calls 0x0987fa
0b78ea  mov 0xcb38,r4
0b78ee  LAB_0b78ee: mov r4,0xcb24
0b78f2  cmp r4,0xcb3c
0b78f6  jmpr cc_SLE,0x0b790c
0b78f8  mov r5,0xcb38
0b78fc  cmp r5,#0xffff
0b7900  jmpr cc_SGE,0x0b7906
0b7902  jmpr cc_UC,0x0b7904
0b7904  LAB_0b7904: jmpr cc_UC,0x0b790a
0b7906  LAB_0b7906: mov 0xcb38,0xff1e
0b790a  LAB_0b790a: jmpr cc_UC,0x0b791e
0b790c  LAB_0b790c: mov r4,0xcb38
0b7910  cmp r4,#0x1
0b7912  jmpr cc_SLE,0x0b7918
0b7914  jmpr cc_UC,0x0b7916
0b7916  LAB_0b7916: jmpr cc_UC,0x0b791e
0b7918  LAB_0b7918: mov r4,#0x1
0b791a  mov 0xcb38,r4
0b791e  LAB_0b791e: mov r4,0xcb3c
0b7922  mov 0xcb3a,r4
0b7926  LAB_0b7926: jnb 0xfd3c.0x7,0x0b797c
0b792a  mov r12,0xcb3a
0b792e  mov r13,0xcb24
0b7932  calls 0x09905a
0b7936  mov [-r0],r4
0b7938  mov r4,0xcb38
0b793c  cmp r4,#0x0
0b793e  jmpr cc_SGE,0x0b794a
0b7940  jmpr cc_UC,0x0b7942
0b7942  LAB_0b7942: mov r4,0xcb38
0b7946  neg r4
0b7948  jmpr cc_UC,0x0b794e
0b794a  LAB_0b794a: mov r4,0xcb38
0b794e  LAB_0b794e: mov r5,[r0+]
0b7950  cmp r4,r5
0b7952  jmpr cc_C,0x0b7960
0b7954  mov r4,0xcb3a
0b7958  mov 0xcb24,r4
0b795c  bclr 0xfd3c.0x7
0b795e  jmpr cc_UC,0x0b7970
0b7960  LAB_0b7960: mov r12,0xcb24
0b7964  mov r13,0xcb38
0b7968  calls 0x0984b2
0b796c  mov 0xcb24,r4
0b7970  LAB_0b7970: mov r4,0xcb24
0b7974  mov 0xcb40,r4
0b7978  mov 0xcb3e,0xff1c
0b797c  LAB_0b797c: jb 0xfd3c.0xd,0x0b798e
0b7980  mov r4,0xcb24
0b7984  cmp r4,0xcb3c
0b7988  jmpr cc_EQ,0x0b798e
0b798a  bset 0xfd3c.0x2
0b798c  jmpr cc_UC,0x0b7990
0b798e  LAB_0b798e: bclr 0xfd3c.0x2
0b7990  LAB_0b7990: movbz r4,0xe181
0b7994  shl r4,#0x1
0b7996  movb 0xe181,RL4
0b799a  andb RL4,#0x1f
0b799e  movb 0xe181,RL4
0b79a2  movb RL5,#0x0
0b79a4  bmov r5.0x0,0xfd3c.0x2
0b79a8  orb 0xe181,RL5
0b79ac  mov r6,[r0+]
0b79ae  mov r7,[r0+]
0b79b0  mov r8,[r0+]
0b79b2  mov r9,[r0+]
0b79b4  rets
*/
