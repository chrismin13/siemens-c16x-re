// thr_tps_diag_and_area_5ms @ 0d644c  (3338 bytes)

/* 5 ms (0d5212) dual-TPS circuit/cross-plausibility/airflow-model diagnostic & normalization:
   checks TPS1/TPS2 bounds (0xF2114..0xF211A, BGA-updated), 16x16 angle-to-air map 0xFAB2A -> 0xF6FE
   vs MAF 0xD046, reports OBD faults 0x36..0x3D */

void thr_tps_diag_and_area_5ms(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  short sVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  ushort uVar11;
  ushort uVar12;
  ushort uVar13;
  uint uVar14;
  byte local_18;
  byte local_14;
  
  uVar13 = v_thr_misf_flags;
  if (((uVar13 & 0x20) != 0) && (uVar13 = v_thr_misf_flags, (uVar13 & 0x40) != 0)) goto LAB_0d7144;
  local_18 = 0;
  uVar13 = v_sens_pwr_flags;
  if ((uVar13 & 0x40) == 0) {
    local_18 = 0x10;
    uVar13 = v_tps1_adc;
    if (uVar13 < DAT_0f2116) {
      local_18 = 0x12;
    }
    else if (DAT_0f2114 < uVar13) {
      local_18 = 0x11;
    }
  }
  sVar1 = (short)(local_18 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092538 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092538 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if ((sVar1 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_092538 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((local_18 & 0xf) != 0)))) {
    obd_fault_report_deb(0x36,local_18,DAT_0f1746,DAT_0f179c,1);
  }
  uVar13 = PSW;
  uVar12 = PSW;
  PSW = uVar12 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
  uVar12 = PSW;
  uVar13 = DAT_00fd7c;
  DAT_00fd7c = uVar13 & 0xdfff | ((uVar12 & 0x40) >> 6) << 0xd;
  uVar12 = DAT_00f6f4;
  uVar13 = v_tps1_adc;
  if (uVar13 <= uVar12) {
    uVar3 = v_tps1_adc;
    DAT_00f6f4 = uVar3;
  }
  uVar11 = DAT_00f6f8;
  uVar13 = v_tps1_adc;
  uVar12 = v_tps1_adc;
  if (uVar11 == uVar12 || uVar11 < uVar13) {
    uVar3 = v_tps1_adc;
    DAT_00f6f8 = uVar3;
  }
  local_18 = 0;
  uVar13 = v_sens_pwr_flags;
  if ((uVar13 & 0x40) == 0) {
    local_18 = 0x10;
    uVar13 = v_tps2_adc;
    if (uVar13 < DAT_0f211a) {
      local_18 = 0x12;
    }
    else if (DAT_0f2118 < uVar13) {
      local_18 = 0x11;
    }
  }
  sVar1 = (short)(local_18 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092542 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092542 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if ((sVar1 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_092542 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((local_18 & 0xf) != 0)))) {
    obd_fault_report_deb(0x37,local_18,DAT_0f1747,DAT_0f179d,1);
  }
  uVar13 = PSW;
  uVar12 = PSW;
  PSW = uVar12 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
  uVar12 = PSW;
  uVar13 = DAT_00fd7c;
  DAT_00fd7c = uVar13 & 0xbfff | ((uVar12 & 0x40) >> 6) << 0xe;
  uVar12 = DAT_00f6f6;
  uVar13 = v_tps2_adc;
  if (uVar13 <= uVar12) {
    uVar3 = v_tps2_adc;
    DAT_00f6f6 = uVar3;
  }
  uVar11 = DAT_00f6fa;
  uVar13 = v_tps2_adc;
  uVar12 = v_tps2_adc;
  if (uVar11 == uVar12 || uVar11 < uVar13) {
    uVar3 = v_tps2_adc;
    DAT_00f6fa = uVar3;
  }
  uVar13 = DAT_00fd7c;
  if (((uVar13 & 0x2000) == 0) || (uVar13 = DAT_00fd7c, (uVar13 & 0x4000) == 0)) {
    uVar13 = PSW;
    PSW = uVar13 & 0xffbf;
  }
  else {
    uVar13 = PSW;
    PSW = uVar13 | 0x40;
  }
  uVar12 = PSW;
  uVar13 = DAT_00fd7e;
  DAT_00fd7e = uVar13 & 0xffdf | ((uVar12 & 0x40) >> 6) << 5;
  uVar13 = DAT_00f6e6;
  uVar12 = DAT_00f6e8;
  uVar11 = DAT_00f6e8;
  if (uVar13 == uVar11 || uVar13 < uVar12) {
    sVar6 = DAT_00f6e8;
    sVar1 = DAT_00f6e6;
    uVar13 = sVar6 - sVar1;
  }
  else {
    sVar1 = DAT_00f6e8;
    uVar13 = uVar13 - sVar1;
  }
  uVar12 = DAT_00f6fc;
  uVar11 = DAT_00f6fc;
  if (uVar13 != uVar11 && uVar12 <= uVar13) {
    DAT_00f6fc = uVar13;
  }
  local_18 = 0x10;
  local_14 = 0x10;
  if (((*(ushort *)((uint3)((ushort)PTR_DAT_092538 & 0x3fff) + 0xf0000) & 0xf) == 0) &&
     ((*(ushort *)((uint3)((ushort)PTR_DAT_092542 & 0x3fff) + 0xf0000) & 0xf) == 0)) {
    uVar12 = DAT_00fd78;
    if ((uVar12 & 0x4000) == 0) {
      if (DAT_0f205c < uVar13) {
        local_18 = 0x11;
      }
    }
    else if (DAT_0f205e < uVar13) {
      local_18 = 0x12;
    }
  }
  sVar1 = (short)(local_18 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092574 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092574 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if ((sVar1 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_092574 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((local_18 & 0xf) != 0)))) {
    obd_fault_report_deb(0x3c,local_18,DAT_0f1748,DAT_0f179e,1);
  }
  uVar12 = PSW;
  uVar11 = PSW;
  PSW = uVar11 & 0xffbf | ((uVar12 & 8) >> 3 ^ 1) << 6;
  uVar11 = PSW;
  uVar12 = DAT_00fd7c;
  DAT_00fd7c = uVar12 & 0x7fff | ((uVar11 & 0x40) >> 6) << 0xf;
  if ((((*(ushort *)((uint3)((ushort)PTR_DAT_092538 & 0x3fff) + 0xf0000) & 0xf) == 0) &&
      ((*(ushort *)((uint3)((ushort)PTR_DAT_092542 & 0x3fff) + 0xf0000) & 0xf) == 0)) &&
     (DAT_0f207c < uVar13)) {
    local_14 = 0x11;
  }
  sVar1 = (short)(local_14 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_09257e & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_09257e & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if ((sVar1 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_09257e & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((local_14 & 0xf) != 0)))) {
    obd_fault_report_deb(0x3d,local_14,DAT_0f1749,DAT_0f179f,1);
  }
  uVar12 = PSW;
  uVar11 = PSW;
  PSW = uVar11 & 0xffbf | ((uVar12 & 8) >> 3 ^ 1) << 6;
  uVar11 = PSW;
  uVar12 = DAT_00fd7e;
  DAT_00fd7e = uVar12 & 0xfffe | (uVar11 & 0x40) >> 6;
  uVar12 = v_thr_misf_flags;
  if ((uVar12 & 0x40) == 0) {
    local_18 = 0x10;
    local_14 = 0x10;
    uVar12 = DAT_00fd78;
    if ((uVar12 & 0x80) != 0) {
      local_18 = 0x11;
    }
    sVar1 = (short)(local_18 & 0x10) >> 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_09254c & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_09254c & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
    if ((sVar1 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_09254c & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((local_18 & 0xf) != 0)))) {
      obd_fault_report_deb(0x38,local_18,1,1,1);
    }
    uVar12 = PSW;
    uVar11 = PSW;
    PSW = uVar11 & 0xffbf | ((uVar12 & 8) >> 3 ^ 1) << 6;
    uVar11 = PSW;
    uVar12 = DAT_00fd7e;
    DAT_00fd7e = uVar12 & 0xfffd | ((uVar11 & 0x40) >> 6) << 1;
    uVar12 = DAT_00fd78;
    if ((uVar12 & 0x100) != 0) {
      local_14 = 0x11;
    }
    sVar1 = (short)(local_14 & 0x10) >> 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_092556 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_092556 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
    if ((sVar1 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_092556 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((local_14 & 0xf) != 0)))) {
      obd_fault_report_deb(0x39,local_14,1,1,1);
    }
    uVar12 = PSW;
    uVar11 = PSW;
    PSW = uVar11 & 0xffbf | ((uVar12 & 8) >> 3 ^ 1) << 6;
    uVar11 = PSW;
    uVar12 = DAT_00fd7e;
    DAT_00fd7e = uVar12 & 0xfffb | ((uVar11 & 0x40) >> 6) << 2;
    local_18 = 0;
    local_14 = 0;
    uVar12 = DAT_00fdaa;
    if ((((((uVar12 & 0x4000) == 0) || (uVar12 = v_eng_state_flags, (uVar12 & 0x8000) == 0)) ||
         (uVar12 = v_air_maf_fault_flags, (uVar12 & 0x100) != 0)) ||
        ((uVar12 = v_cam_flags_a, (uVar12 & 0x4000) != 0 ||
         (uVar12 = v_mon_flags_fd52, (uVar12 & 0x10) != 0)))) ||
       ((uVar12 = v_eng_run_time_100ms, uVar12 <= DAT_0f1e08 ||
        ((uVar12 = v_air_charge, DAT_0f1ba2 <= uVar12 ||
         ((*(ushort *)((uint3)((ushort)PTR_DAT_092574 & 0x3fff) + 0xf0000) & 0xf) == 0)))))) {
      DAT_00f40d = 0;
      DAT_00f40e = 0;
      DAT_00f706 = 0;
      DAT_00f708 = 0;
    }
    else {
      uVar2 = v_rpm_u8;
      lib_axis_set_a_u8(0x654,0x3d,uVar2);
      uVar11 = lib_split1d_u16((short)&DAT_0f1cc2,0x3f);
      uVar12 = DAT_00fd7e;
      if ((uVar12 & 8) == 0) {
        uVar12 = DAT_00f6e6;
        uVar5 = DAT_00f6e6;
        if (uVar11 == uVar5 || uVar11 < uVar12) goto LAB_0d6b20;
        local_18 = 0x10;
        uVar3 = v_air_p_ambient;
        lib_axis_set_a_u16(0x80,0x3d,uVar3);
        bVar7 = lib_split1d_u8(0x2b12,0x3e);
        uVar2 = v_iat;
        lib_axis_set_a_u8(0xc53,0x3d,uVar2);
        bVar8 = lib_split1d_u8(0x32de,0x3e);
        sVar1 = DAT_00cb74;
        bVar9 = lib_map1d_u8_x16(0x79b4,sVar1 + 0x136);
        uVar2 = DAT_00cc90;
        bVar10 = lib_map1d_u8_x8(0x79bc,uVar2);
        uVar2 = v_rpm_u8;
        lib_axis_set_a_u8(0x605,0x3d,uVar2);
        uVar3 = DAT_00f6e6;
        lib_axis_set_b_u16(0xd04,0x3d,uVar3);
        uVar13 = lib_split2d_u16(0x2b2a,0x3e,(ushort)bVar9 + (ushort)bVar10);
        uVar14 = lib_rt_mul_32x32((uint)((ushort)bVar7 * (ushort)bVar8) * (uint)uVar13 >> 0xe);
        sVar1 = (short)(uVar14 >> 7);
        if ((short)((uVar14 >> 7) >> 0x10) == 0 && sVar1 != -1) {
          v_thr_model_air = sVar1;
        }
        else {
          v_thr_model_air = 0xffff;
        }
        uVar13 = v_air_charge;
        uVar12 = v_thr_model_air;
        uVar5 = v_thr_model_air;
        if (uVar13 == uVar5 || uVar13 < uVar12) {
          sVar6 = v_thr_model_air;
          sVar1 = v_air_charge;
          uVar13 = sVar6 - sVar1;
        }
        else {
          sVar1 = v_thr_model_air;
          uVar13 = uVar13 - sVar1;
        }
        DAT_00f702 = (short)((uint)uVar13 * (uint)DAT_0f1b62 >> 0x10);
        uVar5 = DAT_00f706;
        uVar12 = DAT_00f702;
        if (CARRY2(uVar5,uVar12) || uVar5 + uVar12 == -1) {
          DAT_00f706 = 0xffff;
        }
        else {
          DAT_00f706 = uVar5 + uVar12;
        }
        if (DAT_00f40d < DAT_0f1f04) {
          DAT_00f40d = DAT_00f40d + 1;
        }
        else {
          uVar12 = DAT_00fd7c;
          if (((uVar12 & 0x8000) != 0) && (uVar12 = DAT_00f706, DAT_0f1b5e < uVar12)) {
            local_18 = 0x18;
          }
          DAT_00f40d = 0;
          DAT_00f706 = 0;
        }
      }
      else {
LAB_0d6b20:
        DAT_00f40d = 0;
        DAT_00f706 = 0;
      }
      uVar12 = DAT_00fd7e;
      if ((uVar12 & 0x10) == 0) {
        uVar12 = DAT_00f6e8;
        uVar5 = DAT_00f6e8;
        if (uVar11 != uVar5 && uVar12 <= uVar11) {
          local_14 = 0x10;
          uVar3 = v_air_p_ambient;
          lib_axis_set_a_u16(0x80,0x3d,uVar3,uVar13);
          bVar7 = lib_split1d_u8(0x2b12,0x3e);
          uVar2 = v_iat;
          lib_axis_set_a_u8(0xc53,0x3d,uVar2);
          bVar8 = lib_split1d_u8(0x32de,0x3e);
          sVar1 = DAT_00cb74;
          bVar9 = lib_map1d_u8_x16(0x79b4,sVar1 + 0x136);
          uVar2 = DAT_00cc90;
          bVar10 = lib_map1d_u8_x8(0x79bc,uVar2);
          uVar2 = v_rpm_u8;
          lib_axis_set_a_u8(0x605,0x3d,uVar2);
          uVar3 = DAT_00f6e8;
          lib_axis_set_b_u16(0xd04,0x3d,uVar3);
          uVar13 = lib_split2d_u16(0x2b2a,0x3e,(ushort)bVar9 + (ushort)bVar10);
          uVar14 = lib_rt_mul_32x32((uint)((ushort)bVar7 * (ushort)bVar8) * (uint)uVar13 >> 0xe);
          sVar1 = (short)(uVar14 >> 7);
          if ((short)((uVar14 >> 7) >> 0x10) == 0 && sVar1 != -1) {
            DAT_00f700 = sVar1;
          }
          else {
            DAT_00f700 = 0xffff;
          }
          uVar13 = v_air_charge;
          uVar12 = DAT_00f700;
          uVar11 = DAT_00f700;
          if (uVar13 == uVar11 || uVar13 < uVar12) {
            sVar6 = DAT_00f700;
            sVar1 = v_air_charge;
            uVar13 = sVar6 - sVar1;
          }
          else {
            sVar1 = DAT_00f700;
            uVar13 = uVar13 - sVar1;
          }
          DAT_00f704 = (short)((uint)uVar13 * (uint)DAT_0f1b62 >> 0x10);
          uVar11 = DAT_00f708;
          uVar12 = DAT_00f704;
          if (CARRY2(uVar11,uVar12) || uVar11 + uVar12 == -1) {
            DAT_00f708 = 0xffff;
          }
          else {
            DAT_00f708 = uVar11 + uVar12;
          }
          if (DAT_00f40e < DAT_0f1f04) {
            DAT_00f40e = DAT_00f40e + 1;
          }
          else {
            uVar12 = DAT_00fd7c;
            if (((uVar12 & 0x8000) != 0) && (uVar12 = DAT_00f708, DAT_0f1b5e < uVar12)) {
              local_14 = 0x18;
            }
            DAT_00f40e = 0;
            DAT_00f708 = 0;
          }
          goto LAB_0d6cfa;
        }
      }
      DAT_00f40e = 0;
      DAT_00f708 = 0;
    }
