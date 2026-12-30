// thr_adapt_sm_5ms @ 0d5212  (3036 bytes)

/* WARNING: Removing unreachable block (ram,0x0d5d22) */
/* WARNING: Removing unreachable block (ram,0x0d5d8e) */
/* WARNING: Removing unreachable block (ram,0x0d5d9a) */
/* WARNING: Removing unreachable block (ram,0x0d5da2) */
/* WARNING: Removing unreachable block (ram,0x0d5da0) */
/* WARNING: Removing unreachable block (ram,0x0d5d96) */
/* WARNING: Removing unreachable block (ram,0x0d5da8) */
/* WARNING: Removing unreachable block (ram,0x0d5dc8) */
/* WARNING: Removing unreachable block (ram,0x0d5a0c) */
/* WARNING: Removing unreachable block (ram,0x0d59b0) */
/* WARNING: Removing unreachable block (ram,0x0d5a88) */
/* WARNING: Removing unreachable block (ram,0x0d5a20) */
/* WARNING: Removing unreachable block (ram,0x0d5a74) */
/* WARNING: Removing unreachable block (ram,0x0d599a) */
/* WARNING: Removing unreachable block (ram,0x0d5d36) */
/* WARNING: Removing unreachable block (ram,0x0d5cc2) */
/* WARNING: Removing unreachable block (ram,0x0d5cae) */
/* 5 ms (task 0x1D 0d27b4) ETC adaptation, mechanical lower-stop & return-spring/limp-home learning
   state machine (0xD300): manages NVM stops 0xE780..0xE78C, reports fault 0x27, invokes dual-TPS
   diag 0d644c */

ushort thr_adapt_sm_5ms(void)

