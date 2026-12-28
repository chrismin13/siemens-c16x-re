// fuel_start_adapt @ 0aacec  (1452 bytes)

/* cold-start run-up adaptation of the fuel-quality factor per coolant band from rpm rise per
   segment; the learned factor has no effect on fuel in this calibration (all consumers weighted 0)
    */

void fuel_start_adapt(void)

{
  ushort uVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  short sVar5;
  undefined2 uVar6;
  
  if (((v_mon_faults_b & 0x400) == 0) && ((v_mon_faults_b & 0x4000) != 0)) {
    return;
  }
  v_mon_faults_b = v_mon_faults_b & 0xbfff | ((v_mon_faults_b & 0x400) >> 10) << 0xe;
  bVar2 = lib_sub_sat_u8(v_fuel_lvl_saved,c_start_refuel_hyst);
  if (v_fuel_lvl_scaled < bVar2) {
    DAT_00c1cd = 0xff;
  }
  else if (v_fuel_lvl_saved < v_fuel_lvl_scaled) {
    DAT_00c1dd = lib_div_shl8_sat_u8((ushort)v_fuel_lvl_scaled - (ushort)v_fuel_lvl_saved,
                                     v_fuel_lvl_scaled);
    DAT_00c1cd = lib_map1d_u8_x8((short)&m_tq_lam_eff,DAT_00c1dd);
  }
  else {
    DAT_00c1cd = 0;
  }
  if (((v_mon_faults_b & 0x8000) == 0) &&
     ((((c_start_adapt_abort_cfg != '\0' || ((DAT_00fd24 & 4) != 0)) || ((DAT_00fd24 & 8) != 0)) ||
      ((v_temp_flags & 0x8000) != 0)))) {
    DAT_00fd24 = DAT_00fd24 | 2;
  }
  if (c_start_adapt_abort_cfg == '\0') {
    uVar4 = v_mon_faults_b & 0xf7ff;
    uVar1 = v_mon_faults_b & 0x1000;
    v_mon_faults_b = uVar4;
    if ((uVar1 == 0) &&
       (uVar4 = lib_step1d_u8_x8(0x8a60,v_ect), (uVar4 & 0xff) <= v_start_adapt_segs)) {
      v_mon_faults_b = v_mon_faults_b | 0x1000;
    }
    if (((v_mon_faults_b & 0x8000) != 0) && (DAT_00c1ce != 0xff)) {
      DAT_00c1ce = DAT_00c1ce + 1;
    }
    if (((((v_mon_faults_b & 0x200) == 0) && ((v_tps_start_flags & 1) == 0)) &&
        ((DAT_00fd24 & 2) == 0)) && (DAT_00c1ce < c_start_adapt_max_after)) {
      v_mon_faults_b = v_mon_faults_b & 0xfdff;
    }
    else {
      v_mon_faults_b = v_mon_faults_b | 0x200;
    }
    if ((((v_mon_faults_b & 0x2000) == 0) && ((DAT_00fd24 & 0x40) == 0)) ||
       (((DAT_00fd24 & 2) != 0 || (v_rpm32 <= c_start_adapt_rpm_min)))) {
      v_mon_faults_b = v_mon_faults_b & 0xdfff;
    }
    else {
      v_mon_faults_b = v_mon_faults_b | 0x2000;
    }
    if ((((v_mon_faults_b & 0x200) != 0) && (c_start_adapt_refuel_off == '\0')) &&
       ((v_mon_faults_b & 0x2000) != 0)) {
      uVar6 = lib_mul_s16_u8_shr8(v_start_adapt_warm - 0x80,DAT_00c1cd);
      uVar6 = lib_sub_u16_s16_sat_u16(v_start_adapt_warm,uVar6);
      DAT_00c1de = lib_u16_to_u8_sat(uVar6);
      uVar6 = lib_mul_s16_u8_shr8(v_start_adapt_mild - 0x80,DAT_00c1cd);
      uVar6 = lib_sub_u16_s16_sat_u16(v_start_adapt_mild,uVar6);
      DAT_00c1df = lib_u16_to_u8_sat(uVar6);
      uVar6 = lib_mul_s16_u8_shr8(v_start_adapt_cold - 0x80,DAT_00c1cd);
      uVar6 = lib_sub_u16_s16_sat_u16(v_start_adapt_cold,uVar6);
      DAT_00c1e0 = lib_u16_to_u8_sat(uVar6);
    }
    if (((v_mon_faults_b & 0x200) == 0) && ((v_mon_faults_b & 0x1000) != 0)) {
      v_mon_faults_b = v_mon_faults_b | 0x400;
    }
    else {
      v_mon_faults_b = v_mon_faults_b & 0xfbff;
    }
  }
  else {
    v_mon_faults_b = v_mon_faults_b | 0x800;
  }
  if ((v_mon_faults_b & 0x400) != 0) {
    if (DAT_00c1d1 != 0xff) {
      DAT_00c1d1 = DAT_00c1d1 + 1;
    }
    v_start_rpm_prev = v_start_rpm_seg;
    if (c_start_adapt_use_rpm == '\0') {
      v_start_rpm_seg = lib_div_u32_u16_rnd_sat(0x3870,0x39,v_start_adapt_period);
    }
    else {
      v_start_rpm_seg = v_rpm;
    }
    if (1 < DAT_00c1d1) {
      v_start_rpm_rise = lib_sub_u16_sat_s16(v_start_rpm_seg,v_start_rpm_prev);
    }
  }
  if ((v_mon_faults_b & 0x400) != 0) {
    if (((byte)c_start_adapt_window < DAT_00c1d1) || ((DAT_00fd24 & 1) != 0)) {
      v_mon_faults_b = v_mon_faults_b | 0x8000;
    }
    bVar2 = lib_add_u8_s8_sat_u8(v_idle_target >> 5,(short)c_start_adapt_end_rpm_ofs);
    if (bVar2 < v_rpm32) {
      DAT_00fd24 = DAT_00fd24 | 1;
    }
  }
  if (((v_mon_faults_b & 0x800) == 0) && ((v_mon_faults_b & 0x8000) == 0)) {
    if ((v_start_rpm_rise < c_start_adapt_flat_rise) &&
       ((DAT_00c1d1 <= c_start_adapt_window._1_1_ && (DAT_00c1d0 != 0xff)))) {
      DAT_00c1d0 = DAT_00c1d0 + 1;
    }
    if ((c_cam_ex_slow_flt_cnt._1_1_ < DAT_00c1d0) && (c_start_adapt_window._1_1_ < DAT_00c1d1)) {
      DAT_00fd24 = DAT_00fd24 | 8;
    }
  }
  if ((v_mon_faults_b & 0x400) != 0) {
    if (1 < DAT_00c1d1) {
      uVar6 = lib_div_shl16_rnd_sat(v_air_p_amb,c_start_adapt_baro_ref);
      if ((v_start_gear_flags & 0x80) == 0) {
        sVar5 = lib_map2d_u16_x16y8(0x8a74,v_start_rpm_prev,v_ect);
        DAT_00cc7c = lib_mul_s16_u16_shr16(sVar5 + -0x1fe0,uVar6);
        sVar5 = lib_map2d_u16_x16y8(0x8a68,v_start_rpm_prev,v_ect);
        DAT_00cc7e = lib_mul_s16_u16_shr16(sVar5 + -0x1fe0,uVar6);
      }
      else {
        sVar5 = lib_map2d_u16_x16y8(0x8a8c,v_start_rpm_prev,v_ect);
        DAT_00cc7c = lib_mul_s16_u16_shr16(sVar5 + -0x1fe0,uVar6);
        sVar5 = lib_map2d_u16_x16y8(0x8a80,v_start_rpm_prev,v_ect);
        DAT_00cc7e = lib_mul_s16_u16_shr16(sVar5 + -0x1fe0,uVar6);
      }
      if (DAT_00c1d4 == '\0') {
        if (v_start_rpm_rise < DAT_00cc7c) {
          if (DAT_00c1d2 != 0xff) {
            DAT_00c1d2 = DAT_00c1d2 + 1;
          }
        }
        else if ((DAT_00cc7e < v_start_rpm_rise) && (DAT_00c1d3 != 0xff)) {
          DAT_00c1d3 = DAT_00c1d3 + 1;
        }
      }
      else {
        DAT_00c1d4 = DAT_00c1d4 + -1;
      }
    }
    DAT_00fd24 = DAT_00fd24 & 0xffcf;
    if (DAT_00c1d2 < c_start_adapt_fast_cnt._1_1_) {
      if (DAT_00c1d3 < (byte)c_start_adapt_fast_cnt) goto LAB_0ab02e;
      DAT_00fd24 = DAT_00fd24 | 0x20;
      DAT_00c1d3 = 0;
    }
    else {
      DAT_00fd24 = DAT_00fd24 | 0x10;
      DAT_00c1d2 = 0;
    }
    DAT_00c1d4 = (char)c_start_adapt_blank;
    DAT_00fd24 = DAT_00fd24 | 0x40;
  }
LAB_0ab02e:
  if ((v_mon_faults_b & 0x400) == 0) goto LAB_0ab092;
  if ((DAT_00fd24 & 0x10) == 0) {
    if ((DAT_00fd24 & 0x20) != 0) {
      if ((DAT_00fd24 & 0x100) != 0) {
        DAT_00c1d5 = c_start_adapt_dn_first;
        goto LAB_0ab092;
      }
      if ((DAT_00fd24 & 0x200) != 0) {
        DAT_00c1d5 = c_start_adapt_dn_mid;
        goto LAB_0ab092;
      }
      if ((DAT_00fd24 & 0x400) != 0) {
        DAT_00c1d5 = c_start_adapt_dn_last;
        goto LAB_0ab092;
      }
    }
  }
  else {
    if ((DAT_00fd24 & 0x100) != 0) {
      DAT_00c1d5 = c_start_adapt_up_first;
      goto LAB_0ab092;
    }
    if ((DAT_00fd24 & 0x200) != 0) {
      DAT_00c1d5 = c_start_adapt_up_mid;
      goto LAB_0ab092;
    }
    if ((DAT_00fd24 & 0x400) != 0) {
      DAT_00c1d5 = c_start_adapt_up_last;
      goto LAB_0ab092;
    }
  }
  DAT_00c1d5 = '\0';
LAB_0ab092:
  if (((v_mon_faults_b & 0x400) != 0) && ((v_mon_faults_b & 0x8000) == 0)) {
    if ((DAT_00fd24 & 0x20) == 0) {
      DAT_00c1d6 = 0x80;
    }
    else {
      DAT_00c1d6 = c_start_adapt_down_scale;
    }
    if ((DAT_00fd24 & 0x100) == 0) {
      if ((DAT_00fd24 & 0x200) == 0) {
        if ((DAT_00fd24 & 0x400) == 0) {
          DAT_00c1dc = '\0';
          DAT_00c1da = '\0';
          DAT_00c1db = '\0';
        }
        else {
          DAT_00c1dc = DAT_00c1d5;
          uVar6 = lib_muldiv_s16_u16_u16_trunc_sat((short)DAT_00c1d5,c_start_adapt_x_cold_warm,0x80)
          ;
          uVar6 = lib_muldiv_s16_u16_u16_trunc_sat(uVar6,DAT_00c1d6,0x80);
          DAT_00c1da = lib_s16_to_s8_sat(uVar6);
          uVar6 = lib_muldiv_s16_u16_u16_trunc_sat((short)DAT_00c1d5,c_start_adapt_x_cold_mild,0x80)
          ;
          uVar6 = lib_muldiv_s16_u16_u16_trunc_sat(uVar6,DAT_00c1d6,0x80);
          DAT_00c1db = lib_s16_to_s8_sat(uVar6);
        }
      }
      else {
        DAT_00c1db = DAT_00c1d5;
        uVar6 = lib_muldiv_s16_u16_u16_trunc_sat((short)DAT_00c1d5,c_start_adapt_x_mild_warm,0x80);
        uVar6 = lib_muldiv_s16_u16_u16_trunc_sat(uVar6,DAT_00c1d6,0x80);
        DAT_00c1da = lib_s16_to_s8_sat(uVar6);
        uVar6 = lib_muldiv_s16_u16_u16_trunc_sat((short)DAT_00c1d5,c_start_adapt_x_mild_cold,0x80);
        uVar6 = lib_muldiv_s16_u16_u16_trunc_sat(uVar6,DAT_00c1d6,0x80);
        DAT_00c1dc = lib_s16_to_s8_sat(uVar6);
      }
    }
    else {
      DAT_00c1da = DAT_00c1d5;
      uVar6 = lib_muldiv_s16_u16_u16_trunc_sat((short)DAT_00c1d5,c_start_adapt_x_warm_mild,0x80);
      uVar6 = lib_muldiv_s16_u16_u16_trunc_sat(uVar6,DAT_00c1d6,0x80);
      DAT_00c1db = lib_s16_to_s8_sat(uVar6);
      uVar6 = lib_muldiv_s16_u16_u16_trunc_sat((short)DAT_00c1d5,c_start_adapt_x_warm_cold,0x80);
      uVar6 = lib_muldiv_s16_u16_u16_trunc_sat(uVar6,DAT_00c1d6,0x80);
      DAT_00c1dc = lib_s16_to_s8_sat(uVar6);
    }
    uVar3 = lib_add_u8_s8_sat_u8(v_start_adapt_warm,(short)DAT_00c1da);
    v_start_adapt_warm = lib_clamp_u8(uVar3,c_start_fac_min_first,c_start_fac_max_first);
    uVar3 = lib_add_u8_s8_sat_u8(v_start_adapt_mild,(short)DAT_00c1db);
    v_start_adapt_mild = lib_clamp_u8(uVar3,c_start_fac_min_mid,c_start_fac_max_mid);
    uVar3 = lib_add_u8_s8_sat_u8(v_start_adapt_cold,(short)DAT_00c1dc);
    v_start_adapt_cold = lib_clamp_u8(uVar3,c_start_fac_min_last,c_start_fac_max_last);
    if ((DAT_00fd24 & 0x80) == 0) {
      if ((DAT_00fd24 & 0x100) == 0) {
        if ((DAT_00fd24 & 0x200) == 0) {
          v_start_enrich_fac = v_start_adapt_cold;
          if (((DAT_00fd24 & 0x400) == 0) && ((DAT_00fd24 & 0x800) == 0)) {
            v_start_enrich_fac = 0x80;
          }
        }
        else {
          v_start_enrich_fac = v_start_adapt_mild;
        }
      }
      else {
        v_start_enrich_fac = v_start_adapt_warm;
      }
    }
    else {
      uVar6 = lib_mul_s16_u8_shr8(v_start_adapt_warm - 0x80,DAT_00c1cb);
      uVar6 = lib_sub_u16_s16_sat_u16(v_start_adapt_warm,uVar6);
      v_start_enrich_fac = lib_u16_to_u8_sat(uVar6);
    }
  }
  return;
}