LAB_0d6cfa:
    sVar1 = (short)(local_18 & 0x10) >> 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_092560 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_092560 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
    if ((sVar1 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_092560 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((local_18 & 0xf) != 0)))) {
      obd_fault_report_deb(0x3a,local_18,1,1,1,uVar13);
    }
    uVar12 = PSW;
    uVar11 = PSW;
    PSW = uVar11 & 0xffbf | ((uVar12 & 8) >> 3 ^ 1) << 6;
    uVar11 = PSW;
    uVar12 = DAT_00fd7e;
    DAT_00fd7e = uVar12 & 0xfff7 | ((uVar11 & 0x40) >> 6) << 3;
    sVar1 = (short)(local_14 & 0x10) >> 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_09256a & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_09256a & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
    if ((sVar1 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_09256a & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((local_14 & 0xf) != 0)))) {
      obd_fault_report_deb(0x3b,local_14,1,1,1,uVar13);
    }
    uVar13 = PSW;
    uVar12 = PSW;
    PSW = uVar12 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
    uVar12 = PSW;
    uVar13 = DAT_00fd7e;
    DAT_00fd7e = uVar13 & 0xffef | ((uVar12 & 0x40) >> 6) << 4;
  }
  if ((((*(ushort *)((uint3)((ushort)PTR_DAT_092538 & 0x3fff) + 0xf0000) & 0xf) == 0) &&
      (uVar13 = v_sens_pwr_flags, (uVar13 & 0x40) == 0)) &&
     ((*(ushort *)((uint3)((ushort)PTR_DAT_09254c & 0x3fff) + 0xf0000) & 0xf) == 0)) {
    uVar13 = PSW;
    PSW = uVar13 & 0xffbf;
  }
  else {
    uVar13 = PSW;
    PSW = uVar13 | 0x40;
  }
  uVar12 = PSW;
  uVar13 = DAT_00fd7c;
  DAT_00fd7c = uVar13 & 0xfdff | ((uVar12 & 0x40) >> 6) << 9;
  uVar13 = DAT_00fd7c;
  if ((((uVar13 & 0x2000) == 0) && (uVar13 = v_imm_sec_flags, (uVar13 & 0x1000) == 0)) &&
     ((((uVar13 = DAT_00fd7c, (uVar13 & 0x8000) == 0 && (uVar13 = DAT_00fd7e, (uVar13 & 1) == 0)) ||
       (uVar13 = DAT_00fd7e, (uVar13 & 8) == 0)) &&
      ((uVar13 = DAT_00fd7e, (uVar13 & 2) == 0 || (uVar13 = DAT_00fd7e, (uVar13 & 4) != 0)))))) {
    uVar13 = PSW;
    PSW = uVar13 & 0xffbf;
  }
  else {
    uVar13 = PSW;
    PSW = uVar13 | 0x40;
  }
  uVar12 = PSW;
  uVar13 = DAT_00fd7c;
  DAT_00fd7c = uVar13 & 0xf7ff | ((uVar12 & 0x40) >> 6) << 0xb;
  if ((((*(ushort *)((uint3)((ushort)PTR_DAT_092542 & 0x3fff) + 0xf0000) & 0xf) == 0) &&
      (uVar13 = v_sens_pwr_flags, (uVar13 & 0x40) == 0)) &&
     ((*(ushort *)((uint3)((ushort)PTR_DAT_092556 & 0x3fff) + 0xf0000) & 0xf) == 0)) {
    uVar13 = PSW;
    PSW = uVar13 & 0xffbf;
  }
  else {
    uVar13 = PSW;
    PSW = uVar13 | 0x40;
  }
  uVar12 = PSW;
  uVar13 = DAT_00fd7c;
  DAT_00fd7c = uVar13 & 0xfbff | ((uVar12 & 0x40) >> 6) << 10;
  uVar13 = DAT_00fd7c;
  if (((((uVar13 & 0x4000) == 0) && (uVar13 = v_imm_sec_flags, (uVar13 & 0x1000) == 0)) &&
      (((uVar13 = DAT_00fd7c, (uVar13 & 0x8000) == 0 && (uVar13 = DAT_00fd7e, (uVar13 & 1) == 0)) ||
       (uVar13 = DAT_00fd7e, (uVar13 & 0x10) == 0)))) &&
     ((uVar13 = DAT_00fd7e, (uVar13 & 4) == 0 || (uVar13 = DAT_00fd7e, (uVar13 & 2) != 0)))) {
    uVar13 = PSW;
    PSW = uVar13 & 0xffbf;
  }
  else {
    uVar13 = PSW;
    PSW = uVar13 | 0x40;
  }
  uVar12 = PSW;
  uVar13 = DAT_00fd7c;
  DAT_00fd7c = uVar13 & 0xefff | ((uVar12 & 0x40) >> 6) << 0xc;
  uVar13 = DAT_00fd78;
  if ((((uVar13 & 0x8000) == 0) && (uVar13 = v_thr_misf_flags, (uVar13 & 0x200) == 0)) &&
     (uVar13 = v_mon_state_flags, (uVar13 & 0x80) == 0)) {
    uVar13 = PSW;
    PSW = uVar13 & 0xffbf;
  }
  else {
    uVar13 = PSW;
    PSW = uVar13 | 0x40;
  }
  uVar13 = PSW;
  uVar13 = (uVar13 & 0x40) >> 6;
  uVar12 = DAT_00fd7c;
  if ((((uVar12 & 0x1000) == 0) || (uVar12 = DAT_00fd7c, (uVar12 & 0x800) != 0)) ||
     ((uVar13 != 0 ||
      ((uVar12 = DAT_00fd7e, (uVar12 & 1) != 0 && (uVar12 = DAT_00fd7e, (uVar12 & 0x10) == 0)))))) {
    uVar12 = DAT_00fd7e;
    DAT_00fd7e = uVar12 & 0xff7f;
  }
  else {
    uVar12 = DAT_00fd7e;
    DAT_00fd7e = uVar12 | 0x80;
  }
  uVar12 = DAT_00fd7c;
  if (((((uVar12 & 0x800) == 0) || (uVar12 = DAT_00fd7c, (uVar12 & 0x1000) != 0)) || (uVar13 != 0))
     || ((uVar12 = DAT_00fd7e, (uVar12 & 1) != 0 && (uVar12 = DAT_00fd7e, (uVar12 & 8) == 0)))) {
    uVar12 = DAT_00fd7e;
    DAT_00fd7e = uVar12 & 0xfeff;
  }
  else {
    uVar12 = DAT_00fd7e;
    DAT_00fd7e = uVar12 | 0x100;
  }
  uVar12 = DAT_00fd7c;
  if (((((uVar12 & 0x8000) == 0) || (uVar12 = DAT_00fd7c, (uVar12 & 0x800) != 0)) ||
      ((uVar12 = DAT_00fd7c, (uVar12 & 0x1000) != 0 ||
       (((uVar13 != 0 || (uVar12 = DAT_00fd7e, (uVar12 & 1) != 0)) ||
        (uVar12 = DAT_00fd7e, (uVar12 & 8) != 0)))))) || (uVar12 = DAT_00fd7e, (uVar12 & 0x10) != 0)
     ) {
    uVar12 = DAT_00fd7e;
    DAT_00fd7e = uVar12 & 0xffbf;
  }
  else {
    uVar12 = DAT_00fd7e;
    DAT_00fd7e = uVar12 | 0x40;
  }
  uVar12 = DAT_00fd7c;
  if (((((uVar12 & 0x800) == 0) || (uVar12 = DAT_00fd7c, (uVar12 & 0x1000) == 0)) && (uVar13 == 0))
     && (((uVar13 = DAT_00fd7e, (uVar13 & 1) == 0 || (uVar13 = DAT_00fd7e, (uVar13 & 8) != 0)) ||
         (uVar13 = DAT_00fd7e, (uVar13 & 0x10) != 0)))) {
    uVar13 = DAT_00fd7e;
    DAT_00fd7e = uVar13 & 0xfdff;
  }
  else {
    uVar13 = DAT_00fd7e;
    DAT_00fd7e = uVar13 | 0x200;
  }
  uVar2 = DAT_00e7c6;
  switch(uVar2) {
  case 0:
    uVar13 = DAT_00fd7c;
    DAT_00fd7c = uVar13 | 0x100;
    uVar13 = DAT_00fd7e;
    if ((uVar13 & 0x40) != 0) {
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 | 0x20;
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 & 0xfeff;
      sys_triple8_write(0xe7c6,0xe7c7,0xe7c8,3);
    }
    uVar13 = DAT_00fd7e;
    if ((uVar13 & 0x100) != 0) {
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 | 0x10;
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 & 0xfeff;
      sys_triple8_write(0xe7c6,0xe7c7,0xe7c8,2);
    }
    uVar13 = DAT_00fd7e;
    if ((uVar13 & 0x80) != 0) {
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 | 0x40;
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 & 0xfeff;
      sys_triple8_write(0xe7c6,0xe7c7,0xe7c8,1);
    }
    uVar13 = DAT_00fd7e;
    if ((uVar13 & 0x200) != 0) {
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 | 0x80;
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 & 0xfeff;
      sys_triple8_write(0xe7c6,0xe7c7,0xe7c8,4);
    }
    break;
  case 1:
    uVar13 = DAT_00fd7c;
    DAT_00fd7c = uVar13 | 0x40;
    uVar13 = DAT_00fd7e;
    if ((uVar13 & 0x200) != 0) {
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 | 0x80;
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 & 0xffbf;
      sys_triple8_write(0xe7c6,0xe7c7,0xe7c8,4);
    }
    break;
  case 2:
    uVar13 = DAT_00fd7c;
    DAT_00fd7c = uVar13 | 0x10;
    uVar13 = DAT_00fd7e;
    if ((uVar13 & 0x200) != 0) {
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 | 0x80;
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 & 0xffef;
      sys_triple8_write(0xe7c6,0xe7c7,0xe7c8,4);
    }
    break;
  case 3:
    uVar13 = DAT_00fd7c;
    DAT_00fd7c = uVar13 | 0x20;
    uVar13 = DAT_00fd7e;
    if ((uVar13 & 0x100) != 0) {
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 | 0x10;
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 & 0xffdf;
      sys_triple8_write(0xe7c6,0xe7c7,0xe7c8,2);
    }
    uVar13 = DAT_00fd7e;
    if ((uVar13 & 0x80) != 0) {
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 | 0x40;
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 & 0xffdf;
      sys_triple8_write(0xe7c6,0xe7c7,0xe7c8,1);
    }
    uVar13 = DAT_00fd7e;
    if ((uVar13 & 0x200) != 0) {
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 | 0x80;
      uVar13 = DAT_00fd7c;
      DAT_00fd7c = uVar13 & 0xffdf;
      sys_triple8_write(0xe7c6,0xe7c7,0xe7c8,4);
    }
    break;
  case 4:
    uVar13 = DAT_00fd7c;
    DAT_00fd7c = uVar13 | 0x80;
    break;
  default:
    sys_triple8_write(0xe7c6,0xe7c7,0xe7c8,0);
    uVar13 = DAT_00fd7c;
    DAT_00fd7c = uVar13 | 0x100;
    uVar13 = DAT_00fd7c;
    DAT_00fd7c = uVar13 & 0xffbf;
    uVar13 = DAT_00fd7c;
    DAT_00fd7c = uVar13 & 0xffdf;
    uVar13 = DAT_00fd7c;
    DAT_00fd7c = uVar13 & 0xffef;
    uVar13 = DAT_00fd7c;
    DAT_00fd7c = uVar13 & 0xff7f;
  }
  uVar13 = v_tps1_adc;
  DAT_00f40a = (byte)(uVar13 >> 2);
  sVar1 = v_tps2_adc;
  DAT_00f409 = (byte)(0x3ffU - sVar1 >> 2);
  uVar13 = DAT_00fd7c;
  DAT_00f40b = DAT_00f409;
  if ((uVar13 & 0x40) == 0) {
    uVar13 = DAT_00fd7c;
    DAT_00f409 = DAT_00f40a;
    if ((uVar13 & 0x10) == 0) {
      uVar13 = DAT_00fd7c;
      if ((uVar13 & 0x20) == 0) {
        uVar3 = v_tps1_adc;
        uVar4 = v_thr_nvm_stop1_lo;
        uVar13 = lib_sub_sat_u16(uVar3,uVar4);
      }
      else {
        uVar4 = v_thr_nvm_stop2_lo;
        uVar3 = v_tps2_adc;
        uVar12 = lib_sub_sat_u16(uVar4,uVar3);
        uVar3 = v_tps1_adc;
        uVar4 = v_thr_nvm_stop1_lo;
        uVar13 = lib_sub_sat_u16(uVar3,uVar4);
        if (uVar13 <= uVar12) {
          uVar13 = uVar12;
        }
        DAT_00f409 = DAT_00f40a;
        if (DAT_00f40a <= DAT_00f40b) {
          DAT_00f409 = DAT_00f40b;
        }
      }
    }
    else {
      uVar3 = v_tps1_adc;
      uVar4 = v_thr_nvm_stop1_lo;
      uVar13 = lib_sub_sat_u16(uVar3,uVar4);
    }
  }
  else {
    uVar4 = v_thr_nvm_stop2_lo;
    uVar3 = v_tps2_adc;
    uVar13 = lib_sub_sat_u16(uVar4,uVar3);
  }
  DAT_00f40c = (undefined1)(uVar13 >> 2);
