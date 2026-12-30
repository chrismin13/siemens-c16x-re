// drv_vss_gear_calc @ 0dbfc6  (1720 bytes)

/* 10 ms (task 0x11): computes vehicle speed v_vss_kmh (0xE39E) & hi-res 0xD476 from CC17 period sum
   or CAN ABS wheel speeds, calculates MT gear v_gear_mt (0xE062), runs VSS OBD DTCs 0x4A..0x4D */

void drv_vss_gear_calc(void)

{
  ushort uVar1;
  undefined1 uVar2;
  char cVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  undefined1 uVar7;
  undefined2 uVar8;
  ushort uVar9;
  short sVar10;
  ushort uVar11;
  byte bVar12;
  undefined2 uVar13;
  undefined4 uVar14;
  
  uVar11 = v_o2_vss_flags;
  if ((uVar11 & 0x4000) != 0) {
    uVar11 = v_vss_raw_16;
    if (DAT_0f21e0 < uVar11) {
      DAT_00f427 = 8;
      uVar11 = v_vss_tc_flags;
      v_vss_tc_flags = uVar11 & 0xff7f;
    }
    uVar9 = lib_sub_sat_u16(DAT_0f21e0,DAT_0f21de);
    uVar11 = v_vss_raw_16;
    if (uVar11 <= uVar9) {
      DAT_00f427 = DAT_0f1d3f;
      uVar11 = v_vss_tc_flags;
      v_vss_tc_flags = uVar11 | 0x80;
    }
    if (DAT_00f426 != 0) {
      FUN_0001b0();
      uVar13 = v_vss_period_sum;
      uVar8 = DAT_00f742;
      uVar14 = lib_div_u32_u16_rnd_u32(uVar13,uVar8,DAT_00f427);
      uVar8 = (undefined2)((uint)uVar14 >> 0x10);
      DAT_00f73c = (short)uVar14;
      DAT_00f73e = uVar8;
      uVar13 = v_vss_pulse_scale;
      uVar11 = lib_muldiv_u16_u32_sat(uVar13,0x280,(short)uVar14,uVar8);
      if (uVar11 < 0xaaaa) {
        v_vss_raw_16 = (ushort)((uint)uVar11 * 0xc000) >> 0xf |
                       (short)((uint)uVar11 * 0xc000 >> 0x10) << 1;
      }
      else {
        v_vss_raw_16 = 0xffff;
      }
    }
    if (DAT_00f426 < DAT_0f1926) {
      uVar11 = DAT_00e4fc;
      if (uVar11 < 2) {
        io_cc17_buf_clear();
        v_vss_raw_16 = 0;
        uVar11 = v_vss_tc_flags;
        v_vss_tc_flags = uVar11 & 0xffbf;
        DAT_00f426 = 0;
        DAT_00e4fc = DAT_0f21fe;
      }
      else {
        sVar10 = DAT_00e4fc;
        DAT_00e4fc = sVar10 + -1;
      }
    }
    else {
      DAT_00f426 = 0;
      DAT_00e4fc = DAT_0f21fe;
      uVar11 = v_vss_tc_flags;
      v_vss_tc_flags = uVar11 | 0x40;
    }
  }
  uVar11 = v_vss_tc_flags;
  if ((uVar11 & 0x100) == 0) goto LAB_0dc484;
  drv_vss_fault_flag_upd();
  uVar11 = v_o2_vss_flags;
  if (((((uVar11 & 0x4000) == 0) || (uVar11 = DAT_00fdaa, (uVar11 & 0x4000) == 0)) ||
      (uVar11 = v_mon_state_flags, (uVar11 & 0x2000) != 0)) &&
     ((uVar11 = v_o2_vss_flags, (uVar11 & 0x8000) == 0 &&
      (uVar11 = v_vss_tc_flags, (uVar11 & 1) == 0)))) {
    bVar12 = 0;
  }
  else {
    bVar12 = 0x10;
    uVar11 = v_o2_vss_flags;
    if (((uVar11 & 0x8000) == 0) &&
       ((uVar11 = v_vss_tc_flags, (uVar11 & 1) == 0 && (uVar11 = v_vss_raw_16, DAT_0f21e6 <= uVar11)
        ))) {
      bVar12 = 0x11;
    }
  }
  sVar10 = (short)(bVar12 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092600 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092600 & 0x3fff) + 0xf0000) & 0xffef | sVar10 << 4;
  if ((sVar10 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_092600 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((bVar12 & 0xf) != 0)))) {
    obd_fault_report_deb(0x4a,bVar12,DAT_0f1758,DAT_0f17ae,1);
  }
  uVar13 = PSW;
  uVar11 = PSW;
  uVar9 = PSW;
  PSW = uVar9 & 0xffbf | ((uVar11 & 8) >> 3 ^ 1) << 6;
  uVar13 = v_vss_tc_flags;
  uVar9 = PSW;
  uVar11 = v_vss_tc_flags;
  v_vss_tc_flags = uVar11 & 0xfdff | ((uVar9 & 0x40) >> 6) << 9;
  DAT_00e3a2 = (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_092600 & 0x3fff) + 0xf0000) & 0xf;
  uVar11 = v_baro_hist_flags;
  if ((uVar11 & 0x800) == 0) {
    uVar11 = v_tq_revlim_ac_flags;
    uVar13 = DAT_0f1bc0;
    if ((uVar11 & 0x8000) == 0) {
      uVar13 = 0;
    }
  }
  else {
    uVar11 = v_tq_revlim_ac_flags;
    uVar13 = DAT_0f1972;
    if ((uVar11 & 0x8000) == 0) {
      uVar13 = DAT_0f1970;
    }
  }
  uVar7 = v_rpm_u8;
  uVar2 = v_ect;
  uVar8 = lib_map2d_u16_x8y8(0x7b96,uVar7,uVar2);
  uVar9 = lib_add_sat_u16(uVar8,uVar13);
  drv_gear_mon_fault_upd();
  uVar11 = v_o2_vss_flags;
  if (((uVar11 & 0x8000) == 0) && (uVar11 = v_vss_tc_flags, (uVar11 & 1) == 0)) {
    uVar11 = v_o2_vss_flags;
    if (((uVar11 & 0x4000) != 0) &&
       ((uVar11 = DAT_00fdaa, (uVar11 & 0x4000) != 0 && (bVar12 = v_rpm_u8, DAT_0f1d22 <= bVar12))))
    {
      uVar11 = v_air_charge;
      uVar1 = v_air_charge;
      if ((uVar9 == uVar1 || uVar9 < uVar11) && (uVar11 = v_mon_state_flags, (uVar11 & 0x4000) == 0)
         ) goto LAB_0dc1c2;
    }
    DAT_00d47a = DAT_0f1f16;
    bVar12 = 0;
  }
  else {
LAB_0dc1c2:
    sVar10 = DAT_00d47a;
    if (sVar10 == 0) {
      bVar12 = 0x10;
      uVar11 = v_o2_vss_flags;
      if ((((uVar11 & 0x8000) == 0) && (uVar11 = v_vss_tc_flags, (uVar11 & 1) == 0)) &&
         (uVar11 = v_vss_tc_flags, (uVar11 & 0x40) == 0)) {
        bVar12 = 0x11;
      }
    }
    else {
      sVar10 = DAT_00d47a;
      DAT_00d47a = sVar10 + -1;
      bVar12 = 0;
    }
  }
  sVar10 = (short)(bVar12 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_09260a & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_09260a & 0x3fff) + 0xf0000) & 0xffef | sVar10 << 4;
  if ((sVar10 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_09260a & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((bVar12 & 0xf) != 0)))) {
    obd_fault_report_deb(0x4b,bVar12,DAT_0f1759,DAT_0f17af,1);
    uVar13 = PSW;
  }
  uVar13 = PSW;
  uVar11 = PSW;
  uVar9 = PSW;
  PSW = uVar9 & 0xffbf | ((uVar11 & 8) >> 3 ^ 1) << 6;
  uVar13 = v_vss_tc_flags;
  uVar9 = PSW;
  uVar11 = v_vss_tc_flags;
  v_vss_tc_flags = uVar11 & 0xfbff | ((uVar9 & 0x40) >> 6) << 10;
  DAT_00e3a3 = (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_09260a & 0x3fff) + 0xf0000) & 0xf;
  uVar11 = v_vss_tc_flags;
  if (((uVar11 & 0x200) == 0) && (uVar11 = v_vss_tc_flags, (uVar11 & 0x400) == 0)) {
    uVar11 = PSW;
    PSW = uVar11 & 0xffbf;
  }
  else {
    uVar11 = PSW;
    PSW = uVar11 | 0x40;
  }
  uVar13 = v_vss_tc_flags;
  uVar9 = PSW;
  uVar11 = v_vss_tc_flags;
  v_vss_tc_flags = uVar11 & 0xfffd | ((uVar9 & 0x40) >> 6) << 1;
  drv_tcu_fault_flag_upd();
  uVar11 = v_o2_vss_flags;
  if (((((uVar11 & 0x8000) == 0) || (uVar11 = DAT_00fdaa, (uVar11 & 0x4000) == 0)) ||
      (uVar11 = v_mon_state_flags, (uVar11 & 0x8000) != 0)) &&
     ((uVar11 = v_o2_vss_flags, (uVar11 & 0x4000) == 0 &&
      (uVar11 = v_vss_tc_flags, (uVar11 & 1) == 0)))) {
    bVar12 = 0;
  }
  else {
    bVar12 = 0x10;
    uVar11 = v_can_rx_flags_c;
    if (((uVar11 & 8) != 0) && (uVar11 = v_o2_vss_flags, (uVar11 & 0x8000) != 0)) {
      bVar12 = 0x11;
    }
  }
  sVar10 = (short)(bVar12 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092614 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092614 & 0x3fff) + 0xf0000) & 0xffef | sVar10 << 4;
  if ((sVar10 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_092614 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((bVar12 & 0xf) != 0)))) {
    obd_fault_report_deb(0x4c,bVar12,DAT_0f175a,DAT_0f17b0,1);
  }
  uVar13 = PSW;
  uVar11 = PSW;
  uVar9 = PSW;
  PSW = uVar9 & 0xffbf | ((uVar11 & 8) >> 3 ^ 1) << 6;
  uVar13 = v_vss_tc_flags;
  uVar9 = PSW;
  uVar11 = v_vss_tc_flags;
  v_vss_tc_flags = uVar11 & 0xfffb | ((uVar9 & 0x40) >> 6) << 2;
  drv_at_gear_fault_upd();
  uVar11 = v_vss_tc_flags;
  if ((((((uVar11 & 1) == 0) || (uVar11 = DAT_00fdaa, (uVar11 & 0x4000) == 0)) ||
       (uVar11 = v_eng_state_flags, (uVar11 & 0x100) != 0)) ||
      (uVar11 = v_mon_flags_fd5c, (uVar11 & 1) != 0)) &&
     ((uVar11 = v_o2_vss_flags, (uVar11 & 0x4000) == 0 &&
      (uVar11 = v_o2_vss_flags, (uVar11 & 0x8000) == 0)))) {
    bVar12 = 0;
  }
  else {
    bVar12 = 0x10;
    uVar11 = v_can_rx_flags_a;
    if (((uVar11 & 0x2000) != 0) &&
       (((uVar11 = v_o2_vss_flags, (uVar11 & 0x8000) != 0 &&
         (uVar11 = v_can_rx_flags_c, (uVar11 & 8) != 0)) ||
        (uVar11 = v_vss_tc_flags, (uVar11 & 1) != 0)))) {
      bVar12 = 0x11;
    }
  }
  sVar10 = (short)(bVar12 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_09261e & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_09261e & 0x3fff) + 0xf0000) & 0xffef | sVar10 << 4;
  if ((sVar10 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_09261e & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((bVar12 & 0xf) != 0)))) {
    obd_fault_report_deb(0x4d,bVar12,DAT_0f175b,DAT_0f17b1,1);
  }
  uVar11 = PSW;
  uVar9 = PSW;
  PSW = uVar9 & 0xffbf | ((uVar11 & 8) >> 3 ^ 1) << 6;
  uVar9 = PSW;
  uVar11 = v_vss_tc_flags;
  v_vss_tc_flags = uVar11 & 0xfff7 | ((uVar9 & 0x40) >> 6) << 3;
  uVar11 = DAT_00fdaa;
  if (((uVar11 & 0x4000) == 0) || (uVar11 = v_o2_vss_flags, (uVar11 & 0x4000) == 0)) {
    bVar4 = false;
  }
  else {
    bVar4 = true;
  }
  uVar11 = DAT_00fdaa;
  if ((((uVar11 & 0x4000) == 0) || (uVar11 = v_o2_vss_flags, (uVar11 & 0x8000) == 0)) ||
     (uVar11 = v_sys_cfg_flags, (uVar11 & 8) != 0)) {
    bVar5 = false;
  }
  else {
    bVar5 = true;
  }
  uVar11 = DAT_00fdaa;
  if (((uVar11 & 0x4000) == 0) ||
     ((uVar11 = v_vss_tc_flags, (uVar11 & 1) == 0 &&
      (((uVar11 = v_o2_vss_flags, (uVar11 & 0x8000) == 0 ||
        (uVar11 = v_sys_cfg_flags, (uVar11 & 8) == 0)) ||
       (uVar11 = v_vss_tc_flags, (uVar11 & 4) == 0)))))) {
    bVar6 = false;
  }
  else {
    bVar6 = true;
  }
  if ((((bVar4) && (uVar11 = v_vss_tc_flags, (uVar11 & 2) != 0)) ||
      ((bVar5 && (((uVar11 = v_vss_tc_flags, (uVar11 & 4) != 0 ||
                   (uVar11 = v_sys_cfg_flags, (uVar11 & 0x100) != 0)) ||
                  (uVar11 = v_sys_cfg_flags, (uVar11 & 0x200) != 0)))))) ||
     ((bVar6 && (((uVar11 = v_vss_tc_flags, (uVar11 & 8) != 0 ||
                  (uVar11 = v_sys_cfg_flags, (uVar11 & 0x100) != 0)) ||
                 (uVar11 = v_sys_cfg_flags, (uVar11 & 0x800) != 0)))))) {
    uVar11 = v_vss_tc_flags;
    v_vss_tc_flags = uVar11 | 0x10;
  }
  else if ((((bVar4) && (uVar11 = v_vss_tc_flags, (uVar11 & 2) == 0)) ||
           ((bVar5 && (((uVar11 = v_vss_tc_flags, (uVar11 & 4) == 0 &&
                        (uVar11 = v_sys_cfg_flags, (uVar11 & 0x100) == 0)) &&
                       (uVar11 = v_sys_cfg_flags, (uVar11 & 0x200) == 0)))))) ||
          (((bVar6 && (uVar11 = v_vss_tc_flags, (uVar11 & 8) == 0)) &&
           ((uVar11 = v_sys_cfg_flags, (uVar11 & 0x100) == 0 &&
            (uVar11 = v_sys_cfg_flags, (uVar11 & 0x800) == 0)))))) {
    uVar11 = v_vss_tc_flags;
    v_vss_tc_flags = uVar11 & 0xffef;
  }
