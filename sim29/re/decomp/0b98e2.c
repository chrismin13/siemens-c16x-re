// cam_ctrl_mode @ 0b98e2  (2070 bytes)

/* Phaser operating mode, park end-stop learning, thermal re-adaptation & measured angle filter ->
   param+0x24/+0x25 (0x92EEE/0x92EF2; S75 twin 0bcb90) */

void cam_ctrl_mode(ushort param_1)

{
  byte *pbVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  bool bVar5;
  byte bVar6;
  byte bVar7;
  char cVar8;
  undefined1 uVar9;
  undefined2 uVar10;
  ushort uVar11;
  
  sVar4 = v_cam_struct_ptr;
  sVar3 = v_cam_param_ptr;
  if (sVar4 == -0x3482) {
    uVar11 = v_cam_flags_a;
    v_cam_flags_a = uVar11 & 0xffbf;
  }
  else {
    cVar8 = v_cam_in_struct;
    if ((cVar8 == '\0') || (sVar4 != -0x336c)) {
      uVar11 = v_cam_flags_a;
      v_cam_flags_a = uVar11 | 0x40;
    }
    else {
      uVar11 = v_cam_flags_a;
      v_cam_flags_a = uVar11 & 0xffbf;
    }
  }
  cVar8 = v_cam_ctrl_substate._0_1_;
  if (*(char *)((uint3)(sVar4 + 0x1eU & 0x3fff) + 0xf0000) != cVar8) {
    sVar2 = v_cam_ctrl_substate;
    if (sVar2 == 3) {
      uVar11 = v_cam_flags_a;
      v_cam_flags_a = uVar11 & 0xffdf;
    }
    else if (((sVar2 == 1) || (sVar2 == 7)) || (sVar2 == 0xe)) {
      uVar11 = v_cam_flags_a;
      v_cam_flags_a = uVar11 & 0xffdf;
      DAT_00f824 = 0;
      uVar11 = v_cam_flags_a;
      v_cam_flags_a = uVar11 & 0xfff7;
      uVar11 = v_cam_flags_a;
      v_cam_flags_a = uVar11 & 0xfffb;
      *(undefined1 *)((uint3)(sVar4 + 0x1fU & 0x3fff) + 0xf0000) = 0;
      DAT_00e19c = 0x40;
    }
  }
  uVar9 = v_cam_ctrl_substate._0_1_;
  *(undefined1 *)((uint3)(sVar4 + 0x1eU & 0x3fff) + 0xf0000) = uVar9;
  uVar10 = v_cam_ctrl_state;
  switch(uVar10) {
  case 0:
    *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
    if (*(char *)((uint3)(sVar4 + 3U & 0x3fff) + 0xf0000) == '\0') {
      *(undefined1 *)((uint3)(sVar4 + 0x17U & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000);
    }
    *(undefined1 *)((uint3)(sVar3 + 0x24U & 0x3fff) + 0xf0000) =
         *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000);
    break;
  case 1:
    if (*(char *)((uint3)(sVar4 + 3U & 0x3fff) + 0xf0000) == '\0') {
      *(undefined1 *)((uint3)(sVar4 + 0x17U & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000);
      cVar8 = DAT_00e19d;
      if (cVar8 == '\0') {
        *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) =
             *(undefined1 *)
              ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
      }
      else {
        uVar9 = lib_clamp_s16((ushort)*(byte *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000) +
                              *(short *)((uint3)(sVar4 + 0xeU & 0x3fff) + 0xf0000),0,0xff);
        *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) = uVar9;
      }
    }
    else {
      cVar8 = DAT_00e19d;
      if (cVar8 == '\0') {
        *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) =
             *(undefined1 *)
              ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
      }
      else {
        uVar9 = lib_clamp_s16((ushort)*(byte *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000) +
                              *(short *)((uint3)(sVar4 + 0xeU & 0x3fff) + 0xf0000) +
                              (short)*(char *)((uint3)(sVar4 + 0x13U & 0x3fff) + 0xf0000),0,0xff);
        *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) = uVar9;
      }
    }
    *(undefined1 *)((uint3)(sVar3 + 0x24U & 0x3fff) + 0xf0000) =
         *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000);
    break;
  case 2:
    if (*(char *)((uint3)(sVar4 + 3U & 0x3fff) + 0xf0000) == '\0') {
      uVar9 = lib_clamp_s16((ushort)*(byte *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000) +
                            *(short *)((uint3)(sVar4 + 0xeU & 0x3fff) + 0xf0000),0,0xff);
      *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) = uVar9;
      *(undefined1 *)((uint3)(sVar4 + 0x17U & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000);
    }
    else {
      uVar9 = lib_clamp_s16((ushort)*(byte *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000) +
                            *(short *)((uint3)(sVar4 + 0xeU & 0x3fff) + 0xf0000) +
                            (short)*(char *)((uint3)(sVar4 + 0x13U & 0x3fff) + 0xf0000),0,0xff);
      *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) = uVar9;
    }
    *(undefined1 *)((uint3)(sVar3 + 0x24U & 0x3fff) + 0xf0000) =
         *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000);
    bVar5 = true;
    cVar8 = v_cam_in_struct;
    if (cVar8 == '\0') {
      bVar7 = lib_sub_sat_u8(c_cam_in_park,DAT_0f1854);
      bVar6 = v_cam_in_tgt;
      if (bVar7 < bVar6) {
        bVar5 = true;
      }
      else {
        bVar5 = false;
      }
    }
    cVar8 = v_cam_ex_struct;
    if (cVar8 == '\0') {
      bVar7 = lib_sub_sat_u8(c_cam_ex_park,DAT_0f1854);
      bVar6 = v_cam_ex_tgt;
      if ((bVar7 < bVar6) && (bVar5)) {
        bVar5 = true;
      }
      else {
        bVar5 = false;
      }
    }
    if (((DAT_0f1ea5 == 0) || (uVar11 = v_eng_state_flags, (uVar11 & 0x4000) != 0)) || (!bVar5)) {
LAB_0b9f46:
      uVar11 = v_cam_flags_a;
      v_cam_flags_a = uVar11 & 0xffdf;
      uVar11 = v_cam_flags_a;
      v_cam_flags_a = uVar11 & 0xffef;
      DAT_00f824 = 0;
    }
    else {
      bVar6 = DAT_00e19c;
      uVar10 = lib_mul_s16_u16_sat(bVar6 - 0x40,DAT_0f1f38);
      uVar9 = v_ect_at_start;
      uVar11 = lib_add_u16_s16_sat_u16(uVar9,uVar10);
      bVar6 = v_ect;
      if (bVar6 < uVar11) {
        bVar6 = DAT_00e19c;
        uVar10 = lib_limit_s16_signed(bVar6 - 0x42,0xffc0);
        uVar10 = lib_mul_s16_u16_sat(uVar10,DAT_0f1f38);
        uVar9 = v_ect_at_start;
        uVar11 = lib_add_u16_s16_sat_u16(uVar9,uVar10);
        bVar6 = v_ect;
        if (uVar11 < bVar6) goto LAB_0b9f46;
      }
      uVar11 = v_cam_flags_a;
      if ((uVar11 & 0x10) != 0) goto LAB_0b9f46;
      uVar11 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar4 + 0x1bU & 0x3fff) + 0xf0000),
                              *(undefined1 *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000));
      if (DAT_0f1869 < (byte)((uVar11 & 0xff) >> 1)) {
        uVar11 = v_cam_flags_a;
        v_cam_flags_a = uVar11 & 0xffdf;
        uVar11 = v_cam_flags_a;
        v_cam_flags_a = uVar11 & 0xffef;
        DAT_00f824 = 0;
      }
      else {
        uVar11 = v_cam_flags_a;
        if ((uVar11 & 0x20) == 0) {
          uVar11 = v_cam_flags_a;
          v_cam_flags_a = uVar11 | 0x20;
          DAT_00f824 = (ushort)DAT_0f1ea5;
        }
      }
    }
    if (((*(char *)((uint3)(sVar4 + 3U & 0x3fff) + 0xf0000) != '\0') &&
        (uVar11 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar4 + 0x19U & 0x3fff) + 0xf0000),
                                 *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000)),
        (byte)((uVar11 & 0xff) >> 1) <= DAT_0f1852)) &&
       ((*(short *)((uint3)(sVar4 + 0x32U & 0x3fff) + 0xf0000) == 1 ||
        (*(short *)((uint3)(sVar4 + 0x32U & 0x3fff) + 0xf0000) == 2)))) {
      cVar8 = lib_sub_u8_sat_s8(*(undefined1 *)((uint3)(sVar4 + 0x18U & 0x3fff) + 0xf0000),
                                *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000));
      uVar10 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0xf0000),
                               (short)cVar8 * (ushort)DAT_0f18ca);
      *(undefined2 *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0xf0000) = uVar10;
    }
    if (sVar3 == -0x3394) {
      *(undefined2 *)
       ((uint3)(*(ushort *)((uint3)(sVar4 + 0x10U & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0xf0000);
    }
    if (sVar3 == -0x327e) {
      uVar11 = sVar4 + 0x12;
      if (*(short *)((uint3)(uVar11 & 0x3fff) + 0xf0000) == -0x8000) {
        *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000) = 0x8001;
      }
      *(short *)((uint3)(*(ushort *)((uint3)(sVar4 + 0x10U & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000)
           = -*(short *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
    }
    break;
  case 3:
    if (*(char *)((uint3)(sVar4 + 3U & 0x3fff) + 0xf0000) == '\0') {
      uVar11 = v_cam_flags_b;
      if (((uVar11 & 0x80) == 0) && (uVar11 = v_mon_flags_fd2c, (uVar11 & 0x40) == 0)) {
        *(undefined1 *)((uint3)(sVar4 + 0x17U & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000);
        cVar8 = DAT_00e19d;
        if (cVar8 == '\0') {
          *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
        }
        else {
          uVar10 = lib_add_u16_s16_sat_u16
                             (*(undefined1 *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000),
                              *(undefined2 *)((uint3)(sVar4 + 0xeU & 0x3fff) + 0xf0000));
          uVar9 = lib_u16_to_u8_sat(uVar10);
          *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) = uVar9;
        }
      }
      else {
        uVar9 = *(undefined1 *)
                 ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(sVar4 + 0x17U & 0x3fff) + 0xf0000) = uVar9;
        *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) = uVar9;
      }
    }
    else {
      uVar11 = v_cam_flags_b;
      if (((uVar11 & 0x80) == 0) && (uVar11 = v_mon_flags_fd2c, (uVar11 & 0x40) == 0)) {
        cVar8 = DAT_00e19d;
        if (cVar8 == '\0') {
          *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
        }
        else {
          uVar9 = lib_clamp_s16((ushort)*(byte *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000) +
                                *(short *)((uint3)(sVar4 + 0xeU & 0x3fff) + 0xf0000) +
                                (short)*(char *)((uint3)(sVar4 + 0x13U & 0x3fff) + 0xf0000),0,0xff);
          *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) = uVar9;
        }
      }
      else {
        *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) =
             *(undefined1 *)
              ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
      }
    }
    *(undefined1 *)((uint3)(sVar3 + 0x24U & 0x3fff) + 0xf0000) =
         *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000);
    break;
  case 4:
    if (*(byte *)((uint3)(sVar4 + 0x1dU & 0x3fff) + 0xf0000) < 2) {
      *(char *)((uint3)(sVar4 + 0x1dU & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(sVar4 + 0x1dU & 0x3fff) + 0xf0000) + '\x01';
    }
    else {
      uVar9 = DAT_00e2d4;
      bVar6 = lib_step1d_u8_x8(0x6ee6,uVar9);
      if (*(char *)((uint3)(sVar4 + 3U & 0x3fff) + 0xf0000) == '\0') {
        if (*(char *)((uint3)(sVar4 + 0x1fU & 0x3fff) + 0xf0000) == '\0') {
          *(undefined1 *)((uint3)(sVar4 + 0x1fU & 0x3fff) + 0xf0000) = 1;
          *(undefined1 *)((uint3)(sVar4 + 0x16U & 0x3fff) + 0xf0000) =
               *(undefined1 *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000);
        }
        if (*(byte *)((uint3)(sVar4 + 0x1fU & 0x3fff) + 0xf0000) <= bVar6) {
          bVar7 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar4 + 0x16U & 0x3fff) + 0xf0000),
                                 *(undefined1 *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000));
          pbVar1 = *(byte **)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
          if (bVar7 == *pbVar1 || bVar7 < *pbVar1) {
            *(undefined1 *)((uint3)(sVar4 + 0x15U & 0x3fff) + 0xf0000) = 1;
          }
          else {
            *(undefined1 *)((uint3)(sVar4 + 0x15U & 0x3fff) + 0xf0000) = 0;
            *(undefined1 *)((uint3)(sVar4 + 0x1fU & 0x3fff) + 0xf0000) = 0;
          }
          if ((*(char *)((uint3)(sVar4 + 0x15U & 0x3fff) + 0xf0000) == '\0') ||
             (uVar11 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000),
                                      *(undefined1 *)((uint3)(sVar4 + 0x1bU & 0x3fff) + 0xf0000)),
             DAT_0f1853 < (byte)((uVar11 & 0xff) >> 1))) {
            *(undefined1 *)((uint3)(sVar4 + 0x20U & 0x3fff) + 0xf0000) = 0;
          }
          else {
            uVar10 = lib_lerp_u16(*(undefined2 *)
                                   ((uint3)(*(ushort *)((uint3)(sVar4 + 10U & 0x3fff) + 0xf0000) &
                                           0x3fff) + 0xf0000),
                                  (ushort)*(byte *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000) << 8,
                                  (ushort)DAT_0f18d6 << 8);
            *(undefined2 *)
             ((uint3)(*(ushort *)((uint3)(sVar4 + 10U & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) =
                 uVar10;
            *(undefined1 *)((uint3)(sVar4 + 0x20U & 0x3fff) + 0xf0000) = 1;
          }
        }
        if (bVar6 <= *(byte *)((uint3)(sVar4 + 0x1fU & 0x3fff) + 0xf0000)) {
          bVar7 = lib_sub_sat_u8(*(undefined1 *)
                                  ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff
                                          ) + 0xf0000),c_cam_park_pos_tol);
          if ((*(byte *)((uint3)(*(short *)((uint3)(sVar4 + 10U & 0x3fff) + 0xf0000) + 1U & 0x3fff)
                        + 0xf0000) < bVar7) ||
             (bVar7 = lib_add_sat_u8(*(undefined1 *)
                                      ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) &
                                              0x3fff) + 0xf0000),c_cam_park_pos_tol),
             bVar7 < *(byte *)((uint3)(*(short *)((uint3)(sVar4 + 10U & 0x3fff) + 0xf0000) + 1U &
                                      0x3fff) + 0xf0000))) {
            bVar7 = *(byte *)((uint3)(*(short *)((uint3)(sVar4 + 10U & 0x3fff) + 0xf0000) + 1U &
                                     0x3fff) + 0xf0000);
            pbVar1 = *(byte **)((uint3)(param_1 & 0x3fff) + 0xf0000);
            if (bVar7 == *pbVar1 || bVar7 < *pbVar1) {
              *(ushort *)((uint3)(sVar4 + 0xeU & 0x3fff) + 0xf0000) = (ushort)c_cam_park_pos_tol;
            }
            else {
              *(ushort *)((uint3)(sVar4 + 0xeU & 0x3fff) + 0xf0000) = -(ushort)c_cam_park_pos_tol;
            }
          }
          else {
            *(ushort *)((uint3)(sVar4 + 0xeU & 0x3fff) + 0xf0000) =
                 (ushort)*(byte *)((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff
                                          ) + 0xf0000) -
                 (ushort)*(byte *)((uint3)(*(short *)((uint3)(sVar4 + 10U & 0x3fff) + 0xf0000) + 1U
                                          & 0x3fff) + 0xf0000);
          }
        }
      }
      if (*(char *)((uint3)(sVar4 + 3U & 0x3fff) + 0xf0000) != '\0') {
        if (((*(char *)((uint3)(sVar4 + 0x1fU & 0x3fff) + 0xf0000) != '\0') &&
            (*(byte *)((uint3)(sVar4 + 0x1fU & 0x3fff) + 0xf0000) <= bVar6)) &&
           (*(char *)((uint3)(sVar4 + 0x20U & 0x3fff) + 0xf0000) != '\0')) {
          if (*(char *)((uint3)(sVar4 + 0x13U & 0x3fff) + 0xf0000) == -0x80) {
            *(undefined1 *)((uint3)(sVar4 + 0x13U & 0x3fff) + 0xf0000) = 0x81;
          }
          cVar8 = lib_sub_u8_sat_s8(*(undefined1 *)((uint3)(sVar4 + 0x1aU & 0x3fff) + 0xf0000),
                                    *(undefined1 *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000));
          cVar8 = lib_add_sat_s8((short)cVar8,
                                 (short)-*(char *)((uint3)(sVar4 + 0x13U & 0x3fff) + 0xf0000));
          uVar10 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0xf0000),
                                   (short)cVar8 * (ushort)DAT_0f18cb);
          *(undefined2 *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0xf0000) = uVar10;
          if (*(char *)((uint3)(sVar4 + 0x1fU & 0x3fff) + 0xf0000) != -1) {
            *(char *)((uint3)(sVar4 + 0x1fU & 0x3fff) + 0xf0000) =
                 *(char *)((uint3)(sVar4 + 0x1fU & 0x3fff) + 0xf0000) + '\x01';
          }
        }
        uVar11 = v_cam_flags_a;
        if ((uVar11 & 0x40) == 0) {
          bVar5 = true;
          cVar8 = v_cam_in_struct;
          if (cVar8 == '\0') {
            bVar7 = DAT_00cb9d;
            if ((ushort)bVar7 < bVar6 + 1) {
              bVar5 = false;
            }
            else {
              bVar5 = true;
            }
          }
          cVar8 = v_cam_ex_struct;
          if (cVar8 == '\0') {
            bVar7 = DAT_00ccb3;
            if (((ushort)bVar7 < bVar6 + 1) || (!bVar5)) {
              bVar5 = false;
            }
            else {
              bVar5 = true;
            }
          }
          if (bVar5) {
            cVar8 = v_cam_in_struct;
            if (cVar8 == '\0') {
              DAT_00cb9d = 0;
            }
            cVar8 = v_cam_ex_struct;
            if (cVar8 == '\0') {
              DAT_00ccb3 = 0;
            }
            cVar8 = DAT_00e19c;
            if (cVar8 != -1) {
              DAT_00e19c = cVar8 + '\x01';
            }
            sVar2 = v_cam_ctrl_substate;
            if (sVar2 == 0xc) {
              DAT_00e19d = 1;
              uVar11 = v_cam_flags_a;
              v_cam_flags_a = uVar11 | 4;
            }
            else {
              sVar2 = v_cam_ctrl_substate;
              if (sVar2 == 5) {
                uVar11 = v_cam_flags_a;
                v_cam_flags_a = uVar11 & 0xfff7;
                bVar6 = DAT_00e19c;
                uVar10 = lib_limit_s16_signed(bVar6 - 0x42,0xffc0);
                uVar10 = lib_mul_s16_u16_sat(uVar10,DAT_0f1f38);
                uVar9 = v_ect_at_start;
                uVar11 = lib_add_u16_s16_sat_u16(uVar9,uVar10);
                bVar6 = v_ect;
                if (bVar6 <= uVar11) {
                  uVar9 = DAT_00e19c;
                  uVar9 = lib_sub_sat_u8(uVar9,2);
                  DAT_00e19c = uVar9;
                }
              }
            }
          }
        }
      }
      if (*(char *)((uint3)(sVar4 + 3U & 0x3fff) + 0xf0000) == '\0') {
        *(undefined1 *)((uint3)(sVar4 + 0x17U & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000);
        cVar8 = DAT_00e19d;
        if (cVar8 == '\0') {
          *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
        }
        else {
          uVar9 = lib_clamp_s16(((ushort)*(byte *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000) +
                                (ushort)*(byte *)((uint3)(*(ushort *)
                                                           ((uint3)(param_1 & 0x3fff) + 0xf0000) &
                                                         0x3fff) + 0xf0000)) -
                                (ushort)*(byte *)((uint3)(*(short *)((uint3)(sVar4 + 10U & 0x3fff) +
                                                                    0xf0000) + 1U & 0x3fff) +
                                                 0xf0000),0,0xff);
          *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) = uVar9;
        }
      }
      else {
        sVar2 = v_cam_ctrl_substate;
        if (sVar2 == 5) {
          uVar9 = lib_clamp_s16((((ushort)*(byte *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000) +
                                 (ushort)*(byte *)((uint3)(*(ushort *)
                                                            ((uint3)(param_1 & 0x3fff) + 0xf0000) &
                                                          0x3fff) + 0xf0000)) -
                                (ushort)*(byte *)((uint3)(*(short *)((uint3)(sVar4 + 10U & 0x3fff) +
                                                                    0xf0000) + 1U & 0x3fff) +
                                                 0xf0000)) +
                                (short)*(char *)((uint3)(sVar4 + 0x13U & 0x3fff) + 0xf0000),0,0xff);
          *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) = uVar9;
        }
      }
      *(undefined1 *)((uint3)(sVar3 + 0x24U & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000);
      sVar2 = v_cam_ctrl_substate;
      if ((sVar2 == 5) &&
         (((bVar6 = lib_sub_sat_u8(*(undefined1 *)
                                    ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) &
                                            0x3fff) + 0xf0000),DAT_0f1854),
           *(byte *)((uint3)(sVar3 + 4U & 0x3fff) + 0xf0000) < bVar6 ||
           ((*(char *)((uint3)(sVar4 + 0x15U & 0x3fff) + 0xf0000) == '\0' &&
            (*(char *)((uint3)(sVar4 + 3U & 0x3fff) + 0xf0000) == '\0')))) ||
          (uVar11 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar4 + 0x1bU & 0x3fff) + 0xf0000),
                                   *(undefined1 *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000)),
          DAT_0f1869 <= (byte)((uVar11 & 0xff) >> 1))))) {
        uVar11 = v_cam_flags_a;
        v_cam_flags_a = uVar11 | 0x10;
        uVar11 = v_cam_flags_a;
        v_cam_flags_a = uVar11 & 0xfff7;
        cVar8 = v_cam_in_struct;
        if (cVar8 == '\0') {
          DAT_00cb9d = 0;
        }
        cVar8 = v_cam_ex_struct;
        if (cVar8 == '\0') {
          DAT_00ccb3 = 0;
        }
      }
    }
    if (sVar3 == -0x3394) {
      *(undefined2 *)((uint3)(sVar4 + 0xcU & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(sVar4 + 0xeU & 0x3fff) + 0xf0000);
      *(undefined2 *)
       ((uint3)(*(ushort *)((uint3)(sVar4 + 0x10U & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0xf0000);
    }
    if (sVar3 == -0x327e) {
      *(short *)((uint3)(sVar4 + 0xcU & 0x3fff) + 0xf0000) =
           -*(short *)((uint3)(sVar4 + 0xeU & 0x3fff) + 0xf0000);
      uVar11 = sVar4 + 0x12;
      if (*(short *)((uint3)(uVar11 & 0x3fff) + 0xf0000) == -0x8000) {
        *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000) = 0x8001;
      }
      *(short *)((uint3)(*(ushort *)((uint3)(sVar4 + 0x10U & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000)
           = -*(short *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
    }
  }
  *(undefined1 *)((uint3)(sVar4 + 0x19U & 0x3fff) + 0xf0000) =
       *(undefined1 *)((uint3)(sVar4 + 0x18U & 0x3fff) + 0xf0000);
  *(undefined1 *)((uint3)(sVar4 + 0x18U & 0x3fff) + 0xf0000) =
       *(undefined1 *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000);
  *(undefined1 *)((uint3)(sVar4 + 0x1bU & 0x3fff) + 0xf0000) =
       *(undefined1 *)((uint3)(sVar4 + 0x1aU & 0x3fff) + 0xf0000);
  *(undefined1 *)((uint3)(sVar4 + 0x1aU & 0x3fff) + 0xf0000) =
       *(undefined1 *)((uint3)(sVar4 + 2U & 0x3fff) + 0xf0000);
  return;
}


/* ---- disassembly ----
0b98e2  mov [-r0],r12
0b98e4  mov [-r0],r9
0b98e6  mov [-r0],r8
0b98e8  mov [-r0],r7
0b98ea  mov [-r0],r6
0b98ec  mov r8,0xcdac
0b98f0  mov r9,0xcdaa
0b98f4  cmp r8,#0xcb7e
0b98f8  jmpr cc_NE,0x0b98fe
0b98fa  bclr 0xfd40.0x6
0b98fc  jmpr cc_UC,0x0b9912
0b98fe  LAB_0b98fe: movb RL4,0xcb7e
0b9902  cmpb RL4,#0x0
0b9904  jmpr cc_EQ,0x0b9910
0b9906  cmp r8,#0xcc94
0b990a  jmpr cc_NE,0x0b9910
0b990c  bclr 0xfd40.0x6
0b990e  jmpr cc_UC,0x0b9912
0b9910  LAB_0b9910: bset 0xfd40.0x6
0b9912  LAB_0b9912: mov r1,r8
0b9914  add r1,#0x1e
0b9918  movb RL4,[r1]
0b991a  movb RL5,0xcb5a
0b991e  cmpb RL4,RL5
0b9920  jmpr cc_EQ,0x0b9956
0b9922  mov r4,0xcb5a
0b9926  cmp r4,#0x3
0b9928  jmpr cc_EQ,0x0b9954
0b992a  cmp r4,#0x1
0b992c  jmpr cc_EQ,0x0b993a
0b992e  cmp r4,#0x7
0b9930  jmpr cc_EQ,0x0b993a
0b9932  cmp r4,#0xe
0b9936  jmpr cc_EQ,0x0b993a
0b9938  jmpr cc_UC,0x0b9956
0b993a  LAB_0b993a: bclr 0xfd40.0x5
0b993c  mov 0xf824,0xff1c
0b9940  bclr 0xfd40.0x3
0b9942  bclr 0xfd40.0x2
0b9944  movb RL4,#0x0
0b9946  movb [r8+#0x1f],RL4
0b994a  movb RL4,#0x40
0b994e  movb 0xe19c,RL4
0b9952  jmpr cc_UC,0x0b9956
0b9954  LAB_0b9954: bclr 0xfd40.0x5
0b9956  LAB_0b9956: movb RL4,0xcb5a
0b995a  movb [r1],RL4
0b995c  mov r4,0xcb58
0b9960  cmp r4,#0x4
0b9962  jmpa cc_UGT,0x0ba0c8
0b9966  shl r4,#0x1
0b9968  add r4,#0x6ef6
0b996c  mov r4,[r4]
0b996e  switchD: jmpi cc_UC,[r4]
0b9970  caseD_1: movb RL4,[r8+#0x3]
0b9974  cmpb RL4,#0x0
0b9976  jmpr cc_NE,0x0b99b4
0b9978  mov r4,r8
0b997a  add r4,#0x2
0b997c  movb RL5,[r4]
0b997e  movb [r8+#0x17],RL5
0b9982  movb RL4,0xe19d
0b9986  cmpb RL4,#0x0
0b9988  jmpr cc_NE,0x0b9998
0b998a  mov r4,[r0+#0x8]
0b998e  mov r5,[r4]
0b9990  movb RL4,[r5]
0b9992  movb [r8+#0x14],RL4
0b9996  jmpr cc_UC,0x0b99ec
0b9998  LAB_0b9998: movb RL4,[r8+#0x2]
0b999c  movbz r12,RL4
0b999e  mov r4,[r8+#0xe]
0b99a2  add r12,r4
0b99a4  mov r13,#0x0
0b99a6  mov r14,#0xff
0b99aa  calls 0x0989e8
0b99ae  movb [r8+#0x14],RL4
0b99b2  jmpr cc_UC,0x0b99ec
0b99b4  LAB_0b99b4: movb RL4,0xe19d
0b99b8  cmpb RL4,#0x0
0b99ba  jmpr cc_NE,0x0b99ca
0b99bc  mov r4,[r0+#0x8]
0b99c0  mov r5,[r4]
0b99c2  movb RL4,[r5]
0b99c4  movb [r8+#0x14],RL4
0b99c8  jmpr cc_UC,0x0b99ec
0b99ca  LAB_0b99ca: movb RL4,[r8+#0x2]
0b99ce  movbz r12,RL4
0b99d0  mov r4,[r8+#0xe]
0b99d4  add r12,r4
0b99d6  movb RL4,[r8+#0x13]
0b99da  movbs r4,RL4
0b99dc  add r12,r4
0b99de  mov r13,#0x0
0b99e0  mov r14,#0xff
0b99e4  calls 0x0989e8
0b99e8  movb [r8+#0x14],RL4
0b99ec  LAB_0b99ec: movb RL4,[r8+#0x14]
0b99f0  movbz r4,RL4
0b99f2  movb [r9+#0x24],RL4
0b99f6  jmpa cc_UC,0x0ba0c8
0b99fa  caseD_4: mov r4,r8
0b99fc  add r4,#0x1d
0b9a00  movb RL5,[r4]
0b9a02  cmpb RL5,#0x2
0b9a04  jmpa cc_C,0x0b9da8
0b9a08  mov r12,#0x6ee6
0b9a0c  movbz r13,0xe2d4
0b9a10  calls 0x09836c
0b9a14  movb RL6,RL4
0b9a16  mov r4,r8
0b9a18  add r4,#0x3
0b9a1a  movb RL5,[r4]
0b9a1c  cmpb RL5,#0x0
0b9a1e  jmpa cc_NE,0x0b9b50
0b9a22  mov r4,r8
0b9a24  add r4,#0x1f
0b9a28  movb RL5,[r4]
0b9a2a  cmpb RL5,#0x0
0b9a2c  jmpr cc_NE,0x0b9a3c
0b9a2e  movb RL4,#0x1
0b9a30  movb [r8+#0x1f],RL4
0b9a34  movb RL4,[r8+#0x2]
0b9a38  movb [r8+#0x16],RL4
0b9a3c  LAB_0b9a3c: movb RL4,[r8+#0x1f]
0b9a40  cmpb RL4,RL6
0b9a42  jmpr cc_UGT,0x0b9ac6
0b9a44  movb RL4,[r8+#0x16]
0b9a48  movbz r12,RL4
0b9a4a  mov r4,r8
0b9a4c  add r4,#0x2
0b9a4e  movb RL5,[r4]
0b9a50  movbz r13,RL5
0b9a52  calls 0x0990e2
0b9a56  mov r5,[r0+#0x8]
0b9a5a  mov r2,[r5+#0x2]
0b9a5e  cmpb RL4,[r2]
0b9a60  jmpr cc_UGT,0x0b9a6a
0b9a62  movb RL4,#0x1
0b9a64  movb [r8+#0x15],RL4
0b9a68  jmpr cc_UC,0x0b9a74
0b9a6a  LAB_0b9a6a: movb RL4,#0x0
0b9a6c  movb [r8+#0x15],RL4
0b9a70  movb [r8+#0x1f],RL4
0b9a74  LAB_0b9a74: movb RL4,[r8+#0x15]
0b9a78  cmpb RL4,#0x0
0b9a7a  jmpr cc_EQ,0x0b9a96
0b9a7c  movb RL4,[r8+#0x2]
0b9a80  movbz r12,RL4
0b9a82  movb RL4,[r8+#0x1b]
0b9a86  movbz r13,RL4
0b9a88  calls 0x0990e2
0b9a8c  movbz r4,RL4
0b9a8e  shr r4,#0x1
0b9a90  cmpb RL4,0x1853
0b9a94  jmpr cc_ULE,0x0b9a9e
0b9a96  LAB_0b9a96: movb RL4,#0x0
0b9a98  movb [r8+#0x20],RL4
0b9a9c  jmpr cc_UC,0x0b9ac6
0b9a9e  LAB_0b9a9e: mov r4,r8
0b9aa0  add r4,#0xa
0b9aa4  mov r5,[r4]
0b9aa6  mov r12,[r5]
0b9aa8  movb RL4,[r8+#0x2]
0b9aac  movbz r13,RL4
0b9aae  shl r13,#0x8
0b9ab0  movbz r14,0x18d6
0b9ab4  shl r14,#0x8
0b9ab6  calls 0x098580
0b9aba  mov r5,[r8+#0xa]
0b9abe  mov [r5],r4
0b9ac0  movb RL4,#0x1
0b9ac2  movb [r8+#0x20],RL4
0b9ac6  LAB_0b9ac6: movb RL4,[r8+#0x1f]
0b9aca  cmpb RL4,RL6
0b9acc  jmpr cc_C,0x0b9b50
0b9ace  mov r4,[r0+#0x8]
0b9ad2  mov r5,[r4]
0b9ad4  movb RL4,[r5]
0b9ad6  movbz r12,RL4
0b9ad8  movbz r13,0x1859
0b9adc  calls 0x099064
0b9ae0  mov r5,r8
0b9ae2  add r5,#0xa
0b9ae6  mov r2,[r5]
0b9ae8  movb RL5,[r2+#0x1]
0b9aec  cmpb RL5,RL4
0b9aee  jmpr cc_C,0x0b9b2a
0b9af0  mov r4,[r0+#0x8]
0b9af4  mov r5,[r4]
0b9af6  movb RL4,[r5]
0b9af8  movbz r12,RL4
0b9afa  movbz r13,0x1859
0b9afe  calls 0x09853e
0b9b02  mov r5,[r8+#0xa]
0b9b06  movb RL3,[r5+#0x1]
0b9b0a  cmpb RL3,RL4
0b9b0c  jmpr cc_UGT,0x0b9b2a
0b9b0e  mov r4,[r8+#0xa]
0b9b12  movb RL5,[r4+#0x1]
0b9b16  movbz r4,RL5
0b9b18  mov r5,[r0+#0x8]
0b9b1c  mov r2,[r5]
0b9b1e  movb RL5,[r2]
0b9b20  movbz r5,RL5
0b9b22  sub r5,r4
0b9b24  mov [r8+#0xe],r5
0b9b28  jmpr cc_UC,0x0b9b50
0b9b2a  LAB_0b9b2a: mov r4,[r8+#0xa]
0b9b2e  movb RL5,[r4+#0x1]
0b9b32  mov r4,[r0+#0x8]
0b9b36  mov r2,[r4]
0b9b38  cmpb RL5,[r2]
0b9b3a  jmpr cc_ULE,0x0b9b48
0b9b3c  movbz r5,0x1859
0b9b40  neg r5
0b9b42  mov [r8+#0xe],r5
0b9b46  jmpr cc_UC,0x0b9b50
0b9b48  LAB_0b9b48: movbz r4,0x1859
0b9b4c  mov [r8+#0xe],r4
0b9b50  LAB_0b9b50: movb RL4,[r8+#0x3]
0b9b54  cmpb RL4,#0x0
0b9b56  jmpa cc_EQ,0x0b9ca2
0b9b5a  mov r4,r8
0b9b5c  add r4,#0x1f
0b9b60  movb RL5,[r4]
0b9b62  cmpb RL5,#0x0
0b9b64  jmpr cc_ULE,0x0b9be0
0b9b66  movb RL4,[r8+#0x1f]
0b9b6a  cmpb RL4,RL6
0b9b6c  jmpr cc_UGT,0x0b9be0
0b9b6e  movb RL4,[r8+#0x20]
0b9b72  cmpb RL4,#0x0
0b9b74  jmpr cc_EQ,0x0b9be0
0b9b76  mov r4,r8
0b9b78  add r4,#0x13
0b9b7c  movb RL5,[r4]
0b9b7e  cmpb RL5,#0x80
0b9b82  jmpr cc_NE,0x0b9b8c
0b9b84  movb RL4,#0x81
0b9b88  movb [r8+#0x13],RL4
0b9b8c  LAB_0b9b8c: movb RL4,[r8+#0x1a]
0b9b90  movbz r12,RL4
0b9b92  movb RL4,[r8+#0x2]
0b9b96  movbz r13,RL4
0b9b98  calls 0x0990aa
0b9b9c  movbs r12,RL4
0b9b9e  movb RL4,[r8+#0x13]
0b9ba2  negb RL4
0b9ba4  movbs r13,RL4
0b9ba6  calls 0x0984c2
0b9baa  movbs r13,RL4
0b9bac  movbz r4,0x18cb
0b9bb0  mul r13,r4
0b9bb2  mov r13,0xfe0e
0b9bb6  mov r4,r8
0b9bb8  add r4,#0x12
0b9bbc  mov r12,[r4]
0b9bbe  calls 0x0984b2
0b9bc2  mov r5,r8
0b9bc4  add r5,#0x12
0b9bc8  mov [r5],r4
0b9bca  movb RL4,[r8+#0x1f]
0b9bce  cmpb RL4,#0xff
0b9bd2  jmpr cc_NC,0x0b9be0
0b9bd4  mov r4,r8
0b9bd6  add r4,#0x1f
0b9bda  movb RL5,[r4]
0b9bdc  addb RL5,#0x1
0b9bde  movb [r4],RL5
0b9be0  LAB_0b9be0: jb 0xfd40.0x6,0x0b9ca2
0b9be4  movb RL7,#0x1
0b9be6  movb RL4,0xcb7e
0b9bea  cmpb RL4,#0x0
0b9bec  jmpr cc_NE,0x0b9c00
0b9bee  movbz r4,0xcb9d
0b9bf2  movbz r5,RL6
0b9bf4  add r5,#0x1
0b9bf6  cmp r4,r5
0b9bf8  jmpr cc_SLT,0x0b9bfe
0b9bfa  movb RL7,#0x1
0b9bfc  jmpr cc_UC,0x0b9c00
0b9bfe  LAB_0b9bfe: movb RL7,#0x0
0b9c00  LAB_0b9c00: movb RL4,0xcc94
0b9c04  cmpb RL4,#0x0
0b9c06  jmpr cc_NE,0x0b9c1e
0b9c08  movbz r4,0xccb3
0b9c0c  movbz r5,RL6
0b9c0e  add r5,#0x1
0b9c10  cmp r4,r5
0b9c12  jmpr cc_SLT,0x0b9c1c
0b9c14  cmpb RL7,#0x0
0b9c16  jmpr cc_EQ,0x0b9c1c
0b9c18  movb RL7,#0x1
0b9c1a  jmpr cc_UC,0x0b9c1e
0b9c1c  LAB_0b9c1c: movb RL7,#0x0
0b9c1e  LAB_0b9c1e: cmpb RL7,#0x0
0b9c20  jmpr cc_EQ,0x0b9ca2
0b9c22  movb RL4,0xcb7e
0b9c26  cmpb RL4,#0x0
0b9c28  jmpr cc_NE,0x0b9c2e
0b9c2a  movb 0xcb9d,0xff1c
0b9c2e  LAB_0b9c2e: movb RL4,0xcc94
0b9c32  cmpb RL4,#0x0
0b9c34  jmpr cc_NE,0x0b9c3a
0b9c36  movb 0xccb3,0xff1c
0b9c3a  LAB_0b9c3a: movb RL4,0xe19c
0b9c3e  cmpb RL4,#0xff
0b9c42  jmpr cc_NC,0x0b9c4a
0b9c44  addb RL4,#0x1
0b9c46  movb 0xe19c,RL4
0b9c4a  LAB_0b9c4a: mov r4,0xcb5a
0b9c4e  cmp r4,#0xc
0b9c52  jmpr cc_NE,0x0b9c5e
0b9c54  movb RL4,#0x1
0b9c56  movb 0xe19d,RL4
0b9c5a  bset 0xfd40.0x2
0b9c5c  jmpr cc_UC,0x0b9ca2
0b9c5e  LAB_0b9c5e: mov r4,0xcb5a
0b9c62  cmp r4,#0x5
0b9c64  jmpr cc_NE,0x0b9ca2
0b9c66  bclr 0xfd40.0x3
0b9c68  movbz r12,0xe19c
0b9c6c  sub r12,#0x42
0b9c70  mov r13,#0xffc0
0b9c74  calls 0x0989b4
0b9c78  mov r12,r4
0b9c7a  movbz r13,0x1f38
0b9c7e  calls 0x098c28
0b9c82  mov r13,r4
0b9c84  movbz r12,0xe310
0b9c88  calls 0x0984de
0b9c8c  movbz r5,0xe30e
0b9c90  cmp r5,r4
0b9c92  jmpr cc_UGT,0x0b9ca2
0b9c94  movbz r12,0xe19c
0b9c98  mov r13,#0x2
0b9c9a  calls 0x099064
0b9c9e  movb 0xe19c,RL4
0b9ca2  LAB_0b9ca2: movb RL4,[r8+#0x3]
0b9ca6  cmpb RL4,#0x0
0b9ca8  jmpr cc_NE,0x0b9cf8
0b9caa  mov r4,r8
0b9cac  add r4,#0x2
0b9cae  movb RL5,[r4]
0b9cb0  movb [r8+#0x17],RL5
0b9cb4  movb RL4,0xe19d
0b9cb8  cmpb RL4,#0x0
0b9cba  jmpr cc_EQ,0x0b9cea
0b9cbc  movb RL5,[r8+#0x2]
0b9cc0  movbz r12,RL5
0b9cc2  mov r4,[r0+#0x8]
0b9cc6  mov r2,[r4]
0b9cc8  movb RL4,[r2]
0b9cca  movbz r4,RL4
0b9ccc  add r12,r4
0b9cce  mov r4,[r8+#0xa]
0b9cd2  movb RL5,[r4+#0x1]
0b9cd6  movbz r4,RL5
0b9cd8  sub r12,r4
0b9cda  mov r13,#0x0
0b9cdc  mov r14,#0xff
0b9ce0  calls 0x0989e8
0b9ce4  movb [r8+#0x14],RL4
0b9ce8  jmpr cc_UC,0x0b9d34
0b9cea  LAB_0b9cea: mov r4,[r0+#0x8]
0b9cee  mov r5,[r4]
0b9cf0  movb RL4,[r5]
0b9cf2  movb [r8+#0x14],RL4
0b9cf6  jmpr cc_UC,0x0b9d34
0b9cf8  LAB_0b9cf8: mov r4,0xcb5a
0b9cfc  cmp r4,#0x5
0b9cfe  jmpr cc_NE,0x0b9d34
0b9d00  movb RL4,[r8+#0x2]
0b9d04  movbz r12,RL4
0b9d06  mov r4,[r0+#0x8]
0b9d0a  mov r2,[r4]
0b9d0c  movb RL4,[r2]
0b9d0e  movbz r4,RL4
0b9d10  add r12,r4
0b9d12  mov r4,[r8+#0xa]
0b9d16  movb RL5,[r4+#0x1]
0b9d1a  movbz r4,RL5
0b9d1c  sub r12,r4
0b9d1e  movb RL4,[r8+#0x13]
0b9d22  movbs r4,RL4
0b9d24  add r12,r4
0b9d26  mov r13,#0x0
0b9d28  mov r14,#0xff
0b9d2c  calls 0x0989e8
0b9d30  movb [r8+#0x14],RL4
0b9d34  LAB_0b9d34: movb RL4,[r8+#0x14]
0b9d38  movbz r4,RL4
0b9d3a  movb [r9+#0x24],RL4
0b9d3e  mov r4,0xcb5a
0b9d42  cmp r4,#0x5
0b9d44  jmpr cc_NE,0x0b9db4
0b9d46  mov r5,[r0+#0x8]
0b9d4a  mov r2,[r5]
0b9d4c  movb RL4,[r2]
0b9d4e  movbz r12,RL4
0b9d50  movbz r13,0x1854
0b9d54  calls 0x099064
0b9d58  movb RL5,[r9+#0x4]
0b9d5c  cmpb RL5,RL4
0b9d5e  jmpr cc_C,0x0b9d8a
0b9d60  movb RL4,[r8+#0x15]
0b9d64  cmpb RL4,#0x0
0b9d66  jmpr cc_NE,0x0b9d70
0b9d68  movb RL4,[r8+#0x3]
0b9d6c  cmpb RL4,#0x0
0b9d6e  jmpr cc_EQ,0x0b9d8a
0b9d70  LAB_0b9d70: movb RL4,[r8+#0x1b]
0b9d74  movbz r12,RL4
0b9d76  movb RL4,[r8+#0x2]
0b9d7a  movbz r13,RL4
0b9d7c  calls 0x0990e2
0b9d80  movbz r4,RL4
0b9d82  shr r4,#0x1
0b9d84  cmpb RL4,0x1869
0b9d88  jmpr cc_C,0x0b9db4
0b9d8a  LAB_0b9d8a: bset 0xfd40.0x4
0b9d8c  bclr 0xfd40.0x3
0b9d8e  movb RL4,0xcb7e
0b9d92  cmpb RL4,#0x0
0b9d94  jmpr cc_NE,0x0b9d9a
0b9d96  movb 0xcb9d,0xff1c
0b9d9a  LAB_0b9d9a: movb RL4,0xcc94
0b9d9e  cmpb RL4,#0x0
0b9da0  jmpr cc_NE,0x0b9db4
0b9da2  movb 0xccb3,0xff1c
0b9da6  jmpr cc_UC,0x0b9db4
0b9da8  LAB_0b9da8: mov r4,r8
0b9daa  add r4,#0x1d
0b9dae  movb RL5,[r4]
0b9db0  addb RL5,#0x1
0b9db2  movb [r4],RL5
0b9db4  LAB_0b9db4: cmp r9,#0xcc6c
0b9db8  jmpr cc_NE,0x0b9dcc
0b9dba  mov r4,[r8+#0xe]
0b9dbe  mov [r8+#0xc],r4
0b9dc2  mov r4,[r8+#0x12]
0b9dc6  mov r5,[r8+#0x10]
0b9dca  mov [r5],r4
0b9dcc  LAB_0b9dcc: cmp r9,#0xcd82
0b9dd0  jmpa cc_NE,0x0ba0c8
0b9dd4  mov r4,[r8+#0xe]
0b9dd8  neg r4
0b9dda  mov [r8+#0xc],r4
0b9dde  mov r1,r8
0b9de0  add r1,#0x12
0b9de4  mov r4,[r1]
0b9de6  cmp r4,#0x8000
0b9dea  jmpr cc_NE,0x0b9df2
0b9dec  mov r4,#0x8001
0b9df0  mov [r1],r4
0b9df2  LAB_0b9df2: mov r4,[r1]
0b9df4  neg r4
0b9df6  mov r5,[r8+#0x10]
0b9dfa  mov [r5],r4
0b9dfc  jmpa cc_UC,0x0ba0c8
0b9e00  caseD_2: mov r4,r8
0b9e02  add r4,#0x3
0b9e04  movb RL5,[r4]
0b9e06  cmpb RL5,#0x0
0b9e08  jmpr cc_NE,0x0b9e30
0b9e0a  mov r4,r8
0b9e0c  add r4,#0x2
0b9e0e  movb RL5,[r4]
0b9e10  movbz r12,RL5
0b9e12  mov r4,[r8+#0xe]
0b9e16  add r12,r4
0b9e18  mov r13,#0x0
0b9e1a  mov r14,#0xff
0b9e1e  calls 0x0989e8
0b9e22  movb [r8+#0x14],RL4
0b9e26  movb RL4,[r8+#0x2]
0b9e2a  movb [r8+#0x17],RL4
0b9e2e  jmpr cc_UC,0x0b9e52
0b9e30  LAB_0b9e30: movb RL4,[r8+#0x2]
0b9e34  movbz r12,RL4
0b9e36  mov r4,[r8+#0xe]
0b9e3a  add r12,r4
0b9e3c  movb RL4,[r8+#0x13]
0b9e40  movbs r4,RL4
0b9e42  add r12,r4
0b9e44  mov r13,#0x0
0b9e46  mov r14,#0xff
0b9e4a  calls 0x0989e8
0b9e4e  movb [r8+#0x14],RL4
0b9e52  LAB_0b9e52: mov r4,r8
0b9e54  add r4,#0x14
0b9e58  movb RL5,[r4]
0b9e5a  movbz r4,RL5
0b9e5c  movb [r9+#0x24],RL4
0b9e60  movb RL7,#0x1
0b9e62  movb RL4,0xcb7e
0b9e66  cmpb RL4,#0x0
0b9e68  jmpr cc_NE,0x0b9e82
0b9e6a  movbz r12,0x1864
0b9e6e  movbz r13,0x1854
0b9e72  calls 0x099064
0b9e76  cmpb RL4,0xcc70
0b9e7a  jmpr cc_NC,0x0b9e80
0b9e7c  movb RL7,#0x1
0b9e7e  jmpr cc_UC,0x0b9e82
0b9e80  LAB_0b9e80: movb RL7,#0x0
0b9e82  LAB_0b9e82: movb RL4,0xcc94
0b9e86  cmpb RL4,#0x0
0b9e88  jmpr cc_NE,0x0b9ea6
0b9e8a  movbz r12,0x1863
0b9e8e  movbz r13,0x1854
0b9e92  calls 0x099064
0b9e96  cmpb RL4,0xcd86
0b9e9a  jmpr cc_NC,0x0b9ea4
0b9e9c  cmpb RL7,#0x0
0b9e9e  jmpr cc_EQ,0x0b9ea4
0b9ea0  movb RL7,#0x1
0b9ea2  jmpr cc_UC,0x0b9ea6
0b9ea4  LAB_0b9ea4: movb RL7,#0x0
0b9ea6  LAB_0b9ea6: movb RL4,0x1ea5
0b9eaa  cmpb RL4,#0x0
0b9eac  jmpr cc_ULE,0x0b9f46
0b9eae  jb 0xfd30.0xe,0x0b9f46
0b9eb2  cmpb RL7,#0x0
0b9eb4  jmpr cc_EQ,0x0b9f46
0b9eb6  movbz r12,0xe19c
0b9eba  sub r12,#0x40
0b9ebe  movbz r13,0x1f38
0b9ec2  calls 0x098c28
0b9ec6  mov r13,r4
0b9ec8  movbz r12,0xe310
0b9ecc  calls 0x0984de
0b9ed0  movbz r5,0xe30e
0b9ed4  cmp r5,r4
0b9ed6  jmpr cc_NC,0x0b9f04
0b9ed8  movbz r12,0xe19c
0b9edc  sub r12,#0x42
0b9ee0  mov r13,#0xffc0
0b9ee4  calls 0x0989b4
0b9ee8  mov r12,r4
0b9eea  movbz r13,0x1f38
0b9eee  calls 0x098c28
0b9ef2  mov r13,r4
0b9ef4  movbz r12,0xe310
0b9ef8  calls 0x0984de
0b9efc  movbz r5,0xe30e
0b9f00  cmp r5,r4
0b9f02  jmpr cc_UGT,0x0b9f46
0b9f04  LAB_0b9f04: jb 0xfd40.0x4,0x0b9f46
0b9f08  movb RL4,[r8+#0x1b]
0b9f0c  movbz r12,RL4
0b9f0e  movb RL4,[r8+#0x2]
0b9f12  movbz r13,RL4
0b9f14  calls 0x0990e2
0b9f18  movbz r4,RL4
0b9f1a  shr r4,#0x1
0b9f1c  cmpb RL4,0x1869
0b9f20  jmpr cc_UGT,0x0b9f26
0b9f22  movb RL7,#0x1
0b9f24  jmpr cc_UC,0x0b9f28
0b9f26  LAB_0b9f26: movb RL7,#0x0
0b9f28  LAB_0b9f28: cmpb RL7,#0x0
0b9f2a  jmpr cc_EQ,0x0b9f3c
0b9f2c  jb 0xfd40.0x5,0x0b9f4e
0b9f30  bset 0xfd40.0x5
0b9f32  movbz r4,0x1ea5
0b9f36  mov 0xf824,r4
0b9f3a  jmpr cc_UC,0x0b9f4e
0b9f3c  LAB_0b9f3c: bclr 0xfd40.0x5
0b9f3e  bclr 0xfd40.0x4
0b9f40  mov 0xf824,0xff1c
0b9f44  jmpr cc_UC,0x0b9f4e
0b9f46  LAB_0b9f46: bclr 0xfd40.0x5
0b9f48  bclr 0xfd40.0x4
0b9f4a  mov 0xf824,0xff1c
0b9f4e  LAB_0b9f4e: movb RL4,[r8+#0x3]
0b9f52  cmpb RL4,#0x0
0b9f54  jmpr cc_EQ,0x0b9fb2
0b9f56  movb RL4,[r8+#0x19]
0b9f5a  movbz r12,RL4
0b9f5c  movb RL4,[r8+#0x14]
0b9f60  movbz r13,RL4
0b9f62  calls 0x0990e2
0b9f66  movbz r4,RL4
0b9f68  shr r4,#0x1
0b9f6a  cmpb RL4,0x1852
0b9f6e  jmpr cc_UGT,0x0b9fb2
0b9f70  mov r1,r8
0b9f72  add r1,#0x32
0b9f76  mov r4,[r1]
0b9f78  cmp r4,#0x1
0b9f7a  jmpr cc_EQ,0x0b9f82
0b9f7c  mov r4,[r1]
0b9f7e  cmp r4,#0x2
0b9f80  jmpr cc_NE,0x0b9fb2
0b9f82  LAB_0b9f82: movb RL4,[r8+#0x18]
0b9f86  movbz r12,RL4
0b9f88  movb RL4,[r8+#0x14]
0b9f8c  movbz r13,RL4
0b9f8e  calls 0x0990aa
0b9f92  movbs r13,RL4
0b9f94  movbz r4,0x18ca
0b9f98  mul r13,r4
0b9f9a  mov r13,0xfe0e
0b9f9e  mov r4,r8
0b9fa0  add r4,#0x12
0b9fa4  mov r12,[r4]
0b9fa6  calls 0x0984b2
0b9faa  mov r5,r8
0b9fac  add r5,#0x12
0b9fb0  mov [r5],r4
0b9fb2  LAB_0b9fb2: cmp r9,#0xcc6c
0b9fb6  jmpr cc_NE,0x0b9fc2
0b9fb8  mov r4,[r8+#0x12]
0b9fbc  mov r5,[r8+#0x10]
0b9fc0  mov [r5],r4
0b9fc2  LAB_0b9fc2: cmp r9,#0xcd82
0b9fc6  jmpa cc_NE,0x0ba0c8
0b9fca  mov r1,r8
0b9fcc  add r1,#0x12
0b9fd0  mov r4,[r1]
0b9fd2  cmp r4,#0x8000
0b9fd6  jmpr cc_NE,0x0b9fde
0b9fd8  mov r4,#0x8001
0b9fdc  mov [r1],r4
0b9fde  LAB_0b9fde: mov r4,[r1]
0b9fe0  neg r4
0b9fe2  mov r5,[r8+#0x10]
0b9fe6  mov [r5],r4
0b9fe8  jmpa cc_UC,0x0ba0c8
0b9fec  caseD_3: movb RL4,[r8+#0x3]
0b9ff0  cmpb RL4,#0x0
0b9ff2  jmpr cc_NE,0x0ba048
0b9ff4  jb 0xfd42.0x7,0x0b9ffc
0b9ff8  jnb 0xfd2c.0x6,0x0ba00e
0b9ffc  LAB_0b9ffc: mov r4,[r0+#0x8]
0ba000  mov r5,[r4]
0ba002  movb RL4,[r5]
0ba004  movb [r8+#0x17],RL4
0ba008  movb [r8+#0x14],RL4
0ba00c  jmpr cc_UC,0x0ba096
0ba00e  LAB_0ba00e: mov r4,r8
0ba010  add r4,#0x2
0ba012  movb RL5,[r4]
0ba014  movb [r8+#0x17],RL5
0ba018  movb RL4,0xe19d
0ba01c  cmpb RL4,#0x0
0ba01e  jmpr cc_EQ,0x0ba03a
0ba020  movb RL5,[r8+#0x2]
0ba024  movbz r12,RL5
0ba026  mov r13,[r8+#0xe]
0ba02a  calls 0x0984de
0ba02e  mov r12,r4
0ba030  calls 0x098fac
0ba034  movb [r8+#0x14],RL4
0ba038  jmpr cc_UC,0x0ba096
0ba03a  LAB_0ba03a: mov r4,[r0+#0x8]
0ba03e  mov r5,[r4]
0ba040  movb RL4,[r5]
0ba042  movb [r8+#0x14],RL4
0ba046  jmpr cc_UC,0x0ba096
0ba048  LAB_0ba048: jb 0xfd42.0x7,0x0ba050
0ba04c  jnb 0xfd2c.0x6,0x0ba05e
0ba050  LAB_0ba050: mov r4,[r0+#0x8]
0ba054  mov r5,[r4]
0ba056  movb RL4,[r5]
0ba058  movb [r8+#0x14],RL4
0ba05c  jmpr cc_UC,0x0ba096
0ba05e  LAB_0ba05e: movb RL4,0xe19d
0ba062  cmpb RL4,#0x0
0ba064  jmpr cc_EQ,0x0ba08a
0ba066  movb RL5,[r8+#0x2]
0ba06a  movbz r12,RL5
0ba06c  mov r4,[r8+#0xe]
0ba070  add r12,r4
0ba072  movb RL4,[r8+#0x13]
0ba076  movbs r4,RL4
0ba078  add r12,r4
0ba07a  mov r13,#0x0
0ba07c  mov r14,#0xff
0ba080  calls 0x0989e8
0ba084  movb [r8+#0x14],RL4
0ba088  jmpr cc_UC,0x0ba096
0ba08a  LAB_0ba08a: mov r4,[r0+#0x8]
0ba08e  mov r5,[r4]
0ba090  movb RL4,[r5]
0ba092  movb [r8+#0x14],RL4
0ba096  LAB_0ba096: movb RL4,[r8+#0x14]
0ba09a  movbz r4,RL4
0ba09c  movb [r9+#0x24],RL4
0ba0a0  jmpr cc_UC,0x0ba0c8
0ba0a2  caseD_0: mov r4,[r0+#0x8]
0ba0a6  mov r5,[r4]
0ba0a8  mov r1,r8
0ba0aa  add r1,#0x14
0ba0ae  movb [r1],[r5]
0ba0b0  movb RL4,[r8+#0x3]
0ba0b4  cmpb RL4,#0x0
0ba0b6  jmpr cc_NE,0x0ba0c0
0ba0b8  movb RL4,[r8+#0x2]
0ba0bc  movb [r8+#0x17],RL4
0ba0c0  LAB_0ba0c0: movb RL4,[r1]
0ba0c2  movbz r4,RL4
0ba0c4  movb [r9+#0x24],RL4
0ba0c8  default: mov r1,r8
0ba0ca  add r1,#0x18
0ba0ce  movb RL4,[r1]
0ba0d0  movb [r8+#0x19],RL4
0ba0d4  movb RL4,[r8+#0x14]
0ba0d8  movb [r1],RL4
0ba0da  mov r1,r8
0ba0dc  add r1,#0x1a
0ba0e0  movb RL4,[r1]
0ba0e2  movb [r8+#0x1b],RL4
0ba0e6  movb RL4,[r8+#0x2]
0ba0ea  movb [r1],RL4
0ba0ec  mov r6,[r0+]
0ba0ee  mov r7,[r0+]
0ba0f0  mov r8,[r0+]
0ba0f2  mov r9,[r0+]
0ba0f4  add r0,#0x2
0ba0f6  rets
*/
