// knk_ctrl_task @ 0c1de4  (2902 bytes)

/* segment task 0x8C: knock enable, window/SPI staging, cell lookup, detection, retard, 60-cell NVM
   adapt, global adapt (off), diag */

void knk_ctrl_task(void)

{
  ushort uVar1;
  byte bVar2;
  char cVar3;
  undefined1 uVar4;
  byte bVar5;
  ushort uVar6;
  short sVar7;
  undefined2 uVar8;
  short sVar9;
  ushort uVar10;
  ushort uVar11;
  ushort uVar12;
  
  if (v_knk_rpm32_hyst < v_rpm32) {
    uVar12 = (ushort)v_rpm32 - (ushort)v_knk_rpm32_hyst;
  }
  else {
    uVar12 = (ushort)v_knk_rpm32_hyst - (ushort)v_rpm32;
  }
  if (c_knk_rpm32_hyst <= uVar12) {
    v_knk_rpm32_hyst = v_rpm32;
  }
  if (v_knk_load_hyst < v_air_charge_pred._1_1_) {
    uVar12 = (ushort)v_air_charge_pred._1_1_ - (ushort)v_knk_load_hyst;
  }
  else {
    uVar12 = (ushort)v_knk_load_hyst - (ushort)v_air_charge_pred._1_1_;
  }
  if (c_knk_load_hyst <= uVar12) {
    v_knk_load_hyst = v_air_charge_pred._1_1_;
  }
  bVar2 = lib_map2d_u8_x8y8(0x9d12,v_rpm32,v_ect);
  if (((v_knk_load_hyst < bVar2) || ((v_eng_flags & 2) != 0)) || ((v_eng_flags & 1) != 0)) {
    v_knk_flags = v_knk_flags & 0x7fff;
  }
  else {
    v_knk_flags = v_knk_flags | 0x8000;
    lib_axis_idx_a_u8(0xbc,0x1d,v_knk_rpm32_hyst);
    v_knk_step_norm = lib_split1d_step_u8(0xe09,0x1d);
    v_knk_step_heavy = lib_split1d_step_u8(0xe0c,0x1d);
  }
  if (v_seg_cyl_cur == '\0') {
    cVar3 = lib_step2d_u8_x8y8(0x9d2a,v_knk_rpm32_hyst,v_knk_load_hyst);
    DAT_00cde4 = cVar3 + 0x2f;
    cVar3 = lib_step2d_u8_x8y8(0x9d5a,v_knk_rpm32_hyst,v_knk_load_hyst);
    DAT_00cde8 = cVar3 + 0x2f;
    if (DAT_00cde8 <= DAT_00cde4) {
      DAT_00cde4 = 0x31;
      DAT_00cde8 = 0x38;
    }
  }
  else if (v_seg_cyl_cur == '\x01') {
    cVar3 = lib_step2d_u8_x8y8(0x9d36,v_knk_rpm32_hyst,v_knk_load_hyst);
    DAT_00cde5 = cVar3 + 0x4d;
    cVar3 = lib_step2d_u8_x8y8(0x9d66,v_knk_rpm32_hyst,v_knk_load_hyst);
    DAT_00cde9 = cVar3 + 0x4d;
    if (DAT_00cde9 <= DAT_00cde5) {
      DAT_00cde5 = 0x4f;
      DAT_00cde9 = 0x56;
    }
  }
  else if (v_seg_cyl_cur == '\x02') {
    cVar3 = lib_step2d_u8_x8y8(0x9d42,v_knk_rpm32_hyst,v_knk_load_hyst);
    DAT_00cde6 = cVar3 + 0x6b;
    cVar3 = lib_step2d_u8_x8y8(0x9d72,v_knk_rpm32_hyst,v_knk_load_hyst);
    DAT_00cdea = cVar3 + 0x6b;
    if (DAT_00cdea <= DAT_00cde6) {
      DAT_00cde6 = 0x6d;
      DAT_00cdea = 0x74;
    }
  }
  else if (v_seg_cyl_cur == '\x03') {
    cVar3 = lib_step2d_u8_x8y8(0x9d1e,v_knk_rpm32_hyst,v_knk_load_hyst);
    v_knk_win_start = cVar3 + 0x11;
    cVar3 = lib_step2d_u8_x8y8(0x9d4e,v_knk_rpm32_hyst,v_knk_load_hyst);
    v_knk_win_end = cVar3 + 0x11;
    if (v_knk_win_end <= v_knk_win_start) {
      v_knk_win_start = 0x13;
      v_knk_win_end = 0x1a;
    }
  }
  v_knk_cyl_slot = v_seg_cyl_next2;
  lib_axis_set_a_u8(0x9a,0x1d,v_knk_rpm32_hyst);
  lib_axis_set_b_u8(0xab,0x1d,v_knk_load_hyst);
  if (v_knk_cyl_slot == 1) {
    uVar4 = lib_split2d_step_u8(0xcb0,0x1d);
  }
  else if (v_knk_cyl_slot == 2) {
    uVar4 = lib_split2d_step_u8(0xcf0,0x1d);
  }
  else if (v_knk_cyl_slot == 3) {
    uVar4 = lib_split2d_step_u8(0xd30,0x1d);
  }
  else {
    uVar4 = lib_split2d_step_u8(0xc70,0x1d);
  }
  if (v_seg_cyl_cur == '\0') {
    DAT_00cded = 0xe0;
    bVar2 = lib_split2d_step_u8(0xe9d,0x1d);
    DAT_00cdf5 = bVar2 | 0xc0;
    bVar2 = lib_split2d_u8(0x20e4,0x1d);
    DAT_00cdf1 = bVar2 | 0x80;
    DAT_00cdf9 = lib_step1d_u8_x8(0x9d8e,v_knk_rpm32_hyst);
  }
  else if (v_seg_cyl_cur == '\x01') {
    DAT_00cdee = 0xe0;
    bVar2 = lib_split2d_step_u8(0xedd,0x1d);
    DAT_00cdf6 = bVar2 | 0xc0;
    bVar2 = lib_split2d_u8(0x2124,0x1d);
    DAT_00cdf2 = bVar2 | 0x80;
    DAT_00cdfa = lib_step1d_u8_x8(0x9d96,v_knk_rpm32_hyst);
  }
  else if (v_seg_cyl_cur == '\x02') {
    v_knk_spi_b1 = 0xe0;
    bVar2 = lib_split2d_step_u8(0xe1d,0x1d);
    v_knk_spi_b3 = bVar2 | 0xc0;
    bVar2 = lib_split2d_u8((short)&DAT_072064,0x1d);
    v_knk_spi_b4 = bVar2 | 0x80;
    v_knk_spi_b2 = lib_step1d_u8_x8(0x9d7e,v_knk_rpm32_hyst);
  }
  else if (v_seg_cyl_cur == '\x03') {
    DAT_00cdec = 0xe0;
    bVar2 = lib_split2d_step_u8(0xe5d,0x1d);
    DAT_00cdf4 = bVar2 | 0xc0;
    bVar2 = lib_split2d_u8(0x20a4,0x1d);
    DAT_00cdf0 = bVar2 | 0x80;
    DAT_00cdf8 = lib_step1d_u8_x8(0x9d86,v_knk_rpm32_hyst);
  }
  lib_axis_idx_a_u8(0xcef,0x1c,v_knk_rpm32_hyst);
  lib_axis_idx_b_u8(0xce8,0x1c,v_knk_load_hyst);
  v_knk_cell_idx = v_lib_axis_a_idx * '\x06' + v_lib_axis_b_idx;
  uVar12 = (ushort)v_knk_cyl_slot * 0x3c + (ushort)v_knk_cell_idx + 0xc96a;
  if (*(byte *)((uint3)(v_knk_cyl_slot + 0xca63 & 0x3fff) + 0x70000) != v_knk_cell_idx) {
    bVar2 = (byte)(1 << (ushort)v_knk_cyl_slot);
    v_knk_trans_hold = v_knk_trans_hold | bVar2;
    v_knk_event_mask = v_knk_event_mask & ~bVar2;
    *(byte *)((uint3)(v_knk_cyl_slot + 0xca63 & 0x3fff) + 0x70000) = v_knk_cell_idx;
  }
  uVar6 = v_knk_flags & 0xfbff;
  v_knk_det_bits = v_knk_det_bits & ~(3 << ((ushort)v_knk_cyl_slot << 1));
  if ((v_knk_flags & 0x8000) == 0) {
    v_knk_init_skip = '\x04';
    uVar11 = 0x8000;
    uVar10 = (ushort)(byte)(&v_knk_retard_cyl)[v_knk_cyl_slot] * 0x100 + c_knk_dis_recov_step;
    v_knk_flags = uVar6;
    if (0x8000 < uVar10) {
      uVar10 = 0x8000;
    }
  }
  else {
    v_knk_flags = uVar6;
    v_knk_max_retard = lib_map2d_u8_x8y8(0x9dae,v_rpm32,v_air_charge_pred._1_1_);
    if ((((DAT_00fda0 & 0x40) == 0) && ((v_crk_flags2 & 4) == 0)) &&
       (((v_crk_flags2 & 8) == 0 && ((v_mon_status & 0x4000) == 0)))) {
      uVar6 = (ushort)v_knk_max_retard;
    }
    else {
      uVar6 = lib_mul_s8_u8_shr8((short)(char)v_knk_max_retard,v_knk_ect_scale);
    }
    bVar2 = v_knk_cyl_slot;
    if (((v_start_gear_flags & 1) == 0) || ((v_eng_flags2 & 0x400) != 0)) {
      uVar10 = uVar6 * 0x100 + 0x8000;
    }
    else {
      uVar10 = uVar6 * 0x100 - DAT_00e504;
    }
    if (0x8000 < uVar10) {
      uVar10 = 0x6000;
    }
    if ((v_cam_flags & 0x2000) == 0) {
      uVar6 = (&v_knk_cell_ret_cur)[v_knk_cyl_slot] + (v_knk_adapt_global + 0x80) * 0x100;
      if ((0x8000 < uVar6) || (uVar6 < uVar10)) {
        uVar6 = uVar10;
      }
    }
    else {
      uVar6 = 0x8000;
    }
    uVar11 = (ushort)v_knk_cyl_slot;
    (&v_knk_adapt_sum_cyl)[v_knk_cyl_slot] = uVar6;
    if (uVar10 < uVar6) {
      if (((((DAT_00fda0 & 0x40) == 0) && ((v_crk_flags2 & 4) == 0)) && ((v_crk_flags2 & 8) == 0))
         && ((v_mon_status & 0x4000) == 0)) {
        if (v_knk_init_skip == '\0') {
          uVar11 = uVar11 * 2 - 0x6a5;
          if ((ushort)*(byte *)((uint3)(uVar11 & 0x3fff) + 0x70000) <
              (ushort)(byte)(&v_knk_thr_cyl)[v_knk_cyl_slot]) {
            sVar9 = (&v_knk_dyn_ret_cyl)[bVar2];
            lib_axis_set_a_u8(0xb5,0x1d,v_rpm32);
            sVar7 = lib_split1d_u16(0x890,0x1f);
            uVar11 = sVar9 + sVar7;
            if (0x8000 < uVar11) {
              uVar11 = 0x8000;
            }
          }
          else {
            if ((ushort)(byte)(&v_knk_thr_cyl)[v_knk_cyl_slot] * 2 <
                (ushort)*(byte *)((uint3)(uVar11 & 0x3fff) + 0x70000)) {
              uVar11 = 2 << ((ushort)v_knk_cyl_slot << 1);
              bVar5 = v_knk_step_heavy;
            }
            else {
              uVar11 = 1 << ((ushort)v_knk_cyl_slot << 1);
              bVar5 = v_knk_step_norm;
            }
            v_knk_det_bits = v_knk_det_bits | uVar11;
            uVar11 = (&v_knk_dyn_ret_cyl)[bVar2] + (ushort)bVar5 * -0x100;
            if (0x8000 < uVar11) {
              uVar11 = 0;
            }
            v_knk_flags = v_knk_flags | 0x400;
            v_knk_event_mask = v_knk_event_mask | (byte)(1 << (ushort)v_knk_cyl_slot);
          }
          uVar1 = (ushort)v_knk_dyn_avg * 0x100;
          if (uVar1 < uVar11) {
            if ((ushort)c_knk_cyl_spread * 0x100 < uVar11 + (ushort)v_knk_dyn_avg * -0x100) {
              sVar9 = (ushort)v_knk_dyn_avg + (ushort)c_knk_cyl_spread;
              goto LAB_0c23ba;
            }
          }
          else if ((ushort)c_knk_cyl_spread * 0x100 < uVar1 - uVar11) {
            sVar9 = (ushort)v_knk_dyn_avg - (ushort)c_knk_cyl_spread;
LAB_0c23ba:
            uVar11 = sVar9 * 0x100;
            if (v_knk_diag_hold < 3) {
              v_knk_diag_hold = 3;
            }
          }
        }
        else {
          v_knk_init_skip = v_knk_init_skip + -1;
          uVar11 = 0x8000;
        }
      }
      else {
        v_knk_diag_hold = 200;
        uVar11 = ((ushort)*(byte *)((int3)&v_knk_dyn_ret_cyl + (uint3)bVar2 * 2 + 1) -
                 (ushort)v_knk_step_norm) * 0x100;
        if (0x8000 < uVar11) {
          uVar11 = 0;
        }
      }
      if (uVar6 + uVar11 + 0x8000 < uVar10) {
        uVar11 = (uVar10 - uVar6) + 0x8000;
      }
      else {
        uVar10 = uVar6 + uVar11 + 0x8000;
      }
    }
    else {
      uVar11 = 0x8000;
    }
  }
  (&v_knk_dyn_ret_cyl)[v_knk_cyl_slot] = uVar11;
  uVar6 = v_knk_cyl_slot + 0xca5a;
  *(char *)((uint3)(uVar6 & 0x3fff) + 0x70000) = (char)(uVar10 >> 8);
  if (v_knk_cyl_slot == c_knk_ref_cyl_slot) {
    v_knk_ref_cyl_ret = *(byte *)((uint3)(uVar6 & 0x3fff) + 0x70000);
  }
  if ((((v_knk_cyl_slot == c_knk_xcyl_dst_a) && (c_knk_xcyl_copy_a <= v_knk_rpm32_hyst)) ||
      ((v_knk_cyl_slot == c_knk_xcyl_dst_b && (c_knk_xcyl_copy_b <= v_knk_rpm32_hyst)))) &&
     (v_knk_ref_cyl_ret < *(byte *)((uint3)(uVar6 & 0x3fff) + 0x70000))) {
    *(byte *)((uint3)(uVar6 & 0x3fff) + 0x70000) = v_knk_ref_cyl_ret;
  }
  lib_axis_idx_a_u8(0xcef,0x1c,v_knk_rpm32_hyst);
  uVar6 = (&v_knk_cell_ret_cur)[v_knk_cyl_slot];
  if (((((c_knk_adapt_en == '\0') || ((v_obd_mon_inhibit & 0x10) != 0)) ||
       (((((v_knk_flags & 0x8000) == 0 ||
          ((((v_knk_flags & 0x200) != 0 || ((v_knk_flags & 0x100) != 0)) ||
           ((v_crk_flags2 & 4) != 0)))) ||
         ((((v_crk_flags2 & 8) != 0 || (v_thr_limp_level != '\0')) || ((v_eng_flags & 4) != 0)))) ||
        (((v_start_gear_flags & 1) != 0 || ((DAT_00fda0 & 0x40) != 0)))))) ||
      ((((v_flt_present_bits & 0x10) != 0 ||
        ((((v_flt_present_bits & 0x80) != 0 || ((v_flt_present_bits & 0x40) != 0)) ||
         ((v_air_sens_flags & 0x400) != 0)))) ||
       (((DAT_00fdaa & 0x4000) != 0 || ((DAT_00fda2 & 4) != 0)))))) ||
     (((DAT_00fda2 & 8) != 0 ||
      ((((DAT_00fda2 & 0x10) != 0 || ((DAT_00fda2 & 0x20) != 0)) ||
       ((v_knk_diag_hold != 0 ||
        (bVar2 = lib_split1d_step_u8(0x106d,0x1d), v_air_charge_pred._1_1_ < bVar2)))))))) {
    v_knk_flags = v_knk_flags & 0xdfff;
    uVar12 = (ushort)*(byte *)((uint3)(uVar12 & 0x3fff) + 0x70000) * 0x100;
    if (uVar12 < uVar6) {
      uVar6 = uVar6 + (ushort)c_knk_cell_slew_step * -0x40;
      if (uVar12 <= uVar6) goto LAB_0c26b6;
    }
    else {
      uVar6 = uVar6 + (ushort)c_knk_cell_slew_step * 0x40;
      if (uVar6 <= uVar12) goto LAB_0c26b6;
    }
    uVar6 = uVar12;
  }
  else {
    v_knk_flags = v_knk_flags | 0x2000;
    if (v_knk_init_skip == '\0') {
      if (((ushort)v_knk_trans_hold & 1 << (ushort)v_knk_cyl_slot) == 0) {
        if ((ushort)c_knk_dyn_ret_adv_thr < uVar11 >> 8) {
          lib_axis_set_a_u8(0xb5,0x1d,v_rpm32);
          sVar9 = lib_split1d_u16(0x884,0x1f);
          uVar6 = uVar6 + sVar9;
          if (0x7fff < uVar6) {
            uVar6 = 0x8000;
          }
        }
        else {
          lib_axis_set_a_u8(0xb5,0x1d,v_rpm32);
          uVar8 = lib_split1d_u16(0x890,0x1f);
          if (((((ushort)v_knk_event_mask & 1 << (ushort)v_knk_cyl_slot) != 0) &&
              (uVar10 = ((c_knk_adapt_trig_ofs + 0x80) - (ushort)v_knk_step_norm) * 0x100,
              uVar11 < uVar10)) && (uVar10 < (ushort)c_knk_dyn_ret_adv_thr * 0x100)) {
            if (uVar11 < uVar10 + (ushort)c_knk_adapt_fast_delta * -0x100) {
              sVar9 = lib_mul_u16_shr8_sat(uVar8,(ushort)c_knk_adapt_ret_gain_hi << 2);
            }
            else {
              sVar9 = lib_mul_u16_u8_shr8(uVar8,c_knk_adapt_ret_gain_lo);
            }
            if (sVar9 == 0) {
              sVar9 = 1;
            }
            lib_axis_idx_a_u8(0xd2,0x1d,v_rpm32);
            sVar7 = lib_split1d_step_u8(0xdf7,0x1d);
            if (uVar6 - sVar9 < (ushort)(sVar7 * 0x100)) {
              sVar7 = lib_split1d_step_u8(0xdf7,0x1d);
              uVar6 = sVar7 << 8;
            }
            else {
              uVar6 = uVar6 - sVar9;
            }
            uVar11 = (ushort)v_knk_cyl_slot * 2 + 0xd696;
            uVar10 = sVar9 + *(short *)((uint3)(uVar11 & 0x3fff) + 0x70000);
            if (0x8000 < uVar10) {
              uVar10 = 0x8000;
            }
            *(ushort *)((uint3)(uVar11 & 0x3fff) + 0x70000) = uVar10;
          }
        }
        *(char *)((uint3)(uVar12 & 0x3fff) + 0x70000) = (char)(uVar6 >> 8);
        goto LAB_0c26b6;
      }
      uVar12 = (ushort)*(byte *)((uint3)(uVar12 & 0x3fff) + 0x70000) * 0x100;
      if (uVar12 < uVar6) {
        uVar6 = uVar6 + (ushort)c_knk_cell_slew_step * -0x40;
        if (uVar12 <= uVar6) goto LAB_0c26b6;
      }
      else {
        uVar6 = uVar6 + (ushort)c_knk_cell_slew_step * 0x40;
        if (uVar6 <= uVar12) goto LAB_0c26b6;
      }
    }
    else {
      uVar12 = (ushort)*(byte *)((uint3)(uVar12 & 0x3fff) + 0x70000) << 8;
    }
    uVar6 = uVar12;
    v_knk_trans_hold = v_knk_trans_hold & ~(byte)(1 << (ushort)v_knk_cyl_slot);
  }
LAB_0c26b6:
  (&v_knk_cell_ret_cur)[v_knk_cyl_slot] = uVar6;
  if (v_knk_cyl_slot == 0) {
    uVar11 = 0;
    uVar6 = 0;
    sVar9 = 0;
    uVar12 = 0;
    do {
      uVar12 = uVar12 + (*(ushort *)((int3)&v_knk_cell_ret_cur + (uint3)(uVar11 << 1)) >> 2);
      sVar9 = sVar9 + (*(ushort *)((int3)&v_knk_dyn_ret_cyl + (uint3)(uVar11 << 1)) >> 2);
      uVar6 = uVar6 + (byte)(&v_knk_retard_cyl)[uVar11];
      uVar11 = uVar11 + 1;
    } while (uVar11 < 4);
    v_knk_dyn_avg = (byte)((ushort)sVar9 >> 8);
    v_knk_retard_avg = (undefined1)(uVar6 >> 2);
    lib_axis_idx_a_u8(0xcef,0x1c,v_knk_rpm32_hyst);
    if ((((v_knk_flags & 0x2000) == 0) || ((v_temp_flags & 0x10) == 0)) ||
       (bVar2 = lib_split1d_step_u8(0x1063,0x1d), v_air_charge_pred._1_1_ < bVar2)) {
      v_knk_flags = v_knk_flags & 0xefff;
    }
    else {
      v_knk_flags = v_knk_flags | 0x1000;
      if (uVar12 < (ushort)c_knk_glob_inc_thr * 0x100) {
        if (uVar12 <= (ushort)c_knk_glob_dec_thr * 0x100) {
          v_knk_glob_inc_tmr = c_knk_glob_inc_tmr;
          if (v_knk_glob_dec_tmr == 0) {
            v_knk_glob_dec_tmr = c_knk_glob_dec_tmr;
            if (c_knk_glob_min < v_knk_adapt_global) {
              v_knk_adapt_global = v_knk_adapt_global - 1;
            }
            else {
              v_knk_adapt_global = c_knk_glob_min;
            }
          }
          else {
            v_knk_glob_dec_tmr = v_knk_glob_dec_tmr + -1;
          }
        }
      }
      else {
        v_knk_glob_dec_tmr = c_knk_glob_dec_tmr;
        if (v_knk_glob_inc_tmr == 0) {
          v_knk_glob_inc_tmr = c_knk_glob_inc_tmr;
          if (v_knk_adapt_global < 0x80) {
            v_knk_adapt_global = v_knk_adapt_global + 1;
          }
        }
        else {
          v_knk_glob_inc_tmr = v_knk_glob_inc_tmr + -1;
        }
      }
    }
  }
  bVar2 = v_rpm_grad;
  if ((char)v_rpm_grad < '\0') {
    bVar2 = -v_rpm_grad;
  }
  bVar5 = lib_step1d_u8_x8(0x9d9e,v_knk_rpm32_hyst);
  if (bVar2 < bVar5) {
    v_knk_flags = v_knk_flags & 0xfeff;
  }
  else {
    v_knk_flags = v_knk_flags | 0x100;
  }
  bVar2 = (byte)(v_knk_flags >> 8);
  if ((bool)((bVar2 & 2) >> 1 | bVar2 & 1)) {
    v_knk_trans_hold_cbdd = lib_step1d_u8_x8(0x9da6,v_rpm32);
    bVar2 = c_knk_pt1_trans;
  }
  else {
    bVar2 = c_knk_pt1_norm;
    if (v_knk_trans_hold_cbdd != '\0') {
      v_knk_trans_hold_cbdd = v_knk_trans_hold_cbdd + -1;
      bVar2 = c_knk_pt1_trans;
    }
  }
  uVar8 = *(undefined2 *)(&v_knk_integ + (uint3)v_knk_cyl_slot * 2);
  sVar9 = (ushort)v_knk_cyl_slot * 2;
  uVar12 = 3 << sVar9;
  if ((v_knk_flags & 0x400) == 0) {
    v_knk_noise_freeze = v_knk_noise_freeze & ~uVar12;
  }
  else if ((uVar12 & v_knk_noise_freeze) != uVar12) {
    uVar8 = (&v_knk_noise_floor)[v_knk_cyl_slot];
    if ((1 << sVar9 & v_knk_noise_freeze) == 0) {
      v_knk_noise_freeze = v_knk_noise_freeze | 1 << sVar9;
    }
    else {
      v_knk_noise_freeze = v_knk_noise_freeze | 1 << sVar9 + 1;
    }
  }
  uVar8 = lib_lerp_u16((&v_knk_noise_floor)[v_knk_cyl_slot],uVar8,(ushort)bVar2 << 8);
  bVar2 = v_knk_cyl_slot;
  uVar12 = (ushort)v_knk_cyl_slot * 2 + 0xd686;
  *(undefined2 *)((uint3)(uVar12 & 0x3fff) + 0x70000) = uVar8;
  if (*(byte *)((int3)&v_knk_noise_floor + (uint3)bVar2 * 2 + 1) < c_knk_nf_thr_floor) {
    uVar12 = (ushort)c_knk_nf_thr_floor << 8;
  }
  else {
    uVar12 = *(ushort *)((uint3)(uVar12 & 0x3fff) + 0x70000);
  }
  uVar8 = lib_sub_sat_u16(uVar4,0x20);
  lib_axis_idx_a_u8(0xc9,0x1d,
                    *(undefined1 *)((int3)&v_knk_noise_floor + (uint3)v_knk_cyl_slot * 2 + 1));
  uVar6 = lib_split1d_step_u8(0xc68,0x1d);
  uVar8 = lib_mul_u16_shr8_sat(uVar8,(uVar6 & 0xff) << 3);
  lib_axis_idx_a_u8(0xc0,0x1d,(&v_knk_retard_cyl)[v_knk_cyl_slot]);
  uVar6 = lib_split1d_step_u8(0xc60,0x1d);
  uVar8 = lib_mul_u16_shr8_sat(uVar8,(uVar6 & 0xff) << 3);
  sVar9 = lib_add_sat_u16(uVar8,0x20);
  uVar12 = (uVar12 >> 8) * sVar9 >> 5;
  if ((((v_knk_flags & 0x100) != 0) || ((v_knk_flags & 0x200) != 0)) ||
     (v_knk_trans_hold_cbdd != '\0')) {
    uVar12 = uVar12 * c_knk_trans_mult >> 5;
  }
  if (c_knk_thr_max < uVar12) {
    uVar12 = (ushort)c_knk_thr_max;
  }
  (&v_knk_thr_cyl)[v_knk_cyl_slot] = (char)uVar12;
  knk_diag_dispatch();
  return;
}


