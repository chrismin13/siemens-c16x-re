// cam_ctrl_mode @ 0bcb90  (2176 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* tasks 0x7C/0x7D park end-stop learning (ECT>70373, oil>703C6, rpm<7024B, edges 91BAC, PT1 70131,
   gain 70129, clamp +-700F8), thermal re-adapt (|dECT|>=7035E, timer 0xF668=70332, abort 7010E),
   drift tracking (700F2, 70128), writes VE copy [r9+#0x30] (0xD534/0xD668) and updates Q8.8 PT1
   +0x20 (75933/7592D) */

void cam_ctrl_mode(ushort *param_1)

{
  byte *pbVar1;
  short *psVar2;
  byte *pbVar3;
  bool bVar4;
  short sVar5;
  char cVar6;
  undefined1 uVar7;
  byte bVar8;
  ushort uVar9;
  short sVar10;
  undefined2 uVar11;
  ushort uVar12;
  short sVar13;
  
  sVar5 = v_cam_struct_ptr;
  sVar13 = v_cam_param_ptr;
  if ((v_cam_struct_ptr == -0x2bf4) || ((v_cam_in_struct != '\0' && (v_cam_struct_ptr == -0x2ac0))))
  {
    v_idle_cl_flags = v_idle_cl_flags & 0xefff;
  }
  else {
    v_idle_cl_flags = v_idle_cl_flags | 0x1000;
  }
  uVar12 = v_cam_struct_ptr + 0x1c;
  if (*(char *)((uint3)(uVar12 & 0x3fff) + 0x70000) != v_cam_ctrl_reason) {
    if (_v_cam_ctrl_reason == 3) {
      v_idle_cl_flags = v_idle_cl_flags & 0xf7ff;
    }
    else if (((_v_cam_ctrl_reason == 1) || (_v_cam_ctrl_reason == 7)) || (_v_cam_ctrl_reason == 0xe)
            ) {
      DAT_00f668 = 0;
      v_idle_cl_flags = v_idle_cl_flags & 0xf27f;
      *(undefined1 *)((uint3)(v_cam_struct_ptr + 0x1dU & 0x3fff) + 0x70000) = 0;
    }
  }
  *(char *)((uint3)(uVar12 & 0x3fff) + 0x70000) = v_cam_ctrl_reason;
  switch(v_cam_ctrl_state) {
  case 0:
    *(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)((ushort)param_1 & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    if (*(char *)((uint3)(sVar5 + 3U & 0x3fff) + 0x70000) == '\0') {
      *(undefined1 *)((uint3)(sVar5 + 0x15U & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000);
    }
    break;
  case 1:
    if (*(char *)((uint3)(sVar5 + 3U & 0x3fff) + 0x70000) == '\0') {
      *(undefined1 *)((uint3)(sVar5 + 0x15U & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000);
      if (DAT_00c943 == '\0') goto LAB_0bd36a;
      uVar7 = lib_clamp_s16((ushort)*(byte *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000) +
                            *(short *)((uint3)(sVar5 + 0xcU & 0x3fff) + 0x70000),0,0xff);
      *(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000) = uVar7;
    }
    else if (DAT_00c943 == '\0') {
LAB_0bd36a:
      *(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000) =
           *(undefined1 *)
            ((uint3)(*(ushort *)((uint3)((ushort)param_1 & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    }
    else {
LAB_0bd346:
      uVar7 = lib_clamp_s16((ushort)*(byte *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000) +
                            *(short *)((uint3)(sVar5 + 0xcU & 0x3fff) + 0x70000) +
                            (short)*(char *)((uint3)(sVar5 + 0x11U & 0x3fff) + 0x70000),0,0xff);
      *(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000) = uVar7;
    }
    break;
  case 2:
    if (*(char *)((uint3)(sVar5 + 3U & 0x3fff) + 0x70000) == '\0') {
      uVar7 = lib_clamp_s16((ushort)*(byte *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000) +
                            *(short *)((uint3)(sVar5 + 0xcU & 0x3fff) + 0x70000),0,0xff);
      *(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000) = uVar7;
      *(undefined1 *)((uint3)(sVar5 + 0x15U & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000);
    }
    else {
      uVar7 = lib_clamp_s16((ushort)*(byte *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000) +
                            *(short *)((uint3)(sVar5 + 0xcU & 0x3fff) + 0x70000) +
                            (short)*(char *)((uint3)(sVar5 + 0x11U & 0x3fff) + 0x70000),0,0xff);
      *(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000) = uVar7;
    }
    *(undefined1 *)((uint3)(sVar13 + 0x30U & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000);
    uVar7 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000),
                           *(ushort *)((uint3)(sVar5 + 0x20U & 0x3fff) + 0x70000) >> 8);
    *(undefined1 *)((uint3)(sVar5 + 0x1fU & 0x3fff) + 0x70000) = uVar7;
    lib_axis_set_a_u8(0x1a2,0x1d,*(undefined1 *)((uint3)(sVar5 + 0x1fU & 0x3fff) + 0x70000));
    sVar10 = lib_split1d_u8(*(undefined2 *)((uint3)((ushort)(param_1 + 2) & 0x3fff) + 0x70000),
                            *(undefined2 *)((uint3)((ushort)(param_1 + 3) & 0x3fff) + 0x70000));
    uVar11 = lib_lerp_u16(*(undefined2 *)((uint3)(sVar5 + 0x20U & 0x3fff) + 0x70000),
                          (ushort)*(byte *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000) << 8,
                          sVar10 << 8);
    *(undefined2 *)((uint3)(sVar5 + 0x20U & 0x3fff) + 0x70000) = uVar11;
    bVar4 = true;
    bVar8 = lib_absdiff_u8(v_ect,DAT_00c942);
    if (c_cam_readapt_dect_min <= bVar8) {
      v_idle_cl_flags = v_idle_cl_flags | 0x400;
    }
    if (v_cam_in_struct == '\0') {
      bVar8 = lib_sub_sat_u8(c_cam_in_park,c_cam_err_deadband._1_1_);
      if (bVar8 < v_cam_in_tgt) {
        bVar4 = true;
      }
      else {
        bVar4 = false;
      }
    }
    if (v_cam_ex_struct == '\0') {
      bVar8 = lib_sub_sat_u8(c_cam_ex_park,c_cam_err_deadband._1_1_);
      if ((bVar8 < v_cam_ex_tgt) && (bVar4)) {
        bVar4 = true;
      }
      else {
        bVar4 = false;
      }
    }
    if ((((c_cam_readapt_dwell_100ms == 0) || ((v_eng_flags2 & 0x400) != 0)) || (!bVar4)) ||
       (((v_idle_cl_flags & 0x400) == 0 || ((v_idle_cl_flags & 0x200) != 0)))) {
      v_idle_cl_flags = v_idle_cl_flags & 0xf5ff;
      DAT_00f668 = 0;
    }
    else if ((v_idle_cl_flags & 0x800) == 0) {
      if (c_cam_readapt_dwell_100ms == 0) {
        v_idle_cl_flags = v_idle_cl_flags | 0x100;
      }
      else {
        v_idle_cl_flags = v_idle_cl_flags | 0x800;
        DAT_00f668 = (ushort)c_cam_readapt_dwell_100ms;
      }
    }
    if (((*(char *)((uint3)(sVar5 + 3U & 0x3fff) + 0x70000) != '\0') &&
        (((*(char *)((uint3)(sVar5 + 0xf2U & 0x3fff) + 0x70000) != '\0' ||
          ((uVar12 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar5 + 0x17U & 0x3fff) + 0x70000),
                                    *(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000)),
           (byte)((uVar12 & 0xff) >> 1) <= c_cam_drift_stab_half &&
           ((*(short *)((uint3)(sVar5 + 0x36U & 0x3fff) + 0x70000) == 1 ||
            (*(short *)((uint3)(sVar5 + 0x36U & 0x3fff) + 0x70000) == 2)))))) &&
         (*(char *)((uint3)(*(ushort *)((uint3)(sVar5 + 0xe2U & 0x3fff) + 0x70000) & 0x3fff) +
                   0x70000) == '\0')))) &&
       (*(char *)((uint3)(*(ushort *)((uint3)(sVar5 + 0xe4U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000
                 ) == '\0')) {
      cVar6 = lib_sub_u8_sat_s8(*(undefined1 *)((uint3)(sVar5 + 0x16U & 0x3fff) + 0x70000),
                                *(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000));
      uVar11 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar5 + 0x10U & 0x3fff) + 0x70000),
                               (short)cVar6 * (ushort)c_cam_drift_i_gain);
      *(undefined2 *)((uint3)(sVar5 + 0x10U & 0x3fff) + 0x70000) = uVar11;
    }
    if (sVar13 == -0x2afc) {
      *(undefined2 *)
       ((uint3)(*(ushort *)((uint3)(sVar5 + 0xeU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)(sVar5 + 0x10U & 0x3fff) + 0x70000);
    }
    if (sVar13 != -0x29c8) goto switchD_0bcc0c_default;
    goto LAB_0bd2ce;
  case 3:
    if (*(char *)((uint3)(sVar5 + 3U & 0x3fff) + 0x70000) != '\0') {
      if ((((v_cam_flags & 0x100) == 0) && ((v_flt_present_bits & 2) == 0)) && (DAT_00c943 != '\0'))
      goto LAB_0bd346;
      goto LAB_0bd36a;
    }
    if (((v_cam_flags & 0x100) == 0) && ((v_flt_present_bits & 2) == 0)) {
      *(undefined1 *)((uint3)(sVar5 + 0x15U & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000);
      if (DAT_00c943 == '\0') goto LAB_0bd36a;
      uVar11 = lib_add_u16_s16_sat_u16
                         (*(undefined1 *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000),
                          *(undefined2 *)((uint3)(sVar5 + 0xcU & 0x3fff) + 0x70000));
      uVar7 = lib_u16_to_u8_sat(uVar11);
      *(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000) = uVar7;
    }
    else {
      uVar7 = *(undefined1 *)
               ((uint3)(*(ushort *)((uint3)((ushort)param_1 & 0x3fff) + 0x70000) & 0x3fff) + 0x70000
               );
      *(undefined1 *)((uint3)(sVar5 + 0x15U & 0x3fff) + 0x70000) = uVar7;
      *(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000) = uVar7;
    }
    break;
  case 4:
    uVar12 = sVar5 + 0x1b;
    if (*(byte *)((uint3)(uVar12 & 0x3fff) + 0x70000) < 2) {
      *(char *)((uint3)(uVar12 & 0x3fff) + 0x70000) =
           *(char *)((uint3)(uVar12 & 0x3fff) + 0x70000) + '\x01';
    }
    else {
      if (((c_cam_park_learn_ect_min < v_ect) && (c_cam_park_learn_oil_min < v_oil_temp)) &&
         (v_rpm32 < c_cam_park_learn_rpm_max)) {
        if ((*(char *)((uint3)(*(ushort *)((uint3)(sVar5 + 0xe2U & 0x3fff) + 0x70000) & 0x3fff) +
                      0x70000) == '\0') &&
           (*(char *)((uint3)(*(ushort *)((uint3)(sVar5 + 0xe4U & 0x3fff) + 0x70000) & 0x3fff) +
                     0x70000) == '\0')) {
          *(undefined1 *)((uint3)(sVar5 + 0x22U & 0x3fff) + 0x70000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)((ushort)(param_1 + 1) & 0x3fff) + 0x70000) & 0x3fff) +
                0x70000);
          *(undefined1 *)((uint3)(sVar5 + 0x23U & 0x3fff) + 0x70000) =
               (undefined1)c_cam_err_deadband;
          *(undefined1 *)((uint3)(sVar5 + 0x24U & 0x3fff) + 0x70000) = c_cam_in_park_learn_tol._1_1_
          ;
          *(undefined1 *)((uint3)(sVar13 + 0x32U & 0x3fff) + 0x70000) = (undefined1)c_cam_park_pt1_k
          ;
          *(undefined1 *)((uint3)(sVar13 + 0x33U & 0x3fff) + 0x70000) = c_cam_park_i_gain;
        }
        else {
          *(undefined1 *)((uint3)(sVar5 + 0x22U & 0x3fff) + 0x70000) = 0xff;
          *(undefined1 *)((uint3)(sVar5 + 0x23U & 0x3fff) + 0x70000) = 0xff;
          *(undefined1 *)((uint3)(sVar5 + 0x24U & 0x3fff) + 0x70000) = 0xff;
          *(undefined1 *)((uint3)(sVar13 + 0x32U & 0x3fff) + 0x70000) = 0;
          *(undefined1 *)((uint3)(sVar13 + 0x33U & 0x3fff) + 0x70000) = 0;
        }
        if (*(char *)((uint3)(sVar5 + 3U & 0x3fff) + 0x70000) == '\0') {
          uVar12 = sVar5 + 0x1d;
          if (*(char *)((uint3)(uVar12 & 0x3fff) + 0x70000) == '\0') {
            *(undefined1 *)((uint3)(uVar12 & 0x3fff) + 0x70000) = 1;
            *(undefined1 *)((uint3)(sVar5 + 0x14U & 0x3fff) + 0x70000) =
                 *(undefined1 *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000);
            uVar7 = lib_map1d_u8_x8(0x9bac,v_rpm32);
            *(undefined1 *)((uint3)(sVar5 + 0x25U & 0x3fff) + 0x70000) = uVar7;
          }
          if (*(byte *)((uint3)(uVar12 & 0x3fff) + 0x70000) <=
              *(byte *)((uint3)(sVar5 + 0x25U & 0x3fff) + 0x70000)) {
            bVar8 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar5 + 0x14U & 0x3fff) + 0x70000),
                                   *(undefined1 *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000));
            if (*(byte *)((uint3)(sVar5 + 0x22U & 0x3fff) + 0x70000) < bVar8) {
              *(undefined1 *)((uint3)(sVar5 + 0x13U & 0x3fff) + 0x70000) = 0;
              *(undefined1 *)((uint3)(uVar12 & 0x3fff) + 0x70000) = 0;
            }
            else {
              *(undefined1 *)((uint3)(sVar5 + 0x13U & 0x3fff) + 0x70000) = 1;
            }
            if ((*(char *)((uint3)(sVar5 + 0x13U & 0x3fff) + 0x70000) == '\0') ||
               (uVar9 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000),
                                       *(undefined1 *)((uint3)(sVar5 + 0x19U & 0x3fff) + 0x70000)),
               *(byte *)((uint3)(sVar5 + 0x23U & 0x3fff) + 0x70000) < (byte)((uVar9 & 0xff) >> 1)))
            {
              *(undefined1 *)((uint3)(sVar5 + 0x1eU & 0x3fff) + 0x70000) = 0;
            }
            else {
              uVar11 = lib_lerp_u16(**(undefined2 **)((uint3)(sVar5 + 8U & 0x3fff) + 0x70000),
                                    (ushort)*(byte *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000) << 8,
                                    (ushort)*(byte *)((uint3)(sVar13 + 0x32U & 0x3fff) + 0x70000) <<
                                    8);
              *(undefined2 *)
               ((uint3)(*(ushort *)((uint3)(sVar5 + 8U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000) =
                   uVar11;
              *(undefined1 *)((uint3)(sVar5 + 0x1eU & 0x3fff) + 0x70000) = 1;
            }
          }
          if (*(byte *)((uint3)(sVar5 + 0x25U & 0x3fff) + 0x70000) <=
              *(byte *)((uint3)(uVar12 & 0x3fff) + 0x70000)) {
            bVar8 = lib_sub_sat_u8(*(undefined1 *)
                                    ((uint3)(*(ushort *)
                                              ((uint3)((ushort)param_1 & 0x3fff) + 0x70000) & 0x3fff
                                            ) + 0x70000),c_cam_full_travel_band._1_1_);
            psVar2 = (short *)(sVar5 + 8);
            if (bVar8 <= *(byte *)((uint3)(*(short *)((uint3)((ushort)psVar2 & 0x3fff) + 0x70000) +
                                           1U & 0x3fff) + 0x70000)) {
              bVar8 = lib_add_sat_u8(*(undefined1 *)
                                      ((uint3)(*(ushort *)
                                                ((uint3)((ushort)param_1 & 0x3fff) + 0x70000) &
                                              0x3fff) + 0x70000),c_cam_full_travel_band._1_1_);
              pbVar3 = (byte *)(*(short *)((uint3)((ushort)psVar2 & 0x3fff) + 0x70000) + 1);
              if (*pbVar3 <= bVar8) {
                *(ushort *)((uint3)(sVar5 + 0xcU & 0x3fff) + 0x70000) =
                     (ushort)*(byte *)((uint3)(*(ushort *)
                                                ((uint3)((ushort)param_1 & 0x3fff) + 0x70000) &
                                              0x3fff) + 0x70000) -
                     (ushort)*(byte *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x70000);
                goto LAB_0bce00;
              }
            }
            bVar8 = *(byte *)((uint3)(*psVar2 + 1U & 0x3fff) + 0x70000);
            pbVar1 = *(byte **)((uint3)((ushort)param_1 & 0x3fff) + 0x70000);
            if (bVar8 == *pbVar1 || bVar8 < *pbVar1) {
              *(ushort *)((uint3)(sVar5 + 0xcU & 0x3fff) + 0x70000) =
                   (ushort)c_cam_full_travel_band._1_1_;
            }
            else {
              *(ushort *)((uint3)(sVar5 + 0xcU & 0x3fff) + 0x70000) =
                   -(ushort)c_cam_full_travel_band._1_1_;
            }
          }
        }
LAB_0bce00:
        uVar12 = v_idle_cl_flags;
        if (*(char *)((uint3)(sVar5 + 3U & 0x3fff) + 0x70000) != '\0') {
          uVar9 = sVar5 + 0x1d;
          if (((*(char *)((uint3)(uVar9 & 0x3fff) + 0x70000) != '\0') &&
              (*(byte *)((uint3)(uVar9 & 0x3fff) + 0x70000) <=
               *(byte *)((uint3)(sVar5 + 0x25U & 0x3fff) + 0x70000))) &&
             (*(char *)((uint3)(sVar5 + 0x1eU & 0x3fff) + 0x70000) != '\0')) {
            uVar12 = sVar5 + 0x11;
            if (*(char *)((uint3)(uVar12 & 0x3fff) + 0x70000) == -0x80) {
              *(undefined1 *)((uint3)(uVar12 & 0x3fff) + 0x70000) = 0x81;
            }
            cVar6 = lib_sub_u8_sat_s8(*(undefined1 *)((uint3)(sVar5 + 0x18U & 0x3fff) + 0x70000),
                                      *(undefined1 *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000));
            cVar6 = lib_add_sat_s8((short)cVar6,
                                   (short)-*(char *)((uint3)(uVar12 & 0x3fff) + 0x70000));
            uVar11 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar5 + 0x10U & 0x3fff) + 0x70000),
                                     (short)cVar6 *
                                     (ushort)*(byte *)((uint3)(sVar13 + 0x33U & 0x3fff) + 0x70000));
            *(undefined2 *)((uint3)(sVar5 + 0x10U & 0x3fff) + 0x70000) = uVar11;
            if (*(char *)((uint3)(uVar9 & 0x3fff) + 0x70000) != -1) {
              *(char *)((uint3)(uVar9 & 0x3fff) + 0x70000) =
                   *(char *)((uint3)(uVar9 & 0x3fff) + 0x70000) + '\x01';
            }
          }
          uVar12 = v_idle_cl_flags;
          if ((v_idle_cl_flags & 0x1000) == 0) {
            bVar4 = true;
            if ((v_cam_in_struct == '\0') && ((ushort)DAT_00d429 < DAT_00d431 + 1)) {
              bVar4 = false;
            }
            if (v_cam_ex_struct == '\0') {
              if (((ushort)DAT_00d55d < DAT_00d565 + 1) || (!bVar4)) {
                bVar4 = false;
              }
              else {
                bVar4 = true;
              }
            }
            if (bVar4) {
              DAT_00c942 = v_ect;
              if (v_cam_in_struct == '\0') {
                DAT_00d429 = 0;
              }
              if (v_cam_ex_struct == '\0') {
                DAT_00d55d = 0;
              }
              if (_v_cam_ctrl_reason == 0xc) {
                DAT_00c943 = '\x01';
                uVar12 = v_idle_cl_flags & 0xfb7f | ((PSW & 8) >> 3 ^ 1) << 7;
              }
              else {
                uVar12 = v_idle_cl_flags & 0xfbff;
                if (_v_cam_ctrl_reason == 5) {
                  uVar12 = v_idle_cl_flags & 0xfaff;
                }
              }
            }
            else {
              pbVar3 = (byte *)(sVar5 + 0x25);
              if (((ushort)*(byte *)((uint3)(uVar9 & 0x3fff) + 0x70000) <
                   *(byte *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x70000) + 1) &&
                 (bVar8 = lib_map1d_u8_x8(0x9bac,v_rpm32), uVar12 = v_idle_cl_flags,
                 bVar8 != *pbVar3 && *pbVar3 <= bVar8)) {
                uVar7 = lib_map1d_u8_x8(0x9bac,v_rpm32);
                *(undefined1 *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x70000) = uVar7;
                uVar12 = v_idle_cl_flags;
              }
            }
          }
        }
        v_idle_cl_flags = uVar12;
        if (*(char *)((uint3)(sVar5 + 3U & 0x3fff) + 0x70000) == '\0') {
          *(undefined1 *)((uint3)(sVar5 + 0x15U & 0x3fff) + 0x70000) =
               *(undefined1 *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000);
          if (DAT_00c943 == '\0') {
            *(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000) =
                 *(undefined1 *)
                  ((uint3)(*(ushort *)((uint3)((ushort)param_1 & 0x3fff) + 0x70000) & 0x3fff) +
                  0x70000);
          }
          else {
            uVar7 = lib_clamp_s16(((ushort)*(byte *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000) +
                                  (ushort)*(byte *)((uint3)(*(ushort *)
                                                             ((uint3)((ushort)param_1 & 0x3fff) +
                                                             0x70000) & 0x3fff) + 0x70000)) -
                                  (ushort)*(byte *)((uint3)(*(short *)((uint3)(sVar5 + 8U & 0x3fff)
                                                                      + 0x70000) + 1U & 0x3fff) +
                                                   0x70000),0,0xff);
            *(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000) = uVar7;
          }
        }
        else if (_v_cam_ctrl_reason == 5) {
          uVar7 = lib_clamp_s16((((ushort)*(byte *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000) +
                                 (ushort)*(byte *)((uint3)(*(ushort *)
                                                            ((uint3)((ushort)param_1 & 0x3fff) +
                                                            0x70000) & 0x3fff) + 0x70000)) -
                                (ushort)*(byte *)((uint3)(*(short *)((uint3)(sVar5 + 8U & 0x3fff) +
                                                                    0x70000) + 1U & 0x3fff) +
                                                 0x70000)) +
                                (short)*(char *)((uint3)(sVar5 + 0x11U & 0x3fff) + 0x70000),0,0xff);
          *(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000) = uVar7;
        }
        uVar12 = sVar5 + 0x12;
        *(undefined1 *)((uint3)(sVar13 + 0x30U & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)(uVar12 & 0x3fff) + 0x70000);
        uVar7 = lib_absdiff_u8(*(undefined1 *)((uint3)(uVar12 & 0x3fff) + 0x70000),
                               *(ushort *)((uint3)(sVar5 + 0x20U & 0x3fff) + 0x70000) >> 8);
        *(undefined1 *)((uint3)(sVar5 + 0x1fU & 0x3fff) + 0x70000) = uVar7;
        lib_axis_set_a_u8(0x1a2,0x1d,*(undefined1 *)((uint3)(sVar5 + 0x1fU & 0x3fff) + 0x70000));
        sVar10 = lib_split1d_u8(*(undefined2 *)((uint3)((ushort)(param_1 + 2) & 0x3fff) + 0x70000),
                                *(undefined2 *)((uint3)((ushort)(param_1 + 3) & 0x3fff) + 0x70000));
        uVar11 = lib_lerp_u16(*(undefined2 *)((uint3)(sVar5 + 0x20U & 0x3fff) + 0x70000),
                              (ushort)*(byte *)((uint3)(uVar12 & 0x3fff) + 0x70000) << 8,sVar10 << 8
                             );
        *(undefined2 *)((uint3)(sVar5 + 0x20U & 0x3fff) + 0x70000) = uVar11;
      }
      else {
        bVar8 = lib_absdiff_u8(*(undefined1 *)
                                ((uint3)(*(short *)((uint3)(sVar5 + 8U & 0x3fff) + 0x70000) + 1U &
                                        0x3fff) + 0x70000),
                               *(undefined1 *)
                                ((uint3)(*(ushort *)((uint3)((ushort)param_1 & 0x3fff) + 0x70000) &
                                        0x3fff) + 0x70000));
        if (c_cam_full_travel_band._1_1_ < bVar8) {
          bVar8 = *(byte *)((uint3)(*(short *)((uint3)(sVar5 + 8U & 0x3fff) + 0x70000) + 1U & 0x3fff
                                   ) + 0x70000);
          pbVar1 = *(byte **)((uint3)((ushort)param_1 & 0x3fff) + 0x70000);
          if (bVar8 == *pbVar1 || bVar8 < *pbVar1) {
            *(ushort *)((uint3)(sVar5 + 0xcU & 0x3fff) + 0x70000) =
                 (ushort)c_cam_full_travel_band._1_1_;
          }
          else {
            *(ushort *)((uint3)(sVar5 + 0xcU & 0x3fff) + 0x70000) =
                 -(ushort)c_cam_full_travel_band._1_1_;
          }
        }
        else {
          *(ushort *)((uint3)(sVar5 + 0xcU & 0x3fff) + 0x70000) =
               (ushort)*(byte *)((uint3)(*(ushort *)((uint3)((ushort)param_1 & 0x3fff) + 0x70000) &
                                        0x3fff) + 0x70000) -
               (ushort)*(byte *)((uint3)(*(short *)((uint3)(sVar5 + 8U & 0x3fff) + 0x70000) + 1U &
                                        0x3fff) + 0x70000);
        }
        DAT_00c943 = '\x01';
        v_idle_cl_flags = v_idle_cl_flags & 0xfeff | 0x80;
      }
      if ((_v_cam_ctrl_reason == 5) &&
         ((bVar8 = lib_sub_sat_u8(*(undefined1 *)((uint3)(*param_1 & 0x3fff) + 0x70000),
                                  c_cam_err_deadband._1_1_),
          *(byte *)((uint3)(sVar13 + 4U & 0x3fff) + 0x70000) < bVar8 ||
          (((*(char *)((uint3)(sVar5 + 0x13U & 0x3fff) + 0x70000) == '\0' &&
            (*(char *)((uint3)(sVar5 + 3U & 0x3fff) + 0x70000) == '\0')) ||
           (uVar12 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar5 + 0x19U & 0x3fff) + 0x70000),
                                    *(undefined1 *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000)),
           *(byte *)((uint3)(sVar5 + 0x24U & 0x3fff) + 0x70000) <= (byte)((uVar12 & 0xff) >> 1))))))
         ) {
        v_idle_cl_flags = v_idle_cl_flags & 0xfeff | 0x200;
        if (v_cam_in_struct == '\0') {
          DAT_00d429 = 0;
        }
        if (v_cam_ex_struct == '\0') {
          DAT_00d55d = 0;
        }
      }
    }
    if (sVar13 == -0x2afc) {
      *(undefined2 *)((uint3)(sVar5 + 10U & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)(sVar5 + 0xcU & 0x3fff) + 0x70000);
      *(undefined2 *)
       ((uint3)(*(ushort *)((uint3)(sVar5 + 0xeU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)(sVar5 + 0x10U & 0x3fff) + 0x70000);
    }
    if (sVar13 != -0x29c8) goto switchD_0bcc0c_default;
    *(short *)((uint3)(sVar5 + 10U & 0x3fff) + 0x70000) =
         -*(short *)((uint3)(sVar5 + 0xcU & 0x3fff) + 0x70000);
LAB_0bd2ce:
    uVar12 = sVar5 + 0x10;
    if (*(short *)((uint3)(uVar12 & 0x3fff) + 0x70000) == -0x8000) {
      *(undefined2 *)((uint3)(uVar12 & 0x3fff) + 0x70000) = 0x8001;
    }
    *(short *)((uint3)(*(ushort *)((uint3)(sVar5 + 0xeU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000) =
         -*(short *)((uint3)(uVar12 & 0x3fff) + 0x70000);
  default:
    goto switchD_0bcc0c_default;
  }
  uVar12 = sVar5 + 0x12;
  *(undefined1 *)((uint3)(sVar13 + 0x30U & 0x3fff) + 0x70000) =
       *(undefined1 *)((uint3)(uVar12 & 0x3fff) + 0x70000);
  uVar7 = lib_absdiff_u8(*(undefined1 *)((uint3)(uVar12 & 0x3fff) + 0x70000),
                         *(ushort *)((uint3)(sVar5 + 0x20U & 0x3fff) + 0x70000) >> 8);
  *(undefined1 *)((uint3)(sVar5 + 0x1fU & 0x3fff) + 0x70000) = uVar7;
  lib_axis_set_a_u8(0x1a2,0x1d,*(undefined1 *)((uint3)(sVar5 + 0x1fU & 0x3fff) + 0x70000));
  sVar13 = lib_split1d_u8(*(undefined2 *)((uint3)((ushort)(param_1 + 2) & 0x3fff) + 0x70000),
                          *(undefined2 *)((uint3)((ushort)(param_1 + 3) & 0x3fff) + 0x70000));
  uVar11 = lib_lerp_u16(*(undefined2 *)((uint3)(sVar5 + 0x20U & 0x3fff) + 0x70000),
                        (ushort)*(byte *)((uint3)(uVar12 & 0x3fff) + 0x70000) << 8,sVar13 << 8);
  *(undefined2 *)((uint3)(sVar5 + 0x20U & 0x3fff) + 0x70000) = uVar11;
switchD_0bcc0c_default:
  *(undefined1 *)((uint3)(sVar5 + 0x17U & 0x3fff) + 0x70000) =
       *(undefined1 *)((uint3)(sVar5 + 0x16U & 0x3fff) + 0x70000);
  *(undefined1 *)((uint3)(sVar5 + 0x16U & 0x3fff) + 0x70000) =
       *(undefined1 *)((uint3)(sVar5 + 0x12U & 0x3fff) + 0x70000);
  *(undefined1 *)((uint3)(sVar5 + 0x19U & 0x3fff) + 0x70000) =
       *(undefined1 *)((uint3)(sVar5 + 0x18U & 0x3fff) + 0x70000);
  *(undefined1 *)((uint3)(sVar5 + 0x18U & 0x3fff) + 0x70000) =
       *(undefined1 *)((uint3)(sVar5 + 2U & 0x3fff) + 0x70000);
  return;
}


/* ---- disassembly ----
0bcb90  mov [-r0],r9
0bcb92  mov [-r0],r8
0bcb94  mov [-r0],r7
0bcb96  mov [-r0],r6
0bcb98  mov r7,r12
0bcb9a  mov r8,0xd676
0bcb9e  mov r9,0xd674
0bcba2  cmp r8,#0xd40c
0bcba6  jmpr cc_EQ,0x0bcbb4
0bcba8  movb RL1,0xd40c
0bcbac  jmpr cc_EQ,0x0bcbb8
0bcbae  cmp r8,#0xd540
0bcbb2  jmpr cc_NE,0x0bcbb8
0bcbb4  LAB_0bcbb4: bclr 0xfd4e.0xc
0bcbb6  jmpr cc_UC,0x0bcbba
0bcbb8  LAB_0bcbb8: bset 0xfd4e.0xc
0bcbba  LAB_0bcbba: mov r12,r8
0bcbbc  add r12,#0x1c
0bcbc0  movb RL6,[r12]
0bcbc2  movb RL1,0xd3ec
0bcbc6  cmpb RL6,RL1
0bcbc8  jmpr cc_EQ,0x0bcbf6
0bcbca  mov r6,0xd3ec
0bcbce  cmp r6,#0x3
0bcbd0  jmpr cc_EQ,0x0bcbf4
0bcbd2  cmp r6,#0x1
0bcbd4  jmpr cc_EQ,0x0bcbe0
0bcbd6  cmp r6,#0x7
0bcbd8  jmpr cc_EQ,0x0bcbe0
0bcbda  cmp r6,#0xe
0bcbde  jmpr cc_NE,0x0bcbf6
0bcbe0  LAB_0bcbe0: bclr 0xfd4e.0xb
0bcbe2  mov 0xf668,0xff1c
0bcbe6  bclr 0xfd4e.0xa
0bcbe8  bclr 0xfd4e.0x8
0bcbea  bclr 0xfd4e.0x7
0bcbec  movb RL6,#0x0
0bcbee  movb [r8+#0x1d],RL6
0bcbf2  jmpr cc_UC,0x0bcbf6
0bcbf4  LAB_0bcbf4: bclr 0xfd4e.0xb
0bcbf6  LAB_0bcbf6: movb [r12],0xd3ec
0bcbfa  mov r6,0xd3ea
0bcbfe  cmp r6,#0x4
0bcc00  jmpa cc_UGT,0x0bd3e2
0bcc04  shl r6,#0x1
0bcc06  add r6,#0x9bc4
0bcc0a  mov r6,[r6]
0bcc0c  switchD: jmpi cc_UC,[r6]
0bcc0e  caseD_1: movb RL6,[r8+#0x3]
0bcc12  jmpr cc_NE,0x0bcc42
0bcc14  mov r12,r8
0bcc16  add r12,#0x2
0bcc18  movb RL6,[r12]
0bcc1a  movb [r8+#0x15],RL6
0bcc1e  movb RL6,0xc943
0bcc22  jmpa cc_EQ,0x0bd36a
0bcc26  movb RL1,[r12]
0bcc28  movbz r12,RL1
0bcc2a  mov r13,[r8+#0xc]
0bcc2e  add r12,r13
0bcc30  mov r13,#0x0
0bcc32  mov r14,#0xff
0bcc36  calls 0x0a4756
0bcc3a  movb [r8+#0x12],RL4
0bcc3e  jmpa cc_UC,0x0bd38a
0bcc42  LAB_0bcc42: movb RL6,0xc943
0bcc46  jmpa cc_NE,0x0bd346
0bcc4a  jmpa cc_UC,0x0bd36a
0bcc4e  caseD_4: mov r12,r8
0bcc50  add r12,#0x1b
0bcc54  movb RL6,[r12]
0bcc56  cmpb RL6,#0x2
0bcc58  jmpa cc_C,0x0bd0de
0bcc5c  movb RL6,0xcb55
0bcc60  cmpb RL6,0x373
0bcc64  jmpa cc_ULE,0x0bd020
0bcc68  movb RL1,0xcb19
0bcc6c  cmpb RL1,0x3c6
0bcc70  jmpa cc_ULE,0x0bd020
0bcc74  movb RL2,0xcada
0bcc78  cmpb RL2,0x24b
0bcc7c  jmpa cc_NC,0x0bd020
0bcc80  mov r12,[r8+#0xe2]
0bcc84  movb RL3,[r12]
0bcc86  cmpb RL3,#0x0
0bcc88  jmpr cc_NE,0x0bccc0
0bcc8a  mov r12,[r8+#0xe4]
0bcc8e  movb RL3,[r12]
0bcc90  cmpb RL3,#0x0
0bcc92  jmpr cc_NE,0x0bccc0
0bcc94  mov r12,[r7+#0x2]
0bcc98  movb RL3,[r12]
0bcc9a  movb [r8+#0x22],RL3
0bcc9e  movb RL6,0xf3
0bcca2  movb [r8+#0x23],RL6
0bcca6  movb RL6,0x10e
0bccaa  movb [r8+#0x24],RL6
0bccae  movb RL6,0x131
0bccb2  movb [r9+#0x32],RL6
0bccb6  movb RL6,0x129
0bccba  movb [r9+#0x33],RL6
0bccbe  jmpr cc_UC,0x0bccda
0bccc0  LAB_0bccc0: movb RL6,#0xff
0bccc4  movb [r8+#0x22],RL6
0bccc8  movb [r8+#0x23],RL6
0bcccc  movb [r8+#0x24],RL6
0bccd0  movb RL1,#0x0
0bccd2  movb [r9+#0x32],RL1
0bccd6  movb [r9+#0x33],RL1
0bccda  LAB_0bccda: movb RL6,[r8+#0x3]
0bccde  jmpa cc_NE,0x0bce00
0bcce2  mov r6,r8
0bcce4  add r6,#0x1d
0bcce8  movb RL1,[r6]
0bccea  jmpr cc_NE,0x0bcd08
0bccec  movb RL1,#0x1
0bccee  movb [r6],RL1
0bccf0  movb RL2,[r8+#0x2]
0bccf4  movb [r8+#0x14],RL2
0bccf8  mov r12,#0x9bac
0bccfc  movbz r13,0xcada
0bcd00  calls 0x0a349a
0bcd04  movb [r8+#0x25],RL4
0bcd08  LAB_0bcd08: movb RL1,[r6]
0bcd0a  movb RL2,[r8+#0x25]
0bcd0e  cmpb RL1,RL2
0bcd10  jmpa cc_UGT,0x0bcd8c
0bcd14  movb RL1,[r8+#0x14]
0bcd18  movbz r12,RL1
0bcd1a  movb RL1,[r8+#0x2]
0bcd1e  movbz r13,RL1
0bcd20  calls 0x0a4e82
0bcd24  movb RL1,[r8+#0x22]
0bcd28  cmpb RL4,RL1
0bcd2a  jmpr cc_UGT,0x0bcd34
0bcd2c  movb RL1,#0x1
0bcd2e  movb [r8+#0x13],RL1
0bcd32  jmpr cc_UC,0x0bcd3c
0bcd34  LAB_0bcd34: movb RL1,#0x0
0bcd36  movb [r8+#0x13],RL1
0bcd3a  movb [r6],RL1
0bcd3c  LAB_0bcd3c: movb RL1,[r8+#0x13]
0bcd40  jmpr cc_EQ,0x0bcd5e
0bcd42  movb RL1,[r8+#0x2]
0bcd46  movbz r12,RL1
0bcd48  movb RL1,[r8+#0x19]
0bcd4c  movbz r13,RL1
0bcd4e  calls 0x0a4e82
0bcd52  movbz r4,RL4
0bcd54  shr r4,#0x1
0bcd56  movb RL1,[r8+#0x23]
0bcd5a  cmpb RL4,RL1
0bcd5c  jmpr cc_ULE,0x0bcd66
0bcd5e  LAB_0bcd5e: movb RL1,#0x0
0bcd60  movb [r8+#0x1e],RL1
0bcd64  jmpr cc_UC,0x0bcd8c
0bcd66  LAB_0bcd66: mov r12,[r8+#0x8]
0bcd6a  mov r12,[r12]
0bcd6c  movb RL1,[r8+#0x2]
0bcd70  movbz r13,RL1
0bcd72  shl r13,#0x8
0bcd74  movb RL1,[r9+#0x32]
0bcd78  movbz r14,RL1
0bcd7a  shl r14,#0x8
0bcd7c  calls 0x0a438a
0bcd80  mov r12,[r8+#0x8]
0bcd84  mov [r12],r4
0bcd86  movb RL1,#0x1
0bcd88  movb [r8+#0x1e],RL1
0bcd8c  LAB_0bcd8c: movb RL6,[r6]
0bcd8e  movb RL1,[r8+#0x25]
0bcd92  cmpb RL6,RL1
0bcd94  jmpr cc_C,0x0bce00
0bcd96  mov r6,[r7]
0bcd98  movb RL6,[r6]
0bcd9a  movbz r12,RL6
0bcd9c  movbz r13,0xf8
0bcda0  calls 0x0a4e94
0bcda4  mov r6,r8
0bcda6  add r6,#0x8
0bcdaa  mov r12,[r6]
0bcdac  movb RL1,[r12+#0x1]
0bcdb0  cmpb RL4,RL1
0bcdb2  jmpr cc_UGT,0x0bcde0
0bcdb4  mov r12,[r7]
0bcdb6  movb RL1,[r12]
0bcdb8  movbz r12,RL1
0bcdba  movbz r13,0xf8
0bcdbe  calls 0x0a42ce
0bcdc2  mov r12,[r6]
0bcdc4  add r12,#0x1
0bcdc6  mov r1,r12
0bcdc8  cmpb RL4,[r1]
0bcdca  jmpr cc_C,0x0bcde0
0bcdcc  mov r6,[r7]
0bcdce  movb RL6,[r6]
0bcdd0  movbz r6,RL6
0bcdd2  mov r1,r12
0bcdd4  movb RL1,[r1]
0bcdd6  movbz r12,RL1
0bcdd8  sub r6,r12
0bcdda  mov [r8+#0xc],r6
0bcdde  jmpr cc_UC,0x0bce00
0bcde0  LAB_0bcde0: mov r6,[r6]
0bcde2  movb RL1,[r6+#0x1]
0bcde6  mov r2,[r7]
0bcde8  cmpb RL1,[r2]
0bcdea  jmpr cc_ULE,0x0bcdf8
0bcdec  movbz r6,0xf8
0bcdf0  neg r6
0bcdf2  mov [r8+#0xc],r6
0bcdf6  jmpr cc_UC,0x0bce00
0bcdf8  LAB_0bcdf8: movbz r6,0xf8
0bcdfc  mov [r8+#0xc],r6
0bce00  LAB_0bce00: movb RL6,[r8+#0x3]
0bce04  jmpa cc_EQ,0x0bcf40
0bce08  mov r12,r8
0bce0a  add r12,#0x1d
0bce0e  movb RL6,[r12]
0bce10  cmpb RL6,#0x0
0bce12  jmpr cc_ULE,0x0bce84
0bce14  movb RL6,[r12]
0bce16  movb RL1,[r8+#0x25]
0bce1a  cmpb RL6,RL1
0bce1c  jmpr cc_UGT,0x0bce84
0bce1e  movb RL6,[r8+#0x1e]
0bce22  jmpr cc_EQ,0x0bce84
0bce24  mov r13,r8
0bce26  add r13,#0x11
0bce2a  movb RL6,[r13]
0bce2c  cmpb RL6,#0x80
0bce30  jmpr cc_NE,0x0bce38
0bce32  movb RL6,#0x81
0bce36  movb [r13],RL6
0bce38  LAB_0bce38: mov r6,r12
0bce3a  mov [-r0],r13
0bce3c  movb RL1,[r8+#0x18]
0bce40  movbz r12,RL1
0bce42  movb RL1,[r8+#0x2]
0bce46  movbz r13,RL1
0bce48  calls 0x0a4e06
0bce4c  movbs r12,RL4
0bce4e  mov r13,[r0+]
0bce50  movb RL1,[r13]
0bce52  negb RL1
0bce54  movbs r13,RL1
0bce56  calls 0x0a4232
0bce5a  movbs r12,RL4
0bce5c  movb RL1,[r9+#0x33]
0bce60  movbz r13,RL1
0bce62  mul r12,r13
0bce64  mov r13,0xfe0e
0bce68  mov r12,[r8+#0x10]
0bce6c  calls 0x0a4270
0bce70  mov [r8+#0x10],r4
0bce74  mov r12,r6
0bce76  movb RL6,[r12]
0bce78  cmpb RL6,#0xff
0bce7c  jmpr cc_NC,0x0bce84
0bce7e  movb RL6,[r12]
0bce80  addb RL6,#0x1
0bce82  movb [r12],RL6
0bce84  LAB_0bce84: jb 0xfd4e.0xc,0x0bcf40
0bce88  movb RL6,#0x1
0bce8a  movb RL1,0xd40c
0bce8e  jmpr cc_NE,0x0bcea0
0bce90  movbz r13,0xd429
0bce94  movbz r14,0xd431
0bce98  add r14,#0x1
0bce9a  cmp r13,r14
0bce9c  jmpr cc_SGE,0x0bcea0
0bce9e  movb RL6,#0x0
0bcea0  LAB_0bcea0: movb RL1,0xd540
0bcea4  jmpr cc_NE,0x0bcebe
0bcea6  movbz r13,0xd55d
0bceaa  movbz r14,0xd565
0bceae  add r14,#0x1
0bceb0  cmp r13,r14
0bceb2  jmpr cc_SLT,0x0bcebc
0bceb4  cmpb RL6,#0x0
0bceb6  jmpr cc_EQ,0x0bcebc
0bceb8  movb RL6,#0x1
0bceba  jmpr cc_UC,0x0bcebe
0bcebc  LAB_0bcebc: movb RL6,#0x0
0bcebe  LAB_0bcebe: cmpb RL6,#0x0
0bcec0  jmpr cc_EQ,0x0bcf04
0bcec2  movb RL6,0xcb55
0bcec6  movb 0xc942,RL6
0bceca  bclr 0xfd4e.0xa
0bcecc  movb RL1,0xd40c
0bced0  jmpr cc_NE,0x0bced6
0bced2  movb 0xd429,0xff1c
0bced6  LAB_0bced6: movb RL6,0xd540
0bceda  jmpr cc_NE,0x0bcee0
0bcedc  movb 0xd55d,0xff1c
0bcee0  LAB_0bcee0: mov r6,0xd3ec
0bcee4  cmp r6,#0xc
0bcee8  jmpr cc_NE,0x0bcef8
0bceea  movb RL1,#0x1
0bceec  movb 0xc943,RL1
0bcef0  cmpb RL1,#0x0
0bcef2  bmovn 0xfd4e.0x7,0xff10.0x3
0bcef6  jmpr cc_UC,0x0bcf40
0bcef8  LAB_0bcef8: mov r6,0xd3ec
0bcefc  cmp r6,#0x5
0bcefe  jmpr cc_NE,0x0bcf40
0bcf00  bclr 0xfd4e.0x8
0bcf02  jmpr cc_UC,0x0bcf40
0bcf04  LAB_0bcf04: movb RL6,[r12]
0bcf06  movbz r6,RL6
0bcf08  mov r12,r8
0bcf0a  add r12,#0x25
0bcf0e  movb RL1,[r12]
0bcf10  movbz r13,RL1
0bcf12  add r13,#0x1
0bcf14  cmp r6,r13
0bcf16  jmpr cc_SGE,0x0bcf40
0bcf18  mov r6,r12
0bcf1a  mov r12,#0x9bac
0bcf1e  movbz r13,0xcada
0bcf22  calls 0x0a349a
0bcf26  mov r12,r6
0bcf28  mov r1,r12
0bcf2a  mov r12,r6
0bcf2c  cmpb RL4,[r1]
0bcf2e  jmpr cc_ULE,0x0bcf40
0bcf30  mov r6,r12
0bcf32  mov r12,#0x9bac
0bcf36  movbz r13,0xcada
0bcf3a  calls 0x0a349a
0bcf3e  movb [r6],RL4
0bcf40  LAB_0bcf40: movb RL6,[r8+#0x3]
0bcf44  jmpr cc_NE,0x0bcf88
0bcf46  mov r12,r8
0bcf48  add r12,#0x2
0bcf4a  movb RL6,[r12]
0bcf4c  movb [r8+#0x15],RL6
0bcf50  movb RL6,0xc943
0bcf54  jmpr cc_EQ,0x0bcf7e
0bcf56  mov r1,[r7]
0bcf58  movb RL1,[r1]
0bcf5a  movbz r13,RL1
0bcf5c  movb RL1,[r12]
0bcf5e  movbz r12,RL1
0bcf60  add r12,r13
0bcf62  mov r13,[r8+#0x8]
0bcf66  movb RL1,[r13+#0x1]
0bcf6a  movbz r13,RL1
0bcf6c  sub r12,r13
0bcf6e  mov r13,#0x0
0bcf70  mov r14,#0xff
0bcf74  calls 0x0a4756
0bcf78  movb [r8+#0x12],RL4
0bcf7c  jmpr cc_UC,0x0bcfc2
0bcf7e  LAB_0bcf7e: mov r6,[r7]
0bcf80  movb RL6,[r6]
0bcf82  movb [r8+#0x12],RL6
0bcf86  jmpr cc_UC,0x0bcfc2
0bcf88  LAB_0bcf88: mov r6,0xd3ec
0bcf8c  cmp r6,#0x5
0bcf8e  jmpr cc_NE,0x0bcfc2
0bcf90  mov r1,[r7]
0bcf92  movb RL1,[r1]
0bcf94  movbz r12,RL1
0bcf96  movb RL1,[r8+#0x2]
0bcf9a  mov r13,r12
0bcf9c  movbz r12,RL1
0bcf9e  add r12,r13
0bcfa0  mov r13,[r8+#0x8]
0bcfa4  movb RL1,[r13+#0x1]
0bcfa8  movbz r13,RL1
0bcfaa  sub r12,r13
0bcfac  movb RL1,[r8+#0x11]
0bcfb0  movbs r13,RL1
0bcfb2  add r12,r13
0bcfb4  mov r13,#0x0
0bcfb6  mov r14,#0xff
0bcfba  calls 0x0a4756
0bcfbe  movb [r8+#0x12],RL4
0bcfc2  LAB_0bcfc2: mov r6,r8
0bcfc4  add r6,#0x12
0bcfc8  movb RL1,[r6]
0bcfca  movbz r12,RL1
0bcfcc  mov r1,r12
0bcfce  movb [r9+#0x30],RL1
0bcfd2  movb RL1,[r6]
0bcfd4  movbz r12,RL1
0bcfd6  mov r13,[r8+#0x20]
0bcfda  shr r13,#0x8
0bcfdc  calls 0x0a4e82
0bcfe0  mov r12,r8
0bcfe2  add r12,#0x1f
0bcfe6  movb [r12],RL4
0bcfe8  mov r14,r12
0bcfea  mov r12,#0x1a2
0bcfee  mov r13,#0x1d
0bcff2  movb RL1,[r14]
0bcff4  movbz r14,RL1
0bcff6  calls 0x0a3002
0bcffa  mov r12,r7
0bcffc  add r12,#0x4
0bcffe  mov r14,r12
0bd000  mov r12,[r14+]
0bd002  mov r13,[r14]
0bd004  calls 0x0a3168
0bd008  movbz r14,RL4
0bd00a  shl r14,#0x8
0bd00c  mov r12,[r8+#0x20]
0bd010  movb RL6,[r6]
0bd012  movbz r13,RL6
0bd014  shl r13,#0x8
0bd016  calls 0x0a438a
0bd01a  mov [r8+#0x20],r4
0bd01e  jmpr cc_UC,0x0bd07e
0bd020  LAB_0bd020: mov r6,[r8+#0x8]
0bd024  movb RL1,[r6+#0x1]
0bd028  movbz r12,RL1
0bd02a  mov r6,[r7]
0bd02c  movb RL6,[r6]
0bd02e  movbz r13,RL6
0bd030  calls 0x0a4e82
0bd034  cmpb RL4,0xf8
0bd038  jmpr cc_UGT,0x0bd052
0bd03a  mov r6,[r7]
0bd03c  movb RL6,[r6]
0bd03e  movbz r6,RL6
0bd040  mov r12,[r8+#0x8]
0bd044  movb RL1,[r12+#0x1]
0bd048  movbz r12,RL1
0bd04a  sub r6,r12
0bd04c  mov [r8+#0xc],r6
0bd050  jmpr cc_UC,0x0bd074
0bd052  LAB_0bd052: mov r6,[r8+#0x8]
0bd056  movb RL1,[r6+#0x1]
0bd05a  mov r2,[r7]
0bd05c  cmpb RL1,[r2]
0bd05e  jmpr cc_ULE,0x0bd06c
0bd060  movbz r6,0xf8
0bd064  neg r6
0bd066  mov [r8+#0xc],r6
0bd06a  jmpr cc_UC,0x0bd074
0bd06c  LAB_0bd06c: movbz r6,0xf8
0bd070  mov [r8+#0xc],r6
0bd074  LAB_0bd074: bset 0xfd4e.0x7
0bd076  movb RL6,#0x1
0bd078  movb 0xc943,RL6
0bd07c  bclr 0xfd4e.0x8
0bd07e  LAB_0bd07e: mov r6,0xd3ec
0bd082  cmp r6,#0x5
0bd084  jmpr cc_NE,0x0bd0e4
0bd086  mov r7,[r7]
0bd088  movb RL7,[r7]
0bd08a  movbz r12,RL7
0bd08c  movbz r13,0xf4
0bd090  calls 0x0a4e94
0bd094  movb RL6,[r9+#0x4]
0bd098  cmpb RL4,RL6
0bd09a  jmpr cc_UGT,0x0bd0c4
0bd09c  movb RL6,[r8+#0x13]
0bd0a0  jmpr cc_NE,0x0bd0a8
0bd0a2  movb RL6,[r8+#0x3]
0bd0a6  jmpr cc_EQ,0x0bd0c4
0bd0a8  LAB_0bd0a8: movb RL6,[r8+#0x19]
0bd0ac  movbz r12,RL6
0bd0ae  movb RL6,[r8+#0x2]
0bd0b2  movbz r13,RL6
0bd0b4  calls 0x0a4e82
0bd0b8  movbz r4,RL4
0bd0ba  shr r4,#0x1
0bd0bc  movb RL6,[r8+#0x24]
0bd0c0  cmpb RL4,RL6
0bd0c2  jmpr cc_C,0x0bd0e4
0bd0c4  LAB_0bd0c4: bset 0xfd4e.0x9
0bd0c6  bclr 0xfd4e.0x8
0bd0c8  movb RL6,0xd40c
0bd0cc  jmpr cc_NE,0x0bd0d2
0bd0ce  movb 0xd429,0xff1c
0bd0d2  LAB_0bd0d2: movb RL6,0xd540
0bd0d6  jmpr cc_NE,0x0bd0e4
0bd0d8  movb 0xd55d,0xff1c
0bd0dc  jmpr cc_UC,0x0bd0e4
0bd0de  LAB_0bd0de: movb RL6,[r12]
0bd0e0  addb RL6,#0x1
0bd0e2  movb [r12],RL6
0bd0e4  LAB_0bd0e4: cmp r9,#0xd504
0bd0e8  jmpr cc_NE,0x0bd0fc
0bd0ea  mov r6,[r8+#0xc]
0bd0ee  mov [r8+#0xa],r6
0bd0f2  mov r6,[r8+#0x10]
0bd0f6  mov r7,[r8+#0xe]
0bd0fa  mov [r7],r6
0bd0fc  LAB_0bd0fc: cmp r9,#0xd638
0bd100  jmpa cc_NE,0x0bd3e2
0bd104  mov r9,[r8+#0xc]
0bd108  neg r9
0bd10a  mov [r8+#0xa],r9
0bd10e  jmpa cc_UC,0x0bd2ce
0bd112  caseD_2: movb RL6,[r8+#0x3]
0bd116  jmpr cc_NE,0x0bd13c
0bd118  movb RL6,[r8+#0x2]
0bd11c  movbz r12,RL6
0bd11e  mov r6,[r8+#0xc]
0bd122  add r12,r6
0bd124  mov r13,#0x0
0bd126  mov r14,#0xff
0bd12a  calls 0x0a4756
0bd12e  movb [r8+#0x12],RL4
0bd132  movb RL6,[r8+#0x2]
0bd136  movb [r8+#0x15],RL6
0bd13a  jmpr cc_UC,0x0bd15e
0bd13c  LAB_0bd13c: movb RL6,[r8+#0x2]
0bd140  movbz r12,RL6
0bd142  mov r6,[r8+#0xc]
0bd146  add r12,r6
0bd148  movb RL6,[r8+#0x11]
0bd14c  movbs r6,RL6
0bd14e  add r12,r6
0bd150  mov r13,#0x0
0bd152  mov r14,#0xff
0bd156  calls 0x0a4756
0bd15a  movb [r8+#0x12],RL4
0bd15e  LAB_0bd15e: movb RL6,[r8+#0x12]
0bd162  movbz r6,RL6
0bd164  movb [r9+#0x30],RL6
0bd168  movb RL6,[r8+#0x12]
0bd16c  movbz r12,RL6
0bd16e  mov r13,[r8+#0x20]
0bd172  shr r13,#0x8
0bd174  calls 0x0a4e82
0bd178  mov r12,r8
0bd17a  add r12,#0x1f
0bd17e  movb [r12],RL4
0bd180  mov r6,r12
0bd182  mov r12,#0x1a2
0bd186  mov r13,#0x1d
0bd18a  movb RL6,[r6]
0bd18c  movbz r14,RL6
0bd18e  calls 0x0a3002
0bd192  add r7,#0x4
0bd194  mov r12,[r7+]
0bd196  mov r13,[r7]
0bd198  calls 0x0a3168
0bd19c  movbz r14,RL4
0bd19e  shl r14,#0x8
0bd1a0  mov r12,[r8+#0x20]
0bd1a4  movb RL6,[r8+#0x12]
0bd1a8  movbz r13,RL6
0bd1aa  shl r13,#0x8
0bd1ac  calls 0x0a438a
0bd1b0  mov [r8+#0x20],r4
0bd1b4  movb RL6,#0x1
0bd1b6  movbz r12,0xcb55
0bd1ba  movbz r13,0xc942
0bd1be  calls 0x0a4e82
0bd1c2  cmpb RL4,0x35e
0bd1c6  jmpr cc_C,0x0bd1ca
0bd1c8  bset 0xfd4e.0xa
0bd1ca  LAB_0bd1ca: movb RL7,0xd40c
0bd1ce  jmpr cc_NE,0x0bd1e8
0bd1d0  movbz r12,0x104
0bd1d4  movbz r13,0xf4
0bd1d8  calls 0x0a4e94
0bd1dc  cmpb RL4,0xd508
0bd1e0  jmpr cc_NC,0x0bd1e6
0bd1e2  movb RL6,#0x1
0bd1e4  jmpr cc_UC,0x0bd1e8
0bd1e6  LAB_0bd1e6: movb RL6,#0x0
0bd1e8  LAB_0bd1e8: movb RL7,0xd540
0bd1ec  jmpr cc_NE,0x0bd20a
0bd1ee  movbz r12,0x103
0bd1f2  movbz r13,0xf4
0bd1f6  calls 0x0a4e94
0bd1fa  cmpb RL4,0xd63c
0bd1fe  jmpr cc_NC,0x0bd208
0bd200  cmpb RL6,#0x0
0bd202  jmpr cc_EQ,0x0bd208
0bd204  movb RL6,#0x1
0bd206  jmpr cc_UC,0x0bd20a
0bd208  LAB_0bd208: movb RL6,#0x0
0bd20a  LAB_0bd20a: movb RL7,0x332
0bd20e  cmpb RL7,#0x0
0bd210  jmpr cc_ULE,0x0bd23a
0bd212  jb 0xfdc2.0xa,0x0bd23a
0bd216  cmpb RL6,#0x0
0bd218  jmpr cc_EQ,0x0bd23a
0bd21a  jnb 0xfd4e.0xa,0x0bd23a
0bd21e  jb 0xfd4e.0x9,0x0bd23a
0bd222  jb 0xfd4e.0xb,0x0bd242
0bd226  cmpb RL7,#0x0
0bd228  jmpr cc_NE,0x0bd22e
0bd22a  bset 0xfd4e.0x8
0bd22c  jmpr cc_UC,0x0bd242
0bd22e  LAB_0bd22e: bset 0xfd4e.0xb
0bd230  movbz r6,0x332
0bd234  mov 0xf668,r6
0bd238  jmpr cc_UC,0x0bd242
0bd23a  LAB_0bd23a: bclr 0xfd4e.0xb
0bd23c  bclr 0xfd4e.0x9
0bd23e  mov 0xf668,0xff1c
0bd242  LAB_0bd242: movb RL6,[r8+#0x3]
0bd246  jmpr cc_EQ,0x0bd2b6
0bd248  movb RL6,[r8+#0xf2]
0bd24c  jmpr cc_NE,0x0bd27a
0bd24e  movb RL6,[r8+#0x17]
0bd252  movbz r12,RL6
0bd254  movb RL6,[r8+#0x12]
0bd258  movbz r13,RL6
0bd25a  calls 0x0a4e82
0bd25e  movbz r4,RL4
0bd260  shr r4,#0x1
0bd262  cmpb RL4,0xf2
0bd266  jmpr cc_UGT,0x0bd2b6
0bd268  mov r12,r8
0bd26a  add r12,#0x36
0bd26e  mov r6,[r12]
0bd270  cmp r6,#0x1
0bd272  jmpr cc_EQ,0x0bd27a
0bd274  mov r6,[r12]
0bd276  cmp r6,#0x2
0bd278  jmpr cc_NE,0x0bd2b6
0bd27a  LAB_0bd27a: mov r6,[r8+#0xe2]
0bd27e  movb RL6,[r6]
0bd280  cmpb RL6,#0x0
0bd282  jmpr cc_NE,0x0bd2b6
0bd284  mov r6,[r8+#0xe4]
0bd288  movb RL6,[r6]
0bd28a  cmpb RL6,#0x0
0bd28c  jmpr cc_NE,0x0bd2b6
0bd28e  movb RL6,[r8+#0x16]
0bd292  movbz r12,RL6
0bd294  movb RL6,[r8+#0x12]
0bd298  movbz r13,RL6
0bd29a  calls 0x0a4e06
0bd29e  movbs r6,RL4
0bd2a0  movbz r7,0x128
0bd2a4  mul r6,r7
0bd2a6  mov r13,0xfe0e
0bd2aa  mov r12,[r8+#0x10]
0bd2ae  calls 0x0a4270
0bd2b2  mov [r8+#0x10],r4
0bd2b6  LAB_0bd2b6: cmp r9,#0xd504
0bd2ba  jmpr cc_NE,0x0bd2c6
0bd2bc  mov r6,[r8+#0x10]
0bd2c0  mov r7,[r8+#0xe]
0bd2c4  mov [r7],r6
0bd2c6  LAB_0bd2c6: cmp r9,#0xd638
0bd2ca  jmpa cc_NE,0x0bd3e2
0bd2ce  LAB_0bd2ce: mov r12,r8
0bd2d0  add r12,#0x10
0bd2d4  mov r9,[r12]
0bd2d6  cmp r9,#0x8000
0bd2da  jmpr cc_NE,0x0bd2e2
0bd2dc  mov r9,#0x8001
0bd2e0  mov [r12],r9
0bd2e2  LAB_0bd2e2: mov r9,[r12]
0bd2e4  neg r9
0bd2e6  mov r6,[r8+#0xe]
0bd2ea  mov [r6],r9
0bd2ec  jmpa cc_UC,0x0bd3e2
0bd2f0  caseD_3: movb RL6,[r8+#0x3]
0bd2f4  jmpr cc_NE,0x0bd338
0bd2f6  jb 0xfd50.0x8,0x0bd2fe
0bd2fa  jnb 0xfd9e.0x1,0x0bd30e
0bd2fe  LAB_0bd2fe: mov r6,[r7]
0bd300  movb RL6,[r6]
0bd302  movb [r8+#0x15],RL6
0bd306  movb [r8+#0x12],RL6
0bd30a  jmpa cc_UC,0x0bd38a
0bd30e  LAB_0bd30e: mov r12,r8
0bd310  add r12,#0x2
0bd312  movb RL6,[r12]
0bd314  movb [r8+#0x15],RL6
0bd318  movb RL6,0xc943
0bd31c  jmpr cc_EQ,0x0bd36a
0bd31e  mov r6,r12
0bd320  movb RL6,[r6]
0bd322  movbz r12,RL6
0bd324  mov r13,[r8+#0xc]
0bd328  calls 0x0a42f4
0bd32c  mov r12,r4
0bd32e  calls 0x0a4c94
0bd332  movb [r8+#0x12],RL4
0bd336  jmpr cc_UC,0x0bd38a
0bd338  LAB_0bd338: jb 0xfd50.0x8,0x0bd36a
0bd33c  jb 0xfd9e.0x1,0x0bd36a
0bd340  movb RL6,0xc943
0bd344  jmpr cc_EQ,0x0bd36a
0bd346  LAB_0bd346: movb RL6,[r8+#0x2]
0bd34a  movbz r12,RL6
0bd34c  mov r6,[r8+#0xc]
0bd350  add r12,r6
0bd352  movb RL6,[r8+#0x11]
0bd356  movbs r6,RL6
0bd358  add r12,r6
0bd35a  mov r13,#0x0
0bd35c  mov r14,#0xff
0bd360  calls 0x0a4756
0bd364  movb [r8+#0x12],RL4
0bd368  jmpr cc_UC,0x0bd38a
0bd36a  LAB_0bd36a: mov r6,[r7]
0bd36c  movb RL6,[r6]
0bd36e  movb [r8+#0x12],RL6
0bd372  jmpr cc_UC,0x0bd38a
0bd374  caseD_0: mov r6,[r7]
0bd376  movb RL6,[r6]
0bd378  movb [r8+#0x12],RL6
0bd37c  movb RL6,[r8+#0x3]
0bd380  jmpr cc_NE,0x0bd38a
0bd382  movb RL6,[r8+#0x2]
0bd386  movb [r8+#0x15],RL6
0bd38a  LAB_0bd38a: mov r6,r8
0bd38c  add r6,#0x12
0bd390  movb RL1,[r6]
0bd392  movbz r12,RL1
0bd394  mov r1,r12
0bd396  movb [r9+#0x30],RL1
0bd39a  movb RL1,[r6]
0bd39c  movbz r12,RL1
0bd39e  mov r13,[r8+#0x20]
0bd3a2  shr r13,#0x8
0bd3a4  calls 0x0a4e82
0bd3a8  mov r12,r8
0bd3aa  add r12,#0x1f
0bd3ae  movb [r12],RL4
0bd3b0  mov r9,r12
0bd3b2  mov r12,#0x1a2
0bd3b6  mov r13,#0x1d
0bd3ba  movb RL1,[r9]
0bd3bc  movbz r14,RL1
0bd3be  calls 0x0a3002
0bd3c2  add r7,#0x4
0bd3c4  mov r12,[r7+]
0bd3c6  mov r13,[r7]
0bd3c8  calls 0x0a3168
0bd3cc  movbz r14,RL4
0bd3ce  shl r14,#0x8
0bd3d0  mov r12,[r8+#0x20]
0bd3d4  movb RL6,[r6]
0bd3d6  movbz r13,RL6
0bd3d8  shl r13,#0x8
0bd3da  calls 0x0a438a
0bd3de  mov [r8+#0x20],r4
0bd3e2  default: mov r12,r8
0bd3e4  add r12,#0x16
0bd3e8  movb RL6,[r12]
0bd3ea  movb [r8+#0x17],RL6
0bd3ee  movb RL6,[r8+#0x12]
0bd3f2  movb [r12],RL6
0bd3f4  mov r12,r8
0bd3f6  add r12,#0x18
0bd3fa  movb RL6,[r12]
0bd3fc  movb [r8+#0x19],RL6
0bd400  movb RL6,[r8+#0x2]
0bd404  movb [r12],RL6
0bd406  mov r6,[r0+]
0bd408  mov r7,[r0+]
0bd40a  mov r8,[r0+]
0bd40c  mov r9,[r0+]
0bd40e  rets
*/
