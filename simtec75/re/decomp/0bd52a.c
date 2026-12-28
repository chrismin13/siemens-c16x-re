// cam_pos_ctrl @ 0bd52a  (4264 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* tasks 0x7C/0x7D closed-loop controller with Smith predictor (+0x62 + 12-slot delay ring
   +0x70..+0x7b indexed by 0aa748 dead-time maps via 0x753=10 ms), 8x8 u16 feedforward/inv-slew maps
   (7D300..7D480 via 0a3296/0a4a12/0a4504), 8x6 duty-step maps (7725A..773AA) * oil factor
   (75C6A/C70), park-seat check (7723A/4A, 7075C) */

void cam_pos_ctrl(ushort param_1)

{
  ushort *puVar1;
  byte *pbVar2;
  ushort *puVar3;
  short *psVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  short sVar8;
  undefined1 uVar9;
  byte bVar10;
  undefined1 uVar11;
  undefined2 uVar12;
  ushort uVar13;
  short sVar14;
  ushort uVar15;
  short sVar16;
  
  sVar8 = v_cam_struct_ptr;
  sVar7 = v_cam_param_ptr;
  if (*(char *)((uint3)(v_cam_struct_ptr + 0x7cU & 0x3fff) + 0x70000) == '\0') {
    if ((v_cam_ctrl_state == 2) && (v_rpm32 <= c_cam_ctrl_rpm_max)) {
      *(undefined1 *)((uint3)(v_cam_struct_ptr + 0x7cU & 0x3fff) + 0x70000) = 1;
      *(undefined1 *)((uint3)(sVar8 + 0x6eU & 0x3fff) + 0x70000) = 1;
      sVar14 = (ushort)*(byte *)((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff)
                                + 0x70000) << 8;
      *(short *)((uint3)(sVar8 + 0x62U & 0x3fff) + 0x70000) = sVar14;
      *(short *)((uint3)(sVar8 + 0x60U & 0x3fff) + 0x70000) = sVar14;
      *(undefined1 *)((uint3)(sVar8 + 0x6fU & 0x3fff) + 0x70000) =
           *(undefined1 *)
            ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
      uVar13 = 0;
      do {
        *(undefined1 *)((uint3)(sVar8 + 0x70 + uVar13 & 0x3fff) + 0x70000) =
             *(undefined1 *)
              ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
        uVar13 = uVar13 + 1;
      } while (uVar13 < 0xc);
      if (sVar7 == -0x2afc) {
        *(undefined2 *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) = 1;
      }
      if (sVar7 == -0x29c8) {
        *(undefined2 *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) = 2;
      }
      *(undefined2 *)((uint3)(sVar8 + 0x36U & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x4cU & 0x3fff) + 0x70000) = 0x8001;
      *(undefined1 *)((uint3)(sVar8 + 0x6bU & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 100U & 0x3fff) + 0x70000) = 0;
      v_idle_cl_flags = v_idle_cl_flags | 0x2000;
      *(undefined2 *)((uint3)(sVar8 + 0x82U & 0x3fff) + 0x70000) = 0;
      if (v_oil_temp < c_cam_ctrl_oil_min) {
        *(undefined1 *)((uint3)(sVar8 + 0x80U & 0x3fff) + 0x70000) = 1;
      }
      else {
        *(undefined1 *)((uint3)(sVar8 + 0x80U & 0x3fff) + 0x70000) = 0;
      }
    }
  }
  else if ((v_cam_ctrl_state != 2) ||
          (bVar10 = lib_add_sat_u8(c_cam_ctrl_rpm_max,c_cam_ctrl_rpm_hys), bVar10 <= v_rpm32)) {
    *(undefined1 *)((uint3)(sVar8 + 0x7cU & 0x3fff) + 0x70000) = 0;
    if ((v_cam_ctrl_state == 0) ||
       ((v_cam_ctrl_state == 3 ||
        (bVar10 = lib_add_sat_u8(c_cam_ctrl_rpm_max,c_cam_ctrl_rpm_hys), bVar10 <= v_rpm32)))) {
      if (sVar7 == -0x2afc) {
        *(undefined2 *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) = 1;
      }
      if (sVar7 == -0x29c8) {
        *(undefined2 *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) = 2;
      }
      *(undefined2 *)((uint3)(sVar8 + 0x36U & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x3cU & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x3aU & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x54U & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x5cU & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x58U & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x52U & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x4aU & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x50U & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x5eU & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x30U & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x2eU & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x48U & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x34U & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x32U & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x2cU & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x2aU & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x44U & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x3eU & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0x40U & 0x3fff) + 0x70000) = 0;
      if (sVar8 == -0x2bf4) {
        __atomic(1);
        __atomic(1);
        CCM4 = CCM4 & 0xfff;
        DAT_00cddb = 0;
        DAT_00cddd = 1;
        __atomic(1);
        T5IC = 0xd5;
      }
      if (sVar8 == -0x2ac0) {
        __atomic(1);
        __atomic(1);
        CCM2 = CCM2 | 0xf0;
        DAT_00cde0 = 0;
        DAT_00cde2 = 1;
        __atomic(1);
        CC9IC = 0xd4;
      }
    }
    else if ((_v_cam_ctrl_reason == 8) || (_v_cam_ctrl_reason == 5)) {
      if (sVar7 == -0x2afc) {
        *(undefined2 *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) = 1;
      }
      if (sVar7 == -0x29c8) {
        *(undefined2 *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) = 2;
      }
      *(undefined2 *)((uint3)(sVar8 + 0x36U & 0x3fff) + 0x70000) = 0;
    }
    v_idle_cl_flags = v_idle_cl_flags & 0xdfff;
    *(undefined1 *)((uint3)(sVar8 + 0x7dU & 0x3fff) + 0x70000) = 0;
  }
  if (*(char *)((uint3)(sVar8 + 0x7cU & 0x3fff) + 0x70000) == '\0') goto LAB_0be5b0;
  if (sVar8 == -0x2bf4) {
    uVar13 = PSW;
    if (DAT_00d47a == '\0') {
      uVar15 = (PSW & 8) >> 3 ^ 1;
      uVar13 = PSW & 0xffbf | uVar15 << 6;
      if (uVar15 != 0) {
        DAT_00d474 = 1;
        DAT_00d436 = DAT_00f93a;
        DAT_00d438 = DAT_00f93c;
        uVar13 = (PSW & 8) >> 3 ^ 1;
        PSW = PSW & 0xffbf | uVar13 << 6;
        DAT_00d47a = (char)uVar13;
        goto LAB_0bd770;
      }
    }
    PSW = uVar13;
    DAT_00d474 = 0;
  }
LAB_0bd770:
  if (sVar8 == -0x2ac0) {
    uVar13 = PSW;
    if (DAT_00d5ae == '\0') {
      uVar15 = (PSW & 8) >> 3 ^ 1;
      uVar13 = PSW & 0xffbf | uVar15 << 6;
      if (uVar15 != 0) {
        DAT_00d5a8 = 1;
        DAT_00d56a = DAT_00f94c;
        DAT_00d56c = DAT_00f94e;
        uVar13 = (PSW & 8) >> 3 ^ 1;
        PSW = PSW & 0xffbf | uVar13 << 6;
        DAT_00d5ae = (char)uVar13;
        goto LAB_0bd7b6;
      }
    }
    PSW = uVar13;
    DAT_00d5a8 = 0;
  }
LAB_0bd7b6:
  sys_time32_read(sVar8 + 0x32);
  if ((*(char *)((uint3)(sVar8 + 0x68U & 0x3fff) + 0x70000) == '\0') &&
     (*(short *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) != 0)) {
    uVar13 = *(ushort *)((uint3)(sVar8 + 4U & 0x3fff) + 0x70000);
    uVar15 = *(ushort *)((uint3)(sVar8 + 0x2eU & 0x3fff) + 0x70000);
    uVar12 = lib_div_u32_u16_rnd_sat
                       (uVar13 - uVar15,
                        (*(short *)((uint3)(sVar8 + 6U & 0x3fff) + 0x70000) -
                        *(short *)((uint3)(sVar8 + 0x30U & 0x3fff) + 0x70000)) -
                        (ushort)(uVar13 < uVar15),0x75);
    uVar12 = lib_sub_s16_u16_sat_s16
                       (*(undefined2 *)((uint3)(sVar8 + 0x4eU & 0x3fff) + 0x70000),uVar12);
    uVar13 = sVar8 + 0x4c;
    *(undefined2 *)((uint3)(uVar13 & 0x3fff) + 0x70000) = uVar12;
    if (*(short *)((uint3)(uVar13 & 0x3fff) + 0x70000) < 0) {
      *(short *)((uint3)(sVar8 + 0x5eU & 0x3fff) + 0x70000) =
           -*(short *)((uint3)(uVar13 & 0x3fff) + 0x70000);
      *(undefined2 *)((uint3)(uVar13 & 0x3fff) + 0x70000) = 0;
    }
    else {
      *(undefined2 *)((uint3)(sVar8 + 0x5eU & 0x3fff) + 0x70000) = 0;
    }
    psVar4 = (short *)(sVar8 + 0x40);
    if (*(short *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000) < 1) {
      if (*(short *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000) < 0) {
        if (*psVar4 <= *(short *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000)) goto LAB_0bd8fc;
LAB_0bd8e8:
        *(short *)((uint3)(sVar8 + 0x4aU & 0x3fff) + 0x70000) =
             *(short *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000) - *psVar4;
        *(undefined2 *)((uint3)(sVar8 + 0x50U & 0x3fff) + 0x70000) = 0;
      }
      else {
LAB_0bd910:
        *(undefined2 *)((uint3)(sVar8 + 0x50U & 0x3fff) + 0x70000) =
             *(undefined2 *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000);
        *(undefined2 *)((uint3)(sVar8 + 0x4aU & 0x3fff) + 0x70000) =
             *(undefined2 *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000);
      }
    }
    else {
      if (*(short *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000) < 1) goto LAB_0bd910;
      sVar14 = *(short *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000);
      if (sVar14 != *psVar4 && *psVar4 <= sVar14) goto LAB_0bd8e8;
LAB_0bd8fc:
      *(short *)((uint3)(sVar8 + 0x50U & 0x3fff) + 0x70000) =
           *(short *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000) -
           *(short *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000);
      *(undefined2 *)((uint3)(sVar8 + 0x4aU & 0x3fff) + 0x70000) = 0;
    }
    if (*(short *)((uint3)(sVar8 + 0x50U & 0x3fff) + 0x70000) < 0) {
      uVar13 = -*(short *)((uint3)(sVar8 + 0x50U & 0x3fff) + 0x70000);
    }
    else {
      uVar13 = *(ushort *)((uint3)(sVar8 + 0x50U & 0x3fff) + 0x70000);
    }
    puVar3 = (ushort *)(sVar8 + 0x5e);
    if (uVar13 == *puVar3 || uVar13 < *puVar3) {
      *(ushort *)((uint3)(sVar8 + 0x60U & 0x3fff) + 0x70000) =
           (ushort)*(byte *)((uint3)(sVar8 + 0x6fU & 0x3fff) + 0x70000) << 8;
      if (*(short *)((uint3)(sVar8 + 0x50U & 0x3fff) + 0x70000) < 0) {
        sVar14 = -*(short *)((uint3)(sVar8 + 0x50U & 0x3fff) + 0x70000);
      }
      else {
        sVar14 = *(short *)((uint3)(sVar8 + 0x50U & 0x3fff) + 0x70000);
      }
      psVar4 = (short *)(sVar8 + 0x4a);
      if (*(short *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000) == 0) {
        *(undefined2 *)((uint3)(sVar8 + 0x48U & 0x3fff) + 0x70000) = 0;
      }
      else if (*(short *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000) < 1) {
        sVar14 = lib_sub_sat_u16(-*psVar4,*puVar3 - sVar14);
        *(short *)((uint3)(sVar8 + 0x48U & 0x3fff) + 0x70000) = -sVar14;
      }
      else {
        uVar12 = lib_sub_sat_u16(*psVar4,*puVar3 - sVar14);
        *(undefined2 *)((uint3)(sVar8 + 0x48U & 0x3fff) + 0x70000) = uVar12;
      }
    }
    else {
      if (*(short *)((uint3)(sVar8 + 0x50U & 0x3fff) + 0x70000) < 1) {
        if (sVar7 == -0x2afc) {
          uVar12 = lib_div_shl16_rnd_sat
                             (*(ushort *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) >> 2,
                              *(undefined2 *)((uint3)(sVar8 + 0x56U & 0x3fff) + 0x70000));
          uVar12 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar8 + 0x60U & 0x3fff) + 0x70000),uVar12
                                  );
          *(undefined2 *)((uint3)(sVar8 + 0x60U & 0x3fff) + 0x70000) = uVar12;
          if (*(byte *)((uint3)(sVar8 + 0x61U & 0x3fff) + 0x70000) < *(byte *)(sVar8 + 0x6f)) {
            *(ushort *)((uint3)(sVar8 + 0x60U & 0x3fff) + 0x70000) =
                 (ushort)*(byte *)((uint3)((ushort)(sVar8 + 0x6f) & 0x3fff) + 0x70000) << 8;
          }
        }
        if (sVar7 == -0x29c8) {
          uVar12 = lib_div_shl16_rnd_sat
                             (*(ushort *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) >> 2,
                              *(undefined2 *)((uint3)(sVar8 + 0x56U & 0x3fff) + 0x70000));
          uVar12 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar8 + 0x60U & 0x3fff) + 0x70000),uVar12
                                  );
          *(undefined2 *)((uint3)(sVar8 + 0x60U & 0x3fff) + 0x70000) = uVar12;
          if (*(byte *)((uint3)(sVar8 + 0x6fU & 0x3fff) + 0x70000) <
              *(byte *)((uint3)(sVar8 + 0x61U & 0x3fff) + 0x70000)) {
LAB_0bda26:
            *(ushort *)((uint3)(sVar8 + 0x60U & 0x3fff) + 0x70000) =
                 (ushort)*(byte *)((uint3)(sVar8 + 0x6fU & 0x3fff) + 0x70000) << 8;
          }
        }
      }
      else {
        if (sVar7 == -0x2afc) {
          uVar12 = lib_div_shl16_rnd_sat
                             (*(ushort *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) >> 2,
                              *(undefined2 *)((uint3)(sVar8 + 0x56U & 0x3fff) + 0x70000));
          uVar12 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar8 + 0x60U & 0x3fff) + 0x70000),uVar12
                                  );
          *(undefined2 *)((uint3)(sVar8 + 0x60U & 0x3fff) + 0x70000) = uVar12;
          bVar10 = *(byte *)((uint3)(sVar8 + 0x61U & 0x3fff) + 0x70000);
          pbVar2 = (byte *)(sVar8 + 0x6f);
          if (bVar10 != *pbVar2 && *pbVar2 <= bVar10) {
            *(ushort *)((uint3)(sVar8 + 0x60U & 0x3fff) + 0x70000) =
                 (ushort)*(byte *)((uint3)((ushort)(sVar8 + 0x6f) & 0x3fff) + 0x70000) << 8;
          }
        }
        if (sVar7 == -0x29c8) {
          uVar12 = lib_div_shl16_rnd_sat
                             (*(ushort *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) >> 2,
                              *(undefined2 *)((uint3)(sVar8 + 0x56U & 0x3fff) + 0x70000));
          uVar12 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar8 + 0x60U & 0x3fff) + 0x70000),uVar12
                                  );
          *(undefined2 *)((uint3)(sVar8 + 0x60U & 0x3fff) + 0x70000) = uVar12;
          if (*(byte *)((uint3)(sVar8 + 0x61U & 0x3fff) + 0x70000) <
              *(byte *)((uint3)(sVar8 + 0x6fU & 0x3fff) + 0x70000)) goto LAB_0bda26;
        }
      }
      *(undefined2 *)((uint3)(sVar8 + 0x48U & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)(sVar8 + 0x4aU & 0x3fff) + 0x70000);
    }
  }
  else {
    if (*(char *)((uint3)(sVar8 + 0x68U & 0x3fff) + 0x70000) == '\0') {
      *(undefined2 *)((uint3)(sVar8 + 0x48U & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000);
    }
    else {
      uVar13 = *(ushort *)((uint3)(sVar8 + 0x2aU & 0x3fff) + 0x70000);
      uVar15 = *(ushort *)((uint3)(sVar8 + 0x2eU & 0x3fff) + 0x70000);
      uVar12 = lib_div_u32_u16_rnd_sat
                         (uVar13 - uVar15,
                          (*(short *)((uint3)(sVar8 + 0x2cU & 0x3fff) + 0x70000) -
                          *(short *)((uint3)(sVar8 + 0x30U & 0x3fff) + 0x70000)) -
                          (ushort)(uVar13 < uVar15),0x75);
      sVar14 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar8 + 0x4eU & 0x3fff) + 0x70000),uVar12);
      *(short *)((uint3)(sVar8 + 0x4cU & 0x3fff) + 0x70000) = -sVar14;
      *(undefined2 *)((uint3)(sVar8 + 0x48U & 0x3fff) + 0x70000) = 0;
    }
    uVar13 = *(ushort *)((uint3)(sVar8 + 0x32U & 0x3fff) + 0x70000);
    uVar15 = *(ushort *)((uint3)(sVar8 + 0x2aU & 0x3fff) + 0x70000);
    uVar12 = lib_div_u32_u16_rnd_sat
                       (uVar13 - uVar15,
                        (*(short *)((uint3)(sVar8 + 0x34U & 0x3fff) + 0x70000) -
                        *(short *)((uint3)(sVar8 + 0x2cU & 0x3fff) + 0x70000)) -
                        (ushort)(uVar13 < uVar15),0x75);
    uVar12 = lib_sub_s16_u16_sat_s16
                       (*(undefined2 *)((uint3)(sVar8 + 0x4cU & 0x3fff) + 0x70000),uVar12);
    *(undefined2 *)((uint3)(sVar8 + 0x4cU & 0x3fff) + 0x70000) = uVar12;
    uVar12 = *(undefined2 *)((uint3)(sVar8 + 0x32U & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)(sVar8 + 0x2cU & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(sVar8 + 0x34U & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)(sVar8 + 0x2aU & 0x3fff) + 0x70000) = uVar12;
    *(ushort *)((uint3)(sVar8 + 0x60U & 0x3fff) + 0x70000) =
         (ushort)*(byte *)((uint3)(sVar8 + 0x6fU & 0x3fff) + 0x70000) << 8;
  }
  if (*(byte *)((uint3)(sVar8 + 0x6bU & 0x3fff) + 0x70000) < 0xb) {
    *(char *)((uint3)(sVar8 + 0x6bU & 0x3fff) + 0x70000) =
         *(char *)((uint3)(sVar8 + 0x6bU & 0x3fff) + 0x70000) + '\x01';
  }
  else {
    *(undefined1 *)((uint3)(sVar8 + 0x6bU & 0x3fff) + 0x70000) = 0;
  }
  *(undefined1 *)
   ((uint3)(sVar8 + 0x70 + (ushort)*(byte *)((uint3)(sVar8 + 0x6bU & 0x3fff) + 0x70000) & 0x3fff) +
   0x70000) = *(undefined1 *)((uint3)(sVar8 + 0x61U & 0x3fff) + 0x70000);
  *(undefined1 *)((uint3)(sVar8 + 0x6fU & 0x3fff) + 0x70000) =
       *(undefined1 *)((uint3)(sVar7 + 4U & 0x3fff) + 0x70000);
  if (sVar7 == -0x2afc) {
    uVar12 = lib_sub_u16_sat_s16(uRam071508,
                                 *(undefined1 *)((uint3)(sVar8 + 0x61U & 0x3fff) + 0x70000));
    uVar12 = lib_clamp_s16(uVar12,0xff60,0xa0);
    *(undefined2 *)((uint3)(sVar8 + 0x3aU & 0x3fff) + 0x70000) = uVar12;
  }
  if (sVar7 == -0x29c8) {
    uVar12 = lib_sub_u16_sat_s16(*(undefined1 *)((uint3)(sVar8 + 0x61U & 0x3fff) + 0x70000),
                                 uRam07163c);
    uVar12 = lib_clamp_s16(uVar12,0xff60,0xa0);
    *(undefined2 *)((uint3)(sVar8 + 0x3aU & 0x3fff) + 0x70000) = uVar12;
  }
  uVar13 = sVar8 + 0x3a;
  if (*(short *)((uint3)(uVar13 & 0x3fff) + 0x70000) == 0) {
    *(undefined2 *)((uint3)(sVar8 + 0x40U & 0x3fff) + 0x70000) = 0;
  }
  else {
    lib_axis_set_a_u8(0x1b0,0x1d,v_rpm32);
    lib_axis_set_b_u8(0x1b9,0x1d,v_oil_temp);
    if (*(short *)((uint3)(uVar13 & 0x3fff) + 0x70000) < 1) {
      *(undefined1 *)((uint3)(sVar8 + 0x6cU & 0x3fff) + 0x70000) = 1;
      uVar12 = lib_split2d_u16(*(undefined2 *)((uint3)(param_1 + 0x22 & 0x3fff) + 0x70000),
                               *(undefined2 *)((uint3)(param_1 + 0x24 & 0x3fff) + 0x70000));
      *(undefined2 *)((uint3)(sVar8 + 0x56U & 0x3fff) + 0x70000) = uVar12;
    }
    else {
      *(undefined1 *)((uint3)(sVar8 + 0x6cU & 0x3fff) + 0x70000) = 0;
      uVar12 = lib_split2d_u16(*(undefined2 *)((uint3)(param_1 + 0x1e & 0x3fff) + 0x70000),
                               *(undefined2 *)((uint3)(param_1 + 0x20 & 0x3fff) + 0x70000));
      *(undefined2 *)((uint3)(sVar8 + 0x56U & 0x3fff) + 0x70000) = uVar12;
    }
    uVar12 = lib_muldiv_s16_u16_u16_trunc_sat
                       (*(short *)((uint3)(uVar13 & 0x3fff) + 0x70000) << 6,
                        *(undefined2 *)((uint3)(sVar8 + 0x56U & 0x3fff) + 0x70000),0x1000);
    *(undefined2 *)((uint3)(sVar8 + 0x40U & 0x3fff) + 0x70000) = uVar12;
  }
  if (*(char *)((uint3)(sVar8 + 0x6cU & 0x3fff) + 0x70000) == '\0') {
    if (*(byte *)((uint3)(sVar7 + 0x13U & 0x3fff) + 0x70000) < 0x32) {
      uVar11 = *(undefined1 *)((uint3)(sVar7 + 0x13U & 0x3fff) + 0x70000);
    }
    else {
      uVar11 = 0x32;
    }
    *(undefined1 *)((uint3)(sVar8 + 0x6dU & 0x3fff) + 0x70000) = uVar11;
  }
  else {
    if (*(byte *)((uint3)(sVar7 + 0x12U & 0x3fff) + 0x70000) < 0x32) {
      uVar11 = *(undefined1 *)((uint3)(sVar7 + 0x12U & 0x3fff) + 0x70000);
    }
    else {
      uVar11 = 0x32;
    }
    *(undefined1 *)((uint3)(sVar8 + 0x6dU & 0x3fff) + 0x70000) = uVar11;
  }
  uVar13 = *(ushort *)((uint3)(sVar8 + 4U & 0x3fff) + 0x70000);
  uVar15 = *(ushort *)((uint3)(sVar8 + 0x26U & 0x3fff) + 0x70000);
  uVar5 = uVar13 - uVar15;
  uVar12 = lib_div_u32_u16_rnd_sat
                     (uVar5 * 0x100,
                      ((*(short *)((uint3)(sVar8 + 6U & 0x3fff) + 0x70000) -
                       *(short *)((uint3)(sVar8 + 0x28U & 0x3fff) + 0x70000)) -
                      (ushort)(uVar13 < uVar15)) * 0x100 | uVar5 >> 8,0x753);
  uVar13 = lib_div_u32_u16_rnd_sat
                     ((ushort)*(byte *)((uint3)(sVar8 + 0x6dU & 0x3fff) + 0x70000) << 8,0,uVar12);
  if (0xb < uVar13) {
    uVar13 = 0xb;
  }
  if (*(byte *)((uint3)(sVar8 + 0x6bU & 0x3fff) + 0x70000) < (byte)uVar13) {
    uVar13 = ((ushort)*(byte *)((uint3)(sVar8 + 0x6bU & 0x3fff) + 0x70000) - (uVar13 & 0xff)) + 0xc;
  }
  else {
    uVar13 = (ushort)*(byte *)((uint3)(sVar8 + 0x6bU & 0x3fff) + 0x70000) - (uVar13 & 0xff);
  }
  uVar6 = (ushort)*(byte *)((uint3)(sVar8 + 0x70 + (uVar13 & 0xff) & 0x3fff) + 0x70000);
  uVar13 = *(ushort *)((uint3)(sVar8 + 4U & 0x3fff) + 0x70000);
  uVar15 = *(ushort *)((uint3)(sVar8 + 0x26U & 0x3fff) + 0x70000);
  uVar5 = (*(short *)((uint3)(sVar8 + 6U & 0x3fff) + 0x70000) -
          *(short *)((uint3)(sVar8 + 0x28U & 0x3fff) + 0x70000)) - (ushort)(uVar13 < uVar15);
  uVar12 = lib_div_u32_u16_rnd_sat(uVar13 - uVar15 >> 2 | uVar5 * 0x4000,uVar5 >> 2,0x75);
  uVar12 = lib_div_shl16_rnd_sat(uVar12,*(undefined2 *)((uint3)(sVar8 + 0x56U & 0x3fff) + 0x70000));
  psVar4 = (short *)(sVar8 + 100);
  *(undefined2 *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000) = uVar12;
  if (uVar6 < *(byte *)((uint3)(sVar8 + 99U & 0x3fff) + 0x70000)) {
    if (*(byte *)((uint3)(sVar8 + 99U & 0x3fff) + 0x70000) - uVar6 <=
        (ushort)*(byte *)((uint3)(sVar8 + 0x65U & 0x3fff) + 0x70000)) goto LAB_0bdcec;
    *(short *)((uint3)(sVar8 + 0x62U & 0x3fff) + 0x70000) =
         *(short *)((uint3)(sVar8 + 0x62U & 0x3fff) + 0x70000) - *psVar4;
  }
  else if ((ushort)*(byte *)((uint3)(sVar8 + 0x65U & 0x3fff) + 0x70000) <
           uVar6 - *(byte *)((uint3)(sVar8 + 99U & 0x3fff) + 0x70000)) {
    *(short *)((uint3)(sVar8 + 0x62U & 0x3fff) + 0x70000) =
         *(short *)((uint3)(sVar8 + 0x62U & 0x3fff) + 0x70000) + *psVar4;
  }
  else {
LAB_0bdcec:
    *(ushort *)((uint3)(sVar8 + 0x62U & 0x3fff) + 0x70000) = uVar6 << 8;
  }
  uVar13 = sVar8 + 0x69;
  if (*(char *)((uint3)(uVar13 & 0x3fff) + 0x70000) == '\0') {
    *(undefined1 *)((uint3)(uVar13 & 0x3fff) + 0x70000) = 1;
  }
  else {
    *(undefined1 *)((uint3)(uVar13 & 0x3fff) + 0x70000) = 0;
  }
  if (sVar7 == -0x2afc) {
    if (*(char *)((uint3)(sVar8 + 0x80U & 0x3fff) + 0x70000) == '\0') {
      uVar12 = lib_sub_u16_sat_s16(*(undefined1 *)((uint3)(sVar8 + 0x12U & 0x3fff) + 0x70000),
                                   *(undefined1 *)((uint3)(sVar8 + 99U & 0x3fff) + 0x70000));
      uVar12 = lib_clamp_s16(uVar12,0xff60,0xa0);
      *(undefined2 *)((uint3)(sVar8 + 0x42U & 0x3fff) + 0x70000) = uVar12;
    }
    else {
      uVar12 = lib_sub_u16_sat_s16(*(undefined1 *)((uint3)(sVar8 + 0x12U & 0x3fff) + 0x70000),
                                   uRam071508);
      uVar12 = lib_clamp_s16(uVar12,0xff60,0xa0);
      *(undefined2 *)((uint3)(sVar8 + 0x42U & 0x3fff) + 0x70000) = uVar12;
    }
    uVar12 = lib_sub_u16_sat_s16(*(undefined1 *)((uint3)(sVar8 + 0x12U & 0x3fff) + 0x70000),
                                 uRam071508);
    uVar12 = lib_clamp_s16(uVar12,0xff60,0xa0);
    *(undefined2 *)((uint3)(sVar8 + 0x3cU & 0x3fff) + 0x70000) = uVar12;
  }
  if (sVar7 == -0x29c8) {
    if (*(char *)((uint3)(sVar8 + 0x80U & 0x3fff) + 0x70000) == '\0') {
      uVar12 = lib_sub_u16_sat_s16(*(undefined1 *)((uint3)(sVar8 + 99U & 0x3fff) + 0x70000),
                                   *(undefined1 *)((uint3)(sVar8 + 0x12U & 0x3fff) + 0x70000));
      uVar12 = lib_clamp_s16(uVar12,0xff60,0xa0);
      *(undefined2 *)((uint3)(sVar8 + 0x42U & 0x3fff) + 0x70000) = uVar12;
    }
    else {
      uVar12 = lib_sub_u16_sat_s16(uRam07163c,
                                   *(undefined1 *)((uint3)(sVar8 + 0x12U & 0x3fff) + 0x70000));
      uVar12 = lib_clamp_s16(uVar12,0xff60,0xa0);
      *(undefined2 *)((uint3)(sVar8 + 0x42U & 0x3fff) + 0x70000) = uVar12;
    }
    uVar12 = lib_sub_u16_sat_s16(uRam07163c,
                                 *(undefined1 *)((uint3)(sVar8 + 0x12U & 0x3fff) + 0x70000));
    uVar12 = lib_clamp_s16(uVar12,0xff60,0xa0);
    *(undefined2 *)((uint3)(sVar8 + 0x3cU & 0x3fff) + 0x70000) = uVar12;
  }
  uVar13 = sVar8 + 0x80;
  if (*(char *)((uint3)(uVar13 & 0x3fff) + 0x70000) == '\0') {
    if ((*(char *)((uint3)(sVar8 + 0x85U & 0x3fff) + 0x70000) == '\0') &&
       (*(char *)((uint3)(sVar8 + 0xe6U & 0x3fff) + 0x70000) != '\0')) {
      *(undefined1 *)((uint3)(uVar13 & 0x3fff) + 0x70000) = 1;
    }
  }
  else {
    if (sVar7 == -0x2afc) {
      uVar12 = lib_clamp_s16((*(short *)((uint3)(sVar8 + 0x82U & 0x3fff) + 0x70000) +
                             (ushort)*(byte *)((uint3)(sVar8 + 0x12U & 0x3fff) + 0x70000)) -
                             (ushort)*(byte *)((uint3)(sVar8 + 0x84U & 0x3fff) + 0x70000),0xff60,
                             0xa0);
      *(undefined2 *)((uint3)(sVar8 + 0x82U & 0x3fff) + 0x70000) = uVar12;
      if (((c_cam_ctrl_oil_min < v_oil_temp) ||
          (*(short *)((uint3)(sVar8 + 0x82U & 0x3fff) + 0x70000) <
           (short)-(ushort)*(byte *)((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) &
                                            0x3fff) + 0x70000))) ||
         ((short)(ushort)*(byte *)((uint3)(sVar8 + 0x12U & 0x3fff) + 0x70000) <
          (short)((ushort)*(byte *)((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) &
                                           0x3fff) + 0x70000) -
                 (ushort)*(byte *)((uint3)(*(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) &
                                          0x3fff) + 0x70000)))) {
        *(undefined1 *)((uint3)(uVar13 & 0x3fff) + 0x70000) = 0;
        *(undefined2 *)((uint3)(sVar8 + 0x82U & 0x3fff) + 0x70000) = 0;
      }
    }
    if (sVar7 == -0x29c8) {
      uVar12 = lib_clamp_s16((*(short *)((uint3)(sVar8 + 0x82U & 0x3fff) + 0x70000) +
                             (ushort)*(byte *)((uint3)(sVar8 + 0x84U & 0x3fff) + 0x70000)) -
                             (ushort)*(byte *)((uint3)(sVar8 + 0x12U & 0x3fff) + 0x70000),0xff60,
                             0xa0);
      *(undefined2 *)((uint3)(sVar8 + 0x82U & 0x3fff) + 0x70000) = uVar12;
      if (((c_cam_ctrl_oil_min < v_oil_temp) ||
          ((short)(ushort)*(byte *)((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) &
                                           0x3fff) + 0x70000) <
           *(short *)((uint3)(sVar8 + 0x82U & 0x3fff) + 0x70000))) ||
         ((short)(ushort)*(byte *)((uint3)(sVar8 + 0x12U & 0x3fff) + 0x70000) <
          (short)((ushort)*(byte *)((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) &
                                           0x3fff) + 0x70000) -
                 (ushort)*(byte *)((uint3)(*(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) &
                                          0x3fff) + 0x70000)))) {
        *(undefined1 *)((uint3)(uVar13 & 0x3fff) + 0x70000) = 0;
        *(undefined2 *)((uint3)(sVar8 + 0x82U & 0x3fff) + 0x70000) = 0;
      }
    }
  }
  *(undefined1 *)((uint3)(sVar8 + 0x85U & 0x3fff) + 0x70000) =
       *(undefined1 *)((uint3)(sVar8 + 0xe6U & 0x3fff) + 0x70000);
  psVar4 = (short *)(sVar8 + 0x42);
  if ((*(short *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000) == 0) ||
     (bVar10 = lib_sub_sat_u8(*(undefined1 *)
                               ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff) +
                               0x70000),
                              *(undefined1 *)
                               ((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) &
                                       0x3fff) + 0x70000)),
     bVar10 < *(byte *)((uint3)(sVar7 + 4U & 0x3fff) + 0x70000))) {
    *(undefined2 *)((uint3)(sVar8 + 0x44U & 0x3fff) + 0x70000) = 0;
    *(undefined2 *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000) = 0;
  }
  else if (*(char *)((uint3)(uVar13 & 0x3fff) + 0x70000) == '\0') {
    lib_axis_set_a_u8(0x1c2,0x1d,v_oil_temp);
    sVar14 = lib_split1d_u8(*(undefined2 *)((uint3)(param_1 + 0x16 & 0x3fff) + 0x70000),
                            *(undefined2 *)((uint3)(param_1 + 0x18 & 0x3fff) + 0x70000));
    sVar14 = sVar14 * 0x100 + -0x8000;
    if (*(short *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000) < 0) {
      sVar16 = -*(short *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000);
    }
    else {
      sVar16 = *(short *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000);
    }
    lib_axis_set_a_u8(0x1dc,0x1d,sVar16);
    lib_axis_set_b_u8(0x1e5,0x1d,v_rpm32);
    if (*psVar4 < 0) {
      uVar11 = lib_split2d_u8(*(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0x70000),
                              *(undefined2 *)((uint3)(param_1 + 0xc & 0x3fff) + 0x70000));
      uVar9 = lib_split2d_u8(*(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000),
                             *(undefined2 *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000));
      uVar12 = lib_sub_sat_s16(uVar9,uVar11);
      sVar14 = lib_muldiv_s16_trunc_sat(uVar12,sVar14,0x2000);
      uVar13 = lib_split2d_u8(*(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0x70000),
                              *(undefined2 *)((uint3)(param_1 + 0xc & 0x3fff) + 0x70000));
      *(ushort *)((uint3)(sVar8 + 0x44U & 0x3fff) + 0x70000) = -(sVar14 + (uVar13 & 0xff));
      if (*(short *)((uint3)(sVar8 + 0x48U & 0x3fff) + 0x70000) < 0) goto LAB_0be0a8;
    }
    else {
      uVar11 = lib_split2d_u8(*(undefined2 *)((uint3)(param_1 + 0x12 & 0x3fff) + 0x70000),
                              *(undefined2 *)((uint3)(param_1 + 0x14 & 0x3fff) + 0x70000));
      uVar9 = lib_split2d_u8(*(undefined2 *)((uint3)(param_1 + 0xe & 0x3fff) + 0x70000),
                             *(undefined2 *)((uint3)(param_1 + 0x10 & 0x3fff) + 0x70000));
      uVar12 = lib_sub_sat_s16(uVar9,uVar11);
      sVar14 = lib_muldiv_s16_trunc_sat(uVar12,sVar14,0x2000);
      uVar13 = lib_split2d_u8(*(undefined2 *)((uint3)(param_1 + 0x12 & 0x3fff) + 0x70000),
                              *(undefined2 *)((uint3)(param_1 + 0x14 & 0x3fff) + 0x70000));
      *(ushort *)((uint3)(sVar8 + 0x44U & 0x3fff) + 0x70000) = sVar14 + (uVar13 & 0xff);
      if (0 < *(short *)((uint3)(sVar8 + 0x48U & 0x3fff) + 0x70000)) {
LAB_0be0a8:
        uVar12 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar8 + 0x48U & 0x3fff) + 0x70000),
                                 *(undefined2 *)((uint3)(sVar8 + 0x44U & 0x3fff) + 0x70000));
        *(undefined2 *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000) = uVar12;
        goto LAB_0be0ce;
      }
    }
    *(undefined2 *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(sVar8 + 0x44U & 0x3fff) + 0x70000);
  }
  else if (*(short *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000) < 0) {
    *(undefined2 *)((uint3)(sVar8 + 0x44U & 0x3fff) + 0x70000) = 0xff01;
    if (*(short *)((uint3)(sVar8 + 0x48U & 0x3fff) + 0x70000) < 0) {
      uVar12 = lib_sub_sat_s16(*(undefined2 *)(sVar8 + 0x48U),0xff);
      *(undefined2 *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000) = uVar12;
    }
    else {
      *(undefined2 *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000) = 0xff01;
    }
  }
  else {
    *(undefined2 *)((uint3)(sVar8 + 0x44U & 0x3fff) + 0x70000) = 0xff;
    if (*(short *)((uint3)(sVar8 + 0x48U & 0x3fff) + 0x70000) < 1) {
      *(undefined2 *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000) = 0xff;
    }
    else {
      uVar12 = lib_add_sat_s16(*(undefined2 *)(sVar8 + 0x48U),0xff);
      *(undefined2 *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000) = uVar12;
    }
  }
