// misf_eval_cycle @ 0c6b3a  (1536 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* called from 0cab9e: evaluates 200-rev cat-damage (400-seg, 0xFD58.5, cyl cut 0xCA93) and 1000-rev
   emission (2000-seg, 0xFD58.6) windows; arrays indexed in firing order 1-3-4-2 (fault ids
   0x26..0x29 -> P0301/P0303/P0304/P0302) */

void misf_eval_cycle(void)

{
  ushort uVar1;
  ushort uVar2;
  char cVar3;
  ushort uVar4;
  short sVar5;
  ushort uVar6;
  
  if ((v_misf_map_flags & 0x2000) != 0) {
    if ((v_idle_revlim_flags & 0x8000) == 0) {
      v_misf_map_flags = v_misf_map_flags & 0xdfff;
      v_misf_lim_hold_cnt = 0;
      DAT_00f678 = 0;
    }
    else {
      v_misf_lim_hold_cnt = DAT_00f678;
    }
  }
  if ((0x31 < v_misf_cat_weight) &&
     (((c_misf_min_fuel_lvl <= _v_fuel_level_f || ((DAT_00fda0 & 4) != 0)) &&
      ((DAT_00fd78 & 4) != 0)))) {
    lib_axis_set_a_u8(0xe02,0x1c,v_misf_rpm_seg >> 5);
    lib_axis_set_b_u8(0xdfb,0x1c,v_misf_load_seg._1_1_);
    uVar4 = lib_split2d_u8(0x302e,0x1d);
    uVar1 = (ushort)v_misf_cyl_idx;
    uVar6 = uVar1 * 2 + 0xe0e8;
    *(ushort *)((uint3)(uVar6 & 0x3fff) + 0x70000) =
         *(short *)((uint3)(uVar6 & 0x3fff) + 0x70000) + (uVar4 & 0xff);
    v_misf_cat_cnt = v_misf_cat_cnt + 1;
    v_misf_cat_cnt_u8 = v_misf_cat_cnt_u8 + '\x01';
    if ((v_rpm32 <= c_misf_lowload_rpm32) && (v_air_charge_pred._1_1_ <= c_misf_lowload_load_hi)) {
      v_misf_lowload_cnt = v_misf_lowload_cnt + 1;
    }
    uVar6 = uVar1 * 2 + 0xe0f0;
    *(short *)((uint3)(uVar6 & 0x3fff) + 0x70000) =
         *(short *)((uint3)(uVar6 & 0x3fff) + 0x70000) + 1;
    v_misf_emiss_cnt = v_misf_emiss_cnt + 1;
  }
  obd_env_update(0xe348);
  obd_env_update(0xe34c);
  if ((v_mon_flags_1 & 0x8000) == 0) {
    v_misf_emiss_seg_cnt = v_misf_emiss_seg_cnt + 1;
  }
  if (1999 < v_misf_emiss_seg_cnt) {
    if (v_misf_emiss_peak_dc <= v_misf_emiss_cnt) {
      v_misf_emiss_peak_dc = v_misf_emiss_cnt;
    }
    if ((v_obd_dc_flags & 1) != 0) {
      if ((v_misf_map_flags & 0x80) == 0) {
        obd_misf_emiss1_mon_done();
      }
      else if (3 < v_misf_emiss2_win_cnt) {
        obd_misf_emiss2_mon_done();
        goto LAB_0c6c3c;
      }
      v_misf_emiss2_win_cnt = v_misf_emiss2_win_cnt + 1;
    }
LAB_0c6c3c:
    v_misf_emiss_seg_cnt = 0;
    if ((v_misf_map_flags & 0x80) == 0) {
      uVar6 = c_misf_emiss_init_thr_a;
      if ((v_start_gear_flags & 0x80) == 0) {
        uVar6 = c_misf_emiss_init_thr_m;
      }
    }
    else {
      uVar6 = c_misf_emiss_thresh_a;
      if ((v_start_gear_flags & 0x80) == 0) {
        uVar6 = c_misf_emiss_thresh_m;
      }
    }
    v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
    if (uVar6 < v_misf_emiss_cnt) {
      cVar3 = lib_argmax_u16(0xe0f0,4);
      uVar6 = v_misf_map_flags | 0x40;
      if (((v_misf_map_flags & 0x80) == 0) || (2 < v_misf_emiss_win_cnt)) {
        if ((v_idle_revlim_flags & 0x8000) == 0) {
          if ((c_misf_emiss_cyl_thresh < v_misf_emiss_cyl) || (cVar3 == '\0')) {
            if ((v_misf_map_flags & 0x80) == 0) {
              v_misf_rpt_sym = 2;
            }
            else {
              v_misf_rpt_sym = 3;
            }
          }
          v_misf_map_flags = uVar6;
          misf_report_cyl_flt(0x26);
          if ((c_misf_emiss_cyl_thresh < DAT_00e0f2) || (cVar3 == '\x01')) {
            if ((v_misf_map_flags & 0x80) == 0) {
              v_misf_rpt_sym = 2;
            }
            else {
              v_misf_rpt_sym = 3;
            }
          }
          misf_report_cyl_flt(0x27);
          if ((c_misf_emiss_cyl_thresh < DAT_00e0f4) || (cVar3 == '\x02')) {
            if ((v_misf_map_flags & 0x80) == 0) {
              v_misf_rpt_sym = 2;
            }
            else {
              v_misf_rpt_sym = 3;
            }
          }
          misf_report_cyl_flt(0x28);
        }
        else {
          if ((v_misf_map_flags & 0x2000) == 0) {
            v_misf_lim_hold_cnt = c_misf_low_fuel_hold;
            DAT_00f678 = c_misf_low_fuel_hold;
            uVar6 = v_misf_map_flags | 0x2040;
          }
          v_misf_map_flags = uVar6;
          if (v_misf_lim_hold_cnt == 0) {
            if ((c_misf_emiss_cyl_thresh < v_misf_emiss_cyl) || (cVar3 == '\0')) {
              if ((v_misf_map_flags & 0x80) == 0) {
                v_misf_rpt_sym = 2;
              }
              else {
                v_misf_rpt_sym = 3;
              }
            }
            misf_report_cyl_flt(0x26);
          }
          if (v_misf_lim_hold_cnt == 0) {
            if ((c_misf_emiss_cyl_thresh < DAT_00e0f2) || (cVar3 == '\x01')) {
              if ((v_misf_map_flags & 0x80) == 0) {
                v_misf_rpt_sym = 2;
              }
              else {
                v_misf_rpt_sym = 3;
              }
            }
            misf_report_cyl_flt(0x27);
          }
          if (v_misf_lim_hold_cnt == 0) {
            if ((c_misf_emiss_cyl_thresh < DAT_00e0f4) || (cVar3 == '\x02')) {
              if ((v_misf_map_flags & 0x80) == 0) {
                v_misf_rpt_sym = 2;
              }
              else {
                v_misf_rpt_sym = 3;
              }
            }
            misf_report_cyl_flt(0x28);
          }
          if (v_misf_lim_hold_cnt != 0) goto LAB_0c6dea;
        }
        if ((c_misf_emiss_cyl_thresh < DAT_00e0f6) || (cVar3 == '\x03')) {
          if ((v_misf_map_flags & 0x80) == 0) {
            v_misf_rpt_sym = 2;
          }
          else {
            v_misf_rpt_sym = 3;
          }
        }
        misf_report_cyl_flt(0x29);
      }
      else {
        uVar1 = v_misf_map_flags & 0x80;
        v_misf_map_flags = uVar6;
        if ((uVar1 != 0) && (v_misf_emiss_win_cnt < 4)) {
          v_misf_emiss_win_cnt = v_misf_emiss_win_cnt + 1;
        }
      }
    }
    else {
      v_misf_map_flags = v_misf_map_flags & 0xffbf;
    }
LAB_0c6dea:
    DAT_00e34e = v_rpm32;
    v_obd_env_misf_emiss = v_rpm32;
    DAT_00e34f = v_air_charge_pred._1_1_;
    DAT_00e34d = v_air_charge_pred._1_1_;
    v_misf_map_flags = v_misf_map_flags | 0x80;
    DAT_00e0f4 = 0;
    DAT_00e0f2 = 0;
    v_misf_emiss_cyl = 0;
    DAT_00e0f6 = 0;
    v_misf_emiss_cnt = 0;
  }
  if ((v_mon_flags_1 & 0x8000) == 0) {
    v_misf_cat_seg_cnt = v_misf_cat_seg_cnt + 1;
  }
  if (v_misf_cat_seg_cnt < 400) goto LAB_0c7064;
  if (v_misf_cat_peak_dc <= v_misf_cat_cnt) {
    v_misf_cat_peak_dc = v_misf_cat_cnt;
  }
  obd_misf_cat_mon_done();
  v_misf_cat_seg_cnt = 0;
  v_misf_cat_sum = 0;
  v_misf_map_flags = v_misf_map_flags & 0xfdff;
  uVar6 = 0;
  do {
    v_misf_cat_sum =
         lib_add_sat_u16(v_misf_cat_sum,*(undefined2 *)((int3)&v_misf_cat_cyl + (uint3)(uVar6 << 1))
                        );
    uVar6 = uVar6 + 1;
  } while (uVar6 < 4);
  uVar6 = v_misf_cat_sum;
  if (v_misf_cat_sum < v_misf_cat_sum_peak) {
    uVar6 = v_misf_cat_sum_peak;
  }
  v_misf_cat_sum_peak = uVar6;
  v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
  if (c_misf_cat_sum_thresh < v_misf_cat_sum) {
    uVar6 = lib_argmax_u16(0xe0e8,4);
    uVar6 = uVar6 & 0xff;
    v_misf_cat_fail_cnt = v_misf_cat_fail_cnt + '\x01';
    v_misf_map_flags = v_misf_map_flags | 0x20;
    sVar5 = misf_lowload_confirm();
    if (sVar5 != 0) {
      if ((v_idle_revlim_flags & 0x8000) == 0) {
        if ((c_misf_cat_cyl_thresh < v_misf_cat_cyl) || (uVar6 == 0)) {
          v_misf_rpt_sym = 1;
        }
        misf_report_cyl_flt(0x26);
        if ((c_misf_cat_cyl_thresh < DAT_00e0ea) || (uVar6 == 1)) {
          v_misf_rpt_sym = 1;
        }
        misf_report_cyl_flt(0x27);
        if ((c_misf_cat_cyl_thresh < DAT_00e0ec) || (uVar6 == 2)) {
          v_misf_rpt_sym = 1;
        }
        misf_report_cyl_flt(0x28);
LAB_0c6f7a:
        if ((c_misf_cat_cyl_thresh < DAT_00e0ee) || (uVar6 == 3)) {
          v_misf_rpt_sym = 1;
        }
        misf_report_cyl_flt(0x29);
      }
      else {
        v_misf_lim_hold_cnt = c_misf_low_fuel_hold;
        DAT_00f678 = c_misf_low_fuel_hold;
        v_misf_map_flags = v_misf_map_flags | 0x2000;
        if (c_misf_low_fuel_hold == 0) {
          if ((c_misf_cat_cyl_thresh < v_misf_cat_cyl) || (uVar6 == 0)) {
            v_misf_rpt_sym = 1;
          }
          misf_report_cyl_flt(0x26);
        }
        if (v_misf_lim_hold_cnt == 0) {
          if ((c_misf_cat_cyl_thresh < DAT_00e0ea) || (uVar6 == 1)) {
            v_misf_rpt_sym = 1;
          }
          misf_report_cyl_flt(0x27);
        }
        if (v_misf_lim_hold_cnt == 0) {
          if ((c_misf_cat_cyl_thresh < DAT_00e0ec) || (uVar6 == 2)) {
            v_misf_rpt_sym = 1;
          }
          misf_report_cyl_flt(0x28);
        }
        if (v_misf_lim_hold_cnt == 0) goto LAB_0c6f7a;
      }
      if (((ushort)v_misf_cyl_cut_mask & 1 << uVar6) == 0) {
        if (v_misf_cut_cyl_cnt < c_misf_cat_cut_max_cyl) {
          v_misf_cyl_cut_mask = v_misf_cyl_cut_mask | (byte)(1 << uVar6);
          v_misf_cut_cyl_cnt = v_misf_cut_cyl_cnt + 1;
          v_misf_recov_cnt = 0;
          DAT_00e0e4 = 0;
          if ((((((DAT_00fda0 & 0x400) == 0) ||
                (cVar3 = obd_fault_get_symptom(0x1a), cVar3 != '\x02')) &&
               (((DAT_00fda0 & 0x800) == 0 || (cVar3 = obd_fault_get_symptom(0x1b), cVar3 != '\x02')
                ))) && (((DAT_00fda0 & 0x1000) == 0 ||
                        (cVar3 = obd_fault_get_symptom(0x1c), cVar3 != '\x02')))) &&
             (((DAT_00fda0 & 0x2000) == 0 || (cVar3 = obd_fault_get_symptom(0x1d), cVar3 != '\x02'))
             )) goto LAB_0c700c;
        }
        v_misf_map_flags = v_misf_map_flags | 0x200;
      }
    }
  }
  else {
    v_misf_map_flags = v_misf_map_flags & 0xffdf;
  }
LAB_0c700c:
  DAT_00e34a = v_rpm32;
  v_obd_env_misf_cat = v_rpm32;
  DAT_00e34b = v_air_charge_pred._1_1_;
  DAT_00e349 = v_air_charge_pred._1_1_;
  v_misf_lowload_cnt = 0;
  DAT_00e0ec = 0;
  DAT_00e0ea = 0;
  v_misf_cat_cyl = 0;
  DAT_00e0ee = 0;
  v_misf_cat_cnt = 0;
  if (((v_misf_map_flags & 0x20) == 0) || ((v_misf_map_flags & 0x40) == 0)) {
    misf_report_cyl_flt(0x26);
    misf_report_cyl_flt(0x27);
    misf_report_cyl_flt(0x28);
    misf_report_cyl_flt(0x29);
  }
LAB_0c7064:
  if (((((((((v_flt_present_bits & 2) == 0) && ((v_flt_present_bits & 4) == 0)) &&
          ((v_air_flags & 0x10) == 0)) &&
         (((v_air_sens_flags & 0x400) == 0 || (c_misf_inh_fd56_10_en == '\0')))) &&
        ((v_misf_map_flags & 0x100) == 0)) &&
       ((((DAT_00fda6 & 4) == 0 && ((v_idle_revlim_flags & 0x20) == 0)) &&
        (((v_idle_revlim_flags & 0x40) == 0 &&
         ((((v_tq_interv_flags & 2) == 0 && ((DAT_00fd2e & 0x2000) == 0)) &&
          ((v_pwr_flags & 0x4000) != 0)))))))) &&
      (((v_eng_flags3 & 0x4000) == 0 || (c_misf_inh_hot_restart_en == '\0')))) &&
     ((DAT_00fda0 & 0x20) == 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar6 = PSW & 0x40;
  if ((((((v_flt_present_bits & 2) == 0) && ((v_cru_flags & 2) == 0)) &&
       (((v_air_flags & 0x10) == 0 &&
        ((((DAT_00fda0 & 0x400) == 0 && ((DAT_00fda0 & 0x800) == 0)) && ((DAT_00fda0 & 0x1000) == 0)
         ))))) &&
      ((((DAT_00fda0 & 0x2000) == 0 && ((DAT_00fda0 & 0x20) == 0)) &&
       (((v_pwr_flags & 0x4000) != 0 &&
        ((((DAT_00fda6 & 4) == 0 && ((DAT_00fda4 & 4) == 0)) &&
         (((v_misf_map_flags & 0x1000) == 0 &&
          ((((v_start_gear_flags & 0x80) != 0 || (v_rpm32 <= c_misf_adapt_dis_lo_m)) ||
           (c_misf_adapt_dis_hi_m <= v_rpm32)))))))))))) &&
     ((((v_start_gear_flags & 0x80) == 0 || (v_rpm32 <= c_misf_adapt_dis_lo_a)) ||
      (c_misf_adapt_dis_hi_a <= v_rpm32)))) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar1 = PSW & 0x40;
  uVar4 = (PSW & 8) >> 3 ^ 1;
  PSW = PSW & 0xffbf | uVar4 << 6;
  uVar2 = v_misf_map_flags & 0x4000;
  v_misf_map_flags =
       v_misf_map_flags & 0xb3ff | (uVar6 >> 6) << 10 | (uVar1 >> 6) << 0xb | uVar4 << 0xe;
  if (uVar2 == 0x4000) {
    misf_cat_cut_recov_sm();
  }
  return;
}


/* ---- disassembly ----
0c6b3a  mov [-r0],r8
0c6b3c  jnb 0xfd58.0xd,0x0c6b58
0c6b40  jnb 0xfd5e.0xf,0x0c6b4e
0c6b44  mov r12,0xf678
0c6b48  mov 0xe104,r12
0c6b4c  jmpr cc_UC,0x0c6b58
0c6b4e  LAB_0c6b4e: bclr 0xfd58.0xd
0c6b50  mov 0xe104,0xff1c
0c6b54  mov 0xf678,0xff1c
0c6b58  LAB_0c6b58: movb RL1,0xcaff
0c6b5c  cmpb RL1,#0x32
0c6b60  jmpa cc_C,0x0c6be8
0c6b64  mov r8,0xd340
0c6b68  cmp r8,0x5d6
0c6b6c  jmpr cc_NC,0x0c6b72
0c6b6e  jnb 0xfda0.0x2,0x0c6be8
0c6b72  LAB_0c6b72: jnb 0xfd78.0x2,0x0c6be8
0c6b76  mov r12,#0xe02
0c6b7a  mov r13,#0x1c
0c6b7e  mov r14,0xe39e
0c6b82  shr r14,#0x5
0c6b84  calls 0x0a3002
0c6b88  mov r12,#0xdfb
0c6b8c  mov r13,#0x1c
0c6b90  movbz r14,0xe3a1
0c6b94  calls 0x0a3058
0c6b98  mov r12,#0x302e
0c6b9c  mov r13,#0x1d
0c6ba0  calls 0x0a31d8
0c6ba4  movbz r8,RL4
0c6ba6  mov r13,#0xe0e8
0c6baa  movbz r12,0xcb0c
0c6bae  shl r12,#0x1
0c6bb0  add r13,r12
0c6bb2  mov r14,[r13]
0c6bb4  add r14,r8
0c6bb6  mov [r13],r14
0c6bb8  sub 0xe0f8,0xff1e
0c6bbc  subb 0xca96,0xff1e
0c6bc0  movb RL1,0xcada
0c6bc4  cmpb RL1,0x295
0c6bc8  jmpr cc_UGT,0x0c6bd8
0c6bca  movb RL2,0xd6df
0c6bce  cmpb RL2,0x202
0c6bd2  jmpr cc_UGT,0x0c6bd8
0c6bd4  sub 0xe100,0xff1e
0c6bd8  LAB_0c6bd8: mov r8,#0xe0f0
0c6bdc  add r8,r12
0c6bde  mov r12,[r8]
0c6be0  add r12,#0x1
0c6be2  mov [r8],r12
0c6be4  sub 0xe0fa,0xff1e
0c6be8  LAB_0c6be8: mov r12,#0xe348
0c6bec  calls 0x0c9210
0c6bf0  mov r12,#0xe34c
0c6bf4  calls 0x0c9210
0c6bf8  jb 0xfd62.0xf,0x0c6c00
0c6bfc  sub 0xe0fe,0xff1e
0c6c00  LAB_0c6c00: mov r8,0xe0fe
0c6c04  cmp r8,#0x7d0
0c6c08  jmpa cc_C,0x0c6e18
0c6c0c  mov r12,0xe10c
0c6c10  cmp r12,0xe0fa
0c6c14  jmpr cc_UGT,0x0c6c1e
0c6c16  mov r13,0xe0fa
0c6c1a  mov 0xe10c,r13
0c6c1e  LAB_0c6c1e: jnb 0xfd60.0x0,0x0c6c3c
0c6c22  jnb 0xfd58.0x7,0x0c6c34
0c6c26  movb RL1,0xca9c
0c6c2a  cmpb RL1,#0x4
0c6c2c  jmpr cc_C,0x0c6c38
0c6c2e  calls 0x0c9322
0c6c32  jmpr cc_UC,0x0c6c3c
0c6c34  LAB_0c6c34: calls 0x0c9302
0c6c38  LAB_0c6c38: subb 0xca9c,0xff1e
0c6c3c  LAB_0c6c3c: mov 0xe0fe,0xff1c
0c6c40  jnb 0xfd58.0x7,0x0c6c54
0c6c44  jnb 0xfdc4.0x7,0x0c6c4e
0c6c48  mov r12,0x65e
0c6c4c  jmpr cc_UC,0x0c6c62
0c6c4e  LAB_0c6c4e: mov r12,0x660
0c6c52  jmpr cc_UC,0x0c6c62
0c6c54  LAB_0c6c54: jnb 0xfdc4.0x7,0x0c6c5e
0c6c58  mov r12,0x65a
0c6c5c  jmpr cc_UC,0x0c6c62
0c6c5e  LAB_0c6c5e: mov r12,0x65c
0c6c62  LAB_0c6c62: bset 0xfd44.0x7
0c6c64  cmp r12,0xe0fa
0c6c68  jmpa cc_NC,0x0c6de8
0c6c6c  mov r12,#0xe0f0
0c6c70  mov r13,#0x4
0c6c72  calls 0x0a4c0a
0c6c76  movbz r8,RL4
0c6c78  bset 0xfd58.0x6
0c6c7a  jnb 0xfd58.0x7,0x0c6c88
0c6c7e  movbz r12,0xca9b
0c6c82  cmp r12,#0x3
0c6c84  jmpa cc_SLT,0x0c6dd6
0c6c88  LAB_0c6c88: jnb 0xfd5e.0xf,0x0c6d34
0c6c8c  jb 0xfd58.0xd,0x0c6c9e
0c6c90  mov r12,0x724
0c6c94  mov 0xe104,r12
0c6c98  mov 0xf678,r12
0c6c9c  bset 0xfd58.0xd
0c6c9e  LAB_0c6c9e: mov r12,0xe104
0c6ca2  jmpr cc_NE,0x0c6ccc
0c6ca4  mov r13,0xe0f0
0c6ca8  cmp r13,0x662
0c6cac  jmpr cc_UGT,0x0c6cb2
0c6cae  cmp r8,#0x0
0c6cb0  jmpr cc_NE,0x0c6cc4
0c6cb2  LAB_0c6cb2: jnb 0xfd58.0x7,0x0c6cbe
0c6cb6  movb RL1,#0x3
0c6cb8  movb 0xca9d,RL1
0c6cbc  jmpr cc_UC,0x0c6cc4
0c6cbe  LAB_0c6cbe: movb RL1,#0x2
0c6cc0  movb 0xca9d,RL1
0c6cc4  LAB_0c6cc4: mov r12,#0x26
0c6cc8  calla cc_UC,0x0c7292
0c6ccc  LAB_0c6ccc: mov r12,0xe104
0c6cd0  jmpr cc_NE,0x0c6cfa
0c6cd2  mov r13,0xe0f2
0c6cd6  cmp r13,0x662
0c6cda  jmpr cc_UGT,0x0c6ce0
0c6cdc  cmp r8,#0x1
0c6cde  jmpr cc_NE,0x0c6cf2
0c6ce0  LAB_0c6ce0: jnb 0xfd58.0x7,0x0c6cec
0c6ce4  movb RL1,#0x3
0c6ce6  movb 0xca9d,RL1
0c6cea  jmpr cc_UC,0x0c6cf2
0c6cec  LAB_0c6cec: movb RL1,#0x2
0c6cee  movb 0xca9d,RL1
0c6cf2  LAB_0c6cf2: mov r12,#0x27
0c6cf6  calla cc_UC,0x0c7292
0c6cfa  LAB_0c6cfa: mov r12,0xe104
0c6cfe  jmpr cc_NE,0x0c6d28
0c6d00  mov r13,0xe0f4
0c6d04  cmp r13,0x662
0c6d08  jmpr cc_UGT,0x0c6d0e
0c6d0a  cmp r8,#0x2
0c6d0c  jmpr cc_NE,0x0c6d20
0c6d0e  LAB_0c6d0e: jnb 0xfd58.0x7,0x0c6d1a
0c6d12  movb RL1,#0x3
0c6d14  movb 0xca9d,RL1
0c6d18  jmpr cc_UC,0x0c6d20
0c6d1a  LAB_0c6d1a: movb RL1,#0x2
0c6d1c  movb 0xca9d,RL1
0c6d20  LAB_0c6d20: mov r12,#0x28
0c6d24  calla cc_UC,0x0c7292
0c6d28  LAB_0c6d28: mov r12,0xe104
0c6d2c  jmpa cc_NE,0x0c6dea
0c6d30  jmpa cc_UC,0x0c6dac
0c6d34  LAB_0c6d34: mov r12,0xe0f0
0c6d38  cmp r12,0x662
0c6d3c  jmpr cc_UGT,0x0c6d42
0c6d3e  cmp r8,#0x0
0c6d40  jmpr cc_NE,0x0c6d54
0c6d42  LAB_0c6d42: jnb 0xfd58.0x7,0x0c6d4e
0c6d46  movb RL1,#0x3
0c6d48  movb 0xca9d,RL1
0c6d4c  jmpr cc_UC,0x0c6d54
0c6d4e  LAB_0c6d4e: movb RL1,#0x2
0c6d50  movb 0xca9d,RL1
0c6d54  LAB_0c6d54: mov r12,#0x26
0c6d58  calla cc_UC,0x0c7292
0c6d5c  mov r12,0xe0f2
0c6d60  cmp r12,0x662
0c6d64  jmpr cc_UGT,0x0c6d6a
0c6d66  cmp r8,#0x1
0c6d68  jmpr cc_NE,0x0c6d7c
0c6d6a  LAB_0c6d6a: jnb 0xfd58.0x7,0x0c6d76
0c6d6e  movb RL1,#0x3
0c6d70  movb 0xca9d,RL1
0c6d74  jmpr cc_UC,0x0c6d7c
0c6d76  LAB_0c6d76: movb RL1,#0x2
0c6d78  movb 0xca9d,RL1
0c6d7c  LAB_0c6d7c: mov r12,#0x27
0c6d80  calla cc_UC,0x0c7292
0c6d84  mov r12,0xe0f4
0c6d88  cmp r12,0x662
0c6d8c  jmpr cc_UGT,0x0c6d92
0c6d8e  cmp r8,#0x2
0c6d90  jmpr cc_NE,0x0c6da4
0c6d92  LAB_0c6d92: jnb 0xfd58.0x7,0x0c6d9e
0c6d96  movb RL1,#0x3
0c6d98  movb 0xca9d,RL1
0c6d9c  jmpr cc_UC,0x0c6da4
0c6d9e  LAB_0c6d9e: movb RL1,#0x2
0c6da0  movb 0xca9d,RL1
0c6da4  LAB_0c6da4: mov r12,#0x28
0c6da8  calla cc_UC,0x0c7292
0c6dac  LAB_0c6dac: mov r12,0xe0f6
0c6db0  cmp r12,0x662
0c6db4  jmpr cc_UGT,0x0c6dba
0c6db6  cmp r8,#0x3
0c6db8  jmpr cc_NE,0x0c6dcc
0c6dba  LAB_0c6dba: jnb 0xfd58.0x7,0x0c6dc6
0c6dbe  movb RL1,#0x3
0c6dc0  movb 0xca9d,RL1
0c6dc4  jmpr cc_UC,0x0c6dcc
0c6dc6  LAB_0c6dc6: movb RL1,#0x2
0c6dc8  movb 0xca9d,RL1
0c6dcc  LAB_0c6dcc: mov r12,#0x29
0c6dd0  calla cc_UC,0x0c7292
0c6dd4  jmpr cc_UC,0x0c6dea
0c6dd6  LAB_0c6dd6: jnb 0xfd58.0x7,0x0c6dea
0c6dda  movb RL1,0xca9b
0c6dde  cmpb RL1,#0x4
0c6de0  jmpr cc_NC,0x0c6dea
0c6de2  subb 0xca9b,0xff1e
0c6de6  jmpr cc_UC,0x0c6dea
0c6de8  LAB_0c6de8: bclr 0xfd58.0x6
0c6dea  LAB_0c6dea: movb RL1,0xcada
0c6dee  movb 0xe34e,RL1
0c6df2  movb 0xe34c,RL1
0c6df6  movb RL2,0xd6df
0c6dfa  movb 0xe34f,RL2
0c6dfe  movb 0xe34d,RL2
0c6e02  bset 0xfd58.0x7
0c6e04  mov 0xe0f4,0xff1c
0c6e08  mov 0xe0f2,0xff1c
0c6e0c  mov 0xe0f0,0xff1c
0c6e10  mov 0xe0f6,0xff1c
0c6e14  mov 0xe0fa,0xff1c
0c6e18  LAB_0c6e18: jb 0xfd62.0xf,0x0c6e20
0c6e1c  sub 0xe0fc,0xff1e
0c6e20  LAB_0c6e20: mov r8,0xe0fc
0c6e24  cmp r8,#0x190
0c6e28  jmpa cc_C,0x0c7064
0c6e2c  mov r12,0xe10a
0c6e30  cmp r12,0xe0f8
0c6e34  jmpr cc_UGT,0x0c6e3e
0c6e36  mov r13,0xe0f8
0c6e3a  mov 0xe10a,r13
0c6e3e  LAB_0c6e3e: calls 0x0c92e2
0c6e42  mov 0xe0fc,0xff1c
0c6e46  mov 0xe106,0xff1c
0c6e4a  bclr 0xfd58.0x9
0c6e4c  mov r12,#0x0
0c6e4e  LAB_0c6e4e: mov r8,r12
0c6e50  mov r12,0xe106
0c6e54  mov r13,r8
0c6e56  shl r13,#0x1
0c6e58  mov r14,r13
0c6e5a  mov r13,[r14+#0xe0e8]
0c6e5e  calls 0x0a42e6
0c6e62  mov 0xe106,r4
0c6e66  mov r12,r8
0c6e68  add r12,#0x1
0c6e6a  cmp r12,#0x3
0c6e6c  jmpr cc_ULE,0x0c6e4e
0c6e6e  mov r8,0xe108
0c6e72  cmp r8,0xe106
0c6e76  jmpr cc_UGT,0x0c6e7c
0c6e78  mov 0xe108,r4
0c6e7c  LAB_0c6e7c: bset 0xfd44.0x7
0c6e7e  mov r8,0xe106
0c6e82  cmp r8,0x658
0c6e86  jmpa cc_ULE,0x0c700a
0c6e8a  mov r12,#0xe0e8
0c6e8e  mov r13,#0x4
0c6e90  calls 0x0a4c0a
0c6e94  movbz r8,RL4
0c6e96  subb 0xca97,0xff1e
0c6e9a  bset 0xfd58.0x5
0c6e9c  calls 0x0c71e2
0c6ea0  cmp r4,#0x0
0c6ea2  jmpa cc_EQ,0x0c700c
0c6ea6  jnb 0xfd5e.0xf,0x0c6f26
0c6eaa  mov r12,0x724
0c6eae  mov 0xe104,r12
0c6eb2  mov 0xf678,r12
0c6eb6  bset 0xfd58.0xd
0c6eb8  cmp r12,#0x0
0c6eba  jmpr cc_NE,0x0c6ed8
0c6ebc  mov r13,0xe0e8
0c6ec0  cmp r13,0x656
0c6ec4  jmpr cc_UGT,0x0c6eca
0c6ec6  cmp r8,#0x0
0c6ec8  jmpr cc_NE,0x0c6ed0
0c6eca  LAB_0c6eca: movb RL1,#0x1
0c6ecc  movb 0xca9d,RL1
0c6ed0  LAB_0c6ed0: mov r12,#0x26
0c6ed4  calla cc_UC,0x0c7292
0c6ed8  LAB_0c6ed8: mov r12,0xe104
0c6edc  jmpr cc_NE,0x0c6efa
0c6ede  mov r13,0xe0ea
0c6ee2  cmp r13,0x656
0c6ee6  jmpr cc_UGT,0x0c6eec
0c6ee8  cmp r8,#0x1
0c6eea  jmpr cc_NE,0x0c6ef2
0c6eec  LAB_0c6eec: movb RL1,#0x1
0c6eee  movb 0xca9d,RL1
0c6ef2  LAB_0c6ef2: mov r12,#0x27
0c6ef6  calla cc_UC,0x0c7292
0c6efa  LAB_0c6efa: mov r12,0xe104
0c6efe  jmpr cc_NE,0x0c6f1c
0c6f00  mov r13,0xe0ec
0c6f04  cmp r13,0x656
0c6f08  jmpr cc_UGT,0x0c6f0e
0c6f0a  cmp r8,#0x2
0c6f0c  jmpr cc_NE,0x0c6f14
0c6f0e  LAB_0c6f0e: movb RL1,#0x1
0c6f10  movb 0xca9d,RL1
0c6f14  LAB_0c6f14: mov r12,#0x28
0c6f18  calla cc_UC,0x0c7292
0c6f1c  LAB_0c6f1c: mov r12,0xe104
0c6f20  jmpa cc_NE,0x0c6f96
0c6f24  jmpr cc_UC,0x0c6f7a
0c6f26  LAB_0c6f26: mov r12,0xe0e8
0c6f2a  cmp r12,0x656
0c6f2e  jmpr cc_UGT,0x0c6f34
0c6f30  cmp r8,#0x0
0c6f32  jmpr cc_NE,0x0c6f3a
0c6f34  LAB_0c6f34: movb RL1,#0x1
0c6f36  movb 0xca9d,RL1
0c6f3a  LAB_0c6f3a: mov r12,#0x26
0c6f3e  calla cc_UC,0x0c7292
0c6f42  mov r12,0xe0ea
0c6f46  cmp r12,0x656
0c6f4a  jmpr cc_UGT,0x0c6f50
0c6f4c  cmp r8,#0x1
0c6f4e  jmpr cc_NE,0x0c6f56
0c6f50  LAB_0c6f50: movb RL1,#0x1
0c6f52  movb 0xca9d,RL1
0c6f56  LAB_0c6f56: mov r12,#0x27
0c6f5a  calla cc_UC,0x0c7292
0c6f5e  mov r12,0xe0ec
0c6f62  cmp r12,0x656
0c6f66  jmpr cc_UGT,0x0c6f6c
0c6f68  cmp r8,#0x2
0c6f6a  jmpr cc_NE,0x0c6f72
0c6f6c  LAB_0c6f6c: movb RL1,#0x1
0c6f6e  movb 0xca9d,RL1
0c6f72  LAB_0c6f72: mov r12,#0x28
0c6f76  calla cc_UC,0x0c7292
0c6f7a  LAB_0c6f7a: mov r12,0xe0ee
0c6f7e  cmp r12,0x656
0c6f82  jmpr cc_UGT,0x0c6f88
0c6f84  cmp r8,#0x3
0c6f86  jmpr cc_NE,0x0c6f8e
0c6f88  LAB_0c6f88: movb RL1,#0x1
0c6f8a  movb 0xca9d,RL1
0c6f8e  LAB_0c6f8e: mov r12,#0x29
0c6f92  calla cc_UC,0x0c7292
0c6f96  LAB_0c6f96: mov r12,#0x1
0c6f98  shl r12,r8
0c6f9a  movbz r8,0xca93
0c6f9e  and r8,r12
0c6fa0  jmpa cc_NE,0x0c700c
0c6fa4  movb RL1,0xca95
0c6fa8  cmpb RL1,0x211
0c6fac  jmpr cc_NC,0x0c7006
0c6fae  movbz r8,0xca93
0c6fb2  or r8,r12
0c6fb4  mov r2,r8
0c6fb6  movb 0xca93,RL2
0c6fba  subb 0xca95,0xff1e
0c6fbe  movb 0xca92,0xff1c
0c6fc2  mov 0xe0e4,0xff1c
0c6fc6  jnb 0xfda0.0xa,0x0c6fd6
0c6fca  mov r12,#0x1a
0c6fce  calls 0x0b7460
0c6fd2  cmpb RL4,#0x2
0c6fd4  jmpr cc_EQ,0x0c7006
0c6fd6  LAB_0c6fd6: jnb 0xfda0.0xb,0x0c6fe6
0c6fda  mov r12,#0x1b
0c6fde  calls 0x0b7460
0c6fe2  cmpb RL4,#0x2
0c6fe4  jmpr cc_EQ,0x0c7006
0c6fe6  LAB_0c6fe6: jnb 0xfda0.0xc,0x0c6ff6
0c6fea  mov r12,#0x1c
0c6fee  calls 0x0b7460
0c6ff2  cmpb RL4,#0x2
0c6ff4  jmpr cc_EQ,0x0c7006
0c6ff6  LAB_0c6ff6: jnb 0xfda0.0xd,0x0c700c
0c6ffa  mov r12,#0x1d
0c6ffe  calls 0x0b7460
0c7002  cmpb RL4,#0x2
0c7004  jmpr cc_NE,0x0c700c
0c7006  LAB_0c7006: bset 0xfd58.0x9
0c7008  jmpr cc_UC,0x0c700c
0c700a  LAB_0c700a: bclr 0xfd58.0x5
0c700c  LAB_0c700c: movb RL1,0xcada
0c7010  movb 0xe34a,RL1
0c7014  movb 0xe348,RL1
0c7018  movb RL2,0xd6df
0c701c  movb 0xe34b,RL2
0c7020  movb 0xe349,RL2
0c7024  mov 0xe100,0xff1c
0c7028  mov 0xe0ec,0xff1c
0c702c  mov 0xe0ea,0xff1c
0c7030  mov 0xe0e8,0xff1c
0c7034  mov 0xe0ee,0xff1c
0c7038  mov 0xe0f8,0xff1c
0c703c  jnb 0xfd58.0x5,0x0c7044
0c7040  jb 0xfd58.0x6,0x0c7064
0c7044  LAB_0c7044: mov r12,#0x26
0c7048  calla cc_UC,0x0c7292
0c704c  mov r12,#0x27
0c7050  calla cc_UC,0x0c7292
0c7054  mov r12,#0x28
0c7058  calla cc_UC,0x0c7292
0c705c  mov r12,#0x29
0c7060  calla cc_UC,0x0c7292
0c7064  LAB_0c7064: jb 0xfd9e.0x1,0x0c70a8
0c7068  jb 0xfd9e.0x2,0x0c70a8
0c706c  jb 0xfd54.0x4,0x0c70a8
0c7070  jnb 0xfd56.0xa,0x0c707a
0c7074  movb RL1,0x48a
0c7078  jmpr cc_NE,0x0c70a8
0c707a  LAB_0c707a: jb 0xfd58.0x8,0x0c70a8
0c707e  jb 0xfda6.0x2,0x0c70a8
0c7082  jb 0xfd5e.0x5,0x0c70a8
0c7086  jb 0xfd5e.0x6,0x0c70a8
0c708a  jb 0xfd72.0x1,0x0c70a8
0c708e  jb 0xfd2e.0xd,0x0c70a8
0c7092  jb 0xfd8a.0xe,0x0c7098
0c7096  jmpr cc_UC,0x0c70a8
0c7098  LAB_0c7098: jnb 0xfd7e.0xe,0x0c70a2
0c709c  movb RL1,0x489
0c70a0  jmpr cc_NE,0x0c70a8
0c70a2  LAB_0c70a2: jb 0xfda0.0x5,0x0c70a8
0c70a6  jmpr cc_UC,0x0c70ac
0c70a8  LAB_0c70a8: bset 0xff10.0x6
0c70aa  jmpr cc_UC,0x0c70ae
0c70ac  LAB_0c70ac: bclr 0xff10.0x6
0c70ae  LAB_0c70ae: bmov 0xfd58.0xa,0xff10.0x6
0c70b2  jb 0xfd9e.0x1,0x0c7116
0c70b6  jb 0xfd3c.0x1,0x0c7116
0c70ba  jb 0xfd54.0x4,0x0c7116
0c70be  jb 0xfda0.0xa,0x0c7116
0c70c2  jb 0xfda0.0xb,0x0c7116
0c70c6  jb 0xfda0.0xc,0x0c7116
0c70ca  jb 0xfda0.0xd,0x0c7116
0c70ce  jb 0xfda0.0x5,0x0c7116
0c70d2  jb 0xfd8a.0xe,0x0c70d8
0c70d6  jmpr cc_UC,0x0c7116
0c70d8  LAB_0c70d8: jb 0xfda6.0x2,0x0c7116
0c70dc  jb 0xfda4.0x2,0x0c7116
0c70e0  jb 0xfd58.0xc,0x0c7116
0c70e4  jnb 0xfdc4.0x7,0x0c70ea
0c70e8  jmpr cc_UC,0x0c70fe
0c70ea  LAB_0c70ea: movb RL1,0xcada
0c70ee  cmpb RL1,0x292
0c70f2  jmpr cc_ULE,0x0c70fe
0c70f4  movb RL1,0xcada
0c70f8  cmpb RL1,0x27f
0c70fc  jmpr cc_C,0x0c7116
0c70fe  LAB_0c70fe: jnb 0xfdc4.0x7,0x0c711a
0c7102  movb RL1,0xcada
0c7106  cmpb RL1,0x291
0c710a  jmpr cc_ULE,0x0c711a
0c710c  movb RL1,0xcada
0c7110  cmpb RL1,0x27e
0c7114  jmpr cc_NC,0x0c711a
0c7116  LAB_0c7116: bset 0xff10.0x6
0c7118  jmpr cc_UC,0x0c711c
0c711a  LAB_0c711a: bclr 0xff10.0x6
0c711c  LAB_0c711c: bmov 0xfd58.0xb,0xff10.0x6
0c7120  movbz r8,0xca93
0c7124  and r8,#0xff
0c7128  bmovn 0xff10.0x6,0xff10.0x3
0c712c  bmov 0xfd58.0xe,0xff10.0x6
0c7130  jmpr cc_NN,0x0c7136
0c7132  calla cc_UC,0x0c722e
0c7136  LAB_0c7136: mov r8,[r0+]
0c7138  rets
*/