/* ---- disassembly ----
0aacec  mov [-r0],r8
0aacee  jb 0xfd22.0xa,0x0aacfa
0aacf2  jnb 0xfd22.0xe,0x0aacfa
0aacf6  jmpa cc_UC,0x0ab294
0aacfa  LAB_0aacfa: bmov 0xfd22.0xe,0xfd22.0xa
0aacfe  movbz r12,0xcb66
0aad02  movbz r13,0x19b
0aad06  calls 0x0a4e94
0aad0a  cmpb RL4,0xcb65
0aad0e  jmpr cc_UGT,0x0aad42
0aad10  movb RL1,0xcb65
0aad14  cmpb RL1,0xcb66
0aad18  jmpr cc_ULE,0x0aad3c
0aad1a  movbz r12,RL1
0aad1c  movbz r8,0xcb66
0aad20  sub r12,r8
0aad22  movbz r13,RL1
0aad24  calls 0x0a44e6
0aad28  movb 0xc1dd,RL4
0aad2c  mov r12,#0x8a98
0aad30  movbz r13,RL4
0aad32  calls 0x0a349a
0aad36  movb 0xc1cd,RL4
0aad3a  jmpr cc_UC,0x0aad46
0aad3c  LAB_0aad3c: movb 0xc1cd,0xff1c
0aad40  jmpr cc_UC,0x0aad46
0aad42  LAB_0aad42: movb 0xc1cd,0xff1e
0aad46  LAB_0aad46: jb 0xfd22.0xf,0x0aad5e
0aad4a  movb RL1,0x4c5
0aad4e  jmpr cc_NE,0x0aad5c
0aad50  jb 0xfd24.0x2,0x0aad5c
0aad54  jb 0xfd24.0x3,0x0aad5c
0aad58  jnb 0xfd68.0xf,0x0aad5e
0aad5c  LAB_0aad5c: bset 0xfd24.0x1
0aad5e  LAB_0aad5e: movb RL1,0x4c5
0aad62  jmpr cc_EQ,0x0aad6a
0aad64  bset 0xfd22.0xb
0aad66  jmpa cc_UC,0x0aae58
0aad6a  LAB_0aad6a: bclr 0xfd22.0xb
0aad6c  jb 0xfd22.0xc,0x0aad86
0aad70  mov r12,#0x8a60
0aad74  movbz r13,0xcb55
0aad78  calls 0x0a3fdc
0aad7c  movbz r8,RL4
0aad7e  cmp r8,0xe484
0aad82  jmpr cc_UGT,0x0aad86
0aad84  bset 0xfd22.0xc
0aad86  LAB_0aad86: jnb 0xfd22.0xf,0x0aad98
0aad8a  movb RL1,0xc1ce
0aad8e  cmpb RL1,#0xff
0aad92  jmpr cc_NC,0x0aad98
0aad94  subb 0xc1ce,0xff1e
0aad98  LAB_0aad98: jb 0xfd22.0x9,0x0aadae
0aad9c  jb 0xfd6a.0x0,0x0aadae
0aada0  jb 0xfd24.0x1,0x0aadae
0aada4  movb RL1,0xc1ce
0aada8  cmpb RL1,0x15d
0aadac  jmpr cc_C,0x0aadb2
0aadae  LAB_0aadae: bset 0xfd22.0x9
0aadb0  jmpr cc_UC,0x0aadb4
0aadb2  LAB_0aadb2: bclr 0xfd22.0x9
0aadb4  LAB_0aadb4: jb 0xfd22.0xd,0x0aadbc
0aadb8  jnb 0xfd24.0x6,0x0aadce
0aadbc  LAB_0aadbc: jb 0xfd24.0x1,0x0aadce
0aadc0  movb RL1,0xcada
0aadc4  cmpb RL1,0x24d
0aadc8  jmpr cc_ULE,0x0aadce
0aadca  bset 0xfd22.0xd
0aadcc  jmpr cc_UC,0x0aadd0
0aadce  LAB_0aadce: bclr 0xfd22.0xd
0aadd0  LAB_0aadd0: jnb 0xfd22.0x9,0x0aae4a
0aadd4  movb RL1,0x468
0aadd8  jmpr cc_NE,0x0aae4a
0aadda  jnb 0xfd22.0xd,0x0aae4a
0aadde  movbz r12,0xc1d7
0aade2  sub r12,#0x80
0aade6  movbz r13,0xc1cd
0aadea  calls 0x0a4970
0aadee  mov r13,r4
0aadf0  movbz r12,0xc1d7
0aadf4  calls 0x0a4eda
0aadf8  mov r12,r4
0aadfa  calls 0x0a4c94
0aadfe  movb 0xc1de,RL4
0aae02  movbz r12,0xc1d8
0aae06  sub r12,#0x80
0aae0a  movbz r13,0xc1cd
0aae0e  calls 0x0a4970
0aae12  mov r13,r4
0aae14  movbz r12,0xc1d8
0aae18  calls 0x0a4eda
0aae1c  mov r12,r4
0aae1e  calls 0x0a4c94
0aae22  movb 0xc1df,RL4
0aae26  movbz r12,0xc1d9
0aae2a  sub r12,#0x80
0aae2e  movbz r13,0xc1cd
0aae32  calls 0x0a4970
0aae36  mov r13,r4
0aae38  movbz r12,0xc1d9
0aae3c  calls 0x0a4eda
0aae40  mov r12,r4
0aae42  calls 0x0a4c94
0aae46  movb 0xc1e0,RL4
0aae4a  LAB_0aae4a: jb 0xfd22.0x9,0x0aae56
0aae4e  jnb 0xfd22.0xc,0x0aae56
0aae52  bset 0xfd22.0xa
0aae54  jmpr cc_UC,0x0aae58
0aae56  LAB_0aae56: bclr 0xfd22.0xa
0aae58  LAB_0aae58: jnb 0xfd22.0xa,0x0aaeae
0aae5c  movb RL1,0xc1d1
0aae60  cmpb RL1,#0xff
0aae64  jmpr cc_NC,0x0aae6a
0aae66  subb 0xc1d1,0xff1e
0aae6a  LAB_0aae6a: mov r8,0xcc78
0aae6e  mov 0xcc7a,r8
0aae72  movb RL1,0x4b2
0aae76  jmpr cc_EQ,0x0aae82
0aae78  mov r12,0xe15a
0aae7c  mov 0xcc78,r12
0aae80  jmpr cc_UC,0x0aae96
0aae82  LAB_0aae82: mov r12,#0x3870
0aae86  mov r13,#0x39
0aae8a  mov r14,0xe486
0aae8e  calls 0x0a4528
0aae92  mov 0xcc78,r4
0aae96  LAB_0aae96: movb RL1,0xc1d1
0aae9a  cmpb RL1,#0x1
0aae9c  jmpr cc_ULE,0x0aaeae
0aae9e  mov r12,0xcc78
0aaea2  mov r13,0xcc7a
0aaea6  calls 0x0a4e66
0aaeaa  mov 0xcc76,r4
0aaeae  LAB_0aaeae: jnb 0xfd22.0xa,0x0aaed8
0aaeb2  movb RL1,0xc1d1
0aaeb6  cmpb RL1,0x14d
0aaeba  jmpr cc_UGT,0x0aaec0
0aaebc  jnb 0xfd24.0x0,0x0aaec2
0aaec0  LAB_0aaec0: bset 0xfd22.0xf
0aaec2  LAB_0aaec2: mov r12,0xe16a
0aaec6  shr r12,#0x5
0aaec8  movbs r13,0x9e9
0aaecc  calls 0x0a42b0
0aaed0  cmpb RL4,0xcada
0aaed4  jmpr cc_NC,0x0aaed8
0aaed6  bset 0xfd24.0x0
0aaed8  LAB_0aaed8: jb 0xfd22.0xb,0x0aaf18
0aaedc  jb 0xfd22.0xf,0x0aaf18
0aaee0  mov r8,0xcc76
0aaee4  cmp r8,0x934
0aaee8  jmpr cc_SGE,0x0aaf02
0aaeea  movb RL1,0xc1d1
0aaeee  cmpb RL1,0x14e
0aaef2  jmpr cc_UGT,0x0aaf02
0aaef4  movb RL2,0xc1d0
0aaef8  cmpb RL2,#0xff
0aaefc  jmpr cc_NC,0x0aaf02
0aaefe  subb 0xc1d0,0xff1e
0aaf02  LAB_0aaf02: movb RL1,0xc1d0
0aaf06  cmpb RL1,0x13e
0aaf0a  jmpr cc_ULE,0x0aaf18
0aaf0c  movb RL2,0xc1d1
0aaf10  cmpb RL2,0x14e
0aaf14  jmpr cc_ULE,0x0aaf18
0aaf16  bset 0xfd24.0x3
0aaf18  LAB_0aaf18: jb 0xfd22.0xa,0x0aaf20
0aaf1c  jmpa cc_UC,0x0ab02e
0aaf20  LAB_0aaf20: movb RL1,0xc1d1
0aaf24  cmpb RL1,#0x1
0aaf26  jmpa cc_ULE,0x0aaffe
0aaf2a  mov r12,0xd706
0aaf2e  mov r13,0x502
0aaf32  calls 0x0a4504
0aaf36  mov r8,r4
0aaf38  jnb 0xfdc4.0x7,0x0aaf7e
0aaf3c  mov r12,#0x8a8c
0aaf40  mov r13,0xcc7a
0aaf44  movbz r14,0xcb55
0aaf48  calls 0x0a3da2
0aaf4c  mov r12,r4
0aaf4e  sub r12,#0x1fe0
0aaf52  mov r13,r8
0aaf54  calls 0x0a4a42
0aaf58  mov 0xcc7c,r4
0aaf5c  mov r12,#0x8a80
0aaf60  mov r13,0xcc7a
0aaf64  movbz r14,0xcb55
0aaf68  calls 0x0a3da2
0aaf6c  mov r12,r4
0aaf6e  sub r12,#0x1fe0
0aaf72  mov r13,r8
0aaf74  calls 0x0a4a42
0aaf78  mov 0xcc7e,r4
0aaf7c  jmpr cc_UC,0x0aafbe
0aaf7e  LAB_0aaf7e: mov r12,#0x8a74
0aaf82  mov r13,0xcc7a
0aaf86  movbz r14,0xcb55
0aaf8a  calls 0x0a3da2
0aaf8e  mov r12,r4
0aaf90  sub r12,#0x1fe0
0aaf94  mov r13,r8
0aaf96  calls 0x0a4a42
0aaf9a  mov 0xcc7c,r4
0aaf9e  mov r12,#0x8a68
0aafa2  mov r13,0xcc7a
0aafa6  movbz r14,0xcb55
0aafaa  calls 0x0a3da2
0aafae  mov r12,r4
0aafb0  sub r12,#0x1fe0
0aafb4  mov r13,r8
0aafb6  calls 0x0a4a42
0aafba  mov 0xcc7e,r4
0aafbe  LAB_0aafbe: movb RL1,0xc1d4
0aafc2  cmpb RL1,#0x0
0aafc4  jmpr cc_UGT,0x0aaffa
0aafc6  mov r8,0xcc76
0aafca  cmp r8,0xcc7c
0aafce  jmpr cc_SGE,0x0aafe0
0aafd0  movb RL2,0xc1d2
0aafd4  cmpb RL2,#0xff
0aafd8  jmpr cc_NC,0x0aaffe
0aafda  subb 0xc1d2,0xff1e
0aafde  jmpr cc_UC,0x0aaffe
0aafe0  LAB_0aafe0: mov r8,0xcc76
0aafe4  cmp r8,0xcc7e
0aafe8  jmpr cc_SLE,0x0aaffe
0aafea  movb RL1,0xc1d3
0aafee  cmpb RL1,#0xff
0aaff2  jmpr cc_NC,0x0aaffe
0aaff4  subb 0xc1d3,0xff1e
0aaff8  jmpr cc_UC,0x0aaffe
0aaffa  LAB_0aaffa: addb 0xc1d4,0xff1e
0aaffe  LAB_0aaffe: bclr 0xfd24.0x5
0ab000  bclr 0xfd24.0x4
0ab002  movb RL1,0xc1d2
0ab006  cmpb RL1,0x14a
0ab00a  jmpr cc_C,0x0ab014
0ab00c  bset 0xfd24.0x4
0ab00e  movb 0xc1d2,0xff1c
0ab012  jmpr cc_UC,0x0ab024
0ab014  LAB_0ab014: movb RL1,0xc1d3
0ab018  cmpb RL1,0x149
0ab01c  jmpr cc_C,0x0ab02e
0ab01e  bset 0xfd24.0x5
0ab020  movb 0xc1d3,0xff1c
0ab024  LAB_0ab024: movb RL1,0x14f
0ab028  movb 0xc1d4,RL1
0ab02c  bset 0xfd24.0x6
0ab02e  LAB_0ab02e: jnb 0xfd22.0xa,0x0ab092
0ab032  jnb 0xfd24.0x4,0x0ab060
0ab036  jnb 0xfd24.0x8,0x0ab044
0ab03a  movb RL1,0x9e4
0ab03e  movb 0xc1d5,RL1
0ab042  jmpr cc_UC,0x0ab092
0ab044  LAB_0ab044: jnb 0xfd24.0x9,0x0ab052
0ab048  movb RL1,0x9e5
0ab04c  movb 0xc1d5,RL1
0ab050  jmpr cc_UC,0x0ab092
0ab052  LAB_0ab052: jnb 0xfd24.0xa,0x0ab08e
0ab056  movb RL1,0x9e6
0ab05a  movb 0xc1d5,RL1
0ab05e  jmpr cc_UC,0x0ab092
0ab060  LAB_0ab060: jnb 0xfd24.0x5,0x0ab08e
0ab064  jnb 0xfd24.0x8,0x0ab072
0ab068  movb RL1,0x9e0
0ab06c  movb 0xc1d5,RL1
0ab070  jmpr cc_UC,0x0ab092
0ab072  LAB_0ab072: jnb 0xfd24.0x9,0x0ab080
0ab076  movb RL1,0x9e1
0ab07a  movb 0xc1d5,RL1
0ab07e  jmpr cc_UC,0x0ab092
0ab080  LAB_0ab080: jnb 0xfd24.0xa,0x0ab08e
0ab084  movb RL1,0x9e2
0ab088  movb 0xc1d5,RL1
0ab08c  jmpr cc_UC,0x0ab092
0ab08e  LAB_0ab08e: movb 0xc1d5,0xff1c
0ab092  LAB_0ab092: jb 0xfd22.0xa,0x0ab09a
0ab096  jmpa cc_UC,0x0ab294
0ab09a  LAB_0ab09a: jnb 0xfd22.0xf,0x0ab0a2
0ab09e  jmpa cc_UC,0x0ab294
0ab0a2  LAB_0ab0a2: jnb 0xfd24.0x5,0x0ab0b0
0ab0a6  movb RL1,0x19a
0ab0aa  movb 0xc1d6,RL1
0ab0ae  jmpr cc_UC,0x0ab0b8
0ab0b0  LAB_0ab0b0: movb RL1,#0x80
0ab0b4  movb 0xc1d6,RL1
0ab0b8  LAB_0ab0b8: jnb 0xfd24.0x8,0x0ab116
0ab0bc  movb RL1,0xc1d5
0ab0c0  movb 0xc1da,RL1
0ab0c4  movbs r12,RL1
0ab0c6  movbz r13,0x175
0ab0ca  mov r14,#0x80
0ab0ce  calls 0x0a4a12
0ab0d2  mov r12,r4
0ab0d4  movbz r13,0xc1d6
0ab0d8  mov r14,#0x80
0ab0dc  calls 0x0a4a12
0ab0e0  mov r12,r4
0ab0e2  calls 0x0a4d0e
0ab0e6  movb 0xc1db,RL4
0ab0ea  movbs r12,0xc1d5
0ab0ee  movbz r13,0x176
0ab0f2  mov r14,#0x80
0ab0f6  calls 0x0a4a12
0ab0fa  mov r12,r4
0ab0fc  movbz r13,0xc1d6
0ab100  mov r14,#0x80
0ab104  calls 0x0a4a12
0ab108  mov r12,r4
0ab10a  calls 0x0a4d0e
0ab10e  movb 0xc1dc,RL4
0ab112  jmpa cc_UC,0x0ab1da
0ab116  LAB_0ab116: jnb 0xfd24.0x9,0x0ab172
0ab11a  movb RL1,0xc1d5
0ab11e  movb 0xc1db,RL1
0ab122  movbs r12,RL1
0ab124  movbz r13,0x177
0ab128  mov r14,#0x80
0ab12c  calls 0x0a4a12
0ab130  mov r12,r4
0ab132  movbz r13,0xc1d6
0ab136  mov r14,#0x80
0ab13a  calls 0x0a4a12
0ab13e  mov r12,r4
0ab140  calls 0x0a4d0e
0ab144  movb 0xc1da,RL4
0ab148  movbs r12,0xc1d5
0ab14c  movbz r13,0x178
0ab150  mov r14,#0x80
0ab154  calls 0x0a4a12
0ab158  mov r12,r4
0ab15a  movbz r13,0xc1d6
0ab15e  mov r14,#0x80
0ab162  calls 0x0a4a12
0ab166  mov r12,r4
0ab168  calls 0x0a4d0e
0ab16c  movb 0xc1dc,RL4
0ab170  jmpr cc_UC,0x0ab1da
0ab172  LAB_0ab172: jnb 0xfd24.0xa,0x0ab1ce
0ab176  movb RL1,0xc1d5
0ab17a  movb 0xc1dc,RL1
0ab17e  movbs r12,RL1
0ab180  movbz r13,0x179
0ab184  mov r14,#0x80
0ab188  calls 0x0a4a12
0ab18c  mov r12,r4
0ab18e  movbz r13,0xc1d6
0ab192  mov r14,#0x80
0ab196  calls 0x0a4a12
0ab19a  mov r12,r4
0ab19c  calls 0x0a4d0e
0ab1a0  movb 0xc1da,RL4
0ab1a4  movbs r12,0xc1d5
0ab1a8  movbz r13,0x17a
0ab1ac  mov r14,#0x80
0ab1b0  calls 0x0a4a12
0ab1b4  mov r12,r4
0ab1b6  movbz r13,0xc1d6
0ab1ba  mov r14,#0x80
0ab1be  calls 0x0a4a12
0ab1c2  mov r12,r4
0ab1c4  calls 0x0a4d0e
0ab1c8  movb 0xc1db,RL4
0ab1cc  jmpr cc_UC,0x0ab1da
0ab1ce  LAB_0ab1ce: movb 0xc1dc,0xff1c
0ab1d2  movb 0xc1da,0xff1c
0ab1d6  movb 0xc1db,0xff1c
0ab1da  LAB_0ab1da: movbz r12,0xc1d7
0ab1de  movbs r13,0xc1da
0ab1e2  calls 0x0a42b0
0ab1e6  movbz r12,RL4
0ab1e8  movbz r13,0x1a0
0ab1ec  movbz r14,0x19d
0ab1f0  calls 0x0a476a
0ab1f4  movb 0xc1d7,RL4
0ab1f8  movbz r12,0xc1d8
0ab1fc  movbs r13,0xc1db
0ab200  calls 0x0a42b0
0ab204  movbz r12,RL4
0ab206  movbz r13,0x1a1
0ab20a  movbz r14,0x19e
0ab20e  calls 0x0a476a
0ab212  movb 0xc1d8,RL4
0ab216  movbz r12,0xc1d9
0ab21a  movbs r13,0xc1dc
0ab21e  calls 0x0a42b0
0ab222  movbz r12,RL4
0ab224  movbz r13,0x1a2
0ab228  movbz r14,0x19f
0ab22c  calls 0x0a476a
0ab230  movb 0xc1d9,RL4
0ab234  jnb 0xfd24.0x7,0x0ab25e
0ab238  movbz r12,0xc1d7
0ab23c  sub r12,#0x80
0ab240  movbz r13,0xc1cb
0ab244  calls 0x0a4970
0ab248  mov r13,r4
0ab24a  movbz r12,0xc1d7
0ab24e  calls 0x0a4eda
0ab252  mov r12,r4
0ab254  calls 0x0a4c94
0ab258  movb 0xc1cc,RL4
0ab25c  jmpr cc_UC,0x0ab294
0ab25e  LAB_0ab25e: jnb 0xfd24.0x8,0x0ab26c
0ab262  movb RL1,0xc1d7
0ab266  movb 0xc1cc,RL1
0ab26a  jmpr cc_UC,0x0ab294
0ab26c  LAB_0ab26c: jnb 0xfd24.0x9,0x0ab27a
0ab270  movb RL1,0xc1d8
0ab274  movb 0xc1cc,RL1
0ab278  jmpr cc_UC,0x0ab294
0ab27a  LAB_0ab27a: jb 0xfd24.0xa,0x0ab282
0ab27e  jnb 0xfd24.0xb,0x0ab28c
0ab282  LAB_0ab282: movb RL1,0xc1d9
0ab286  movb 0xc1cc,RL1
0ab28a  jmpr cc_UC,0x0ab294
0ab28c  LAB_0ab28c: movb RL1,#0x80
0ab290  movb 0xc1cc,RL1
0ab294  LAB_0ab294: mov r8,[r0+]
0ab296  rets
*/