{
  uint uVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  short sVar5;
  ushort uVar6;
  undefined2 uVar7;
  short sVar8;
  undefined2 uVar9;
  
  uVar6 = v_thr_misf_flags;
  if (((uVar6 & 0x20) != 0) && (uVar6 = v_thr_misf_flags, (uVar6 & 0x40) != 0))
  goto switchD_0d56d4_caseD_1;
  uVar6 = v_thr_misf_flags;
  if ((uVar6 & 0x20) == 0) {
    uVar3 = DAT_00d4ee;
    sVar8 = v_tps1_adc;
    uVar6 = sVar8 - (uVar3 & 0x3ff);
    if ((short)uVar6 < 0) {
      uVar6 = -uVar6;
    }
    if ((uVar6 < DAT_0f212a) || (uVar6 = DAT_00fd7a, (uVar6 & 0x20) != 0)) {
      uVar6 = DAT_00fd7a;
      DAT_00fd7a = uVar6 & 0xffdf;
      v_tps1_adc = uVar3 & 0x3ff;
    }
    else {
      uVar6 = DAT_00fd7a;
      DAT_00fd7a = uVar6 | 0x20;
    }
    uVar3 = DAT_00d4ea;
    sVar8 = v_tps2_adc;
    uVar6 = sVar8 - (uVar3 & 0x3ff);
    if ((short)uVar6 < 0) {
      uVar6 = -uVar6;
    }
    if ((uVar6 < DAT_0f212a) || (uVar6 = DAT_00fd7a, (uVar6 & 0x40) != 0)) {
      uVar6 = DAT_00fd7a;
      DAT_00fd7a = uVar6 & 0xffbf;
      v_tps2_adc = uVar3 & 0x3ff;
    }
    else {
      uVar6 = DAT_00fd7a;
      DAT_00fd7a = uVar6 | 0x40;
    }
  }
  else {
    uVar3 = DAT_00d4ee;
    sVar8 = v_tps1_adc;
    uVar6 = sVar8 - (uVar3 & 0x3ff);
    if ((short)uVar6 < 0) {
      uVar6 = -uVar6;
    }
    if ((uVar6 < DAT_0f212c) || (uVar6 = DAT_00fd7a, (uVar6 & 0x20) != 0)) {
      uVar6 = DAT_00fd7a;
      DAT_00fd7a = uVar6 & 0xffdf;
      v_tps1_adc = uVar3 & 0x3ff;
    }
    else {
      uVar6 = DAT_00fd7a;
      DAT_00fd7a = uVar6 | 0x20;
    }
    uVar3 = DAT_00d4ea;
    sVar8 = v_tps2_adc;
    uVar6 = sVar8 - (uVar3 & 0x3ff);
    if ((short)uVar6 < 0) {
      uVar6 = -uVar6;
    }
    if ((uVar6 < DAT_0f212c) || (uVar6 = DAT_00fd7a, (uVar6 & 0x40) != 0)) {
      uVar6 = DAT_00fd7a;
      DAT_00fd7a = uVar6 & 0xffbf;
      v_tps2_adc = uVar3 & 0x3ff;
    }
    else {
      uVar6 = DAT_00fd7a;
      DAT_00fd7a = uVar6 | 0x40;
    }
  }
  uVar7 = v_tps1_adc;
  uVar9 = v_thr_nvm_stop1_lo;
  uVar6 = lib_sub_sat_u16(uVar7,uVar9);
  uVar1 = (uint)c_thr_adc_to_ang_scale * (uint)uVar6 >> 9;
  uVar6 = (ushort)uVar1;
  if (uVar1 == CONCAT12(uVar6 < c_thr_lh_ang_max,c_thr_lh_ang_max) ||
      (short)(uVar1 >> 0x10) == 0 && uVar6 < c_thr_lh_ang_max) {
    DAT_00f6e6 = uVar6;
  }
  else {
    DAT_00f6e6 = c_thr_lh_ang_max;
  }
  uVar9 = v_thr_nvm_stop2_lo;
  uVar7 = v_tps2_adc;
  uVar6 = lib_sub_sat_u16(uVar9,uVar7,uVar1);
  uVar1 = (uint)c_thr_adc_to_ang_scale * (uint)uVar6 >> 9;
  uVar6 = (ushort)uVar1;
  if (uVar1 == CONCAT12(uVar6 < c_thr_lh_ang_max,c_thr_lh_ang_max) ||
      (short)(uVar1 >> 0x10) == 0 && uVar6 < c_thr_lh_ang_max) {
    DAT_00f6e8 = uVar6;
  }
  else {
    DAT_00f6e8 = c_thr_lh_ang_max;
  }
  thr_tps_diag_and_area_5ms(uVar1);
  uVar3 = PSW;
  uVar6 = DAT_00fd78;
  DAT_00fd78 = uVar6 & 0xf7ff | ((uVar3 & 0x40) >> 6) << 0xb;
  uVar6 = DAT_00fd7c;
  if (((uVar6 & 0x400) == 0) &&
     ((uVar6 = DAT_00fd7c, (uVar6 & 0x200) != 0 || (uVar6 = DAT_00fd7c, (uVar6 & 0x10) != 0)))) {
    uVar6 = DAT_00fd7a;
    DAT_00fd7a = uVar6 | 8;
  }
  else {
    uVar6 = DAT_00fd7a;
    DAT_00fd7a = uVar6 & 0xfff7;
  }
  uVar6 = DAT_00fd7c;
  if (((uVar6 & 0x200) == 0) &&
     ((uVar6 = DAT_00fd7c, (uVar6 & 0x400) != 0 || (uVar6 = DAT_00fd7c, (uVar6 & 0x40) != 0)))) {
    uVar6 = DAT_00fd7a;
    DAT_00fd7a = uVar6 | 4;
  }
  else {
    uVar6 = DAT_00fd7a;
    DAT_00fd7a = uVar6 & 0xfffb;
  }
  uVar6 = DAT_00fd7c;
  if ((uVar6 & 0x20) == 0) {
    uVar6 = DAT_00fd7c;
    if (((uVar6 & 0x200) == 0) && (uVar6 = DAT_00fd7c, (uVar6 & 0x400) == 0)) {
      uVar6 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
      uVar6 = PSW;
      if ((uVar6 & 0x40) != 0) goto LAB_0d53d2;
    }
    uVar6 = DAT_00fd7a;
    DAT_00fd7a = uVar6 & 0xfffd;
  }
  else {
LAB_0d53d2:
    uVar6 = DAT_00fd7a;
    DAT_00fd7a = uVar6 | 2;
  }
  uVar6 = DAT_00fd7c;
  if (((((uVar6 & 0x200) == 0) || (uVar6 = DAT_00fd7c, (uVar6 & 0x400) == 0)) &&
      ((uVar6 = DAT_00fd7c, (uVar6 & 0x10) == 0 || (uVar6 = DAT_00fd7c, (uVar6 & 0x400) == 0)))) &&
     ((uVar6 = DAT_00fd7c, (uVar6 & 0x40) == 0 || (uVar6 = DAT_00fd7c, (uVar6 & 0x200) == 0)))) {
    uVar6 = DAT_00fd7a;
    DAT_00fd7a = uVar6 & 0xfffe;
  }
  else {
    uVar6 = DAT_00fd7a;
    DAT_00fd7a = uVar6 | 1;
  }
  uVar3 = DAT_00fd7c;
  uVar6 = DAT_00fd7a;
  DAT_00fd7a = uVar6 & 0xffef | ((uVar3 & 0x80) >> 7) << 4;
  uVar6 = DAT_00fd7a;
  if ((uVar6 & 0x800) == 0) {
    uVar6 = v_mon_flags_fd52;
    if (((uVar6 & 8) == 0) &&
       (((uVar6 = DAT_00fd7c, (uVar6 & 0x800) == 0 || (uVar6 = DAT_00fd7c, (uVar6 & 0x1000) == 0))
        && (uVar6 = DAT_00fd7e, (uVar6 & 1) == 0)))) {
      uVar6 = DAT_00fd7a;
      if ((uVar6 & 1) == 0) {
        uVar6 = DAT_00fd7a;
        if ((uVar6 & 4) == 0) {
          uVar6 = DAT_00fd7a;
          if ((uVar6 & 8) == 0) {
            uVar6 = DAT_00fd7a;
            if ((uVar6 & 2) == 0) {
              uVar6 = DAT_00fd7c;
              if ((uVar6 & 0x100) == 0) {
                uVar7 = DAT_00f6e6;
                DAT_00f6ea = uVar7;
              }
              else {
                uVar7 = DAT_00f6e6;
                DAT_00f6ea = uVar7;
              }
            }
            else {
              uVar6 = DAT_00f6e6;
              uVar3 = DAT_00f6e8;
              uVar2 = DAT_00f6e8;
              if (uVar6 == uVar2 || uVar6 < uVar3) {
                uVar7 = DAT_00f6e8;
              }
              else {
                uVar7 = DAT_00f6e6;
              }
              DAT_00f6ea = uVar7;
            }
          }
          else {
            uVar7 = DAT_00f6e8;
            DAT_00f6ea = uVar7;
          }
        }
        else {
          uVar7 = DAT_00f6e6;
          DAT_00f6ea = uVar7;
        }
      }
    }
    else {
      DAT_00f6ea = c_thr_lh_ang_fallback;
    }
  }
  else {
    uVar7 = DAT_00f6e6;
    DAT_00f6ea = uVar7;
  }
  uVar6 = DAT_00fd7a;
  if ((uVar6 & 0x80) == 0) {
    uVar6 = DAT_00f6ea;
    DAT_00f6e0 = uVar6;
    DAT_00f6e4 = uVar6 >> 2;
    uVar6 = DAT_00f6ea;
    DAT_00f6e2 = uVar6 >> 2;
  }
  else {
    uVar6 = DAT_00f6ea;
    DAT_00f6e0 = uVar6;
    uVar3 = DAT_00fd7a;
    DAT_00fd7a = uVar3 & 0xff7f;
    DAT_00f6e4 = uVar6 >> 2;
    DAT_00f6e2 = uVar6 >> 2;
  }
  uVar7 = DAT_00f6e0;
  DAT_00f3fb = (undefined1)((ushort)uVar7 >> 8);
  bVar4 = v_ubatt;
  if (((((DAT_0f2158 < bVar4) && (bVar4 = v_ect, DAT_0f1f5c <= bVar4)) &&
       ((bVar4 = v_ect, bVar4 <= DAT_0f1f4c &&
        ((bVar4 = v_iat, DAT_0f2013 <= bVar4 && (uVar6 = v_mon_state_flags, (uVar6 & 0x80) == 0)))))
       ) && ((uVar6 = v_thr_misf_flags, (uVar6 & 0x200) == 0 &&
             (((((uVar6 = DAT_00fd7c, (uVar6 & 0x800) == 0 &&
                 (uVar6 = DAT_00fd7c, (uVar6 & 0x1000) == 0)) &&
                (uVar6 = DAT_00fd7c, (uVar6 & 0x8000) == 0)) &&
               ((uVar6 = DAT_00fd7e, (uVar6 & 1) == 0 && (uVar6 = DAT_00fd20, (uVar6 & 2) == 0))))
              && (uVar6 = DAT_00fd20, (uVar6 & 1) == 0)))))) &&
     (((uVar6 = DAT_00fd94, (uVar6 & 1) == 0 || (uVar6 = DAT_00fd78, (uVar6 & 0x8000) != 0)) ||
      ((uVar6 = DAT_00fd78, (uVar6 & 0x200) != 0 && (DAT_0f2295 != '\0')))))) {
    uVar6 = PSW;
    PSW = uVar6 | 0x40;
  }
  else {
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf;
  }
  uVar3 = PSW;
  uVar6 = DAT_00fd7a;
  DAT_00fd7a = uVar6 & 0xfbff | ((uVar3 & 0x40) >> 6) << 10;
  uVar6 = v_eng_state_flags;
  if (((uVar6 & 0x100) == 0) && (uVar6 = v_eng_state_flags, (uVar6 & 0x200) == 0)) {
    uVar6 = DAT_00fd78;
    DAT_00fd78 = uVar6 & 0xbfff;
    uVar6 = DAT_00fdf8;
    DAT_00fdf8 = uVar6 & 0xffdf;
  }
  sVar8 = DAT_00d2fe;
  if (sVar8 == 0) {
    uVar6 = DAT_00fd7a;
    if ((uVar6 & 0x2000) == 0) {
      uVar6 = DAT_00fd7a;
      if ((uVar6 & 0x400) != 0) {
        uVar6 = DAT_00fd78;
        if (((((uVar6 & 0x4000) == 0) && (uVar6 = DAT_00fdf8, (uVar6 & 0x20) == 0)) ||
            (uVar6 = v_mon_wdm_flags, (uVar6 & 4) != 0)) ||
           ((uVar6 = v_mon_wdm_flags, (uVar6 & 0x10) != 0 ||
            (uVar6 = DAT_00fdaa, (uVar6 & 0x4000) == 0)))) {
          uVar6 = PSW;
          if ((uVar6 & 2) != 0) {
            DAT_00d2fe = 3;
            uVar6 = DAT_00fd78;
            DAT_00fd78 = uVar6 | 0x1000;
            io_thr_pwm_init();
            uVar6 = PWMCON0;
            PWMCON0 = uVar6 | 0x100;
            uVar6 = DAT_00fd7a;
            DAT_00fd7a = uVar6 | 0x200;
            DAT_00d2fc = 0;
            uVar6 = DAT_00fd7a;
            if ((uVar6 & 0x100) == 0) {
              nvm_lock_dispatch(0);
              uVar6 = DAT_00fd7a;
              DAT_00fd7a = uVar6 | 0x100;
            }
          }
        }
        else {
          DAT_00d2fe = 2;
          uVar6 = DAT_00fd78;
          DAT_00fd78 = uVar6 | 0x1000;
          uVar6 = DAT_00fd78;
          DAT_00fd78 = uVar6 | 0x40;
          uVar6 = DAT_00fd7a;
          DAT_00fd7a = uVar6 | 0x200;
          DAT_00d2fc = 0;
        }
      }
    }
    else {
      uVar6 = v_mon_wdm_flags;
      if (((uVar6 & 4) == 0) && (uVar6 = v_mon_wdm_flags, (uVar6 & 0x10) == 0)) {
        DAT_00d2fe = 1;
        uVar6 = DAT_00fd7a;
        DAT_00fd7a = uVar6 | 0x200;
        uVar6 = DAT_00fdaa;
        if ((uVar6 & 0x4000) != 0) {
          uVar6 = DAT_00fd78;
          DAT_00fd78 = uVar6 | 0x40;
        }
        uVar7 = v_thr_nvm_lh1;
        uVar9 = v_thr_nvm_lh2;
        thr_stop_settle_init(uVar7,uVar9);
      }
    }
  }
  else if (sVar8 == 1) {
    thr_stop_settle_check();
    uVar6 = PSW;
    if ((uVar6 & 0x40) == 0) {
      uVar6 = DAT_00fd7a;
      DAT_00fd7a = uVar6 & 0xdfff;
      DAT_00d2fe = 0;
      uVar6 = DAT_00fd78;
      DAT_00fd78 = uVar6 & 0xfdff;
      uVar6 = DAT_00fd7a;
      DAT_00fd7a = uVar6 & 0xfdff;
      uVar6 = DAT_00fd78;
      DAT_00fd78 = uVar6 & 0xffbf;
      uVar6 = DAT_00fd7a;
      if ((uVar6 & 0x4000) == 0) {
        uVar6 = DAT_00fd78;
        DAT_00fd78 = uVar6 | 0x4000;
      }
    }
    else {
      uVar6 = DAT_00fdaa;
      if ((uVar6 & 0x4000) != 0) {
        uVar6 = DAT_00fd78;
        DAT_00fd78 = uVar6 | 0x40;
      }
    }
  }
  else if (sVar8 == 2) {
    uVar6 = DAT_00fd7a;
    if ((((uVar6 & 0x400) == 0) || (uVar6 = DAT_00fd9e, (uVar6 & 4) != 0)) ||
       ((uVar6 = v_eng_state_flags, (uVar6 & 0x100) == 0 &&
        (uVar6 = v_eng_state_flags, (uVar6 & 0x200) == 0)))) {
      DAT_00d2fe = 0;
      thr_adapt_rollback();
      thr_adapt_finish_cleanup();
      uVar6 = DAT_00fd78;
      DAT_00fd78 = uVar6 & 0xefff;
    }
    else {
      uVar6 = DAT_00fd78;
      if (((uVar6 & 0x4000) == 0) && (uVar6 = DAT_00fdf8, (uVar6 & 0x20) == 0)) {
        uVar6 = DAT_00fd78;
        if ((uVar6 & 0x8000) == 0) {
          DAT_00d2fe = 0;
          thr_adapt_finish_cleanup();
          uVar6 = DAT_00fd78;
          DAT_00fd78 = uVar6 & 0xefff;
        }
        else {
          DAT_00d2fe = 0;
          thr_adapt_rollback();
          thr_adapt_finish_cleanup();
          uVar6 = DAT_00fd78;
          DAT_00fd78 = uVar6 & 0xefff;
        }
      }
    }
  }
  else if (sVar8 == 3) {
    uVar6 = DAT_00fd7a;
    if (((uVar6 & 0x400) == 0) || (uVar6 = DAT_00fdaa, (uVar6 & 0x4000) != 0)) {
      DAT_00d2fe = 0;
      thr_adapt_rollback();
      thr_adapt_finish_cleanup();
      uVar6 = DAT_00fd78;
      DAT_00fd78 = uVar6 & 0xefff;
    }
    else {
      uVar6 = DAT_00fd7a;
      if ((uVar6 & 0x800) == 0) {
        uVar6 = DAT_00fd78;
        if ((uVar6 & 0x8000) == 0) {
          DAT_00d2fe = 0;
          thr_adapt_finish_cleanup();
          uVar6 = DAT_00fd78;
          DAT_00fd78 = uVar6 & 0xefff;
        }
        else {
          DAT_00d2fe = 0;
          thr_adapt_rollback();
          thr_adapt_finish_cleanup();
          uVar6 = DAT_00fd78;
          DAT_00fd78 = uVar6 & 0xefff;
        }
      }
    }
  }
  else {
    DAT_00d2fe = 0;
  }
  uVar6 = DAT_00fd7c;
  if ((((uVar6 & 8) != 0) && (uVar6 = DAT_00fd78, (uVar6 & 0x40) == 0)) &&
     (uVar6 = v_crk_sync_flags, (uVar6 & 0x100) != 0)) {
    uVar6 = v_cam_crk_flags;
    v_cam_crk_flags = uVar6 | 0x80;
    uVar6 = DAT_00fd78;
    DAT_00fd78 = uVar6 | 0x2000;
  }
  uVar6 = DAT_00fd78;
  uVar3 = DAT_00fd7c;
  DAT_00fd7c = uVar3 & 0xfff7 | ((uVar6 & 0x40) >> 6) << 3;
  uVar6 = DAT_00fd78;
  if ((uVar6 & 0x1000) != 0) {
    uVar7 = DAT_00d2fc;
    switch(uVar7) {
    case 0:
      thr_limphome_learn_init();
      DAT_00d2fc = 2;
      break;
    case 1:
      break;
    case 2:
      thr_limphome_learn_step();
      uVar6 = PSW;
      if ((uVar6 & 0x40) == 0) {
        uVar6 = DAT_00fd7a;
        if ((uVar6 & 0x8000) == 0) {
          DAT_00d2fc = 10;
        }
        else {
          sVar5 = DAT_00e4c0;
          sVar8 = v_tps1_adc;
          DAT_00e4c8 = (ushort)(sVar5 + sVar8) >> 1;
          sVar5 = DAT_00e4c2;
          sVar8 = v_tps2_adc;
          DAT_00e4ca = (ushort)(sVar5 + sVar8) >> 1;
          uVar7 = v_thr_nvm_lh_ang;
          DAT_00f6f2 = uVar7;
          uVar6 = DAT_00fd7c;
          DAT_00fd7c = uVar6 | 1;
          thr_limphome_angle_calc();
          uVar7 = DAT_00f6e0;
          DAT_00d2fa = uVar7;
          uVar6 = DAT_00fd78;
          DAT_00fd78 = uVar6 & 0xfdff;
          DAT_00d2fc = 3;
        }
      }
      break;
    case 3:
      uVar6 = DAT_00d2fa;
      if (uVar6 < DAT_0f2074) {
        uVar7 = DAT_00d2fa;
        uVar7 = lib_add_sat_u16(uVar7,DAT_0f2078);
        DAT_00d2fa = uVar7;
      }
      else {
        DAT_00d2fa = DAT_0f2074;
        DAT_00d2fc = 4;
        uVar7 = lib_add_sat_u16(DAT_0f2074,DAT_0f2076);
        DAT_00d30a = uVar7;
        uVar7 = lib_sub_sat_u16(DAT_0f2074,DAT_0f2076);
        DAT_00d30c = uVar7;
        DAT_00f403 = DAT_0f1e9e;
      }
      break;
    case 4:
      if (DAT_00f403 == '\0') {
        DAT_00d2fc = 10;
      }
      else {
        DAT_00f403 = DAT_00f403 + -1;
        uVar3 = DAT_00f6e0;
        uVar6 = DAT_00d30c;
        if (uVar6 <= uVar3) {
          uVar6 = DAT_00d30a;
          uVar2 = DAT_00d30a;
          if (uVar3 == uVar2 || uVar3 < uVar6) {
            uVar7 = DAT_00e4c8;
            uVar9 = DAT_00e4ca;
            thr_stop_settle_init(uVar7,uVar9);
            DAT_00d2fc = 5;
          }
        }
      }
      break;
    case 5:
      thr_stop_settle_check();
      uVar6 = PSW;
      if ((uVar6 & 0x40) == 0) {
        uVar6 = DAT_00fd78;
        DAT_00fd78 = uVar6 & 0xfdff;
        uVar6 = DAT_00fd7a;
        if ((uVar6 & 0x4000) == 0) {
          DAT_00d2fc = 10;
        }
        else {
          DAT_00d2fc = 6;
          uVar7 = DAT_00f6e0;
          DAT_00d2fa = uVar7;
        }
      }
      break;
    case 6:
      sVar8 = DAT_00d2fa;
      if (sVar8 == 0) {
        DAT_00d30a = DAT_0f2122;
        DAT_00d30c = 0;
        DAT_00d30e = 0x3ff;
        DAT_00d310 = DAT_0f2124;
        uVar7 = v_tps1_adc;
        DAT_00e4c0 = uVar7;
        DAT_00d306 = uVar7;
        DAT_00d302 = uVar7;
        uVar7 = v_tps2_adc;
        DAT_00e4c2 = uVar7;
        DAT_00d308 = uVar7;
        DAT_00d304 = uVar7;
        DAT_00f404 = DAT_0f1efe;
        DAT_00f403 = DAT_0f1e9c;
        DAT_00d2fc = 7;
      }
      else {
        uVar7 = DAT_00d2fa;
        uVar7 = lib_sub_sat_u16(uVar7,DAT_0f2064);
        DAT_00d2fa = uVar7;
      }
      break;
    case 7:
      thr_limphome_learn_step();
      uVar6 = PSW;
      if ((uVar6 & 0x40) == 0) {
        uVar6 = DAT_00fd7a;
        if ((uVar6 & 0x8000) == 0) {
          DAT_00d2fc = 10;
        }
        else {
          sVar5 = DAT_00e4c0;
          sVar8 = v_tps1_adc;
          DAT_00e4c4 = (ushort)(sVar5 + sVar8) >> 1;
          sVar5 = DAT_00e4c2;
          sVar8 = v_tps2_adc;
          DAT_00e4c6 = (ushort)(sVar5 + sVar8) >> 1;
          uVar7 = v_thr_nvm_lh_ang;
          DAT_00d2fa = uVar7;
          DAT_00f407 = DAT_0f22ea;
          DAT_00d2fc = 8;
        }
      }
      break;
    case 8:
      if (DAT_00f407 == '\0') {
        uVar7 = DAT_00e4c8;
        uVar9 = DAT_00e4ca;
        thr_stop_settle_init(uVar7,uVar9);
        DAT_00d2fc = 9;
      }
      else {
        DAT_00f407 = DAT_00f407 + -1;
      }
      break;
    case 9:
      thr_stop_settle_check();
      uVar6 = PSW;
      if ((uVar6 & 0x40) == 0) {
        uVar6 = DAT_00fd78;
        DAT_00fd78 = uVar6 & 0xfdff;
        uVar6 = DAT_00fd7a;
        if ((uVar6 & 0x4000) == 0) {
          DAT_00d2fc = 10;
        }
        else {
          uVar6 = DAT_00fd7a;
          DAT_00fd7a = uVar6 & 0xf7ff;
          uVar6 = DAT_00fd78;
          DAT_00fd78 = uVar6 & 0xbfff;
          uVar6 = DAT_00fdf8;
          DAT_00fdf8 = uVar6 & 0xffdf;
          uVar7 = DAT_00e4c8;
          sys_ram_csum_write_u16(0xe788,uVar7);
          uVar7 = DAT_00e4ca;
          sys_ram_csum_write_u16(0xe78a,uVar7);
          uVar7 = DAT_00e4c4;
          sys_ram_csum_write_u16(0xe784,uVar7);
          uVar7 = DAT_00e4c6;
          sys_ram_csum_write_u16(0xe786,uVar7);
          sVar8 = DAT_00e784;
          uVar6 = sVar8 + DAT_0f2128;
          if (0x3ff < uVar6) {
            uVar6 = 0x3ff;
          }
          uVar3 = DAT_00e786;
          if (uVar3 < DAT_0f2128) {
            sVar8 = 0;
          }
          else {
            sVar8 = DAT_00e786;
            sVar8 = sVar8 - DAT_0f2128;
          }
          sys_ram_csum_write_u16(0xe780,uVar6);
          sys_ram_csum_write_u16(0xe782,sVar8);
          uVar6 = DAT_00fd7c;
          DAT_00fd7c = uVar6 & 0xfffd;
          DAT_00d2fc = 1;
          thr_limphome_angle_calc();
          uVar6 = DAT_00fd7c;
          DAT_00fd7c = uVar6 & 0xfffe;
          *(ushort *)((uint3)((ushort)PTR_DAT_0924a2 & 0x3fff) + 0xf0000) =
               *(ushort *)((uint3)((ushort)PTR_DAT_0924a2 & 0x3fff) + 0xf0000) & 0xffef | 0x10;
          if ((*(ushort *)((uint3)((ushort)PTR_DAT_0924a2 & 0x3fff) + 0xf0000) & 0x200) == 0) {
            obd_fault_report_deb(0x27,0x10,DAT_0f1736,DAT_0f178c,DAT_0f1705);
          }
          uVar6 = PSW;
          uVar3 = PSW;
          PSW = uVar3 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
          uVar3 = PSW;
          uVar6 = DAT_00fd78;
          DAT_00fd78 = uVar6 & 0x7fff | ((uVar3 & 0x40) >> 6) << 0xf;
        }
      }
      break;
    case 10:
      uVar6 = DAT_00fd78;
      if ((uVar6 & 0x4000) == 0) {
        *(ushort *)((uint3)((ushort)PTR_DAT_0924a2 & 0x3fff) + 0xf0000) =
             *(ushort *)((uint3)((ushort)PTR_DAT_0924a2 & 0x3fff) + 0xf0000) & 0xffef | 0x10;
        obd_fault_report_deb(0x27,0x11,DAT_0f1736,DAT_0f178c,DAT_0f1705);
        uVar6 = PSW;
        uVar3 = PSW;
        PSW = uVar3 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
        uVar3 = PSW;
        uVar6 = DAT_00fd78;
        DAT_00fd78 = uVar6 & 0x7fff | ((uVar3 & 0x40) >> 6) << 0xf;
      }
      else {
        *(ushort *)((uint3)((ushort)PTR_DAT_0924a2 & 0x3fff) + 0xf0000) =
             *(ushort *)((uint3)((ushort)PTR_DAT_0924a2 & 0x3fff) + 0xf0000) & 0xffef | 0x10;
        obd_fault_report_deb(0x27,0x11,DAT_0f178c,DAT_0f178c,DAT_0f178c);
        uVar6 = PSW;
        uVar3 = PSW;
        PSW = uVar3 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
        uVar3 = PSW;
        uVar6 = DAT_00fd78;
        DAT_00fd78 = uVar6 & 0x7fff | ((uVar3 & 0x40) >> 6) << 0xf;
      }
      uVar6 = DAT_00fd78;
      if ((uVar6 & 0x8000) == 0) {
        DAT_00d2fc = 0;
      }
      else {
        uVar6 = DAT_00fd78;
        DAT_00fd78 = uVar6 & 0xefff;
        uVar6 = DAT_00fd7a;
        DAT_00fd7a = uVar6 & 0xf7ff;
        uVar6 = DAT_00fd78;
        DAT_00fd78 = uVar6 & 0xbfff;
        uVar6 = DAT_00fdf8;
        DAT_00fdf8 = uVar6 & 0xffdf;
      }
      break;
    default:
      DAT_00d2fc = 1;
      thr_adapt_finish_cleanup();
      thr_adapt_rollback();
    }
  }
switchD_0d56d4_caseD_1:
  DAT_00f408 = DAT_00f408 + 1;
  uVar6 = (ushort)DAT_00f408;
  if (DAT_00f408 == 10) {
    DAT_00f408 = 0;
    uVar3 = DAT_00fd7c;
    DAT_00fd7c = uVar3 | 4;
  }
  else {
    uVar3 = DAT_00fd7c;
    DAT_00fd7c = uVar3 & 0xfffb;
  }
  uVar3 = DAT_00fd78;
  if (((uVar3 & 0x1000) == 0) && (uVar3 = DAT_00fd7c, (uVar3 & 4) != 0)) {
    uVar7 = DAT_00f6ec;
    uVar7 = lib_sub_sat_u16(uVar7,1);
    DAT_00f6ec = uVar7;
    uVar6 = DAT_00fd78;
    if (((uVar6 & 0x200) == 0) && (uVar6 = DAT_00fd78, (uVar6 & 0x800) == 0)) {
      uVar6 = v_thr_misf_flags;
      if ((((uVar6 & 8) == 0) && (bVar4 = v_ect, DAT_0f22eb < bVar4)) &&
         (uVar6 = v_thr_sp_final, uVar6 < DAT_0f22ee)) {
        uVar6 = v_thr_misf_flags;
        if (((uVar6 & 0x10) == 0) || (uVar6 = v_tps1_adc, DAT_0f2122 <= uVar6)) {
          sVar8 = v_thr_adapt_state;
          if ((sVar8 == 2) &&
             ((-1 < DAT_0f22f0 &&
              (DAT_00f3fe = lib_sub_s8_u8_sat_s8((short)DAT_00f3fe,(short)DAT_0f22f0 >> 2),
              DAT_00f3fe <= DAT_0f22f2)))) {
            DAT_00f3fe = DAT_0f22f2;
          }
          DAT_00f3fd = lib_sub_sat_u8(DAT_00f3fd,1);
          sVar8 = DAT_00f6ec;
          if ((sVar8 == 0) && (sVar8 = v_thr_adapt_state, sVar8 == 1)) {
            v_thr_adapt_state = 2;
          }
        }
        else if (DAT_00f3fd < DAT_0f22e6) {
          DAT_00f3fd = lib_add_sat_u8(DAT_00f3fd,1);
          sVar8 = v_thr_adapt_state;
          if (sVar8 == 2) {
            v_thr_adapt_state = 1;
          }
        }
        else {
          v_thr_adapt_state = 1;
          DAT_00f6ec = DAT_0f22e8;
          DAT_00f3fe = lib_add_sat_s8((short)DAT_00f3fe,(short)DAT_0f22f0);
          if (DAT_0f22f1 <= DAT_00f3fe) {
            DAT_00f3fe = DAT_0f22f1;
          }
        }
      }
    }
    else {
      DAT_00f3fe = '\0';
      DAT_00f3fd = 0;
      v_thr_adapt_state = 2;
    }
    sVar8 = DAT_00e784;
    sVar8 = lib_add_sat_s16(sVar8 + DAT_0f2128,(short)DAT_00f3fe >> 2);
    if (sVar8 < 1) {
      sVar8 = 0;
    }
    else if (0x3ff < sVar8) {
      sVar8 = 0x3ff;
    }
    sys_ram_csum_write_u16(0xe780,sVar8);
    uVar9 = lib_add_sat_s16(DAT_0f2128,(short)DAT_00f3fe >> 2);
    uVar7 = DAT_00e786;
    sVar8 = lib_sub_sat_s16(uVar7,uVar9);
    if (sVar8 < 1) {
      sVar8 = 0;
    }
    else if (0x3ff < sVar8) {
      sVar8 = 0x3ff;
    }
    sys_ram_csum_write_u16(0xe782,sVar8);
    uVar6 = DAT_00fd78;
    if (((uVar6 & 0x4000) == 0) || (uVar6 = DAT_00fd7a, (uVar6 & 0x400) != 0)) {
      uVar6 = DAT_00fd78;
      if ((uVar6 & 0x8000) == 0) {
        *(ushort *)((uint3)((ushort)PTR_DAT_0924a2 & 0x3fff) + 0xf0000) =
             *(ushort *)((uint3)((ushort)PTR_DAT_0924a2 & 0x3fff) + 0xf0000) & 0xffef;
        uVar6 = *(ushort *)((uint3)((ushort)PTR_DAT_0924a2 & 0x3fff) + 0xf0000) >> 8 & 1;
        uVar7 = PSW;
        uVar3 = PSW;
        uVar2 = PSW;
        PSW = uVar2 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
        uVar7 = DAT_00fd78;
        uVar2 = PSW;
        uVar3 = DAT_00fd78;
        DAT_00fd78 = uVar3 & 0x7fff | ((uVar2 & 0x40) >> 6) << 0xf;
      }
      else {
        *(ushort *)((uint3)((ushort)PTR_DAT_0924a2 & 0x3fff) + 0xf0000) =
             *(ushort *)((uint3)((ushort)PTR_DAT_0924a2 & 0x3fff) + 0xf0000) & 0xffef | 0x10;
        obd_fault_report_deb(0x27,0x11,DAT_0f178c,DAT_0f178c,DAT_0f178c);
        uVar6 = PSW;
        uVar6 = (ushort)(char)((uVar6 & 0x40) >> 6);
        uVar7 = PSW;
        uVar3 = PSW;
        uVar2 = PSW;
        PSW = uVar2 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
        uVar7 = DAT_00fd78;
        uVar2 = PSW;
        uVar3 = DAT_00fd78;
        DAT_00fd78 = uVar3 & 0x7fff | ((uVar2 & 0x40) >> 6) << 0xf;
      }
    }
    else {
      *(ushort *)((uint3)((ushort)PTR_DAT_0924a2 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)((ushort)PTR_DAT_0924a2 & 0x3fff) + 0xf0000) & 0xffef | 0x10;
      obd_fault_report_deb(0x27,0x11,DAT_0f178c,DAT_0f178c,DAT_0f178c);
      uVar6 = PSW;
      uVar6 = (ushort)(char)((uVar6 & 0x40) >> 6);
      uVar7 = PSW;
      uVar3 = PSW;
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
      uVar7 = DAT_00fd78;
      uVar2 = PSW;
      uVar3 = DAT_00fd78;
      DAT_00fd78 = uVar3 & 0x7fff | ((uVar2 & 0x40) >> 6) << 0xf;
      uVar3 = DAT_00fd78;
      DAT_00fd78 = uVar3 & 0xbfff;
    }
  }
  return uVar6;
}


