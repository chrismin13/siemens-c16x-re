// cam_ctrl_track_diag @ 0beaf2  (1802 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* segment cam tracking, slow-response, stuck-valve and active-test diagnostics (P0011/P0014) */

void cam_ctrl_track_diag(ushort param_1)

{
  ushort *puVar1;
  short *psVar2;
  short sVar3;
  short sVar4;
  undefined1 uVar5;
  byte bVar6;
  byte bVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined2 uVar10;
  ushort uVar11;
  ushort uVar12;
  
  sVar4 = v_cam_struct_ptr;
  sVar3 = v_cam_param_ptr;
  uVar9 = 0;
  uVar8 = 0;
  if (((v_cam_ctrl_state == 2) && ((v_cam_flags & 0x10) == 0)) &&
     (((v_cam_param_ptr == -0x2afc &&
       (*(char *)((uint3)(v_cam_struct_ptr + 0xe8U & 0x3fff) + 0x70000) == '\0')) ||
      ((v_cam_param_ptr == -0x29c8 &&
       ((*(char *)((uint3)(v_cam_struct_ptr + 0xe9U & 0x3fff) + 0x70000) == '\0' ||
        (*(char *)((uint3)(v_cam_struct_ptr + 0xeaU & 0x3fff) + 0x70000) == '\0')))))))) {
    uVar11 = v_cam_struct_ptr + 0xd6;
    if (*(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) == '\0') {
      *(undefined2 *)((uint3)(v_cam_param_ptr + 0x16U & 0x3fff) + 0x70000) = 0;
      *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 1;
      *(undefined1 *)((uint3)(sVar4 + 0xd9U & 0x3fff) + 0x70000) = 0;
      *(undefined1 *)((uint3)(sVar3 + 0x19U & 0x3fff) + 0x70000) =
           *(undefined1 *)
            ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
      if (sVar3 == -0x29c8) {
        if (*(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000) < (byte)c_cam_ex_diag_hi_thr) {
          *(undefined1 *)((uint3)(sVar4 + 0xdcU & 0x3fff) + 0x70000) = 0;
        }
        else {
          *(undefined1 *)((uint3)(sVar4 + 0xdcU & 0x3fff) + 0x70000) = 1;
        }
      }
    }
    DAT_00c94e = lib_sub_sat_u8(*(undefined1 *)
                                 ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff)
                                 + 0x70000),
                                *(undefined1 *)
                                 ((uint3)(*(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000) &
                                         0x3fff) + 0x70000));
    if (DAT_00c94e < *(byte *)((uint3)(sVar3 + 4U & 0x3fff) + 0x70000)) {
      uVar11 = sVar3 + 0x16;
      if (*(ushort *)((uint3)(uVar11 & 0x3fff) + 0x70000) < 6000) {
        *(short *)((uint3)(uVar11 & 0x3fff) + 0x70000) =
             *(short *)((uint3)(uVar11 & 0x3fff) + 0x70000) + 1;
      }
    }
    else {
      *(undefined2 *)((uint3)(sVar3 + 0x16U & 0x3fff) + 0x70000) = 0;
    }
    if (((*(char *)((uint3)(sVar3 + 0xdU & 0x3fff) + 0x70000) != '\0') &&
        (*(char *)((uint3)(sVar4 + 0xa0U & 0x3fff) + 0x70000) != '\0')) &&
       ((*(byte *)((uint3)(sVar3 + 4U & 0x3fff) + 0x70000) <= DAT_00c94e ||
        (((*(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000) <= DAT_00c94e &&
          (DAT_00c94e < *(byte *)((uint3)(sVar3 + 4U & 0x3fff) + 0x70000))) &&
         (uVar11 = lib_map2d_u16_x8y8(0x9c3e,v_rpm32,v_oil_temp),
         uVar11 <= *(ushort *)((uint3)(sVar3 + 0x16U & 0x3fff) + 0x70000))))))) {
      lib_axis_idx_a_u8(0x1f5,0x1d,v_oil_temp);
      if (sVar3 == -0x2afc) {
        lib_axis_idx_b_u8(0x203,0x1d,bRam071508);
      }
      if (sVar3 == -0x29c8) {
        lib_axis_idx_b_u8(0x1fc,0x1d,bRam07163c);
      }
      uVar5 = lib_split2d_step_u8(*(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0x70000),
                                  *(undefined2 *)((uint3)(param_1 + 0xc & 0x3fff) + 0x70000));
      bVar6 = lib_add_sat_u8(*(undefined1 *)((uint3)(sVar3 + 4U & 0x3fff) + 0x70000),uVar5);
      if (bVar6 < *(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000)) {
LAB_0bec90:
        uVar10 = lib_muldiv_s16_u16_u16_trunc_sat
                           (*(undefined2 *)((uint3)(sVar4 + 0x3cU & 0x3fff) + 0x70000),v_seg_dt_4us,
                            0x400);
        uVar10 = lib_abs_s16(uVar10);
        uVar10 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar4 + 200U & 0x3fff) + 0x70000),uVar10);
        *(undefined2 *)((uint3)(sVar4 + 200U & 0x3fff) + 0x70000) = uVar10;
      }
      else {
        uVar5 = lib_split2d_step_u8(*(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0x70000),
                                    *(undefined2 *)((uint3)(param_1 + 0xc & 0x3fff) + 0x70000));
        bVar6 = lib_sub_sat_u8(*(undefined1 *)((uint3)(sVar3 + 4U & 0x3fff) + 0x70000),uVar5);
        if (*(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000) < bVar6) goto LAB_0bec90;
        *(undefined2 *)((uint3)(sVar4 + 200U & 0x3fff) + 0x70000) = 0;
        uVar5 = lib_split2d_step_u8(*(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0x70000),
                                    *(undefined2 *)((uint3)(param_1 + 0xc & 0x3fff) + 0x70000));
        uVar10 = lib_mul_u16_shrn_sat(v_seg_dt_4us,uVar5,10);
        uVar10 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar4 + 0xcaU & 0x3fff) + 0x70000),uVar10);
        *(undefined2 *)((uint3)(sVar4 + 0xcaU & 0x3fff) + 0x70000) = uVar10;
      }
      if (sVar3 == -0x2afc) {
        uVar11 = lib_split1d_step_u16(0x15c,0x1e);
        puVar1 = (ushort *)(sVar4 + 200);
        if (uVar11 == *puVar1 || uVar11 < *puVar1) {
          uVar9 = 0x20;
          *(undefined1 *)
           ((uint3)(*(ushort *)((uint3)(sVar4 + 0xe2U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000) =
               c_cam_in_track_flt_cnt;
          *(undefined2 *)
           ((uint3)(*(ushort *)((uint3)(sVar4 + 0xceU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000) =
               *(undefined2 *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000);
          *(undefined2 *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) = 0;
          *(undefined2 *)((uint3)(sVar4 + 0xcaU & 0x3fff) + 0x70000) = 0;
          *(undefined1 *)((uint3)(sVar4 + 0xd9U & 0x3fff) + 0x70000) = c_cam_diag_track_cfg_c;
          if (*(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000) < bRam071508) {
            *(undefined1 *)((uint3)(sVar4 + 0xdbU & 0x3fff) + 0x70000) = 1;
          }
          else {
            *(undefined1 *)((uint3)(sVar4 + 0xdbU & 0x3fff) + 0x70000) = 0;
          }
          uVar11 = sVar4 + 0xda;
          if (*(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) != -1) {
            *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) =
                 *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) + '\x01';
          }
          if (*(char *)((uint3)(*(ushort *)((uint3)(sVar4 + 0xdeU & 0x3fff) + 0x70000) & 0x3fff) +
                       0x70000) != -1) {
            uVar11 = *(ushort *)((uint3)(sVar4 + 0xdeU & 0x3fff) + 0x70000);
            *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) =
                 *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) + '\x01';
            uVar9 = 0x20;
          }
        }
        else {
          uVar11 = lib_split1d_step_u16(0x15c,0x1e);
          if (uVar11 <= *(ushort *)((uint3)(sVar4 + 0xcaU & 0x3fff) + 0x70000)) {
            bVar6 = lib_absdiff_u8(bRam071508,bRam07151d);
            uVar5 = lib_split2d_step_u8(*(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0x70000),
                                        *(undefined2 *)((uint3)(param_1 + 0xc & 0x3fff) + 0x70000));
            bVar7 = lib_mul_u8_u16_shr8_sat(uVar5,(ushort)c_cam_in_pass_swing_fac << 2);
            if (bVar7 <= bVar6) {
              uVar9 = 1;
              if (*(char *)((uint3)(*(ushort *)((uint3)(sVar4 + 0xe2U & 0x3fff) + 0x70000) & 0x3fff)
                           + 0x70000) != '\0') {
                uVar11 = *(ushort *)((uint3)(sVar4 + 0xe2U & 0x3fff) + 0x70000);
                *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) =
                     *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) + -1;
              }
              *(undefined2 *)
               ((uint3)(*(ushort *)((uint3)(sVar4 + 0xceU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000)
                   = *(undefined2 *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000);
              bRam07151d = bRam071508;
            }
            *(undefined2 *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) = 0;
            *(undefined2 *)((uint3)(sVar4 + 0xcaU & 0x3fff) + 0x70000) = 0;
          }
        }
      }
      if (sVar3 == -0x29c8) {
        uVar11 = sVar4 + 0xdc;
        if (*(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) == '\0') {
          if ((byte)c_cam_ex_diag_hi_thr <= *(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000)) {
            *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 1;
          }
        }
        else if (*(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000) < c_cam_ex_diag_hi_thr._1_1_)
        {
          *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 0;
        }
        uVar12 = lib_split1d_step_u16(0x150,0x1e);
        puVar1 = (ushort *)(sVar4 + 200);
        if (uVar12 == *puVar1 || uVar12 < *puVar1) {
          if (*(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) == '\0') {
            if (*(char *)((uint3)(sVar4 + 0xeaU & 0x3fff) + 0x70000) == '\0') {
              uVar8 = 0x20;
              *(undefined1 *)
               ((uint3)(*(ushort *)((uint3)(sVar4 + 0xe4U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000)
                   = (undefined1)c_cam_ex_slow_flt_cnt;
LAB_0bee70:
              *(undefined2 *)
               ((uint3)(*(ushort *)((uint3)(sVar4 + 0xceU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000)
                   = *(undefined2 *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000);
              *(undefined2 *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) = 0;
              *(undefined2 *)((uint3)(sVar4 + 0xcaU & 0x3fff) + 0x70000) = 0;
              *(undefined1 *)((uint3)(sVar4 + 0xd9U & 0x3fff) + 0x70000) = c_cam_diag_track_cfg_c;
              if (bRam07163c < *(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000)) {
                *(undefined1 *)((uint3)(sVar4 + 0xdbU & 0x3fff) + 0x70000) = 1;
              }
              else {
                *(undefined1 *)((uint3)(sVar4 + 0xdbU & 0x3fff) + 0x70000) = 0;
              }
              uVar11 = sVar4 + 0xda;
              if (*(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) != -1) {
                *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) =
                     *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) + '\x01';
              }
              if (*(char *)((uint3)(*(ushort *)((uint3)(sVar4 + 0xdeU & 0x3fff) + 0x70000) & 0x3fff)
                           + 0x70000) != -1) {
                uVar11 = *(ushort *)((uint3)(sVar4 + 0xdeU & 0x3fff) + 0x70000);
                *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) =
                     *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) + '\x01';
              }
            }
          }
          else if (*(char *)((uint3)(sVar4 + 0xe9U & 0x3fff) + 0x70000) == '\0') {
            uVar9 = 0x20;
            *(undefined1 *)
             ((uint3)(*(ushort *)((uint3)(sVar4 + 0xe2U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000) =
                 c_cam_unstick_max_cnt._1_1_;
            goto LAB_0bee70;
          }
        }
        else {
          uVar12 = lib_split1d_step_u16(0x150,0x1e);
          if (uVar12 <= *(ushort *)((uint3)(sVar4 + 0xcaU & 0x3fff) + 0x70000)) {
            bVar6 = lib_absdiff_u8(bRam07163c,bRam071651);
            uVar5 = lib_split2d_step_u8(*(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0x70000),
                                        *(undefined2 *)((uint3)(param_1 + 0xc & 0x3fff) + 0x70000));
            bVar7 = lib_mul_u8_u16_shr8_sat(uVar5,(ushort)c_cam_diag_pass_move << 2);
            if (bVar7 <= bVar6) {
              if ((*(char *)((uint3)(sVar4 + 0xe9U & 0x3fff) + 0x70000) == '\0') &&
                 ((*(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) != '\0' ||
                  (c_cam_diag_track_cfg_b != '\0')))) {
                uVar9 = 1;
                if (*(char *)((uint3)(*(ushort *)((uint3)(sVar4 + 0xe2U & 0x3fff) + 0x70000) &
                                     0x3fff) + 0x70000) != '\0') {
                  uVar12 = *(ushort *)((uint3)(sVar4 + 0xe2U & 0x3fff) + 0x70000);
                  *(char *)((uint3)(uVar12 & 0x3fff) + 0x70000) =
                       *(char *)((uint3)(uVar12 & 0x3fff) + 0x70000) + -1;
                  uVar9 = 1;
                }
              }
              if ((*(char *)((uint3)(sVar4 + 0xeaU & 0x3fff) + 0x70000) == '\0') &&
                 ((*(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) == '\0' ||
                  (c_cam_diag_track_cfg_b != '\0')))) {
                uVar8 = 1;
                if (*(char *)((uint3)(*(ushort *)((uint3)(sVar4 + 0xe4U & 0x3fff) + 0x70000) &
                                     0x3fff) + 0x70000) != '\0') {
                  uVar11 = *(ushort *)((uint3)(sVar4 + 0xe4U & 0x3fff) + 0x70000);
                  *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) =
                       *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) + -1;
                  uVar8 = 1;
                }
              }
              *(undefined2 *)
               ((uint3)(*(ushort *)((uint3)(sVar4 + 0xceU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000)
                   = *(undefined2 *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000);
              bRam071651 = bRam07163c;
            }
            *(undefined2 *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) = 0;
            *(undefined2 *)((uint3)(sVar4 + 0xcaU & 0x3fff) + 0x70000) = 0;
          }
        }
      }
    }
  }
  else {
    *(undefined1 *)((uint3)(v_cam_struct_ptr + 0xd6U & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(sVar4 + 0xd9U & 0x3fff) + 0x70000) = 0;
  }
  if (sVar3 == -0x2afc) {
    cam_in_track_fault_rep(uVar9);
    *(char *)((uint3)(sVar4 + 0xd3U & 0x3fff) + 0x70000) = (char)((PSW & 0x40) >> 6);
  }
  if (sVar3 == -0x29c8) {
    cam_ex_track_fault_rep(uVar9);
    *(char *)((uint3)(sVar4 + 0xd4U & 0x3fff) + 0x70000) = (char)((PSW & 0x40) >> 6);
    cam_ex_slow_fault_rep(uVar8);
    *(char *)((uint3)(sVar4 + 0xd5U & 0x3fff) + 0x70000) = (char)((PSW & 0x40) >> 6);
  }
  uVar9 = 0;
  if ((v_cam_flags & 0x80) == 0) {
    v_cam_flags = v_cam_flags & 0xffcf;
    _v_cam_in_test_state = 0;
    v_cam_in_test_time_out = 0;
    v_cam_in_test_time_back = 0;
    _v_cam_ex_test_state = 0;
    v_cam_ex_test_time_out = 0;
    v_cam_ex_test_time_back = 0;
    goto switchD_0beffe_default;
  }
  uVar11 = sVar4 + 0xd0;
  switch(*(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0x70000)) {
  case 0:
    *(undefined1 *)((uint3)(sVar3 + 0x18U & 0x3fff) + 0x70000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
    *(short *)((uint3)(sVar4 + 0xccU & 0x3fff) + 0x70000) = v_cam_tick_10ms;
    v_cam_flags = v_cam_flags | 0x10;
    *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 1;
    break;
  case 1:
    if ((ushort)(v_cam_tick_10ms - *(short *)(sVar4 + 0xcc)) <
        **(ushort **)((uint3)(param_1 + 6 & 0x3fff) + 0x70000)) {
      bVar6 = lib_sub_sat_u8(*(undefined1 *)
                              ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff) +
                              0x70000),c_cam_err_deadband._1_1_);
      if (bVar6 <= *(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000)) {
        *(undefined1 *)((uint3)(sVar3 + 0x18U & 0x3fff) + 0x70000) =
             *(undefined1 *)
              ((uint3)(*(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
        *(short *)((uint3)((ushort)(sVar4 + 0xcc) & 0x3fff) + 0x70000) = v_cam_tick_10ms;
        *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 2;
      }
      break;
    }
    goto LAB_0bf146;
  case 2:
    psVar2 = (short *)(sVar4 + 0xcc);
    if ((ushort)(v_cam_tick_10ms - *psVar2) < **(ushort **)((uint3)(param_1 + 6 & 0x3fff) + 0x70000)
       ) {
      bVar6 = lib_add_sat_u8(*(undefined1 *)
                              ((uint3)(*(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) & 0x3fff
                                      ) + 0x70000),c_cam_err_deadband._1_1_);
      if (*(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000) <= bVar6) {
        uVar8 = lib_u16_to_u8_sat(v_cam_tick_10ms - *psVar2);
        *(undefined1 *)((uint3)(sVar4 + 0xe0U & 0x3fff) + 0x70000) = uVar8;
        *(undefined1 *)((uint3)(sVar3 + 0x18U & 0x3fff) + 0x70000) =
             *(undefined1 *)
              ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
        *(short *)((uint3)((ushort)psVar2 & 0x3fff) + 0x70000) = v_cam_tick_10ms;
        *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 3;
      }
      break;
    }
    goto LAB_0bf146;
  case 3:
    if ((ushort)(v_cam_tick_10ms - *(short *)(sVar4 + 0xcc)) <
        **(ushort **)((uint3)(param_1 + 6 & 0x3fff) + 0x70000)) {
      bVar6 = lib_sub_sat_u8(*(undefined1 *)
                              ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff) +
                              0x70000),c_cam_err_deadband._1_1_);
      if (*(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000) < bVar6) break;
      uVar9 = lib_u16_to_u8_sat(v_cam_tick_10ms - *(short *)(sVar4 + 0xcc));
      *(undefined1 *)((uint3)(sVar4 + 0xe1U & 0x3fff) + 0x70000) = uVar9;
      uVar9 = 1;
      goto LAB_0bf150;
    }
LAB_0bf146:
    *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 4;
    break;
  case 4:
    uVar9 = 0x40;
LAB_0bf150:
    *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 5;
    break;
  case 5:
    if (((_v_cam_in_test_state == 5) || (v_cam_in_struct != '\0')) &&
       ((_v_cam_ex_test_state == 5 || (v_cam_ex_struct != '\0')))) {
      v_cam_flags = v_cam_flags & 0xffef | 0x20;
    }
  }
switchD_0beffe_default:
  cam_active_fault_rep(uVar9);
  *(char *)((uint3)(sVar4 + 0xd7U & 0x3fff) + 0x70000) = (char)((PSW & 0x40) >> 6);
  if (v_cam_ctrl_state == 2) {
    DAT_00c94e = lib_sub_sat_u8(*(undefined1 *)
                                 ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff)
                                 + 0x70000),
                                *(undefined1 *)
                                 ((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) &
                                         0x3fff) + 0x70000));
    if ((((*(byte *)((uint3)(sVar3 + 4U & 0x3fff) + 0x70000) < DAT_00c94e) ||
         (*(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000) < DAT_00c94e)) ||
        (DAT_00c94e = lib_add_sat_u8(DAT_00c94e,(undefined1)c_cam_full_travel_band),
        DAT_00c94e <= *(byte *)((uint3)(sVar3 + 4U & 0x3fff) + 0x70000))) ||
       (DAT_00c94e <= *(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000))) {
      *(undefined1 *)((uint3)(sVar4 + 0xd8U & 0x3fff) + 0x70000) = 0;
    }
    else {
      *(undefined1 *)((uint3)(sVar4 + 0xd8U & 0x3fff) + 0x70000) = 1;
    }
  }
  return;
}


/* ---- disassembly ----
0beaf2  mov [-r0],r9
0beaf4  mov [-r0],r8
0beaf6  mov [-r0],r7
0beaf8  mov [-r0],r6
0beafa  mov [-r0],r12
0beafc  mov r8,0xd676
0beb00  mov r9,0xd674
0beb04  movb RL7,#0x0
0beb06  movb RL6,#0x0
0beb08  mov r13,0xd3ea
0beb0c  cmp r13,#0x2
0beb0e  jmpa cc_NE,0x0bef98
0beb12  jnb 0xfd50.0x4,0x0beb1a
0beb16  jmpa cc_UC,0x0bef98
0beb1a  LAB_0beb1a: cmp r9,#0xd504
0beb1e  jmpr cc_NE,0x0beb26
0beb20  movb RL1,[r8+#0xe8]
0beb24  jmpr cc_EQ,0x0beb3c
0beb26  LAB_0beb26: cmp r9,#0xd638
0beb2a  jmpa cc_NE,0x0bef98
0beb2e  movb RL1,[r8+#0xe9]
0beb32  jmpr cc_EQ,0x0beb3c
0beb34  movb RL1,[r8+#0xea]
0beb38  jmpa cc_NE,0x0bef98
0beb3c  LAB_0beb3c: mov r12,r8
0beb3e  add r12,#0xd6
0beb42  movb RL1,[r12]
0beb44  jmpr cc_NE,0x0beb7c
0beb46  mov r13,#0x0
0beb48  mov [r9+#0x16],r13
0beb4c  movb RL1,#0x1
0beb4e  movb [r12],RL1
0beb50  movb RL2,#0x0
0beb52  movb [r8+#0xd9],RL2
0beb56  mov r12,[r0]
0beb58  mov r14,[r12]
0beb5a  movb RL3,[r14]
0beb5c  movb [r9+#0x19],RL3
0beb60  cmp r9,#0xd638
0beb64  jmpr cc_NE,0x0beb7c
0beb66  movb RL3,[r8+#0x12]
0beb6a  cmpb RL3,0xe7
0beb6e  jmpr cc_C,0x0beb76
0beb70  movb [r8+#0xdc],RL1
0beb74  jmpr cc_UC,0x0beb7c
0beb76  LAB_0beb76: movb RL1,#0x0
0beb78  movb [r8+#0xdc],RL1
0beb7c  LAB_0beb7c: mov r12,[r0]
0beb7e  mov r13,[r12]
0beb80  movb RL1,[r13]
0beb82  movbz r12,RL1
0beb84  mov r13,[r0]
0beb86  mov r14,[r13+#0x8]
0beb8a  movb RL1,[r14]
0beb8c  movbz r13,RL1
0beb8e  calls 0x0a4e94
0beb92  movb 0xc94e,RL4
0beb96  movb RL1,[r9+#0x4]
0beb9a  cmpb RL1,0xc94e
0beb9e  jmpr cc_ULE,0x0bebb6
0beba0  mov r12,r9
0beba2  add r12,#0x16
0beba6  mov r13,[r12]
0beba8  cmp r13,#0x1770
0bebac  jmpr cc_NC,0x0bebbc
0bebae  mov r13,[r12]
0bebb0  add r13,#0x1
0bebb2  mov [r12],r13
0bebb4  jmpr cc_UC,0x0bebbc
0bebb6  LAB_0bebb6: mov r12,#0x0
0bebb8  mov [r9+#0x16],r12
0bebbc  LAB_0bebbc: movb RL1,[r9+#0xd]
0bebc0  jmpa cc_EQ,0x0befa2
0bebc4  movb RL1,[r8+#0xa0]
0bebc8  jmpa cc_EQ,0x0befa2
0bebcc  movb RL1,[r9+#0x4]
0bebd0  cmpb RL1,0xc94e
0bebd4  jmpr cc_ULE,0x0bec08
0bebd6  movb RL1,[r8+#0x12]
0bebda  cmpb RL1,0xc94e
0bebde  jmpa cc_UGT,0x0befa2
0bebe2  movb RL1,[r9+#0x4]
0bebe6  cmpb RL1,0xc94e
0bebea  jmpa cc_ULE,0x0befa2
0bebee  mov r12,#0x9c3e
0bebf2  movbz r13,0xcada
0bebf6  movbz r14,0xcb19
0bebfa  calls 0x0a3b5c
0bebfe  mov r12,[r9+#0x16]
0bec02  cmp r4,r12
0bec04  jmpa cc_UGT,0x0befa2
0bec08  LAB_0bec08: mov r12,#0x1f5
0bec0c  mov r13,#0x1d
0bec10  movbz r14,0xcb19
0bec14  calls 0x0a33a8
0bec18  cmp r9,#0xd504
0bec1c  jmpr cc_NE,0x0bec30
0bec1e  mov r12,#0x203
0bec22  mov r13,#0x1d
0bec26  movb RL1,[r9+#0x4]
0bec2a  movbz r14,RL1
0bec2c  calls 0x0a33e0
0bec30  LAB_0bec30: cmp r9,#0xd638
0bec34  jmpr cc_NE,0x0bec48
0bec36  mov r12,#0x1fc
0bec3a  mov r13,#0x1d
0bec3e  movb RL1,[r9+#0x4]
0bec42  movbz r14,RL1
0bec44  calls 0x0a33e0
0bec48  LAB_0bec48: mov r12,[r0]
0bec4a  add r12,#0xa
0bec4e  mov r14,r12
0bec50  mov r12,[r14+]
0bec52  mov r13,[r14]
0bec54  calls 0x0a3372
0bec58  movbz r13,RL4
0bec5a  movb RL1,[r9+#0x4]
0bec5e  movbz r12,RL1
0bec60  calls 0x0a42ce
0bec64  movb RL1,[r8+#0x12]
0bec68  cmpb RL4,RL1
0bec6a  jmpr cc_C,0x0bec90
0bec6c  mov r12,[r0]
0bec6e  add r12,#0xa
0bec72  mov r14,r12
0bec74  mov r12,[r14+]
0bec76  mov r13,[r14]
0bec78  calls 0x0a3372
0bec7c  movbz r13,RL4
0bec7e  movb RL1,[r9+#0x4]
0bec82  movbz r12,RL1
0bec84  calls 0x0a4e94
0bec88  movb RL1,[r8+#0x12]
0bec8c  cmpb RL4,RL1
0bec8e  jmpr cc_ULE,0x0becb6
0bec90  LAB_0bec90: mov r12,[r8+#0x3c]
0bec94  mov r13,0xe15c
0bec98  mov r14,#0x400
0bec9c  calls 0x0a4a12
0beca0  mov r12,r4
0beca2  calls 0x0a4d24
0beca6  mov r13,r4
0beca8  mov r12,[r8+#0xc8]
0becac  calls 0x0a42e6
0becb0  mov [r8+#0xc8],r4
0becb4  jmpr cc_UC,0x0bece6
0becb6  LAB_0becb6: mov r12,#0x0
0becb8  mov [r8+#0xc8],r12
0becbc  mov r13,[r0]
0becbe  add r13,#0xa
0becc2  mov r14,r13
0becc4  mov r12,[r14+]
0becc6  mov r13,[r14]
0becc8  calls 0x0a3372
0beccc  movbz r13,RL4
0becce  mov r12,0xe15c
0becd2  mov r14,#0xa
0becd4  calls 0x0a4b52
0becd8  mov r13,r4
0becda  mov r12,[r8+#0xca]
0becde  calls 0x0a42e6
0bece2  mov [r8+#0xca],r4
0bece6  LAB_0bece6: cmp r9,#0xd504
0becea  jmpa cc_NE,0x0bedf4
0becee  mov r12,#0x15c
0becf2  mov r13,#0x1e
0becf6  calls 0x0a3364
0becfa  mov r12,r8
0becfc  add r12,#0xc8
0bed00  mov r1,r12
0bed02  cmp r4,[r1]
0bed04  jmpr cc_UGT,0x0bed74
0bed06  movb RL7,#0x20
0bed0a  mov r13,[r8+#0xe2]
0bed0e  movb [r13],0x13b
0bed12  mov r13,[r8+#0xce]
0bed16  mov [r13],[r12]
0bed18  mov r13,#0x0
0bed1a  mov [r12],r13
0bed1c  mov [r8+#0xca],r13
0bed20  movb RL1,0x46c
0bed24  movb [r8+#0xd9],RL1
0bed28  movb RL1,[r9+#0x4]
0bed2c  movb RL2,[r8+#0x12]
0bed30  cmpb RL1,RL2
0bed32  jmpr cc_ULE,0x0bed3c
0bed34  movb RL1,#0x1
0bed36  movb [r8+#0xdb],RL1
0bed3a  jmpr cc_UC,0x0bed42
0bed3c  LAB_0bed3c: movb RL1,#0x0
0bed3e  movb [r8+#0xdb],RL1
0bed42  LAB_0bed42: mov r12,r8
0bed44  add r12,#0xda
0bed48  movb RL1,[r12]
0bed4a  cmpb RL1,#0xff
0bed4e  jmpr cc_NC,0x0bed56
0bed50  movb RL1,[r12]
0bed52  addb RL1,#0x1
0bed54  movb [r12],RL1
0bed56  LAB_0bed56: mov r12,r8
0bed58  add r12,#0xde
0bed5c  mov r13,[r12]
0bed5e  movb RL1,[r13]
0bed60  cmpb RL1,#0xff
0bed64  jmpa cc_NC,0x0bedf4
0bed68  mov r13,[r12]
0bed6a  movb RL1,[r13]
0bed6c  addb RL1,#0x1
0bed6e  movb [r13],RL1
0bed70  jmpa cc_UC,0x0bedf4
0bed74  LAB_0bed74: mov [-r0],r12
0bed76  mov r12,#0x15c
0bed7a  mov r13,#0x1e
0bed7e  calls 0x0a3364
0bed82  mov r13,[r8+#0xca]
0bed86  mov r12,[r0+]
0bed88  cmp r4,r13
0bed8a  jmpr cc_UGT,0x0bedf4
0bed8c  mov [-r0],r12
0bed8e  movb RL1,[r9+#0x4]
0bed92  movbz r12,RL1
0bed94  movb RL1,[r9+#0x19]
0bed98  movbz r13,RL1
0bed9a  calls 0x0a4e82
0bed9e  mov [-r0],r4
0beda0  mov r12,[r0+#0x4]
0beda4  add r12,#0xa
0beda8  mov r14,r12
0bedaa  mov r12,[r14+]
0bedac  mov r13,[r14]
0bedae  calls 0x0a3372
0bedb2  movbz r12,RL4
0bedb4  movbz r13,0x174
0bedb8  shl r13,#0x2
0bedba  calls 0x0a4abc
0bedbe  mov r1,[r0+]
0bedc0  mov r12,[r0+]
0bedc2  cmpb RL1,RL4
0bedc4  jmpr cc_C,0x0bedec
0bedc6  movb RL7,#0x1
0bedc8  mov r13,r8
0bedca  add r13,#0xe2
0bedce  mov r14,[r13]
0bedd0  movb RL1,[r14]
0bedd2  cmpb RL1,#0x0
0bedd4  jmpr cc_ULE,0x0bedde
0bedd6  mov r14,[r13]
0bedd8  movb RL1,[r14]
0bedda  subb RL1,#0x1
0beddc  movb [r14],RL1
0bedde  LAB_0bedde: mov r13,[r8+#0xce]
0bede2  mov [r13],[r12]
0bede4  movb RL1,[r9+#0x4]
0bede8  movb [r9+#0x19],RL1
0bedec  LAB_0bedec: mov r13,#0x0
0bedee  mov [r12],r13
0bedf0  mov [r8+#0xca],r13
0bedf4  LAB_0bedf4: cmp r9,#0xd638
0bedf8  jmpa cc_NE,0x0befa2
0bedfc  mov r12,r8
0bedfe  add r12,#0xdc
0bee02  movb RL1,[r12]
0bee04  jmpr cc_EQ,0x0bee16
0bee06  movb RL1,[r8+#0x12]
0bee0a  cmpb RL1,0xe8
0bee0e  jmpr cc_NC,0x0bee24
0bee10  movb RL1,#0x0
0bee12  movb [r12],RL1
0bee14  jmpr cc_UC,0x0bee24
0bee16  LAB_0bee16: movb RL1,[r8+#0x12]
0bee1a  cmpb RL1,0xe7
0bee1e  jmpr cc_C,0x0bee24
0bee20  movb RL1,#0x1
0bee22  movb [r12],RL1
0bee24  LAB_0bee24: mov [-r0],r12
0bee26  mov r12,#0x150
0bee2a  mov r13,#0x1e
0bee2e  calls 0x0a3364
0bee32  mov r13,r8
0bee34  add r13,#0xc8
0bee38  mov r1,r13
0bee3a  mov r12,[r0+]
0bee3c  cmp r4,[r1]
0bee3e  jmpa cc_UGT,0x0beed2
0bee42  movb RL1,[r12]
0bee44  jmpr cc_EQ,0x0bee5c
0bee46  movb RL1,[r8+#0xe9]
0bee4a  jmpa cc_NE,0x0befa2
0bee4e  movb RL7,#0x20
0bee52  mov r12,[r8+#0xe2]
0bee56  movb [r12],0x13a
0bee5a  jmpr cc_UC,0x0bee70
0bee5c  LAB_0bee5c: movb RL1,[r8+#0xea]
0bee60  jmpa cc_NE,0x0befa2
0bee64  movb RL6,#0x20
0bee68  mov r12,[r8+#0xe4]
0bee6c  movb [r12],0x13d
0bee70  LAB_0bee70: mov r12,[r8+#0xce]
0bee74  mov [r12],[r13]
0bee76  mov r12,#0x0
0bee78  mov [r13],r12
0bee7a  mov [r8+#0xca],r12
0bee7e  movb RL1,0x46c
0bee82  movb [r8+#0xd9],RL1
0bee86  movb RL1,[r9+#0x4]
0bee8a  movb RL2,[r8+#0x12]
0bee8e  cmpb RL1,RL2
0bee90  jmpr cc_NC,0x0bee9a
0bee92  movb RL1,#0x1
0bee94  movb [r8+#0xdb],RL1
0bee98  jmpr cc_UC,0x0beea0
0bee9a  LAB_0bee9a: movb RL1,#0x0
0bee9c  movb [r8+#0xdb],RL1
0beea0  LAB_0beea0: mov r12,r8
0beea2  add r12,#0xda
0beea6  movb RL1,[r12]
0beea8  cmpb RL1,#0xff
0beeac  jmpr cc_NC,0x0beeb4
0beeae  movb RL1,[r12]
0beeb0  addb RL1,#0x1
0beeb2  movb [r12],RL1
0beeb4  LAB_0beeb4: mov r12,r8
0beeb6  add r12,#0xde
0beeba  mov r13,[r12]
0beebc  movb RL1,[r13]
0beebe  cmpb RL1,#0xff
0beec2  jmpa cc_NC,0x0befa2
0beec6  mov r13,[r12]
0beec8  movb RL1,[r13]
0beeca  addb RL1,#0x1
0beecc  movb [r13],RL1
0beece  jmpa cc_UC,0x0befa2
0beed2  LAB_0beed2: mov [-r0],r12
0beed4  mov [-r0],r13
0beed6  mov r12,#0x150
0beeda  mov r13,#0x1e
0beede  calls 0x0a3364
0beee2  mov r12,[r8+#0xca]
0beee6  mov r13,[r0+]
0beee8  mov r14,r12
0beeea  mov r12,[r0+]
0beeec  cmp r4,r14
0beeee  jmpa cc_UGT,0x0befa2
0beef2  mov [-r0],r13
0beef4  mov [-r0],r12
0beef6  movb RL1,[r9+#0x4]
0beefa  movbz r12,RL1
0beefc  movb RL1,[r9+#0x19]
0bef00  movbz r13,RL1
0bef02  calls 0x0a4e82
0bef06  mov [-r0],r4
0bef08  mov r12,[r0+#0x6]
0bef0c  add r12,#0xa
0bef10  mov r14,r12
0bef12  mov r12,[r14+]
0bef14  mov r13,[r14]
0bef16  calls 0x0a3372
0bef1a  movbz r12,RL4
0bef1c  movbz r13,0x173
0bef20  shl r13,#0x2
0bef22  calls 0x0a4abc
0bef26  mov r1,[r0+]
0bef28  mov r12,[r0+]
0bef2a  mov r13,[r0+]
0bef2c  cmpb RL1,RL4
0bef2e  jmpr cc_C,0x0bef8e
0bef30  movb RL1,[r8+#0xe9]
0bef34  jmpr cc_NE,0x0bef58
0bef36  movb RL1,[r12]
0bef38  jmpr cc_NE,0x0bef40
0bef3a  movb RL1,0x46b
0bef3e  jmpr cc_EQ,0x0bef58
0bef40  LAB_0bef40: movb RL7,#0x1
0bef42  mov r14,r8
0bef44  add r14,#0xe2
0bef48  mov r15,[r14]
0bef4a  movb RL1,[r15]
0bef4c  cmpb RL1,#0x0
0bef4e  jmpr cc_ULE,0x0bef58
0bef50  mov r15,[r14]
0bef52  movb RL1,[r15]
0bef54  subb RL1,#0x1
0bef56  movb [r15],RL1
0bef58  LAB_0bef58: movb RL1,[r8+#0xea]
0bef5c  jmpr cc_NE,0x0bef80
0bef5e  movb RL1,[r12]
0bef60  jmpr cc_EQ,0x0bef68
0bef62  movb RL1,0x46b
0bef66  jmpr cc_EQ,0x0bef80
0bef68  LAB_0bef68: movb RL6,#0x1
0bef6a  mov r12,r8
0bef6c  add r12,#0xe4
0bef70  mov r14,[r12]
0bef72  movb RL1,[r14]
0bef74  cmpb RL1,#0x0
0bef76  jmpr cc_ULE,0x0bef80
0bef78  mov r14,[r12]
0bef7a  movb RL1,[r14]
0bef7c  subb RL1,#0x1
0bef7e  movb [r14],RL1
0bef80  LAB_0bef80: mov r12,[r8+#0xce]
0bef84  mov [r12],[r13]
0bef86  movb RL1,[r9+#0x4]
0bef8a  movb [r9+#0x19],RL1
0bef8e  LAB_0bef8e: mov r12,#0x0
0bef90  mov [r13],r12
0bef92  mov [r8+#0xca],r12
0bef96  jmpr cc_UC,0x0befa2
0bef98  LAB_0bef98: movb RL1,#0x0
0bef9a  movb [r8+#0xd6],RL1
0bef9e  movb [r8+#0xd9],RL1
0befa2  LAB_0befa2: cmp r9,#0xd504
0befa6  jmpr cc_NE,0x0befb8
0befa8  movbz r12,RL7
0befaa  calls 0x0bf398
0befae  movb RL1,#0x0
0befb0  bmov r1.0x0,0xff10.0x6
0befb4  movb [r8+#0xd3],RL1
0befb8  LAB_0befb8: cmp r9,#0xd638
0befbc  jmpr cc_NE,0x0befde
0befbe  movbz r12,RL7
0befc0  calls 0x0bf3c2
0befc4  movb RL7,#0x0
0befc6  bmov r7.0x0,0xff10.0x6
0befca  movb [r8+#0xd4],RL7
0befce  movbz r12,RL6
0befd0  calls 0x0bf3ec
0befd4  movb RL6,#0x0
0befd6  bmov r6.0x0,0xff10.0x6
0befda  movb [r8+#0xd5],RL6
0befde  LAB_0befde: movb RL7,#0x0
0befe0  jb 0xfd50.0x7,0x0befe8
0befe4  jmpa cc_UC,0x0bf156
0befe8  LAB_0befe8: mov r6,r8
0befea  add r6,#0xd0
0befee  mov r12,[r6]
0beff0  cmp r12,#0x5
0beff2  jmpa cc_UGT,0x0bf172
0beff6  shl r12,#0x1
0beff8  add r12,#0x9c66
0beffc  mov r12,[r12]
0beffe  switchD: jmpi cc_UC,[r12]
0bf000  caseD_0: mov r12,[r0]
0bf002  mov r13,[r12]
0bf004  movb RL1,[r13]
0bf006  movb [r9+#0x18],RL1
0bf00a  mov r12,0xd67a
0bf00e  mov [r8+#0xcc],r12
0bf012  bset 0xfd50.0x4
0bf014  mov r12,#0x1
0bf016  mov [r6],r12
0bf018  jmpa cc_UC,0x0bf172
0bf01c  caseD_5: mov r6,0xd4dc
0bf020  cmp r6,#0x5
0bf022  jmpr cc_EQ,0x0bf02c
0bf024  movb RL1,0xd40c
0bf028  jmpa cc_EQ,0x0bf172
0bf02c  LAB_0bf02c: mov r6,0xd610
0bf030  cmp r6,#0x5
0bf032  jmpr cc_EQ,0x0bf03c
0bf034  movb RL1,0xd540
0bf038  jmpa cc_EQ,0x0bf172
0bf03c  LAB_0bf03c: bclr 0xfd50.0x4
0bf03e  bset 0xfd50.0x5
0bf040  jmpa cc_UC,0x0bf172
0bf044  caseD_1: mov r12,[r0]
0bf046  mov r1,[r12+#0x6]
0bf04a  mov r12,r8
0bf04c  add r12,#0xcc
0bf050  mov r2,r12
0bf052  mov r13,0xd67a
0bf056  sub r13,[r2]
0bf058  cmp r13,[r1]
0bf05a  jmpa cc_NC,0x0bf146
0bf05e  mov [-r0],r12
0bf060  mov r13,[r0+#0x2]
0bf064  mov r14,[r13]
0bf066  movb RL1,[r14]
0bf068  movbz r12,RL1
0bf06a  movbz r13,0xf4
0bf06e  calls 0x0a4e94
0bf072  movb RL1,[r8+#0x12]
0bf076  mov r12,[r0+]
0bf078  cmpb RL4,RL1
0bf07a  jmpa cc_UGT,0x0bf172
0bf07e  mov r13,[r0]
0bf080  mov r14,[r13+#0x4]
0bf084  movb RL1,[r14]
0bf086  movb [r9+#0x18],RL1
0bf08a  mov [r12],0xd67a
0bf08e  mov r12,#0x2
0bf090  mov [r6],r12
0bf092  jmpa cc_UC,0x0bf172
0bf096  caseD_2: mov r12,[r0]
0bf098  mov r1,[r12+#0x6]
0bf09c  mov r12,r8
0bf09e  add r12,#0xcc
0bf0a2  mov r2,r12
0bf0a4  mov r13,0xd67a
0bf0a8  sub r13,[r2]
0bf0aa  cmp r13,[r1]
0bf0ac  jmpa cc_NC,0x0bf146
0bf0b0  mov [-r0],r12
0bf0b2  mov r13,[r0+#0x2]
0bf0b6  mov r14,[r13+#0x4]
0bf0ba  movb RL1,[r14]
0bf0bc  movbz r12,RL1
0bf0be  movbz r13,0xf4
0bf0c2  calls 0x0a42ce
0bf0c6  movb RL1,[r8+#0x12]
0bf0ca  mov r12,[r0+]
0bf0cc  cmpb RL4,RL1
0bf0ce  jmpa cc_C,0x0bf172
0bf0d2  mov [-r0],r12
0bf0d4  mov r1,r12
0bf0d6  mov r12,0xd67a
0bf0da  sub r12,[r1]
0bf0dc  calls 0x0a4c94
0bf0e0  movb [r8+#0xe0],RL4
0bf0e4  mov r12,[r0+]
0bf0e6  mov r13,[r0]
0bf0e8  mov r14,[r13]
0bf0ea  movb RL1,[r14]
0bf0ec  movb [r9+#0x18],RL1
0bf0f0  mov [r12],0xd67a
0bf0f4  mov r12,#0x3
0bf0f6  mov [r6],r12
0bf0f8  jmpa cc_UC,0x0bf172
0bf0fc  caseD_3: mov r12,[r0]
0bf0fe  mov r1,[r12+#0x6]
0bf102  mov r12,r8
0bf104  add r12,#0xcc
0bf108  mov r2,r12
0bf10a  mov r13,0xd67a
0bf10e  sub r13,[r2]
0bf110  cmp r13,[r1]
0bf112  jmpr cc_NC,0x0bf146
0bf114  mov [-r0],r12
0bf116  mov r13,[r0+#0x2]
0bf11a  mov r14,[r13]
0bf11c  movb RL1,[r14]
0bf11e  movbz r12,RL1
0bf120  movbz r13,0xf4
0bf124  calls 0x0a4e94
0bf128  movb RL1,[r8+#0x12]
0bf12c  mov r12,[r0+]
0bf12e  cmpb RL4,RL1
0bf130  jmpr cc_UGT,0x0bf172
0bf132  mov r1,r12
0bf134  mov r12,0xd67a
0bf138  sub r12,[r1]
0bf13a  calls 0x0a4c94
0bf13e  movb [r8+#0xe1],RL4
0bf142  movb RL7,#0x1
0bf144  jmpr cc_UC,0x0bf150
0bf146  LAB_0bf146: mov r12,#0x4
0bf148  mov [r6],r12
0bf14a  jmpr cc_UC,0x0bf172
0bf14c  caseD_4: movb RL7,#0x40
0bf150  LAB_0bf150: mov r12,#0x5
0bf152  mov [r6],r12
0bf154  jmpr cc_UC,0x0bf172
0bf156  LAB_0bf156: bclr 0xfd50.0x4
0bf158  bclr 0xfd50.0x5
0bf15a  mov 0xd4dc,0xff1c
0bf15e  movb 0xd4ec,0xff1c
0bf162  movb 0xd4ed,0xff1c
0bf166  mov 0xd610,0xff1c
0bf16a  movb 0xd620,0xff1c
0bf16e  movb 0xd621,0xff1c
0bf172  default: movbz r12,RL7
0bf174  calls 0x0bf416
0bf178  movb RL6,#0x0
0bf17a  bmov r6.0x0,0xff10.0x6
0bf17e  movb [r8+#0xd7],RL6
0bf182  mov r6,0xd3ea
0bf186  cmp r6,#0x2
0bf188  jmpr cc_NE,0x0bf1f0
0bf18a  mov r7,[r0]
0bf18c  mov r12,[r7]
0bf18e  movb RL1,[r12]
0bf190  movbz r12,RL1
0bf192  mov r13,[r7+#0x2]
0bf196  movb RL1,[r13]
0bf198  movbz r13,RL1
0bf19a  calls 0x0a4e94
0bf19e  movb 0xc94e,RL4
0bf1a2  mov r12,r9
0bf1a4  add r12,#0x4
0bf1a6  movb RL6,[r12]
0bf1a8  cmpb RL6,0xc94e
0bf1ac  jmpr cc_C,0x0bf1e2
0bf1ae  mov r13,r8
0bf1b0  add r13,#0x12
0bf1b4  movb RL6,[r13]
0bf1b6  cmpb RL6,0xc94e
0bf1ba  jmpr cc_C,0x0bf1e2
0bf1bc  mov r9,r12
0bf1be  mov r6,r13
0bf1c0  movbz r12,RL4
0bf1c2  movbz r13,0xf7
0bf1c6  calls 0x0a42ce
0bf1ca  movb 0xc94e,RL4
0bf1ce  mov r13,r6
0bf1d0  mov r12,r9
0bf1d2  movb RL6,[r12]
0bf1d4  cmpb RL6,0xc94e
0bf1d8  jmpr cc_NC,0x0bf1e2
0bf1da  movb RL6,[r13]
0bf1dc  cmpb RL6,0xc94e
0bf1e0  jmpr cc_C,0x0bf1ea
0bf1e2  LAB_0bf1e2: movb RL6,#0x0
0bf1e4  movb [r8+#0xd8],RL6
0bf1e8  jmpr cc_UC,0x0bf1f0
0bf1ea  LAB_0bf1ea: movb RL6,#0x1
0bf1ec  movb [r8+#0xd8],RL6
0bf1f0  LAB_0bf1f0: add r0,#0x2
0bf1f2  mov r6,[r0+]
0bf1f4  mov r7,[r0+]
0bf1f6  mov r8,[r0+]
0bf1f8  mov r9,[r0+]
0bf1fa  rets
*/