LAB_0dc484:
  uVar11 = v_vss_tc_flags;
  uVar9 = v_vss_tc_flags;
  v_vss_tc_flags = uVar9 & 0xfeff | ((uVar11 & 0x100) >> 8 ^ 1) << 8;
  uVar11 = v_o2_vss_flags;
  if (((uVar11 & 0x8000) != 0) || (uVar11 = v_vss_tc_flags, (uVar11 & 1) != 0)) {
    uVar11 = v_sys_cfg_flags;
    if ((((uVar11 & 8) == 0) && (uVar11 = v_can_rx_flags_c, (uVar11 & 8) != 0)) ||
       ((uVar11 = v_can_rx_flags_a, (uVar11 & 0x2000) != 0 &&
        ((uVar11 = v_vss_tc_flags, (uVar11 & 1) != 0 ||
         (uVar11 = v_can_rx_flags_c, (uVar11 & 8) != 0)))))) {
      uVar11 = v_vss_tc_flags;
      v_vss_tc_flags = uVar11 & 0xffdf;
    }
    else {
      uVar11 = v_can_rx_flags_c;
      if ((((uVar11 & 8) == 0) &&
          ((sVar10 = v_can_abs_vss, sVar10 != 0 && (uVar11 = v_o2_vss_flags, (uVar11 & 0x8000) != 0)
           ))) || ((sVar10 = DAT_00c954, sVar10 != 0 &&
                   ((uVar11 = v_vss_tc_flags, (uVar11 & 1) != 0 ||
                    ((uVar11 = v_can_rx_flags_c, (uVar11 & 8) != 0 &&
                     (uVar11 = v_sys_cfg_flags, (uVar11 & 8) != 0)))))))) {
        DAT_00e4fe = DAT_0f21fe;
        uVar11 = v_vss_tc_flags;
        v_vss_tc_flags = uVar11 | 0x20;
      }
      else {
        uVar11 = DAT_00e4fe;
        if (uVar11 < 2) {
          uVar11 = v_vss_tc_flags;
          v_vss_tc_flags = uVar11 & 0xffdf;
        }
        else {
          DAT_00e4fe = uVar11 - 1;
        }
      }
    }
  }
  uVar11 = v_o2_vss_flags;
  if (((uVar11 & 0x8000) == 0) && (uVar11 = v_vss_tc_flags, (uVar11 & 1) == 0)) {
    uVar11 = v_vss_tc_flags;
    if ((uVar11 & 2) == 0) {
      cVar3 = DAT_00e3a2;
      if ((cVar3 == '\0') && (cVar3 = DAT_00e3a3, cVar3 == '\0')) {
        uVar13 = v_vss_raw_16;
        DAT_00d474 = uVar13;
        uVar13 = v_o2_vss_flags;
        uVar9 = v_vss_tc_flags;
        uVar11 = v_o2_vss_flags;
        v_o2_vss_flags = uVar11 & 0xdfff | ((uVar9 & 0x40) >> 6) << 0xd;
      }
    }
    else {
      uVar11 = DAT_00d474;
      if (DAT_0f21da < uVar11) {
        uVar11 = lib_sub_sat_u16(uVar11,DAT_0f21dc);
        if (uVar11 < DAT_0f21da) {
          DAT_00d474 = DAT_0f21da;
        }
        else {
          DAT_00d474 = uVar11;
        }
      }
      else {
        uVar11 = DAT_00d474;
        if (uVar11 < DAT_0f21da) {
          uVar11 = lib_add_sat_u16(uVar11,DAT_0f21dc);
          if (uVar11 < DAT_0f21da) {
            DAT_00d474 = uVar11;
          }
          else {
            DAT_00d474 = DAT_0f21da;
          }
        }
      }
      uVar11 = v_o2_vss_flags;
      v_o2_vss_flags = uVar11 & 0xdfff;
    }
    uVar13 = v_vss_raw_16;
    uVar7 = lib_div_shl8_sat_u8(uVar13,0x6400);
    DAT_00e39f = uVar7;
  }
  else {
    uVar11 = v_o2_vss_flags;
    if ((((uVar11 & 0x8000) == 0) || (uVar11 = v_can_rx_flags_c, (uVar11 & 8) != 0)) ||
       (uVar11 = v_mon_flags_fd5c, (uVar11 & 2) != 0)) {
      uVar11 = v_sys_cfg_flags;
      if ((((uVar11 & 8) == 0) || (uVar11 = v_sys_cfg_flags, (uVar11 & 0x100) != 0)) ||
         ((uVar11 = v_sys_cfg_flags, (uVar11 & 0x800) != 0 ||
          (uVar11 = v_vss_tc_flags, (uVar11 & 8) != 0)))) {
        uVar11 = DAT_00d474;
        if (DAT_0f21da < uVar11) {
          uVar11 = lib_sub_sat_u16(uVar11,DAT_0f21dc);
          if (uVar11 < DAT_0f21da) {
            DAT_00d474 = DAT_0f21da;
          }
          else {
            DAT_00d474 = uVar11;
          }
        }
        else {
          uVar11 = DAT_00d474;
          if (uVar11 < DAT_0f21da) {
            uVar11 = lib_add_sat_u16(uVar11,DAT_0f21dc);
            if (uVar11 < DAT_0f21da) {
              DAT_00d474 = uVar11;
            }
            else {
              DAT_00d474 = DAT_0f21da;
            }
          }
        }
        uVar11 = v_o2_vss_flags;
        v_o2_vss_flags = uVar11 & 0xdfff;
      }
      else {
        uVar7 = DAT_00e0aa;
        sVar10 = lib_add_sat_u16(uVar7,100);
        uVar13 = DAT_00c954;
        sVar10 = lib_muldiv_u16_rnd_sat(uVar13,sVar10 * 6,1000);
        DAT_00d474 = sVar10;
        if (sVar10 == 0) {
          uVar11 = v_o2_vss_flags;
          v_o2_vss_flags = uVar11 & 0xdfff;
        }
        else {
          uVar11 = v_o2_vss_flags;
          v_o2_vss_flags = uVar11 | 0x2000;
        }
      }
    }
    else {
      uVar13 = v_can_abs_vss;
      DAT_00d474 = uVar13;
      uVar13 = v_o2_vss_flags;
      uVar9 = v_vss_tc_flags;
      uVar11 = v_o2_vss_flags;
      v_o2_vss_flags = uVar11 & 0xdfff | ((uVar9 & 0x20) >> 5) << 0xd;
    }
    uVar13 = v_can_abs_vss;
    uVar7 = lib_div_shl8_sat_u8(uVar13,0x6400);
    DAT_00e39f = uVar7;
  }
  uVar13 = DAT_00d474;
  uVar7 = lib_div_shl8_sat_u8(uVar13,0x6400);
  v_vss_kmh = uVar7;
  DAT_00e3a1 = uVar7;
  return;
}


