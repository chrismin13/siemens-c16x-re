// cam_pos_ctrl @ 0ba1f6  (4042 bytes)

/* Dual-bank closed-loop Smith-predictor + feedforward + PI cam position controller (0x92F00 in /
   0x92F24 ex; S75 twin 0bd52a) */

ushort cam_pos_ctrl(ushort param_1)

{
  byte *pbVar1;
  short *psVar2;
  short *psVar3;
  ushort uVar4;
  ushort uVar5;
  bool bVar6;
  char cVar7;
  short sVar8;
  short sVar9;
  byte bVar10;
  undefined2 uVar11;
  byte extraout_RL4;
  byte extraout_RL4_00;
  byte bVar12;
  undefined1 uVar13;
  short sVar14;
  undefined2 uVar15;
  ushort uVar16;
  ushort uVar17;
  undefined4 uVar18;
  
  sVar9 = v_cam_struct_ptr;
  sVar8 = v_cam_param_ptr;
  bVar6 = false;
  if (*(char *)((uint3)(sVar9 + 0x9eU & 0x3fff) + 0xf0000) == '\0') {
    sVar14 = v_cam_ctrl_state;
    uVar17 = 0;
    if ((sVar14 == 2) && (bVar12 = v_rpm_u8, bVar12 <= c_cam_posctrl_rpm_max)) {
      *(undefined1 *)((uint3)(sVar9 + 0x6aU & 0x3fff) + 0xf0000) = 1;
      sVar14 = (ushort)*(byte *)((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff)
                                + 0xf0000) << 8;
      *(short *)((uint3)(sVar9 + 0x5eU & 0x3fff) + 0xf0000) = sVar14;
      *(short *)((uint3)(sVar9 + 0x5cU & 0x3fff) + 0xf0000) = sVar14;
      *(undefined1 *)((uint3)(sVar9 + 0x6bU & 0x3fff) + 0xf0000) =
           *(undefined1 *)
            ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
      uVar16 = 0;
      do {
        uVar17 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000);
        *(undefined1 *)((uint3)(sVar9 + 0x6c + uVar16 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(uVar17 & 0x3fff) + 0xf0000);
        uVar16 = uVar16 + 1;
      } while (uVar16 < 0x32);
      if (sVar8 == -0x3394) {
        *(undefined2 *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) = 1;
      }
      if (sVar8 == -0x327e) {
        *(undefined2 *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) = 2;
      }
      *(undefined2 *)((uint3)(sVar9 + 0x32U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x48U & 0x3fff) + 0xf0000) = 0x8001;
      *(undefined1 *)((uint3)(sVar9 + 0x67U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x60U & 0x3fff) + 0xf0000) = 0;
      uVar16 = v_cam_flags_a;
      v_cam_flags_a = uVar16 | 0x80;
      *(undefined1 *)((uint3)(sVar9 + 0x9eU & 0x3fff) + 0xf0000) = 1;
    }
  }
  else {
    sVar14 = v_cam_ctrl_state;
    if (sVar14 == 2) {
      uVar17 = lib_add_sat_u8(c_cam_posctrl_rpm_max,DAT_0f1cd2);
      bVar12 = v_rpm_u8;
      bVar10 = v_rpm_u8;
      if (extraout_RL4 != bVar10 && bVar12 <= extraout_RL4) goto LAB_0ba3bc;
    }
    sVar14 = v_cam_ctrl_state;
    if ((sVar14 == 0) || (sVar14 == 3)) {
LAB_0ba2dc:
      if (sVar8 == -0x3394) {
        *(undefined2 *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) = 1;
      }
      if (sVar8 == -0x327e) {
        *(undefined2 *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) = 2;
      }
      *(undefined2 *)((uint3)(sVar9 + 0x32U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x38U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x36U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x50U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x58U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x54U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x4eU & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x46U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x4cU & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x5aU & 0x3fff) + 0xf0000) = 0;
      uVar17 = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x2aU & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x2cU & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x44U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x2eU & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x30U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x26U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x28U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x40U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x3aU & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar9 + 0x3cU & 0x3fff) + 0xf0000) = 0;
      uVar16 = v_cam_flags_a;
      v_cam_flags_a = uVar16 & 0xfeff;
      if (sVar9 == -0x3482) {
        uVar16 = CCM2;
        CCM2 = uVar16 & 0xf0ff;
        uVar16 = CC10IC;
        CC10IC = uVar16 | 0xff;
        DAT_00f5aa = 0;
        DAT_00f5ac = 1;
        uVar16 = CC10IC;
        CC10IC = uVar16 & 0xff36 | 0xff;
      }
      if (sVar9 == -0x336c) {
        uVar16 = CCM2;
        CCM2 = uVar16 & 0xfff;
        uVar16 = CC11IC;
        CC11IC = uVar16 | 0xff;
        DAT_00f5af = 0;
        DAT_00f5b1 = 1;
        uVar16 = CC11IC;
        CC11IC = uVar16 & 0xff37 | 0xff;
      }
    }
    else {
      uVar17 = lib_add_sat_u8(c_cam_posctrl_rpm_max,DAT_0f1cd2);
      bVar12 = v_rpm_u8;
      bVar10 = v_rpm_u8;
      if (extraout_RL4_00 == bVar10 || extraout_RL4_00 < bVar12) goto LAB_0ba2dc;
      sVar14 = v_cam_ctrl_substate;
      if ((sVar14 == 8) || (sVar14 == 5)) {
        if (sVar8 == -0x3394) {
          *(undefined2 *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) = 1;
        }
        if (sVar8 == -0x327e) {
          *(undefined2 *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) = 2;
        }
        *(undefined2 *)((uint3)(sVar9 + 0x32U & 0x3fff) + 0xf0000) = 0;
      }
    }
    uVar16 = v_cam_flags_a;
    v_cam_flags_a = uVar16 & 0xff7f;
    *(undefined1 *)((uint3)(sVar9 + 0x9fU & 0x3fff) + 0xf0000) = 0;
    *(undefined1 *)((uint3)(sVar9 + 0x9eU & 0x3fff) + 0xf0000) = 0;
  }
LAB_0ba3bc:
  if (sVar8 == -0x3394) {
    uVar16 = v_cam_flags_b;
    if ((uVar16 & 0x4000) == 0) {
      bVar6 = true;
    }
    else {
      bVar6 = false;
    }
  }
  if (sVar8 == -0x327e) {
    uVar16 = v_cam_flags_b;
    if ((uVar16 & 0x8000) == 0) {
      bVar6 = true;
    }
    else {
      bVar6 = false;
    }
  }
  if ((*(char *)((uint3)(sVar9 + 0x9eU & 0x3fff) + 0xf0000) == '\0') || (!bVar6)) goto LAB_0bb1a4;
  if (sVar9 == -0x3482) {
    cVar7 = DAT_00cbe8;
    if (cVar7 == '\0') {
      uVar17 = PSW;
      uVar16 = PSW;
      PSW = uVar16 & 0xffbf | ((uVar17 & 8) >> 3 ^ 1) << 6;
      uVar17 = PSW;
      if ((uVar17 & 0x40) != 0) {
        DAT_00cbe2 = 1;
        uVar15 = DAT_00fb68;
        uVar11 = DAT_00fb6a;
        DAT_00cba4 = uVar15;
        DAT_00cba6 = uVar11;
        uVar17 = PSW;
        uVar16 = PSW;
        PSW = uVar16 & 0xffbf | ((uVar17 & 8) >> 3 ^ 1) << 6;
        uVar17 = PSW;
        DAT_00cbe8 = (char)((uVar17 & 0x40) >> 6);
        goto LAB_0ba434;
      }
    }
    DAT_00cbe2 = 0;
  }
LAB_0ba434:
  if (sVar9 == -0x336c) {
    cVar7 = DAT_00ccfe;
    if (cVar7 == '\0') {
      uVar15 = PSW;
      uVar17 = PSW;
      uVar16 = PSW;
      PSW = uVar16 & 0xffbf | ((uVar17 & 8) >> 3 ^ 1) << 6;
      uVar17 = PSW;
      if ((uVar17 & 0x40) != 0) {
        DAT_00ccf8 = 1;
        uVar15 = DAT_00fb7e;
        uVar11 = DAT_00fb80;
        DAT_00ccba = uVar15;
        DAT_00ccbc = uVar11;
        uVar15 = PSW;
        uVar17 = PSW;
        uVar16 = PSW;
        PSW = uVar16 & 0xffbf | ((uVar17 & 8) >> 3 ^ 1) << 6;
        uVar17 = PSW;
        DAT_00ccfe = (char)((uVar17 & 0x40) >> 6);
        goto LAB_0ba47c;
      }
    }
    DAT_00ccf8 = 0;
  }