/* ---- disassembly ----
0d5212  mov [-r0],r9
0d5214  mov [-r0],r8
0d5216  mov [-r0],r7
0d5218  mov [-r0],r6
0d521a  sub r0,#0x6
0d521c  jnb 0xfd0e.0x5,0x0d5228
0d5220  jnb 0xfd0e.0x6,0x0d5228
0d5224  jmpa cc_UC,0x0d5aec
0d5228  LAB_0d5228: jnb 0xfd0e.0x5,0x0d5292
0d522c  mov r9,0xd4ee
0d5230  and r9,#0x3ff
0d5234  mov r8,0xd2f6
0d5238  sub r8,r9
0d523a  mov r4,r8
0d523c  cmp r4,#0x0
0d523e  jmpr cc_SGE,0x0d5248
0d5240  jmpr cc_UC,0x0d5242
0d5242  LAB_0d5242: mov r4,r8
0d5244  neg r4
0d5246  jmpr cc_UC,0x0d524a
0d5248  LAB_0d5248: mov r4,r8
0d524a  LAB_0d524a: cmp r4,0x212c
0d524e  jmpr cc_C,0x0d5254
0d5250  jnb 0xfd7a.0x5,0x0d525c
0d5254  LAB_0d5254: bclr 0xfd7a.0x5
0d5256  mov 0xd2f6,r9
0d525a  jmpr cc_UC,0x0d525e
0d525c  LAB_0d525c: bset 0xfd7a.0x5
0d525e  LAB_0d525e: mov r8,0xd4ea
0d5262  and r8,#0x3ff
0d5266  mov r9,0xd2f8
0d526a  sub r9,r8
0d526c  mov r4,r9
0d526e  cmp r4,#0x0
0d5270  jmpr cc_SGE,0x0d527a
0d5272  jmpr cc_UC,0x0d5274
0d5274  LAB_0d5274: mov r4,r9
0d5276  neg r4
0d5278  jmpr cc_UC,0x0d527c
0d527a  LAB_0d527a: mov r4,r9
0d527c  LAB_0d527c: cmp r4,0x212c
0d5280  jmpr cc_C,0x0d5286
0d5282  jnb 0xfd7a.0x6,0x0d528e
0d5286  LAB_0d5286: bclr 0xfd7a.0x6
0d5288  mov 0xd2f8,r8
0d528c  jmpr cc_UC,0x0d52f6
0d528e  LAB_0d528e: bset 0xfd7a.0x6
0d5290  jmpr cc_UC,0x0d52f6
0d5292  LAB_0d5292: mov r9,0xd4ee
0d5296  and r9,#0x3ff
0d529a  mov r8,0xd2f6
0d529e  sub r8,r9
0d52a0  mov r4,r8
0d52a2  cmp r4,#0x0
0d52a4  jmpr cc_SGE,0x0d52ae
0d52a6  jmpr cc_UC,0x0d52a8
0d52a8  LAB_0d52a8: mov r4,r8
0d52aa  neg r4
0d52ac  jmpr cc_UC,0x0d52b0
0d52ae  LAB_0d52ae: mov r4,r8
0d52b0  LAB_0d52b0: cmp r4,0x212a
0d52b4  jmpr cc_C,0x0d52ba
0d52b6  jnb 0xfd7a.0x5,0x0d52c2
0d52ba  LAB_0d52ba: bclr 0xfd7a.0x5
0d52bc  mov 0xd2f6,r9
0d52c0  jmpr cc_UC,0x0d52c4
0d52c2  LAB_0d52c2: bset 0xfd7a.0x5
0d52c4  LAB_0d52c4: mov r8,0xd4ea
0d52c8  and r8,#0x3ff
0d52cc  mov r9,0xd2f8
0d52d0  sub r9,r8
0d52d2  mov r4,r9
0d52d4  cmp r4,#0x0
0d52d6  jmpr cc_SGE,0x0d52e0
0d52d8  jmpr cc_UC,0x0d52da
0d52da  LAB_0d52da: mov r4,r9
0d52dc  neg r4
0d52de  jmpr cc_UC,0x0d52e2
0d52e0  LAB_0d52e0: mov r4,r9
0d52e2  LAB_0d52e2: cmp r4,0x212a
0d52e6  jmpr cc_C,0x0d52ec
0d52e8  jnb 0xfd7a.0x6,0x0d52f4
0d52ec  LAB_0d52ec: bclr 0xfd7a.0x6
0d52ee  mov 0xd2f8,r8
0d52f2  jmpr cc_UC,0x0d52f6
0d52f4  LAB_0d52f4: bset 0xfd7a.0x6
0d52f6  LAB_0d52f6: mov r12,0xd2f6
0d52fa  mov r13,0xe780
0d52fe  calls 0x09909e
0d5302  mov r9,r4
0d5304  mov r4,0x2060
0d5308  mulu r4,r9
0d530a  mov r5,0xfe0c
0d530e  mov r4,0xfe0e
0d5312  mov r2,r5
0d5314  shr r4,#0x9
0d5316  shr r5,#0x9
0d5318  shl r2,#0x7
0d531a  or r4,r2
0d531c  mov [r0+#0x2],r4
0d5320  mov [r0+#0x4],r5
0d5324  mov r10,0x2058
0d5328  mov r11,#0x0
0d532a  sub r4,r10
0d532c  subc r5,r11
0d532e  jmpr cc_ULE,0x0d5336
0d5330  mov 0xf6e6,r10
0d5334  jmpr cc_UC,0x0d533e
0d5336  LAB_0d5336: mov r4,[r0+#0x2]
0d533a  mov 0xf6e6,r4
0d533e  LAB_0d533e: mov r12,0xe782
0d5342  mov r13,0xd2f8
0d5346  calls 0x09909e
0d534a  mov r9,r4
0d534c  mov r4,0x2060
0d5350  mulu r4,r9
0d5352  mov r5,0xfe0c
0d5356  mov r4,0xfe0e
0d535a  mov r2,r5
0d535c  shr r4,#0x9
0d535e  shr r5,#0x9
0d5360  shl r2,#0x7
0d5362  or r4,r2
0d5364  mov [r0+#0x2],r4
0d5368  mov [r0+#0x4],r5
0d536c  mov r10,0x2058
0d5370  mov r11,#0x0
0d5372  sub r4,r10
0d5374  subc r5,r11
0d5376  jmpr cc_ULE,0x0d537e
0d5378  mov 0xf6e8,r10
0d537c  jmpr cc_UC,0x0d5386
0d537e  LAB_0d537e: mov r4,[r0+#0x2]
0d5382  mov 0xf6e8,r4
0d5386  LAB_0d5386: calls 0x0d644c
0d538a  bmov 0xfd78.0xb,0xff10.0x6
0d538e  jb 0xfd7c.0xa,0x0d539e
0d5392  jb 0xfd7c.0x9,0x0d539a
0d5396  jnb 0xfd7c.0x4,0x0d539e
0d539a  LAB_0d539a: bset 0xfd7a.0x3
0d539c  jmpr cc_UC,0x0d53a0
0d539e  LAB_0d539e: bclr 0xfd7a.0x3
0d53a0  LAB_0d53a0: jb 0xfd7c.0x9,0x0d53b0
0d53a4  jb 0xfd7c.0xa,0x0d53ac
0d53a8  jnb 0xfd7c.0x6,0x0d53b0
0d53ac  LAB_0d53ac: bset 0xfd7a.0x2
0d53ae  jmpr cc_UC,0x0d53b2
0d53b0  LAB_0d53b0: bclr 0xfd7a.0x2
0d53b2  LAB_0d53b2: jb 0xfd7c.0x5,0x0d53d2
0d53b6  jb 0xfd7c.0x9,0x0d53d6
0d53ba  jb 0xfd7c.0xa,0x0d53d6
0d53be  mov r4,0x6574
0d53c2  mov r5,[r4]
0d53c4  and r5,#0xf
0d53c8  cmp r5,#0x0
0d53ca  bmovn 0xff10.0x6,0xff10.0x3
0d53ce  jnb 0xff10.0x6,0x0d53d6
0d53d2  LAB_0d53d2: bset 0xfd7a.0x1
0d53d4  jmpr cc_UC,0x0d53d8
0d53d6  LAB_0d53d6: bclr 0xfd7a.0x1
0d53d8  LAB_0d53d8: jnb 0xfd7c.0x9,0x0d53e0
0d53dc  jb 0xfd7c.0xa,0x0d53f0
0d53e0  LAB_0d53e0: jnb 0xfd7c.0x4,0x0d53e8
0d53e4  jb 0xfd7c.0xa,0x0d53f0
0d53e8  LAB_0d53e8: jnb 0xfd7c.0x6,0x0d53f4
0d53ec  jnb 0xfd7c.0x9,0x0d53f4
0d53f0  LAB_0d53f0: bset 0xfd7a.0x0
0d53f2  jmpr cc_UC,0x0d53f6
0d53f4  LAB_0d53f4: bclr 0xfd7a.0x0
0d53f6  LAB_0d53f6: bmov 0xfd7a.0x4,0xfd7c.0x7
0d53fa  jb 0xfd7a.0xb,0x0d5470
0d53fe  jb 0xfd52.0x3,0x0d540e
0d5402  jnb 0xfd7c.0xb,0x0d540a
0d5406  jb 0xfd7c.0xc,0x0d540e
0d540a  LAB_0d540a: jnb 0xfd7e.0x0,0x0d5418
0d540e  LAB_0d540e: mov r4,0x204c
0d5412  mov 0xf6ea,r4
0d5416  jmpr cc_UC,0x0d5478
0d5418  LAB_0d5418: jb 0xfd7a.0x0,0x0d5478
0d541c  jnb 0xfd7a.0x2,0x0d542a
0d5420  mov r4,0xf6e6
0d5424  mov 0xf6ea,r4
0d5428  jmpr cc_UC,0x0d5478
0d542a  LAB_0d542a: jnb 0xfd7a.0x3,0x0d5438
0d542e  mov r4,0xf6e8
0d5432  mov 0xf6ea,r4
0d5436  jmpr cc_UC,0x0d5478
0d5438  LAB_0d5438: jnb 0xfd7a.0x1,0x0d5458
0d543c  mov r4,0xf6e6
0d5440  cmp r4,0xf6e8
0d5444  jmpr cc_ULE,0x0d544e
0d5446  jmpr cc_UC,0x0d5448
0d5448  LAB_0d5448: mov r4,0xf6e6
0d544c  jmpr cc_UC,0x0d5452
0d544e  LAB_0d544e: mov r4,0xf6e8
0d5452  LAB_0d5452: mov 0xf6ea,r4
0d5456  jmpr cc_UC,0x0d5478
0d5458  LAB_0d5458: jnb 0xfd7c.0x8,0x0d5466
0d545c  mov r4,0xf6e6
0d5460  mov 0xf6ea,r4
0d5464  jmpr cc_UC,0x0d5478
0d5466  LAB_0d5466: mov r4,0xf6e6
0d546a  mov 0xf6ea,r4
0d546e  jmpr cc_UC,0x0d5478
0d5470  LAB_0d5470: mov r4,0xf6e6
0d5474  mov 0xf6ea,r4
0d5478  LAB_0d5478: jnb 0xfd7a.0x7,0x0d5492
0d547c  mov r4,0xf6ea
0d5480  mov 0xf6e0,r4
0d5484  bclr 0xfd7a.0x7
0d5486  shr r4,#0x2
0d5488  mov 0xf6e4,r4
0d548c  mov 0xf6e2,r4
0d5490  jmpr cc_UC,0x0d54aa
0d5492  LAB_0d5492: mov r4,0xf6ea
0d5496  mov 0xf6e0,r4
0d549a  shr r4,#0x2
0d549c  mov 0xf6e4,r4
0d54a0  mov r5,0xf6ea
0d54a4  shr r5,#0x2
0d54a6  mov 0xf6e2,r5
0d54aa  LAB_0d54aa: mov r4,0xf6e0
0d54ae  shr r4,#0x8
0d54b0  movb 0xf3fb,RL4
0d54b4  movb RL5,0xe382
0d54b8  cmpb RL5,0x2158
0d54bc  jmpr cc_ULE,0x0d5534
0d54be  jmpr cc_UC,0x0d54c0
0d54c0  LAB_0d54c0: movb RL4,0xe30e
0d54c4  cmpb RL4,0x1f5c
0d54c8  jmpr cc_NC,0x0d54cc
0d54ca  jmpr cc_UC,0x0d5534
0d54cc  LAB_0d54cc: movb RL4,0xe30e
0d54d0  cmpb RL4,0x1f4c
0d54d4  jmpr cc_ULE,0x0d54d8
0d54d6  jmpr cc_UC,0x0d5534
0d54d8  LAB_0d54d8: movb RL4,0xe311
0d54dc  cmpb RL4,0x2013
0d54e0  jmpr cc_NC,0x0d54e4
0d54e2  jmpr cc_UC,0x0d5534
0d54e4  LAB_0d54e4: jb 0xfd5a.0x7,0x0d5534
0d54e8  jmpr cc_UC,0x0d54ea
0d54ea  LAB_0d54ea: jb 0xfd0e.0x9,0x0d5534
0d54ee  jmpr cc_UC,0x0d54f0
0d54f0  LAB_0d54f0: jb 0xfd7c.0xb,0x0d5534
0d54f4  jmpr cc_UC,0x0d54f6
0d54f6  LAB_0d54f6: jb 0xfd7c.0xc,0x0d5534
0d54fa  jmpr cc_UC,0x0d54fc
0d54fc  LAB_0d54fc: jb 0xfd7c.0xf,0x0d5534
0d5500  jmpr cc_UC,0x0d5502
0d5502  LAB_0d5502: jb 0xfd7e.0x0,0x0d5534
0d5506  jmpr cc_UC,0x0d5508
0d5508  LAB_0d5508: jb 0xfd20.0x1,0x0d5534
0d550c  jmpr cc_UC,0x0d550e
0d550e  LAB_0d550e: jb 0xfd20.0x0,0x0d5534
0d5512  jmpr cc_UC,0x0d5514
0d5514  LAB_0d5514: jb 0xfd94.0x0,0x0d551a
0d5518  jmpr cc_UC,0x0d5530
0d551a  LAB_0d551a: jb 0xfd78.0xf,0x0d5530
0d551e  jmpr cc_UC,0x0d5520
0d5520  LAB_0d5520: jnb 0xfd78.0x9,0x0d5534
0d5524  jmpr cc_UC,0x0d5526
0d5526  LAB_0d5526: movb RL4,0x2295
0d552a  cmpb RL4,#0x0
0d552c  jmpr cc_NE,0x0d5530
0d552e  jmpr cc_UC,0x0d5534
0d5530  LAB_0d5530: bset 0xff10.0x6
0d5532  jmpr cc_UC,0x0d5536
0d5534  LAB_0d5534: bclr 0xff10.0x6
0d5536  LAB_0d5536: bmov 0xfd7a.0xa,0xff10.0x6
0d553a  jb 0xfd30.0x8,0x0d5546
0d553e  jb 0xfd30.0x9,0x0d5546
0d5542  bclr 0xfd78.0xe
0d5544  bclr 0xfdf8.0x5
0d5546  LAB_0d5546: mov r4,0xd2fe
0d554a  cmp r4,#0x0
0d554c  jmpr cc_EQ,0x0d5560
0d554e  cmp r4,#0x1
0d5550  jmpr cc_EQ,0x0d55f4
0d5552  cmp r4,#0x2
0d5554  jmpr cc_EQ,0x0d5618
0d5556  cmp r4,#0x3
0d5558  jmpa cc_EQ,0x0d5660
0d555c  jmpa cc_UC,0x0d569c
0d5560  LAB_0d5560: jnb 0xfd7a.0xd,0x0d5592
0d5564  jnb 0xfd9a.0x2,0x0d556c
0d5568  jmpa cc_UC,0x0d56a0
0d556c  LAB_0d556c: jnb 0xfd9a.0x4,0x0d5574
0d5570  jmpa cc_UC,0x0d56a0
0d5574  LAB_0d5574: mov r4,#0x1
0d5576  mov 0xd2fe,r4
0d557a  bset 0xfd7a.0x9
0d557c  jnb 0xfdaa.0xe,0x0d5582
0d5580  bset 0xfd78.0x6
0d5582  LAB_0d5582: mov r12,0xe788
0d5586  mov r13,0xe78a
0d558a  calls 0x0d6076
0d558e  jmpa cc_UC,0x0d56a0
0d5592  LAB_0d5592: jb 0xfd7a.0xa,0x0d559a
0d5596  jmpa cc_UC,0x0d56a0
0d559a  LAB_0d559a: jb 0xfd78.0xe,0x0d55a2
0d559e  jnb 0xfdf8.0x5,0x0d55c2
0d55a2  LAB_0d55a2: jb 0xfd9a.0x2,0x0d55c2
0d55a6  jb 0xfd9a.0x4,0x0d55c2
0d55aa  jnb 0xfdaa.0xe,0x0d55c2
0d55ae  mov r4,#0x2
0d55b0  mov 0xd2fe,r4
0d55b4  bset 0xfd78.0xc
0d55b6  bset 0xfd78.0x6
0d55b8  bset 0xfd7a.0x9
0d55ba  mov 0xd2fc,0xff1c
0d55be  jmpa cc_UC,0x0d56a0
0d55c2  LAB_0d55c2: bcmp 0xfd7a.0xb,0xfd9e.0x2
0d55c6  jb 0xff10.0x1,0x0d55ce
0d55ca  jmpa cc_UC,0x0d56a0
0d55ce  LAB_0d55ce: mov r4,#0x3
0d55d0  mov 0xd2fe,r4
0d55d4  bset 0xfd78.0xc
0d55d6  calls 0x0e6fc2
0d55da  bset 0xff30.0x8
0d55dc  bset 0xfd7a.0x9
0d55de  mov 0xd2fc,0xff1c
0d55e2  jnb 0xfd7a.0x8,0x0d55ea
0d55e6  jmpa cc_UC,0x0d56a0
0d55ea  LAB_0d55ea: mov r12,#0x0
0d55ec  calls 0x0e82f0
0d55f0  bset 0xfd7a.0x8
0d55f2  jmpr cc_UC,0x0d56a0
0d55f4  LAB_0d55f4: calls 0x0d60f0
0d55f8  jnb 0xff10.0x6,0x0d5604
0d55fc  jnb 0xfdaa.0xe,0x0d56a0
0d5600  bset 0xfd78.0x6
0d5602  jmpr cc_UC,0x0d56a0
0d5604  LAB_0d5604: bclr 0xfd7a.0xd
0d5606  mov 0xd2fe,0xff1c
0d560a  bclr 0xfd78.0x9
0d560c  bclr 0xfd7a.0x9
0d560e  bclr 0xfd78.0x6
0d5610  jb 0xfd7a.0xe,0x0d56a0
0d5614  bset 0xfd78.0xe
0d5616  jmpr cc_UC,0x0d56a0
0d5618  LAB_0d5618: jnb 0xfd7a.0xa,0x0d5628
0d561c  jb 0xfd9e.0x2,0x0d5628
0d5620  jb 0xfd30.0x8,0x0d5638
0d5624  jb 0xfd30.0x9,0x0d5638
0d5628  LAB_0d5628: mov 0xd2fe,0xff1c
0d562c  calls 0x0d5ecc
0d5630  calls 0x0d5e9c
0d5634  bclr 0xfd78.0xc
0d5636  jmpr cc_UC,0x0d56a0
0d5638  LAB_0d5638: jb 0xfd78.0xe,0x0d56a0
0d563c  jb 0xfdf8.0x5,0x0d56a0
0d5640  jnb 0xfd78.0xf,0x0d5654
0d5644  mov 0xd2fe,0xff1c
0d5648  calls 0x0d5ecc
0d564c  calls 0x0d5e9c
0d5650  bclr 0xfd78.0xc
0d5652  jmpr cc_UC,0x0d56a0
0d5654  LAB_0d5654: mov 0xd2fe,0xff1c
0d5658  calls 0x0d5e9c
0d565c  bclr 0xfd78.0xc
0d565e  jmpr cc_UC,0x0d56a0
0d5660  LAB_0d5660: jnb 0xfd7a.0xa,0x0d5668
0d5664  jnb 0xfdaa.0xe,0x0d5678
0d5668  LAB_0d5668: mov 0xd2fe,0xff1c
0d566c  calls 0x0d5ecc
0d5670  calls 0x0d5e9c
0d5674  bclr 0xfd78.0xc
0d5676  jmpr cc_UC,0x0d56a0
0d5678  LAB_0d5678: jb 0xfd7a.0xb,0x0d56a0
0d567c  jnb 0xfd78.0xf,0x0d5690
0d5680  mov 0xd2fe,0xff1c
0d5684  calls 0x0d5ecc
0d5688  calls 0x0d5e9c
0d568c  bclr 0xfd78.0xc
0d568e  jmpr cc_UC,0x0d56a0
0d5690  LAB_0d5690: mov 0xd2fe,0xff1c
0d5694  calls 0x0d5e9c
0d5698  bclr 0xfd78.0xc
0d569a  jmpr cc_UC,0x0d56a0
0d569c  LAB_0d569c: mov 0xd2fe,0xff1c
0d56a0  LAB_0d56a0: jnb 0xfd7c.0x3,0x0d56b0
0d56a4  jb 0xfd78.0x6,0x0d56b0
0d56a8  jnb 0xfdd4.0x8,0x0d56b0
0d56ac  bset 0xfda6.0x7
0d56ae  bset 0xfd78.0xd
0d56b0  LAB_0d56b0: bmov 0xfd7c.0x3,0xfd78.0x6
0d56b4  jb 0xfd78.0xc,0x0d56bc
0d56b8  jmpa cc_UC,0x0d5aec
0d56bc  LAB_0d56bc: movb RL6,#0x10
0d56c0  mov r4,0xd2fc
0d56c4  cmp r4,#0xa
0d56c8  default: jmpa cc_UGT,0x0d5ade
0d56cc  shl r4,#0x1
0d56ce  add r4,#0x799e
0d56d2  mov r4,[r4]
0d56d4  switchD: jmpi cc_UC,[r4]
0d56d6  caseD_0: calls 0x0d619a
0d56da  mov r4,#0x2
0d56dc  mov 0xd2fc,r4
0d56e0  jmpa cc_UC,0x0d5aec
0d56e4  caseD_2: calls 0x0d6290
0d56e8  jnb 0xff10.0x6,0x0d56f0
0d56ec  jmpa cc_UC,0x0d5aec
0d56f0  LAB_0d56f0: jnb 0xfd7a.0xf,0x0d5732
0d56f4  mov r4,0xe4c0
0d56f8  add r4,0xd2f6
0d56fc  shr r4,#0x1
0d56fe  mov 0xe4c8,r4
0d5702  mov r5,0xe4c2
0d5706  add r5,0xd2f8
0d570a  shr r5,#0x1
0d570c  mov 0xe4ca,r5
0d5710  mov r2,0xe78c
0d5714  mov 0xf6f2,r2
0d5718  bset 0xfd7c.0x0
0d571a  calls 0x0d5f4a
0d571e  mov r4,0xf6e0
0d5722  mov 0xd2fa,r4
0d5726  bclr 0xfd78.0x9
0d5728  mov r5,#0x3
0d572a  mov 0xd2fc,r5
0d572e  jmpa cc_UC,0x0d5aec
0d5732  LAB_0d5732: mov r4,#0xa
0d5734  mov 0xd2fc,r4
0d5738  jmpa cc_UC,0x0d5aec
0d573c  caseD_3: mov r4,0xd2fa
0d5740  cmp r4,0x2074
0d5744  jmpr cc_C,0x0d5780
0d5746  mov r5,0x2074
0d574a  mov 0xd2fa,r5
0d574e  mov r4,#0x4
0d5750  mov 0xd2fc,r4
0d5754  mov r12,0x2074
0d5758  mov r13,0x2076
0d575c  calls 0x09854e
0d5760  mov 0xd30a,r4
0d5764  mov r12,0x2074
0d5768  mov r13,0x2076
0d576c  calls 0x09909e
0d5770  mov 0xd30c,r4
0d5774  movb RL4,0x1e9e
0d5778  movb 0xf403,RL4
0d577c  jmpa cc_UC,0x0d5aec
0d5780  LAB_0d5780: mov r12,0xd2fa
0d5784  mov r13,0x2078
0d5788  calls 0x09854e
0d578c  mov 0xd2fa,r4
0d5790  jmpa cc_UC,0x0d5aec
0d5794  caseD_4: movb RL4,0xf403
0d5798  cmpb RL4,#0x0
0d579a  jmpr cc_NE,0x0d57a6
0d579c  mov r4,#0xa
0d579e  mov 0xd2fc,r4
0d57a2  jmpa cc_UC,0x0d5aec
0d57a6  LAB_0d57a6: addb 0xf403,0xff1e
0d57aa  mov r4,0xf6e0
0d57ae  cmp r4,0xd30c
0d57b2  jmpa cc_C,0x0d5aec
0d57b6  cmp r4,0xd30a
0d57ba  jmpa cc_UGT,0x0d5aec
0d57be  mov r12,0xe4c8
0d57c2  mov r13,0xe4ca
0d57c6  calls 0x0d6076
0d57ca  mov r4,#0x5
0d57cc  mov 0xd2fc,r4
0d57d0  jmpa cc_UC,0x0d5aec
0d57d4  caseD_5: calls 0x0d60f0
0d57d8  jnb 0xff10.0x6,0x0d57e0
0d57dc  jmpa cc_UC,0x0d5aec
0d57e0  LAB_0d57e0: bclr 0xfd78.0x9
0d57e2  jb 0xfd7a.0xe,0x0d57f0
0d57e6  mov r4,#0xa
0d57e8  mov 0xd2fc,r4
0d57ec  jmpa cc_UC,0x0d5aec
0d57f0  LAB_0d57f0: mov r4,#0x6
0d57f2  mov 0xd2fc,r4
0d57f6  mov r5,0xf6e0
0d57fa  mov 0xd2fa,r5
0d57fe  jmpa cc_UC,0x0d5aec
0d5802  caseD_6: mov r4,0xd2fa
0d5806  cmp r4,#0x0
0d5808  jmpr cc_NE,0x0d5860
0d580a  mov r5,0x2122
0d580e  mov 0xd30a,r5
0d5812  mov 0xd30c,0xff1c
0d5816  mov r2,#0x3ff
0d581a  mov 0xd30e,r2
0d581e  mov r3,0x2124
0d5822  mov 0xd310,r3
0d5826  mov r1,0xd2f6
0d582a  mov 0xe4c0,r1
0d582e  mov 0xd306,r1
0d5832  mov 0xd302,r1
0d5836  mov r2,0xd2f8
0d583a  mov 0xe4c2,r2
0d583e  mov 0xd308,r2
0d5842  mov 0xd304,r2
0d5846  movb RL4,0x1efe
0d584a  movb 0xf404,RL4
0d584e  movb RL5,0x1e9c
0d5852  movb 0xf403,RL5
0d5856  mov r4,#0x7
0d5858  mov 0xd2fc,r4
0d585c  jmpa cc_UC,0x0d5aec
0d5860  LAB_0d5860: mov r12,0xd2fa
0d5864  mov r13,0x2064
0d5868  calls 0x09909e
0d586c  mov 0xd2fa,r4
0d5870  jmpa cc_UC,0x0d5aec
0d5874  caseD_7: calls 0x0d6290
0d5878  jnb 0xff10.0x6,0x0d5880
0d587c  jmpa cc_UC,0x0d5aec
0d5880  LAB_0d5880: jnb 0xfd7a.0xf,0x0d58ba
0d5884  mov r4,0xe4c0
0d5888  add r4,0xd2f6
0d588c  shr r4,#0x1
0d588e  mov 0xe4c4,r4
0d5892  mov r5,0xe4c2
0d5896  add r5,0xd2f8
0d589a  shr r5,#0x1
0d589c  mov 0xe4c6,r5
0d58a0  mov r2,0xe78c
0d58a4  mov 0xd2fa,r2
0d58a8  movb RL4,0x22ea
0d58ac  movb 0xf407,RL4
0d58b0  mov r4,#0x8
0d58b2  mov 0xd2fc,r4
0d58b6  jmpa cc_UC,0x0d5aec
0d58ba  LAB_0d58ba: mov r4,#0xa
0d58bc  mov 0xd2fc,r4
0d58c0  jmpa cc_UC,0x0d5aec
0d58c4  caseD_8: movb RL4,0xf407
0d58c8  cmpb RL4,#0x0
0d58ca  jmpr cc_EQ,0x0d58d6
0d58cc  subb RL4,#0x1
0d58ce  movb 0xf407,RL4
0d58d2  jmpa cc_UC,0x0d5aec
0d58d6  LAB_0d58d6: mov r12,0xe4c8
0d58da  mov r13,0xe4ca
0d58de  calls 0x0d6076
0d58e2  mov r4,#0x9
0d58e4  mov 0xd2fc,r4
0d58e8  jmpa cc_UC,0x0d5aec
0d58ec  caseD_9: calls 0x0d60f0
0d58f0  jnb 0xff10.0x6,0x0d58f8
0d58f4  jmpa cc_UC,0x0d5aec
0d58f8  LAB_0d58f8: bclr 0xfd78.0x9
0d58fa  jb 0xfd7a.0xe,0x0d5908
0d58fe  mov r4,#0xa
0d5900  mov 0xd2fc,r4
0d5904  jmpa cc_UC,0x0d5aec
0d5908  LAB_0d5908: bclr 0xfd7a.0xb
0d590a  bclr 0xfd78.0xe
0d590c  bclr 0xfdf8.0x5
0d590e  mov r12,#0xe788
0d5912  mov r13,0xe4c8
0d5916  calls 0x09aa3e
0d591a  mov r12,#0xe78a
0d591e  mov r13,0xe4ca
0d5922  calls 0x09aa3e
0d5926  mov r12,#0xe784
0d592a  mov r13,0xe4c4
0d592e  calls 0x09aa3e
0d5932  mov r12,#0xe786
0d5936  mov r13,0xe4c6
0d593a  calls 0x09aa3e
0d593e  mov r4,0xe784
0d5942  add r4,0x2128
0d5946  mov r9,r4
0d5948  cmp r4,#0x3ff
0d594c  jmpr cc_ULE,0x0d5952
0d594e  mov r9,#0x3ff
0d5952  LAB_0d5952: mov r4,0xe786
0d5956  cmp r4,0x2128
0d595a  jmpr cc_NC,0x0d5960
0d595c  mov r8,#0x0
0d595e  jmpr cc_UC,0x0d5968
0d5960  LAB_0d5960: mov r8,0xe786
0d5964  sub r8,0x2128
0d5968  LAB_0d5968: mov r12,#0xe780
0d596c  mov r13,r9
0d596e  calls 0x09aa3e
0d5972  mov r12,#0xe782
0d5976  mov r13,r8
0d5978  calls 0x09aa3e
0d597c  bclr 0xfd7c.0x1
0d597e  mov r4,#0x1
0d5980  mov 0xd2fc,r4
0d5984  calls 0x0d5f4a
0d5988  bclr 0xfd7c.0x0
0d598a  mov r4,0x64a2
0d598e  mov r5,[r4]
0d5990  bfldl r5,#0x10,#0x10
0d5994  mov [r4],r5
0d5996  mov r4,#0x1
0d5998  cmp r4,#0x0
0d599a  jmpr cc_EQ,0x0d59da
0d599c  jmpr cc_UC,0x0d599e
0d599e  LAB_0d599e: mov r4,0x64a2
0d59a2  mov r5,[r4]
0d59a4  jnb r5.0x9,0x0d59b6
0d59a8  jmpr cc_UC,0x0d59aa
0d59aa  LAB_0d59aa: mov r4,#0x1
0d59ac  cmp r4,#0x0
0d59ae  jmpr cc_NE,0x0d59b2
0d59b0  jmpr cc_UC,0x0d59b6
0d59b2  LAB_0d59b2: movb RL4,#0x0
0d59b4  jmpr cc_UC,0x0d59d6
0d59b6  LAB_0d59b6: movbz r4,0x1705
0d59ba  mov [-r0],r4
0d59bc  mov r12,#0x27
0d59c0  movbz r13,RL6
0d59c2  movbz r14,0x1736
0d59c6  movbz r15,0x178c
0d59ca  calls 0x0ae28c
0d59ce  add r0,#0x2
0d59d0  movb RL4,#0x0
0d59d2  bmov r4.0x0,0xff10.0x6
0d59d6  LAB_0d59d6: movbs r4,RL4
0d59d8  jmpr cc_UC,0x0d59e6
0d59da  LAB_0d59da: mov r4,0x64a2
0d59de  mov r5,[r4]
0d59e0  shr r5,#0x8
0d59e2  and r5,#0x1
0d59e4  mov r4,r5
0d59e6  LAB_0d59e6: cmp r4,#0x0
0d59e8  bmovn 0xff10.0x6,0xff10.0x3
0d59ec  bmov 0xfd78.0xf,0xff10.0x6
0d59f0  jmpa cc_UC,0x0d5aec
0d59f4  caseD_a: movb RL6,#0x11
0d59f8  jnb 0xfd78.0xe,0x0d5a64
0d59fc  mov r4,0x64a2
0d5a00  mov r5,[r4]
0d5a02  bfldl r5,#0x10,#0x10
0d5a06  mov [r4],r5
0d5a08  mov r4,#0x1
0d5a0a  cmp r4,#0x0
0d5a0c  jmpr cc_EQ,0x0d5a4c
0d5a0e  jmpr cc_UC,0x0d5a10
0d5a10  LAB_0d5a10: mov r4,0x64a2
0d5a14  mov r5,[r4]
0d5a16  jnb r5.0x9,0x0d5a28
0d5a1a  jmpr cc_UC,0x0d5a1c
0d5a1c  LAB_0d5a1c: mov r4,#0x0
0d5a1e  cmp r4,#0x0
0d5a20  jmpr cc_NE,0x0d5a24
0d5a22  jmpr cc_UC,0x0d5a28
0d5a24  LAB_0d5a24: movb RL4,#0x0
0d5a26  jmpr cc_UC,0x0d5a48
0d5a28  LAB_0d5a28: movbz r4,0x178c
0d5a2c  mov [-r0],r4
0d5a2e  mov r12,#0x27
0d5a32  movbz r13,RL6
0d5a34  movbz r14,0x178c
0d5a38  movbz r15,0x178c
0d5a3c  calls 0x0ae28c
0d5a40  add r0,#0x2
0d5a42  movb RL4,#0x0
0d5a44  bmov r4.0x0,0xff10.0x6
0d5a48  LAB_0d5a48: movbs r4,RL4
0d5a4a  jmpr cc_UC,0x0d5a58
0d5a4c  LAB_0d5a4c: mov r4,0x64a2
0d5a50  mov r5,[r4]
0d5a52  shr r5,#0x8
0d5a54  and r5,#0x1
0d5a56  mov r4,r5
0d5a58  LAB_0d5a58: cmp r4,#0x0
0d5a5a  bmovn 0xff10.0x6,0xff10.0x3
0d5a5e  bmov 0xfd78.0xf,0xff10.0x6
0d5a62  jmpr cc_UC,0x0d5aca
0d5a64  LAB_0d5a64: mov r4,0x64a2
0d5a68  mov r5,[r4]
0d5a6a  bfldl r5,#0x10,#0x10
0d5a6e  mov [r4],r5
0d5a70  mov r4,#0x1
0d5a72  cmp r4,#0x0
0d5a74  jmpr cc_EQ,0x0d5ab4
0d5a76  jmpr cc_UC,0x0d5a78
0d5a78  LAB_0d5a78: mov r4,0x64a2
0d5a7c  mov r5,[r4]
0d5a7e  jnb r5.0x9,0x0d5a90
0d5a82  jmpr cc_UC,0x0d5a84
0d5a84  LAB_0d5a84: mov r4,#0x0
0d5a86  cmp r4,#0x0
0d5a88  jmpr cc_NE,0x0d5a8c
0d5a8a  jmpr cc_UC,0x0d5a90
0d5a8c  LAB_0d5a8c: movb RL4,#0x0
0d5a8e  jmpr cc_UC,0x0d5ab0
0d5a90  LAB_0d5a90: movbz r4,0x1705
0d5a94  mov [-r0],r4
0d5a96  mov r12,#0x27
0d5a9a  movbz r13,RL6
0d5a9c  movbz r14,0x1736
0d5aa0  movbz r15,0x178c
0d5aa4  calls 0x0ae28c
0d5aa8  add r0,#0x2
0d5aaa  movb RL4,#0x0
0d5aac  bmov r4.0x0,0xff10.0x6
0d5ab0  LAB_0d5ab0: movbs r4,RL4
0d5ab2  jmpr cc_UC,0x0d5ac0
0d5ab4  LAB_0d5ab4: mov r4,0x64a2
0d5ab8  mov r5,[r4]
0d5aba  shr r5,#0x8
0d5abc  and r5,#0x1
0d5abe  mov r4,r5
0d5ac0  LAB_0d5ac0: cmp r4,#0x0
0d5ac2  bmovn 0xff10.0x6,0xff10.0x3
0d5ac6  bmov 0xfd78.0xf,0xff10.0x6
0d5aca  LAB_0d5aca: jnb 0xfd78.0xf,0x0d5ad8
0d5ace  bclr 0xfd78.0xc
0d5ad0  bclr 0xfd7a.0xb
0d5ad2  bclr 0xfd78.0xe
0d5ad4  bclr 0xfdf8.0x5
0d5ad6  jmpr cc_UC,0x0d5aec
0d5ad8  LAB_0d5ad8: mov 0xd2fc,0xff1c
0d5adc  jmpr cc_UC,0x0d5aec
0d5ade  LAB_0d5ade: mov r4,#0x1
0d5ae0  mov 0xd2fc,r4
0d5ae4  calls 0x0d5e9c
0d5ae8  calls 0x0d5ecc
0d5aec  caseD_1: subb 0xf408,0xff1e
0d5af0  movb RL4,0xf408
0d5af4  cmpb RL4,#0xa
0d5af8  jmpr cc_NE,0x0d5b02
0d5afa  movb 0xf408,0xff1c
0d5afe  bset 0xfd7c.0x2
0d5b00  jmpr cc_UC,0x0d5b04
0d5b02  LAB_0d5b02: bclr 0xfd7c.0x2
0d5b04  LAB_0d5b04: jnb 0xfd78.0xc,0x0d5b0c
0d5b08  jmpa cc_UC,0x0d5de2
0d5b0c  LAB_0d5b0c: jb 0xfd7c.0x2,0x0d5b14
0d5b10  jmpa cc_UC,0x0d5de2
0d5b14  LAB_0d5b14: mov r12,0xf6ec
0d5b18  mov r13,#0x1
0d5b1a  calls 0x09909e
0d5b1e  mov 0xf6ec,r4
0d5b22  jnb 0xfd78.0x9,0x0d5b2a
0d5b26  jmpa cc_UC,0x0d5c12
0d5b2a  LAB_0d5b2a: jnb 0xfd78.0xb,0x0d5b32
0d5b2e  jmpa cc_UC,0x0d5c12
0d5b32  LAB_0d5b32: jnb 0xfd0e.0x3,0x0d5b3a
0d5b36  jmpa cc_UC,0x0d5c20
0d5b3a  LAB_0d5b3a: movb RL4,0xe30e
0d5b3e  cmpb RL4,0x22eb
0d5b42  jmpa cc_ULE,0x0d5c20
0d5b46  mov r4,0xd194
0d5b4a  cmp r4,0x22ee
0d5b4e  jmpr cc_NC,0x0d5c20
0d5b50  jnb 0xfd0e.0x4,0x0d5bb8
0d5b54  mov r5,0xd2f6
0d5b58  cmp r5,0x2122
0d5b5c  jmpr cc_NC,0x0d5bb8
0d5b5e  movb RL4,0xf3fd
0d5b62  cmpb RL4,0x22e6
0d5b66  jmpr cc_C,0x0d5b9a
0d5b68  mov r4,#0x1
0d5b6a  mov 0xd300,r4
0d5b6e  mov r2,0x22e8
0d5b72  mov 0xf6ec,r2
0d5b76  movbs r12,0xf3fe
0d5b7a  movbs r13,0x22f0
0d5b7e  calls 0x0984c2
0d5b82  movb [r0],RL4
0d5b84  cmpb RL4,0x22f1
0d5b88  jmpr cc_SGE,0x0d5b90
0d5b8a  movb 0xf3fe,[r0]
0d5b8e  jmpr cc_UC,0x0d5c20
0d5b90  LAB_0d5b90: movb RL4,0x22f1
0d5b94  movb 0xf3fe,RL4
0d5b98  jmpr cc_UC,0x0d5c20
0d5b9a  LAB_0d5b9a: movbz r12,0xf3fd
0d5b9e  mov r13,#0x1
0d5ba0  calls 0x09853e
0d5ba4  movb 0xf3fd,RL4
0d5ba8  mov r4,0xd300
0d5bac  cmp r4,#0x2
0d5bae  jmpr cc_NE,0x0d5c20
0d5bb0  mov r5,#0x1
0d5bb2  mov 0xd300,r5
0d5bb6  jmpr cc_UC,0x0d5c20
0d5bb8  LAB_0d5bb8: mov r4,0xd300
0d5bbc  cmp r4,#0x2
0d5bbe  jmpr cc_NE,0x0d5bec
0d5bc0  movb RL4,0x22f0
0d5bc4  cmpb RL4,#0x0
0d5bc6  jmpr cc_SLT,0x0d5bec
0d5bc8  movbs r12,0xf3fe
0d5bcc  movbs r4,RL4
0d5bce  ashr r4,#0x2
0d5bd0  mov r13,r4
0d5bd2  calls 0x09908c
0d5bd6  movb [r0],RL4
0d5bd8  cmpb RL4,0x22f2
0d5bdc  jmpr cc_SLE,0x0d5be4
0d5bde  movb 0xf3fe,[r0]
0d5be2  jmpr cc_UC,0x0d5bec
0d5be4  LAB_0d5be4: movb RL4,0x22f2
0d5be8  movb 0xf3fe,RL4
0d5bec  LAB_0d5bec: movbz r12,0xf3fd
0d5bf0  mov r13,#0x1
0d5bf2  calls 0x099064
0d5bf6  movb 0xf3fd,RL4
0d5bfa  mov r4,0xf6ec
0d5bfe  cmp r4,#0x0
0d5c00  jmpr cc_NE,0x0d5c20
0d5c02  mov r5,0xd300
0d5c06  cmp r5,#0x1
0d5c08  jmpr cc_NE,0x0d5c20
0d5c0a  mov r2,#0x2
0d5c0c  mov 0xd300,r2
0d5c10  jmpr cc_UC,0x0d5c20
0d5c12  LAB_0d5c12: movb 0xf3fe,0xff1c
0d5c16  movb 0xf3fd,0xff1c
0d5c1a  mov r4,#0x2
0d5c1c  mov 0xd300,r4
0d5c20  LAB_0d5c20: mov r12,0xe784
0d5c24  add r12,0x2128
0d5c28  movbs r4,0xf3fe
0d5c2c  ashr r4,#0x2
0d5c2e  mov r13,r4
0d5c30  calls 0x0984b2
0d5c34  mov r7,r4
0d5c36  cmp r7,#0x0
0d5c38  jmpr cc_SGT,0x0d5c3e
0d5c3a  mov r9,#0x0
0d5c3c  jmpr cc_UC,0x0d5c4c
0d5c3e  LAB_0d5c3e: cmp r7,#0x3ff
0d5c42  jmpr cc_SLE,0x0d5c4a
0d5c44  mov r9,#0x3ff
0d5c48  jmpr cc_UC,0x0d5c4c
0d5c4a  LAB_0d5c4a: mov r9,r7
0d5c4c  LAB_0d5c4c: mov r12,#0xe780
0d5c50  mov r13,r9
0d5c52  calls 0x09aa3e
0d5c56  mov r12,0x2128
0d5c5a  movbs r4,0xf3fe
0d5c5e  ashr r4,#0x2
0d5c60  mov r13,r4
0d5c62  calls 0x0984b2
0d5c66  mov r13,r4
0d5c68  mov r12,0xe786
0d5c6c  calls 0x09904a
0d5c70  mov r7,r4
0d5c72  cmp r7,#0x0
0d5c74  jmpr cc_SGT,0x0d5c7a
0d5c76  mov r8,#0x0
0d5c78  jmpr cc_UC,0x0d5c88
0d5c7a  LAB_0d5c7a: cmp r7,#0x3ff
0d5c7e  jmpr cc_SLE,0x0d5c86
0d5c80  mov r8,#0x3ff
0d5c84  jmpr cc_UC,0x0d5c88
0d5c86  LAB_0d5c86: mov r8,r7
0d5c88  LAB_0d5c88: mov r12,#0xe782
0d5c8c  mov r13,r8
0d5c8e  calls 0x09aa3e
0d5c92  jnb 0xfd78.0xe,0x0d5d0a
0d5c96  jb 0xfd7a.0xa,0x0d5d0a
0d5c9a  movb RL6,#0x11
0d5c9e  mov r4,0x64a2
0d5ca2  mov r5,[r4]
0d5ca4  bfldl r5,#0x10,#0x10
0d5ca8  mov [r4],r5
0d5caa  mov r4,#0x1
0d5cac  cmp r4,#0x0
0d5cae  jmpr cc_EQ,0x0d5cee
0d5cb0  jmpr cc_UC,0x0d5cb2
0d5cb2  LAB_0d5cb2: mov r4,0x64a2
0d5cb6  mov r5,[r4]
0d5cb8  jnb r5.0x9,0x0d5cca
0d5cbc  jmpr cc_UC,0x0d5cbe
0d5cbe  LAB_0d5cbe: mov r4,#0x0
0d5cc0  cmp r4,#0x0
0d5cc2  jmpr cc_NE,0x0d5cc6
0d5cc4  jmpr cc_UC,0x0d5cca
0d5cc6  LAB_0d5cc6: movb RL4,#0x0
0d5cc8  jmpr cc_UC,0x0d5cea
0d5cca  LAB_0d5cca: movbz r4,0x178c
0d5cce  mov [-r0],r4
0d5cd0  mov r12,#0x27
0d5cd4  movbz r13,RL6
0d5cd6  movbz r14,0x178c
0d5cda  movbz r15,0x178c
0d5cde  calls 0x0ae28c
0d5ce2  add r0,#0x2
0d5ce4  movb RL4,#0x0
0d5ce6  bmov r4.0x0,0xff10.0x6
0d5cea  LAB_0d5cea: movbs r4,RL4
0d5cec  jmpr cc_UC,0x0d5cfa
0d5cee  LAB_0d5cee: mov r4,0x64a2
0d5cf2  mov r5,[r4]
0d5cf4  shr r5,#0x8
0d5cf6  and r5,#0x1
0d5cf8  mov r4,r5
0d5cfa  LAB_0d5cfa: cmp r4,#0x0
0d5cfc  bmovn 0xff10.0x6,0xff10.0x3
0d5d00  bmov 0xfd78.0xf,0xff10.0x6
0d5d04  bclr 0xfd78.0xe
0d5d06  jmpa cc_UC,0x0d5de2
0d5d0a  LAB_0d5d0a: jnb 0xfd78.0xf,0x0d5d7a
0d5d0e  movb RL6,#0x11
0d5d12  mov r4,0x64a2
0d5d16  mov r5,[r4]
0d5d18  bfldl r5,#0x10,#0x10
0d5d1c  mov [r4],r5
0d5d1e  mov r4,#0x1
0d5d20  cmp r4,#0x0
0d5d22  jmpr cc_EQ,0x0d5d62
0d5d24  jmpr cc_UC,0x0d5d26
0d5d26  LAB_0d5d26: mov r4,0x64a2
0d5d2a  mov r5,[r4]
0d5d2c  jnb r5.0x9,0x0d5d3e
0d5d30  jmpr cc_UC,0x0d5d32
0d5d32  LAB_0d5d32: mov r4,#0x0
0d5d34  cmp r4,#0x0
0d5d36  jmpr cc_NE,0x0d5d3a
0d5d38  jmpr cc_UC,0x0d5d3e
0d5d3a  LAB_0d5d3a: movb RL4,#0x0
0d5d3c  jmpr cc_UC,0x0d5d5e
0d5d3e  LAB_0d5d3e: movbz r4,0x178c
0d5d42  mov [-r0],r4
0d5d44  mov r12,#0x27
0d5d48  movbz r13,RL6
0d5d4a  movbz r14,0x178c
0d5d4e  movbz r15,0x178c
0d5d52  calls 0x0ae28c
0d5d56  add r0,#0x2
0d5d58  movb RL4,#0x0
0d5d5a  bmov r4.0x0,0xff10.0x6
0d5d5e  LAB_0d5d5e: movbs r4,RL4
0d5d60  jmpr cc_UC,0x0d5d6e
0d5d62  LAB_0d5d62: mov r4,0x64a2
0d5d66  mov r5,[r4]
0d5d68  shr r5,#0x8
0d5d6a  and r5,#0x1
0d5d6c  mov r4,r5
0d5d6e  LAB_0d5d6e: cmp r4,#0x0
0d5d70  bmovn 0xff10.0x6,0xff10.0x3
0d5d74  bmov 0xfd78.0xf,0xff10.0x6
0d5d78  jmpr cc_UC,0x0d5de2
0d5d7a  LAB_0d5d7a: movb RL6,#0x0
0d5d7c  mov r4,0x64a2
0d5d80  mov r5,[r4]
0d5d82  and r5,#0xffef
0d5d86  mov [r4],r5
0d5d88  mov r4,#0x0
0d5d8a  cmp r4,#0x0
0d5d8c  jmpr cc_EQ,0x0d5dcc
0d5d8e  jmpr cc_UC,0x0d5d90
0d5d90  LAB_0d5d90: mov r4,0x64a2
0d5d94  mov r5,[r4]
0d5d96  jnb r5.0x9,0x0d5da8
0d5d9a  jmpr cc_UC,0x0d5d9c
0d5d9c  LAB_0d5d9c: mov r4,#0x1
0d5d9e  cmp r4,#0x0
0d5da0  jmpr cc_NE,0x0d5da4
0d5da2  jmpr cc_UC,0x0d5da8
0d5da4  LAB_0d5da4: movb RL4,#0x0
0d5da6  jmpr cc_UC,0x0d5dc8
0d5da8  LAB_0d5da8: movbz r4,0x1705
0d5dac  mov [-r0],r4
0d5dae  mov r12,#0x27
0d5db2  movbz r13,RL6
0d5db4  movbz r14,0x1736
0d5db8  movbz r15,0x178c
0d5dbc  calls 0x0ae28c
0d5dc0  add r0,#0x2
0d5dc2  movb RL4,#0x0
0d5dc4  bmov r4.0x0,0xff10.0x6
0d5dc8  LAB_0d5dc8: movbs r4,RL4
0d5dca  jmpr cc_UC,0x0d5dd8
0d5dcc  LAB_0d5dcc: mov r4,0x64a2
0d5dd0  mov r5,[r4]
0d5dd2  shr r5,#0x8
0d5dd4  and r5,#0x1
0d5dd6  mov r4,r5
0d5dd8  LAB_0d5dd8: cmp r4,#0x0
0d5dda  bmovn 0xff10.0x6,0xff10.0x3
0d5dde  bmov 0xfd78.0xf,0xff10.0x6
0d5de2  LAB_0d5de2: add r0,#0x6
0d5de4  mov r6,[r0+]
0d5de6  mov r7,[r0+]
0d5de8  mov r8,[r0+]
0d5dea  mov r9,[r0+]
0d5dec  rets
*/