LAB_0be0ce:
  uVar12 = lib_sub_sat_s16(*(undefined2 *)((uint3)(sVar8 + 0x40U & 0x3fff) + 0x70000),
                           *(undefined2 *)((uint3)(sVar8 + 0x46U & 0x3fff) + 0x70000));
  uVar13 = sVar8 + 0x52;
  *(undefined2 *)((uint3)(uVar13 & 0x3fff) + 0x70000) = uVar12;
  if ((((*(char *)((uint3)(sVar8 + 0x68U & 0x3fff) + 0x70000) == '\0') &&
       (*(short *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) != 0)) &&
      ((-1 < *(short *)((uint3)(uVar13 & 0x3fff) + 0x70000) ||
       (*(char *)((uint3)(sVar8 + 0x67U & 0x3fff) + 0x70000) == '\0')))) &&
     ((*(short *)((uint3)(uVar13 & 0x3fff) + 0x70000) < 0 ||
      (*(char *)((uint3)(sVar8 + 0x67U & 0x3fff) + 0x70000) != '\0')))) {
    uVar15 = *(ushort *)((uint3)(sVar8 + 0x32U & 0x3fff) + 0x70000);
    uVar5 = *(ushort *)((uint3)(sVar8 + 4U & 0x3fff) + 0x70000);
    uVar12 = lib_div_u32_u16_rnd_sat
                       (uVar15 - uVar5,
                        (*(short *)((uint3)(sVar8 + 0x34U & 0x3fff) + 0x70000) -
                        *(short *)((uint3)(sVar8 + 6U & 0x3fff) + 0x70000)) -
                        (ushort)(uVar15 < uVar5),0x75);
    *(undefined2 *)((uint3)(sVar8 + 0x58U & 0x3fff) + 0x70000) = uVar12;
    uVar12 = lib_sub_u16_s16_sat_u16
                       (*(undefined2 *)(sVar8 + 0x58U),
                        *(undefined2 *)((uint3)(sVar8 + 0x4cU & 0x3fff) + 0x70000));
    if (*(short *)((uint3)(uVar13 & 0x3fff) + 0x70000) < 0) {
      sVar14 = -*(short *)((uint3)(uVar13 & 0x3fff) + 0x70000);
    }
    else {
      sVar14 = *(short *)((uint3)(uVar13 & 0x3fff) + 0x70000);
    }
    uVar12 = lib_sub_sat_u16(sVar14,uVar12);
    *(undefined2 *)((uint3)(sVar8 + 0x5cU & 0x3fff) + 0x70000) = uVar12;
  }
  else {
    if (*(short *)((uint3)(uVar13 & 0x3fff) + 0x70000) < 0) {
      sVar14 = -*(short *)((uint3)(uVar13 & 0x3fff) + 0x70000);
    }
    else {
      sVar14 = *(short *)((uint3)(uVar13 & 0x3fff) + 0x70000);
    }
    *(short *)((uint3)(sVar8 + 0x5cU & 0x3fff) + 0x70000) = sVar14;
    *(undefined2 *)((uint3)(sVar8 + 0x58U & 0x3fff) + 0x70000) = 0;
  }
  lib_axis_set_a_u8(0x188,0x1d,v_rpm32);
  lib_axis_set_b_u8(0x1c9,0x1d,v_oil_temp);
  if ((*(short *)((uint3)((ushort)(sVar8 + 0x5c) & 0x3fff) + 0x70000) == 0) ||
     ((uVar15 = lib_split2d_u8(*(undefined2 *)((uint3)(param_1 + 0x26 & 0x3fff) + 0x70000),
                               *(undefined2 *)((uint3)(param_1 + 0x28 & 0x3fff) + 0x70000)),
      puVar1 = (ushort *)(sVar8 + 0x5c), (uVar15 & 0xff) != *puVar1 && *puVar1 <= (uVar15 & 0xff) &&
      ((((*(short *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) == 0 ||
         (*(char *)((uint3)(sVar8 + 0x68U & 0x3fff) + 0x70000) != '\0')) ||
        ((*(short *)((uint3)(uVar13 & 0x3fff) + 0x70000) < 0 &&
         (*(char *)((uint3)(sVar8 + 0x67U & 0x3fff) + 0x70000) != '\0')))) ||
       ((-1 < *(short *)((uint3)(uVar13 & 0x3fff) + 0x70000) &&
        (*(char *)((uint3)(sVar8 + 0x67U & 0x3fff) + 0x70000) == '\0')))))))) {
    *(undefined2 *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) = 0;
  }
  else {
    if (*(short *)((uint3)(uVar13 & 0x3fff) + 0x70000) < 0) {
      *(undefined1 *)((uint3)(sVar8 + 0x66U & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)(sVar8 + 0x67U & 0x3fff) + 0x70000);
      *(undefined1 *)((uint3)(sVar8 + 0x67U & 0x3fff) + 0x70000) = 0;
    }
    else {
      *(bool *)((uint3)(sVar8 + 0x66U & 0x3fff) + 0x70000) =
           *(char *)((uint3)(sVar8 + 0x67U & 0x3fff) + 0x70000) == '\0';
      *(undefined1 *)((uint3)(sVar8 + 0x67U & 0x3fff) + 0x70000) = 1;
    }
    if (*(char *)((uint3)(sVar8 + 0x66U & 0x3fff) + 0x70000) == '\0') {
      psVar4 = (short *)(sVar8 + 0x4c);
      if (*(short *)((uint3)((ushort)psVar4 & 0x3fff) + 0x70000) < 0) {
        *(short *)((uint3)(sVar8 + 0x4eU & 0x3fff) + 0x70000) = -*psVar4;
      }
      else {
        *(short *)((uint3)(sVar8 + 0x4eU & 0x3fff) + 0x70000) = *psVar4;
      }
      if ((ushort)*(byte *)((uint3)(sVar7 + 0x10U & 0x3fff) + 0x70000) <
          *(ushort *)((uint3)(sVar8 + 0x4eU & 0x3fff) + 0x70000)) goto LAB_0be240;
    }
    else {
LAB_0be240:
      *(ushort *)((uint3)(sVar8 + 0x4eU & 0x3fff) + 0x70000) =
           (ushort)*(byte *)((uint3)(sVar7 + 0x10U & 0x3fff) + 0x70000);
    }
    if (*(char *)((uint3)(sVar8 + 0x67U & 0x3fff) + 0x70000) == '\0') {
      uVar12 = lib_sub_sat_s16(*(undefined2 *)((uint3)(uVar13 & 0x3fff) + 0x70000),
                               *(undefined2 *)((uint3)(sVar8 + 0x4eU & 0x3fff) + 0x70000));
      *(undefined2 *)((uint3)(sVar8 + 0x3eU & 0x3fff) + 0x70000) = uVar12;
      *(undefined2 *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) = 2;
    }
    else {
      uVar12 = lib_add_sat_s16(*(undefined2 *)((uint3)(uVar13 & 0x3fff) + 0x70000),
                               *(undefined2 *)((uint3)(sVar8 + 0x4eU & 0x3fff) + 0x70000));
      *(undefined2 *)((uint3)(sVar8 + 0x3eU & 0x3fff) + 0x70000) = uVar12;
      *(undefined2 *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) = 1;
    }
  }
  uVar12 = *(undefined2 *)((uint3)(sVar8 + 4U & 0x3fff) + 0x70000);
  *(undefined2 *)((uint3)(sVar8 + 0x28U & 0x3fff) + 0x70000) =
       *(undefined2 *)((uint3)(sVar8 + 6U & 0x3fff) + 0x70000);
  *(undefined2 *)((uint3)(sVar8 + 0x26U & 0x3fff) + 0x70000) = uVar12;
  uVar13 = sVar8 + 0x36;
  sVar14 = *(short *)((uint3)(uVar13 & 0x3fff) + 0x70000);
  if (sVar14 == 0) {
    if (*(short *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) == 0) {
LAB_0be30e:
      *(short *)((uint3)(sVar8 + 0x5aU & 0x3fff) + 0x70000) = v_cam_tick_10ms;
      *(undefined2 *)((uint3)(uVar13 & 0x3fff) + 0x70000) = 1;
    }
    else {
LAB_0be2e0:
      sys_time32_read(sVar8 + 0x2e);
      *(undefined2 *)((uint3)(uVar13 & 0x3fff) + 0x70000) = 3;
    }
  }
  else if ((sVar14 == 1) || (sVar14 == 2)) {
    if (*(short *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) != 0) goto LAB_0be2e0;
    if ((*(short *)((uint3)(uVar13 & 0x3fff) + 0x70000) == 1) &&
       ((ushort)*(byte *)((uint3)(sVar8 + 0x6dU & 0x3fff) + 0x70000) * 0xc0 >> 7 <=
        (ushort)(v_cam_tick_10ms - *(short *)((uint3)(sVar8 + 0x5aU & 0x3fff) + 0x70000)))) {
      *(undefined2 *)((uint3)(uVar13 & 0x3fff) + 0x70000) = 2;
    }
  }
  else if (sVar14 == 3) {
    uVar12 = *(undefined2 *)((uint3)(sVar8 + 4U & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)(sVar8 + 0x30U & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(sVar8 + 6U & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)(sVar8 + 0x2eU & 0x3fff) + 0x70000) = uVar12;
    if (*(short *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) == 0) goto LAB_0be30e;
  }
  else {
    *(undefined2 *)((uint3)(uVar13 & 0x3fff) + 0x70000) = 0;
  }
  if (*(short *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) == 0) {
    *(undefined2 *)((uint3)(sVar8 + 0x54U & 0x3fff) + 0x70000) = 0;
    if ((*(char *)((uint3)(sVar8 + 0x7dU & 0x3fff) + 0x70000) != '\0') &&
       (*(char *)((uint3)(sVar8 + 0x7fU & 0x3fff) + 0x70000) !=
        *(char *)((uint3)(sVar8 + 0xf0U & 0x3fff) + 0x70000))) {
      *(undefined1 *)((uint3)(sVar8 + 0x7dU & 0x3fff) + 0x70000) = 0;
    }
    if (sVar8 == -0x2bf4) {
      __atomic(1);
      __atomic(1);
      CCM4 = CCM4 & 0xfff;
      DAT_00cddb = 0;
      DAT_00cddd = 1;
      __atomic(1);
      T5IC = 0xd5;
    }
    if (sVar8 == -0x2ac0) {
      __atomic(1);
      __atomic(1);
      CCM2 = CCM2 | 0xf0;
      DAT_00cde0 = 0;
      DAT_00cde2 = 1;
      __atomic(1);
      CC9IC = 0xd4;
    }
  }
  else {
    if (*(short *)((uint3)(sVar8 + 0x3eU & 0x3fff) + 0x70000) < 0) {
      sVar14 = -*(short *)((uint3)(sVar8 + 0x3eU & 0x3fff) + 0x70000);
    }
    else {
      sVar14 = *(short *)((uint3)(sVar8 + 0x3eU & 0x3fff) + 0x70000);
    }
    uVar12 = lib_sub_sat_u16(sVar14,*(undefined2 *)((uint3)(sVar8 + 0x58U & 0x3fff) + 0x70000));
    bVar10 = lib_sub_sat_u8(*(undefined1 *)
                             ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff) +
                             0x70000),
                            *(undefined1 *)
                             ((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) & 0x3fff)
                             + 0x70000));
    if ((bVar10 < *(byte *)((uint3)(sVar8 + 0x12U & 0x3fff) + 0x70000)) &&
       (*(char *)((uint3)(sVar8 + 0x61U & 0x3fff) + 0x70000) ==
        **(char **)((uint3)(param_1 & 0x3fff) + 0x70000))) {
      lib_axis_set_a_u8(0x1d2,0x1d,v_cam_sol_temp);
      lib_axis_set_b_u8(0x1d7,0x1d,v_ubatt);
      uVar11 = lib_split2d_u8(*(undefined2 *)((uint3)(param_1 + 0x2a & 0x3fff) + 0x70000),
                              *(undefined2 *)((uint3)(param_1 + 0x2c & 0x3fff) + 0x70000));
      uVar12 = lib_add_sat_u16(uVar12,uVar11);
      uVar12 = lib_mul_sat_u16(uVar12,0x75);
      *(undefined2 *)((uint3)(sVar8 + 0x54U & 0x3fff) + 0x70000) = uVar12;
    }
    else {
      uVar12 = lib_mul_sat_u16(uVar12,0x75);
      *(undefined2 *)((uint3)(sVar8 + 0x54U & 0x3fff) + 0x70000) = uVar12;
    }
    if (c_cam_park_seat_thr < *(ushort *)((uint3)(sVar8 + 0x54U & 0x3fff) + 0x70000)) {
      *(undefined1 *)((uint3)(sVar8 + 0x7eU & 0x3fff) + 0x70000) = 0;
      if ((*(char *)((uint3)(sVar8 + 0x7dU & 0x3fff) + 0x70000) != '\0') &&
         (*(char *)((uint3)(sVar8 + 0x7fU & 0x3fff) + 0x70000) !=
          *(char *)((uint3)(sVar8 + 0xf0U & 0x3fff) + 0x70000))) {
        *(undefined1 *)((uint3)(sVar8 + 0x7dU & 0x3fff) + 0x70000) = 0;
      }
    }
    else {
      *(undefined1 *)((uint3)(sVar8 + 0x7dU & 0x3fff) + 0x70000) = 1;
      *(undefined1 *)((uint3)(sVar8 + 0x7eU & 0x3fff) + 0x70000) = 1;
    }
    *(undefined1 *)((uint3)(sVar8 + 0x6eU & 0x3fff) + 0x70000) = 0;
    if (*(short *)((uint3)(sVar8 + 0x38U & 0x3fff) + 0x70000) == 1) {
      if (*(char *)((uint3)(sVar8 + 0x7eU & 0x3fff) + 0x70000) == '\0') {
        *(undefined1 *)((uint3)(sVar7 + 0x11U & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)(sVar7 + 0x14U & 0x3fff) + 0x70000);
      }
      else {
        if (sVar7 == -0x2afc) {
          uRam071515 = 0;
        }
        if (sVar7 == -0x29c8) {
          uRam071649 = 0xff;
        }
      }
    }
    else if (*(char *)((uint3)(sVar8 + 0x7eU & 0x3fff) + 0x70000) == '\0') {
      *(undefined1 *)((uint3)(sVar7 + 0x11U & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)(sVar7 + 0x15U & 0x3fff) + 0x70000);
    }
    else {
      if (sVar7 == -0x2afc) {
        uRam071515 = 0xff;
      }
      if (sVar7 == -0x29c8) {
        uRam071649 = 0;
      }
    }
    if (sVar8 == -0x2bf4) {
      __atomic(1);
      __atomic(1);
      CCM4 = CCM4 & 0xfff;
      T5IC = 0;
      DAT_00cddb = 1;
      DAT_00cddc = 0;
      DAT_00f93e = DAT_00d460;
      if (1 < v_cam_pwm_freq_alt) {
        DAT_00f942 = lib_div_s32();
        if (DAT_00d515 == 0xff) {
          DAT_00f940 = 0xff00;
        }
        else {
          DAT_00f940 = (undefined2)((uint)DAT_00f942 * (uint)DAT_00d515 * 0x100 >> 0x10);
        }
      }
      DAT_00cddd = 1;
      __atomic(1);
      T5IC = 0xd5;
    }
    if (sVar8 == -0x2ac0) {
      __atomic(1);
      __atomic(1);
      CCM2 = CCM2 | 0xf0;
      CC9IC = 0;
      DAT_00cde0 = 1;
      DAT_00cde1 = 0;
      DAT_00f950 = DAT_00d594;
      if (1 < v_cam_pwm_freq_alt) {
        DAT_00f954 = lib_div_s32();
        if (DAT_00d649 == 0xff) {
          DAT_00f952 = 0xff00;
        }
        else {
          DAT_00f952 = (undefined2)((uint)DAT_00f954 * (uint)DAT_00d649 * 0x100 >> 0x10);
        }
      }
      DAT_00cde2 = 1;
      __atomic(1);
      CC9IC = 0xd4;
    }
  }