LAB_0ba47c:
  sys_time32_read(sVar9 + 0x2e);
  if ((*(char *)((uint3)(sVar9 + 100U & 0x3fff) + 0xf0000) == '\0') &&
     (*(short *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) != 0)) {
    uVar17 = *(ushort *)((uint3)(sVar9 + 4U & 0x3fff) + 0xf0000);
    uVar16 = *(ushort *)((uint3)(sVar9 + 0x2aU & 0x3fff) + 0xf0000);
    uVar15 = lib_div_u32_u16_rnd_sat
                       (uVar17 - uVar16,
                        (*(short *)((uint3)(sVar9 + 6U & 0x3fff) + 0xf0000) -
                        *(short *)((uint3)(sVar9 + 0x2cU & 0x3fff) + 0xf0000)) -
                        (ushort)(uVar17 < uVar16),0xea);
    uVar15 = lib_sub_s16_u16_sat_s16
                       (*(undefined2 *)((uint3)(sVar9 + 0x4aU & 0x3fff) + 0xf0000),uVar15);
    uVar17 = sVar9 + 0x48;
    *(undefined2 *)((uint3)(uVar17 & 0x3fff) + 0xf0000) = uVar15;
    if (*(short *)((uint3)(uVar17 & 0x3fff) + 0xf0000) < 0) {
      *(short *)((uint3)(sVar9 + 0x5aU & 0x3fff) + 0xf0000) =
           -*(short *)((uint3)(uVar17 & 0x3fff) + 0xf0000);
      *(undefined2 *)((uint3)(uVar17 & 0x3fff) + 0xf0000) = 0;
    }
    else {
      *(undefined2 *)((uint3)(sVar9 + 0x5aU & 0x3fff) + 0xf0000) = 0;
    }
    psVar3 = (short *)(sVar9 + 0x3c);
    if (*(short *)((uint3)((ushort)psVar3 & 0x3fff) + 0xf0000) < 1) {
      psVar2 = (short *)(sVar9 + 0x42);
      if (*(short *)((uint3)((ushort)psVar2 & 0x3fff) + 0xf0000) < 0) {
        if (*(short *)((uint3)((ushort)psVar2 & 0x3fff) + 0xf0000) < *psVar3) {
          *(short *)((uint3)(sVar9 + 0x46U & 0x3fff) + 0xf0000) =
               *(short *)((uint3)((ushort)psVar2 & 0x3fff) + 0xf0000) - *psVar3;
          *(undefined2 *)((uint3)(sVar9 + 0x4cU & 0x3fff) + 0xf0000) = 0;
        }
        else {
          *(short *)((uint3)(sVar9 + 0x4cU & 0x3fff) + 0xf0000) =
               *(short *)((uint3)((ushort)psVar3 & 0x3fff) + 0xf0000) - *psVar2;
          *(undefined2 *)((uint3)(sVar9 + 0x46U & 0x3fff) + 0xf0000) = 0;
        }
      }
      else {
        *(undefined2 *)((uint3)(sVar9 + 0x4cU & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)((ushort)psVar3 & 0x3fff) + 0xf0000);
        *(undefined2 *)((uint3)(sVar9 + 0x46U & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)((ushort)psVar2 & 0x3fff) + 0xf0000);
      }
    }
    else {
      psVar2 = (short *)(sVar9 + 0x42);
      if (*(short *)((uint3)((ushort)psVar2 & 0x3fff) + 0xf0000) < 1) {
        *(undefined2 *)((uint3)(sVar9 + 0x4cU & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)((ushort)psVar3 & 0x3fff) + 0xf0000);
        *(undefined2 *)((uint3)(sVar9 + 0x46U & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)((ushort)psVar2 & 0x3fff) + 0xf0000);
      }
      else {
        sVar14 = *(short *)((uint3)((ushort)psVar2 & 0x3fff) + 0xf0000);
        if (sVar14 == *psVar3 || sVar14 < *psVar3) {
          *(short *)((uint3)(sVar9 + 0x4cU & 0x3fff) + 0xf0000) =
               *(short *)((uint3)((ushort)psVar3 & 0x3fff) + 0xf0000) - *psVar2;
          *(undefined2 *)((uint3)(sVar9 + 0x46U & 0x3fff) + 0xf0000) = 0;
        }
        else {
          *(short *)((uint3)(sVar9 + 0x46U & 0x3fff) + 0xf0000) =
               *(short *)((uint3)((ushort)psVar2 & 0x3fff) + 0xf0000) - *psVar3;
          *(undefined2 *)((uint3)(sVar9 + 0x4cU & 0x3fff) + 0xf0000) = 0;
        }
      }
    }
    if (*(short *)((uint3)(sVar9 + 0x4cU & 0x3fff) + 0xf0000) < 0) {
      uVar17 = -*(short *)((uint3)(sVar9 + 0x4cU & 0x3fff) + 0xf0000);
    }
    else {
      uVar17 = *(ushort *)((uint3)(sVar9 + 0x4cU & 0x3fff) + 0xf0000);
    }
    if (uVar17 == *(ushort *)(sVar9 + 0x5a) || uVar17 < *(ushort *)(sVar9 + 0x5a)) {
      *(ushort *)((uint3)(sVar9 + 0x5cU & 0x3fff) + 0xf0000) =
           (ushort)*(byte *)((uint3)(sVar9 + 0x6bU & 0x3fff) + 0xf0000) << 8;
      if (*(short *)((uint3)(sVar9 + 0x4cU & 0x3fff) + 0xf0000) < 0) {
        sVar14 = -*(short *)((uint3)(sVar9 + 0x4cU & 0x3fff) + 0xf0000);
      }
      else {
        sVar14 = *(short *)((uint3)(sVar9 + 0x4cU & 0x3fff) + 0xf0000);
      }
      sVar14 = *(short *)((uint3)(sVar9 + 0x5aU & 0x3fff) + 0xf0000) - sVar14;
      if (*(short *)((uint3)(sVar9 + 0x46U & 0x3fff) + 0xf0000) == 0) {
        *(undefined2 *)((uint3)(sVar9 + 0x44U & 0x3fff) + 0xf0000) = 0;
      }
      else if (*(short *)((uint3)(sVar9 + 0x46U & 0x3fff) + 0xf0000) < 1) {
        sVar14 = lib_sub_sat_u16(-*(short *)((uint3)(sVar9 + 0x46U & 0x3fff) + 0xf0000),sVar14);
        *(short *)((uint3)(sVar9 + 0x44U & 0x3fff) + 0xf0000) = -sVar14;
      }
      else {
        uVar15 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar9 + 0x46U & 0x3fff) + 0xf0000),sVar14);
        *(undefined2 *)((uint3)(sVar9 + 0x44U & 0x3fff) + 0xf0000) = uVar15;
      }
    }
    else {
      if (*(short *)((uint3)(sVar9 + 0x4cU & 0x3fff) + 0xf0000) < 1) {
        if (sVar8 == -0x3394) {
          uVar15 = lib_div_shl16_rnd_sat
                             (*(ushort *)((uint3)(sVar9 + 0x5aU & 0x3fff) + 0xf0000) >> 2,
                              *(undefined2 *)((uint3)(sVar9 + 0x52U & 0x3fff) + 0xf0000));
          uVar15 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar9 + 0x5cU & 0x3fff) + 0xf0000),uVar15
                                  );
          *(undefined2 *)((uint3)(sVar9 + 0x5cU & 0x3fff) + 0xf0000) = uVar15;
          if (*(byte *)((uint3)(sVar9 + 0x5dU & 0x3fff) + 0xf0000) < *(byte *)(sVar9 + 0x6b)) {
            *(ushort *)((uint3)(sVar9 + 0x5cU & 0x3fff) + 0xf0000) =
                 (ushort)*(byte *)((uint3)((ushort)(sVar9 + 0x6b) & 0x3fff) + 0xf0000) << 8;
          }
        }
        if (sVar8 == -0x327e) {
          uVar15 = lib_div_shl16_rnd_sat
                             (*(ushort *)((uint3)(sVar9 + 0x5aU & 0x3fff) + 0xf0000) >> 2,
                              *(undefined2 *)((uint3)(sVar9 + 0x52U & 0x3fff) + 0xf0000));
          uVar15 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar9 + 0x5cU & 0x3fff) + 0xf0000),uVar15
                                  );
          *(undefined2 *)((uint3)(sVar9 + 0x5cU & 0x3fff) + 0xf0000) = uVar15;
          bVar12 = *(byte *)((uint3)(sVar9 + 0x5dU & 0x3fff) + 0xf0000);
          pbVar1 = (byte *)(sVar9 + 0x6b);
          if (bVar12 != *pbVar1 && *pbVar1 <= bVar12) {
            *(ushort *)((uint3)(sVar9 + 0x5cU & 0x3fff) + 0xf0000) =
                 (ushort)*(byte *)((uint3)((ushort)(sVar9 + 0x6b) & 0x3fff) + 0xf0000) << 8;
          }
        }
      }
      else {
        if (sVar8 == -0x3394) {
          uVar15 = lib_div_shl16_rnd_sat
                             (*(ushort *)((uint3)(sVar9 + 0x5aU & 0x3fff) + 0xf0000) >> 2,
                              *(undefined2 *)((uint3)(sVar9 + 0x52U & 0x3fff) + 0xf0000));
          uVar15 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar9 + 0x5cU & 0x3fff) + 0xf0000),uVar15
                                  );
          *(undefined2 *)((uint3)(sVar9 + 0x5cU & 0x3fff) + 0xf0000) = uVar15;
          bVar12 = *(byte *)((uint3)(sVar9 + 0x5dU & 0x3fff) + 0xf0000);
          pbVar1 = (byte *)(sVar9 + 0x6b);
          if (bVar12 != *pbVar1 && *pbVar1 <= bVar12) {
            *(ushort *)((uint3)(sVar9 + 0x5cU & 0x3fff) + 0xf0000) =
                 (ushort)*(byte *)((uint3)((ushort)(sVar9 + 0x6b) & 0x3fff) + 0xf0000) << 8;
          }
        }
        if (sVar8 == -0x327e) {
          uVar15 = lib_div_shl16_rnd_sat
                             (*(ushort *)((uint3)(sVar9 + 0x5aU & 0x3fff) + 0xf0000) >> 2,
                              *(undefined2 *)((uint3)(sVar9 + 0x52U & 0x3fff) + 0xf0000));
          uVar15 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar9 + 0x5cU & 0x3fff) + 0xf0000),uVar15
                                  );
          *(undefined2 *)((uint3)(sVar9 + 0x5cU & 0x3fff) + 0xf0000) = uVar15;
          if (*(byte *)((uint3)(sVar9 + 0x5dU & 0x3fff) + 0xf0000) < *(byte *)(sVar9 + 0x6b)) {
            *(ushort *)((uint3)(sVar9 + 0x5cU & 0x3fff) + 0xf0000) =
                 (ushort)*(byte *)((uint3)((ushort)(sVar9 + 0x6b) & 0x3fff) + 0xf0000) << 8;
          }
        }
      }
      *(undefined2 *)((uint3)(sVar9 + 0x44U & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(sVar9 + 0x46U & 0x3fff) + 0xf0000);
    }
  }
  else {
    if (*(char *)((uint3)(sVar9 + 100U & 0x3fff) + 0xf0000) == '\0') {
      *(undefined2 *)((uint3)(sVar9 + 0x44U & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(sVar9 + 0x42U & 0x3fff) + 0xf0000);
    }
    else {
      uVar17 = *(ushort *)((uint3)(sVar9 + 0x26U & 0x3fff) + 0xf0000);
      uVar16 = *(ushort *)((uint3)(sVar9 + 0x2aU & 0x3fff) + 0xf0000);
      uVar15 = lib_div_u32_u16_rnd_sat
                         (uVar17 - uVar16,
                          (*(short *)((uint3)(sVar9 + 0x28U & 0x3fff) + 0xf0000) -
                          *(short *)((uint3)(sVar9 + 0x2cU & 0x3fff) + 0xf0000)) -
                          (ushort)(uVar17 < uVar16),0xea);
      sVar14 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar9 + 0x4aU & 0x3fff) + 0xf0000),uVar15);
      *(short *)((uint3)(sVar9 + 0x48U & 0x3fff) + 0xf0000) = -sVar14;
      *(undefined2 *)((uint3)(sVar9 + 0x44U & 0x3fff) + 0xf0000) = 0;
    }
    uVar16 = *(ushort *)((uint3)(sVar9 + 0x2eU & 0x3fff) + 0xf0000);
    uVar17 = *(ushort *)((uint3)(sVar9 + 0x26U & 0x3fff) + 0xf0000);
    uVar15 = lib_div_u32_u16_rnd_sat
                       (uVar16 - uVar17,
                        (*(short *)((uint3)(sVar9 + 0x30U & 0x3fff) + 0xf0000) -
                        *(short *)((uint3)(sVar9 + 0x28U & 0x3fff) + 0xf0000)) -
                        (ushort)(uVar16 < uVar17),0xea);
    uVar15 = lib_sub_s16_u16_sat_s16
                       (*(undefined2 *)((uint3)(sVar9 + 0x48U & 0x3fff) + 0xf0000),uVar15);
    *(undefined2 *)((uint3)(sVar9 + 0x48U & 0x3fff) + 0xf0000) = uVar15;
    uVar15 = *(undefined2 *)((uint3)(sVar9 + 0x30U & 0x3fff) + 0xf0000);
    *(undefined2 *)((uint3)(sVar9 + 0x26U & 0x3fff) + 0xf0000) =
         *(undefined2 *)((uint3)(sVar9 + 0x2eU & 0x3fff) + 0xf0000);
    *(undefined2 *)((uint3)(sVar9 + 0x28U & 0x3fff) + 0xf0000) = uVar15;
    *(ushort *)((uint3)(sVar9 + 0x5cU & 0x3fff) + 0xf0000) =
         (ushort)*(byte *)((uint3)(sVar9 + 0x6bU & 0x3fff) + 0xf0000) << 8;
  }
  if (*(byte *)((uint3)(sVar9 + 0x67U & 0x3fff) + 0xf0000) < 0x31) {
    *(char *)((uint3)(sVar9 + 0x67U & 0x3fff) + 0xf0000) =
         *(char *)((uint3)(sVar9 + 0x67U & 0x3fff) + 0xf0000) + '\x01';
  }
  else {
    *(undefined1 *)((uint3)(sVar9 + 0x67U & 0x3fff) + 0xf0000) = 0;
  }
  *(undefined1 *)
   ((uint3)(sVar9 + 0x6c + (ushort)*(byte *)((uint3)(sVar9 + 0x67U & 0x3fff) + 0xf0000) & 0x3fff) +
   0xf0000) = *(undefined1 *)((uint3)(sVar9 + 0x5dU & 0x3fff) + 0xf0000);
  *(undefined1 *)((uint3)(sVar9 + 0x6bU & 0x3fff) + 0xf0000) =
       *(undefined1 *)((uint3)(sVar8 + 4U & 0x3fff) + 0xf0000);
  if (sVar8 == -0x3394) {
    uVar15 = lib_sub_u16_sat_s16(uRam0f0c70,
                                 *(undefined1 *)((uint3)(sVar9 + 0x5dU & 0x3fff) + 0xf0000));
    uVar15 = lib_clamp_s16(uVar15,0xff60,0xa0);
    *(undefined2 *)((uint3)(sVar9 + 0x36U & 0x3fff) + 0xf0000) = uVar15;
  }
  if (sVar8 == -0x327e) {
    uVar15 = lib_sub_u16_sat_s16(*(undefined1 *)((uint3)(sVar9 + 0x5dU & 0x3fff) + 0xf0000),
                                 uRam0f0d86);
    uVar15 = lib_clamp_s16(uVar15,0xff60,0xa0);
    *(undefined2 *)((uint3)(sVar9 + 0x36U & 0x3fff) + 0xf0000) = uVar15;
  }
  if (*(short *)((uint3)(sVar9 + 0x36U & 0x3fff) + 0xf0000) == 0) {
    *(undefined2 *)((uint3)(sVar9 + 0x3cU & 0x3fff) + 0xf0000) = 0;
  }
  else {
    uVar13 = v_rpm_u8;
    lib_axis_set_a_u8(0x12b9,0x3d,uVar13);
    uVar13 = DAT_00e2d4;
    lib_axis_set_b_u8(0x16ac,0x3d,uVar13);
    if (*(short *)((uint3)(sVar9 + 0x36U & 0x3fff) + 0xf0000) < 1) {
      *(undefined1 *)((uint3)(sVar9 + 0x68U & 0x3fff) + 0xf0000) = 1;
      uVar15 = lib_split2d_u16(*(undefined2 *)((uint3)(param_1 + 0x18 & 0x3fff) + 0xf0000),
                               *(undefined2 *)((uint3)(param_1 + 0x1a & 0x3fff) + 0xf0000));
      *(undefined2 *)((uint3)(sVar9 + 0x52U & 0x3fff) + 0xf0000) = uVar15;
    }
    else {
      *(undefined1 *)((uint3)(sVar9 + 0x68U & 0x3fff) + 0xf0000) = 0;
      uVar15 = lib_split2d_u16(*(undefined2 *)((uint3)(param_1 + 0x14 & 0x3fff) + 0xf0000),
                               *(undefined2 *)((uint3)(param_1 + 0x16 & 0x3fff) + 0xf0000));
      *(undefined2 *)((uint3)(sVar9 + 0x52U & 0x3fff) + 0xf0000) = uVar15;
    }
    uVar15 = lib_muldiv_s16_u16_u16_trunc_sat
                       (*(short *)((uint3)(sVar9 + 0x36U & 0x3fff) + 0xf0000) << 6,
                        *(undefined2 *)((uint3)(sVar9 + 0x52U & 0x3fff) + 0xf0000),0x1000);
    *(undefined2 *)((uint3)(sVar9 + 0x3cU & 0x3fff) + 0xf0000) = uVar15;
  }
  if (*(char *)((uint3)(sVar9 + 0x68U & 0x3fff) + 0xf0000) == '\0') {
    if (*(byte *)((uint3)(sVar8 + 0x13U & 0x3fff) + 0xf0000) < 0x32) {
      uVar13 = *(undefined1 *)((uint3)(sVar8 + 0x13U & 0x3fff) + 0xf0000);
    }
    else {
      uVar13 = 0x32;
    }
    *(undefined1 *)((uint3)(sVar9 + 0x69U & 0x3fff) + 0xf0000) = uVar13;
  }
  else {
    if (*(byte *)((uint3)(sVar8 + 0x12U & 0x3fff) + 0xf0000) < 0x32) {
      uVar13 = *(undefined1 *)((uint3)(sVar8 + 0x12U & 0x3fff) + 0xf0000);
    }
    else {
      uVar13 = 0x32;
    }
    *(undefined1 *)((uint3)(sVar9 + 0x69U & 0x3fff) + 0xf0000) = uVar13;
  }
  uVar17 = *(ushort *)((uint3)(sVar9 + 4U & 0x3fff) + 0xf0000);
  uVar16 = *(ushort *)((uint3)(sVar9 + 0x22U & 0x3fff) + 0xf0000);
  uVar4 = uVar17 - uVar16;
  uVar15 = lib_div_u32_u16_rnd_sat
                     (uVar4 * 0x100,
                      ((*(short *)((uint3)(sVar9 + 6U & 0x3fff) + 0xf0000) -
                       *(short *)((uint3)(sVar9 + 0x24U & 0x3fff) + 0xf0000)) -
                      (ushort)(uVar17 < uVar16)) * 0x100 | uVar4 >> 8,0xea6);
  uVar17 = lib_div_u32_u16_rnd_sat
                     ((ushort)*(byte *)((uint3)(sVar9 + 0x69U & 0x3fff) + 0xf0000) << 8,0,uVar15);
  if (0x31 < uVar17) {
    uVar17 = 0x31;
  }
  if (*(byte *)((uint3)(sVar9 + 0x67U & 0x3fff) + 0xf0000) < (byte)uVar17) {
    uVar17 = ((ushort)*(byte *)((uint3)(sVar9 + 0x67U & 0x3fff) + 0xf0000) - (uVar17 & 0xff)) + 0x32
    ;
  }
  else {
    uVar17 = (ushort)*(byte *)((uint3)(sVar9 + 0x67U & 0x3fff) + 0xf0000) - (uVar17 & 0xff);
  }
  uVar5 = (ushort)*(byte *)((uint3)(sVar9 + 0x6c + (uVar17 & 0xff) & 0x3fff) + 0xf0000);
  uVar17 = *(ushort *)((uint3)(sVar9 + 4U & 0x3fff) + 0xf0000);
  uVar16 = *(ushort *)((uint3)(sVar9 + 0x22U & 0x3fff) + 0xf0000);
  uVar4 = (*(short *)((uint3)(sVar9 + 6U & 0x3fff) + 0xf0000) -
          *(short *)((uint3)(sVar9 + 0x24U & 0x3fff) + 0xf0000)) - (ushort)(uVar17 < uVar16);
  uVar15 = lib_div_u32_u16_rnd_sat(uVar17 - uVar16 >> 2 | uVar4 * 0x4000,uVar4 >> 2,0xea);
  uVar15 = lib_div_shl16_rnd_sat(uVar15,*(undefined2 *)((uint3)(sVar9 + 0x52U & 0x3fff) + 0xf0000));
  psVar3 = (short *)(sVar9 + 0x60);
  *(undefined2 *)((uint3)((ushort)psVar3 & 0x3fff) + 0xf0000) = uVar15;
  if (uVar5 < *(byte *)((uint3)(sVar9 + 0x5fU & 0x3fff) + 0xf0000)) {
    if ((ushort)*(byte *)((uint3)(sVar9 + 0x61U & 0x3fff) + 0xf0000) <
        *(byte *)((uint3)(sVar9 + 0x5fU & 0x3fff) + 0xf0000) - uVar5) {
      *(short *)((uint3)(sVar9 + 0x5eU & 0x3fff) + 0xf0000) =
           *(short *)((uint3)(sVar9 + 0x5eU & 0x3fff) + 0xf0000) - *psVar3;
    }
    else {
      *(ushort *)((uint3)(sVar9 + 0x5eU & 0x3fff) + 0xf0000) = uVar5 << 8;
    }
  }
  else if ((ushort)*(byte *)((uint3)(sVar9 + 0x61U & 0x3fff) + 0xf0000) <
           uVar5 - *(byte *)((uint3)(sVar9 + 0x5fU & 0x3fff) + 0xf0000)) {
    *(short *)((uint3)(sVar9 + 0x5eU & 0x3fff) + 0xf0000) =
         *(short *)((uint3)(sVar9 + 0x5eU & 0x3fff) + 0xf0000) + *psVar3;
  }
  else {
    *(ushort *)((uint3)(sVar9 + 0x5eU & 0x3fff) + 0xf0000) = uVar5 << 8;
  }
  uVar17 = sVar9 + 0x65;
  if (*(char *)((uint3)(uVar17 & 0x3fff) + 0xf0000) == '\0') {
    *(undefined1 *)((uint3)(uVar17 & 0x3fff) + 0xf0000) = 1;
  }
  else {
    *(undefined1 *)((uint3)(uVar17 & 0x3fff) + 0xf0000) = 0;
  }
  if (sVar8 == -0x3394) {
    uVar13 = uRam0f0c70;
    if (DAT_0f2234 == '\0') {
      uVar13 = *(undefined1 *)((uint3)(sVar9 + 0x5fU & 0x3fff) + 0xf0000);
    }
    uVar15 = lib_sub_u16_sat_s16(*(undefined1 *)((uint3)(sVar9 + 0x14U & 0x3fff) + 0xf0000),uVar13);
    uVar15 = lib_clamp_s16(uVar15,0xff60,0xa0);
    *(undefined2 *)((uint3)(sVar9 + 0x3eU & 0x3fff) + 0xf0000) = uVar15;
    uVar15 = lib_sub_u16_sat_s16(*(undefined1 *)((uint3)(sVar9 + 0x14U & 0x3fff) + 0xf0000),
                                 uRam0f0c70);
    uVar15 = lib_clamp_s16(uVar15,0xff60,0xa0);
    *(undefined2 *)((uint3)(sVar9 + 0x38U & 0x3fff) + 0xf0000) = uVar15;
  }
  if (sVar8 == -0x327e) {
    uVar13 = uRam0f0d86;
    if (DAT_0f2234 == '\0') {
      uVar13 = *(undefined1 *)((uint3)(sVar9 + 0x5fU & 0x3fff) + 0xf0000);
    }
    uVar15 = lib_sub_u16_sat_s16(uVar13,*(undefined1 *)((uint3)(sVar9 + 0x14U & 0x3fff) + 0xf0000));
    uVar15 = lib_clamp_s16(uVar15,0xff60,0xa0);
    *(undefined2 *)((uint3)(sVar9 + 0x3eU & 0x3fff) + 0xf0000) = uVar15;
    uVar15 = lib_sub_u16_sat_s16(uRam0f0d86,
                                 *(undefined1 *)((uint3)(sVar9 + 0x14U & 0x3fff) + 0xf0000));
    uVar15 = lib_clamp_s16(uVar15,0xff60,0xa0);
    *(undefined2 *)((uint3)(sVar9 + 0x38U & 0x3fff) + 0xf0000) = uVar15;
  }
  if ((*(short *)((uint3)(sVar9 + 0x3eU & 0x3fff) + 0xf0000) == 0) ||
     (bVar12 = lib_sub_sat_u8(*(undefined1 *)
                               ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) +
                               0xf0000),
                              *(undefined1 *)
                               ((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) &
                                       0x3fff) + 0xf0000)),
     bVar12 < *(byte *)((uint3)(sVar8 + 4U & 0x3fff) + 0xf0000))) {
    *(undefined2 *)((uint3)(sVar9 + 0x40U & 0x3fff) + 0xf0000) = 0;
    *(undefined2 *)((uint3)(sVar9 + 0x42U & 0x3fff) + 0xf0000) = 0;
  }
  else {
    uVar13 = DAT_00e2d4;
    lib_axis_set_a_u8(0x16b5,0x3d,uVar13);
    uVar17 = lib_split1d_u8(*(undefined2 *)((uint3)(param_1 + 0xc & 0x3fff) + 0xf0000),
                            *(undefined2 *)((uint3)(param_1 + 0xe & 0x3fff) + 0xf0000));
    if (*(short *)((uint3)(sVar9 + 0x3eU & 0x3fff) + 0xf0000) < 0) {
      uVar16 = -*(short *)((uint3)(sVar9 + 0x3eU & 0x3fff) + 0xf0000);
    }
    else {
      uVar16 = *(ushort *)((uint3)(sVar9 + 0x3eU & 0x3fff) + 0xf0000);
    }
    lib_axis_set_a_u8(0xf1c,0x3d,uVar16 & 0xff);
    uVar13 = v_rpm_u8;
    lib_axis_set_b_u8(0x12c2,0x3d,uVar13);
    if (*(short *)((uint3)(sVar9 + 0x3eU & 0x3fff) + 0xf0000) < 0) {
      uVar16 = lib_split2d_u8(*(undefined2 *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000),
                              *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000));
      uVar17 = (uVar16 & 0xff) * (uVar17 & 0xff) >> 6;
      *(ushort *)((uint3)(sVar9 + 0x40U & 0x3fff) + 0xf0000) = -uVar17;
      if (*(short *)((uint3)(sVar9 + 0x44U & 0x3fff) + 0xf0000) < 0) {
        uVar15 = lib_sub_sat_s16(*(undefined2 *)((uint3)(sVar9 + 0x44U & 0x3fff) + 0xf0000),uVar17);
        *(undefined2 *)((uint3)(sVar9 + 0x42U & 0x3fff) + 0xf0000) = uVar15;
      }
      else {
        *(ushort *)((uint3)(sVar9 + 0x42U & 0x3fff) + 0xf0000) = -uVar17;
      }
    }
    else {
      uVar16 = lib_split2d_u8(*(undefined2 *)((uint3)(param_1 + 8 & 0x3fff) + 0xf0000),
                              *(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0xf0000));
      uVar17 = (uVar16 & 0xff) * (uVar17 & 0xff) >> 6;
      *(ushort *)((uint3)(sVar9 + 0x40U & 0x3fff) + 0xf0000) = uVar17;
      if (*(short *)((uint3)(sVar9 + 0x44U & 0x3fff) + 0xf0000) < 1) {
        *(ushort *)((uint3)(sVar9 + 0x42U & 0x3fff) + 0xf0000) = uVar17;
      }
      else {
        uVar15 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar9 + 0x44U & 0x3fff) + 0xf0000),uVar17);
        *(undefined2 *)((uint3)(sVar9 + 0x42U & 0x3fff) + 0xf0000) = uVar15;
      }
    }
  }
  uVar15 = lib_sub_sat_s16(*(undefined2 *)((uint3)(sVar9 + 0x3cU & 0x3fff) + 0xf0000),
                           *(undefined2 *)((uint3)(sVar9 + 0x42U & 0x3fff) + 0xf0000));
  *(undefined2 *)((uint3)(sVar9 + 0x4eU & 0x3fff) + 0xf0000) = uVar15;
  if ((((*(char *)((uint3)(sVar9 + 100U & 0x3fff) + 0xf0000) == '\0') &&
       (*(short *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) != 0)) &&
      ((-1 < *(short *)((uint3)(sVar9 + 0x4eU & 0x3fff) + 0xf0000) ||
       (*(char *)((uint3)(sVar9 + 99U & 0x3fff) + 0xf0000) == '\0')))) &&
     ((*(short *)((uint3)(sVar9 + 0x4eU & 0x3fff) + 0xf0000) < 0 ||
      (*(char *)((uint3)(sVar9 + 99U & 0x3fff) + 0xf0000) != '\0')))) {
    uVar17 = *(ushort *)((uint3)(sVar9 + 0x2eU & 0x3fff) + 0xf0000);
    uVar16 = *(ushort *)((uint3)(sVar9 + 4U & 0x3fff) + 0xf0000);
    uVar15 = lib_div_u32_u16_rnd_sat
                       (uVar17 - uVar16,
                        (*(short *)((uint3)(sVar9 + 0x30U & 0x3fff) + 0xf0000) -
                        *(short *)((uint3)(sVar9 + 6U & 0x3fff) + 0xf0000)) -
                        (ushort)(uVar17 < uVar16),0xea);
    *(undefined2 *)((uint3)(sVar9 + 0x54U & 0x3fff) + 0xf0000) = uVar15;
    uVar15 = lib_sub_u16_s16_sat_u16
                       (*(undefined2 *)((uint3)(sVar9 + 0x54U & 0x3fff) + 0xf0000),
                        *(undefined2 *)((uint3)(sVar9 + 0x48U & 0x3fff) + 0xf0000));
    if (*(short *)((uint3)(sVar9 + 0x4eU & 0x3fff) + 0xf0000) < 0) {
      sVar14 = -*(short *)((uint3)(sVar9 + 0x4eU & 0x3fff) + 0xf0000);
    }
    else {
      sVar14 = *(short *)((uint3)(sVar9 + 0x4eU & 0x3fff) + 0xf0000);
    }
    uVar15 = lib_sub_sat_u16(sVar14,uVar15);
    *(undefined2 *)((uint3)(sVar9 + 0x58U & 0x3fff) + 0xf0000) = uVar15;
  }
  else {
    if (*(short *)((uint3)(sVar9 + 0x4eU & 0x3fff) + 0xf0000) < 0) {
      sVar14 = -*(short *)((uint3)(sVar9 + 0x4eU & 0x3fff) + 0xf0000);
    }
    else {
      sVar14 = *(short *)((uint3)(sVar9 + 0x4eU & 0x3fff) + 0xf0000);
    }
    *(short *)((uint3)(sVar9 + 0x58U & 0x3fff) + 0xf0000) = sVar14;
    *(undefined2 *)((uint3)(sVar9 + 0x54U & 0x3fff) + 0xf0000) = 0;
  }
  uVar13 = v_rpm_u8;
  lib_axis_set_a_u8(0x1283,0x3d,uVar13);
  uVar13 = DAT_00e2d4;
  lib_axis_set_b_u8(0x1697,0x3d,uVar13);
  if ((*(short *)((uint3)(sVar9 + 0x58U & 0x3fff) + 0xf0000) == 0) ||
     ((uVar17 = lib_split2d_u8(*(undefined2 *)((uint3)(param_1 + 0x1c & 0x3fff) + 0xf0000),
                               *(undefined2 *)((uint3)(param_1 + 0x1e & 0x3fff) + 0xf0000)),
      *(ushort *)((uint3)(sVar9 + 0x58U & 0x3fff) + 0xf0000) < (uVar17 & 0xff) &&
      ((((*(short *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) == 0 ||
         (*(char *)((uint3)(sVar9 + 100U & 0x3fff) + 0xf0000) != '\0')) ||
        ((*(short *)((uint3)(sVar9 + 0x4eU & 0x3fff) + 0xf0000) < 0 &&
         (*(char *)((uint3)(sVar9 + 99U & 0x3fff) + 0xf0000) != '\0')))) ||
       ((-1 < *(short *)((uint3)(sVar9 + 0x4eU & 0x3fff) + 0xf0000) &&
        (*(char *)((uint3)(sVar9 + 99U & 0x3fff) + 0xf0000) == '\0')))))))) {
    *(undefined2 *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) = 0;
  }
  else {
    if (*(short *)((uint3)(sVar9 + 0x4eU & 0x3fff) + 0xf0000) < 0) {
      *(undefined1 *)((uint3)(sVar9 + 0x62U & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(sVar9 + 99U & 0x3fff) + 0xf0000);
      *(undefined1 *)((uint3)(sVar9 + 99U & 0x3fff) + 0xf0000) = 0;
    }
    else {
      *(bool *)((uint3)(sVar9 + 0x62U & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(sVar9 + 99U & 0x3fff) + 0xf0000) == '\0';
      *(undefined1 *)((uint3)(sVar9 + 99U & 0x3fff) + 0xf0000) = 1;
    }
    if (*(char *)((uint3)(sVar9 + 0x62U & 0x3fff) + 0xf0000) == '\0') {
      uVar17 = sVar9 + 0x48;
      if (*(short *)((uint3)(uVar17 & 0x3fff) + 0xf0000) < 0) {
        *(short *)((uint3)(sVar9 + 0x4aU & 0x3fff) + 0xf0000) =
             -*(short *)((uint3)(uVar17 & 0x3fff) + 0xf0000);
      }
      else {
        *(undefined2 *)((uint3)(sVar9 + 0x4aU & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(uVar17 & 0x3fff) + 0xf0000);
      }
      if ((ushort)*(byte *)((uint3)(sVar8 + 0x10U & 0x3fff) + 0xf0000) <
          *(ushort *)((uint3)(sVar9 + 0x4aU & 0x3fff) + 0xf0000)) {
        *(ushort *)((uint3)(sVar9 + 0x4aU & 0x3fff) + 0xf0000) =
             (ushort)*(byte *)((uint3)(sVar8 + 0x10U & 0x3fff) + 0xf0000);
      }
    }
    else {
      *(ushort *)((uint3)(sVar9 + 0x4aU & 0x3fff) + 0xf0000) =
           (ushort)*(byte *)((uint3)(sVar8 + 0x10U & 0x3fff) + 0xf0000);
    }
    if (*(char *)((uint3)(sVar9 + 99U & 0x3fff) + 0xf0000) == '\0') {
      uVar15 = lib_sub_sat_s16(*(undefined2 *)((uint3)(sVar9 + 0x4eU & 0x3fff) + 0xf0000),
                               *(undefined2 *)((uint3)(sVar9 + 0x4aU & 0x3fff) + 0xf0000));
      *(undefined2 *)((uint3)(sVar9 + 0x3aU & 0x3fff) + 0xf0000) = uVar15;
      *(undefined2 *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) = 2;
    }
    else {
      uVar15 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar9 + 0x4eU & 0x3fff) + 0xf0000),
                               *(undefined2 *)((uint3)(sVar9 + 0x4aU & 0x3fff) + 0xf0000));
      *(undefined2 *)((uint3)(sVar9 + 0x3aU & 0x3fff) + 0xf0000) = uVar15;
      *(undefined2 *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) = 1;
    }
  }
  uVar15 = *(undefined2 *)((uint3)(sVar9 + 6U & 0x3fff) + 0xf0000);
  *(undefined2 *)((uint3)(sVar9 + 0x22U & 0x3fff) + 0xf0000) =
       *(undefined2 *)((uint3)(sVar9 + 4U & 0x3fff) + 0xf0000);
  *(undefined2 *)((uint3)(sVar9 + 0x24U & 0x3fff) + 0xf0000) = uVar15;
  sVar14 = *(short *)((uint3)(sVar9 + 0x32U & 0x3fff) + 0xf0000);
  if (sVar14 == 0) {
    if (*(short *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) == 0) {
      uVar15 = v_cam_tick_10ms;
      *(undefined2 *)((uint3)(sVar9 + 0x56U & 0x3fff) + 0xf0000) = uVar15;
      *(undefined2 *)((uint3)(sVar9 + 0x32U & 0x3fff) + 0xf0000) = 1;
    }
    else {
      sys_time32_read(sVar9 + 0x2a);
      *(undefined2 *)((uint3)(sVar9 + 0x32U & 0x3fff) + 0xf0000) = 3;
    }
  }
  else if ((sVar14 == 1) || (sVar14 == 2)) {
    if (*(short *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) == 0) {
      if ((*(short *)((uint3)(sVar9 + 0x32U & 0x3fff) + 0xf0000) == 1) &&
         (sVar14 = v_cam_tick_10ms,
         (ushort)*(byte *)((uint3)(sVar9 + 0x69U & 0x3fff) + 0xf0000) * 0xc0 >> 7 <=
         (ushort)(sVar14 - *(short *)((uint3)(sVar9 + 0x56U & 0x3fff) + 0xf0000)))) {
        *(undefined2 *)((uint3)(sVar9 + 0x32U & 0x3fff) + 0xf0000) = 2;
      }
    }
    else {
      sys_time32_read(sVar9 + 0x2a);
      *(undefined2 *)((uint3)(sVar9 + 0x32U & 0x3fff) + 0xf0000) = 3;
    }
  }
  else if (sVar14 == 3) {
    uVar15 = *(undefined2 *)((uint3)(sVar9 + 6U & 0x3fff) + 0xf0000);
    *(undefined2 *)((uint3)(sVar9 + 0x2aU & 0x3fff) + 0xf0000) =
         *(undefined2 *)((uint3)(sVar9 + 4U & 0x3fff) + 0xf0000);
    *(undefined2 *)((uint3)(sVar9 + 0x2cU & 0x3fff) + 0xf0000) = uVar15;
    if (*(short *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) == 0) {
      uVar15 = v_cam_tick_10ms;
      *(undefined2 *)((uint3)(sVar9 + 0x56U & 0x3fff) + 0xf0000) = uVar15;
      *(undefined2 *)((uint3)(sVar9 + 0x32U & 0x3fff) + 0xf0000) = 1;
    }
  }
  else {
    *(undefined2 *)((uint3)(sVar9 + 0x32U & 0x3fff) + 0xf0000) = 0;
  }
  if (*(short *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) == 0) {
    *(undefined2 *)((uint3)(sVar9 + 0x50U & 0x3fff) + 0xf0000) = 0;
    if (*(char *)((uint3)(sVar9 + 0x9fU & 0x3fff) + 0xf0000) == '\0') {
      uVar17 = 0;
    }
    else {
      bVar12 = *(byte *)((uint3)(sVar9 + 0xecU & 0x3fff) + 0xf0000);
      uVar17 = (ushort)bVar12;
      if (*(byte *)((uint3)(sVar9 + 0xa1U & 0x3fff) + 0xf0000) != bVar12) {
        *(undefined1 *)((uint3)(sVar9 + 0x9fU & 0x3fff) + 0xf0000) = 0;
      }
    }
    if (sVar9 == -0x3482) {
      uVar16 = CCM2;
      CCM2 = uVar16 & 0xf0ff;
      uVar16 = CC10IC;
      CC10IC = uVar16 | 0xff;
      DAT_00f5aa = 0;
      DAT_00f5ac = 1;
      uVar16 = CC10IC;
      CC10IC = uVar16 & 0xff36 | 0xff;
    }
    if (sVar9 == -0x336c) {
      uVar16 = CCM2;
      CCM2 = uVar16 & 0xfff;
      uVar16 = CC11IC;
      CC11IC = uVar16 | 0xff;
      DAT_00f5af = 0;
      DAT_00f5b1 = 1;
      uVar16 = CC11IC;
      CC11IC = uVar16 & 0xff37 | 0xff;
    }
  }
  else {
    if (*(short *)((uint3)(sVar9 + 0x3aU & 0x3fff) + 0xf0000) < 0) {
      sVar14 = -*(short *)((uint3)(sVar9 + 0x3aU & 0x3fff) + 0xf0000);
    }
    else {
      sVar14 = *(short *)((uint3)(sVar9 + 0x3aU & 0x3fff) + 0xf0000);
    }
    uVar15 = lib_sub_sat_u16(sVar14,*(undefined2 *)((uint3)(sVar9 + 0x54U & 0x3fff) + 0xf0000));
    bVar12 = lib_sub_sat_u8(*(undefined1 *)
                             ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) +
                             0xf0000),
                            *(undefined1 *)
                             ((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) & 0x3fff)
                             + 0xf0000));
    if ((bVar12 < *(byte *)((uint3)(sVar9 + 0x14U & 0x3fff) + 0xf0000)) &&
       (*(char *)((uint3)(sVar9 + 0x5dU & 0x3fff) + 0xf0000) ==
        **(char **)((uint3)(param_1 & 0x3fff) + 0xf0000))) {
      uVar13 = v_cam_oil_temp;
      lib_axis_set_a_u8(0x1689,0x3d,uVar13);
      uVar13 = v_ubatt;
      lib_axis_set_b_u8((short)&c_wdm_qa_tq_step,0x3d,uVar13);
      uVar13 = lib_split2d_u8(*(undefined2 *)((uint3)(param_1 + 0x20 & 0x3fff) + 0xf0000),
                              *(undefined2 *)((uint3)(param_1 + 0x22 & 0x3fff) + 0xf0000));
      uVar15 = lib_add_sat_u16(uVar15,uVar13);
      uVar18 = lib_mul_sat_u16(uVar15,0xea);
      uVar17 = (ushort)((uint)uVar18 >> 0x10);
      *(short *)((uint3)(sVar9 + 0x50U & 0x3fff) + 0xf0000) = (short)uVar18;
    }
    else {
      uVar18 = lib_mul_sat_u16(uVar15,0xea);
      uVar17 = (ushort)((uint)uVar18 >> 0x10);
      *(short *)((uint3)(sVar9 + 0x50U & 0x3fff) + 0xf0000) = (short)uVar18;
    }
    if (DAT_0f1ee6 < *(ushort *)((uint3)(sVar9 + 0x50U & 0x3fff) + 0xf0000)) {
      *(undefined1 *)((uint3)(sVar9 + 0xa0U & 0x3fff) + 0xf0000) = 0;
      if ((*(char *)((uint3)(sVar9 + 0x9fU & 0x3fff) + 0xf0000) != '\0') &&
         (bVar12 = *(byte *)((uint3)(sVar9 + 0xecU & 0x3fff) + 0xf0000), uVar17 = (ushort)bVar12,
         *(byte *)((uint3)(sVar9 + 0xa1U & 0x3fff) + 0xf0000) != bVar12)) {
        *(undefined1 *)((uint3)(sVar9 + 0x9fU & 0x3fff) + 0xf0000) = 0;
      }
    }
    else {
      *(undefined1 *)((uint3)(sVar9 + 0x9fU & 0x3fff) + 0xf0000) = 1;
      *(undefined1 *)((uint3)(sVar9 + 0xa0U & 0x3fff) + 0xf0000) = 1;
    }
    *(undefined1 *)((uint3)(sVar9 + 0x6aU & 0x3fff) + 0xf0000) = 0;
    if (*(short *)((uint3)(sVar9 + 0x34U & 0x3fff) + 0xf0000) == 1) {
      if (*(char *)((uint3)(sVar9 + 0xa0U & 0x3fff) + 0xf0000) == '\0') {
        *(undefined1 *)((uint3)(sVar8 + 0x11U & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(sVar8 + 0x14U & 0x3fff) + 0xf0000);
      }
      else {
        if (sVar8 == -0x3394) {
          uRam0f0c7d = 0;
        }
        if (sVar8 == -0x327e) {
          uRam0f0d93 = 0xff;
        }
      }
      if (sVar8 == -0x327e) {
        uVar16 = v_cam_flags_b;
        if ((uVar16 & 0x2000) == 0) {
          uVar16 = v_cam_flags_a;
          v_cam_flags_a = uVar16 & 0xfeff;
        }
        else {
          *(undefined2 *)((uint3)(sVar9 + 0x50U & 0x3fff) + 0xf0000) = 0;
          uVar16 = v_cam_flags_a;
          v_cam_flags_a = uVar16 | 0x100;
        }
      }
    }
    else if (*(char *)((uint3)(sVar9 + 0xa0U & 0x3fff) + 0xf0000) == '\0') {
      *(undefined1 *)((uint3)(sVar8 + 0x11U & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(sVar8 + 0x15U & 0x3fff) + 0xf0000);
    }
    else {
      if (sVar8 == -0x3394) {
        uRam0f0c7d = 0xff;
      }
      if (sVar8 == -0x327e) {
        uRam0f0d93 = 0;
      }
    }
    if (sVar9 == -0x3482) {
      uVar17 = CCM2;
      CCM2 = uVar17 & 0xf0ff;
      uVar17 = CC10IC;
      CC10IC = uVar17 | 0xff;
      DAT_00f5aa = 1;
      DAT_00f5ab = 0;
      uVar15 = DAT_00cbce;
      DAT_00fb6c = uVar15;
      uVar17 = v_cam_pwm_freq_b;
      if (4 < uVar17) {
        uVar15 = v_cam_pwm_freq_b;
        uVar18 = lib_rt_div_s32();
        uVar17 = (ushort)((uint)uVar18 >> 0x10);
        DAT_00fb70 = (short)uVar18;
        cVar7 = DAT_00cc7d;
        if (cVar7 == -1) {
          DAT_00fb6e = 0xff00;
        }
        else {
          uVar16 = DAT_00fb70;
          bVar12 = DAT_00cc7d;
          uVar17 = 0;
          DAT_00fb6e = (short)((uint)uVar16 * (uint)bVar12 * 0x100 >> 0x10);
        }
      }
      DAT_00f5ac = 1;
      uVar16 = CC10IC;
      CC10IC = uVar16 & 0xff36 | 0xff;
    }
    if (sVar9 == -0x336c) {
      uVar17 = CCM2;
      CCM2 = uVar17 & 0xfff;
      uVar17 = CC11IC;
      CC11IC = uVar17 | 0xff;
      DAT_00f5af = 1;
      DAT_00f5b0 = 0;
      uVar15 = DAT_00cce4;
      DAT_00fb82 = uVar15;
      uVar17 = v_cam_pwm_freq_b;
      if (4 < uVar17) {
        uVar15 = v_cam_pwm_freq_b;
        uVar18 = lib_rt_div_s32();
        uVar17 = (ushort)((uint)uVar18 >> 0x10);
        DAT_00fb86 = (short)uVar18;
        cVar7 = DAT_00cd93;
        if (cVar7 == -1) {
          DAT_00fb84 = 0xff00;
        }
        else {
          uVar16 = DAT_00fb86;
          bVar12 = DAT_00cd93;
          uVar17 = 0;
          DAT_00fb84 = (short)((uint)uVar16 * (uint)bVar12 * 0x100 >> 0x10);
        }
      }
      DAT_00f5b1 = 1;
      uVar16 = CC11IC;
      CC11IC = uVar16 & 0xff37 | 0xff;
    }
  }
LAB_0bb1a4:
  uVar13 = v_cam_ctrl_substate._0_1_;
  *(undefined1 *)((uint3)(sVar9 + 0x66U & 0x3fff) + 0xf0000) = uVar13;
  *(undefined1 *)((uint3)(sVar9 + 0xa1U & 0x3fff) + 0xf0000) =
       *(undefined1 *)((uint3)(sVar9 + 0xecU & 0x3fff) + 0xf0000);
  return uVar17;
}