/* ---- disassembly ----
0dbfc6  mov [-r0],r9
0dbfc8  mov [-r0],r8
0dbfca  mov [-r0],r7
0dbfcc  mov [-r0],r6
0dbfce  sub r0,#0x2
0dbfd0  jnb 0xfd8a.0xe,0x0dc09e
0dbfd4  mov r4,0xd476
0dbfd8  cmp r4,0x21e0
0dbfdc  jmpr cc_ULE,0x0dbfe6
0dbfde  movb RL4,#0x8
0dbfe0  movb 0xf427,RL4
0dbfe4  bclr 0xfd8c.0x7
0dbfe6  LAB_0dbfe6: mov r12,0x21e0
0dbfea  mov r13,0x21de
0dbfee  calls 0x09909e
0dbff2  cmp r4,0xd476
0dbff6  jmpr cc_C,0x0dc002
0dbff8  movb RL4,0x1d3f
0dbffc  movb 0xf427,RL4
0dc000  bset 0xfd8c.0x7
0dc002  LAB_0dc002: movb RL4,0xf426
0dc006  cmpb RL4,#0x0
0dc008  jmpr cc_EQ,0x0dc060
0dc00a  trap #0x0001b0
0dc00c  mov r12,0xf740
0dc010  mov r13,0xf742
0dc014  movbz r14,0xf427
0dc018  calls 0x098980
0dc01c  mov 0xf73c,r4
0dc020  mov 0xf73e,r5
0dc024  mov r12,0xe4fa
0dc028  mov r13,#0x280
0dc02c  mov r14,r4
0dc02e  mov r15,r5
0dc030  calls 0x098644
0dc034  mov r9,r4
0dc036  cmp r9,#0xaaa9
0dc03a  jmpr cc_UGT,0x0dc05c
0dc03c  mov r4,r9
0dc03e  mov r2,#0xc000
0dc042  mulu r4,r2
0dc044  mov r5,0xfe0c
0dc048  mov r4,0xfe0e
0dc04c  mov r2,r5
0dc04e  shr r4,#0xf
0dc050  shr r5,#0xf
0dc052  shl r2,#0x1
0dc054  or r4,r2
0dc056  mov 0xd476,r4
0dc05a  jmpr cc_UC,0x0dc060
0dc05c  LAB_0dc05c: mov 0xd476,0xff1e
0dc060  LAB_0dc060: movb RL4,0xf426
0dc064  cmpb RL4,0x1926
0dc068  jmpr cc_NC,0x0dc08a
0dc06a  mov r4,0xe4fc
0dc06e  cmp r4,#0x1
0dc070  jmpr cc_UGT,0x0dc09a
0dc072  calls 0x0e8ad6
0dc076  mov 0xd476,0xff1c
0dc07a  bclr 0xfd8c.0x6
0dc07c  movb 0xf426,0xff1c
0dc080  mov r4,0x21fe
0dc084  mov 0xe4fc,r4
0dc088  jmpr cc_UC,0x0dc09e
0dc08a  LAB_0dc08a: movb 0xf426,0xff1c
0dc08e  mov r4,0x21fe
0dc092  mov 0xe4fc,r4
0dc096  bset 0xfd8c.0x6
0dc098  jmpr cc_UC,0x0dc09e
0dc09a  LAB_0dc09a: add 0xe4fc,0xff1e
0dc09e  LAB_0dc09e: jb 0xfd8c.0x8,0x0dc0a6
0dc0a2  jmpa cc_UC,0x0dc484
0dc0a6  LAB_0dc0a6: calls 0x0cd724
0dc0aa  jnb 0xfd8a.0xe,0x0dc0b6
0dc0ae  jnb 0xfdaa.0xe,0x0dc0b6
0dc0b2  jnb 0xfd5a.0xd,0x0dc0be
0dc0b6  LAB_0dc0b6: jb 0xfd8a.0xf,0x0dc0be
0dc0ba  jnb 0xfd8c.0x0,0x0dc0da
0dc0be  LAB_0dc0be: movb RL6,#0x10
0dc0c2  jb 0xfd8a.0xf,0x0dc0dc
0dc0c6  jb 0xfd8c.0x0,0x0dc0dc
0dc0ca  mov r4,0xd476
0dc0ce  cmp r4,0x21e6
0dc0d2  jmpr cc_C,0x0dc0dc
0dc0d4  movb RL6,#0x11
0dc0d8  jmpr cc_UC,0x0dc0dc
0dc0da  LAB_0dc0da: movb RL6,#0x0
0dc0dc  LAB_0dc0dc: movbz r4,RL6
0dc0de  and r4,#0x10
0dc0e2  ashr r4,#0x4
0dc0e4  mov r5,0x6600
0dc0e8  and r4,#0x1
0dc0ea  shl r4,#0x4
0dc0ec  mov r2,[r5]
0dc0ee  and r2,#0xffef
0dc0f2  or r2,r4
0dc0f4  shr r4,#0x4
0dc0f6  mov [r5],r2
0dc0f8  cmp r4,#0x0
0dc0fa  jmpr cc_EQ,0x0dc13c
0dc0fc  jmpr cc_UC,0x0dc0fe
0dc0fe  LAB_0dc0fe: mov r4,0x6600
0dc102  mov r5,[r4]
0dc104  jnb r5.0x9,0x0dc11a
0dc108  jmpr cc_UC,0x0dc10a
0dc10a  LAB_0dc10a: movbz r4,RL6
0dc10c  and r4,#0xf
0dc110  cmp r4,#0x0
0dc112  jmpr cc_NE,0x0dc11a
0dc114  jmpr cc_UC,0x0dc116
0dc116  LAB_0dc116: movb RL4,#0x0
0dc118  jmpr cc_UC,0x0dc138
0dc11a  LAB_0dc11a: mov r4,#0x1
0dc11c  mov [-r0],r4
0dc11e  mov r12,#0x4a
0dc122  movbz r13,RL6
0dc124  movbz r14,0x1758
0dc128  movbz r15,0x17ae
0dc12c  calls 0x0ae28c
0dc130  add r0,#0x2
0dc132  movb RL4,#0x0
0dc134  bmov r4.0x0,0xff10.0x6
0dc138  LAB_0dc138: movbs r4,RL4
0dc13a  jmpr cc_UC,0x0dc148
0dc13c  LAB_0dc13c: mov r4,0x6600
0dc140  mov r5,[r4]
0dc142  shr r5,#0x8
0dc144  and r5,#0x1
0dc146  mov r4,r5
0dc148  LAB_0dc148: cmp r4,#0x0
0dc14a  bmovn 0xff10.0x6,0xff10.0x3
0dc14e  bmov 0xfd8c.0x9,0xff10.0x6
0dc152  mov r4,0x6600
0dc156  mov r5,[r4]
0dc158  and r5,#0xf
0dc15c  movb 0xe3a2,RL5
0dc160  jnb 0xfd1c.0xb,0x0dc174
0dc164  jnb 0xfd14.0xf,0x0dc16e
0dc168  mov r9,0x1972
0dc16c  jmpr cc_UC,0x0dc180
0dc16e  LAB_0dc16e: mov r9,0x1970
0dc172  jmpr cc_UC,0x0dc180
0dc174  LAB_0dc174: jnb 0xfd14.0xf,0x0dc17e
0dc178  mov r9,0x1bc0
0dc17c  jmpr cc_UC,0x0dc180
0dc17e  LAB_0dc17e: mov r9,#0x0
0dc180  LAB_0dc180: mov r12,#0x7b96
0dc184  movbz r13,0xe2c0
0dc188  movbz r14,0xe30e
0dc18c  calls 0x097e3e
0dc190  mov r12,r4
0dc192  mov r13,r9
0dc194  calls 0x09854e
0dc198  mov r9,r4
0dc19a  calls 0x0cd740
0dc19e  jb 0xfd8a.0xf,0x0dc1c2
0dc1a2  jb 0xfd8c.0x0,0x0dc1c2
0dc1a6  jnb 0xfd8a.0xe,0x0dc1e8
0dc1aa  jnb 0xfdaa.0xe,0x0dc1e8
0dc1ae  movb RL4,0xe2c0
0dc1b2  cmpb RL4,0x1d22
0dc1b6  jmpr cc_C,0x0dc1e8
0dc1b8  cmp r9,0xd046
0dc1bc  jmpr cc_UGT,0x0dc1e8
0dc1be  jb 0xfd5a.0xe,0x0dc1e8
0dc1c2  LAB_0dc1c2: mov r4,0xd47a
0dc1c6  cmp r4,#0x0
0dc1c8  jmpr cc_NE,0x0dc1e0
0dc1ca  movb RL6,#0x10
0dc1ce  jb 0xfd8a.0xf,0x0dc1f2
0dc1d2  jb 0xfd8c.0x0,0x0dc1f2
0dc1d6  jb 0xfd8c.0x6,0x0dc1f2
0dc1da  movb RL6,#0x11
0dc1de  jmpr cc_UC,0x0dc1f2
0dc1e0  LAB_0dc1e0: add 0xd47a,0xff1e
0dc1e4  movb RL6,#0x0
0dc1e6  jmpr cc_UC,0x0dc1f2
0dc1e8  LAB_0dc1e8: mov r4,0x1f16
0dc1ec  mov 0xd47a,r4
0dc1f0  movb RL6,#0x0
0dc1f2  LAB_0dc1f2: movbz r4,RL6
0dc1f4  and r4,#0x10
0dc1f8  ashr r4,#0x4
0dc1fa  mov r5,0x660a
0dc1fe  and r4,#0x1
0dc200  shl r4,#0x4
0dc202  mov r2,[r5]
0dc204  and r2,#0xffef
0dc208  or r2,r4
0dc20a  shr r4,#0x4
0dc20c  mov [r5],r2
0dc20e  cmp r4,#0x0
0dc210  jmpr cc_EQ,0x0dc252
0dc212  jmpr cc_UC,0x0dc214
0dc214  LAB_0dc214: mov r4,0x660a
0dc218  mov r5,[r4]
0dc21a  jnb r5.0x9,0x0dc230
0dc21e  jmpr cc_UC,0x0dc220
0dc220  LAB_0dc220: movbz r4,RL6
0dc222  and r4,#0xf
0dc226  cmp r4,#0x0
0dc228  jmpr cc_NE,0x0dc230
0dc22a  jmpr cc_UC,0x0dc22c
0dc22c  LAB_0dc22c: movb RL4,#0x0
0dc22e  jmpr cc_UC,0x0dc24e
0dc230  LAB_0dc230: mov r4,#0x1
0dc232  mov [-r0],r4
0dc234  mov r12,#0x4b
0dc238  movbz r13,RL6
0dc23a  movbz r14,0x1759
0dc23e  movbz r15,0x17af
0dc242  calls 0x0ae28c
0dc246  add r0,#0x2
0dc248  movb RL4,#0x0
0dc24a  bmov r4.0x0,0xff10.0x6
0dc24e  LAB_0dc24e: movbs r4,RL4
0dc250  jmpr cc_UC,0x0dc25e
0dc252  LAB_0dc252: mov r4,0x660a
0dc256  mov r5,[r4]
0dc258  shr r5,#0x8
0dc25a  and r5,#0x1
0dc25c  mov r4,r5
0dc25e  LAB_0dc25e: cmp r4,#0x0
0dc260  bmovn 0xff10.0x6,0xff10.0x3
0dc264  bmov 0xfd8c.0xa,0xff10.0x6
0dc268  mov r4,0x660a
0dc26c  mov r5,[r4]
0dc26e  and r5,#0xf
0dc272  movb 0xe3a3,RL5
0dc276  jb 0xfd8c.0x9,0x0dc282
0dc27a  jmpr cc_UC,0x0dc27c
0dc27c  LAB_0dc27c: jb 0xfd8c.0xa,0x0dc282
0dc280  jmpr cc_UC,0x0dc286
0dc282  LAB_0dc282: bset 0xff10.0x6
0dc284  jmpr cc_UC,0x0dc288
0dc286  LAB_0dc286: bclr 0xff10.0x6
0dc288  LAB_0dc288: bmov 0xfd8c.0x1,0xff10.0x6
0dc28c  calls 0x0cd774
0dc290  jnb 0xfd8a.0xf,0x0dc29c
0dc294  jnb 0xfdaa.0xe,0x0dc29c
0dc298  jnb 0xfd5a.0xf,0x0dc2a4
0dc29c  LAB_0dc29c: jb 0xfd8a.0xe,0x0dc2a4
0dc2a0  jnb 0xfd8c.0x0,0x0dc2ba
0dc2a4  LAB_0dc2a4: movb RL6,#0x10
0dc2a8  mov r4,0xc94a
0dc2ac  jnb r4.0x3,0x0dc2bc
0dc2b0  jnb 0xfd8a.0xf,0x0dc2bc
0dc2b4  movb RL6,#0x11
0dc2b8  jmpr cc_UC,0x0dc2bc
0dc2ba  LAB_0dc2ba: movb RL6,#0x0
0dc2bc  LAB_0dc2bc: movbz r4,RL6
0dc2be  and r4,#0x10
0dc2c2  ashr r4,#0x4
0dc2c4  mov r5,0x6614
0dc2c8  and r4,#0x1
0dc2ca  shl r4,#0x4
0dc2cc  mov r2,[r5]
0dc2ce  and r2,#0xffef
0dc2d2  or r2,r4
0dc2d4  shr r4,#0x4
0dc2d6  mov [r5],r2
0dc2d8  cmp r4,#0x0
0dc2da  jmpr cc_EQ,0x0dc31c
0dc2dc  jmpr cc_UC,0x0dc2de
0dc2de  LAB_0dc2de: mov r4,0x6614
0dc2e2  mov r5,[r4]
0dc2e4  jnb r5.0x9,0x0dc2fa
0dc2e8  jmpr cc_UC,0x0dc2ea
0dc2ea  LAB_0dc2ea: movbz r4,RL6
0dc2ec  and r4,#0xf
0dc2f0  cmp r4,#0x0
0dc2f2  jmpr cc_NE,0x0dc2fa
0dc2f4  jmpr cc_UC,0x0dc2f6
0dc2f6  LAB_0dc2f6: movb RL4,#0x0
0dc2f8  jmpr cc_UC,0x0dc318
0dc2fa  LAB_0dc2fa: mov r4,#0x1
0dc2fc  mov [-r0],r4
0dc2fe  mov r12,#0x4c
0dc302  movbz r13,RL6
0dc304  movbz r14,0x175a
0dc308  movbz r15,0x17b0
0dc30c  calls 0x0ae28c
0dc310  add r0,#0x2
0dc312  movb RL4,#0x0
0dc314  bmov r4.0x0,0xff10.0x6
0dc318  LAB_0dc318: movbs r4,RL4
0dc31a  jmpr cc_UC,0x0dc328
0dc31c  LAB_0dc31c: mov r4,0x6614
0dc320  mov r5,[r4]
0dc322  shr r5,#0x8
0dc324  and r5,#0x1
0dc326  mov r4,r5
0dc328  LAB_0dc328: cmp r4,#0x0
0dc32a  bmovn 0xff10.0x6,0xff10.0x3
0dc32e  bmov 0xfd8c.0x2,0xff10.0x6
0dc332  calls 0x0cd7ac
0dc336  jnb 0xfd8c.0x0,0x0dc346
0dc33a  jnb 0xfdaa.0xe,0x0dc346
0dc33e  jb 0xfd30.0x8,0x0dc346
0dc342  jnb 0xfd5c.0x0,0x0dc34e
0dc346  LAB_0dc346: jb 0xfd8a.0xe,0x0dc34e
0dc34a  jnb 0xfd8a.0xf,0x0dc370
0dc34e  LAB_0dc34e: movb RL6,#0x10
0dc352  mov r4,0xc946
0dc356  jnb r4.0xd,0x0dc372
0dc35a  jnb 0xfd8a.0xf,0x0dc366
0dc35e  mov r5,0xc94a
0dc362  jb r5.0x3,0x0dc36a
0dc366  LAB_0dc366: jnb 0xfd8c.0x0,0x0dc372
0dc36a  LAB_0dc36a: movb RL6,#0x11
0dc36e  jmpr cc_UC,0x0dc372
0dc370  LAB_0dc370: movb RL6,#0x0
0dc372  LAB_0dc372: movbz r4,RL6
0dc374  and r4,#0x10
0dc378  ashr r4,#0x4
0dc37a  mov r5,0x661e
0dc37e  and r4,#0x1
0dc380  shl r4,#0x4
0dc382  mov r2,[r5]
0dc384  and r2,#0xffef
0dc388  or r2,r4
0dc38a  shr r4,#0x4
0dc38c  mov [r5],r2
0dc38e  cmp r4,#0x0
0dc390  jmpr cc_EQ,0x0dc3d2
0dc392  jmpr cc_UC,0x0dc394
0dc394  LAB_0dc394: mov r4,0x661e
0dc398  mov r5,[r4]
0dc39a  jnb r5.0x9,0x0dc3b0
0dc39e  jmpr cc_UC,0x0dc3a0
0dc3a0  LAB_0dc3a0: movbz r4,RL6
0dc3a2  and r4,#0xf
0dc3a6  cmp r4,#0x0
0dc3a8  jmpr cc_NE,0x0dc3b0
0dc3aa  jmpr cc_UC,0x0dc3ac
0dc3ac  LAB_0dc3ac: movb RL4,#0x0
0dc3ae  jmpr cc_UC,0x0dc3ce
0dc3b0  LAB_0dc3b0: mov r4,#0x1
0dc3b2  mov [-r0],r4
0dc3b4  mov r12,#0x4d
0dc3b8  movbz r13,RL6
0dc3ba  movbz r14,0x175b
0dc3be  movbz r15,0x17b1
0dc3c2  calls 0x0ae28c
0dc3c6  add r0,#0x2
0dc3c8  movb RL4,#0x0
0dc3ca  bmov r4.0x0,0xff10.0x6
0dc3ce  LAB_0dc3ce: movbs r4,RL4
0dc3d0  jmpr cc_UC,0x0dc3de
0dc3d2  LAB_0dc3d2: mov r4,0x661e
0dc3d6  mov r5,[r4]
0dc3d8  shr r5,#0x8
0dc3da  and r5,#0x1
0dc3dc  mov r4,r5
0dc3de  LAB_0dc3de: cmp r4,#0x0
0dc3e0  bmovn 0xff10.0x6,0xff10.0x3
0dc3e4  bmov 0xfd8c.0x3,0xff10.0x6
0dc3e8  jnb 0xfdaa.0xe,0x0dc3f4
0dc3ec  jnb 0xfd8a.0xe,0x0dc3f4
0dc3f0  movb RL7,#0x1
0dc3f2  jmpr cc_UC,0x0dc3f6
0dc3f4  LAB_0dc3f4: movb RL7,#0x0
0dc3f6  LAB_0dc3f6: jnb 0xfdaa.0xe,0x0dc406
0dc3fa  jnb 0xfd8a.0xf,0x0dc406
0dc3fe  jb 0xfdf4.0x3,0x0dc406
0dc402  mov r8,#0x1
0dc404  jmpr cc_UC,0x0dc408
0dc406  LAB_0dc406: mov r8,#0x0
0dc408  LAB_0dc408: jnb 0xfdaa.0xe,0x0dc422
0dc40c  jb 0xfd8c.0x0,0x0dc41c
0dc410  jnb 0xfd8a.0xf,0x0dc422
0dc414  jnb 0xfdf4.0x3,0x0dc422
0dc418  jnb 0xfd8c.0x2,0x0dc422
0dc41c  LAB_0dc41c: movb RL4,#0x1
0dc41e  movb [r0],RL4
0dc420  jmpr cc_UC,0x0dc426
0dc422  LAB_0dc422: movb RL4,#0x0
0dc424  movb [r0],RL4
0dc426  LAB_0dc426: cmpb RL7,#0x0
0dc428  jmpr cc_EQ,0x0dc42e
0dc42a  jb 0xfd8c.0x1,0x0dc452
0dc42e  LAB_0dc42e: mov r4,r8
0dc430  cmpb RL4,#0x0
0dc432  jmpr cc_EQ,0x0dc440
0dc434  jb 0xfd8c.0x2,0x0dc452
0dc438  jb 0xfdf4.0x8,0x0dc452
0dc43c  jb 0xfdf4.0x9,0x0dc452
0dc440  LAB_0dc440: movb RL4,[r0]
0dc442  cmpb RL4,#0x0
0dc444  jmpr cc_EQ,0x0dc456
0dc446  jb 0xfd8c.0x3,0x0dc452
0dc44a  jb 0xfdf4.0x8,0x0dc452
0dc44e  jnb 0xfdf4.0xb,0x0dc456
0dc452  LAB_0dc452: bset 0xfd8c.0x4
0dc454  jmpr cc_UC,0x0dc484
0dc456  LAB_0dc456: cmpb RL7,#0x0
0dc458  jmpr cc_EQ,0x0dc45e
0dc45a  jnb 0xfd8c.0x1,0x0dc482
0dc45e  LAB_0dc45e: mov r4,r8
0dc460  cmpb RL4,#0x0
0dc462  jmpr cc_EQ,0x0dc470
0dc464  jb 0xfd8c.0x2,0x0dc470
0dc468  jb 0xfdf4.0x8,0x0dc470
0dc46c  jnb 0xfdf4.0x9,0x0dc482
0dc470  LAB_0dc470: movb RL4,[r0]
0dc472  cmpb RL4,#0x0
0dc474  jmpr cc_EQ,0x0dc484
0dc476  jb 0xfd8c.0x3,0x0dc484
0dc47a  jb 0xfdf4.0x8,0x0dc484
0dc47e  jb 0xfdf4.0xb,0x0dc484
0dc482  LAB_0dc482: bclr 0xfd8c.0x4
0dc484  LAB_0dc484: bxor 0xfd8c.0x8,0xfd1e.0x0
0dc488  jb 0xfd8a.0xf,0x0dc490
0dc48c  jnb 0xfd8c.0x0,0x0dc4fe
0dc490  LAB_0dc490: jb 0xfdf4.0x3,0x0dc49c
0dc494  mov r4,0xc94a
0dc498  jb r4.0x3,0x0dc4fc
0dc49c  LAB_0dc49c: mov r4,0xc946
0dc4a0  jnb r4.0xd,0x0dc4b0
0dc4a4  jb 0xfd8c.0x0,0x0dc4fc
0dc4a8  mov r5,0xc94a
0dc4ac  jb r5.0x3,0x0dc4fc
0dc4b0  LAB_0dc4b0: mov r4,0xc94a
0dc4b4  jb r4.0x3,0x0dc4c4
0dc4b8  mov r5,0xc95c
0dc4bc  cmp r5,#0x0
0dc4be  jmpr cc_EQ,0x0dc4c4
0dc4c0  jb 0xfd8a.0xf,0x0dc4dc
0dc4c4  LAB_0dc4c4: mov r4,0xc954
0dc4c8  cmp r4,#0x0
0dc4ca  jmpr cc_EQ,0x0dc4e8
0dc4cc  jb 0xfd8c.0x0,0x0dc4dc
0dc4d0  mov r5,0xc94a
0dc4d4  jnb r5.0x3,0x0dc4e8
0dc4d8  jnb 0xfdf4.0x3,0x0dc4e8
0dc4dc  LAB_0dc4dc: mov r4,0x21fe
0dc4e0  mov 0xe4fe,r4
0dc4e4  bset 0xfd8c.0x5
0dc4e6  jmpr cc_UC,0x0dc4fe
0dc4e8  LAB_0dc4e8: mov r4,0xe4fe
0dc4ec  cmp r4,#0x1
0dc4ee  jmpr cc_ULE,0x0dc4f8
0dc4f0  sub r4,#0x1
0dc4f2  mov 0xe4fe,r4
0dc4f6  jmpr cc_UC,0x0dc4fe
0dc4f8  LAB_0dc4f8: bclr 0xfd8c.0x5
0dc4fa  jmpr cc_UC,0x0dc4fe
0dc4fc  LAB_0dc4fc: bclr 0xfd8c.0x5
0dc4fe  LAB_0dc4fe: jb 0xfd8a.0xf,0x0dc50a
0dc502  jb 0xfd8c.0x0,0x0dc50a
0dc506  jmpa cc_UC,0x0dc5d4
0dc50a  LAB_0dc50a: jnb 0xfd8a.0xf,0x0dc528
0dc50e  mov r4,0xc94a
0dc512  jb r4.0x3,0x0dc528
0dc516  jb 0xfd5c.0x1,0x0dc528
0dc51a  mov r5,0xc95c
0dc51e  mov 0xd474,r5
0dc522  bmov 0xfd8a.0xd,0xfd8c.0x5
0dc526  jmpr cc_UC,0x0dc5c2
0dc528  LAB_0dc528: jnb 0xfdf4.0x3,0x0dc56a
0dc52c  jb 0xfdf4.0x8,0x0dc56a
0dc530  jb 0xfdf4.0xb,0x0dc56a
0dc534  jb 0xfd8c.0x3,0x0dc56a
0dc538  movbz r12,0xe0aa
0dc53c  mov r13,#0x64
0dc540  calls 0x09854e
0dc544  mov r9,r4
0dc546  shl r9,#0x2
0dc548  sub r9,r4
0dc54a  shl r9,#0x1
0dc54c  mov r12,0xc954
0dc550  mov r13,r9
0dc552  mov r14,#0x3e8
0dc556  calls 0x098794
0dc55a  mov 0xd474,r4
0dc55e  cmp r4,#0x0
0dc560  jmpr cc_EQ,0x0dc566
0dc562  bset 0xfd8a.0xd
0dc564  jmpr cc_UC,0x0dc5c2
0dc566  LAB_0dc566: bclr 0xfd8a.0xd
0dc568  jmpr cc_UC,0x0dc5c2
0dc56a  LAB_0dc56a: mov r4,0xd474
0dc56e  cmp r4,0x21da
0dc572  jmpr cc_ULE,0x0dc596
0dc574  mov r12,r4
0dc576  mov r13,0x21dc
0dc57a  calls 0x09909e
0dc57e  mov r9,r4
0dc580  cmp r9,0x21da
0dc584  jmpr cc_NC,0x0dc590
0dc586  mov r4,0x21da
0dc58a  mov 0xd474,r4
0dc58e  jmpr cc_UC,0x0dc5c0
0dc590  LAB_0dc590: mov 0xd474,r9
0dc594  jmpr cc_UC,0x0dc5c0
0dc596  LAB_0dc596: mov r4,0xd474
0dc59a  cmp r4,0x21da
0dc59e  jmpr cc_NC,0x0dc5c0
0dc5a0  mov r12,r4
0dc5a2  mov r13,0x21dc
0dc5a6  calls 0x09854e
0dc5aa  mov r9,r4
0dc5ac  cmp r9,0x21da
0dc5b0  jmpr cc_NC,0x0dc5b8
0dc5b2  mov 0xd474,r9
0dc5b6  jmpr cc_UC,0x0dc5c0
0dc5b8  LAB_0dc5b8: mov r4,0x21da
0dc5bc  mov 0xd474,r4
0dc5c0  LAB_0dc5c0: bclr 0xfd8a.0xd
0dc5c2  LAB_0dc5c2: mov r12,0xc95c
0dc5c6  mov r13,#0x6400
0dc5ca  calls 0x098842
0dc5ce  movb 0xe39f,RL4
0dc5d2  jmpr cc_UC,0x0dc65e
0dc5d4  LAB_0dc5d4: jb 0xfd8c.0x1,0x0dc5f6
0dc5d8  movb RL4,0xe3a2
0dc5dc  cmpb RL4,#0x0
0dc5de  jmpr cc_NE,0x0dc64e
0dc5e0  movb RL5,0xe3a3
0dc5e4  cmpb RL5,#0x0
0dc5e6  jmpr cc_NE,0x0dc64e
0dc5e8  mov r4,0xd476
0dc5ec  mov 0xd474,r4
0dc5f0  bmov 0xfd8a.0xd,0xfd8c.0x6
0dc5f4  jmpr cc_UC,0x0dc64e
0dc5f6  LAB_0dc5f6: mov r4,0xd474
0dc5fa  cmp r4,0x21da
0dc5fe  jmpr cc_ULE,0x0dc622
0dc600  mov r12,r4
0dc602  mov r13,0x21dc
0dc606  calls 0x09909e
0dc60a  mov r9,r4
0dc60c  cmp r9,0x21da
0dc610  jmpr cc_NC,0x0dc61c
0dc612  mov r4,0x21da
0dc616  mov 0xd474,r4
0dc61a  jmpr cc_UC,0x0dc64c
0dc61c  LAB_0dc61c: mov 0xd474,r9
0dc620  jmpr cc_UC,0x0dc64c
0dc622  LAB_0dc622: mov r4,0xd474
0dc626  cmp r4,0x21da
0dc62a  jmpr cc_NC,0x0dc64c
0dc62c  mov r12,r4
0dc62e  mov r13,0x21dc
0dc632  calls 0x09854e
0dc636  mov r9,r4
0dc638  cmp r9,0x21da
0dc63c  jmpr cc_NC,0x0dc644
0dc63e  mov 0xd474,r9
0dc642  jmpr cc_UC,0x0dc64c
0dc644  LAB_0dc644: mov r4,0x21da
0dc648  mov 0xd474,r4
0dc64c  LAB_0dc64c: bclr 0xfd8a.0xd
0dc64e  LAB_0dc64e: mov r12,0xd476
0dc652  mov r13,#0x6400
0dc656  calls 0x098842
0dc65a  movb 0xe39f,RL4
0dc65e  LAB_0dc65e: mov r12,0xd474
0dc662  mov r13,#0x6400
0dc666  calls 0x098842
0dc66a  movb 0xe39e,RL4
0dc66e  movb 0xe3a1,RL4
0dc672  add r0,#0x2
0dc674  mov r6,[r0+]
0dc676  mov r7,[r0+]
0dc678  mov r8,[r0+]
0dc67a  mov r9,[r0+]
0dc67c  rets
*/