/* ---- disassembly ----
0c1de4  mov [-r0],r9
0c1de6  mov [-r0],r8
0c1de8  mov [-r0],r7
0c1dea  mov [-r0],r6
0c1dec  sub r0,#0x2
0c1dee  movb RL1,0xcada
0c1df2  cmpb RL1,0xca6f
0c1df6  jmpr cc_ULE,0x0c1e02
0c1df8  movbz r9,RL1
0c1dfa  movbz r12,0xca6f
0c1dfe  sub r9,r12
0c1e00  jmpr cc_UC,0x0c1e0c
0c1e02  LAB_0c1e02: movbz r9,0xca6f
0c1e06  movbz r8,0xcada
0c1e0a  sub r9,r8
0c1e0c  LAB_0c1e0c: movbz r8,0x267
0c1e10  cmp r9,r8
0c1e12  jmpr cc_C,0x0c1e1c
0c1e14  movb RL6,0xcada
0c1e18  movb 0xca6f,RL6
0c1e1c  LAB_0c1e1c: movb RL6,0xd6df
0c1e20  cmpb RL6,0xca6e
0c1e24  jmpr cc_ULE,0x0c1e30
0c1e26  movbz r9,RL6
0c1e28  movbz r8,0xca6e
0c1e2c  sub r9,r8
0c1e2e  jmpr cc_UC,0x0c1e3a
0c1e30  LAB_0c1e30: movbz r8,0xd6df
0c1e34  movbz r9,0xca6e
0c1e38  sub r9,r8
0c1e3a  LAB_0c1e3a: movbz r8,0x1ff
0c1e3e  cmp r9,r8
0c1e40  jmpr cc_C,0x0c1e4a
0c1e42  movb RL6,0xd6df
0c1e46  movb 0xca6e,RL6
0c1e4a  LAB_0c1e4a: mov r12,#0x9d12
0c1e4e  movbz r13,0xcada
0c1e52  movbz r14,0xcb55
0c1e56  calls 0x0a36bc
0c1e5a  cmpb RL4,0xca6e
0c1e5e  jmpr cc_UGT,0x0c1e9c
0c1e60  jb 0xfdbe.0x1,0x0c1e9c
0c1e64  jb 0xfdbe.0x0,0x0c1e9c
0c1e68  bset 0xfdae.0xf
0c1e6a  mov r12,#0xbc
0c1e6e  mov r13,#0x1d
0c1e72  movbz r14,0xca6f
0c1e76  calls 0x0a33a8
0c1e7a  mov r12,#0xe09
0c1e7e  mov r13,#0x1d
0c1e82  calls 0x0a3358
0c1e86  movb 0xca68,RL4
0c1e8a  mov r12,#0xe0c
0c1e8e  mov r13,#0x1d
0c1e92  calls 0x0a3358
0c1e96  movb 0xca69,RL4
0c1e9a  jmpr cc_UC,0x0c1e9e
0c1e9c  LAB_0c1e9c: bclr 0xfdae.0xf
0c1e9e  LAB_0c1e9e: movb RL6,0xcae0
0c1ea2  jmpr cc_EQ,0x0c1eb8
0c1ea4  cmpb RL6,#0x1
0c1ea6  jmpr cc_EQ,0x0c1f08
0c1ea8  cmpb RL6,#0x2
0c1eaa  jmpa cc_EQ,0x0c1f58
0c1eae  cmpb RL6,#0x3
0c1eb0  jmpa cc_EQ,0x0c1fa4
0c1eb4  jmpa cc_UC,0x0c1fee
0c1eb8  LAB_0c1eb8: mov r12,#0x9d2a
0c1ebc  movbz r13,0xca6f
0c1ec0  movbz r14,0xca6e
0c1ec4  calls 0x0a4084
0c1ec8  addb RL4,#0x2f
0c1ecc  movb 0xcde4,RL4
0c1ed0  mov r12,#0x9d5a
0c1ed4  movbz r13,0xca6f
0c1ed8  movbz r14,0xca6e
0c1edc  calls 0x0a4084
0c1ee0  addb RL4,#0x2f
0c1ee4  movb 0xcde8,RL4
0c1ee8  movb RL6,0xcde8
0c1eec  cmpb RL6,0xcde4
0c1ef0  jmpa cc_UGT,0x0c1fee
0c1ef4  movb RL6,#0x31
0c1ef8  movb 0xcde4,RL6
0c1efc  movb RL7,#0x38
0c1f00  movb 0xcde8,RL7
0c1f04  jmpa cc_UC,0x0c1fee
0c1f08  LAB_0c1f08: mov r12,#0x9d36
0c1f0c  movbz r13,0xca6f
0c1f10  movbz r14,0xca6e
0c1f14  calls 0x0a4084
0c1f18  addb RL4,#0x4d
0c1f1c  movb 0xcde5,RL4
0c1f20  mov r12,#0x9d66
0c1f24  movbz r13,0xca6f
0c1f28  movbz r14,0xca6e
0c1f2c  calls 0x0a4084
0c1f30  addb RL4,#0x4d
0c1f34  movb 0xcde9,RL4
0c1f38  movb RL6,0xcde9
0c1f3c  cmpb RL6,0xcde5
0c1f40  jmpa cc_UGT,0x0c1fee
0c1f44  movb RL6,#0x4f
0c1f48  movb 0xcde5,RL6
0c1f4c  movb RL7,#0x56
0c1f50  movb 0xcde9,RL7
0c1f54  jmpa cc_UC,0x0c1fee
0c1f58  LAB_0c1f58: mov r12,#0x9d42
0c1f5c  movbz r13,0xca6f
0c1f60  movbz r14,0xca6e
0c1f64  calls 0x0a4084
0c1f68  addb RL4,#0x6b
0c1f6c  movb 0xcde6,RL4
0c1f70  mov r12,#0x9d72
0c1f74  movbz r13,0xca6f
0c1f78  movbz r14,0xca6e
0c1f7c  calls 0x0a4084
0c1f80  addb RL4,#0x6b
0c1f84  movb 0xcdea,RL4
0c1f88  movb RL6,0xcdea
0c1f8c  cmpb RL6,0xcde6
0c1f90  jmpr cc_UGT,0x0c1fee
0c1f92  movb RL6,#0x6d
0c1f96  movb 0xcde6,RL6
0c1f9a  movb RL7,#0x74
0c1f9e  movb 0xcdea,RL7
0c1fa2  jmpr cc_UC,0x0c1fee
0c1fa4  LAB_0c1fa4: mov r12,#0x9d1e
0c1fa8  movbz r13,0xca6f
0c1fac  movbz r14,0xca6e
0c1fb0  calls 0x0a4084
0c1fb4  addb RL4,#0x11
0c1fb8  movb 0xcde3,RL4
0c1fbc  mov r12,#0x9d4e
0c1fc0  movbz r13,0xca6f
0c1fc4  movbz r14,0xca6e
0c1fc8  calls 0x0a4084
0c1fcc  addb RL4,#0x11
0c1fd0  movb 0xcde7,RL4
0c1fd4  movb RL6,0xcde7
0c1fd8  cmpb RL6,0xcde3
0c1fdc  jmpr cc_UGT,0x0c1fee
0c1fde  movb RL6,#0x13
0c1fe2  movb 0xcde3,RL6
0c1fe6  movb RL7,#0x1a
0c1fea  movb 0xcde7,RL7
0c1fee  LAB_0c1fee: movb RL6,0xcade
0c1ff2  movb 0xca5e,RL6
0c1ff6  mov r12,#0x9a
0c1ffa  mov r13,#0x1d
0c1ffe  movbz r14,0xca6f
0c2002  calls 0x0a3002
0c2006  mov r12,#0xab
0c200a  mov r13,#0x1d
0c200e  movbz r14,0xca6e
0c2012  calls 0x0a3058
0c2016  movb RL6,0xca5e
0c201a  cmpb RL6,#0x1
0c201c  jmpr cc_EQ,0x0c2028
0c201e  cmpb RL6,#0x2
0c2020  jmpr cc_EQ,0x0c2038
0c2022  cmpb RL6,#0x3
0c2024  jmpr cc_EQ,0x0c2048
0c2026  jmpr cc_UC,0x0c2058
0c2028  LAB_0c2028: mov r12,#0xcb0
0c202c  mov r13,#0x1d
0c2030  calls 0x0a3372
0c2034  movbz r7,RL4
0c2036  jmpr cc_UC,0x0c2066
0c2038  LAB_0c2038: mov r12,#0xcf0
0c203c  mov r13,#0x1d
0c2040  calls 0x0a3372
0c2044  movbz r7,RL4
0c2046  jmpr cc_UC,0x0c2066
0c2048  LAB_0c2048: mov r12,#0xd30
0c204c  mov r13,#0x1d
0c2050  calls 0x0a3372
0c2054  movbz r7,RL4
0c2056  jmpr cc_UC,0x0c2066
0c2058  LAB_0c2058: mov r12,#0xc70
0c205c  mov r13,#0x1d
0c2060  calls 0x0a3372
0c2064  movbz r7,RL4
0c2066  LAB_0c2066: movb RL6,0xcae0
0c206a  jmpr cc_EQ,0x0c2080
0c206c  cmpb RL6,#0x1
0c206e  jmpr cc_EQ,0x0c20c2
0c2070  cmpb RL6,#0x2
0c2072  jmpa cc_EQ,0x0c2104
0c2076  cmpb RL6,#0x3
0c2078  jmpa cc_EQ,0x0c2144
0c207c  jmpa cc_UC,0x0c2182
0c2080  LAB_0c2080: movb RL6,#0xe0
0c2084  movb 0xcded,RL6
0c2088  mov r12,#0xe9d
0c208c  mov r13,#0x1d
0c2090  calls 0x0a3372
0c2094  orb RL4,#0xc0
0c2098  movb 0xcdf5,RL4
0c209c  mov r12,#0x20e4
0c20a0  mov r13,#0x1d
0c20a4  calls 0x0a31d8
0c20a8  bset r4.0x7
0c20aa  movb 0xcdf1,RL4
0c20ae  mov r12,#0x9d8e
0c20b2  movbz r13,0xca6f
0c20b6  calls 0x0a3fdc
0c20ba  movb 0xcdf9,RL4
0c20be  jmpa cc_UC,0x0c2182
0c20c2  LAB_0c20c2: movb RL6,#0xe0
0c20c6  movb 0xcdee,RL6
0c20ca  mov r12,#0xedd
0c20ce  mov r13,#0x1d
0c20d2  calls 0x0a3372
0c20d6  orb RL4,#0xc0
0c20da  movb 0xcdf6,RL4
0c20de  mov r12,#0x2124
0c20e2  mov r13,#0x1d
0c20e6  calls 0x0a31d8
0c20ea  bset r4.0x7
0c20ec  movb 0xcdf2,RL4
0c20f0  mov r12,#0x9d96
0c20f4  movbz r13,0xca6f
0c20f8  calls 0x0a3fdc
0c20fc  movb 0xcdfa,RL4
0c2100  jmpa cc_UC,0x0c2182
0c2104  LAB_0c2104: movb RL6,#0xe0
0c2108  movb 0xcdeb,RL6
0c210c  mov r12,#0xe1d
0c2110  mov r13,#0x1d
0c2114  calls 0x0a3372
0c2118  orb RL4,#0xc0
0c211c  movb 0xcdf3,RL4
0c2120  mov r12,#0x2064
0c2124  mov r13,#0x1d
0c2128  calls 0x0a31d8
0c212c  bset r4.0x7
0c212e  movb 0xcdef,RL4
0c2132  mov r12,#0x9d7e
0c2136  movbz r13,0xca6f
0c213a  calls 0x0a3fdc
0c213e  movb 0xcdf7,RL4
0c2142  jmpr cc_UC,0x0c2182
0c2144  LAB_0c2144: movb RL6,#0xe0
0c2148  movb 0xcdec,RL6
0c214c  mov r12,#0xe5d
0c2150  mov r13,#0x1d
0c2154  calls 0x0a3372
0c2158  orb RL4,#0xc0
0c215c  movb 0xcdf4,RL4
0c2160  mov r12,#0x20a4
0c2164  mov r13,#0x1d
0c2168  calls 0x0a31d8
0c216c  bset r4.0x7
0c216e  movb 0xcdf0,RL4
0c2172  mov r12,#0x9d86
0c2176  movbz r13,0xca6f
0c217a  calls 0x0a3fdc
0c217e  movb 0xcdf8,RL4
0c2182  LAB_0c2182: mov r12,#0xcef
0c2186  mov r13,#0x1c
0c218a  movbz r14,0xca6f
0c218e  calls 0x0a33a8
0c2192  mov r12,#0xce8
0c2196  mov r13,#0x1c
0c219a  movbz r14,0xca6e
0c219e  calls 0x0a33e0
0c21a2  movbz r8,0xcc45
0c21a6  mov r6,r8
0c21a8  shl r6,#0x2
0c21aa  sub r6,r8
0c21ac  shl r6,#0x1
0c21ae  addb RL6,0xcc46
0c21b2  movb 0xca62,RL6
0c21b6  movbz r8,0xca5e
0c21ba  mov r9,r8
0c21bc  shl r9,#0x4
0c21be  sub r9,r8
0c21c0  shl r9,#0x2
0c21c2  movbz r8,RL6
0c21c4  add r9,r8
0c21c6  mov r8,#0xc96a
0c21ca  add r8,r9
0c21cc  mov [r0],r8
0c21ce  mov r12,#0xca63
0c21d2  movbz r9,0xca5e
0c21d6  add r12,r9
0c21d8  movb RL1,[r12]
0c21da  cmpb RL1,0xca62
0c21de  jmpr cc_EQ,0x0c21f6
0c21e0  movbz r9,0xca5e
0c21e4  mov r1,#0x1
0c21e6  shl r1,r9
0c21e8  orb 0xca70,RL1
0c21ec  cplb RL1
0c21ee  andb 0xca73,RL1
0c21f2  movb [r12],0xca62
0c21f6  LAB_0c21f6: bclr 0xfdae.0xa
0c21f8  movbz r8,0xca5e
0c21fc  shl r8,#0x1
0c21fe  mov r9,#0x3
0c2200  shl r9,r8
0c2202  cpl r9
0c2204  and 0xd6a6,r9
0c2208  jb 0xfdae.0xf,0x0c2210
0c220c  jmpa cc_UC,0x0c23f8
0c2210  LAB_0c2210: mov r12,#0x9dae
0c2214  movbz r13,0xcada
0c2218  movbz r14,0xd6df
0c221c  calls 0x0a36bc
0c2220  movb 0xca72,RL4
0c2224  jb 0xfda0.0x6,0x0c2234
0c2228  jb 0xfd8e.0x2,0x0c2234
0c222c  jb 0xfd8e.0x3,0x0c2234
0c2230  jnb 0xfd94.0xe,0x0c2246
0c2234  LAB_0c2234: movbs r12,0xca72
0c2238  movbz r13,0xca61
0c223c  calls 0x0a4884
0c2240  movbz r6,RL4
0c2242  shl r6,#0x8
0c2244  jmpr cc_UC,0x0c224e
0c2246  LAB_0c2246: movb RL1,0xca72
0c224a  movbz r6,RL1
0c224c  shl r6,#0x8
0c224e  LAB_0c224e: jnb 0xfdc4.0x0,0x0c225e
0c2252  jb 0xfdc2.0xa,0x0c225e
0c2256  mov r8,0xe504
0c225a  sub r6,r8
0c225c  jmpr cc_UC,0x0c2262
0c225e  LAB_0c225e: sub r6,#0x8000
0c2262  LAB_0c2262: cmp r6,#0x8000
0c2266  jmpr cc_ULE,0x0c226c
0c2268  mov r6,#0x6000
0c226c  LAB_0c226c: jb 0xfd50.0xd,0x0c2294
0c2270  movbz r8,0xca5e
0c2274  shl r8,#0x1
0c2276  mov r9,[r8+#0xd68e]
0c227a  movbz r8,0xca75
0c227e  add r8,#0x80
0c2282  shl r8,#0x8
0c2284  add r9,r8
0c2286  cmp r9,#0x8000
0c228a  jmpr cc_UGT,0x0c2290
0c228c  cmp r9,r6
0c228e  jmpr cc_NC,0x0c2298
0c2290  LAB_0c2290: mov r9,r6
0c2292  jmpr cc_UC,0x0c2298
0c2294  LAB_0c2294: mov r9,#0x8000
0c2298  LAB_0c2298: movbz r12,0xca5e
0c229c  shl r12,#0x1
0c229e  mov [r12+#0xd69e],r9
0c22a2  cmp r9,r6
0c22a4  jmpa cc_ULE,0x0c23f0
0c22a8  jb 0xfda0.0x6,0x0c22b8
0c22ac  jb 0xfd8e.0x2,0x0c22b8
0c22b0  jb 0xfd8e.0x3,0x0c22b8
0c22b4  jnb 0xfd94.0xe,0x0c22dc
0c22b8  LAB_0c22b8: movb RL1,#0xc8
0c22bc  movb 0xca71,RL1
0c22c0  movb RL2,[r12+#0xd697]
0c22c4  movbz r8,RL2
0c22c6  movbz r12,0xca68
0c22ca  sub r8,r12
0c22cc  shl r8,#0x8
0c22ce  cmp r8,#0x8000
0c22d2  jmpa cc_ULE,0x0c23d2
0c22d6  mov r8,#0x0
0c22d8  jmpa cc_UC,0x0c23d2
0c22dc  LAB_0c22dc: movb RL1,0xca67
0c22e0  jmpa cc_NE,0x0c23ca
0c22e4  movbz r13,0xca5e
0c22e8  movb RL2,[r13+#0xca6a]
0c22ec  movbz r8,RL2
0c22ee  mov r13,#0xf95b
0c22f2  add r13,r12
0c22f4  movb RL2,[r13]
0c22f6  movbz r14,RL2
0c22f8  cmp r14,r8
0c22fa  jmpr cc_C,0x0c2350
0c22fc  movb RL2,[r13]
0c22fe  movbz r13,RL2
0c2300  shl r8,#0x1
0c2302  cmp r13,r8
0c2304  jmpr cc_ULE,0x0c231c
0c2306  movbz r8,0xca69
0c230a  shl r8,#0x8
0c230c  movbz r13,0xca5e
0c2310  shl r13,#0x1
0c2312  mov r14,#0x2
0c2314  shl r14,r13
0c2316  or 0xd6a6,r14
0c231a  jmpr cc_UC,0x0c2330
0c231c  LAB_0c231c: movbz r8,0xca68
0c2320  shl r8,#0x8
0c2322  movbz r13,0xca5e
0c2326  shl r13,#0x1
0c2328  mov r14,#0x1
0c232a  shl r14,r13
0c232c  or 0xd6a6,r14
0c2330  LAB_0c2330: mov r13,r8
0c2332  mov r8,[r12+#0xd696]
0c2336  sub r8,r13
0c2338  cmp r8,#0x8000
0c233c  jmpr cc_ULE,0x0c2340
0c233e  mov r8,#0x0
0c2340  LAB_0c2340: bset 0xfdae.0xa
0c2342  movbz r12,0xca5e
0c2346  mov r1,#0x1
0c2348  shl r1,r12
0c234a  orb 0xca73,RL1
0c234e  jmpr cc_UC,0x0c237c
0c2350  LAB_0c2350: mov r8,[r12+#0xd696]
0c2354  mov r12,#0xb5
0c2358  mov r13,#0x1d
0c235c  movbz r14,0xcada
0c2360  calls 0x0a3002
0c2364  mov r12,#0x890
0c2368  mov r13,#0x1f
0c236c  calls 0x0a31a0
0c2370  add r8,r4
0c2372  cmp r8,#0x8000
0c2376  jmpr cc_ULE,0x0c237c
0c2378  mov r8,#0x8000
0c237c  LAB_0c237c: movbz r12,0xca5f
0c2380  shl r12,#0x8
0c2382  cmp r12,r8
0c2384  jmpr cc_NC,0x0c23a2
0c2386  mov r13,r8
0c2388  sub r13,r12
0c238a  movbz r12,0x1cb
0c238e  shl r12,#0x8
0c2390  cmp r13,r12
0c2392  jmpr cc_ULE,0x0c23d2
0c2394  movbz r8,0xca5f
0c2398  movbz r12,0x1cb
0c239c  add r8,r12
0c239e  shl r8,#0x8
0c23a0  jmpr cc_UC,0x0c23ba
0c23a2  LAB_0c23a2: sub r12,r8
0c23a4  movbz r13,0x1cb
0c23a8  shl r13,#0x8
0c23aa  cmp r12,r13
0c23ac  jmpr cc_ULE,0x0c23d2
0c23ae  movbz r8,0xca5f
0c23b2  movbz r12,0x1cb
0c23b6  sub r8,r12
0c23b8  shl r8,#0x8
0c23ba  LAB_0c23ba: movb RL1,0xca71
0c23be  cmpb RL1,#0x3
0c23c0  jmpr cc_NC,0x0c23d2
0c23c2  movb RL2,#0x3
0c23c4  movb 0xca71,RL2
0c23c8  jmpr cc_UC,0x0c23d2
0c23ca  LAB_0c23ca: addb 0xca67,0xff1e
0c23ce  mov r8,#0x8000
0c23d2  LAB_0c23d2: mov r12,r9
0c23d4  add r12,r8
0c23d6  sub r12,#0x8000
0c23da  cmp r12,r6
0c23dc  jmpr cc_NC,0x0c23e8
0c23de  mov r8,r6
0c23e0  sub r8,r9
0c23e2  add r8,#0x8000
0c23e6  jmpr cc_UC,0x0c23f4
0c23e8  LAB_0c23e8: add r9,r8
0c23ea  sub r9,#0x8000
0c23ee  jmpr cc_UC,0x0c241e
0c23f0  LAB_0c23f0: mov r8,#0x8000
0c23f4  LAB_0c23f4: mov r9,r6
0c23f6  jmpr cc_UC,0x0c241e
0c23f8  LAB_0c23f8: movb RL6,#0x4
0c23fa  movb 0xca67,RL6
0c23fe  mov r8,#0x8000
0c2402  movbz r12,0xca5e
0c2406  movb RL1,[r12+#0xca5a]
0c240a  movbz r9,RL1
0c240c  shl r9,#0x8
0c240e  mov r12,0x5de
0c2412  add r9,r12
0c2414  cmp r9,#0x8000
0c2418  jmpr cc_ULE,0x0c241e
0c241a  mov r9,#0x8000
0c241e  LAB_0c241e: movbz r6,0xca5e
0c2422  shl r6,#0x1
0c2424  mov [r6+#0xd696],r8
0c2428  shr r9,#0x8
0c242a  mov r6,r9
0c242c  mov r12,#0xca5a
0c2430  movbz r9,0xca5e
0c2434  add r12,r9
0c2436  movb [r12],RL6
0c2438  movb RL6,0xca5e
0c243c  cmpb RL6,0x1cf
0c2440  jmpr cc_NE,0x0c2446
0c2442  movb 0xca74,[r12]
0c2446  LAB_0c2446: movb RL6,0xca5e
0c244a  cmpb RL6,0x1d0
0c244e  jmpr cc_NE,0x0c245a
0c2450  movb RL1,0xca6f
0c2454  cmpb RL1,0x1cd
0c2458  jmpr cc_NC,0x0c246e
0c245a  LAB_0c245a: movb RL6,0xca5e
0c245e  cmpb RL6,0x1d1
0c2462  jmpr cc_NE,0x0c247a
0c2464  movb RL1,0xca6f
0c2468  cmpb RL1,0x1ce
0c246c  jmpr cc_C,0x0c247a
0c246e  LAB_0c246e: movb RL6,[r12]
0c2470  cmpb RL6,0xca74
0c2474  jmpr cc_ULE,0x0c247a
0c2476  movb [r12],0xca74
0c247a  LAB_0c247a: mov r12,#0xcef
0c247e  mov r13,#0x1c
0c2482  movbz r14,0xca6f
0c2486  calls 0x0a33a8
0c248a  movbz r6,0xca5e
0c248e  shl r6,#0x1
0c2490  mov r9,[r6+#0xd68e]
0c2494  movb RL6,0x2ce
0c2498  jmpa cc_EQ,0x0c2502
0c249c  jb 0xfd44.0x4,0x0c2502
0c24a0  jnb 0xfdae.0xf,0x0c2502
0c24a4  jb 0xfdae.0x9,0x0c2502
0c24a8  jb 0xfdae.0x8,0x0c2502
0c24ac  jb 0xfd8e.0x2,0x0c2502
0c24b0  jb 0xfd8e.0x3,0x0c2502
0c24b4  movb RL1,0xc804
0c24b8  jmpr cc_NE,0x0c2502
0c24ba  jb 0xfdbe.0x2,0x0c2502
0c24be  jb 0xfdc4.0x0,0x0c2502
0c24c2  jb 0xfda0.0x6,0x0c2502
0c24c6  jb 0xfd9e.0x4,0x0c2502
0c24ca  jb 0xfd9e.0x7,0x0c2502
0c24ce  jb 0xfd9e.0x6,0x0c2502
0c24d2  jb 0xfd56.0xa,0x0c2502
0c24d6  jb 0xfdaa.0xe,0x0c2502
0c24da  jb 0xfda2.0x2,0x0c2502
0c24de  jb 0xfda2.0x3,0x0c2502
0c24e2  jb 0xfda2.0x4,0x0c2502
0c24e6  jb 0xfda2.0x5,0x0c2502
0c24ea  movb RL2,0xca71
0c24ee  jmpr cc_NE,0x0c2502
0c24f0  mov r12,#0x106d
0c24f4  mov r13,#0x1d
0c24f8  calls 0x0a3358
0c24fc  cmpb RL4,0xd6df
0c2500  jmpr cc_ULE,0x0c2534
0c2502  LAB_0c2502: bclr 0xfdae.0xd
0c2504  mov r6,[r0]
0c2506  movb RL1,[r6]
0c2508  movbz r8,RL1
0c250a  shl r8,#0x8
0c250c  cmp r9,r8
0c250e  jmpr cc_ULE,0x0c2520
0c2510  movbz r12,0x1c0
0c2514  shl r12,#0x6
0c2516  sub r9,r12
0c2518  cmp r9,r8
0c251a  jmpa cc_NC,0x0c26b6
0c251e  jmpr cc_UC,0x0c252e
0c2520  LAB_0c2520: movbz r6,0x1c0
0c2524  shl r6,#0x6
0c2526  add r9,r6
0c2528  cmp r9,r8
0c252a  jmpa cc_ULE,0x0c26b6
0c252e  LAB_0c252e: mov r9,r8
0c2530  jmpa cc_UC,0x0c26b6
0c2534  LAB_0c2534: bset 0xfdae.0xd
0c2536  movb RL6,0xca67
0c253a  jmpr cc_EQ,0x0c2546
0c253c  mov r8,[r0]
0c253e  movb RL1,[r8]
0c2540  movbz r9,RL1
0c2542  shl r9,#0x8
0c2544  jmpr cc_UC,0x0c2582
0c2546  LAB_0c2546: movbz r6,0xca5e
0c254a  mov r12,#0x1
0c254c  shl r12,r6
0c254e  movbz r6,0xca70
0c2552  and r6,r12
0c2554  jmpr cc_EQ,0x0c2594
0c2556  mov r6,[r0]
0c2558  movb RL1,[r6]
0c255a  movbz r8,RL1
0c255c  shl r8,#0x8
0c255e  cmp r9,r8
0c2560  jmpr cc_ULE,0x0c2572
0c2562  movbz r12,0x1c0
0c2566  shl r12,#0x6
0c2568  sub r9,r12
0c256a  cmp r9,r8
0c256c  jmpa cc_NC,0x0c26b6
0c2570  jmpr cc_UC,0x0c2580
0c2572  LAB_0c2572: movbz r6,0x1c0
0c2576  shl r6,#0x6
0c2578  add r9,r6
0c257a  cmp r9,r8
0c257c  jmpa cc_ULE,0x0c26b6
0c2580  LAB_0c2580: mov r9,r8
0c2582  LAB_0c2582: movbz r8,0xca5e
0c2586  mov r6,#0x1
0c2588  shl r6,r8
0c258a  cplb RL6
0c258c  andb 0xca70,RL6
0c2590  jmpa cc_UC,0x0c26b6
0c2594  LAB_0c2594: mov r6,r8
0c2596  shr r6,#0x8
0c2598  movbz r12,0x1c2
0c259c  cmp r6,r12
0c259e  jmpr cc_ULE,0x0c25d0
0c25a0  mov r12,#0xb5
0c25a4  mov r13,#0x1d
0c25a8  movbz r14,0xcada
0c25ac  calls 0x0a3002
0c25b0  mov r12,#0x884
0c25b4  mov r13,#0x1f
0c25b8  calls 0x0a31a0
0c25bc  mov r6,r4
0c25be  add r9,r6
0c25c0  cmp r9,#0x8000
0c25c4  jmpa cc_C,0x0c26ac
0c25c8  mov r9,#0x8000
0c25cc  jmpa cc_UC,0x0c26ac
0c25d0  LAB_0c25d0: mov r12,#0xb5
0c25d4  mov r13,#0x1d
0c25d8  movbz r14,0xcada
0c25dc  calls 0x0a3002
0c25e0  mov r12,#0x890
0c25e4  mov r13,#0x1f
0c25e8  calls 0x0a31a0
0c25ec  mov r6,r4
0c25ee  movbz r12,0xca5e
0c25f2  mov r13,#0x1
0c25f4  shl r13,r12
0c25f6  movbz r12,0xca73
0c25fa  and r12,r13
0c25fc  jmpa cc_EQ,0x0c26ac
0c2600  movbz r12,0x9e3
0c2604  add r12,#0x80
0c2608  movbz r13,0xca68
0c260c  sub r12,r13
0c260e  shl r12,#0x8
0c2610  cmp r8,r12
0c2612  jmpa cc_NC,0x0c26ac
0c2616  movbz r13,0x1c2
0c261a  shl r13,#0x8
0c261c  cmp r13,r12
0c261e  jmpa cc_ULE,0x0c26ac
0c2622  movbz r13,0x1c1
0c2626  shl r13,#0x8
0c2628  sub r12,r13
0c262a  cmp r12,r8
0c262c  jmpr cc_ULE,0x0c263e
0c262e  mov r12,r6
0c2630  movbz r13,0x1be
0c2634  shl r13,#0x2
0c2636  calls 0x0a4b02
0c263a  mov r6,r4
0c263c  jmpr cc_UC,0x0c264a
0c263e  LAB_0c263e: mov r12,r6
0c2640  movbz r13,0x1bd
0c2644  calls 0x0a4b1a
0c2648  mov r6,r4
0c264a  LAB_0c264a: cmp r6,#0x0
0c264c  jmpr cc_NE,0x0c2650
0c264e  mov r6,#0x1
0c2650  LAB_0c2650: mov r12,#0xd2
0c2654  mov r13,#0x1d
0c2658  movbz r14,0xcada
0c265c  calls 0x0a33a8
0c2660  mov r12,#0xdf7
0c2664  mov r13,#0x1d
0c2668  calls 0x0a3358
0c266c  movbz r8,RL4
0c266e  shl r8,#0x8
0c2670  mov r12,r9
0c2672  sub r12,r6
0c2674  cmp r8,r12
0c2676  jmpr cc_ULE,0x0c268a
0c2678  mov r12,#0xdf7
0c267c  mov r13,#0x1d
0c2680  calls 0x0a3358
0c2684  movbz r8,RL4
0c2686  shl r8,#0x8
0c2688  jmpr cc_UC,0x0c268e
0c268a  LAB_0c268a: mov r8,r9
0c268c  sub r8,r6
0c268e  LAB_0c268e: mov r9,r8
0c2690  mov r12,#0xd696
0c2694  movbz r8,0xca5e
0c2698  shl r8,#0x1
0c269a  add r12,r8
0c269c  mov r8,[r12]
0c269e  add r6,r8
0c26a0  cmp r6,#0x8000
0c26a4  jmpr cc_ULE,0x0c26aa
0c26a6  mov r6,#0x8000
0c26aa  LAB_0c26aa: mov [r12],r6
0c26ac  LAB_0c26ac: mov r8,r9
0c26ae  shr r8,#0x8
0c26b0  mov r6,r8
0c26b2  mov r8,[r0]
0c26b4  movb [r8],RL6
0c26b6  LAB_0c26b6: movbz r8,0xca5e
0c26ba  shl r8,#0x1
0c26bc  mov [r8+#0xd68e],r9
0c26c0  movb RL6,0xca5e
0c26c4  jmpa cc_NE,0x0c27a6
0c26c8  mov r8,#0x0
0c26ca  mov r12,r8
0c26cc  mov r6,r12
0c26ce  mov r9,r6
0c26d0  LAB_0c26d0: mov r13,r8
0c26d2  shl r13,#0x1
0c26d4  mov r14,[r13+#0xd68e]
0c26d8  shr r14,#0x2
0c26da  add r9,r14
0c26dc  mov r14,[r13+#0xd696]
0c26e0  shr r14,#0x2
0c26e2  add r6,r14
0c26e4  movb RL1,[r8+#0xca5a]
0c26e8  movbz r13,RL1
0c26ea  add r12,r13
0c26ec  add r8,#0x1
0c26ee  cmp r8,#0x4
0c26f0  jmpr cc_C,0x0c26d0
0c26f2  shr r6,#0x8
0c26f4  movb 0xca5f,RL6
0c26f8  shr r12,#0x2
0c26fa  mov r1,r12
0c26fc  movb 0xca60,RL1
0c2700  mov r12,#0xcef
0c2704  mov r13,#0x1c
0c2708  movbz r14,0xca6f
0c270c  calls 0x0a33a8
0c2710  jnb 0xfdae.0xd,0x0c272a
0c2714  jnb 0xfd68.0x4,0x0c272a
0c2718  mov r12,#0x1063
0c271c  mov r13,#0x1d
0c2720  calls 0x0a3358
0c2724  cmpb RL4,0xd6df
0c2728  jmpr cc_ULE,0x0c2730
0c272a  LAB_0c272a: bclr 0xfdae.0xc
0c272c  jmpa cc_UC,0x0c27a6
0c2730  LAB_0c2730: bset 0xfdae.0xc
0c2732  movbz r8,0x1c5
0c2736  shl r8,#0x8
0c2738  cmp r8,r9
0c273a  jmpr cc_UGT,0x0c2768
0c273c  mov r8,0x55c
0c2740  mov 0xd6aa,r8
0c2744  mov r9,0xd6a8
0c2748  jmpr cc_NE,0x0c2762
0c274a  mov r6,0x55e
0c274e  mov 0xd6a8,r6
0c2752  movb RL1,0xca75
0c2756  cmpb RL1,#0x80
0c275a  jmpr cc_NC,0x0c27a6
0c275c  subb 0xca75,0xff1e
0c2760  jmpr cc_UC,0x0c27a6
0c2762  LAB_0c2762: add 0xd6a8,0xff1e
0c2766  jmpr cc_UC,0x0c27a6
0c2768  LAB_0c2768: movbz r8,0x1c4
0c276c  shl r8,#0x8
0c276e  cmp r8,r9
0c2770  jmpr cc_C,0x0c27a6
0c2772  mov r8,0x55e
0c2776  mov 0xd6a8,r8
0c277a  mov r9,0xd6aa
0c277e  jmpr cc_NE,0x0c27a2
0c2780  mov r6,0x55c
0c2784  mov 0xd6aa,r6
0c2788  movb RL1,0xca75
0c278c  cmpb RL1,0x1c3
0c2790  jmpr cc_ULE,0x0c2798
0c2792  addb 0xca75,0xff1e
0c2796  jmpr cc_UC,0x0c27a6
0c2798  LAB_0c2798: movb RL6,0x1c3
0c279c  movb 0xca75,RL6
0c27a0  jmpr cc_UC,0x0c27a6
0c27a2  LAB_0c27a2: add 0xd6aa,0xff1e
0c27a6  LAB_0c27a6: movb RL6,0xcadb
0c27aa  cmpb RL6,#0x0
0c27ac  jmpr cc_SGE,0x0c27b4
0c27ae  negb RL6
0c27b0  movbz r6,RL6
0c27b2  jmpr cc_UC,0x0c27ba
0c27b4  LAB_0c27b4: movb RL1,0xcadb
0c27b8  movbz r6,RL1
0c27ba  LAB_0c27ba: mov r12,#0x9d9e
0c27be  movbz r13,0xca6f
0c27c2  calls 0x0a3fdc
0c27c6  movbz r8,RL4
0c27c8  cmp r8,r6
0c27ca  jmpr cc_UGT,0x0c27d0
0c27cc  bset 0xfdae.0x8
0c27ce  jmpr cc_UC,0x0c27d2
0c27d0  LAB_0c27d0: bclr 0xfdae.0x8
0c27d2  LAB_0c27d2: bcmp 0xfdae.0x9,0xfdae.0x8
0c27d6  jmpr cc_NV,0x0c27ea
0c27d8  mov r12,#0x9da6
0c27dc  movbz r13,0xcada
0c27e0  calls 0x0a3fdc
0c27e4  movb 0xcbdd,RL4
0c27e8  jmpr cc_UC,0x0c27f4
0c27ea  LAB_0c27ea: movb RL6,0xcbdd
0c27ee  jmpr cc_EQ,0x0c27fa
0c27f0  addb 0xcbdd,0xff1e
0c27f4  LAB_0c27f4: movbz r9,0x2a2
0c27f8  jmpr cc_UC,0x0c27fe
0c27fa  LAB_0c27fa: movbz r9,0x2a1
0c27fe  LAB_0c27fe: movbz r13,0xca5e
0c2802  shl r13,#0x1
0c2804  mov r6,[r13+#0xf95a]
0c2808  movbz r8,0xca5e
0c280c  shl r8,#0x1
0c280e  mov r12,#0x3
0c2810  shl r12,r8
0c2812  jnb 0xfdae.0xa,0x0c2842
0c2816  mov r14,r12
0c2818  and r14,0xd6ac
0c281c  cmp r14,r12
0c281e  jmpr cc_EQ,0x0c2848
0c2820  mov r6,[r13+#0xd686]
0c2824  mov r12,#0x1
0c2826  shl r12,r8
0c2828  mov r14,r12
0c282a  and r14,0xd6ac
0c282e  jmpr cc_EQ,0x0c283c
0c2830  add r8,#0x1
0c2832  mov r12,#0x1
0c2834  shl r12,r8
0c2836  or 0xd6ac,r12
0c283a  jmpr cc_UC,0x0c2848
0c283c  LAB_0c283c: or 0xd6ac,r12
0c2840  jmpr cc_UC,0x0c2848
0c2842  LAB_0c2842: cpl r12
0c2844  and 0xd6ac,r12
0c2848  LAB_0c2848: mov r12,[r13+#0xd686]
0c284c  mov r13,r6
0c284e  mov r14,r9
0c2850  shl r14,#0x8
0c2852  calls 0x0a438a
0c2856  mov r13,#0xd686
0c285a  movbz r12,0xca5e
0c285e  shl r12,#0x1
0c2860  add r13,r12
0c2862  mov [r13],r4
0c2864  movb RL6,[r12+#0xd687]
0c2868  cmpb RL6,0x2a4
0c286c  jmpr cc_NC,0x0c2876
0c286e  movbz r12,0x2a4
0c2872  shl r12,#0x8
0c2874  jmpr cc_UC,0x0c2878
0c2876  LAB_0c2876: mov r12,[r13]
0c2878  LAB_0c2878: shr r12,#0x8
0c287a  mov r1,r12
0c287c  movbz r6,RL1
0c287e  mov r12,r7
0c2880  mov r13,#0x20
0c2884  calls 0x0a4eb2
0c2888  mov r7,r4
0c288a  mov r12,#0xc9
0c288e  mov r13,#0x1d
0c2892  movbz r8,0xca5e
0c2896  shl r8,#0x1
0c2898  movb RL1,[r8+#0xd687]
0c289c  movbz r14,RL1
0c289e  calls 0x0a33a8
0c28a2  mov r12,#0xc68
0c28a6  mov r13,#0x1d
0c28aa  calls 0x0a3358
0c28ae  movbz r13,RL4
0c28b0  shl r13,#0x3
0c28b2  mov r12,r7
0c28b4  calls 0x0a4b02
0c28b8  mov r7,r4
0c28ba  mov r12,#0xc0
0c28be  mov r13,#0x1d
0c28c2  movbz r8,0xca5e
0c28c6  movb RL1,[r8+#0xca5a]
0c28ca  movbz r14,RL1
0c28cc  calls 0x0a33a8
0c28d0  mov r12,#0xc60
0c28d4  mov r13,#0x1d
0c28d8  calls 0x0a3358
0c28dc  movbz r13,RL4
0c28de  shl r13,#0x3
0c28e0  mov r12,r7
0c28e2  calls 0x0a4b02
0c28e6  mov r7,r4
0c28e8  mov r12,r7
0c28ea  mov r13,#0x20
0c28ee  calls 0x0a42e6
0c28f2  mov r7,r4
0c28f4  mulu r6,r7
0c28f6  mov r6,0xfe0e
0c28fa  shr r6,#0x5
0c28fc  jb 0xfdae.0x8,0x0c290a
0c2900  jb 0xfdae.0x9,0x0c290a
0c2904  movb RL7,0xcbdd
0c2908  jmpr cc_EQ,0x0c2916
0c290a  LAB_0c290a: movbz r8,0x1b1
0c290e  mulu r6,r8
0c2910  mov r6,0xfe0e
0c2914  shr r6,#0x5
0c2916  LAB_0c2916: movbz r8,0x1e1
0c291a  cmp r6,r8
0c291c  jmpr cc_ULE,0x0c2922
0c291e  movbz r6,0x1e1
0c2922  LAB_0c2922: movbz r8,0xca5e
0c2926  movb [r8+#0xca6a],RL6
0c292a  calls 0x0bfce0
0c292e  add r0,#0x2
0c2930  mov r6,[r0+]
0c2932  mov r7,[r0+]
0c2934  mov r8,[r0+]
0c2936  mov r9,[r0+]
0c2938  rets
*/