LAB_0be5b0:
  *(undefined1 *)((uint3)(sVar8 + 0x6aU & 0x3fff) + 0x70000) = v_cam_ctrl_reason;
  *(undefined1 *)((uint3)(sVar8 + 0x7fU & 0x3fff) + 0x70000) =
       *(undefined1 *)((uint3)(sVar8 + 0xf0U & 0x3fff) + 0x70000);
  *(undefined1 *)((uint3)(sVar8 + 0x84U & 0x3fff) + 0x70000) =
       *(undefined1 *)((uint3)(sVar8 + 0x12U & 0x3fff) + 0x70000);
  return;
}


/* ---- disassembly ----
0bd52a  mov [-r0],r9
0bd52c  mov [-r0],r8
0bd52e  mov [-r0],r7
0bd530  mov [-r0],r6
0bd532  mov r7,r12
0bd534  mov r8,0xd676
0bd538  mov r6,0xd674
0bd53c  movb RL1,[r8+#0x7c]
0bd540  jmpa cc_NE,0x0bd5e8
0bd544  mov r12,0xd3ea
0bd548  cmp r12,#0x2
0bd54a  jmpa cc_NE,0x0bd722
0bd54e  movb RL1,0xcada
0bd552  cmpb RL1,0x258
0bd556  jmpa cc_UGT,0x0bd722
0bd55a  movb RL2,#0x1
0bd55c  movb [r8+#0x7c],RL2
0bd560  movb [r8+#0x6e],RL2
0bd564  mov r9,[r7]
0bd566  movb RL1,[r9]
0bd568  movbz r9,RL1
0bd56a  shl r9,#0x8
0bd56c  mov [r8+#0x62],r9
0bd570  mov [r8+#0x60],r9
0bd574  mov r9,[r7]
0bd576  movb RL1,[r9]
0bd578  movb [r8+#0x6f],RL1
0bd57c  mov r9,#0x0
0bd57e  LAB_0bd57e: mov r12,[r7]
0bd580  mov r13,r8
0bd582  add r13,#0x70
0bd586  add r13,r9
0bd588  movb [r13],[r12]
0bd58a  add r9,#0x1
0bd58c  cmp r9,#0xc
0bd590  jmpr cc_C,0x0bd57e
0bd592  cmp r6,#0xd504
0bd596  jmpr cc_NE,0x0bd59e
0bd598  mov r9,#0x1
0bd59a  mov [r8+#0x38],r9
0bd59e  LAB_0bd59e: cmp r6,#0xd638
0bd5a2  jmpr cc_NE,0x0bd5aa
0bd5a4  mov r9,#0x2
0bd5a6  mov [r8+#0x38],r9
0bd5aa  LAB_0bd5aa: mov r9,#0x0
0bd5ac  mov [r8+#0x36],r9
0bd5b0  mov r12,#0x8001
0bd5b4  mov [r8+#0x4c],r12
0bd5b8  movb RL1,#0x0
0bd5ba  movb [r8+#0x6b],RL1
0bd5be  movbz r13,RL1
0bd5c0  mov [r8+#0x64],r13
0bd5c4  bset 0xfd4e.0xd
0bd5c6  mov [r8+#0x82],r9
0bd5ca  movb RL2,0xcb19
0bd5ce  cmpb RL2,0x3c8
0bd5d2  jmpr cc_NC,0x0bd5de
0bd5d4  movb RL3,#0x1
0bd5d6  movb [r8+#0x80],RL3
0bd5da  jmpa cc_UC,0x0bd722
0bd5de  LAB_0bd5de: movb RL1,#0x0
0bd5e0  movb [r8+#0x80],RL1
0bd5e4  jmpa cc_UC,0x0bd722
0bd5e8  LAB_0bd5e8: mov r9,0xd3ea
0bd5ec  cmp r9,#0x2
0bd5ee  jmpr cc_NE,0x0bd604
0bd5f0  movbz r12,0x258
0bd5f4  movbz r13,0x260
0bd5f8  calls 0x0a42ce
0bd5fc  cmpb RL4,0xcada
0bd600  jmpa cc_UGT,0x0bd722
0bd604  LAB_0bd604: movb RL1,#0x0
0bd606  movb [r8+#0x7c],RL1
0bd60a  mov r9,0xd3ea
0bd60e  jmpr cc_EQ,0x0bd628
0bd610  cmp r9,#0x3
0bd612  jmpr cc_EQ,0x0bd628
0bd614  movbz r12,0x258
0bd618  movbz r13,0x260
0bd61c  calls 0x0a42ce
0bd620  cmpb RL4,0xcada
0bd624  jmpa cc_UGT,0x0bd6ee
0bd628  LAB_0bd628: cmp r6,#0xd504
0bd62c  jmpr cc_NE,0x0bd634
0bd62e  mov r9,#0x1
0bd630  mov [r8+#0x38],r9
0bd634  LAB_0bd634: cmp r6,#0xd638
0bd638  jmpr cc_NE,0x0bd640
0bd63a  mov r9,#0x2
0bd63c  mov [r8+#0x38],r9
0bd640  LAB_0bd640: mov r9,#0x0
0bd642  mov [r8+#0x36],r9
0bd646  mov [r8+#0x3c],r9
0bd64a  mov [r8+#0x3a],r9
0bd64e  mov [r8+#0x54],r9
0bd652  mov [r8+#0x5c],r9
0bd656  mov [r8+#0x58],r9
0bd65a  mov [r8+#0x52],r9
0bd65e  mov [r8+#0x4a],r9
0bd662  mov [r8+#0x50],r9
0bd666  mov [r8+#0x5e],r9
0bd66a  mov r12,#0x0
0bd66c  mov r13,r8
0bd66e  add r13,#0x2e
0bd672  mov [r13+#0x2],r12
0bd676  mov [r13],r9
0bd678  mov [r8+#0x48],r9
0bd67c  mov r13,r9
0bd67e  ashr r13,#0xf
0bd680  mov r14,r8
0bd682  add r14,#0x32
0bd686  mov [r14+#0x2],r13
0bd68a  mov [r14],r9
0bd68c  mov r14,r8
0bd68e  add r14,#0x2a
0bd692  mov [r14+#0x2],r13
0bd696  mov [r14],r9
0bd698  mov [r8+#0x44],r9
0bd69c  mov [r8+#0x3e],r9
0bd6a0  mov [r8+#0x40],r9
0bd6a4  cmp r8,#0xd40c
0bd6a8  jmpr cc_NE,0x0bd6ca
0bd6aa  atomic #0x1
0bd6ac  atomic #0x1
0bd6ae  bfldh 0xff22,#0xf0,#0x0
0bd6b2  extr #0x1
0bd6b4  mov 0xff66,#0x0
0bd6b8  movb 0xcddb,0xff1c
0bd6bc  movb RL1,#0x1
0bd6be  movb 0xcddd,RL1
0bd6c2  atomic #0x1
0bd6c4  extr #0x1
0bd6c6  mov 0xff66,#0xd5
0bd6ca  LAB_0bd6ca: cmp r8,#0xd540
0bd6ce  jmpr cc_NE,0x0bd71a
0bd6d0  atomic #0x1
0bd6d2  atomic #0x1
0bd6d4  bfldl 0xff56,#0x0,#0xf0
0bd6d8  mov 0xff8a,#0x0
0bd6dc  movb 0xcde0,0xff1c
0bd6e0  movb RL1,#0x1
0bd6e2  movb 0xcde2,RL1
0bd6e6  atomic #0x1
0bd6e8  mov 0xff8a,#0xd4
0bd6ec  jmpr cc_UC,0x0bd71a
0bd6ee  LAB_0bd6ee: mov r9,0xd3ec
0bd6f2  cmp r9,#0x8
0bd6f6  jmpr cc_EQ,0x0bd6fc
0bd6f8  cmp r9,#0x5
0bd6fa  jmpr cc_NE,0x0bd71a
0bd6fc  LAB_0bd6fc: cmp r6,#0xd504
0bd700  jmpr cc_NE,0x0bd708
0bd702  mov r9,#0x1
0bd704  mov [r8+#0x38],r9
0bd708  LAB_0bd708: cmp r6,#0xd638
0bd70c  jmpr cc_NE,0x0bd714
0bd70e  mov r9,#0x2
0bd710  mov [r8+#0x38],r9
0bd714  LAB_0bd714: mov r9,#0x0
0bd716  mov [r8+#0x36],r9
0bd71a  LAB_0bd71a: bclr 0xfd4e.0xd
0bd71c  movb RL1,#0x0
0bd71e  movb [r8+#0x7d],RL1
0bd722  LAB_0bd722: movb RL1,[r8+#0x7c]
0bd726  jmpa cc_EQ,0x0be5b0
0bd72a  cmp r8,#0xd40c
0bd72e  jmpr cc_NE,0x0bd770
0bd730  movb RL1,0xd47a
0bd734  jmpr cc_NE,0x0bd76c
0bd736  movb RL2,0xcddc
0bd73a  bmovn 0xff10.0x6,0xff10.0x3
0bd73e  jnb 0xff10.0x6,0x0bd76c
0bd742  movb RL2,#0x1
0bd744  movb 0xd474,RL2
0bd748  mov r9,0xf93a
0bd74c  mov r12,0xf93c
0bd750  mov 0xd436,r9
0bd754  mov 0xd438,r12
0bd758  movb RL3,0xcddc
0bd75c  bmovn 0xff10.0x6,0xff10.0x3
0bd760  movb RL3,#0x0
0bd762  bmov r3.0x0,0xff10.0x6
0bd766  movb 0xd47a,RL3
0bd76a  jmpr cc_UC,0x0bd770
0bd76c  LAB_0bd76c: movb 0xd474,0xff1c
0bd770  LAB_0bd770: cmp r8,#0xd540
0bd774  jmpr cc_NE,0x0bd7b6
0bd776  movb RL1,0xd5ae
0bd77a  jmpr cc_NE,0x0bd7b2
0bd77c  movb RL2,0xcde1
0bd780  bmovn 0xff10.0x6,0xff10.0x3
0bd784  jnb 0xff10.0x6,0x0bd7b2
0bd788  movb RL2,#0x1
0bd78a  movb 0xd5a8,RL2
0bd78e  mov r9,0xf94c
0bd792  mov r12,0xf94e
0bd796  mov 0xd56a,r9
0bd79a  mov 0xd56c,r12
0bd79e  movb RL3,0xcde1
0bd7a2  bmovn 0xff10.0x6,0xff10.0x3
0bd7a6  movb RL3,#0x0
0bd7a8  bmov r3.0x0,0xff10.0x6
0bd7ac  movb 0xd5ae,RL3
0bd7b0  jmpr cc_UC,0x0bd7b6
0bd7b2  LAB_0bd7b2: movb 0xd5a8,0xff1c
0bd7b6  LAB_0bd7b6: mov r12,r8
0bd7b8  add r12,#0x32
0bd7bc  calls 0x096634
0bd7c0  movb RL1,[r8+#0x68]
0bd7c4  jmpr cc_NE,0x0bd7ce
0bd7c6  mov r9,[r8+#0x38]
0bd7ca  jmpa cc_NE,0x0bd868
0bd7ce  LAB_0bd7ce: movb RL1,[r8+#0x68]
0bd7d2  jmpr cc_EQ,0x0bd80c
0bd7d4  mov r9,r8
0bd7d6  add r9,#0x2a
0bd7da  mov r12,[r9+]
0bd7dc  mov r13,[r9]
0bd7de  mov r9,r8
0bd7e0  add r9,#0x2e
0bd7e4  mov r14,[r9+]
0bd7e6  mov r15,[r9]
0bd7e8  sub r12,r14
0bd7ea  subc r13,r15
0bd7ec  mov r14,#0x75
0bd7f0  calls 0x0a4528
0bd7f4  mov r13,r4
0bd7f6  mov r12,[r8+#0x4e]
0bd7fa  calls 0x0a4eb2
0bd7fe  neg r4
0bd800  mov [r8+#0x4c],r4
0bd804  mov r9,#0x0
0bd806  mov [r8+#0x48],r9
0bd80a  jmpr cc_UC,0x0bd814
0bd80c  LAB_0bd80c: mov r9,[r8+#0x46]
0bd810  mov [r8+#0x48],r9
0bd814  LAB_0bd814: mov r9,r8
0bd816  add r9,#0x32
0bd81a  mov r12,[r9+]
0bd81c  mov r13,[r9]
0bd81e  mov r9,r8
0bd820  add r9,#0x2a
0bd824  mov r14,[r9+]
0bd826  mov r15,[r9]
0bd828  sub r12,r14
0bd82a  subc r13,r15
0bd82c  mov r14,#0x75
0bd830  calls 0x0a4528
0bd834  mov r13,r4
0bd836  mov r12,[r8+#0x4c]
0bd83a  calls 0x0a4e3a
0bd83e  mov [r8+#0x4c],r4
0bd842  mov r9,r8
0bd844  add r9,#0x32
0bd848  mov r12,[r9+]
0bd84a  mov r13,[r9]
0bd84c  mov r9,r8
0bd84e  add r9,#0x2a
0bd852  mov [r9+#0x2],r13
0bd856  mov [r9],r12
0bd858  movb RL1,[r8+#0x6f]
0bd85c  movbz r9,RL1
0bd85e  shl r9,#0x8
0bd860  mov [r8+#0x60],r9
0bd864  jmpa cc_UC,0x0bda98
0bd868  LAB_0bd868: mov r9,r8
0bd86a  add r9,#0x4
0bd86c  mov r12,[r9+]
0bd86e  mov r13,[r9]
0bd870  mov r9,r8
0bd872  add r9,#0x2e
0bd876  mov r14,[r9+]
0bd878  mov r15,[r9]
0bd87a  sub r12,r14
0bd87c  subc r13,r15
0bd87e  mov r14,#0x75
0bd882  calls 0x0a4528
0bd886  mov r13,r4
0bd888  mov r12,[r8+#0x4e]
0bd88c  calls 0x0a4e3a
0bd890  mov r9,r8
0bd892  add r9,#0x4c
0bd896  mov [r9],r4
0bd898  mov r12,[r9]
0bd89a  cmp r12,#0x0
0bd89c  jmpr cc_SGE,0x0bd8ac
0bd89e  mov r12,[r9]
0bd8a0  neg r12
0bd8a2  mov [r8+#0x5e],r12
0bd8a6  mov r12,#0x0
0bd8a8  mov [r9],r12
0bd8aa  jmpr cc_UC,0x0bd8b2
0bd8ac  LAB_0bd8ac: mov r9,#0x0
0bd8ae  mov [r8+#0x5e],r9
0bd8b2  LAB_0bd8b2: mov r12,r8
0bd8b4  add r12,#0x40
0bd8b8  mov r9,[r12]
0bd8ba  cmp r9,#0x0
0bd8bc  jmpr cc_SLE,0x0bd8d4
0bd8be  mov r13,r8
0bd8c0  add r13,#0x46
0bd8c4  mov r9,[r13]
0bd8c6  cmp r9,#0x0
0bd8c8  jmpr cc_SLE,0x0bd910
0bd8ca  mov r9,[r13]
0bd8cc  mov r1,r12
0bd8ce  cmp r9,[r1]
0bd8d0  jmpr cc_SLE,0x0bd8fc
0bd8d2  jmpr cc_UC,0x0bd8e8
0bd8d4  LAB_0bd8d4: mov r13,r8
0bd8d6  add r13,#0x46
0bd8da  mov r9,[r13]
0bd8dc  cmp r9,#0x0
0bd8de  jmpr cc_SGE,0x0bd910
0bd8e0  mov r9,[r13]
0bd8e2  mov r1,r12
0bd8e4  cmp r9,[r1]
0bd8e6  jmpr cc_SGE,0x0bd8fc
0bd8e8  LAB_0bd8e8: mov r9,[r8+#0x46]
0bd8ec  mov r1,r12
0bd8ee  sub r9,[r1]
0bd8f0  mov [r8+#0x4a],r9
0bd8f4  mov r9,#0x0
0bd8f6  mov [r8+#0x50],r9
0bd8fa  jmpr cc_UC,0x0bd91e
0bd8fc  LAB_0bd8fc: mov r9,[r12]
0bd8fe  mov r12,[r8+#0x46]
0bd902  sub r9,r12
0bd904  mov [r8+#0x50],r9
0bd908  mov r9,#0x0
0bd90a  mov [r8+#0x4a],r9
0bd90e  jmpr cc_UC,0x0bd91e
0bd910  LAB_0bd910: mov r9,[r12]
0bd912  mov [r8+#0x50],r9
0bd916  mov r9,[r8+#0x46]
0bd91a  mov [r8+#0x4a],r9
0bd91e  LAB_0bd91e: mov r9,[r8+#0x50]
0bd922  cmp r9,#0x0
0bd924  jmpr cc_SGE,0x0bd92e
0bd926  mov r9,[r8+#0x50]
0bd92a  neg r9
0bd92c  jmpr cc_UC,0x0bd932
0bd92e  LAB_0bd92e: mov r9,[r8+#0x50]
0bd932  LAB_0bd932: mov r12,r8
0bd934  add r12,#0x5e
0bd938  mov r1,r12
0bd93a  cmp r9,[r1]
0bd93c  jmpa cc_ULE,0x0bda3c
0bd940  mov r9,[r8+#0x50]
0bd944  cmp r9,#0x0
0bd946  jmpr cc_SLE,0x0bd9ba
0bd948  cmp r6,#0xd504
0bd94c  jmpr cc_NE,0x0bd986
0bd94e  mov r9,r12
0bd950  mov r12,[r9]
0bd952  shr r12,#0x2
0bd954  mov r13,[r8+#0x56]
0bd958  calls 0x0a4504
0bd95c  mov r13,r4
0bd95e  mov r12,[r8+#0x60]
0bd962  calls 0x0a42e6
0bd966  mov [r8+#0x60],r4
0bd96a  mov r12,r9
0bd96c  movb RL1,[r8+#0x61]
0bd970  mov r13,r8
0bd972  add r13,#0x6f
0bd976  mov r2,r13
0bd978  cmpb RL1,[r2]
0bd97a  jmpr cc_ULE,0x0bd986
0bd97c  movb RL1,[r13]
0bd97e  movbz r9,RL1
0bd980  shl r9,#0x8
0bd982  mov [r8+#0x60],r9
0bd986  LAB_0bd986: cmp r6,#0xd638
0bd98a  jmpa cc_NE,0x0bda32
0bd98e  mov r9,r12
0bd990  mov r12,[r9]
0bd992  shr r12,#0x2
0bd994  mov r13,[r8+#0x56]
0bd998  calls 0x0a4504
0bd99c  mov r13,r4
0bd99e  mov r12,[r8+#0x60]
0bd9a2  calls 0x0a4eb2
0bd9a6  mov [r8+#0x60],r4
0bd9aa  movb RL1,[r8+#0x61]
0bd9ae  movb RL2,[r8+#0x6f]
0bd9b2  cmpb RL1,RL2
0bd9b4  jmpa cc_NC,0x0bda32
0bd9b8  jmpr cc_UC,0x0bda26
0bd9ba  LAB_0bd9ba: cmp r6,#0xd504
0bd9be  jmpr cc_NE,0x0bd9f8
0bd9c0  mov r9,r12
0bd9c2  mov r12,[r9]
0bd9c4  shr r12,#0x2
0bd9c6  mov r13,[r8+#0x56]
0bd9ca  calls 0x0a4504
0bd9ce  mov r13,r4
0bd9d0  mov r12,[r8+#0x60]
0bd9d4  calls 0x0a4eb2
0bd9d8  mov [r8+#0x60],r4
0bd9dc  mov r12,r9
0bd9de  movb RL1,[r8+#0x61]
0bd9e2  mov r13,r8
0bd9e4  add r13,#0x6f
0bd9e8  mov r2,r13
0bd9ea  cmpb RL1,[r2]
0bd9ec  jmpr cc_NC,0x0bd9f8
0bd9ee  movb RL1,[r13]
0bd9f0  movbz r9,RL1
0bd9f2  shl r9,#0x8
0bd9f4  mov [r8+#0x60],r9
0bd9f8  LAB_0bd9f8: cmp r6,#0xd638
0bd9fc  jmpr cc_NE,0x0bda32
0bd9fe  mov r9,r12
0bda00  mov r12,[r9]
0bda02  shr r12,#0x2
0bda04  mov r13,[r8+#0x56]
0bda08  calls 0x0a4504
0bda0c  mov r13,r4
0bda0e  mov r12,[r8+#0x60]
0bda12  calls 0x0a42e6
0bda16  mov [r8+#0x60],r4
0bda1a  movb RL1,[r8+#0x61]
0bda1e  movb RL2,[r8+#0x6f]
0bda22  cmpb RL1,RL2
0bda24  jmpr cc_ULE,0x0bda32
0bda26  LAB_0bda26: movb RL1,[r8+#0x6f]
0bda2a  movbz r9,RL1
0bda2c  shl r9,#0x8
0bda2e  mov [r8+#0x60],r9
0bda32  LAB_0bda32: mov r9,[r8+#0x4a]
0bda36  mov [r8+#0x48],r9
0bda3a  jmpr cc_UC,0x0bda98
0bda3c  LAB_0bda3c: movb RL1,[r8+#0x6f]
0bda40  movbz r9,RL1
0bda42  shl r9,#0x8
0bda44  mov [r8+#0x60],r9
0bda48  mov r13,[r8+#0x50]
0bda4c  cmp r13,#0x0
0bda4e  jmpr cc_SGE,0x0bda58
0bda50  mov r13,[r8+#0x50]
0bda54  neg r13
0bda56  jmpr cc_UC,0x0bda5c
0bda58  LAB_0bda58: mov r13,[r8+#0x50]
0bda5c  LAB_0bda5c: mov r12,[r12]
0bda5e  sub r12,r13
0bda60  mov r9,r12
0bda62  mov r12,r8
0bda64  add r12,#0x4a
0bda68  mov r13,[r12]
0bda6a  jmpr cc_EQ,0x0bda92
0bda6c  mov r13,[r12]
0bda6e  cmp r13,#0x0
0bda70  jmpr cc_SLE,0x0bda80
0bda72  mov r12,[r12]
0bda74  mov r13,r9
0bda76  calls 0x0a4eb2
0bda7a  mov [r8+#0x48],r4
0bda7e  jmpr cc_UC,0x0bda98
0bda80  LAB_0bda80: mov r12,[r12]
0bda82  neg r12
0bda84  mov r13,r9
0bda86  calls 0x0a4eb2
0bda8a  neg r4
0bda8c  mov [r8+#0x48],r4
0bda90  jmpr cc_UC,0x0bda98
0bda92  LAB_0bda92: mov r9,#0x0
0bda94  mov [r8+#0x48],r9
0bda98  LAB_0bda98: movb RL1,[r8+#0x6b]
0bda9c  movbz r9,RL1
0bda9e  cmp r9,#0xb
0bdaa2  jmpr cc_SLT,0x0bdaac
0bdaa4  movb RL1,#0x0
0bdaa6  movb [r8+#0x6b],RL1
0bdaaa  jmpr cc_UC,0x0bdab8
0bdaac  LAB_0bdaac: mov r9,r8
0bdaae  add r9,#0x6b
0bdab2  movb RL1,[r9]
0bdab4  addb RL1,#0x1
0bdab6  movb [r9],RL1
0bdab8  LAB_0bdab8: movb RL1,[r8+#0x61]
0bdabc  movb RL2,[r8+#0x6b]
0bdac0  movbz r9,RL2
0bdac2  mov r12,r8
0bdac4  add r12,#0x70
0bdac8  add r12,r9
0bdaca  movb [r12],RL1
0bdacc  movb RL1,[r6+#0x4]
0bdad0  movb [r8+#0x6f],RL1
0bdad4  cmp r6,#0xd504
0bdad8  jmpr cc_NE,0x0bdafc
0bdada  movb RL1,[r6+#0x4]
0bdade  movbz r12,RL1
0bdae0  movb RL1,[r8+#0x61]
0bdae4  movbz r13,RL1
0bdae6  calls 0x0a4e66
0bdaea  mov r12,r4
0bdaec  mov r13,#0xff60
0bdaf0  mov r14,#0xa0
0bdaf4  calls 0x0a4756
0bdaf8  mov [r8+#0x3a],r4
0bdafc  LAB_0bdafc: cmp r6,#0xd638
0bdb00  jmpr cc_NE,0x0bdb24
0bdb02  movb RL1,[r8+#0x61]
0bdb06  movbz r12,RL1
0bdb08  movb RL1,[r6+#0x4]
0bdb0c  movbz r13,RL1
0bdb0e  calls 0x0a4e66
0bdb12  mov r12,r4
0bdb14  mov r13,#0xff60
0bdb18  mov r14,#0xa0
0bdb1c  calls 0x0a4756
0bdb20  mov [r8+#0x3a],r4
0bdb24  LAB_0bdb24: mov r9,r8
0bdb26  add r9,#0x3a
0bdb2a  mov r12,[r9]
0bdb2c  jmpr cc_EQ,0x0bdba0
0bdb2e  mov r12,#0x1b0
0bdb32  mov r13,#0x1d
0bdb36  movbz r14,0xcada
0bdb3a  calls 0x0a3002
0bdb3e  mov r12,#0x1b9
0bdb42  mov r13,#0x1d
0bdb46  movbz r14,0xcb19
0bdb4a  calls 0x0a3058
0bdb4e  mov r12,[r9]
0bdb50  cmp r12,#0x0
0bdb52  jmpr cc_SLE,0x0bdb70
0bdb54  movb RL1,#0x0
0bdb56  movb [r8+#0x6c],RL1
0bdb5a  mov r12,r7
0bdb5c  add r12,#0x1e
0bdb60  mov r14,r12
0bdb62  mov r12,[r14+]
0bdb64  mov r13,[r14]
0bdb66  calls 0x0a3296
0bdb6a  mov [r8+#0x56],r4
0bdb6e  jmpr cc_UC,0x0bdb8a
0bdb70  LAB_0bdb70: movb RL1,#0x1
0bdb72  movb [r8+#0x6c],RL1
0bdb76  mov r12,r7
0bdb78  add r12,#0x22
0bdb7c  mov r14,r12
0bdb7e  mov r12,[r14+]
0bdb80  mov r13,[r14]
0bdb82  calls 0x0a3296
0bdb86  mov [r8+#0x56],r4
0bdb8a  LAB_0bdb8a: mov r12,[r9]
0bdb8c  shl r12,#0x6
0bdb8e  mov r13,[r8+#0x56]
0bdb92  mov r14,#0x1000
0bdb96  calls 0x0a4a12
0bdb9a  mov [r8+#0x40],r4
0bdb9e  jmpr cc_UC,0x0bdba6
0bdba0  LAB_0bdba0: mov r9,#0x0
0bdba2  mov [r8+#0x40],r9
0bdba6  LAB_0bdba6: movb RL1,[r8+#0x6c]
0bdbaa  jmpr cc_EQ,0x0bdbc6
0bdbac  movb RL1,[r6+#0x12]
0bdbb0  cmpb RL1,#0x32
0bdbb4  jmpr cc_NC,0x0bdbbc
0bdbb6  movb RL1,[r6+#0x12]
0bdbba  jmpr cc_UC,0x0bdbc0
0bdbbc  LAB_0bdbbc: movb RL1,#0x32
0bdbc0  LAB_0bdbc0: movb [r8+#0x6d],RL1
0bdbc4  jmpr cc_UC,0x0bdbde
0bdbc6  LAB_0bdbc6: movb RL1,[r6+#0x13]
0bdbca  cmpb RL1,#0x32
0bdbce  jmpr cc_NC,0x0bdbd6
0bdbd0  movb RL1,[r6+#0x13]
0bdbd4  jmpr cc_UC,0x0bdbda
0bdbd6  LAB_0bdbd6: movb RL1,#0x32
0bdbda  LAB_0bdbda: movb [r8+#0x6d],RL1
0bdbde  LAB_0bdbde: mov r12,r8
0bdbe0  add r12,#0x4
0bdbe2  mov r14,r12
0bdbe4  mov r12,[r14+]
0bdbe6  mov r13,[r14]
0bdbe8  mov r14,r8
0bdbea  add r14,#0x26
0bdbee  mov r15,[r14+]
0bdbf0  mov r1,[r14]
0bdbf2  sub r12,r15
0bdbf4  subc r13,r1
0bdbf6  mov r14,r12
0bdbf8  shl r12,#0x8
0bdbfa  shl r13,#0x8
0bdbfc  shr r14,#0x8
0bdbfe  or r13,r14
0bdc00  mov r14,#0x753
0bdc04  calls 0x0a4528
0bdc08  mov r14,r4
0bdc0a  movb RL1,[r8+#0x6d]
0bdc0e  movbz r12,RL1
0bdc10  shl r12,#0x8
0bdc12  mov r13,#0x0
0bdc14  calls 0x0a4528
0bdc18  mov r9,r4
0bdc1a  cmp r9,#0xb
0bdc1e  jmpr cc_ULE,0x0bdc22
0bdc20  mov r9,#0xb
0bdc22  LAB_0bdc22: movb RL1,[r8+#0x6b]
0bdc26  mov r12,r1
0bdc28  mov r1,r9
0bdc2a  mov r2,r12
0bdc2c  cmpb RL2,RL1
0bdc2e  jmpr cc_NC,0x0bdc40
0bdc30  movb RL2,[r8+#0x6b]
0bdc34  movbz r9,RL2
0bdc36  movbz r12,RL1
0bdc38  sub r9,r12
0bdc3a  add r9,#0xc
0bdc3e  jmpr cc_UC,0x0bdc50
0bdc40  LAB_0bdc40: movb RL1,[r8+#0x6b]
0bdc44  movbz r13,RL1
0bdc46  mov r12,r9
0bdc48  mov r1,r9
0bdc4a  movbz r12,RL1
0bdc4c  mov r9,r13
0bdc4e  sub r9,r12
0bdc50  LAB_0bdc50: mov r12,r8
0bdc52  add r12,#0x70
0bdc56  mov r1,r9
0bdc58  movbz r13,RL1
0bdc5a  add r12,r13
0bdc5c  movb RL1,[r12]
0bdc5e  movbz r9,RL1
0bdc60  mov r12,r8
0bdc62  add r12,#0x4
0bdc64  mov r14,r12
0bdc66  mov r12,[r14+]
0bdc68  mov r13,[r14]
0bdc6a  mov r14,r8
0bdc6c  add r14,#0x26
0bdc70  mov r15,[r14+]
0bdc72  mov r1,[r14]
0bdc74  sub r12,r15
0bdc76  subc r13,r1
0bdc78  mov r14,r13
0bdc7a  shr r12,#0x2
0bdc7c  shr r13,#0x2
0bdc7e  shl r14,#0xe
0bdc80  or r12,r14
0bdc82  mov r14,#0x75
0bdc86  calls 0x0a4528
0bdc8a  mov r12,r4
0bdc8c  mov r13,[r8+#0x56]
0bdc90  calls 0x0a4504
0bdc94  mov r12,r8
0bdc96  add r12,#0x64
0bdc9a  mov [r12],r4
0bdc9c  movb RL1,[r8+#0x63]
0bdca0  movbz r13,RL1
0bdca2  cmp r13,r9
0bdca4  jmpr cc_ULE,0x0bdcc8
0bdca6  movb RL1,[r8+#0x63]
0bdcaa  movbz r13,RL1
0bdcac  sub r13,r9
0bdcae  movb RL1,[r8+#0x65]
0bdcb2  movbz r14,RL1
0bdcb4  cmp r13,r14
0bdcb6  jmpr cc_ULE,0x0bdcec
0bdcb8  mov r9,r8
0bdcba  add r9,#0x62
0bdcbe  mov r13,[r9]
0bdcc0  mov r1,r12
0bdcc2  sub r13,[r1]
0bdcc4  mov [r9],r13
0bdcc6  jmpr cc_UC,0x0bdcf2
0bdcc8  LAB_0bdcc8: movb RL1,[r8+#0x63]
0bdccc  movbz r13,RL1
0bdcce  mov r14,r9
0bdcd0  sub r14,r13
0bdcd2  movb RL1,[r8+#0x65]
0bdcd6  movbz r13,RL1
0bdcd8  cmp r14,r13
0bdcda  jmpr cc_ULE,0x0bdcec
0bdcdc  mov r9,r8
0bdcde  add r9,#0x62
0bdce2  mov r13,[r9]
0bdce4  mov r1,r12
0bdce6  add r13,[r1]
0bdce8  mov [r9],r13
0bdcea  jmpr cc_UC,0x0bdcf2
0bdcec  LAB_0bdcec: shl r9,#0x8
0bdcee  mov [r8+#0x62],r9
0bdcf2  LAB_0bdcf2: mov r12,r8
0bdcf4  add r12,#0x69
0bdcf8  movb RL1,[r12]
0bdcfa  jmpr cc_NE,0x0bdd02
0bdcfc  movb RL1,#0x1
0bdcfe  movb [r12],RL1
0bdd00  jmpr cc_UC,0x0bdd06
0bdd02  LAB_0bdd02: movb RL1,#0x0
0bdd04  movb [r12],RL1
0bdd06  LAB_0bdd06: cmp r6,#0xd504
0bdd0a  jmpr cc_NE,0x0bdd7a
0bdd0c  movb RL1,[r8+#0x80]
0bdd10  jmpr cc_EQ,0x0bdd36
0bdd12  movb RL1,[r8+#0x12]
0bdd16  movbz r12,RL1
0bdd18  movb RL1,[r6+#0x4]
0bdd1c  movbz r13,RL1
0bdd1e  calls 0x0a4e66
0bdd22  mov r12,r4
0bdd24  mov r13,#0xff60
0bdd28  mov r14,#0xa0
0bdd2c  calls 0x0a4756
0bdd30  mov [r8+#0x42],r4
0bdd34  jmpr cc_UC,0x0bdd58
0bdd36  LAB_0bdd36: movb RL1,[r8+#0x12]
0bdd3a  movbz r12,RL1
0bdd3c  movb RL1,[r8+#0x63]
0bdd40  movbz r13,RL1
0bdd42  calls 0x0a4e66
0bdd46  mov r12,r4
0bdd48  mov r13,#0xff60
0bdd4c  mov r14,#0xa0
0bdd50  calls 0x0a4756
0bdd54  mov [r8+#0x42],r4
0bdd58  LAB_0bdd58: movb RL1,[r8+#0x12]
0bdd5c  movbz r12,RL1
0bdd5e  movb RL1,[r6+#0x4]
0bdd62  movbz r13,RL1
0bdd64  calls 0x0a4e66
0bdd68  mov r12,r4
0bdd6a  mov r13,#0xff60
0bdd6e  mov r14,#0xa0
0bdd72  calls 0x0a4756
0bdd76  mov [r8+#0x3c],r4
0bdd7a  LAB_0bdd7a: cmp r6,#0xd638
0bdd7e  jmpr cc_NE,0x0bddee
0bdd80  movb RL1,[r8+#0x80]
0bdd84  jmpr cc_EQ,0x0bddaa
0bdd86  movb RL1,[r6+#0x4]
0bdd8a  movbz r12,RL1
0bdd8c  movb RL1,[r8+#0x12]
0bdd90  movbz r13,RL1
0bdd92  calls 0x0a4e66
0bdd96  mov r12,r4
0bdd98  mov r13,#0xff60
0bdd9c  mov r14,#0xa0
0bdda0  calls 0x0a4756
0bdda4  mov [r8+#0x42],r4
0bdda8  jmpr cc_UC,0x0bddcc
0bddaa  LAB_0bddaa: movb RL1,[r8+#0x63]
0bddae  movbz r12,RL1
0bddb0  movb RL1,[r8+#0x12]
0bddb4  movbz r13,RL1
0bddb6  calls 0x0a4e66
0bddba  mov r12,r4
0bddbc  mov r13,#0xff60
0bddc0  mov r14,#0xa0
0bddc4  calls 0x0a4756
0bddc8  mov [r8+#0x42],r4
0bddcc  LAB_0bddcc: movb RL1,[r6+#0x4]
0bddd0  movbz r12,RL1
0bddd2  movb RL1,[r8+#0x12]
0bddd6  movbz r13,RL1
0bddd8  calls 0x0a4e66
0bdddc  mov r12,r4
0bddde  mov r13,#0xff60
0bdde2  mov r14,#0xa0
0bdde6  calls 0x0a4756
0bddea  mov [r8+#0x3c],r4
0bddee  LAB_0bddee: mov r9,r8
0bddf0  add r9,#0x80
0bddf4  movb RL1,[r9]
0bddf6  jmpa cc_EQ,0x0bded0
0bddfa  cmp r6,#0xd504
0bddfe  jmpr cc_NE,0x0bde64
0bde00  mov r12,[r8+#0x82]
0bde04  movb RL1,[r8+#0x12]
0bde08  movbz r13,RL1
0bde0a  add r12,r13
0bde0c  movb RL1,[r8+#0x84]
0bde10  movbz r13,RL1
0bde12  sub r12,r13
0bde14  mov r13,#0xff60
0bde18  mov r14,#0xa0
0bde1c  calls 0x0a4756
0bde20  mov [r8+#0x82],r4
0bde24  movb RL1,0xcb19
0bde28  cmpb RL1,0x3c8
0bde2c  jmpr cc_UGT,0x0bde5a
0bde2e  mov r12,[r8+#0x82]
0bde32  mov r13,[r7+#0x2]
0bde36  movb RL2,[r13]
0bde38  movbz r13,RL2
0bde3a  neg r13
0bde3c  cmp r12,r13
0bde3e  jmpr cc_SLT,0x0bde5a
0bde40  mov r12,[r7]
0bde42  movb RL2,[r12]
0bde44  movbz r12,RL2
0bde46  mov r2,[r7+#0x4]
0bde4a  movb RL2,[r2]
0bde4c  movbz r13,RL2
0bde4e  sub r12,r13
0bde50  movb RL2,[r8+#0x12]
0bde54  movbz r13,RL2
0bde56  cmp r12,r13
0bde58  jmpr cc_SLE,0x0bde64
0bde5a  LAB_0bde5a: movb RL1,#0x0
0bde5c  movb [r9],RL1
0bde5e  mov r12,#0x0
0bde60  mov [r8+#0x82],r12
0bde64  LAB_0bde64: cmp r6,#0xd638
0bde68  jmpa cc_NE,0x0bdee0
0bde6c  mov r12,[r8+#0x82]
0bde70  movb RL1,[r8+#0x84]
0bde74  movbz r13,RL1
0bde76  add r12,r13
0bde78  movb RL1,[r8+#0x12]
0bde7c  movbz r13,RL1
0bde7e  sub r12,r13
0bde80  mov r13,#0xff60
0bde84  mov r14,#0xa0
0bde88  calls 0x0a4756
0bde8c  mov [r8+#0x82],r4
0bde90  movb RL1,0xcb19
0bde94  cmpb RL1,0x3c8
0bde98  jmpr cc_UGT,0x0bdec4
0bde9a  mov r12,[r8+#0x82]
0bde9e  mov r13,[r7+#0x2]
0bdea2  movb RL2,[r13]
0bdea4  movbz r13,RL2
0bdea6  cmp r12,r13
0bdea8  jmpr cc_SGT,0x0bdec4
0bdeaa  mov r12,[r7]
0bdeac  movb RL2,[r12]
0bdeae  movbz r12,RL2
0bdeb0  mov r2,[r7+#0x4]
0bdeb4  movb RL2,[r2]
0bdeb6  movbz r13,RL2
0bdeb8  sub r12,r13
0bdeba  movb RL2,[r8+#0x12]
0bdebe  movbz r13,RL2
0bdec0  cmp r12,r13
0bdec2  jmpr cc_SLE,0x0bdee0
0bdec4  LAB_0bdec4: movb RL1,#0x0
0bdec6  movb [r9],RL1
0bdec8  mov r12,#0x0
0bdeca  mov [r8+#0x82],r12
0bdece  jmpr cc_UC,0x0bdee0
0bded0  LAB_0bded0: movb RL1,[r8+#0x85]
0bded4  jmpr cc_NE,0x0bdee0
0bded6  movb RL1,[r8+#0xe6]
0bdeda  jmpr cc_EQ,0x0bdee0
0bdedc  movb RL1,#0x1
0bdede  movb [r9],RL1
0bdee0  LAB_0bdee0: movb RL1,[r8+#0xe6]
0bdee4  movb [r8+#0x85],RL1
0bdee8  mov r12,r8
0bdeea  add r12,#0x42
0bdeee  mov r13,[r12]
0bdef0  jmpa cc_EQ,0x0be0c4
0bdef4  mov [-r0],r12
0bdef6  mov r13,[r7]
0bdef8  movb RL1,[r13]
0bdefa  movbz r12,RL1
0bdefc  mov r13,[r7+#0x2]
0bdf00  movb RL1,[r13]
0bdf02  movbz r13,RL1
0bdf04  calls 0x0a4e94
0bdf08  movb RL1,[r6+#0x4]
0bdf0c  mov r12,[r0+]
0bdf0e  cmpb RL4,RL1
0bdf10  jmpa cc_C,0x0be0c4
0bdf14  movb RL1,[r9]
0bdf16  jmpr cc_EQ,0x0bdf80
0bdf18  mov r9,[r12]
0bdf1a  cmp r9,#0x0
0bdf1c  jmpr cc_SGE,0x0bdf50
0bdf1e  mov r9,#0xff01
0bdf22  mov [r8+#0x44],r9
0bdf26  mov r12,r8
0bdf28  add r12,#0x48
0bdf2c  mov r13,[r12]
0bdf2e  cmp r13,#0x0
0bdf30  jmpr cc_SGE,0x0bdf44
0bdf32  mov r12,[r12]
0bdf34  mov r13,#0xff
0bdf38  calls 0x0a4e2a
0bdf3c  mov [r8+#0x46],r4
0bdf40  jmpa cc_UC,0x0be0ce
0bdf44  LAB_0bdf44: mov r9,#0xff01
0bdf48  mov [r8+#0x46],r9
0bdf4c  jmpa cc_UC,0x0be0ce
0bdf50  LAB_0bdf50: mov r9,#0xff
0bdf54  mov [r8+#0x44],r9
0bdf58  mov r12,r8
0bdf5a  add r12,#0x48
0bdf5e  mov r13,[r12]
0bdf60  cmp r13,#0x0
0bdf62  jmpr cc_SLE,0x0bdf74
0bdf64  mov r12,[r12]
0bdf66  mov r13,r9
0bdf68  calls 0x0a4270
0bdf6c  mov [r8+#0x46],r4
0bdf70  jmpa cc_UC,0x0be0ce
0bdf74  LAB_0bdf74: mov r9,#0xff
0bdf78  mov [r8+#0x46],r9
0bdf7c  jmpa cc_UC,0x0be0ce
0bdf80  LAB_0bdf80: mov r9,r12
0bdf82  mov r12,#0x1c2
0bdf86  mov r13,#0x1d
0bdf8a  movbz r14,0xcb19
0bdf8e  calls 0x0a3002
0bdf92  mov r12,r9
0bdf94  mov [-r0],r12
0bdf96  mov r13,r7
0bdf98  add r13,#0x16
0bdf9c  mov r14,r13
0bdf9e  mov r12,[r14+]
0bdfa0  mov r13,[r14]
0bdfa2  calls 0x0a3168
0bdfa6  movbz r9,RL4
0bdfa8  shl r9,#0x8
0bdfaa  add r9,#0x8000
0bdfae  mov r12,[r0+]
0bdfb0  mov [-r0],r12
0bdfb2  mov r12,#0x1dc
0bdfb6  mov r13,#0x1d
0bdfba  mov r15,r12
0bdfbc  mov r12,[r0]
0bdfbe  mov r14,[r12]
0bdfc0  cmp r14,#0x0
0bdfc2  jmpr cc_SGE,0x0bdfcc
0bdfc4  mov r12,[r0]
0bdfc6  mov r14,[r12]
0bdfc8  neg r14
0bdfca  jmpr cc_UC,0x0bdfd0
0bdfcc  LAB_0bdfcc: mov r12,[r0]
0bdfce  mov r14,[r12]
0bdfd0  LAB_0bdfd0: mov r12,r15
0bdfd2  calls 0x0a3002
0bdfd6  mov r12,[r0+]
0bdfd8  mov [-r0],r12
0bdfda  mov r12,#0x1e5
0bdfde  mov r13,#0x1d
0bdfe2  movbz r14,0xcada
0bdfe6  calls 0x0a3058
0bdfea  mov r12,[r0+]
0bdfec  mov r12,[r12]
0bdfee  cmp r12,#0x0
0bdff0  jmpr cc_SGE,0x0be04e
0bdff2  mov r12,r7
0bdff4  add r12,#0xa
0bdff8  mov r14,r12
0bdffa  mov r12,[r14+]
0bdffc  mov r13,[r14]
0bdffe  calls 0x0a31d8
0be002  movbz r12,RL4
0be004  mov [-r0],r12
0be006  mov r13,r7
0be008  add r13,#0x6
0be00a  mov r14,r13
0be00c  mov r12,[r14+]
0be00e  mov r13,[r14]
0be010  calls 0x0a31d8
0be014  movbz r12,RL4
0be016  mov r13,[r0+]
0be018  calls 0x0a4e2a
0be01c  mov r12,r4
0be01e  mov r13,r9
0be020  mov r14,#0x2000
0be024  calls 0x0a48dc
0be028  mov r9,r4
0be02a  mov r12,r7
0be02c  add r12,#0xa
0be030  mov r14,r12
0be032  mov r12,[r14+]
0be034  mov r13,[r14]
0be036  calls 0x0a31d8
0be03a  movbz r12,RL4
0be03c  add r9,r12
0be03e  neg r9
0be040  mov [r8+#0x44],r9
0be044  mov r9,[r8+#0x48]
0be048  cmp r9,#0x0
0be04a  jmpr cc_SGE,0x0be0ba
0be04c  jmpr cc_UC,0x0be0a8
0be04e  LAB_0be04e: mov r12,r7
0be050  add r12,#0x12
0be054  mov r14,r12
0be056  mov r12,[r14+]
0be058  mov r13,[r14]
0be05a  calls 0x0a31d8
0be05e  movbz r12,RL4
0be060  mov [-r0],r12
0be062  mov r13,r7
0be064  add r13,#0xe
0be068  mov r14,r13
0be06a  mov r12,[r14+]
0be06c  mov r13,[r14]
0be06e  calls 0x0a31d8
0be072  movbz r12,RL4
0be074  mov r13,[r0+]
0be076  calls 0x0a4e2a
0be07a  mov r12,r4
0be07c  mov r13,r9
0be07e  mov r14,#0x2000
0be082  calls 0x0a48dc
0be086  mov r9,r4
0be088  mov r12,r7
0be08a  add r12,#0x12
0be08e  mov r14,r12
0be090  mov r12,[r14+]
0be092  mov r13,[r14]
0be094  calls 0x0a31d8
0be098  movbz r12,RL4
0be09a  add r9,r12
0be09c  mov [r8+#0x44],r9
0be0a0  mov r9,[r8+#0x48]
0be0a4  cmp r9,#0x0
0be0a6  jmpr cc_SLE,0x0be0ba
0be0a8  LAB_0be0a8: mov r12,[r8+#0x48]
0be0ac  mov r13,[r8+#0x44]
0be0b0  calls 0x0a4270
0be0b4  mov [r8+#0x46],r4
0be0b8  jmpr cc_UC,0x0be0ce
0be0ba  LAB_0be0ba: mov r9,[r8+#0x44]
0be0be  mov [r8+#0x46],r9
0be0c2  jmpr cc_UC,0x0be0ce
0be0c4  LAB_0be0c4: mov r9,#0x0
0be0c6  mov [r8+#0x44],r9
0be0ca  mov [r8+#0x46],r9
0be0ce  LAB_0be0ce: mov r12,[r8+#0x40]
0be0d2  mov r13,[r8+#0x46]
0be0d6  calls 0x0a4e2a
0be0da  mov r9,r8
0be0dc  add r9,#0x52
0be0e0  mov [r9],r4
0be0e2  movb RL1,[r8+#0x68]
0be0e6  jmpr cc_NE,0x0be106
0be0e8  mov r12,[r8+#0x38]
0be0ec  jmpr cc_EQ,0x0be106
0be0ee  mov r12,[r9]
0be0f0  cmp r12,#0x0
0be0f2  jmpr cc_SGE,0x0be0fa
0be0f4  movb RL1,[r8+#0x67]
0be0f8  jmpr cc_NE,0x0be106
0be0fa  LAB_0be0fa: mov r12,[r9]
0be0fc  cmp r12,#0x0
0be0fe  jmpr cc_SLT,0x0be120
0be100  movb RL1,[r8+#0x67]
0be104  jmpr cc_NE,0x0be120
0be106  LAB_0be106: mov r12,[r9]
0be108  cmp r12,#0x0
0be10a  jmpr cc_SGE,0x0be112
0be10c  mov r12,[r9]
0be10e  neg r12
0be110  jmpr cc_UC,0x0be114
0be112  LAB_0be112: mov r12,[r9]
0be114  LAB_0be114: mov [r8+#0x5c],r12
0be118  mov r12,#0x0
0be11a  mov [r8+#0x58],r12
0be11e  jmpr cc_UC,0x0be16c
0be120  LAB_0be120: mov r12,r8
0be122  add r12,#0x32
0be126  mov r14,r12
0be128  mov r12,[r14+]
0be12a  mov r13,[r14]
0be12c  mov r14,r8
0be12e  add r14,#0x4
0be130  mov r15,[r14+]
0be132  mov r1,[r14]
0be134  sub r12,r15
0be136  subc r13,r1
0be138  mov r14,#0x75
0be13c  calls 0x0a4528
0be140  mov r12,r8
0be142  add r12,#0x58
0be146  mov [r12],r4
0be148  mov r12,r12
0be14a  mov r12,[r12]
0be14c  mov r13,[r8+#0x4c]
0be150  calls 0x0a4eda
0be154  mov r13,r4
0be156  mov r12,[r9]
0be158  cmp r12,#0x0
0be15a  jmpr cc_SGE,0x0be162
0be15c  mov r12,[r9]
0be15e  neg r12
0be160  jmpr cc_UC,0x0be164
0be162  LAB_0be162: mov r12,[r9]
0be164  LAB_0be164: calls 0x0a4eb2
0be168  mov [r8+#0x5c],r4
0be16c  LAB_0be16c: mov r12,#0x188
0be170  mov r13,#0x1d
0be174  movbz r14,0xcada
0be178  calls 0x0a3002
0be17c  mov r12,#0x1c9
0be180  mov r13,#0x1d
0be184  movbz r14,0xcb19
0be188  calls 0x0a3058
0be18c  mov r12,r8
0be18e  add r12,#0x5c
0be192  mov r13,[r12]
0be194  jmpr cc_EQ,0x0be1d6
0be196  mov [-r0],r12
0be198  mov r13,r7
0be19a  add r13,#0x26
0be19e  mov r14,r13
0be1a0  mov r12,[r14+]
0be1a2  mov r13,[r14]
0be1a4  calls 0x0a31d8
0be1a8  movbz r13,RL4
0be1aa  mov r12,[r0+]
0be1ac  mov r1,r12
0be1ae  cmp r13,[r1]
0be1b0  jmpr cc_ULE,0x0be1e0
0be1b2  mov r12,[r8+#0x38]
0be1b6  jmpr cc_EQ,0x0be1d6
0be1b8  movb RL1,[r8+#0x68]
0be1bc  jmpr cc_NE,0x0be1d6
0be1be  mov r12,[r9]
0be1c0  cmp r12,#0x0
0be1c2  jmpr cc_SGE,0x0be1ca
0be1c4  movb RL1,[r8+#0x67]
0be1c8  jmpr cc_NE,0x0be1d6
0be1ca  LAB_0be1ca: mov r12,[r9]
0be1cc  cmp r12,#0x0
0be1ce  jmpr cc_SLT,0x0be1e0
0be1d0  movb RL1,[r8+#0x67]
0be1d4  jmpr cc_NE,0x0be1e0
0be1d6  LAB_0be1d6: mov r9,#0x0
0be1d8  mov [r8+#0x38],r9
0be1dc  jmpa cc_UC,0x0be27a
0be1e0  LAB_0be1e0: mov r12,[r9]
0be1e2  cmp r12,#0x0
0be1e4  jmpr cc_SGE,0x0be1f8
0be1e6  mov r12,r8
0be1e8  add r12,#0x67
0be1ec  movb RL1,[r12]
0be1ee  movb [r8+#0x66],RL1
0be1f2  movb RL1,#0x0
0be1f4  movb [r12],RL1
0be1f6  jmpr cc_UC,0x0be210
0be1f8  LAB_0be1f8: mov r12,r8
0be1fa  add r12,#0x67
0be1fe  movb RL1,[r12]
0be200  jmpr cc_NE,0x0be206
0be202  movb RL1,#0x1
0be204  jmpr cc_UC,0x0be208
0be206  LAB_0be206: movb RL1,#0x0
0be208  LAB_0be208: movb [r8+#0x66],RL1
0be20c  movb RL1,#0x1
0be20e  movb [r12],RL1
0be210  LAB_0be210: movb RL1,[r8+#0x66]
0be214  jmpr cc_NE,0x0be240
0be216  mov r12,r8
0be218  add r12,#0x4c
0be21c  mov r13,[r12]
0be21e  cmp r13,#0x0
0be220  jmpr cc_SGE,0x0be22c
0be222  mov r12,[r12]
0be224  neg r12
0be226  mov [r8+#0x4e],r12
0be22a  jmpr cc_UC,0x0be232
0be22c  LAB_0be22c: mov r12,[r12]
0be22e  mov [r8+#0x4e],r12
0be232  LAB_0be232: mov r12,[r8+#0x4e]
0be236  movb RL1,[r6+#0x10]
0be23a  movbz r13,RL1
0be23c  cmp r12,r13
0be23e  jmpr cc_ULE,0x0be24a
0be240  LAB_0be240: movb RL1,[r6+#0x10]
0be244  movbz r12,RL1
0be246  mov [r8+#0x4e],r12
0be24a  LAB_0be24a: movb RL1,[r8+#0x67]
0be24e  jmpr cc_EQ,0x0be266
0be250  mov r12,[r9]
0be252  mov r13,[r8+#0x4e]
0be256  calls 0x0a4270
0be25a  mov [r8+#0x3e],r4
0be25e  mov r9,#0x1
0be260  mov [r8+#0x38],r9
0be264  jmpr cc_UC,0x0be27a
0be266  LAB_0be266: mov r12,[r9]
0be268  mov r13,[r8+#0x4e]
0be26c  calls 0x0a4e2a
0be270  mov [r8+#0x3e],r4
0be274  mov r9,#0x2
0be276  mov [r8+#0x38],r9
0be27a  LAB_0be27a: mov r9,r8
0be27c  add r9,#0x4
0be27e  mov r12,[r9+]
0be280  mov r13,[r9]
0be282  mov r9,r8
0be284  add r9,#0x26
0be288  mov [r9+#0x2],r13
0be28c  mov [r9],r12
0be28e  mov r12,r8
0be290  add r12,#0x36
0be294  mov r9,[r12]
0be296  jmpr cc_EQ,0x0be2a8
0be298  cmp r9,#0x1
0be29a  jmpr cc_EQ,0x0be2b0
0be29c  cmp r9,#0x2
0be29e  jmpr cc_EQ,0x0be2b0
0be2a0  cmp r9,#0x3
0be2a2  jmpr cc_EQ,0x0be2f4
0be2a4  jmpa cc_UC,0x0be31c
0be2a8  LAB_0be2a8: mov r9,[r8+#0x38]
0be2ac  jmpr cc_NE,0x0be2e0
0be2ae  jmpr cc_UC,0x0be30e
0be2b0  LAB_0be2b0: mov r9,[r8+#0x38]
0be2b4  jmpr cc_NE,0x0be2e0
0be2b6  mov r9,[r12]
0be2b8  cmp r9,#0x1
0be2ba  jmpr cc_NE,0x0be320
0be2bc  mov r9,[r8+#0x5a]
0be2c0  mov r13,0xd67a
0be2c4  sub r13,r9
0be2c6  movb RL1,[r8+#0x6d]
0be2ca  movbz r9,RL1
0be2cc  mov r14,r9
0be2ce  shl r14,#0x2
0be2d0  sub r14,r9
0be2d2  shl r14,#0x6
0be2d4  shr r14,#0x7
0be2d6  cmp r13,r14
0be2d8  jmpr cc_C,0x0be320
0be2da  mov r9,#0x2
0be2dc  mov [r12],r9
0be2de  jmpr cc_UC,0x0be320
0be2e0  LAB_0be2e0: mov r9,r12
0be2e2  mov r12,r8
0be2e4  add r12,#0x2e
0be2e8  calls 0x096634
0be2ec  mov r12,r9
0be2ee  mov r9,#0x3
0be2f0  mov [r12],r9
0be2f2  jmpr cc_UC,0x0be320
0be2f4  LAB_0be2f4: mov r9,r8
0be2f6  add r9,#0x4
0be2f8  mov r13,[r9+]
0be2fa  mov r14,[r9]
0be2fc  mov r9,r8
0be2fe  add r9,#0x2e
0be302  mov [r9+#0x2],r14
0be306  mov [r9],r13
0be308  mov r9,[r8+#0x38]
0be30c  jmpr cc_NE,0x0be320
0be30e  LAB_0be30e: mov r9,0xd67a
0be312  mov [r8+#0x5a],r9
0be316  mov r9,#0x1
0be318  mov [r12],r9
0be31a  jmpr cc_UC,0x0be320
0be31c  LAB_0be31c: mov r9,#0x0
0be31e  mov [r12],r9
0be320  LAB_0be320: mov r9,[r8+#0x38]
0be324  jmpa cc_NE,0x0be396
0be328  mov r9,#0x0
0be32a  mov [r8+#0x54],r9
0be32e  mov r12,r8
0be330  add r12,#0x7d
0be334  movb RL6,[r12]
0be336  jmpr cc_EQ,0x0be348
0be338  movb RL6,[r8+#0x7f]
0be33c  movb RL7,[r8+#0xf0]
0be340  cmpb RL6,RL7
0be342  jmpr cc_EQ,0x0be348
0be344  movb RL6,#0x0
0be346  movb [r12],RL6
0be348  LAB_0be348: cmp r8,#0xd40c
0be34c  jmpr cc_NE,0x0be36e
0be34e  atomic #0x1
0be350  atomic #0x1
0be352  bfldh 0xff22,#0xf0,#0x0
0be356  extr #0x1
0be358  mov 0xff66,#0x0
0be35c  movb 0xcddb,0xff1c
0be360  movb RL6,#0x1
0be362  movb 0xcddd,RL6
0be366  atomic #0x1
0be368  extr #0x1
0be36a  mov 0xff66,#0xd5
0be36e  LAB_0be36e: cmp r8,#0xd540
0be372  jmpa cc_NE,0x0be5b0
0be376  atomic #0x1
0be378  atomic #0x1
0be37a  bfldl 0xff56,#0x0,#0xf0
0be37e  mov 0xff8a,#0x0
0be382  movb 0xcde0,0xff1c
0be386  movb RL6,#0x1
0be388  movb 0xcde2,RL6
0be38c  atomic #0x1
0be38e  mov 0xff8a,#0xd4
0be392  jmpa cc_UC,0x0be5b0
0be396  LAB_0be396: mov r9,[r8+#0x3e]
0be39a  cmp r9,#0x0
0be39c  jmpr cc_SGE,0x0be3a6
0be39e  mov r12,[r8+#0x3e]
0be3a2  neg r12
0be3a4  jmpr cc_UC,0x0be3aa
0be3a6  LAB_0be3a6: mov r12,[r8+#0x3e]
0be3aa  LAB_0be3aa: mov r13,[r8+#0x58]
0be3ae  calls 0x0a4eb2
0be3b2  mov r9,r4
0be3b4  mov r12,[r7]
0be3b6  movb RL1,[r12]
0be3b8  movbz r12,RL1
0be3ba  mov r13,[r7+#0x2]
0be3be  movb RL1,[r13]
0be3c0  movbz r13,RL1
0be3c2  calls 0x0a4e94
0be3c6  movb RL1,[r8+#0x12]
0be3ca  cmpb RL4,RL1
0be3cc  jmpr cc_NC,0x0be41c
0be3ce  mov r1,[r7]
0be3d0  movb RL2,[r8+#0x61]
0be3d4  cmpb RL2,[r1]
0be3d6  jmpr cc_NE,0x0be41c
0be3d8  mov r12,#0x1d2
0be3dc  mov r13,#0x1d
0be3e0  movbz r14,0xc1e1
0be3e4  calls 0x0a3002
0be3e8  mov r12,#0x1d7
0be3ec  mov r13,#0x1d
0be3f0  movbz r14,0xcd3a
0be3f4  calls 0x0a3058
0be3f8  add r7,#0x2a
0be3fc  mov r12,[r7+]
0be3fe  mov r13,[r7]
0be400  calls 0x0a31d8
0be404  movbz r13,RL4
0be406  mov r12,r9
0be408  calls 0x0a42e6
0be40c  mov r12,r4
0be40e  mov r13,#0x75
0be412  calls 0x0a4bfa
0be416  mov [r8+#0x54],r4
0be41a  jmpr cc_UC,0x0be42a
0be41c  LAB_0be41c: mov r12,r9
0be41e  mov r13,#0x75
0be422  calls 0x0a4bfa
0be426  mov [r8+#0x54],r4
0be42a  LAB_0be42a: mov r9,[r8+#0x54]
0be42e  cmp r9,0x75c
0be432  jmpr cc_ULE,0x0be454
0be434  movb RL7,#0x0
0be436  movb [r8+#0x7e],RL7
0be43a  mov r12,r8
0be43c  add r12,#0x7d
0be440  movb RL1,[r12]
0be442  jmpr cc_EQ,0x0be45e
0be444  movb RL1,[r8+#0x7f]
0be448  movb RL2,[r8+#0xf0]
0be44c  cmpb RL1,RL2
0be44e  jmpr cc_EQ,0x0be45e
0be450  movb [r12],RL7
0be452  jmpr cc_UC,0x0be45e
0be454  LAB_0be454: movb RL7,#0x1
0be456  movb [r8+#0x7d],RL7
0be45a  movb [r8+#0x7e],RL7
0be45e  LAB_0be45e: movb RL7,#0x0
0be460  movb [r8+#0x6e],RL7
0be464  mov r9,[r8+#0x38]
0be468  cmp r9,#0x1
0be46a  jmpr cc_NE,0x0be498
0be46c  movb RL1,[r8+#0x7e]
0be470  jmpr cc_NE,0x0be47c
0be472  movb RL1,[r6+#0x14]
0be476  movb [r6+#0x11],RL1
0be47a  jmpr cc_UC,0x0be4c2
0be47c  LAB_0be47c: cmp r6,#0xd504
0be480  jmpr cc_NE,0x0be488
0be482  movb RL7,#0x0
0be484  movb [r6+#0x11],RL7
0be488  LAB_0be488: cmp r6,#0xd638
0be48c  jmpr cc_NE,0x0be4c2
0be48e  movb RL7,#0xff
0be492  movb [r6+#0x11],RL7
0be496  jmpr cc_UC,0x0be4c2
0be498  LAB_0be498: movb RL7,[r8+#0x7e]
0be49c  jmpr cc_NE,0x0be4a8
0be49e  movb RL7,[r6+#0x15]
0be4a2  movb [r6+#0x11],RL7
0be4a6  jmpr cc_UC,0x0be4c2
0be4a8  LAB_0be4a8: cmp r6,#0xd504
0be4ac  jmpr cc_NE,0x0be4b6
0be4ae  movb RL7,#0xff
0be4b2  movb [r6+#0x11],RL7
0be4b6  LAB_0be4b6: cmp r6,#0xd638
0be4ba  jmpr cc_NE,0x0be4c2
0be4bc  movb RL7,#0x0
0be4be  movb [r6+#0x11],RL7
0be4c2  LAB_0be4c2: cmp r8,#0xd40c
0be4c6  jmpa cc_NE,0x0be53c
0be4ca  atomic #0x1
0be4cc  atomic #0x1
0be4ce  bfldh 0xff22,#0xf0,#0x0
0be4d2  extr #0x1
0be4d4  mov 0xff66,#0x0
0be4d8  movb RL6,#0x1
0be4da  movb 0xcddb,RL6
0be4de  movb 0xcddc,0xff1c
0be4e2  mov r9,0xd460
0be4e6  mov 0xf93e,r9
0be4ea  mov r7,0xd3fe
0be4ee  cmp r7,#0x2
0be4f0  jmpr cc_C,0x0be52e
0be4f2  mov r4,#0xdc6c
0be4f6  mov r5,#0x2
0be4f8  mov r10,r7
0be4fa  mov r11,#0x0
0be4fc  calls 0x0dfe54
0be500  mov 0xf942,r4
0be504  movbz r12,0xd515
0be508  shl r12,#0x8
0be50a  cmp r12,#0xff00
0be50e  jmpr cc_NE,0x0be51a
0be510  mov r12,#0xff00
0be514  mov 0xf940,r12
0be518  jmpr cc_UC,0x0be52e
0be51a  LAB_0be51a: mov r9,0xf942
0be51e  mulu r9,r12
0be520  mov r6,0xfe0c
0be524  mov r9,r6
0be526  mov r6,0xff1c
0be52a  mov 0xf940,r9
0be52e  LAB_0be52e: movb RL6,#0x1
0be530  movb 0xcddd,RL6
0be534  atomic #0x1
0be536  extr #0x1
0be538  mov 0xff66,#0xd5
0be53c  LAB_0be53c: cmp r8,#0xd540
0be540  jmpr cc_NE,0x0be5b0
0be542  atomic #0x1
0be544  atomic #0x1
0be546  bfldl 0xff56,#0x0,#0xf0
0be54a  mov 0xff8a,#0x0
0be54e  movb RL6,#0x1
0be550  movb 0xcde0,RL6
0be554  movb 0xcde1,0xff1c
0be558  mov r9,0xd594
0be55c  mov 0xf950,r9
0be560  mov r7,0xd3fe
0be564  cmp r7,#0x2
0be566  jmpr cc_C,0x0be5a4
0be568  mov r4,#0xdc6c
0be56c  mov r5,#0x2
0be56e  mov r10,r7
0be570  mov r11,#0x0
0be572  calls 0x0dfe54
0be576  mov 0xf954,r4
0be57a  movbz r12,0xd649
0be57e  shl r12,#0x8
0be580  cmp r12,#0xff00
0be584  jmpr cc_NE,0x0be590
0be586  mov r12,#0xff00
0be58a  mov 0xf952,r12
0be58e  jmpr cc_UC,0x0be5a4
0be590  LAB_0be590: mov r9,0xf954
0be594  mulu r9,r12
0be596  mov r6,0xfe0c
0be59a  mov r9,r6
0be59c  mov r6,0xff1c
0be5a0  mov 0xf952,r9
0be5a4  LAB_0be5a4: movb RL6,#0x1
0be5a6  movb 0xcde2,RL6
0be5aa  atomic #0x1
0be5ac  mov 0xff8a,#0xd4
0be5b0  LAB_0be5b0: movb RL6,0xd3ec
0be5b4  movb [r8+#0x6a],RL6
0be5b8  movb RL6,[r8+#0xf0]
0be5bc  movb [r8+#0x7f],RL6
0be5c0  movb RL6,[r8+#0x12]
0be5c4  movb [r8+#0x84],RL6
0be5c8  mov r6,[r0+]
0be5ca  mov r7,[r0+]
0be5cc  mov r8,[r0+]
0be5ce  mov r9,[r0+]
0be5d0  rets
*/