LAB_0d7144:
  uVar3 = PSW;
  uVar13 = DAT_00fd7c;
  uVar12 = PSW;
  PSW = uVar12 & 0xffbf | ((uVar13 & 0x80) >> 7) << 6;
  return;
}


/* ---- disassembly ----
0d644c  mov [-r0],r9
0d644e  mov [-r0],r8
0d6450  mov [-r0],r7
0d6452  mov [-r0],r6
0d6454  sub r0,#0x10
0d6458  jnb 0xfd0e.0x5,0x0d6464
0d645c  jnb 0xfd0e.0x6,0x0d6464
0d6460  jmpa cc_UC,0x0d7144
0d6464  LAB_0d6464: movb RL4,#0x0
0d6466  movb [r0],RL4
0d6468  jb 0xfd86.0x6,0x0d6490
0d646c  movb RL5,#0x10
0d6470  movb [r0],RL5
0d6472  mov r4,0xd2f6
0d6476  cmp r4,0x2116
0d647a  jmpr cc_C,0x0d648a
0d647c  cmp r4,0x2114
0d6480  jmpr cc_ULE,0x0d6490
0d6482  movb RL4,#0x11
0d6486  movb [r0],RL4
0d6488  jmpr cc_UC,0x0d6490
0d648a  LAB_0d648a: movb RL4,#0x12
0d648e  movb [r0],RL4
0d6490  LAB_0d6490: movb RL4,[r0]
0d6492  movbz r4,RL4
0d6494  and r4,#0x10
0d6498  ashr r4,#0x4
0d649a  mov r5,0x6538
0d649e  and r4,#0x1
0d64a0  shl r4,#0x4
0d64a2  mov r2,[r5]
0d64a4  and r2,#0xffef
0d64a8  or r2,r4
0d64aa  shr r4,#0x4
0d64ac  mov [r5],r2
0d64ae  cmp r4,#0x0
0d64b0  jmpr cc_EQ,0x0d64f8
0d64b2  jmpr cc_UC,0x0d64b4
0d64b4  LAB_0d64b4: mov r4,0x6538
0d64b8  mov r5,[r4]
0d64ba  jnb r5.0x9,0x0d64d2
0d64be  jmpr cc_UC,0x0d64c0
0d64c0  LAB_0d64c0: movb RL4,[r0]
0d64c2  movbz r4,RL4
0d64c4  and r4,#0xf
0d64c8  cmp r4,#0x0
0d64ca  jmpr cc_NE,0x0d64d2
0d64cc  jmpr cc_UC,0x0d64ce
0d64ce  LAB_0d64ce: movb RL4,#0x0
0d64d0  jmpr cc_UC,0x0d64f4
0d64d2  LAB_0d64d2: mov r4,#0x1
0d64d4  mov [-r0],r4
0d64d6  mov r12,#0x36
0d64da  movb RL4,[r0+#0x2]
0d64de  movbz r13,RL4
0d64e0  movbz r14,0x1746
0d64e4  movbz r15,0x179c
0d64e8  calls 0x0ae28c
0d64ec  add r0,#0x2
0d64ee  movb RL4,#0x0
0d64f0  bmov r4.0x0,0xff10.0x6
0d64f4  LAB_0d64f4: movbs r4,RL4
0d64f6  jmpr cc_UC,0x0d6504
0d64f8  LAB_0d64f8: mov r4,0x6538
0d64fc  mov r5,[r4]
0d64fe  shr r5,#0x8
0d6500  and r5,#0x1
0d6502  mov r4,r5
0d6504  LAB_0d6504: cmp r4,#0x0
0d6506  bmovn 0xff10.0x6,0xff10.0x3
0d650a  bmov 0xfd7c.0xd,0xff10.0x6
0d650e  mov r4,0xf6f4
0d6512  cmp r4,0xd2f6
0d6516  jmpr cc_NC,0x0d651c
0d6518  jmpr cc_UC,0x0d651a
0d651a  LAB_0d651a: jmpr cc_UC,0x0d6524
0d651c  LAB_0d651c: mov r4,0xd2f6
0d6520  mov 0xf6f4,r4
0d6524  LAB_0d6524: mov r4,0xf6f8
0d6528  cmp r4,0xd2f6
0d652c  jmpr cc_ULE,0x0d6532
0d652e  jmpr cc_UC,0x0d6530
0d6530  LAB_0d6530: jmpr cc_UC,0x0d653a
0d6532  LAB_0d6532: mov r4,0xd2f6
0d6536  mov 0xf6f8,r4
0d653a  LAB_0d653a: movb RL4,#0x0
0d653c  movb [r0],RL4
0d653e  jb 0xfd86.0x6,0x0d6566
0d6542  movb RL5,#0x10
0d6546  movb [r0],RL5
0d6548  mov r4,0xd2f8
0d654c  cmp r4,0x211a
0d6550  jmpr cc_C,0x0d6560
0d6552  cmp r4,0x2118
0d6556  jmpr cc_ULE,0x0d6566
0d6558  movb RL4,#0x11
0d655c  movb [r0],RL4
0d655e  jmpr cc_UC,0x0d6566
0d6560  LAB_0d6560: movb RL4,#0x12
0d6564  movb [r0],RL4
0d6566  LAB_0d6566: movb RL4,[r0]
0d6568  movbz r4,RL4
0d656a  and r4,#0x10
0d656e  ashr r4,#0x4
0d6570  mov r5,0x6542
0d6574  and r4,#0x1
0d6576  shl r4,#0x4
0d6578  mov r2,[r5]
0d657a  and r2,#0xffef
0d657e  or r2,r4
0d6580  shr r4,#0x4
0d6582  mov [r5],r2
0d6584  cmp r4,#0x0
0d6586  jmpr cc_EQ,0x0d65ce
0d6588  jmpr cc_UC,0x0d658a
0d658a  LAB_0d658a: mov r4,0x6542
0d658e  mov r5,[r4]
0d6590  jnb r5.0x9,0x0d65a8
0d6594  jmpr cc_UC,0x0d6596
0d6596  LAB_0d6596: movb RL4,[r0]
0d6598  movbz r4,RL4
0d659a  and r4,#0xf
0d659e  cmp r4,#0x0
0d65a0  jmpr cc_NE,0x0d65a8
0d65a2  jmpr cc_UC,0x0d65a4
0d65a4  LAB_0d65a4: movb RL4,#0x0
0d65a6  jmpr cc_UC,0x0d65ca
0d65a8  LAB_0d65a8: mov r4,#0x1
0d65aa  mov [-r0],r4
0d65ac  mov r12,#0x37
0d65b0  movb RL4,[r0+#0x2]
0d65b4  movbz r13,RL4
0d65b6  movbz r14,0x1747
0d65ba  movbz r15,0x179d
0d65be  calls 0x0ae28c
0d65c2  add r0,#0x2
0d65c4  movb RL4,#0x0
0d65c6  bmov r4.0x0,0xff10.0x6
0d65ca  LAB_0d65ca: movbs r4,RL4
0d65cc  jmpr cc_UC,0x0d65da
0d65ce  LAB_0d65ce: mov r4,0x6542
0d65d2  mov r5,[r4]
0d65d4  shr r5,#0x8
0d65d6  and r5,#0x1
0d65d8  mov r4,r5
0d65da  LAB_0d65da: cmp r4,#0x0
0d65dc  bmovn 0xff10.0x6,0xff10.0x3
0d65e0  bmov 0xfd7c.0xe,0xff10.0x6
0d65e4  mov r4,0xf6f6
0d65e8  cmp r4,0xd2f8
0d65ec  jmpr cc_NC,0x0d65f2
0d65ee  jmpr cc_UC,0x0d65f0
0d65f0  LAB_0d65f0: jmpr cc_UC,0x0d65fa
0d65f2  LAB_0d65f2: mov r4,0xd2f8
0d65f6  mov 0xf6f6,r4
0d65fa  LAB_0d65fa: mov r4,0xf6fa
0d65fe  cmp r4,0xd2f8
0d6602  jmpr cc_ULE,0x0d6608
0d6604  jmpr cc_UC,0x0d6606
0d6606  LAB_0d6606: jmpr cc_UC,0x0d6610
0d6608  LAB_0d6608: mov r4,0xd2f8
0d660c  mov 0xf6fa,r4
0d6610  LAB_0d6610: jnb 0xfd7c.0xd,0x0d6620
0d6614  jmpr cc_UC,0x0d6616
0d6616  LAB_0d6616: jnb 0xfd7c.0xe,0x0d6620
0d661a  jmpr cc_UC,0x0d661c
0d661c  LAB_0d661c: bset 0xff10.0x6
0d661e  jmpr cc_UC,0x0d6622
0d6620  LAB_0d6620: bclr 0xff10.0x6
0d6622  LAB_0d6622: bmov 0xfd7e.0x5,0xff10.0x6
0d6626  mov r4,0xf6e6
0d662a  cmp r4,0xf6e8
0d662e  jmpr cc_ULE,0x0d663a
0d6630  sub r4,0xf6e8
0d6634  mov [r0+#0x2],r4
0d6638  jmpr cc_UC,0x0d6646
0d663a  LAB_0d663a: mov r4,0xf6e8
0d663e  sub r4,0xf6e6
0d6642  mov [r0+#0x2],r4
0d6646  LAB_0d6646: mov r4,[r0+#0x2]
0d664a  cmp r4,0xf6fc
0d664e  jmpr cc_ULE,0x0d6654
0d6650  mov 0xf6fc,r4
0d6654  LAB_0d6654: movb RL4,#0x10
0d6658  movb [r0],RL4
0d665a  movb RL5,#0x10
0d665e  movb [r0+#0x4],RL5
0d6662  mov r4,0x6538
0d6666  mov r5,[r4]
0d6668  and r5,#0xf
0d666c  cmp r5,#0x0
0d666e  jmpr cc_NE,0x0d66a4
0d6670  mov r5,0x6542
0d6674  mov r2,[r5]
0d6676  and r2,#0xf
0d667a  cmp r2,#0x0
0d667c  jmpr cc_NE,0x0d66a4
0d667e  jnb 0xfd78.0xe,0x0d6694
0d6682  mov r2,[r0+#0x2]
0d6686  cmp r2,0x205e
0d668a  jmpr cc_ULE,0x0d66a4
0d668c  movb RL4,#0x12
0d6690  movb [r0],RL4
0d6692  jmpr cc_UC,0x0d66a4
0d6694  LAB_0d6694: mov r4,[r0+#0x2]
0d6698  cmp r4,0x205c
0d669c  jmpr cc_ULE,0x0d66a4
0d669e  movb RL4,#0x11
0d66a2  movb [r0],RL4
0d66a4  LAB_0d66a4: movb RL4,[r0]
0d66a6  movbz r4,RL4
0d66a8  and r4,#0x10
0d66ac  ashr r4,#0x4
0d66ae  mov r5,0x6574
0d66b2  and r4,#0x1
0d66b4  shl r4,#0x4
0d66b6  mov r2,[r5]
0d66b8  and r2,#0xffef
0d66bc  or r2,r4
0d66be  shr r4,#0x4
0d66c0  mov [r5],r2
0d66c2  cmp r4,#0x0
0d66c4  jmpr cc_EQ,0x0d670c
0d66c6  jmpr cc_UC,0x0d66c8
0d66c8  LAB_0d66c8: mov r4,0x6574
0d66cc  mov r5,[r4]
0d66ce  jnb r5.0x9,0x0d66e6
0d66d2  jmpr cc_UC,0x0d66d4
0d66d4  LAB_0d66d4: movb RL4,[r0]
0d66d6  movbz r4,RL4
0d66d8  and r4,#0xf
0d66dc  cmp r4,#0x0
0d66de  jmpr cc_NE,0x0d66e6
0d66e0  jmpr cc_UC,0x0d66e2
0d66e2  LAB_0d66e2: movb RL4,#0x0
0d66e4  jmpr cc_UC,0x0d6708
0d66e6  LAB_0d66e6: mov r4,#0x1
0d66e8  mov [-r0],r4
0d66ea  mov r12,#0x3c
0d66ee  movb RL4,[r0+#0x2]
0d66f2  movbz r13,RL4
0d66f4  movbz r14,0x1748
0d66f8  movbz r15,0x179e
0d66fc  calls 0x0ae28c
0d6700  add r0,#0x2
0d6702  movb RL4,#0x0
0d6704  bmov r4.0x0,0xff10.0x6
0d6708  LAB_0d6708: movbs r4,RL4
0d670a  jmpr cc_UC,0x0d6718
0d670c  LAB_0d670c: mov r4,0x6574
0d6710  mov r5,[r4]
0d6712  shr r5,#0x8
0d6714  and r5,#0x1
0d6716  mov r4,r5
0d6718  LAB_0d6718: cmp r4,#0x0
0d671a  bmovn 0xff10.0x6,0xff10.0x3
0d671e  bmov 0xfd7c.0xf,0xff10.0x6
0d6722  mov r4,0x6538
0d6726  mov r5,[r4]
0d6728  and r5,#0xf
0d672c  cmp r5,#0x0
0d672e  jmpr cc_NE,0x0d6750
0d6730  mov r5,0x6542
0d6734  mov r2,[r5]
0d6736  and r2,#0xf
0d673a  cmp r2,#0x0
0d673c  jmpr cc_NE,0x0d6750
0d673e  mov r2,[r0+#0x2]
0d6742  cmp r2,0x207c
0d6746  jmpr cc_ULE,0x0d6750
0d6748  movb RL4,#0x11
0d674c  movb [r0+#0x4],RL4
0d6750  LAB_0d6750: movb RL4,[r0+#0x4]
0d6754  movbz r4,RL4
0d6756  and r4,#0x10
0d675a  ashr r4,#0x4
0d675c  mov r5,0x657e
0d6760  and r4,#0x1
0d6762  shl r4,#0x4
0d6764  mov r2,[r5]
0d6766  and r2,#0xffef
0d676a  or r2,r4
0d676c  shr r4,#0x4
0d676e  mov [r5],r2
0d6770  cmp r4,#0x0
0d6772  jmpr cc_EQ,0x0d67bc
0d6774  jmpr cc_UC,0x0d6776
0d6776  LAB_0d6776: mov r4,0x657e
0d677a  mov r5,[r4]
0d677c  jnb r5.0x9,0x0d6796
0d6780  jmpr cc_UC,0x0d6782
0d6782  LAB_0d6782: movb RL4,[r0+#0x4]
0d6786  movbz r4,RL4
0d6788  and r4,#0xf
0d678c  cmp r4,#0x0
0d678e  jmpr cc_NE,0x0d6796
0d6790  jmpr cc_UC,0x0d6792
0d6792  LAB_0d6792: movb RL4,#0x0
0d6794  jmpr cc_UC,0x0d67b8
0d6796  LAB_0d6796: mov r4,#0x1
0d6798  mov [-r0],r4
0d679a  mov r12,#0x3d
0d679e  movb RL4,[r0+#0x6]
0d67a2  movbz r13,RL4
0d67a4  movbz r14,0x1749
0d67a8  movbz r15,0x179f
0d67ac  calls 0x0ae28c
0d67b0  add r0,#0x2
0d67b2  movb RL4,#0x0
0d67b4  bmov r4.0x0,0xff10.0x6
0d67b8  LAB_0d67b8: movbs r4,RL4
0d67ba  jmpr cc_UC,0x0d67c8
0d67bc  LAB_0d67bc: mov r4,0x657e
0d67c0  mov r5,[r4]
0d67c2  shr r5,#0x8
0d67c4  and r5,#0x1
0d67c6  mov r4,r5
0d67c8  LAB_0d67c8: cmp r4,#0x0
0d67ca  bmovn 0xff10.0x6,0xff10.0x3
0d67ce  bmov 0xfd7e.0x0,0xff10.0x6
0d67d2  jnb 0xfd0e.0x6,0x0d67da
0d67d6  jmpa cc_UC,0x0d6df2
0d67da  LAB_0d67da: movb RL4,#0x10
0d67de  movb [r0],RL4
0d67e0  movb RL5,#0x10
0d67e4  movb [r0+#0x4],RL5
0d67e8  jnb 0xfd78.0x7,0x0d67f2
0d67ec  movb RL3,#0x11
0d67f0  movb [r0],RL3
0d67f2  LAB_0d67f2: movb RL4,[r0]
0d67f4  movbz r4,RL4
0d67f6  and r4,#0x10
0d67fa  ashr r4,#0x4
0d67fc  mov r5,0x654c
0d6800  and r4,#0x1
0d6802  shl r4,#0x4
0d6804  mov r2,[r5]
0d6806  and r2,#0xffef
0d680a  or r2,r4
0d680c  shr r4,#0x4
0d680e  mov [r5],r2
0d6810  cmp r4,#0x0
0d6812  jmpr cc_EQ,0x0d6856
0d6814  jmpr cc_UC,0x0d6816
0d6816  LAB_0d6816: mov r4,0x654c
0d681a  mov r5,[r4]
0d681c  jnb r5.0x9,0x0d6834
0d6820  jmpr cc_UC,0x0d6822
0d6822  LAB_0d6822: movb RL4,[r0]
0d6824  movbz r4,RL4
0d6826  and r4,#0xf
0d682a  cmp r4,#0x0
0d682c  jmpr cc_NE,0x0d6834
0d682e  jmpr cc_UC,0x0d6830
0d6830  LAB_0d6830: movb RL4,#0x0
0d6832  jmpr cc_UC,0x0d6852
0d6834  LAB_0d6834: mov r4,#0x1
0d6836  mov [-r0],r4
0d6838  mov r12,#0x38
0d683c  movb RL4,[r0+#0x2]
0d6840  movbz r13,RL4
0d6842  mov r14,#0x1
0d6844  mov r15,#0x1
0d6846  calls 0x0ae28c
0d684a  add r0,#0x2
0d684c  movb RL4,#0x0
0d684e  bmov r4.0x0,0xff10.0x6
0d6852  LAB_0d6852: movbs r4,RL4
0d6854  jmpr cc_UC,0x0d6862
0d6856  LAB_0d6856: mov r4,0x654c
0d685a  mov r5,[r4]
0d685c  shr r5,#0x8
0d685e  and r5,#0x1
0d6860  mov r4,r5
0d6862  LAB_0d6862: cmp r4,#0x0
0d6864  bmovn 0xff10.0x6,0xff10.0x3
0d6868  bmov 0xfd7e.0x1,0xff10.0x6
0d686c  jnb 0xfd78.0x8,0x0d6878
0d6870  movb RL4,#0x11
0d6874  movb [r0+#0x4],RL4
0d6878  LAB_0d6878: movb RL4,[r0+#0x4]
0d687c  movbz r4,RL4
0d687e  and r4,#0x10
0d6882  ashr r4,#0x4
0d6884  mov r5,0x6556
0d6888  and r4,#0x1
0d688a  shl r4,#0x4
0d688c  mov r2,[r5]
0d688e  and r2,#0xffef
0d6892  or r2,r4
0d6894  shr r4,#0x4
0d6896  mov [r5],r2
0d6898  cmp r4,#0x0
0d689a  jmpr cc_EQ,0x0d68e0
0d689c  jmpr cc_UC,0x0d689e
0d689e  LAB_0d689e: mov r4,0x6556
0d68a2  mov r5,[r4]
0d68a4  jnb r5.0x9,0x0d68be
0d68a8  jmpr cc_UC,0x0d68aa
0d68aa  LAB_0d68aa: movb RL4,[r0+#0x4]
0d68ae  movbz r4,RL4
0d68b0  and r4,#0xf
0d68b4  cmp r4,#0x0
0d68b6  jmpr cc_NE,0x0d68be
0d68b8  jmpr cc_UC,0x0d68ba
0d68ba  LAB_0d68ba: movb RL4,#0x0
0d68bc  jmpr cc_UC,0x0d68dc
0d68be  LAB_0d68be: mov r4,#0x1
0d68c0  mov [-r0],r4
0d68c2  mov r12,#0x39
0d68c6  movb RL4,[r0+#0x6]
0d68ca  movbz r13,RL4
0d68cc  mov r14,#0x1
0d68ce  mov r15,#0x1
0d68d0  calls 0x0ae28c
0d68d4  add r0,#0x2
0d68d6  movb RL4,#0x0
0d68d8  bmov r4.0x0,0xff10.0x6
0d68dc  LAB_0d68dc: movbs r4,RL4
0d68de  jmpr cc_UC,0x0d68ec
0d68e0  LAB_0d68e0: mov r4,0x6556
0d68e4  mov r5,[r4]
0d68e6  shr r5,#0x8
0d68e8  and r5,#0x1
0d68ea  mov r4,r5
0d68ec  LAB_0d68ec: cmp r4,#0x0
0d68ee  bmovn 0xff10.0x6,0xff10.0x3
0d68f2  bmov 0xfd7e.0x2,0xff10.0x6
0d68f6  movb RL4,#0x0
0d68f8  movb [r0],RL4
0d68fa  movb RL5,#0x0
0d68fc  movb [r0+#0x4],RL5
0d6900  jb 0xfdaa.0xe,0x0d6908
0d6904  jmpa cc_UC,0x0d6cea
0d6908  LAB_0d6908: jb 0xfd30.0xf,0x0d6910
0d690c  jmpa cc_UC,0x0d6cea
0d6910  LAB_0d6910: jnb 0xfd50.0x8,0x0d6918
0d6914  jmpa cc_UC,0x0d6cea
0d6918  LAB_0d6918: jnb 0xfd40.0xe,0x0d6920
0d691c  jmpa cc_UC,0x0d6cea
0d6920  LAB_0d6920: jnb 0xfd52.0x4,0x0d6928
0d6924  jmpa cc_UC,0x0d6cea
0d6928  LAB_0d6928: movbz r4,0x1e08
0d692c  cmp r4,0xc92a
0d6930  jmpa cc_NC,0x0d6cea
0d6934  mov r4,0xd046
0d6938  cmp r4,0x1ba2
0d693c  jmpa cc_NC,0x0d6cea
0d6940  mov r5,0x6574
0d6944  mov r2,[r5]
0d6946  and r2,#0xf
0d694a  cmp r2,#0x0
0d694c  jmpa cc_EQ,0x0d6cea
0d6950  mov r12,#0x654
0d6954  mov r13,#0x3d
0d6958  movbz r14,0xe2c0
0d695c  calls 0x0973ea
0d6960  mov r12,#0x1cc2
0d6964  mov r13,#0x3f
0d6968  calls 0x0975b4
0d696c  mov [r0+#0xe],r4
0d6970  jnb 0xfd7e.0x3,0x0d6978
0d6974  jmpa cc_UC,0x0d6b20
0d6978  LAB_0d6978: cmp r4,0xf6e6
0d697c  jmpa cc_ULE,0x0d6b20
0d6980  movb RL4,#0x10
0d6984  movb [r0],RL4
0d6986  mov r12,#0x80
0d698a  mov r13,#0x3d
0d698e  mov r14,0xd0d8
0d6992  calls 0x09749e
0d6996  mov r12,#0x2b12
0d699a  mov r13,#0x3e
0d699e  calls 0x0975ec
0d69a2  movb [r0+#0xc],RL4
0d69a6  mov r12,#0xc53
0d69aa  mov r13,#0x3d
0d69ae  movbz r14,0xe311
0d69b2  calls 0x0973ea
0d69b6  mov r12,#0x32de
0d69ba  mov r13,#0x3e
0d69be  calls 0x0975ec
0d69c2  movb RL6,RL4
0d69c4  movb RL4,[r0+#0xc]
0d69c8  movbz r4,RL4
0d69ca  movbz r5,RL6
0d69cc  mul r4,r5
0d69ce  mov r4,0xfe0e
0d69d2  mov [r0+#0x2],r4
0d69d6  mov r12,#0x79b4
0d69da  mov r13,0xcb74
0d69de  add r13,#0x136
0d69e2  calls 0x098116
0d69e6  movb [r0+#0xc],RL4
0d69ea  mov r12,#0x79bc
0d69ee  movbz r13,0xcc90
0d69f2  calls 0x0979ca
0d69f6  movb RL6,RL4
0d69f8  movb RL4,[r0+#0xc]
0d69fc  movbz r4,RL4
0d69fe  movbz r5,RL6
0d6a00  add r4,r5
0d6a02  mov [r0+#0xa],r4
0d6a06  mov r12,#0x605
0d6a0a  mov r13,#0x3d
0d6a0e  movbz r14,0xe2c0
0d6a12  calls 0x0973ea
0d6a16  mov r12,#0xd04
0d6a1a  mov r13,#0x3d
0d6a1e  mov r14,0xf6e6
0d6a22  calls 0x097440
0d6a26  mov r12,#0x2b2a
0d6a2a  mov r13,#0x3e
0d6a2e  calls 0x0974f2
0d6a32  mov r7,r4
0d6a34  mov r4,[r0+#0x2]
0d6a38  mulu r4,r7
0d6a3a  mov r5,0xfe0c
0d6a3e  mov r4,0xfe0e
0d6a42  mov r2,r5
0d6a44  shr r4,#0xe
0d6a46  shr r5,#0xe
0d6a48  shl r2,#0x2
0d6a4a  or r4,r2
0d6a4c  mov [r0+#0x6],r4
0d6a50  mov [r0+#0x8],r5
0d6a54  mov r10,[r0+#0xa]
0d6a58  mov r11,#0x0
0d6a5a  calls 0x0df5ea
0d6a5e  mov r2,r5
0d6a60  shr r4,#0x7
0d6a62  shr r5,#0x7
0d6a64  shl r2,#0x9
0d6a66  or r4,r2
0d6a68  mov [r0+#0x6],r4
0d6a6c  mov [r0+#0x8],r5
0d6a70  sub r4,#0xffff
0d6a74  subc r5,#0x0
0d6a76  jmpr cc_C,0x0d6a7e
0d6a78  mov 0xf6fe,0xff1e
0d6a7c  jmpr cc_UC,0x0d6a86
0d6a7e  LAB_0d6a7e: mov r4,[r0+#0x6]
0d6a82  mov 0xf6fe,r4
0d6a86  LAB_0d6a86: mov r4,0xd046
0d6a8a  cmp r4,0xf6fe
0d6a8e  jmpr cc_ULE,0x0d6a9a
0d6a90  sub r4,0xf6fe
0d6a94  mov [r0+#0x2],r4
0d6a98  jmpr cc_UC,0x0d6aa6
0d6a9a  LAB_0d6a9a: mov r4,0xf6fe
0d6a9e  sub r4,0xd046
0d6aa2  mov [r0+#0x2],r4
0d6aa6  LAB_0d6aa6: mov r4,[r0+#0x2]
0d6aaa  mov r2,0x1b62
0d6aae  mulu r4,r2
0d6ab0  mov r5,0xfe0c
0d6ab4  mov r4,0xfe0e
0d6ab8  mov r4,r5
0d6aba  mov r5,0xff1c
0d6abe  mov 0xf702,r4
0d6ac2  mov r4,0xf706
0d6ac6  mov r5,#0x0
0d6ac8  mov r10,0xf702
0d6acc  mov r11,#0x0
0d6ace  add r4,r10
0d6ad0  addc r5,r11
0d6ad2  mov [r0+#0x6],r4
0d6ad6  mov [r0+#0x8],r5
0d6ada  sub r4,#0xffff
0d6ade  subc r5,#0x0
0d6ae0  jmpr cc_C,0x0d6ae8
0d6ae2  mov 0xf706,0xff1e
0d6ae6  jmpr cc_UC,0x0d6af0
0d6ae8  LAB_0d6ae8: mov r4,[r0+#0x6]
0d6aec  mov 0xf706,r4
0d6af0  LAB_0d6af0: movb RL4,0xf40d
0d6af4  cmpb RL4,0x1f04
0d6af8  jmpr cc_NC,0x0d6b02
0d6afa  addb RL4,#0x1
0d6afc  movb 0xf40d,RL4
0d6b00  jmpr cc_UC,0x0d6b28
0d6b02  LAB_0d6b02: jnb 0xfd7c.0xf,0x0d6b16
0d6b06  mov r4,0xf706
0d6b0a  cmp r4,0x1b5e
0d6b0e  jmpr cc_ULE,0x0d6b16
0d6b10  movb RL4,#0x18
0d6b14  movb [r0],RL4
0d6b16  LAB_0d6b16: movb 0xf40d,0xff1c
0d6b1a  mov 0xf706,0xff1c
0d6b1e  jmpr cc_UC,0x0d6b28
0d6b20  LAB_0d6b20: movb 0xf40d,0xff1c
0d6b24  mov 0xf706,0xff1c
0d6b28  LAB_0d6b28: jnb 0xfd7e.0x4,0x0d6b30
0d6b2c  jmpa cc_UC,0x0d6ce0
0d6b30  LAB_0d6b30: mov r4,[r0+#0xe]
0d6b34  cmp r4,0xf6e8
0d6b38  jmpa cc_ULE,0x0d6ce0
0d6b3c  movb RL4,#0x10
0d6b40  movb [r0+#0x4],RL4
0d6b44  mov r12,#0x80
0d6b48  mov r13,#0x3d
0d6b4c  mov r14,0xd0d8
0d6b50  calls 0x09749e
0d6b54  mov r12,#0x2b12
0d6b58  mov r13,#0x3e
0d6b5c  calls 0x0975ec
0d6b60  movb [r0+#0xc],RL4
0d6b64  mov r12,#0xc53
0d6b68  mov r13,#0x3d
0d6b6c  movbz r14,0xe311
0d6b70  calls 0x0973ea
0d6b74  mov r12,#0x32de
0d6b78  mov r13,#0x3e
0d6b7c  calls 0x0975ec
0d6b80  movb RL6,RL4
0d6b82  movb RL4,[r0+#0xc]
0d6b86  movbz r4,RL4
0d6b88  movbz r5,RL6
0d6b8a  mul r4,r5
0d6b8c  mov r4,0xfe0e
0d6b90  mov [r0+#0x2],r4
0d6b94  mov r12,#0x79b4
0d6b98  mov r13,0xcb74
0d6b9c  add r13,#0x136
0d6ba0  calls 0x098116
0d6ba4  movb [r0+#0xc],RL4
0d6ba8  mov r12,#0x79bc
0d6bac  movbz r13,0xcc90
0d6bb0  calls 0x0979ca
0d6bb4  movb RL6,RL4
0d6bb6  movb RL4,[r0+#0xc]
0d6bba  movbz r4,RL4
0d6bbc  movbz r5,RL6
0d6bbe  add r4,r5
0d6bc0  mov [r0+#0xa],r4
0d6bc4  mov r12,#0x605
0d6bc8  mov r13,#0x3d
0d6bcc  movbz r14,0xe2c0
0d6bd0  calls 0x0973ea
0d6bd4  mov r12,#0xd04
0d6bd8  mov r13,#0x3d
0d6bdc  mov r14,0xf6e8
0d6be0  calls 0x097440
0d6be4  mov r12,#0x2b2a
0d6be8  mov r13,#0x3e
0d6bec  calls 0x0974f2
0d6bf0  mov r8,r4
0d6bf2  mov r4,[r0+#0x2]
0d6bf6  mulu r4,r8
0d6bf8  mov r5,0xfe0c
0d6bfc  mov r4,0xfe0e
0d6c00  mov r2,r5
0d6c02  shr r4,#0xe
0d6c04  shr r5,#0xe
0d6c06  shl r2,#0x2
0d6c08  or r4,r2
0d6c0a  mov [r0+#0x6],r4
0d6c0e  mov [r0+#0x8],r5
0d6c12  mov r10,[r0+#0xa]
0d6c16  mov r11,#0x0
0d6c18  calls 0x0df5ea
0d6c1c  mov r2,r5
0d6c1e  shr r4,#0x7
0d6c20  shr r5,#0x7
0d6c22  shl r2,#0x9
0d6c24  or r4,r2
0d6c26  mov [r0+#0x6],r4
0d6c2a  mov [r0+#0x8],r5
0d6c2e  sub r4,#0xffff
0d6c32  subc r5,#0x0
0d6c34  jmpr cc_C,0x0d6c3c
0d6c36  mov 0xf700,0xff1e
0d6c3a  jmpr cc_UC,0x0d6c44
0d6c3c  LAB_0d6c3c: mov r4,[r0+#0x6]
0d6c40  mov 0xf700,r4
0d6c44  LAB_0d6c44: mov r4,0xd046
0d6c48  cmp r4,0xf700
0d6c4c  jmpr cc_ULE,0x0d6c58
0d6c4e  sub r4,0xf700
0d6c52  mov [r0+#0x2],r4
0d6c56  jmpr cc_UC,0x0d6c64
0d6c58  LAB_0d6c58: mov r4,0xf700
0d6c5c  sub r4,0xd046
0d6c60  mov [r0+#0x2],r4
0d6c64  LAB_0d6c64: mov r4,[r0+#0x2]
0d6c68  mov r2,0x1b62
0d6c6c  mulu r4,r2
0d6c6e  mov r5,0xfe0c
0d6c72  mov r4,0xfe0e
0d6c76  mov r4,r5
0d6c78  mov r5,0xff1c
0d6c7c  mov 0xf704,r4
0d6c80  mov r4,0xf708
0d6c84  mov r5,#0x0
0d6c86  mov r10,0xf704
0d6c8a  mov r11,#0x0
0d6c8c  add r4,r10
0d6c8e  addc r5,r11
0d6c90  mov [r0+#0x6],r4
0d6c94  mov [r0+#0x8],r5
0d6c98  sub r4,#0xffff
0d6c9c  subc r5,#0x0
0d6c9e  jmpr cc_C,0x0d6ca6
0d6ca0  mov 0xf708,0xff1e
0d6ca4  jmpr cc_UC,0x0d6cae
0d6ca6  LAB_0d6ca6: mov r4,[r0+#0x6]
0d6caa  mov 0xf708,r4
0d6cae  LAB_0d6cae: movb RL4,0xf40e
0d6cb2  cmpb RL4,0x1f04
0d6cb6  jmpr cc_NC,0x0d6cc0
0d6cb8  addb RL4,#0x1
0d6cba  movb 0xf40e,RL4
0d6cbe  jmpr cc_UC,0x0d6cfa
0d6cc0  LAB_0d6cc0: jnb 0xfd7c.0xf,0x0d6cd6
0d6cc4  mov r4,0xf708
0d6cc8  cmp r4,0x1b5e
0d6ccc  jmpr cc_ULE,0x0d6cd6
0d6cce  movb RL4,#0x18
0d6cd2  movb [r0+#0x4],RL4
0d6cd6  LAB_0d6cd6: movb 0xf40e,0xff1c
0d6cda  mov 0xf708,0xff1c
0d6cde  jmpr cc_UC,0x0d6cfa
0d6ce0  LAB_0d6ce0: movb 0xf40e,0xff1c
0d6ce4  mov 0xf708,0xff1c
0d6ce8  jmpr cc_UC,0x0d6cfa
0d6cea  LAB_0d6cea: movb 0xf40d,0xff1c
0d6cee  movb 0xf40e,0xff1c
0d6cf2  mov 0xf706,0xff1c
0d6cf6  mov 0xf708,0xff1c
0d6cfa  LAB_0d6cfa: movb RL4,[r0]
0d6cfc  movbz r4,RL4
0d6cfe  and r4,#0x10
0d6d02  ashr r4,#0x4
0d6d04  mov r5,0x6560
0d6d08  and r4,#0x1
0d6d0a  shl r4,#0x4
0d6d0c  mov r2,[r5]
0d6d0e  and r2,#0xffef
0d6d12  or r2,r4
0d6d14  shr r4,#0x4
0d6d16  mov [r5],r2
0d6d18  cmp r4,#0x0
0d6d1a  jmpr cc_EQ,0x0d6d5e
0d6d1c  jmpr cc_UC,0x0d6d1e
0d6d1e  LAB_0d6d1e: mov r4,0x6560
0d6d22  mov r5,[r4]
0d6d24  jnb r5.0x9,0x0d6d3c
0d6d28  jmpr cc_UC,0x0d6d2a
0d6d2a  LAB_0d6d2a: movb RL4,[r0]
0d6d2c  movbz r4,RL4
0d6d2e  and r4,#0xf
0d6d32  cmp r4,#0x0
0d6d34  jmpr cc_NE,0x0d6d3c
0d6d36  jmpr cc_UC,0x0d6d38
0d6d38  LAB_0d6d38: movb RL4,#0x0
0d6d3a  jmpr cc_UC,0x0d6d5a
0d6d3c  LAB_0d6d3c: mov r4,#0x1
0d6d3e  mov [-r0],r4
0d6d40  mov r12,#0x3a
0d6d44  movb RL4,[r0+#0x2]
0d6d48  movbz r13,RL4
0d6d4a  mov r14,#0x1
0d6d4c  mov r15,#0x1
0d6d4e  calls 0x0ae28c
0d6d52  add r0,#0x2
0d6d54  movb RL4,#0x0
0d6d56  bmov r4.0x0,0xff10.0x6
0d6d5a  LAB_0d6d5a: movbs r4,RL4
0d6d5c  jmpr cc_UC,0x0d6d6a
0d6d5e  LAB_0d6d5e: mov r4,0x6560
0d6d62  mov r5,[r4]
0d6d64  shr r5,#0x8
0d6d66  and r5,#0x1
0d6d68  mov r4,r5
0d6d6a  LAB_0d6d6a: cmp r4,#0x0
0d6d6c  bmovn 0xff10.0x6,0xff10.0x3
0d6d70  bmov 0xfd7e.0x3,0xff10.0x6
0d6d74  movb RL4,[r0+#0x4]
0d6d78  movbz r4,RL4
0d6d7a  and r4,#0x10
0d6d7e  ashr r4,#0x4
0d6d80  mov r5,0x656a
0d6d84  and r4,#0x1
0d6d86  shl r4,#0x4
0d6d88  mov r2,[r5]
0d6d8a  and r2,#0xffef
0d6d8e  or r2,r4
0d6d90  shr r4,#0x4
0d6d92  mov [r5],r2
0d6d94  cmp r4,#0x0
0d6d96  jmpr cc_EQ,0x0d6ddc
0d6d98  jmpr cc_UC,0x0d6d9a
0d6d9a  LAB_0d6d9a: mov r4,0x656a
0d6d9e  mov r5,[r4]
0d6da0  jnb r5.0x9,0x0d6dba
0d6da4  jmpr cc_UC,0x0d6da6
0d6da6  LAB_0d6da6: movb RL4,[r0+#0x4]
0d6daa  movbz r4,RL4
0d6dac  and r4,#0xf
0d6db0  cmp r4,#0x0
0d6db2  jmpr cc_NE,0x0d6dba
0d6db4  jmpr cc_UC,0x0d6db6
0d6db6  LAB_0d6db6: movb RL4,#0x0
0d6db8  jmpr cc_UC,0x0d6dd8
0d6dba  LAB_0d6dba: mov r4,#0x1
0d6dbc  mov [-r0],r4
0d6dbe  mov r12,#0x3b
0d6dc2  movb RL4,[r0+#0x6]
0d6dc6  movbz r13,RL4
0d6dc8  mov r14,#0x1
0d6dca  mov r15,#0x1
0d6dcc  calls 0x0ae28c
0d6dd0  add r0,#0x2
0d6dd2  movb RL4,#0x0
0d6dd4  bmov r4.0x0,0xff10.0x6
0d6dd8  LAB_0d6dd8: movbs r4,RL4
0d6dda  jmpr cc_UC,0x0d6de8
0d6ddc  LAB_0d6ddc: mov r4,0x656a
0d6de0  mov r5,[r4]
0d6de2  shr r5,#0x8
0d6de4  and r5,#0x1
0d6de6  mov r4,r5
0d6de8  LAB_0d6de8: cmp r4,#0x0
0d6dea  bmovn 0xff10.0x6,0xff10.0x3
0d6dee  bmov 0xfd7e.0x4,0xff10.0x6
0d6df2  LAB_0d6df2: mov r4,0x6538
0d6df6  mov r5,[r4]
0d6df8  and r5,#0xf
0d6dfc  cmp r5,#0x0
0d6dfe  jmpr cc_NE,0x0d6e18
0d6e00  jmpr cc_UC,0x0d6e02
0d6e02  LAB_0d6e02: jb 0xfd86.0x6,0x0d6e18
0d6e06  jmpr cc_UC,0x0d6e08
0d6e08  LAB_0d6e08: mov r4,0x654c
0d6e0c  mov r5,[r4]
0d6e0e  and r5,#0xf
0d6e12  cmp r5,#0x0
0d6e14  jmpr cc_NE,0x0d6e18
0d6e16  jmpr cc_UC,0x0d6e1c
0d6e18  LAB_0d6e18: bset 0xff10.0x6
0d6e1a  jmpr cc_UC,0x0d6e1e
0d6e1c  LAB_0d6e1c: bclr 0xff10.0x6
0d6e1e  LAB_0d6e1e: bmov 0xfd7c.0x9,0xff10.0x6
0d6e22  jb 0xfd7c.0xd,0x0d6e4c
0d6e26  jmpr cc_UC,0x0d6e28
0d6e28  LAB_0d6e28: jb 0xfdfe.0xc,0x0d6e4c
0d6e2c  jmpr cc_UC,0x0d6e2e
0d6e2e  LAB_0d6e2e: jb 0xfd7c.0xf,0x0d6e3a
0d6e32  jmpr cc_UC,0x0d6e34
0d6e34  LAB_0d6e34: jb 0xfd7e.0x0,0x0d6e3a
0d6e38  jmpr cc_UC,0x0d6e40
0d6e3a  LAB_0d6e3a: jb 0xfd7e.0x3,0x0d6e4c
0d6e3e  jmpr cc_UC,0x0d6e40
0d6e40  LAB_0d6e40: jnb 0xfd7e.0x1,0x0d6e50
0d6e44  jmpr cc_UC,0x0d6e46
0d6e46  LAB_0d6e46: jb 0xfd7e.0x2,0x0d6e50
0d6e4a  jmpr cc_UC,0x0d6e4c
0d6e4c  LAB_0d6e4c: bset 0xff10.0x6
0d6e4e  jmpr cc_UC,0x0d6e52
0d6e50  LAB_0d6e50: bclr 0xff10.0x6
0d6e52  LAB_0d6e52: bmov 0xfd7c.0xb,0xff10.0x6
0d6e56  mov r4,0x6542
0d6e5a  mov r5,[r4]
0d6e5c  and r5,#0xf
0d6e60  cmp r5,#0x0
0d6e62  jmpr cc_NE,0x0d6e7c
0d6e64  jmpr cc_UC,0x0d6e66
0d6e66  LAB_0d6e66: jb 0xfd86.0x6,0x0d6e7c
0d6e6a  jmpr cc_UC,0x0d6e6c
0d6e6c  LAB_0d6e6c: mov r4,0x6556
0d6e70  mov r5,[r4]
0d6e72  and r5,#0xf
0d6e76  cmp r5,#0x0
0d6e78  jmpr cc_NE,0x0d6e7c
0d6e7a  jmpr cc_UC,0x0d6e80
0d6e7c  LAB_0d6e7c: bset 0xff10.0x6
0d6e7e  jmpr cc_UC,0x0d6e82
0d6e80  LAB_0d6e80: bclr 0xff10.0x6
0d6e82  LAB_0d6e82: bmov 0xfd7c.0xa,0xff10.0x6
0d6e86  jb 0xfd7c.0xe,0x0d6eb0
0d6e8a  jmpr cc_UC,0x0d6e8c
0d6e8c  LAB_0d6e8c: jb 0xfdfe.0xc,0x0d6eb0
0d6e90  jmpr cc_UC,0x0d6e92
0d6e92  LAB_0d6e92: jb 0xfd7c.0xf,0x0d6e9e
0d6e96  jmpr cc_UC,0x0d6e98
0d6e98  LAB_0d6e98: jb 0xfd7e.0x0,0x0d6e9e
0d6e9c  jmpr cc_UC,0x0d6ea4
0d6e9e  LAB_0d6e9e: jb 0xfd7e.0x4,0x0d6eb0
0d6ea2  jmpr cc_UC,0x0d6ea4
0d6ea4  LAB_0d6ea4: jnb 0xfd7e.0x2,0x0d6eb4
0d6ea8  jmpr cc_UC,0x0d6eaa
0d6eaa  LAB_0d6eaa: jb 0xfd7e.0x1,0x0d6eb4
0d6eae  jmpr cc_UC,0x0d6eb0
0d6eb0  LAB_0d6eb0: bset 0xff10.0x6
0d6eb2  jmpr cc_UC,0x0d6eb6
0d6eb4  LAB_0d6eb4: bclr 0xff10.0x6
0d6eb6  LAB_0d6eb6: bmov 0xfd7c.0xc,0xff10.0x6
0d6eba  jb 0xfd78.0xf,0x0d6ecc
0d6ebe  jmpr cc_UC,0x0d6ec0
0d6ec0  LAB_0d6ec0: jb 0xfd0e.0x9,0x0d6ecc
0d6ec4  jmpr cc_UC,0x0d6ec6
0d6ec6  LAB_0d6ec6: jb 0xfd5a.0x7,0x0d6ecc
0d6eca  jmpr cc_UC,0x0d6ed0
0d6ecc  LAB_0d6ecc: bset 0xff10.0x6
0d6ece  jmpr cc_UC,0x0d6ed2
0d6ed0  LAB_0d6ed0: bclr 0xff10.0x6
0d6ed2  LAB_0d6ed2: bmov r9.0x0,0xff10.0x6
0d6ed6  jnb 0xfd7c.0xc,0x0d6eee
0d6eda  jb 0xfd7c.0xb,0x0d6eee
0d6ede  jb r9.0x0,0x0d6eee
0d6ee2  jnb 0xfd7e.0x0,0x0d6eea
0d6ee6  jnb 0xfd7e.0x4,0x0d6eee
0d6eea  LAB_0d6eea: bset 0xfd7e.0x7
0d6eec  jmpr cc_UC,0x0d6ef0
0d6eee  LAB_0d6eee: bclr 0xfd7e.0x7
0d6ef0  LAB_0d6ef0: jnb 0xfd7c.0xb,0x0d6f08
0d6ef4  jb 0xfd7c.0xc,0x0d6f08
0d6ef8  jb r9.0x0,0x0d6f08
0d6efc  jnb 0xfd7e.0x0,0x0d6f04
0d6f00  jnb 0xfd7e.0x3,0x0d6f08
0d6f04  LAB_0d6f04: bset 0xfd7e.0x8
0d6f06  jmpr cc_UC,0x0d6f0a
0d6f08  LAB_0d6f08: bclr 0xfd7e.0x8
0d6f0a  LAB_0d6f0a: jnb 0xfd7c.0xf,0x0d6f2a
0d6f0e  jb 0xfd7c.0xb,0x0d6f2a
0d6f12  jb 0xfd7c.0xc,0x0d6f2a
0d6f16  jb r9.0x0,0x0d6f2a
0d6f1a  jb 0xfd7e.0x0,0x0d6f2a
0d6f1e  jb 0xfd7e.0x3,0x0d6f2a
0d6f22  jb 0xfd7e.0x4,0x0d6f2a
0d6f26  bset 0xfd7e.0x6
0d6f28  jmpr cc_UC,0x0d6f2c
0d6f2a  LAB_0d6f2a: bclr 0xfd7e.0x6
0d6f2c  LAB_0d6f2c: jnb 0xfd7c.0xb,0x0d6f34
0d6f30  jb 0xfd7c.0xc,0x0d6f44
0d6f34  LAB_0d6f34: jb r9.0x0,0x0d6f44
0d6f38  jnb 0xfd7e.0x0,0x0d6f48
0d6f3c  jb 0xfd7e.0x3,0x0d6f48
0d6f40  jb 0xfd7e.0x4,0x0d6f48
0d6f44  LAB_0d6f44: bset 0xfd7e.0x9
0d6f46  jmpr cc_UC,0x0d6f4a
0d6f48  LAB_0d6f48: bclr 0xfd7e.0x9
0d6f4a  LAB_0d6f4a: movb RL4,0xe7c6
0d6f4e  cmpb RL4,#0x4
0d6f50  default: jmpa cc_UGT,0x0d705e
0d6f54  movbz r4,RL4
0d6f56  shl r4,#0x1
0d6f58  add r4,#0x79c4
0d6f5c  mov r4,[r4]
0d6f5e  switchD: jmpi cc_UC,[r4]
0d6f60  caseD_0: bset 0xfd7c.0x8
0d6f62  jnb 0xfd7e.0x6,0x0d6f7c
0d6f66  bset 0xfd7c.0x5
0d6f68  bclr 0xfd7c.0x8
0d6f6a  mov r12,#0xe7c6
0d6f6e  mov r13,#0xe7c7
0d6f72  mov r14,#0xe7c8
0d6f76  mov r15,#0x3
0d6f78  calls 0x09aab2
0d6f7c  LAB_0d6f7c: jnb 0xfd7e.0x8,0x0d6f96
0d6f80  bset 0xfd7c.0x4
0d6f82  bclr 0xfd7c.0x8
0d6f84  mov r12,#0xe7c6
0d6f88  mov r13,#0xe7c7
0d6f8c  mov r14,#0xe7c8
0d6f90  mov r15,#0x2
0d6f92  calls 0x09aab2
0d6f96  LAB_0d6f96: jnb 0xfd7e.0x7,0x0d6fb0
0d6f9a  bset 0xfd7c.0x6
0d6f9c  bclr 0xfd7c.0x8
0d6f9e  mov r12,#0xe7c6
0d6fa2  mov r13,#0xe7c7
0d6fa6  mov r14,#0xe7c8
0d6faa  mov r15,#0x1
0d6fac  calls 0x09aab2
0d6fb0  LAB_0d6fb0: jnb 0xfd7e.0x9,0x0d707a
0d6fb4  bset 0xfd7c.0x7
0d6fb6  bclr 0xfd7c.0x8
0d6fb8  mov r12,#0xe7c6
0d6fbc  mov r13,#0xe7c7
0d6fc0  mov r14,#0xe7c8
0d6fc4  mov r15,#0x4
0d6fc6  calls 0x09aab2
0d6fca  jmpr cc_UC,0x0d707a
0d6fcc  caseD_1: bset 0xfd7c.0x6
0d6fce  jnb 0xfd7e.0x9,0x0d707a
0d6fd2  bset 0xfd7c.0x7
0d6fd4  bclr 0xfd7c.0x6
0d6fd6  mov r12,#0xe7c6
0d6fda  mov r13,#0xe7c7
0d6fde  mov r14,#0xe7c8
0d6fe2  mov r15,#0x4
0d6fe4  calls 0x09aab2
0d6fe8  jmpr cc_UC,0x0d707a
0d6fea  caseD_2: bset 0xfd7c.0x4
0d6fec  jnb 0xfd7e.0x9,0x0d707a
0d6ff0  bset 0xfd7c.0x7
0d6ff2  bclr 0xfd7c.0x4
0d6ff4  mov r12,#0xe7c6
0d6ff8  mov r13,#0xe7c7
0d6ffc  mov r14,#0xe7c8
0d7000  mov r15,#0x4
0d7002  calls 0x09aab2
0d7006  jmpr cc_UC,0x0d707a
0d7008  caseD_3: bset 0xfd7c.0x5
0d700a  jnb 0xfd7e.0x8,0x0d7024
0d700e  bset 0xfd7c.0x4
0d7010  bclr 0xfd7c.0x5
0d7012  mov r12,#0xe7c6
0d7016  mov r13,#0xe7c7
0d701a  mov r14,#0xe7c8
0d701e  mov r15,#0x2
0d7020  calls 0x09aab2
0d7024  LAB_0d7024: jnb 0xfd7e.0x7,0x0d703e
0d7028  bset 0xfd7c.0x6
0d702a  bclr 0xfd7c.0x5
0d702c  mov r12,#0xe7c6
0d7030  mov r13,#0xe7c7
0d7034  mov r14,#0xe7c8
0d7038  mov r15,#0x1
0d703a  calls 0x09aab2
0d703e  LAB_0d703e: jnb 0xfd7e.0x9,0x0d707a
0d7042  bset 0xfd7c.0x7
0d7044  bclr 0xfd7c.0x5
0d7046  mov r12,#0xe7c6
0d704a  mov r13,#0xe7c7
0d704e  mov r14,#0xe7c8
0d7052  mov r15,#0x4
0d7054  calls 0x09aab2
0d7058  jmpr cc_UC,0x0d707a
0d705a  caseD_4: bset 0xfd7c.0x7
0d705c  jmpr cc_UC,0x0d707a
0d705e  LAB_0d705e: mov r12,#0xe7c6
0d7062  mov r13,#0xe7c7
0d7066  mov r14,#0xe7c8
0d706a  mov r15,#0x0
0d706c  calls 0x09aab2
0d7070  bset 0xfd7c.0x8
0d7072  bclr 0xfd7c.0x6
0d7074  bclr 0xfd7c.0x5
0d7076  bclr 0xfd7c.0x4
0d7078  bclr 0xfd7c.0x7
0d707a  LAB_0d707a: mov r4,0xd2f6
0d707e  shr r4,#0x2
0d7080  movb 0xf40a,RL4
0d7084  movb 0xf409,RL4
0d7088  mov r4,#0x3ff
0d708c  sub r4,0xd2f8
0d7090  shr r4,#0x2
0d7092  movb 0xf40b,RL4
0d7096  jnb 0xfd7c.0x6,0x0d70b0
0d709a  movb 0xf409,RL4
0d709e  mov r12,0xe782
0d70a2  mov r13,0xd2f8
0d70a6  calls 0x09909e
0d70aa  mov [r0+#0xa],r4
0d70ae  jmpr cc_UC,0x0d713a
0d70b0  LAB_0d70b0: jnb 0xfd7c.0x4,0x0d70ce
0d70b4  movb RL4,0xf40a
0d70b8  movb 0xf409,RL4
0d70bc  mov r12,0xd2f6
0d70c0  mov r13,0xe780
0d70c4  calls 0x09909e
0d70c8  mov [r0+#0xa],r4
0d70cc  jmpr cc_UC,0x0d713a
0d70ce  LAB_0d70ce: jnb 0xfd7c.0x5,0x0d7122
0d70d2  mov r12,0xe782
0d70d6  mov r13,0xd2f8
0d70da  calls 0x09909e
0d70de  mov [r0+#0x2],r4
0d70e2  mov r12,0xd2f6
0d70e6  mov r13,0xe780
0d70ea  calls 0x09909e
0d70ee  mov [r0+#0xa],r4
0d70f2  mov r5,[r0+#0x2]
0d70f6  cmp r4,r5
0d70f8  jmpr cc_ULE,0x0d70fe
0d70fa  jmpr cc_UC,0x0d70fc
0d70fc  LAB_0d70fc: jmpr cc_UC,0x0d7106
0d70fe  LAB_0d70fe: mov r4,[r0+#0x2]
0d7102  mov [r0+#0xa],r4
0d7106  LAB_0d7106: movb RL4,0xf40a
0d710a  cmpb RL4,0xf40b
0d710e  jmpr cc_ULE,0x0d7118
0d7110  jmpr cc_UC,0x0d7112
0d7112  LAB_0d7112: movb RL4,0xf40a
0d7116  jmpr cc_UC,0x0d711c
0d7118  LAB_0d7118: movb RL4,0xf40b
0d711c  LAB_0d711c: movb 0xf409,RL4
0d7120  jmpr cc_UC,0x0d713a
0d7122  LAB_0d7122: movb RL4,0xf40a
0d7126  movb 0xf409,RL4
0d712a  mov r12,0xd2f6
0d712e  mov r13,0xe780
0d7132  calls 0x09909e
0d7136  mov [r0+#0xa],r4
0d713a  LAB_0d713a: mov r4,[r0+#0xa]
0d713e  shr r4,#0x2
0d7140  movb 0xf40c,RL4
0d7144  LAB_0d7144: bmov 0xff10.0x6,0xfd7c.0x7
0d7148  add r0,#0x10
0d714c  mov r6,[r0+]
0d714e  mov r7,[r0+]
0d7150  mov r8,[r0+]
0d7152  mov r9,[r0+]
0d7154  rets
*/
