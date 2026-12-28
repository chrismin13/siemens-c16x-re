// thr_tps_diag_task @ 0cfb1e  (974 bytes)

/* called by sys_call_group_5410 (10 ms): checks TPS1/TPS2 range (P0120 0x3C / P0220 0x3D), pair
   diff (0xFD6A.9), airflow plausibility vs 0x76EEE, sets 0xFD6A.8 if both failed */

void thr_tps_diag_task(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  short sVar5;
  
  if (((v_tps_start_flags & 0x10) == 0) &&
     (uVar2 = lib_absdiff_u16(v_thr_angle_tps2,v_thr_angle_tps1), (ushort)c_tps_diff_thr * 4 < uVar2
     )) {
    v_tps_start_flags = v_tps_start_flags | 0x200;
  }
  else {
    v_tps_start_flags = v_tps_start_flags & 0xfdff;
  }
  if (((v_eng_flags & 1) != 0) || ((DAT_00fda4 & 0x2000) == 0)) {
    uVar2 = lib_sub_sat_u16(c_tps2_min,(ushort)c_tps_tol << 1);
    if (v_tps2_raw < uVar2) {
      uVar1 = 2;
    }
    else if ((ushort)c_tps2_max_u8 * 4 + (ushort)c_tps_tol * 2 < v_tps2_raw) {
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
    obd_fault_report_deb(0x3d,uVar1);
    DAT_00fda4 = DAT_00fda4 & 0xdfff | ((v_flt_status_tmp & 2) >> 1) << 0xd;
  }
  if (((v_eng_flags & 1) != 0) || ((DAT_00fda4 & 0x1000) == 0)) {
    uVar2 = lib_sub_sat_u16((ushort)c_tps1_min_u8 << 2,(ushort)c_tps_tol << 1);
    if (v_tps1_raw < uVar2) {
      uVar1 = 2;
    }
    else if ((ushort)c_tps_tol * 2 + c_tps1_max < v_tps1_raw) {
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
    obd_fault_report_deb(0x3c,uVar1);
    DAT_00fda4 = DAT_00fda4 & 0xefff | ((v_flt_status_tmp & 2) >> 1) << 0xc;
  }
  if (((v_eng_flags & 1) != 0) || ((v_eng_flags & 2) != 0)) {
    v_tps_start_flags = v_tps_start_flags & 0xf3ff;
    goto LAB_0cfedc;
  }
  if (((DAT_00fda4 & 0x1000) != 0) && ((DAT_00fda4 & 0x2000) != 0)) goto LAB_0cfedc;
  if (((v_flt_present_bits & 0x10) != 0) || ((v_flt_present_bits & 0x20) != 0)) {
    if ((DAT_00fda4 & 0x1000) == 0) {
      if ((DAT_00fda4 & 0x2000) == 0) {
        v_tps_start_flags = v_tps_start_flags & 0xefff;
        goto LAB_0cfedc;
      }
      obd_fault_report(0x3c,4);
      DAT_00fda4 = DAT_00fda4 & 0xefff | ((v_flt_status_tmp & 2) >> 1) << 0xc;
    }
    else {
      obd_fault_report(0x3d,4);
      DAT_00fda4 = DAT_00fda4 & 0xdfff | ((v_flt_status_tmp & 2) >> 1) << 0xd;
    }
    v_tps_start_flags = v_tps_start_flags | 0x1000;
    goto LAB_0cfedc;
  }
  if ((((v_air_sens_flags & 4) == 0) && ((v_air_sens_flags & 8) == 0)) ||
     ((uVar2 = lib_map1d_u16_x8(0xa1b8,v_rpm32), uVar2 < v_thr_angle_tps1 &&
      (uVar2 = lib_map1d_u16_x8(0xa1b8,v_rpm32), uVar2 < v_thr_angle_tps2)))) {
LAB_0cfe9c:
    v_tps_plaus_cnt = 0;
    v_tps1_plaus_sum = 0;
    v_tps2_plaus_sum = 0;
  }
  else {
    uVar1 = lib_map1d_u8_x8(0xa1b0,v_air_charge_pred._1_1_);
    lib_axis_set_a_u8(0xebb,0x1c,v_rpm32);
    if ((DAT_00fda4 & 0x1000) != 0) {
      lib_axis_set_b_u8(0xeda,0x1c,v_thr_angle_tps2 >> 6);
      uVar2 = lib_split2d_u8(0x2eee,0x1d);
      v_tps2_air_model =
           lib_mul_u16_shr8_sat
                     ((uVar2 & 0xff) * (ushort)v_air_baro_ratio_nvm._1_1_,
                      (ushort)v_air_iat_corr_b << 2);
      uVar3 = lib_sub_u16_sat_s16(v_air_charge_sens,v_tps2_air_model);
      DAT_00e4ae = lib_div_s16_u16_rnd(uVar3,uVar1);
      uVar3 = lib_abs_s16_rt(DAT_00e4ae);
      v_tps2_plaus_filt = lib_lerp_u16(v_tps2_plaus_filt,uVar3,c_tps_plaus_filt);
      if (v_tps2_plaus_filt <= c_tps_plaus_filt_lim) goto LAB_0cfedc;
LAB_0cfe88:
      obd_fault_report(0x3d,4);
      uVar2 = (v_flt_status_tmp & 2) >> 1;
      DAT_00fda4 = DAT_00fda4 & 0xdfff | uVar2 << 0xd;
      v_tps_start_flags = v_tps_start_flags & 0xf7ff | uVar2 << 0xb;
      goto LAB_0cfedc;
    }
    if ((DAT_00fda4 & 0x2000) == 0) {
      if ((v_tps_start_flags & 0x200) == 0) goto LAB_0cfe9c;
      if (v_tps_plaus_cnt < c_tps_plaus_cnt) {
        v_tps_plaus_cnt = v_tps_plaus_cnt + 1;
        lib_axis_set_b_u8(0xeda,0x1c,v_thr_angle_tps1 >> 6);
        uVar2 = lib_split2d_u8(0x2eee,0x1d);
        v_tps1_air_model =
             lib_mul_u16_shr8_sat
                       ((uVar2 & 0xff) * (ushort)v_air_baro_ratio_nvm._1_1_,
                        (ushort)v_air_iat_corr_b << 2);
        lib_axis_set_b_u8(0xeda,0x1c,v_thr_angle_tps2 >> 6);
        uVar2 = lib_split2d_u8(0x2eee,0x1d);
        v_tps2_air_model =
             lib_mul_u16_shr8_sat
                       ((uVar2 & 0xff) * (ushort)v_air_baro_ratio_nvm._1_1_,
                        (ushort)v_air_iat_corr_b << 2);
        uVar3 = lib_sub_u16_sat_s16(v_air_charge_sens,v_tps1_air_model);
        DAT_00e4ac = lib_div_s16_u16_rnd(uVar3,uVar1);
        uVar3 = lib_sub_u16_sat_s16(v_air_charge_sens,v_tps2_air_model);
        DAT_00e4ae = lib_div_s16_u16_rnd(uVar3,uVar1);
        v_tps1_plaus_sum = lib_add_sat_s16(v_tps1_plaus_sum,DAT_00e4ac);
        v_tps2_plaus_sum = lib_add_sat_s16(v_tps2_plaus_sum,DAT_00e4ae);
        goto LAB_0cfedc;
      }
      uVar2 = lib_abs_s16_rt(v_tps1_plaus_sum);
      if (c_tps_plaus_sum_lim < uVar2) {
        obd_fault_report(0x3c,4);
        uVar2 = (v_flt_status_tmp & 2) >> 1;
        DAT_00fda4 = DAT_00fda4 & 0xefff | uVar2 << 0xc;
        v_tps_start_flags = v_tps_start_flags & 0xfbff | uVar2 << 10;
      }
      uVar2 = lib_abs_s16_rt(v_tps2_plaus_sum);
      if (c_tps_plaus_sum_lim < uVar2) {
        obd_fault_report(0x3d,4);
        uVar2 = (v_flt_status_tmp & 2) >> 1;
        DAT_00fda4 = DAT_00fda4 & 0xdfff | uVar2 << 0xd;
        v_tps_start_flags = v_tps_start_flags & 0xf7ff | uVar2 << 0xb;
      }
      if (((v_tps_start_flags & 0x400) != 0) || ((v_tps_start_flags & 0x800) != 0)) goto LAB_0cfedc;
      sVar4 = lib_abs_s16_rt(v_tps1_plaus_sum);
      sVar5 = lib_abs_s16_rt(v_tps2_plaus_sum);
      if (sVar4 < sVar5) goto LAB_0cfe88;
    }
    else {
      lib_axis_set_b_u8(0xeda,0x1c,v_thr_angle_tps1 >> 6);
      uVar2 = lib_split2d_u8(0x2eee,0x1d);
      v_tps1_air_model =
           lib_mul_u16_shr8_sat
                     ((uVar2 & 0xff) * (ushort)v_air_baro_ratio_nvm._1_1_,
                      (ushort)v_air_iat_corr_b << 2);
      uVar3 = lib_sub_u16_sat_s16(v_air_charge_sens,v_tps1_air_model);
      DAT_00e4ac = lib_div_s16_u16_rnd(uVar3,uVar1);
      uVar3 = lib_abs_s16_rt(DAT_00e4ac);
      v_tps1_plaus_filt = lib_lerp_u16(v_tps1_plaus_filt,uVar3,c_tps_plaus_filt);
      if (v_tps1_plaus_filt <= c_tps_plaus_filt_lim) goto LAB_0cfedc;
    }
    obd_fault_report(0x3c,4);
    uVar2 = (v_flt_status_tmp & 2) >> 1;
    DAT_00fda4 = DAT_00fda4 & 0xefff | uVar2 << 0xc;
    v_tps_start_flags = v_tps_start_flags & 0xfbff | uVar2 << 10;
  }
LAB_0cfedc:
  uVar2 = v_tps_start_flags & 0xfeff;
  if ((v_tps_start_flags & 0x100) != 0x100) {
    uVar2 = v_tps_start_flags & 0xeeff;
  }
  v_tps_start_flags = uVar2 | ((PSW & 2) >> 1) << 8;
  return;
}


/* ---- disassembly ----
0cfb1e  mov [-r0],r6
0cfb20  jb 0xfd6a.0x4,0x0cfb3e
0cfb24  mov r12,0xd0c4
0cfb28  mov r13,0xd0c2
0cfb2c  calls 0x0a4ea8
0cfb30  movbz r6,0x3d9
0cfb34  shl r6,#0x2
0cfb36  cmp r4,r6
0cfb38  jmpr cc_ULE,0x0cfb3e
0cfb3a  bset 0xfd6a.0x9
0cfb3c  jmpr cc_UC,0x0cfb40
0cfb3e  LAB_0cfb3e: bclr 0xfd6a.0x9
0cfb40  LAB_0cfb40: jb 0xfdbe.0x0,0x0cfb48
0cfb44  jb 0xfda4.0xd,0x0cfb8a
0cfb48  LAB_0cfb48: mov r12,0x82c
0cfb4c  movbz r13,0x405
0cfb50  shl r13,#0x1
0cfb52  calls 0x0a4eb2
0cfb56  cmp r4,0xd0c8
0cfb5a  jmpr cc_ULE,0x0cfb60
0cfb5c  movb RL1,#0x2
0cfb5e  jmpr cc_UC,0x0cfb7a
0cfb60  LAB_0cfb60: movbz r6,0x404
0cfb64  shl r6,#0x2
0cfb66  movbz r12,0x405
0cfb6a  shl r12,#0x1
0cfb6c  add r6,r12
0cfb6e  cmp r6,0xd0c8
0cfb72  jmpr cc_NC,0x0cfb78
0cfb74  movb RL1,#0x1
0cfb76  jmpr cc_UC,0x0cfb7a
0cfb78  LAB_0cfb78: movb RL1,#0x0
0cfb7a  LAB_0cfb7a: mov r12,#0x3d
0cfb7e  mov r6,r1
0cfb80  movbz r13,RL1
0cfb82  calls 0x0b6b68
0cfb86  bmov 0xfda4.0xd,0xfd9c.0x1
0cfb8a  LAB_0cfb8a: jb 0xfdbe.0x0,0x0cfb92
0cfb8e  jb 0xfda4.0xc,0x0cfbd2
0cfb92  LAB_0cfb92: movbz r12,0x403
0cfb96  shl r12,#0x2
0cfb98  movbz r13,0x405
0cfb9c  shl r13,#0x1
0cfb9e  calls 0x0a4eb2
0cfba2  cmp r4,0xd0c6
0cfba6  jmpr cc_ULE,0x0cfbac
0cfba8  movb RL1,#0x2
0cfbaa  jmpr cc_UC,0x0cfbc2
0cfbac  LAB_0cfbac: movbz r6,0x405
0cfbb0  shl r6,#0x1
0cfbb2  add r6,0x82a
0cfbb6  cmp r6,0xd0c6
0cfbba  jmpr cc_NC,0x0cfbc0
0cfbbc  movb RL1,#0x1
0cfbbe  jmpr cc_UC,0x0cfbc2
0cfbc0  LAB_0cfbc0: movb RL1,#0x0
0cfbc2  LAB_0cfbc2: mov r12,#0x3c
0cfbc6  mov r6,r1
0cfbc8  movbz r13,RL1
0cfbca  calls 0x0b6b68
0cfbce  bmov 0xfda4.0xc,0xfd9c.0x1
0cfbd2  LAB_0cfbd2: jnb 0xfdbe.0x0,0x0cfbda
0cfbd6  jmpa cc_UC,0x0cfed8
0cfbda  LAB_0cfbda: jnb 0xfdbe.0x1,0x0cfbe2
0cfbde  jmpa cc_UC,0x0cfed8
0cfbe2  LAB_0cfbe2: jnb 0xfda4.0xc,0x0cfbee
0cfbe6  jnb 0xfda4.0xd,0x0cfbee
0cfbea  jmpa cc_UC,0x0cfedc
0cfbee  LAB_0cfbee: jnb 0xfd9e.0x4,0x0cfbf6
0cfbf2  jmpa cc_UC,0x0cfeaa
0cfbf6  LAB_0cfbf6: jnb 0xfd9e.0x5,0x0cfbfe
0cfbfa  jmpa cc_UC,0x0cfeaa
0cfbfe  LAB_0cfbfe: jb 0xfd56.0x2,0x0cfc0a
0cfc02  jb 0xfd56.0x3,0x0cfc0a
0cfc06  jmpa cc_UC,0x0cfe9c
0cfc0a  LAB_0cfc0a: mov r12,#0xa1b8
0cfc0e  movbz r13,0xcada
0cfc12  calls 0x0a35ae
0cfc16  cmp r4,0xd0c2
0cfc1a  jmpr cc_NC,0x0cfc30
0cfc1c  mov r12,#0xa1b8
0cfc20  movbz r13,0xcada
0cfc24  calls 0x0a35ae
0cfc28  cmp r4,0xd0c4
0cfc2c  jmpa cc_C,0x0cfe9c
0cfc30  LAB_0cfc30: mov r12,#0xa1b0
0cfc34  movbz r13,0xd6df
0cfc38  calls 0x0a349a
0cfc3c  movb RL6,RL4
0cfc3e  mov r12,#0xebb
0cfc42  mov r13,#0x1c
0cfc46  movbz r14,0xcada
0cfc4a  calls 0x0a3002
0cfc4e  jnb 0xfda4.0xc,0x0cfcc4
0cfc52  mov r12,#0xeda
0cfc56  mov r13,#0x1c
0cfc5a  mov r14,0xd0c4
0cfc5e  shr r14,#0x6
0cfc60  calls 0x0a3058
0cfc64  mov r12,#0x2eee
0cfc68  mov r13,#0x1d
0cfc6c  calls 0x0a31d8
0cfc70  movbz r12,RL4
0cfc72  movbz r13,0xe09d
0cfc76  mul r12,r13
0cfc78  mov r12,0xfe0e
0cfc7c  movbz r13,0xca83
0cfc80  shl r13,#0x2
0cfc82  calls 0x0a4b02
0cfc86  mov 0xe4a2,r4
0cfc8a  mov r12,0xd6d2
0cfc8e  mov r13,r4
0cfc90  calls 0x0a4e66
0cfc94  mov r12,r4
0cfc96  movbz r13,RL6
0cfc98  calls 0x0a449e
0cfc9c  mov 0xe4ae,r4
0cfca0  mov r12,r4
0cfca2  calls 0x0dfe46
0cfca6  mov r13,r4
0cfca8  mov r12,0xe4aa
0cfcac  mov r14,0x7e2
0cfcb0  calls 0x0a438a
0cfcb4  mov 0xe4aa,r4
0cfcb8  cmp r4,0x7e6
0cfcbc  jmpa cc_ULE,0x0cfedc
0cfcc0  jmpa cc_UC,0x0cfe88
0cfcc4  LAB_0cfcc4: jnb 0xfda4.0xd,0x0cfd3a
0cfcc8  mov r12,#0xeda
0cfccc  mov r13,#0x1c
0cfcd0  mov r14,0xd0c2
0cfcd4  shr r14,#0x6
0cfcd6  calls 0x0a3058
0cfcda  mov r12,#0x2eee
0cfcde  mov r13,#0x1d
0cfce2  calls 0x0a31d8
0cfce6  movbz r12,RL4
0cfce8  movbz r13,0xe09d
0cfcec  mul r12,r13
0cfcee  mov r12,0xfe0e
0cfcf2  movbz r13,0xca83
0cfcf6  shl r13,#0x2
0cfcf8  calls 0x0a4b02
0cfcfc  mov 0xe4a0,r4
0cfd00  mov r12,0xd6d2
0cfd04  mov r13,r4
0cfd06  calls 0x0a4e66
0cfd0a  mov r12,r4
0cfd0c  movbz r13,RL6
0cfd0e  calls 0x0a449e
0cfd12  mov 0xe4ac,r4
0cfd16  mov r12,r4
0cfd18  calls 0x0dfe46
0cfd1c  mov r13,r4
0cfd1e  mov r12,0xe4a8
0cfd22  mov r14,0x7e2
0cfd26  calls 0x0a438a
0cfd2a  mov 0xe4a8,r4
0cfd2e  cmp r4,0x7e6
0cfd32  jmpa cc_ULE,0x0cfedc
0cfd36  jmpa cc_UC,0x0cfe74
0cfd3a  LAB_0cfd3a: jb 0xfd6a.0x9,0x0cfd42
0cfd3e  jmpa cc_UC,0x0cfe9c
0cfd42  LAB_0cfd42: movb RL1,0xcb6c
0cfd46  cmpb RL1,0x347
0cfd4a  jmpa cc_NC,0x0cfe16
0cfd4e  subb 0xcb6c,0xff1e
0cfd52  mov r12,#0xeda
0cfd56  mov r13,#0x1c
0cfd5a  mov r14,0xd0c2
0cfd5e  shr r14,#0x6
0cfd60  calls 0x0a3058
0cfd64  mov r12,#0x2eee
0cfd68  mov r13,#0x1d
0cfd6c  calls 0x0a31d8
0cfd70  movbz r12,RL4
0cfd72  movbz r13,0xe09d
0cfd76  mul r12,r13
0cfd78  mov r12,0xfe0e
0cfd7c  movbz r13,0xca83
0cfd80  shl r13,#0x2
0cfd82  calls 0x0a4b02
0cfd86  mov 0xe4a0,r4
0cfd8a  mov r12,#0xeda
0cfd8e  mov r13,#0x1c
0cfd92  mov r14,0xd0c4
0cfd96  shr r14,#0x6
0cfd98  calls 0x0a3058
0cfd9c  mov r12,#0x2eee
0cfda0  mov r13,#0x1d
0cfda4  calls 0x0a31d8
0cfda8  movbz r12,RL4
0cfdaa  movbz r13,0xe09d
0cfdae  mul r12,r13
0cfdb0  mov r12,0xfe0e
0cfdb4  movbz r13,0xca83
0cfdb8  shl r13,#0x2
0cfdba  calls 0x0a4b02
0cfdbe  mov 0xe4a2,r4
0cfdc2  mov r12,0xd6d2
0cfdc6  mov r13,0xe4a0
0cfdca  calls 0x0a4e66
0cfdce  mov r12,r4
0cfdd0  movbz r13,RL6
0cfdd2  calls 0x0a449e
0cfdd6  mov 0xe4ac,r4
0cfdda  mov r12,0xd6d2
0cfdde  mov r13,0xe4a2
0cfde2  calls 0x0a4e66
0cfde6  mov r12,r4
0cfde8  movbz r13,RL6
0cfdea  calls 0x0a449e
0cfdee  mov 0xe4ae,r4
0cfdf2  mov r12,0xe4a4
0cfdf6  mov r13,0xe4ac
0cfdfa  calls 0x0a4270
0cfdfe  mov 0xe4a4,r4
0cfe02  mov r12,0xe4a6
0cfe06  mov r13,0xe4ae
0cfe0a  calls 0x0a4270
0cfe0e  mov 0xe4a6,r4
0cfe12  jmpa cc_UC,0x0cfedc
0cfe16  LAB_0cfe16: mov r12,0xe4a4
0cfe1a  calls 0x0dfe46
0cfe1e  cmp r4,0x7e4
0cfe22  jmpr cc_ULE,0x0cfe36
0cfe24  mov r12,#0x3c
0cfe28  mov r13,#0x4
0cfe2a  calls 0x0b6f98
0cfe2e  bmov 0xfda4.0xc,0xfd9c.0x1
0cfe32  bmov 0xfd6a.0xa,0xfda4.0xc
0cfe36  LAB_0cfe36: mov r12,0xe4a6
0cfe3a  calls 0x0dfe46
0cfe3e  cmp r4,0x7e4
0cfe42  jmpr cc_ULE,0x0cfe56
0cfe44  mov r12,#0x3d
0cfe48  mov r13,#0x4
0cfe4a  calls 0x0b6f98
0cfe4e  bmov 0xfda4.0xd,0xfd9c.0x1
0cfe52  bmov 0xfd6a.0xb,0xfda4.0xd
0cfe56  LAB_0cfe56: jb 0xfd6a.0xa,0x0cfedc
0cfe5a  jb 0xfd6a.0xb,0x0cfedc
0cfe5e  mov r12,0xe4a4
0cfe62  calls 0x0dfe46
0cfe66  mov r6,r4
0cfe68  mov r12,0xe4a6
0cfe6c  calls 0x0dfe46
0cfe70  cmp r6,r4
0cfe72  jmpr cc_SLT,0x0cfe88
0cfe74  LAB_0cfe74: mov r12,#0x3c
0cfe78  mov r13,#0x4
0cfe7a  calls 0x0b6f98
0cfe7e  bmov 0xfda4.0xc,0xfd9c.0x1
0cfe82  bmov 0xfd6a.0xa,0xfda4.0xc
0cfe86  jmpr cc_UC,0x0cfedc
0cfe88  LAB_0cfe88: mov r12,#0x3d
0cfe8c  mov r13,#0x4
0cfe8e  calls 0x0b6f98
0cfe92  bmov 0xfda4.0xd,0xfd9c.0x1
0cfe96  bmov 0xfd6a.0xb,0xfda4.0xd
0cfe9a  jmpr cc_UC,0x0cfedc
0cfe9c  LAB_0cfe9c: movb 0xcb6c,0xff1c
0cfea0  mov 0xe4a4,0xff1c
0cfea4  mov 0xe4a6,0xff1c
0cfea8  jmpr cc_UC,0x0cfedc
0cfeaa  LAB_0cfeaa: jnb 0xfda4.0xc,0x0cfebe
0cfeae  mov r12,#0x3d
0cfeb2  mov r13,#0x4
0cfeb4  calls 0x0b6f98
0cfeb8  bmov 0xfda4.0xd,0xfd9c.0x1
0cfebc  jmpr cc_UC,0x0cfed0
0cfebe  LAB_0cfebe: jnb 0xfda4.0xd,0x0cfed4
0cfec2  mov r12,#0x3c
0cfec6  mov r13,#0x4
0cfec8  calls 0x0b6f98
0cfecc  bmov 0xfda4.0xc,0xfd9c.0x1
0cfed0  LAB_0cfed0: bset 0xfd6a.0xc
0cfed2  jmpr cc_UC,0x0cfedc
0cfed4  LAB_0cfed4: bclr 0xfd6a.0xc
0cfed6  jmpr cc_UC,0x0cfedc
0cfed8  LAB_0cfed8: bclr 0xfd6a.0xa
0cfeda  bclr 0xfd6a.0xb
0cfedc  LAB_0cfedc: bcmp 0xfda4.0xc,0xfda4.0xd
0cfee0  bmov 0xfd6a.0x8,0xff10.0x1
0cfee4  jmpr cc_N,0x0cfee8
0cfee6  bclr 0xfd6a.0xc
0cfee8  LAB_0cfee8: mov r6,[r0+]
0cfeea  rets
*/