/* ---- disassembly ----
0ba1f6  mov [-r0],r12
0ba1f8  mov [-r0],r9
0ba1fa  mov [-r0],r8
0ba1fc  mov [-r0],r7
0ba1fe  mov [-r0],r6
0ba200  mov r6,0xcdac
0ba204  mov r7,0xcdaa
0ba208  mov r9,#0x0
0ba20a  mov r4,r6
0ba20c  add r4,#0x9e
0ba210  movb RL5,[r4]
0ba212  cmpb RL5,#0x0
0ba214  jmpr cc_NE,0x0ba2a2
0ba216  mov r4,0xcb58
0ba21a  cmp r4,#0x2
0ba21c  jmpa cc_NE,0x0ba3bc
0ba220  movb RL4,0xe2c0
0ba224  cmpb RL4,0x1c9e
0ba228  jmpa cc_UGT,0x0ba3bc
0ba22c  movb RL5,#0x1
0ba22e  movb [r6+#0x6a],RL5
0ba232  mov r4,[r12]
0ba234  movb RL5,[r4]
0ba236  movbz r4,RL5
0ba238  shl r4,#0x8
0ba23a  mov [r6+#0x5e],r4
0ba23e  mov [r6+#0x5c],r4
0ba242  mov r4,[r12]
0ba244  movb RL5,[r4]
0ba246  movb [r6+#0x6b],RL5
0ba24a  mov r8,#0x0
0ba24c  LAB_0ba24c: mov r4,[r0+#0x8]
0ba250  mov r5,[r4]
0ba252  mov r2,r6
0ba254  add r2,#0x6c
0ba258  add r2,r8
0ba25a  movb [r2],[r5]
0ba25c  add r8,#0x1
0ba25e  cmp r8,#0x32
0ba262  jmpr cc_C,0x0ba24c
0ba264  cmp r7,#0xcc6c
0ba268  jmpr cc_NE,0x0ba270
0ba26a  mov r4,#0x1
0ba26c  mov [r6+#0x34],r4
0ba270  LAB_0ba270: cmp r7,#0xcd82
0ba274  jmpr cc_NE,0x0ba27c
0ba276  mov r4,#0x2
0ba278  mov [r6+#0x34],r4
0ba27c  LAB_0ba27c: mov r4,#0x0
0ba27e  mov [r6+#0x32],r4
0ba282  mov r4,#0x8001
0ba286  mov [r6+#0x48],r4
0ba28a  movb RL4,#0x0
0ba28c  movb [r6+#0x67],RL4
0ba290  movbz r4,RL4
0ba292  mov [r6+#0x60],r4
0ba296  bset 0xfd40.0x7
0ba298  movb RL4,#0x1
0ba29a  movb [r6+#0x9e],RL4
0ba29e  jmpa cc_UC,0x0ba3bc
0ba2a2  LAB_0ba2a2: mov r4,0xcb58
0ba2a6  cmp r4,#0x2
0ba2a8  jmpr cc_NE,0x0ba2be
0ba2aa  movbz r12,0x1c9e
0ba2ae  movbz r13,0x1cd2
0ba2b2  calls 0x09853e
0ba2b6  cmpb RL4,0xe2c0
0ba2ba  jmpa cc_UGT,0x0ba3bc
0ba2be  LAB_0ba2be: mov r4,0xcb58
0ba2c2  cmp r4,#0x0
0ba2c4  jmpr cc_EQ,0x0ba2dc
0ba2c6  cmp r4,#0x3
0ba2c8  jmpr cc_EQ,0x0ba2dc
0ba2ca  movbz r12,0x1c9e
0ba2ce  movbz r13,0x1cd2
0ba2d2  calls 0x09853e
0ba2d6  cmpb RL4,0xe2c0
0ba2da  jmpr cc_UGT,0x0ba384
0ba2dc  LAB_0ba2dc: cmp r7,#0xcc6c
0ba2e0  jmpr cc_NE,0x0ba2e8
0ba2e2  mov r4,#0x1
0ba2e4  mov [r6+#0x34],r4
0ba2e8  LAB_0ba2e8: cmp r7,#0xcd82
0ba2ec  jmpr cc_NE,0x0ba2f4
0ba2ee  mov r4,#0x2
0ba2f0  mov [r6+#0x34],r4
0ba2f4  LAB_0ba2f4: mov r4,#0x0
0ba2f6  mov [r6+#0x32],r4
0ba2fa  mov [r6+#0x38],r4
0ba2fe  mov [r6+#0x36],r4
0ba302  mov [r6+#0x50],r4
0ba306  mov [r6+#0x58],r4
0ba30a  mov [r6+#0x54],r4
0ba30e  mov [r6+#0x4e],r4
0ba312  mov [r6+#0x46],r4
0ba316  mov [r6+#0x4c],r4
0ba31a  mov [r6+#0x5a],r4
0ba31e  mov r5,#0x0
0ba320  mov [r6+#0x2a],r4
0ba324  mov [r6+#0x2c],r5
0ba328  mov [r6+#0x44],r4
0ba32c  mov [r6+#0x2e],r4
0ba330  mov [r6+#0x30],r5
0ba334  mov [r6+#0x26],r4
0ba338  mov [r6+#0x28],r5
0ba33c  mov [r6+#0x40],r4
0ba340  mov [r6+#0x3a],r4
0ba344  mov [r6+#0x3c],r4
0ba348  bclr 0xfd40.0x8
0ba34a  cmp r6,#0xcb7e
0ba34e  jmpr cc_NE,0x0ba366
0ba350  bfldh 0xff56,#0xf,#0x0
0ba354  bfldl 0xff8c,#0x0,#0xff
0ba358  movb 0xf5aa,0xff1c
0ba35c  movb RL4,#0x1
0ba35e  movb 0xf5ac,RL4
0ba362  bfldl 0xff8c,#0xc9,#0xff
0ba366  LAB_0ba366: cmp r6,#0xcc94
0ba36a  jmpr cc_NE,0x0ba3b0
0ba36c  bfldh 0xff56,#0xf0,#0x0
0ba370  bfldl 0xff8e,#0x0,#0xff
0ba374  movb 0xf5af,0xff1c
0ba378  movb RL4,#0x1
0ba37a  movb 0xf5b1,RL4
0ba37e  bfldl 0xff8e,#0xc8,#0xff
0ba382  jmpr cc_UC,0x0ba3b0
0ba384  LAB_0ba384: mov r4,0xcb5a
0ba388  cmp r4,#0x8
0ba38c  jmpr cc_EQ,0x0ba392
0ba38e  cmp r4,#0x5
0ba390  jmpr cc_NE,0x0ba3b0
0ba392  LAB_0ba392: cmp r7,#0xcc6c
0ba396  jmpr cc_NE,0x0ba39e
0ba398  mov r4,#0x1
0ba39a  mov [r6+#0x34],r4
0ba39e  LAB_0ba39e: cmp r7,#0xcd82
0ba3a2  jmpr cc_NE,0x0ba3aa
0ba3a4  mov r4,#0x2
0ba3a6  mov [r6+#0x34],r4
0ba3aa  LAB_0ba3aa: mov r4,#0x0
0ba3ac  mov [r6+#0x32],r4
0ba3b0  LAB_0ba3b0: bclr 0xfd40.0x7
0ba3b2  movb RL4,#0x0
0ba3b4  movb [r6+#0x9f],RL4
0ba3b8  movb [r6+#0x9e],RL4
0ba3bc  LAB_0ba3bc: cmp r7,#0xcc6c
0ba3c0  jmpr cc_NE,0x0ba3cc
0ba3c2  jb 0xfd42.0xe,0x0ba3ca
0ba3c6  mov r9,#0x1
0ba3c8  jmpr cc_UC,0x0ba3cc
0ba3ca  LAB_0ba3ca: mov r9,#0x0
0ba3cc  LAB_0ba3cc: cmp r7,#0xcd82
0ba3d0  jmpr cc_NE,0x0ba3dc
0ba3d2  jb 0xfd42.0xf,0x0ba3da
0ba3d6  mov r9,#0x1
0ba3d8  jmpr cc_UC,0x0ba3dc
0ba3da  LAB_0ba3da: mov r9,#0x0
0ba3dc  LAB_0ba3dc: movb RL4,[r6+#0x9e]
0ba3e0  cmpb RL4,#0x0
0ba3e2  jmpa cc_EQ,0x0bb1a4
0ba3e6  cmp r9,#0x0
0ba3e8  jmpa cc_EQ,0x0bb1a4
0ba3ec  cmp r6,#0xcb7e
0ba3f0  jmpr cc_NE,0x0ba434
0ba3f2  movb RL4,0xcbe8
0ba3f6  cmpb RL4,#0x0
0ba3f8  jmpr cc_NE,0x0ba430
0ba3fa  movb RL5,0xf5ab
0ba3fe  bmovn 0xff10.0x6,0xff10.0x3
0ba402  jnb 0xff10.0x6,0x0ba430
0ba406  movb RL5,#0x1
0ba408  movb 0xcbe2,RL5
0ba40c  mov r4,0xfb68
0ba410  mov r5,0xfb6a
0ba414  mov 0xcba4,r4
0ba418  mov 0xcba6,r5
0ba41c  movb RL4,0xf5ab
0ba420  bmovn 0xff10.0x6,0xff10.0x3
0ba424  movb RL4,#0x0
0ba426  bmov r4.0x0,0xff10.0x6
0ba42a  movb 0xcbe8,RL4
0ba42e  jmpr cc_UC,0x0ba434
0ba430  LAB_0ba430: movb 0xcbe2,0xff1c
0ba434  LAB_0ba434: cmp r6,#0xcc94
0ba438  jmpr cc_NE,0x0ba47c
0ba43a  movb RL4,0xccfe
0ba43e  cmpb RL4,#0x0
0ba440  jmpr cc_NE,0x0ba478
0ba442  movb RL5,0xf5b0
0ba446  bmovn 0xff10.0x6,0xff10.0x3
0ba44a  jnb 0xff10.0x6,0x0ba478
0ba44e  movb RL5,#0x1
0ba450  movb 0xccf8,RL5
0ba454  mov r4,0xfb7e
0ba458  mov r5,0xfb80
0ba45c  mov 0xccba,r4
0ba460  mov 0xccbc,r5
0ba464  movb RL4,0xf5b0
0ba468  bmovn 0xff10.0x6,0xff10.0x3
0ba46c  movb RL4,#0x0
0ba46e  bmov r4.0x0,0xff10.0x6
0ba472  movb 0xccfe,RL4
0ba476  jmpr cc_UC,0x0ba47c
0ba478  LAB_0ba478: movb 0xccf8,0xff1c
0ba47c  LAB_0ba47c: mov r12,r6
0ba47e  add r12,#0x2e
0ba482  calls 0x0e8890
0ba486  mov r4,r6
0ba488  add r4,#0x64
0ba48c  movb RL5,[r4]
0ba48e  cmpb RL5,#0x0
0ba490  jmpr cc_NE,0x0ba49a
0ba492  mov r4,[r6+#0x34]
0ba496  cmp r4,#0x0
0ba498  jmpr cc_NE,0x0ba532
0ba49a  LAB_0ba49a: movb RL4,[r6+#0x64]
0ba49e  cmpb RL4,#0x0
0ba4a0  jmpr cc_EQ,0x0ba4d6
0ba4a2  mov r12,[r6+#0x26]
0ba4a6  mov r13,[r6+#0x28]
0ba4aa  mov r4,[r6+#0x2a]
0ba4ae  mov r5,[r6+#0x2c]
0ba4b2  sub r12,r4
0ba4b4  subc r13,r5
0ba4b6  mov r14,#0xea
0ba4ba  calls 0x09888e
0ba4be  mov r13,r4
0ba4c0  mov r12,[r6+#0x4a]
0ba4c4  calls 0x09909e
0ba4c8  neg r4
0ba4ca  mov [r6+#0x48],r4
0ba4ce  mov r4,#0x0
0ba4d0  mov [r6+#0x44],r4
0ba4d4  jmpr cc_UC,0x0ba4de
0ba4d6  LAB_0ba4d6: mov r4,[r6+#0x42]
0ba4da  mov [r6+#0x44],r4
0ba4de  LAB_0ba4de: mov r12,[r6+#0x2e]
0ba4e2  mov r13,[r6+#0x30]
0ba4e6  mov r4,r6
0ba4e8  add r4,#0x26
0ba4ec  mov r10,[r4+]
0ba4ee  mov r11,[r4]
0ba4f0  sub r12,r10
0ba4f2  subc r13,r11
0ba4f4  mov r14,#0xea
0ba4f8  calls 0x09888e
0ba4fc  mov r13,r4
0ba4fe  mov r4,r6
0ba500  add r4,#0x48
0ba504  mov r12,[r4]
0ba506  calls 0x09910c
0ba50a  mov r5,r6
0ba50c  add r5,#0x48
0ba510  mov [r5],r4
0ba512  mov r4,[r6+#0x2e]
0ba516  mov r5,[r6+#0x30]
0ba51a  mov [r6+#0x26],r4
0ba51e  mov [r6+#0x28],r5
0ba522  movb RL4,[r6+#0x6b]
0ba526  movbz r4,RL4
0ba528  shl r4,#0x8
0ba52a  mov [r6+#0x5c],r4
0ba52e  jmpa cc_UC,0x0ba7ac
0ba532  LAB_0ba532: mov r12,[r6+#0x4]
0ba536  mov r13,[r6+#0x6]
0ba53a  mov r4,[r6+#0x2a]
0ba53e  mov r5,[r6+#0x2c]
0ba542  sub r12,r4
0ba544  subc r13,r5
0ba546  mov r14,#0xea
0ba54a  calls 0x09888e
0ba54e  mov r13,r4
0ba550  mov r12,[r6+#0x4a]
0ba554  calls 0x09910c
0ba558  mov r1,r6
0ba55a  add r1,#0x48
0ba55e  mov [r1],r4
0ba560  mov r4,[r1]
0ba562  cmp r4,#0x0
0ba564  jmpr cc_SGE,0x0ba574
0ba566  mov r4,[r1]
0ba568  neg r4
0ba56a  mov [r6+#0x5a],r4
0ba56e  mov r4,#0x0
0ba570  mov [r1],r4
0ba572  jmpr cc_UC,0x0ba57a
0ba574  LAB_0ba574: mov r4,#0x0
0ba576  mov [r6+#0x5a],r4
0ba57a  LAB_0ba57a: mov r1,r6
0ba57c  add r1,#0x3c
0ba580  mov r4,[r1]
0ba582  cmp r4,#0x0
0ba584  jmpr cc_SLE,0x0ba5c6
0ba586  mov r2,r6
0ba588  add r2,#0x42
0ba58c  mov r4,[r2]
0ba58e  cmp r4,#0x0
0ba590  jmpr cc_SLE,0x0ba5b8
0ba592  mov r4,[r2]
0ba594  cmp r4,[r1]
0ba596  jmpr cc_SLE,0x0ba5a8
0ba598  mov r4,[r2]
0ba59a  sub r4,[r1]
0ba59c  mov [r6+#0x46],r4
0ba5a0  mov r4,#0x0
0ba5a2  mov [r6+#0x4c],r4
0ba5a6  jmpr cc_UC,0x0ba604
0ba5a8  LAB_0ba5a8: mov r4,[r1]
0ba5aa  sub r4,[r2]
0ba5ac  mov [r6+#0x4c],r4
0ba5b0  mov r4,#0x0
0ba5b2  mov [r6+#0x46],r4
0ba5b6  jmpr cc_UC,0x0ba604
0ba5b8  LAB_0ba5b8: mov r4,[r1]
0ba5ba  mov [r6+#0x4c],r4
0ba5be  mov r4,[r2]
0ba5c0  mov [r6+#0x46],r4
0ba5c4  jmpr cc_UC,0x0ba604
0ba5c6  LAB_0ba5c6: mov r2,r6
0ba5c8  add r2,#0x42
0ba5cc  mov r4,[r2]
0ba5ce  cmp r4,#0x0
0ba5d0  jmpr cc_SGE,0x0ba5f8
0ba5d2  mov r4,[r2]
0ba5d4  cmp r4,[r1]
0ba5d6  jmpr cc_SGE,0x0ba5e8
0ba5d8  mov r4,[r2]
0ba5da  sub r4,[r1]
0ba5dc  mov [r6+#0x46],r4
0ba5e0  mov r4,#0x0
0ba5e2  mov [r6+#0x4c],r4
0ba5e6  jmpr cc_UC,0x0ba604
0ba5e8  LAB_0ba5e8: mov r4,[r1]
0ba5ea  sub r4,[r2]
0ba5ec  mov [r6+#0x4c],r4
0ba5f0  mov r4,#0x0
0ba5f2  mov [r6+#0x46],r4
0ba5f6  jmpr cc_UC,0x0ba604
0ba5f8  LAB_0ba5f8: mov r4,[r1]
0ba5fa  mov [r6+#0x4c],r4
0ba5fe  mov r4,[r2]
0ba600  mov [r6+#0x46],r4
0ba604  LAB_0ba604: mov r4,r6
0ba606  add r4,#0x4c
0ba60a  mov r5,[r4]
0ba60c  cmp r5,#0x0
0ba60e  jmpr cc_SGE,0x0ba61a
0ba610  jmpr cc_UC,0x0ba612
0ba612  LAB_0ba612: mov r4,[r6+#0x4c]
0ba616  neg r4
0ba618  jmpr cc_UC,0x0ba61e
0ba61a  LAB_0ba61a: mov r4,[r6+#0x4c]
0ba61e  LAB_0ba61e: mov r2,r6
0ba620  add r2,#0x5a
0ba624  cmp r4,[r2]
0ba626  jmpa cc_ULE,0x0ba746
0ba62a  mov r4,[r6+#0x4c]
0ba62e  cmp r4,#0x0
0ba630  jmpr cc_SLE,0x0ba6b8
0ba632  cmp r7,#0xcc6c
0ba636  jmpr cc_NE,0x0ba674
0ba638  mov r12,[r6+#0x5a]
0ba63c  shr r12,#0x2
0ba63e  mov r13,[r6+#0x52]
0ba642  calls 0x098770
0ba646  mov r13,r4
0ba648  mov r4,r6
0ba64a  add r4,#0x5c
0ba64e  mov r12,[r4]
0ba650  calls 0x09854e
0ba654  mov r5,r6
0ba656  add r5,#0x5c
0ba65a  mov [r5],r4
0ba65c  movb RL4,[r6+#0x5d]
0ba660  mov r1,r6
0ba662  add r1,#0x6b
0ba666  cmpb RL4,[r1]
0ba668  jmpr cc_ULE,0x0ba674
0ba66a  movb RL4,[r1]
0ba66c  movbz r4,RL4
0ba66e  shl r4,#0x8
0ba670  mov [r6+#0x5c],r4
0ba674  LAB_0ba674: cmp r7,#0xcd82
0ba678  jmpr cc_NE,0x0ba73c
0ba67a  mov r12,[r6+#0x5a]
0ba67e  shr r12,#0x2
0ba680  mov r13,[r6+#0x52]
0ba684  calls 0x098770
0ba688  mov r13,r4
0ba68a  mov r4,r6
0ba68c  add r4,#0x5c
0ba690  mov r12,[r4]
0ba692  calls 0x09909e
0ba696  mov r5,r6
0ba698  add r5,#0x5c
0ba69c  mov [r5],r4
0ba69e  movb RL4,[r6+#0x5d]
0ba6a2  mov r1,r6
0ba6a4  add r1,#0x6b
0ba6a8  cmpb RL4,[r1]
0ba6aa  jmpr cc_NC,0x0ba73c
0ba6ac  movb RL4,[r1]
0ba6ae  movbz r4,RL4
0ba6b0  shl r4,#0x8
0ba6b2  mov [r6+#0x5c],r4
0ba6b6  jmpr cc_UC,0x0ba73c
0ba6b8  LAB_0ba6b8: cmp r7,#0xcc6c
0ba6bc  jmpr cc_NE,0x0ba6fa
0ba6be  mov r12,[r6+#0x5a]
0ba6c2  shr r12,#0x2
0ba6c4  mov r13,[r6+#0x52]
0ba6c8  calls 0x098770
0ba6cc  mov r13,r4
0ba6ce  mov r4,r6
0ba6d0  add r4,#0x5c
0ba6d4  mov r12,[r4]
0ba6d6  calls 0x09909e
0ba6da  mov r5,r6
0ba6dc  add r5,#0x5c
0ba6e0  mov [r5],r4
0ba6e2  movb RL4,[r6+#0x5d]
0ba6e6  mov r1,r6
0ba6e8  add r1,#0x6b
0ba6ec  cmpb RL4,[r1]
0ba6ee  jmpr cc_NC,0x0ba6fa
0ba6f0  movb RL4,[r1]
0ba6f2  movbz r4,RL4
0ba6f4  shl r4,#0x8
0ba6f6  mov [r6+#0x5c],r4
0ba6fa  LAB_0ba6fa: cmp r7,#0xcd82
0ba6fe  jmpr cc_NE,0x0ba73c
0ba700  mov r12,[r6+#0x5a]
0ba704  shr r12,#0x2
0ba706  mov r13,[r6+#0x52]
0ba70a  calls 0x098770
0ba70e  mov r13,r4
0ba710  mov r4,r6
0ba712  add r4,#0x5c
0ba716  mov r12,[r4]
0ba718  calls 0x09854e
0ba71c  mov r5,r6
0ba71e  add r5,#0x5c
0ba722  mov [r5],r4
0ba724  movb RL4,[r6+#0x5d]
0ba728  mov r1,r6
0ba72a  add r1,#0x6b
0ba72e  cmpb RL4,[r1]
0ba730  jmpr cc_ULE,0x0ba73c
0ba732  movb RL4,[r1]
0ba734  movbz r4,RL4
0ba736  shl r4,#0x8
0ba738  mov [r6+#0x5c],r4
0ba73c  LAB_0ba73c: mov r4,[r6+#0x46]
0ba740  mov [r6+#0x44],r4
0ba744  jmpr cc_UC,0x0ba7ac
0ba746  LAB_0ba746: movb RL4,[r6+#0x6b]
0ba74a  movbz r4,RL4
0ba74c  shl r4,#0x8
0ba74e  mov [r6+#0x5c],r4
0ba752  mov r4,[r6+#0x4c]
0ba756  cmp r4,#0x0
0ba758  jmpr cc_SGE,0x0ba764
0ba75a  jmpr cc_UC,0x0ba75c
0ba75c  LAB_0ba75c: mov r4,[r6+#0x4c]
0ba760  neg r4
0ba762  jmpr cc_UC,0x0ba768
0ba764  LAB_0ba764: mov r4,[r6+#0x4c]
0ba768  LAB_0ba768: mov r8,[r6+#0x5a]
0ba76c  sub r8,r4
0ba76e  mov r4,r6
0ba770  add r4,#0x46
0ba774  mov r5,[r4]
0ba776  cmp r5,#0x0
0ba778  jmpr cc_EQ,0x0ba7a6
0ba77a  mov r4,[r6+#0x46]
0ba77e  cmp r4,#0x0
0ba780  jmpr cc_SLE,0x0ba792
0ba782  mov r12,[r6+#0x46]
0ba786  mov r13,r8
0ba788  calls 0x09909e
0ba78c  mov [r6+#0x44],r4
0ba790  jmpr cc_UC,0x0ba7ac
0ba792  LAB_0ba792: mov r12,[r6+#0x46]
0ba796  neg r12
0ba798  mov r13,r8
0ba79a  calls 0x09909e
0ba79e  neg r4
0ba7a0  mov [r6+#0x44],r4
0ba7a4  jmpr cc_UC,0x0ba7ac
0ba7a6  LAB_0ba7a6: mov r4,#0x0
0ba7a8  mov [r6+#0x44],r4
0ba7ac  LAB_0ba7ac: mov r4,r6
0ba7ae  add r4,#0x67
0ba7b2  movb RL5,[r4]
0ba7b4  movbz r4,RL5
0ba7b6  cmp r4,#0x31
0ba7ba  jmpr cc_SLT,0x0ba7c4
0ba7bc  movb RL4,#0x0
0ba7be  movb [r6+#0x67],RL4
0ba7c2  jmpr cc_UC,0x0ba7d0
0ba7c4  LAB_0ba7c4: mov r4,r6
0ba7c6  add r4,#0x67
0ba7ca  movb RL5,[r4]
0ba7cc  addb RL5,#0x1
0ba7ce  movb [r4],RL5
0ba7d0  LAB_0ba7d0: mov r4,r6
0ba7d2  add r4,#0x5d
0ba7d6  movb RL5,[r6+#0x67]
0ba7da  movbz r5,RL5
0ba7dc  mov r2,r6
0ba7de  add r2,#0x6c
0ba7e2  add r2,r5
0ba7e4  movb [r2],[r4]
0ba7e6  mov r4,r7
0ba7e8  add r4,#0x4
0ba7ea  movb RL5,[r4]
0ba7ec  movb [r6+#0x6b],RL5
0ba7f0  cmp r7,#0xcc6c
0ba7f4  jmpr cc_NE,0x0ba818
0ba7f6  movb RL4,[r7+#0x4]
0ba7fa  movbz r12,RL4
0ba7fc  movb RL4,[r6+#0x5d]
0ba800  movbz r13,RL4
0ba802  calls 0x098ffa
0ba806  mov r12,r4
0ba808  mov r13,#0xff60
0ba80c  mov r14,#0xa0
0ba810  calls 0x0989e8
0ba814  mov [r6+#0x36],r4
0ba818  LAB_0ba818: cmp r7,#0xcd82
0ba81c  jmpr cc_NE,0x0ba840
0ba81e  movb RL4,[r6+#0x5d]
0ba822  movbz r12,RL4
0ba824  movb RL4,[r7+#0x4]
0ba828  movbz r13,RL4
0ba82a  calls 0x098ffa
0ba82e  mov r12,r4
0ba830  mov r13,#0xff60
0ba834  mov r14,#0xa0
0ba838  calls 0x0989e8
0ba83c  mov [r6+#0x36],r4
0ba840  LAB_0ba840: mov r4,r6
0ba842  add r4,#0x36
0ba846  mov r5,[r4]
0ba848  cmp r5,#0x0
0ba84a  jmpr cc_EQ,0x0ba8c2
0ba84c  mov r12,#0x12b9
0ba850  mov r13,#0x3d
0ba854  movbz r14,0xe2c0
0ba858  calls 0x0973ea
0ba85c  mov r12,#0x16ac
0ba860  mov r13,#0x3d
0ba864  movbz r14,0xe2d4
0ba868  calls 0x09738c
0ba86c  mov r4,[r6+#0x36]
0ba870  cmp r4,#0x0
0ba872  jmpr cc_SLE,0x0ba890
0ba874  movb RL4,#0x0
0ba876  movb [r6+#0x68],RL4
0ba87a  mov r4,[r0+#0x8]
0ba87e  mov r12,[r4+#0x14]
0ba882  mov r13,[r4+#0x16]
0ba886  calls 0x0974f2
0ba88a  mov [r6+#0x52],r4
0ba88e  jmpr cc_UC,0x0ba8aa
0ba890  LAB_0ba890: movb RL4,#0x1
0ba892  movb [r6+#0x68],RL4
0ba896  mov r4,[r0+#0x8]
0ba89a  mov r12,[r4+#0x18]
0ba89e  mov r13,[r4+#0x1a]
0ba8a2  calls 0x0974f2
0ba8a6  mov [r6+#0x52],r4
0ba8aa  LAB_0ba8aa: mov r12,[r6+#0x36]
0ba8ae  shl r12,#0x6
0ba8b0  mov r13,[r6+#0x52]
0ba8b4  mov r14,#0x1000
0ba8b8  calls 0x098b66
0ba8bc  mov [r6+#0x3c],r4
0ba8c0  jmpr cc_UC,0x0ba8c8
0ba8c2  LAB_0ba8c2: mov r4,#0x0
0ba8c4  mov [r6+#0x3c],r4
0ba8c8  LAB_0ba8c8: movb RL4,[r6+#0x68]
0ba8cc  cmpb RL4,#0x0
0ba8ce  jmpr cc_EQ,0x0ba8ee
0ba8d0  mov r1,r7
0ba8d2  add r1,#0x12
0ba8d6  movb RL4,[r1]
0ba8d8  cmpb RL4,#0x32
0ba8dc  jmpr cc_NC,0x0ba8e4
0ba8de  jmpr cc_UC,0x0ba8e0
0ba8e0  LAB_0ba8e0: movb RL4,[r1]
0ba8e2  jmpr cc_UC,0x0ba8e8
0ba8e4  LAB_0ba8e4: movb RL4,#0x32
0ba8e8  LAB_0ba8e8: movb [r6+#0x69],RL4
0ba8ec  jmpr cc_UC,0x0ba90a
0ba8ee  LAB_0ba8ee: mov r1,r7
0ba8f0  add r1,#0x13
0ba8f4  movb RL4,[r1]
0ba8f6  cmpb RL4,#0x32
0ba8fa  jmpr cc_NC,0x0ba902
0ba8fc  jmpr cc_UC,0x0ba8fe
0ba8fe  LAB_0ba8fe: movb RL4,[r1]
0ba900  jmpr cc_UC,0x0ba906
0ba902  LAB_0ba902: movb RL4,#0x32
0ba906  LAB_0ba906: movb [r6+#0x69],RL4
0ba90a  LAB_0ba90a: mov r4,r6
0ba90c  add r4,#0x4
0ba90e  mov r12,[r4+]
0ba910  mov r13,[r4]
0ba912  mov r4,r6
0ba914  add r4,#0x22
0ba918  mov r10,[r4+]
0ba91a  mov r11,[r4]
0ba91c  sub r12,r10
0ba91e  subc r13,r11
0ba920  mov r4,r12
0ba922  shl r12,#0x8
0ba924  shl r13,#0x8
0ba926  shr r4,#0x8
0ba928  or r13,r4
0ba92a  mov r14,#0xea6
0ba92e  calls 0x09888e
0ba932  mov r14,r4
0ba934  mov r4,r6
0ba936  add r4,#0x69
0ba93a  movb RL5,[r4]
0ba93c  movbz r4,RL5
0ba93e  shl r4,#0x8
0ba940  mov r5,#0x0
0ba942  mov r12,r4
0ba944  mov r13,r5
0ba946  calls 0x09888e
0ba94a  mov r8,r4
0ba94c  cmp r8,#0x31
0ba950  jmpr cc_ULE,0x0ba956
0ba952  mov r8,#0x31
0ba956  LAB_0ba956: movb RL4,[r6+#0x67]
0ba95a  mov r1,r8
0ba95c  cmpb RL4,RL1
0ba95e  jmpr cc_NC,0x0ba972
0ba960  movb RL4,[r6+#0x67]
0ba964  movbz r4,RL4
0ba966  movbz r5,RL1
0ba968  sub r4,r5
0ba96a  add r4,#0x32
0ba96e  mov r8,r4
0ba970  jmpr cc_UC,0x0ba980
0ba972  LAB_0ba972: movb RL4,[r6+#0x67]
0ba976  movbz r4,RL4
0ba978  mov r5,r8
0ba97a  movbz r5,RL5
0ba97c  sub r4,r5
0ba97e  mov r8,r4
0ba980  LAB_0ba980: mov r4,r6
0ba982  add r4,#0x6c
0ba986  mov r5,r8
0ba988  movbz r5,RL5
0ba98a  add r4,r5
0ba98c  movb RL5,[r4]
0ba98e  movbz r4,RL5
0ba990  mov r8,r4
0ba992  mov r12,[r6+#0x4]
0ba996  mov r13,[r6+#0x6]
0ba99a  mov r4,[r6+#0x22]
0ba99e  mov r5,[r6+#0x24]
0ba9a2  sub r12,r4
0ba9a4  subc r13,r5
0ba9a6  mov r4,r13
0ba9a8  shr r12,#0x2
0ba9aa  shr r13,#0x2
0ba9ac  shl r4,#0xe
0ba9ae  or r12,r4
0ba9b0  mov r14,#0xea
0ba9b4  calls 0x09888e
0ba9b8  mov r12,r4
0ba9ba  mov r13,[r6+#0x52]
0ba9be  calls 0x098770
0ba9c2  mov r1,r6
0ba9c4  add r1,#0x60
0ba9c8  mov [r1],r4
0ba9ca  mov r4,r6
0ba9cc  add r4,#0x5f
0ba9d0  movb RL5,[r4]
0ba9d2  movbz r4,RL5
0ba9d4  cmp r4,r8
0ba9d6  jmpr cc_ULE,0x0baa02
0ba9d8  movb RL4,[r6+#0x5f]
0ba9dc  movbz r4,RL4
0ba9de  sub r4,r8
0ba9e0  movb RL5,[r6+#0x61]
0ba9e4  movbz r5,RL5
0ba9e6  cmp r4,r5
0ba9e8  jmpr cc_ULE,0x0ba9f8
0ba9ea  mov r4,r6
0ba9ec  add r4,#0x5e
0ba9f0  mov r5,[r4]
0ba9f2  sub r5,[r1]
0ba9f4  mov [r4],r5
0ba9f6  jmpr cc_UC,0x0baa2c
0ba9f8  LAB_0ba9f8: mov r4,r8
0ba9fa  shl r4,#0x8
0ba9fc  mov [r6+#0x5e],r4
0baa00  jmpr cc_UC,0x0baa2c
0baa02  LAB_0baa02: movb RL4,[r6+#0x5f]
0baa06  movbz r4,RL4
0baa08  mov r5,r8
0baa0a  sub r5,r4
0baa0c  movb RL4,[r6+#0x61]
0baa10  movbz r4,RL4
0baa12  cmp r5,r4
0baa14  jmpr cc_ULE,0x0baa24
0baa16  mov r4,r6
0baa18  add r4,#0x5e
0baa1c  mov r5,[r4]
0baa1e  add r5,[r1]
0baa20  mov [r4],r5
0baa22  jmpr cc_UC,0x0baa2c
0baa24  LAB_0baa24: mov r4,r8
0baa26  shl r4,#0x8
0baa28  mov [r6+#0x5e],r4
0baa2c  LAB_0baa2c: mov r1,r6
0baa2e  add r1,#0x65
0baa32  movb RL4,[r1]
0baa34  cmpb RL4,#0x0
0baa36  jmpr cc_NE,0x0baa3e
0baa38  movb RL4,#0x1
0baa3a  movb [r1],RL4
0baa3c  jmpr cc_UC,0x0baa42
0baa3e  LAB_0baa3e: movb RL4,#0x0
0baa40  movb [r1],RL4
0baa42  LAB_0baa42: cmp r7,#0xcc6c
0baa46  jmpr cc_NE,0x0baaa2
0baa48  movb RL4,0x2234
0baa4c  cmpb RL4,#0x0
0baa4e  jmpr cc_EQ,0x0baa58
0baa50  movb RL5,[r7+#0x4]
0baa54  movbz r8,RL5
0baa56  jmpr cc_UC,0x0baa5e
0baa58  LAB_0baa58: movb RL4,[r6+#0x5f]
0baa5c  movbz r8,RL4
0baa5e  LAB_0baa5e: mov r4,r6
0baa60  add r4,#0x14
0baa64  movb RL5,[r4]
0baa66  movbz r12,RL5
0baa68  mov r13,r8
0baa6a  calls 0x098ffa
0baa6e  mov r12,r4
0baa70  mov r13,#0xff60
0baa74  mov r14,#0xa0
0baa78  calls 0x0989e8
0baa7c  mov [r6+#0x3e],r4
0baa80  movb RL4,[r6+#0x14]
0baa84  movbz r12,RL4
0baa86  movb RL4,[r7+#0x4]
0baa8a  movbz r13,RL4
0baa8c  calls 0x098ffa
0baa90  mov r12,r4
0baa92  mov r13,#0xff60
0baa96  mov r14,#0xa0
0baa9a  calls 0x0989e8
0baa9e  mov [r6+#0x38],r4
0baaa2  LAB_0baaa2: cmp r7,#0xcd82
0baaa6  jmpr cc_NE,0x0bab02
0baaa8  movb RL4,0x2234
0baaac  cmpb RL4,#0x0
0baaae  jmpr cc_EQ,0x0baab8
0baab0  movb RL5,[r7+#0x4]
0baab4  movbz r8,RL5
0baab6  jmpr cc_UC,0x0baabe
0baab8  LAB_0baab8: movb RL4,[r6+#0x5f]
0baabc  movbz r8,RL4
0baabe  LAB_0baabe: mov r12,r8
0baac0  mov r4,r6
0baac2  add r4,#0x14
0baac6  movb RL5,[r4]
0baac8  movbz r13,RL5
0baaca  calls 0x098ffa
0baace  mov r12,r4
0baad0  mov r13,#0xff60
0baad4  mov r14,#0xa0
0baad8  calls 0x0989e8
0baadc  mov [r6+#0x3e],r4
0baae0  movb RL4,[r7+#0x4]
0baae4  movbz r12,RL4
0baae6  movb RL4,[r6+#0x14]
0baaea  movbz r13,RL4
0baaec  calls 0x098ffa
0baaf0  mov r12,r4
0baaf2  mov r13,#0xff60
0baaf6  mov r14,#0xa0
0baafa  calls 0x0989e8
0baafe  mov [r6+#0x38],r4
0bab02  LAB_0bab02: mov r4,r6
0bab04  add r4,#0x3e
0bab08  mov r5,[r4]
0bab0a  cmp r5,#0x0
0bab0c  jmpa cc_EQ,0x0bac22
0bab10  mov r4,[r0+#0x8]
0bab14  mov r5,[r4]
0bab16  movb RL4,[r5]
0bab18  movbz r12,RL4
0bab1a  mov r4,[r0+#0x8]
0bab1e  mov r5,[r4+#0x2]
0bab22  movb RL4,[r5]
0bab24  movbz r13,RL4
0bab26  calls 0x099064
0bab2a  movb RL5,[r7+#0x4]
0bab2e  cmpb RL5,RL4
0bab30  jmpa cc_UGT,0x0bac22
0bab34  mov r12,#0x16b5
0bab38  mov r13,#0x3d
0bab3c  movbz r14,0xe2d4
0bab40  calls 0x0973ea
0bab44  mov r4,[r0+#0x8]
0bab48  mov r12,[r4+#0xc]
0bab4c  mov r13,[r4+#0xe]
0bab50  calls 0x0975ec
0bab54  movbz r8,RL4
0bab56  mov r12,#0xf1c
0bab5a  mov r13,#0x3d
0bab5e  mov r4,[r6+#0x3e]
0bab62  cmp r4,#0x0
0bab64  jmpr cc_SGE,0x0bab70
0bab66  jmpr cc_UC,0x0bab68
0bab68  LAB_0bab68: mov r4,[r6+#0x3e]
0bab6c  neg r4
0bab6e  jmpr cc_UC,0x0bab74
0bab70  LAB_0bab70: mov r4,[r6+#0x3e]
0bab74  LAB_0bab74: movbz r14,RL4
0bab76  calls 0x0973ea
0bab7a  mov r12,#0x12c2
0bab7e  mov r13,#0x3d
0bab82  movbz r14,0xe2c0
0bab86  calls 0x09738c
0bab8a  mov r4,[r6+#0x3e]
0bab8e  cmp r4,#0x0
0bab90  jmpr cc_SGE,0x0babdc
0bab92  mov r4,[r0+#0x8]
0bab96  mov r12,[r4+#0x4]
0bab9a  mov r13,[r4+#0x6]
0bab9e  calls 0x097624
0baba2  movbz r4,RL4
0baba4  mulu r4,r8
0baba6  mov r4,0xfe0e
0babaa  shr r4,#0x6
0babac  mov r8,r4
0babae  mov r4,r8
0babb0  neg r4
0babb2  mov [r6+#0x40],r4
0babb6  mov r4,r6
0babb8  add r4,#0x44
0babbc  mov r5,[r4]
0babbe  cmp r5,#0x0
0babc0  jmpr cc_SGE,0x0babd2
0babc2  mov r12,[r6+#0x44]
0babc6  mov r13,r8
0babc8  calls 0x09904a
0babcc  mov [r6+#0x42],r4
0babd0  jmpr cc_UC,0x0bac2c
0babd2  LAB_0babd2: mov r4,r8
0babd4  neg r4
0babd6  mov [r6+#0x42],r4
0babda  jmpr cc_UC,0x0bac2c
0babdc  LAB_0babdc: mov r4,[r0+#0x8]
0babe0  mov r12,[r4+#0x8]
0babe4  mov r13,[r4+#0xa]
0babe8  calls 0x097624
0babec  movbz r4,RL4
0babee  mulu r4,r8
0babf0  mov r4,0xfe0e
0babf4  shr r4,#0x6
0babf6  mov r8,r4
0babf8  mov r4,r8
0babfa  mov [r6+#0x40],r4
0babfe  mov r4,r6
0bac00  add r4,#0x44
0bac04  mov r5,[r4]
0bac06  cmp r5,#0x0
0bac08  jmpr cc_SLE,0x0bac1a
0bac0a  mov r12,[r6+#0x44]
0bac0e  mov r13,r8
0bac10  calls 0x0984b2
0bac14  mov [r6+#0x42],r4
0bac18  jmpr cc_UC,0x0bac2c
0bac1a  LAB_0bac1a: mov r4,r8
0bac1c  mov [r6+#0x42],r4
0bac20  jmpr cc_UC,0x0bac2c
0bac22  LAB_0bac22: mov r4,#0x0
0bac24  mov [r6+#0x40],r4
0bac28  mov [r6+#0x42],r4
0bac2c  LAB_0bac2c: mov r12,[r6+#0x3c]
0bac30  mov r13,[r6+#0x42]
0bac34  calls 0x09904a
0bac38  mov r5,r6
0bac3a  add r5,#0x4e
0bac3e  mov [r5],r4
0bac40  movb RL4,[r6+#0x64]
0bac44  cmpb RL4,#0x0
0bac46  jmpr cc_NE,0x0bac70
0bac48  mov r4,[r6+#0x34]
0bac4c  cmp r4,#0x0
0bac4e  jmpr cc_EQ,0x0bac70
0bac50  mov r4,[r6+#0x4e]
0bac54  cmp r4,#0x0
0bac56  jmpr cc_SGE,0x0bac60
0bac58  movb RL4,[r6+#0x63]
0bac5c  cmpb RL4,#0x0
0bac5e  jmpr cc_NE,0x0bac70
0bac60  LAB_0bac60: mov r4,[r6+#0x4e]
0bac64  cmp r4,#0x0
0bac66  jmpr cc_SLT,0x0bac92
0bac68  movb RL4,[r6+#0x63]
0bac6c  cmpb RL4,#0x0
0bac6e  jmpr cc_NE,0x0bac92
0bac70  LAB_0bac70: mov r4,[r6+#0x4e]
0bac74  cmp r4,#0x0
0bac76  jmpr cc_SGE,0x0bac82
0bac78  jmpr cc_UC,0x0bac7a
0bac7a  LAB_0bac7a: mov r4,[r6+#0x4e]
0bac7e  neg r4
0bac80  jmpr cc_UC,0x0bac86
0bac82  LAB_0bac82: mov r4,[r6+#0x4e]
0bac86  LAB_0bac86: mov [r6+#0x58],r4
0bac8a  mov r4,#0x0
0bac8c  mov [r6+#0x54],r4
0bac90  jmpr cc_UC,0x0bace2
0bac92  LAB_0bac92: mov r12,[r6+#0x2e]
0bac96  mov r13,[r6+#0x30]
0bac9a  mov r4,[r6+#0x4]
0bac9e  mov r5,[r6+#0x6]
0baca2  sub r12,r4
0baca4  subc r13,r5
0baca6  mov r14,#0xea
0bacaa  calls 0x09888e
0bacae  mov r5,r6
0bacb0  add r5,#0x54
0bacb4  mov [r5],r4
0bacb6  mov r12,[r6+#0x54]
0bacba  mov r13,[r6+#0x48]
0bacbe  calls 0x099016
0bacc2  mov r13,r4
0bacc4  mov r4,[r6+#0x4e]
0bacc8  cmp r4,#0x0
0bacca  jmpr cc_SGE,0x0bacd6
0baccc  jmpr cc_UC,0x0bacce
0bacce  LAB_0bacce: mov r12,[r6+#0x4e]
0bacd2  neg r12
0bacd4  jmpr cc_UC,0x0bacda
0bacd6  LAB_0bacd6: mov r12,[r6+#0x4e]
0bacda  LAB_0bacda: calls 0x09909e
0bacde  mov [r6+#0x58],r4
0bace2  LAB_0bace2: mov r12,#0x1283
0bace6  mov r13,#0x3d
0bacea  movbz r14,0xe2c0
0bacee  calls 0x0973ea
0bacf2  mov r12,#0x1697
0bacf6  mov r13,#0x3d
0bacfa  movbz r14,0xe2d4
0bacfe  calls 0x09738c
0bad02  mov r4,r6
0bad04  add r4,#0x58
0bad08  mov r5,[r4]
0bad0a  cmp r5,#0x0
0bad0c  jmpr cc_EQ,0x0bad58
0bad0e  mov r4,[r0+#0x8]
0bad12  mov r12,[r4+#0x1c]
0bad16  mov r13,[r4+#0x1e]
0bad1a  calls 0x097624
0bad1e  movbz r4,RL4
0bad20  mov r5,[r6+#0x58]
0bad24  cmp r5,r4
0bad26  jmpr cc_NC,0x0bad60
0bad28  mov r4,[r6+#0x34]
0bad2c  cmp r4,#0x0
0bad2e  jmpr cc_EQ,0x0bad58
0bad30  movb RL4,[r6+#0x64]
0bad34  cmpb RL4,#0x0
0bad36  jmpr cc_NE,0x0bad58
0bad38  mov r4,[r6+#0x4e]
0bad3c  cmp r4,#0x0
0bad3e  jmpr cc_SGE,0x0bad48
0bad40  movb RL4,[r6+#0x63]
0bad44  cmpb RL4,#0x0
0bad46  jmpr cc_NE,0x0bad58
0bad48  LAB_0bad48: mov r4,[r6+#0x4e]
0bad4c  cmp r4,#0x0
0bad4e  jmpr cc_SLT,0x0bad60
0bad50  movb RL4,[r6+#0x63]
0bad54  cmpb RL4,#0x0
0bad56  jmpr cc_NE,0x0bad60
0bad58  LAB_0bad58: mov r4,#0x0
0bad5a  mov [r6+#0x34],r4
0bad5e  jmpr cc_UC,0x0bae18
0bad60  LAB_0bad60: mov r4,[r6+#0x4e]
0bad64  cmp r4,#0x0
0bad66  jmpr cc_SGE,0x0bad7a
0bad68  mov r1,r6
0bad6a  add r1,#0x63
0bad6e  movb RL4,[r1]
0bad70  movb [r6+#0x62],RL4
0bad74  movb RL4,#0x0
0bad76  movb [r1],RL4
0bad78  jmpr cc_UC,0x0bad96
0bad7a  LAB_0bad7a: mov r1,r6
0bad7c  add r1,#0x63
0bad80  movb RL4,[r1]
0bad82  cmpb RL4,#0x0
0bad84  jmpr cc_NE,0x0bad8c
0bad86  jmpr cc_UC,0x0bad88
0bad88  LAB_0bad88: movb RL4,#0x1
0bad8a  jmpr cc_UC,0x0bad8e
0bad8c  LAB_0bad8c: movb RL4,#0x0
0bad8e  LAB_0bad8e: movb [r6+#0x62],RL4
0bad92  movb RL4,#0x1
0bad94  movb [r1],RL4
0bad96  LAB_0bad96: movb RL4,[r6+#0x62]
0bad9a  cmpb RL4,#0x0
0bad9c  jmpr cc_EQ,0x0badaa
0bad9e  movb RL4,[r7+#0x10]
0bada2  movbz r4,RL4
0bada4  mov [r6+#0x4a],r4
0bada8  jmpr cc_UC,0x0bade2
0badaa  LAB_0badaa: mov r1,r6
0badac  add r1,#0x48
0badb0  mov r4,[r1]
0badb2  cmp r4,#0x0
0badb4  jmpr cc_SGE,0x0badc0
0badb6  mov r4,[r1]
0badb8  neg r4
0badba  mov [r6+#0x4a],r4
0badbe  jmpr cc_UC,0x0badc6
0badc0  LAB_0badc0: mov r4,[r1]
0badc2  mov [r6+#0x4a],r4
0badc6  LAB_0badc6: mov r1,r6
0badc8  add r1,#0x4a
0badcc  mov r4,[r1]
0badce  mov r2,r7
0badd0  add r2,#0x10
0badd4  movb RL5,[r2]
0badd6  movbz r5,RL5
0badd8  cmp r4,r5
0badda  jmpr cc_ULE,0x0bade2
0baddc  movb RL4,[r2]
0badde  movbz r4,RL4
0bade0  mov [r1],r4
0bade2  LAB_0bade2: movb RL4,[r6+#0x63]
0bade6  cmpb RL4,#0x0
0bade8  jmpr cc_EQ,0x0bae02
0badea  mov r12,[r6+#0x4e]
0badee  mov r13,[r6+#0x4a]
0badf2  calls 0x0984b2
0badf6  mov [r6+#0x3a],r4
0badfa  mov r4,#0x1
0badfc  mov [r6+#0x34],r4
0bae00  jmpr cc_UC,0x0bae18
0bae02  LAB_0bae02: mov r12,[r6+#0x4e]
0bae06  mov r13,[r6+#0x4a]
0bae0a  calls 0x09904a
0bae0e  mov [r6+#0x3a],r4
0bae12  mov r4,#0x2
0bae14  mov [r6+#0x34],r4
0bae18  LAB_0bae18: mov r4,[r6+#0x4]
0bae1c  mov r5,[r6+#0x6]
0bae20  mov [r6+#0x22],r4
0bae24  mov [r6+#0x24],r5
0bae28  mov r4,r6
0bae2a  add r4,#0x32
0bae2e  mov r5,[r4]
0bae30  cmp r5,#0x0
0bae32  jmpr cc_EQ,0x0bae42
0bae34  cmp r5,#0x1
0bae36  jmpr cc_EQ,0x0bae6c
0bae38  cmp r5,#0x2
0bae3a  jmpr cc_EQ,0x0bae6c
0bae3c  cmp r5,#0x3
0bae3e  jmpr cc_EQ,0x0baeb4
0bae40  jmpr cc_UC,0x0baedc
0bae42  LAB_0bae42: mov r4,[r6+#0x34]
0bae46  cmp r4,#0x0
0bae48  jmpr cc_NE,0x0bae5a
0bae4a  mov r4,0xcdae
0bae4e  mov [r6+#0x56],r4
0bae52  mov r4,#0x1
0bae54  mov [r6+#0x32],r4
0bae58  jmpr cc_UC,0x0baee2
0bae5a  LAB_0bae5a: mov r12,r6
0bae5c  add r12,#0x2a
0bae60  calls 0x0e8890
0bae64  mov r4,#0x3
0bae66  mov [r6+#0x32],r4
0bae6a  jmpr cc_UC,0x0baee2
0bae6c  LAB_0bae6c: mov r4,[r6+#0x34]
0bae70  cmp r4,#0x0
0bae72  jmpr cc_NE,0x0baea2
0bae74  mov r4,[r6+#0x32]
0bae78  cmp r4,#0x1
0bae7a  jmpr cc_NE,0x0baee2
0bae7c  mov r4,[r6+#0x56]
0bae80  mov r5,0xcdae
0bae84  sub r5,r4
0bae86  movb RL4,[r6+#0x69]
0bae8a  movbz r4,RL4
0bae8c  mov r2,r4
0bae8e  shl r2,#0x2
0bae90  sub r2,r4
0bae92  shl r2,#0x6
0bae94  shr r2,#0x7
0bae96  cmp r5,r2
0bae98  jmpr cc_C,0x0baee2
0bae9a  mov r4,#0x2
0bae9c  mov [r6+#0x32],r4
0baea0  jmpr cc_UC,0x0baee2
0baea2  LAB_0baea2: mov r12,r6
0baea4  add r12,#0x2a
0baea8  calls 0x0e8890
0baeac  mov r4,#0x3
0baeae  mov [r6+#0x32],r4
0baeb2  jmpr cc_UC,0x0baee2
0baeb4  LAB_0baeb4: mov r4,[r6+#0x4]
0baeb8  mov r5,[r6+#0x6]
0baebc  mov [r6+#0x2a],r4
0baec0  mov [r6+#0x2c],r5
0baec4  mov r4,[r6+#0x34]
0baec8  cmp r4,#0x0
0baeca  jmpr cc_NE,0x0baee2
0baecc  mov r4,0xcdae
0baed0  mov [r6+#0x56],r4
0baed4  mov r4,#0x1
0baed6  mov [r6+#0x32],r4
0baeda  jmpr cc_UC,0x0baee2
0baedc  LAB_0baedc: mov r4,#0x0
0baede  mov [r6+#0x32],r4
0baee2  LAB_0baee2: mov r4,r6
0baee4  add r4,#0x34
0baee8  mov r5,[r4]
0baeea  cmp r5,#0x0
0baeec  jmpr cc_NE,0x0baf4e
0baeee  mov r4,#0x0
0baef0  mov [r6+#0x50],r4
0baef4  mov r1,r6
0baef6  add r1,#0x9f
0baefa  movb RL4,[r1]
0baefc  cmpb RL4,#0x0
0baefe  jmpr cc_EQ,0x0baf10
0baf00  movb RL4,[r6+#0xa1]
0baf04  movb RL5,[r6+#0xec]
0baf08  cmpb RL4,RL5
0baf0a  jmpr cc_EQ,0x0baf10
0baf0c  movb RL4,#0x0
0baf0e  movb [r1],RL4
0baf10  LAB_0baf10: cmp r6,#0xcb7e
0baf14  jmpr cc_NE,0x0baf2c
0baf16  bfldh 0xff56,#0xf,#0x0
0baf1a  bfldl 0xff8c,#0x0,#0xff
0baf1e  movb 0xf5aa,0xff1c
0baf22  movb RL4,#0x1
0baf24  movb 0xf5ac,RL4
0baf28  bfldl 0xff8c,#0xc9,#0xff
0baf2c  LAB_0baf2c: cmp r6,#0xcc94
0baf30  jmpa cc_NE,0x0bb1a4
0baf34  bfldh 0xff56,#0xf0,#0x0
0baf38  bfldl 0xff8e,#0x0,#0xff
0baf3c  movb 0xf5af,0xff1c
0baf40  movb RL4,#0x1
0baf42  movb 0xf5b1,RL4
0baf46  bfldl 0xff8e,#0xc8,#0xff
0baf4a  jmpa cc_UC,0x0bb1a4
0baf4e  LAB_0baf4e: mov r4,r6
0baf50  add r4,#0x3a
0baf54  mov r5,[r4]
0baf56  cmp r5,#0x0
0baf58  jmpr cc_SGE,0x0baf64
0baf5a  jmpr cc_UC,0x0baf5c
0baf5c  LAB_0baf5c: mov r12,[r6+#0x3a]
0baf60  neg r12
0baf62  jmpr cc_UC,0x0baf68
0baf64  LAB_0baf64: mov r12,[r6+#0x3a]
0baf68  LAB_0baf68: mov r13,[r6+#0x54]
0baf6c  calls 0x09909e
0baf70  mov r8,r4
0baf72  mov r4,[r0+#0x8]
0baf76  mov r5,[r4]
0baf78  movb RL4,[r5]
0baf7a  movbz r12,RL4
0baf7c  mov r4,[r0+#0x8]
0baf80  mov r5,[r4+#0x2]
0baf84  movb RL4,[r5]
0baf86  movbz r13,RL4
0baf88  calls 0x099064
0baf8c  movb RL5,[r6+#0x14]
0baf90  cmpb RL5,RL4
0baf92  jmpr cc_ULE,0x0bafea
0baf94  movb RL4,[r6+#0x5d]
0baf98  mov r5,[r0+#0x8]
0baf9c  mov r2,[r5]
0baf9e  cmpb RL4,[r2]
0bafa0  jmpr cc_NE,0x0bafea
0bafa2  mov r12,#0x1689
0bafa6  mov r13,#0x3d
0bafaa  movbz r14,0xe326
0bafae  calls 0x0973ea
0bafb2  mov r12,#0x174a
0bafb6  mov r13,#0x3d
0bafba  movbz r14,0xe382
0bafbe  calls 0x09738c
0bafc2  mov r4,[r0+#0x8]
0bafc6  mov r12,[r4+#0x20]
0bafca  mov r13,[r4+#0x22]
0bafce  calls 0x097624
0bafd2  movbz r13,RL4
0bafd4  mov r12,r8
0bafd6  calls 0x09854e
0bafda  mov r12,r4
0bafdc  mov r13,#0xea
0bafe0  calls 0x098d34
0bafe4  mov [r6+#0x50],r4
0bafe8  jmpr cc_UC,0x0baff8
0bafea  LAB_0bafea: mov r12,r8
0bafec  mov r13,#0xea
0baff0  calls 0x098d34
0baff4  mov [r6+#0x50],r4
0baff8  LAB_0baff8: mov r1,r6
0baffa  add r1,#0x50
0baffe  mov r4,[r1]
0bb000  cmp r4,0x1ee6
0bb004  jmpr cc_ULE,0x0bb02a
0bb006  movb RL4,#0x0
0bb008  movb [r6+#0xa0],RL4
0bb00c  mov r2,r6
0bb00e  add r2,#0x9f
0bb012  movb RL4,[r2]
0bb014  cmpb RL4,#0x0
0bb016  jmpr cc_EQ,0x0bb034
0bb018  movb RL4,[r6+#0xa1]
0bb01c  movb RL5,[r6+#0xec]
0bb020  cmpb RL4,RL5
0bb022  jmpr cc_EQ,0x0bb034
0bb024  movb RL4,#0x0
0bb026  movb [r2],RL4
0bb028  jmpr cc_UC,0x0bb034
0bb02a  LAB_0bb02a: movb RL4,#0x1
0bb02c  movb [r6+#0x9f],RL4
0bb030  movb [r6+#0xa0],RL4
0bb034  LAB_0bb034: movb RL4,#0x0
0bb036  movb [r6+#0x6a],RL4
0bb03a  mov r4,[r6+#0x34]
0bb03e  cmp r4,#0x1
0bb040  jmpr cc_NE,0x0bb084
0bb042  movb RL4,[r6+#0xa0]
0bb046  cmpb RL4,#0x0
0bb048  jmpr cc_NE,0x0bb054
0bb04a  movb RL4,[r7+#0x14]
0bb04e  movb [r7+#0x11],RL4
0bb052  jmpr cc_UC,0x0bb06e
0bb054  LAB_0bb054: cmp r7,#0xcc6c
0bb058  jmpr cc_NE,0x0bb060
0bb05a  movb RL4,#0x0
0bb05c  movb [r7+#0x11],RL4
0bb060  LAB_0bb060: cmp r7,#0xcd82
0bb064  jmpr cc_NE,0x0bb06e
0bb066  movb RL4,#0xff
0bb06a  movb [r7+#0x11],RL4
0bb06e  LAB_0bb06e: cmp r7,#0xcd82
0bb072  jmpr cc_NE,0x0bb0b0
0bb074  jnb 0xfd42.0xd,0x0bb080
0bb078  mov r4,#0x0
0bb07a  mov [r1],r4
0bb07c  bset 0xfd40.0x8
0bb07e  jmpr cc_UC,0x0bb0b0
0bb080  LAB_0bb080: bclr 0xfd40.0x8
0bb082  jmpr cc_UC,0x0bb0b0
0bb084  LAB_0bb084: movb RL4,[r6+#0xa0]
0bb088  cmpb RL4,#0x0
0bb08a  jmpr cc_NE,0x0bb096
0bb08c  movb RL4,[r7+#0x15]
0bb090  movb [r7+#0x11],RL4
0bb094  jmpr cc_UC,0x0bb0b0
0bb096  LAB_0bb096: cmp r7,#0xcc6c
0bb09a  jmpr cc_NE,0x0bb0a4
0bb09c  movb RL4,#0xff
0bb0a0  movb [r7+#0x11],RL4
0bb0a4  LAB_0bb0a4: cmp r7,#0xcd82
0bb0a8  jmpr cc_NE,0x0bb0b0
0bb0aa  movb RL4,#0x0
0bb0ac  movb [r7+#0x11],RL4
0bb0b0  LAB_0bb0b0: cmp r6,#0xcb7e
0bb0b4  jmpr cc_NE,0x0bb12a
0bb0b6  bfldh 0xff56,#0xf,#0x0
0bb0ba  bfldl 0xff8c,#0x0,#0xff
0bb0be  movb RL4,#0x1
0bb0c0  movb 0xf5aa,RL4
0bb0c4  movb 0xf5ab,0xff1c
0bb0c8  mov r4,0xcbce
0bb0cc  mov 0xfb6c,r4
0bb0d0  mov r5,0xcb6c
0bb0d4  cmp r5,#0x5
0bb0d6  jmpr cc_C,0x0bb120
0bb0d8  mov r4,#0xb8d8
0bb0dc  mov r5,#0x5
0bb0de  mov r10,0xcb6c
0bb0e2  mov r11,#0x0
0bb0e4  calls 0x0df60a
0bb0e8  mov 0xfb70,r4
0bb0ec  movbz r4,0xcc7d
0bb0f0  shl r4,#0x8
0bb0f2  cmp r4,#0xff00
0bb0f6  jmpr cc_NE,0x0bb102
0bb0f8  mov r4,#0xff00
0bb0fc  mov 0xfb6e,r4
0bb100  jmpr cc_UC,0x0bb120
0bb102  LAB_0bb102: mov r4,0xfb70
0bb106  movbz r2,0xcc7d
0bb10a  shl r2,#0x8
0bb10c  mulu r4,r2
0bb10e  mov r5,0xfe0c
0bb112  mov r4,0xfe0e
0bb116  mov r4,r5
0bb118  mov r5,0xff1c
0bb11c  mov 0xfb6e,r4
0bb120  LAB_0bb120: movb RL4,#0x1
0bb122  movb 0xf5ac,RL4
0bb126  bfldl 0xff8c,#0xc9,#0xff
0bb12a  LAB_0bb12a: cmp r6,#0xcc94
0bb12e  jmpr cc_NE,0x0bb1a4
0bb130  bfldh 0xff56,#0xf0,#0x0
0bb134  bfldl 0xff8e,#0x0,#0xff
0bb138  movb RL4,#0x1
0bb13a  movb 0xf5af,RL4
0bb13e  movb 0xf5b0,0xff1c
0bb142  mov r4,0xcce4
0bb146  mov 0xfb82,r4
0bb14a  mov r5,0xcb6c
0bb14e  cmp r5,#0x5
0bb150  jmpr cc_C,0x0bb19a
0bb152  mov r4,#0xb8d8
0bb156  mov r5,#0x5
0bb158  mov r10,0xcb6c
0bb15c  mov r11,#0x0
0bb15e  calls 0x0df60a
0bb162  mov 0xfb86,r4
0bb166  movbz r4,0xcd93
0bb16a  shl r4,#0x8
0bb16c  cmp r4,#0xff00
0bb170  jmpr cc_NE,0x0bb17c
0bb172  mov r4,#0xff00
0bb176  mov 0xfb84,r4
0bb17a  jmpr cc_UC,0x0bb19a
0bb17c  LAB_0bb17c: mov r4,0xfb86
0bb180  movbz r2,0xcd93
0bb184  shl r2,#0x8
0bb186  mulu r4,r2
0bb188  mov r5,0xfe0c
0bb18c  mov r4,0xfe0e
0bb190  mov r4,r5
0bb192  mov r5,0xff1c
0bb196  mov 0xfb84,r4
0bb19a  LAB_0bb19a: movb RL4,#0x1
0bb19c  movb 0xf5b1,RL4
0bb1a0  bfldl 0xff8e,#0xc8,#0xff
0bb1a4  LAB_0bb1a4: movb RL4,0xcb5a
0bb1a8  movb [r6+#0x66],RL4
0bb1ac  movb RL4,[r6+#0xec]
0bb1b0  movb [r6+#0xa1],RL4
0bb1b4  mov r6,[r0+]
0bb1b6  mov r7,[r0+]
0bb1b8  mov r8,[r0+]
0bb1ba  mov r9,[r0+]
0bb1bc  add r0,#0x2
0bb1be  rets
*/
