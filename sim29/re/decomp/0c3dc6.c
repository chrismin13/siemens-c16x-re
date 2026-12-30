// lam_adapt_core @ 0c3dc6  (1916 bytes)

/* 1916B long-term fuel trim (LTFT) engine: learns idle additive (0xCE3A/0xCE3E) & part-load mult
   (0xCE46/0xCE48/0xCE4A) trims via 5x5 maps 0x9327C/0x93288 & 6-pt curves 0x93294/0x9329C */

void lam_adapt_core(void)

{
  short sVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  short sVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  ushort uVar9;
  ushort uVar10;
  undefined4 uVar11;
  
  sVar1 = v_lam_bank_ptr;
  uVar9 = v_lam_cl_flags;
  if ((uVar9 & 2) == 0) {
    *(undefined2 *)((uint3)(sVar1 + 0x10U & 0x3fff) + 0xf0000) = 0;
  }
  else {
    uVar9 = sVar1 + 0x10;
    switch(*(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000)) {
    case 0:
      *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 1;
    case 1:
      bVar2 = v_rpm_u8;
      if ((bVar2 < DAT_0f1bee) && (uVar10 = v_fuel_mass_final, uVar10 < DAT_0f1bf4)) {
        *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 4;
      }
      else {
        bVar2 = v_rpm_u8;
        if ((((DAT_0f1bf2 < bVar2) && (bVar2 < DAT_0f1bf1)) &&
            (uVar10 = v_fuel_mass_final, DAT_0f1c00 < uVar10)) && (uVar10 < DAT_0f1bfe)) {
          *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 2;
        }
        else {
          bVar2 = v_rpm_u8;
          if (((DAT_0f1bf0 < bVar2) && (bVar2 < DAT_0f1bef)) &&
             ((uVar10 = v_fuel_mass_final, DAT_0f1bfa < uVar10 && (uVar10 < DAT_0f1bf8)))) {
            *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 3;
          }
        }
      }
      break;
    case 2:
      bVar2 = v_rpm_u8;
      if ((((bVar2 < DAT_0f1bf2) || (DAT_0f1bf1 < bVar2)) ||
          (uVar10 = v_fuel_mass_final, uVar10 < DAT_0f1c00)) || (DAT_0f1bfe < uVar10)) {
        *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 1;
      }
      else {
        uVar10 = v_evap_flags_fd2a;
        if ((((uVar10 & 0x4000) != 0) && (uVar10 = v_lam_cl_flags, (uVar10 & 1) != 0)) &&
           ((uVar10 = v_lam_cl_flags, (uVar10 & 0x20) != 0 &&
            (uVar10 = v_lam_flags_a, (uVar10 & 0x80) != 0)))) {
          *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 5;
          *(undefined1 *)((uint3)(sVar1 + 0x2eU & 0x3fff) + 0xf0000) = 0;
        }
      }
      break;
    case 3:
      bVar2 = v_rpm_u8;
      if (((bVar2 < DAT_0f1bf0) || (DAT_0f1bef < bVar2)) ||
         ((uVar10 = v_fuel_mass_final, uVar10 < DAT_0f1bfa || (DAT_0f1bf8 < uVar10)))) {
        *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 1;
      }
      else {
        uVar10 = v_evap_flags_fd2a;
        if ((uVar10 & 0x4000) != 0) {
          uVar10 = v_knk_flags_b;
          v_knk_flags_b = uVar10 & 0xfbff;
          uVar10 = v_lam_cl_flags;
          if ((((uVar10 & 1) != 0) && (uVar10 = v_lam_cl_flags, (uVar10 & 0x20) != 0)) &&
             (uVar10 = v_lam_flags_a, (uVar10 & 0x80) != 0)) {
            *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 6;
            *(undefined1 *)((uint3)(sVar1 + 0x2eU & 0x3fff) + 0xf0000) = 0;
          }
        }
      }
      break;
    case 4:
      bVar2 = v_rpm_u8;
      if ((DAT_0f1bee < bVar2) || (uVar10 = v_fuel_mass_final, DAT_0f1bf4 < uVar10)) {
        *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 1;
      }
      else {
        uVar10 = v_evap_flags_fd2a;
        if (((uVar10 & 0x4000) != 0) &&
           (((uVar10 = v_lam_cl_flags, (uVar10 & 1) != 0 &&
             (uVar10 = v_lam_cl_flags, (uVar10 & 0x20) != 0)) &&
            (uVar10 = v_lam_flags_a, (uVar10 & 0x80) != 0)))) {
          *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 7;
          *(undefined1 *)((uint3)(sVar1 + 0x2eU & 0x3fff) + 0xf0000) = 0;
        }
      }
      break;
    case 5:
      bVar2 = v_rpm_u8;
      if ((((bVar2 < DAT_0f1bf2) || (DAT_0f1bf1 < bVar2)) ||
          (uVar10 = v_fuel_mass_final, uVar10 < DAT_0f1c00)) || (DAT_0f1bfe < uVar10)) {
        *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 1;
      }
      else {
        uVar10 = v_evap_flags_fd2a;
        if ((((uVar10 & 0x4000) == 0) || (uVar10 = v_lam_cl_flags, (uVar10 & 1) == 0)) ||
           ((uVar10 = v_lam_cl_flags, (uVar10 & 0x20) == 0 ||
            (uVar10 = v_lam_flags_a, (uVar10 & 0x80) == 0)))) {
          *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 2;
        }
      }
      break;
    case 6:
      bVar2 = v_rpm_u8;
      if (((bVar2 < DAT_0f1bf0) || (DAT_0f1bef < bVar2)) ||
         ((uVar10 = v_fuel_mass_final, uVar10 < DAT_0f1bfa || (DAT_0f1bf8 < uVar10)))) {
        *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 1;
      }
      else {
        uVar10 = v_evap_flags_fd2a;
        if ((((uVar10 & 0x4000) == 0) || (uVar10 = v_lam_cl_flags, (uVar10 & 1) == 0)) ||
           ((uVar10 = v_lam_cl_flags, (uVar10 & 0x20) == 0 ||
            (uVar10 = v_lam_flags_a, (uVar10 & 0x80) == 0)))) {
          *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 3;
        }
      }
      break;
    case 7:
      bVar2 = v_rpm_u8;
      if ((DAT_0f1bee < bVar2) || (uVar10 = v_fuel_mass_final, DAT_0f1bf4 < uVar10)) {
        *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 1;
      }
      else {
        uVar10 = v_evap_flags_fd2a;
        if (((uVar10 & 0x4000) == 0) ||
           (((uVar10 = v_lam_cl_flags, (uVar10 & 1) == 0 ||
             (uVar10 = v_lam_cl_flags, (uVar10 & 0x20) == 0)) ||
            (uVar10 = v_lam_flags_a, (uVar10 & 0x80) == 0)))) {
          *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 4;
        }
      }
      break;
    default:
      *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 0;
    }
  }
  switch(*(undefined2 *)((uint3)(sVar1 + 0x10U & 0x3fff) + 0xf0000)) {
  case 0:
    uVar9 = v_knk_flags_b;
    v_knk_flags_b = uVar9 & 0xefff;
    uVar9 = v_knk_flags_b;
    v_knk_flags_b = uVar9 & 0xf7ff;
    break;
  case 1:
    uVar9 = lib_step1d_u16_x16(0x72a4,*(short *)((uint3)(sVar1 + 0x18U & 0x3fff) + 0xf0000) +
                                      -0x8000);
    uVar10 = lib_step1d_u16_x16(0x72ac,*(short *)((uint3)(sVar1 + 0x24U & 0x3fff) + 0xf0000) +
                                       -0x8000);
    uVar4 = lib_step1d_u16_x16(0x72b4,*(short *)((uint3)(sVar1 + 0x26U & 0x3fff) + 0xf0000) +
                                      -0x8000);
    if (uVar10 < uVar9) {
      if (uVar4 < uVar9) {
        *(ushort *)((uint3)(sVar1 + 0x2aU & 0x3fff) + 0xf0000) = uVar9;
      }
      else if (uVar4 < uVar10) {
        *(ushort *)((uint3)(sVar1 + 0x2aU & 0x3fff) + 0xf0000) = uVar10;
      }
      else {
        *(ushort *)((uint3)(sVar1 + 0x2aU & 0x3fff) + 0xf0000) = uVar4;
      }
    }
    else if (uVar4 < uVar10) {
      *(ushort *)((uint3)(sVar1 + 0x2aU & 0x3fff) + 0xf0000) = uVar10;
    }
    else {
      *(ushort *)((uint3)(sVar1 + 0x2aU & 0x3fff) + 0xf0000) = uVar4;
    }
    uVar9 = v_knk_flags_b;
    v_knk_flags_b = uVar9 & 0xefff;
    uVar9 = v_knk_flags_b;
    v_knk_flags_b = uVar9 & 0xf7ff;
    break;
  case 2:
    uVar8 = lib_step1d_u16_x16(0x72ac,*(short *)((uint3)(sVar1 + 0x24U & 0x3fff) + 0xf0000) +
                                      -0x8000);
    *(undefined2 *)((uint3)(sVar1 + 0x2aU & 0x3fff) + 0xf0000) = uVar8;
    uVar9 = v_knk_flags_b;
    v_knk_flags_b = uVar9 | 0x1000;
    uVar9 = v_knk_flags_b;
    v_knk_flags_b = uVar9 & 0xfbff;
    uVar9 = v_evap_flags_fd2a;
    if (((uVar9 & 0x4000) == 0) || (DAT_0f2291 == '\0')) {
      uVar9 = v_knk_flags_b;
      v_knk_flags_b = uVar9 & 0xf7ff;
    }
    else {
      uVar9 = v_knk_flags_b;
      v_knk_flags_b = uVar9 | 0x800;
    }
    break;
  case 3:
    uVar8 = lib_step1d_u16_x16(0x72b4,*(short *)((uint3)(sVar1 + 0x26U & 0x3fff) + 0xf0000) +
                                      -0x8000);
    *(undefined2 *)((uint3)(sVar1 + 0x2aU & 0x3fff) + 0xf0000) = uVar8;
    uVar9 = v_knk_flags_b;
    v_knk_flags_b = uVar9 | 0x1000;
    uVar9 = v_knk_flags_b;
    v_knk_flags_b = uVar9 & 0xfbff;
    uVar9 = v_evap_flags_fd2a;
    if (((uVar9 & 0x4000) == 0) || (DAT_0f2290 == '\0')) {
      uVar9 = v_knk_flags_b;
      v_knk_flags_b = uVar9 & 0xf7ff;
    }
    else {
      uVar9 = v_knk_flags_b;
      v_knk_flags_b = uVar9 | 0x800;
    }
    break;
  case 4:
    uVar8 = lib_step1d_u16_x16(0x72a4,*(short *)((uint3)(sVar1 + 0x18U & 0x3fff) + 0xf0000) +
                                      -0x8000);
    *(undefined2 *)((uint3)(sVar1 + 0x2aU & 0x3fff) + 0xf0000) = uVar8;
    uVar9 = v_knk_flags_b;
    v_knk_flags_b = uVar9 | 0x1000;
    uVar9 = v_knk_flags_b;
    v_knk_flags_b = uVar9 & 0xfbff;
    uVar9 = v_evap_flags_fd2a;
    if (((uVar9 & 0x4000) == 0) || (DAT_0f228f == '\0')) {
      uVar9 = v_knk_flags_b;
      v_knk_flags_b = uVar9 & 0xf7ff;
    }
    else {
      uVar9 = v_knk_flags_b;
      v_knk_flags_b = uVar9 | 0x800;
    }
    break;
  case 5:
    uVar9 = v_lam_adapt_flags;
    if (((uVar9 & 2) == 0) &&
       (*(char *)((uint3)(sVar1 + 0x2fU & 0x3fff) + 0xf0000) !=
        *(char *)((uint3)(sVar1 + 0x30U & 0x3fff) + 0xf0000))) {
      uVar9 = sVar1 + 0x2e;
      if (*(char *)((uint3)(uVar9 & 0x3fff) + 0xf0000) != -1) {
        *(char *)((uint3)(uVar9 & 0x3fff) + 0xf0000) =
             *(char *)((uint3)(uVar9 & 0x3fff) + 0xf0000) + '\x01';
      }
      bVar2 = DAT_00e247;
      if (bVar2 <= *(byte *)((uint3)(uVar9 & 0x3fff) + 0xf0000)) {
        uVar3 = DAT_00e246;
        uVar8 = lib_mul_s16_u8_shr8(*(undefined2 *)((uint3)(sVar1 + 10U & 0x3fff) + 0xf0000),uVar3);
        *(undefined2 *)((uint3)(sVar1 + 0x28U & 0x3fff) + 0xf0000) = uVar8;
        *(undefined2 *)((uint3)(sVar1 + 0x24U & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(sVar1 + 0x28U & 0x3fff) + 0xf0000);
        sVar5 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar1 + 0x20U & 0x3fff) + 0xf0000),
                                *(undefined2 *)((uint3)(sVar1 + 0x24U & 0x3fff) + 0xf0000));
        if (sVar5 < DAT_0f1be0) {
          *(short *)((uint3)(sVar1 + 0x20U & 0x3fff) + 0xf0000) = DAT_0f1be0;
          uVar9 = v_lam_adapt_flags;
          v_lam_adapt_flags = uVar9 | 0x80;
        }
        else if (DAT_0f1bde < sVar5) {
          *(short *)((uint3)(sVar1 + 0x20U & 0x3fff) + 0xf0000) = DAT_0f1bde;
          uVar9 = v_lam_adapt_flags;
          v_lam_adapt_flags = uVar9 | 0x80;
        }
        else {
          *(short *)((uint3)(sVar1 + 0x20U & 0x3fff) + 0xf0000) = sVar5;
          uVar9 = v_lam_adapt_flags;
          v_lam_adapt_flags = uVar9 & 0xff7f;
        }
        uVar9 = v_lam_adapt_flags;
        v_lam_adapt_flags = uVar9 | 2;
      }
    }
    *(undefined1 *)((uint3)(sVar1 + 0x30U & 0x3fff) + 0xf0000) =
         *(undefined1 *)((uint3)(sVar1 + 0x2fU & 0x3fff) + 0xf0000);
    uVar8 = lib_step1d_u16_x16(0x72ac,*(short *)((uint3)(sVar1 + 0x24U & 0x3fff) + 0xf0000) +
                                      -0x8000);
    *(undefined2 *)((uint3)(sVar1 + 0x2aU & 0x3fff) + 0xf0000) = uVar8;
    break;
  case 6:
    uVar9 = v_lam_adapt_flags;
    if (((uVar9 & 2) == 0) &&
       (*(char *)((uint3)(sVar1 + 0x2fU & 0x3fff) + 0xf0000) !=
        *(char *)((uint3)(sVar1 + 0x30U & 0x3fff) + 0xf0000))) {
      uVar9 = sVar1 + 0x2e;
      if (*(char *)((uint3)(uVar9 & 0x3fff) + 0xf0000) != -1) {
        *(char *)((uint3)(uVar9 & 0x3fff) + 0xf0000) =
             *(char *)((uint3)(uVar9 & 0x3fff) + 0xf0000) + '\x01';
      }
      bVar2 = DAT_00e247;
      if (bVar2 <= *(byte *)((uint3)(uVar9 & 0x3fff) + 0xf0000)) {
        uVar3 = DAT_00e246;
        uVar8 = lib_mul_s16_u8_shr8(*(undefined2 *)((uint3)(sVar1 + 10U & 0x3fff) + 0xf0000),uVar3);
        *(undefined2 *)((uint3)(sVar1 + 0x28U & 0x3fff) + 0xf0000) = uVar8;
        *(undefined2 *)((uint3)(sVar1 + 0x26U & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(sVar1 + 0x28U & 0x3fff) + 0xf0000);
        sVar5 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar1 + 0x22U & 0x3fff) + 0xf0000),
                                *(undefined2 *)((uint3)(sVar1 + 0x26U & 0x3fff) + 0xf0000));
        if (sVar5 < DAT_0f1bdc) {
          *(short *)((uint3)(sVar1 + 0x22U & 0x3fff) + 0xf0000) = DAT_0f1bdc;
          uVar9 = v_lam_adapt_flags;
          v_lam_adapt_flags = uVar9 | 0x100;
        }
        else if (DAT_0f1bda < sVar5) {
          *(short *)((uint3)(sVar1 + 0x22U & 0x3fff) + 0xf0000) = DAT_0f1bda;
          uVar9 = v_lam_adapt_flags;
          v_lam_adapt_flags = uVar9 | 0x100;
        }
        else {
          *(short *)((uint3)(sVar1 + 0x22U & 0x3fff) + 0xf0000) = sVar5;
          uVar9 = v_lam_adapt_flags;
          v_lam_adapt_flags = uVar9 & 0xfeff;
        }
        uVar9 = v_lam_adapt_flags;
        v_lam_adapt_flags = uVar9 | 2;
      }
    }
    *(undefined1 *)((uint3)(sVar1 + 0x30U & 0x3fff) + 0xf0000) =
         *(undefined1 *)((uint3)(sVar1 + 0x2fU & 0x3fff) + 0xf0000);
    uVar8 = lib_step1d_u16_x16(0x72b4,*(short *)((uint3)(sVar1 + 0x26U & 0x3fff) + 0xf0000) +
                                      -0x8000);
    *(undefined2 *)((uint3)(sVar1 + 0x2aU & 0x3fff) + 0xf0000) = uVar8;
    break;
  case 7:
    uVar9 = v_lam_adapt_flags;
    if (((uVar9 & 2) == 0) &&
       (*(char *)((uint3)(sVar1 + 0x2fU & 0x3fff) + 0xf0000) !=
        *(char *)((uint3)(sVar1 + 0x30U & 0x3fff) + 0xf0000))) {
      uVar9 = sVar1 + 0x2e;
      if (*(char *)((uint3)(uVar9 & 0x3fff) + 0xf0000) != -1) {
        *(char *)((uint3)(uVar9 & 0x3fff) + 0xf0000) =
             *(char *)((uint3)(uVar9 & 0x3fff) + 0xf0000) + '\x01';
      }
      bVar2 = DAT_00e247;
      if (bVar2 <= *(byte *)((uint3)(uVar9 & 0x3fff) + 0xf0000)) {
        uVar3 = DAT_00e246;
        uVar8 = lib_mul_s16_u8_shr8(*(undefined2 *)((uint3)(sVar1 + 10U & 0x3fff) + 0xf0000),uVar3);
        *(undefined2 *)((uint3)(sVar1 + 0x28U & 0x3fff) + 0xf0000) = uVar8;
        uVar8 = v_fuel_mass_final;
        uVar11 = lib_mul_s16_u16_s32(*(undefined2 *)((uint3)(sVar1 + 0x28U & 0x3fff) + 0xf0000),
                                     uVar8);
        lib_rt_ashr_s32_mem();
        uVar8 = lib_s32_to_s16_sat((short)uVar11,(short)((uint)uVar11 >> 0x10));
        uVar8 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar1 + 0x1aU & 0x3fff) + 0xf0000),uVar8);
        *(undefined2 *)((uint3)(sVar1 + 0x1aU & 0x3fff) + 0xf0000) = uVar8;
        uVar9 = lib_abs_s16(*(undefined2 *)((uint3)(sVar1 + 0x1aU & 0x3fff) + 0xf0000));
        if (uVar9 < 0x40) {
          *(undefined2 *)((uint3)(sVar1 + 0x18U & 0x3fff) + 0xf0000) = 0;
        }
        else {
          *(short *)((uint3)(sVar1 + 0x18U & 0x3fff) + 0xf0000) =
               *(short *)((uint3)(sVar1 + 0x1aU & 0x3fff) + 0xf0000) / 0x40;
        }
        if (*(short *)((uint3)(sVar1 + 0x18U & 0x3fff) + 0xf0000) != 0) {
          sVar5 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar1 + 0x16U & 0x3fff) + 0xf0000),
                                  *(undefined2 *)((uint3)(sVar1 + 0x18U & 0x3fff) + 0xf0000));
          if (sVar5 < DAT_0f1bd6) {
            *(short *)((uint3)(sVar1 + 0x16U & 0x3fff) + 0xf0000) = DAT_0f1bd6;
            uVar9 = v_lam_adapt_flags;
            v_lam_adapt_flags = uVar9 | 0x200;
          }
          else if (DAT_0f1bd4 < sVar5) {
            *(short *)((uint3)(sVar1 + 0x16U & 0x3fff) + 0xf0000) = DAT_0f1bd4;
            uVar9 = v_lam_adapt_flags;
            v_lam_adapt_flags = uVar9 | 0x200;
          }
          else {
            *(short *)((uint3)(sVar1 + 0x16U & 0x3fff) + 0xf0000) = sVar5;
            uVar9 = v_lam_adapt_flags;
            v_lam_adapt_flags = uVar9 & 0xfdff;
          }
          *(undefined2 *)((uint3)(sVar1 + 0x1aU & 0x3fff) + 0xf0000) = 0;
          uVar9 = v_lam_adapt_flags;
          v_lam_adapt_flags = uVar9 | 2;
        }
      }
    }
    *(undefined1 *)((uint3)(sVar1 + 0x30U & 0x3fff) + 0xf0000) =
         *(undefined1 *)((uint3)(sVar1 + 0x2fU & 0x3fff) + 0xf0000);
    uVar8 = lib_step1d_u16_x16(0x72a4,*(short *)((uint3)(sVar1 + 0x18U & 0x3fff) + 0xf0000) +
                                      -0x8000);
    *(undefined2 *)((uint3)(sVar1 + 0x2aU & 0x3fff) + 0xf0000) = uVar8;
  }
  uVar9 = v_fuel_mass_final;
  if (uVar9 < DAT_0f1bfc) {
    *(undefined2 *)((uint3)(sVar1 + 0x1cU & 0x3fff) + 0xf0000) =
         *(undefined2 *)((uint3)(sVar1 + 0x20U & 0x3fff) + 0xf0000);
  }
  else {
    uVar9 = v_fuel_mass_final;
    if (DAT_0f1bf6 < uVar9) {
      *(undefined2 *)((uint3)(sVar1 + 0x1cU & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(sVar1 + 0x22U & 0x3fff) + 0xf0000);
    }
    else {
      uVar6 = lib_sub_sat_u16(DAT_0f1bf6,DAT_0f1bfc);
      uVar7 = lib_sub_sat_s16(*(undefined2 *)((uint3)(sVar1 + 0x22U & 0x3fff) + 0xf0000),
                              *(undefined2 *)((uint3)(sVar1 + 0x20U & 0x3fff) + 0xf0000));
      uVar8 = v_fuel_mass_final;
      uVar8 = lib_sub_sat_u16(uVar8,DAT_0f1bfc);
      uVar8 = lib_muldiv_u16_s16_u16_rnd_sat(uVar8,uVar7,uVar6);
      uVar8 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar1 + 0x20U & 0x3fff) + 0xf0000),uVar8);
      *(undefined2 *)((uint3)(sVar1 + 0x1cU & 0x3fff) + 0xf0000) = uVar8;
    }
  }
  bVar2 = v_ect;
  if (DAT_0f1c07 < bVar2) {
    uVar3 = v_rpm_u8;
    uVar3 = lib_map1d_u8_x8(0x7294,uVar3);
    uVar8 = lib_mul_s16_u8_shr8(*(undefined2 *)((uint3)(sVar1 + 0x16U & 0x3fff) + 0xf0000),uVar3);
    *(undefined2 *)((uint3)(sVar1 + 0x12U & 0x3fff) + 0xf0000) = uVar8;
    uVar3 = v_rpm_u8;
    uVar3 = lib_map1d_u8_x8(0x729c,uVar3);
    uVar8 = lib_mul_s16_u8_shr8(*(undefined2 *)((uint3)(sVar1 + 0x1cU & 0x3fff) + 0xf0000),uVar3);
    *(undefined2 *)((uint3)(sVar1 + 0x1eU & 0x3fff) + 0xf0000) = uVar8;
  }
  else {
    uVar3 = v_rpm_u8;
    uVar9 = lib_map1d_u8_x8(0x7294,uVar3);
    uVar3 = v_ect;
    uVar10 = lib_map2d_u8_x8y16(0x727c,uVar3,
                                *(undefined2 *)((uint3)(sVar1 + 0x16U & 0x3fff) + 0xf0000));
    uVar8 = lib_mul_s16_u16_shr16
                      (*(undefined2 *)((uint3)(sVar1 + 0x16U & 0x3fff) + 0xf0000),
                       (uVar9 & 0xff) * (uVar10 & 0xff));
    *(undefined2 *)((uint3)(sVar1 + 0x12U & 0x3fff) + 0xf0000) = uVar8;
    uVar3 = v_rpm_u8;
    uVar9 = lib_map1d_u8_x8(0x729c,uVar3);
    uVar3 = v_ect;
    uVar10 = lib_map2d_u8_x8y16(0x7288,uVar3,
                                *(undefined2 *)((uint3)(sVar1 + 0x1cU & 0x3fff) + 0xf0000));
    uVar8 = lib_mul_s16_u16_shr16
                      (*(undefined2 *)((uint3)(sVar1 + 0x1cU & 0x3fff) + 0xf0000),
                       (uVar9 & 0xff) * (uVar10 & 0xff));
    *(undefined2 *)((uint3)(sVar1 + 0x1eU & 0x3fff) + 0xf0000) = uVar8;
  }
  sVar5 = v_fuel_mass_final;
  uVar8 = lib_div_s16_u16_rnd_l
                    (*(undefined2 *)((uint3)(sVar1 + 0x12U & 0x3fff) + 0xf0000),sVar5 << 1);
  *(undefined2 *)((uint3)(sVar1 + 0x14U & 0x3fff) + 0xf0000) = uVar8;
  uVar9 = DAT_00fdaa;
  if (((uVar9 & 0x1000) != 0) && (uVar9 = v_eng_state_flags, (uVar9 & 0x8000) != 0)) {
    uVar8 = lib_add_sat_s16(*(short *)((uint3)(sVar1 + 0x1eU & 0x3fff) + 0xf0000) / 2,
                            *(undefined2 *)((uint3)(sVar1 + 0x14U & 0x3fff) + 0xf0000));
    *(undefined2 *)((uint3)(sVar1 + 0x2cU & 0x3fff) + 0xf0000) = uVar8;
  }
  uVar9 = v_lam_cl_flags;
  if ((uVar9 & 2) != 0) {
    uVar9 = v_lam_adapt_flags;
    if ((uVar9 & 2) != 0) {
      uVar9 = v_lam_adapt_flags;
      v_lam_adapt_flags = uVar9 | 1;
    }
    uVar9 = v_lam_adapt_flags;
    if ((uVar9 & 4) != 0) {
      uVar9 = v_lam_adapt_flags;
      v_lam_adapt_flags = uVar9 & 0xfffe;
      uVar9 = v_lam_adapt_flags;
      v_lam_adapt_flags = uVar9 & 0xfffd;
      *(undefined1 *)((uint3)(sVar1 + 0x2eU & 0x3fff) + 0xf0000) = 0;
    }
    uVar9 = DAT_00ce52;
    DAT_00d00a = uVar9;
    uVar10 = v_lam_adapt_flags;
    if ((uVar10 & 2) != 0) {
      if (uVar9 < DAT_0f1ea2) {
        uVar9 = v_knk_flags_b;
        v_knk_flags_b = uVar9 & 0xfbff;
      }
      else {
        uVar9 = v_knk_flags_b;
        v_knk_flags_b = uVar9 | 0x400;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0c3dc6  mov [-r0],r9
0c3dc8  mov [-r0],r8
0c3dca  mov [-r0],r7
0c3dcc  mov [-r0],r6
0c3dce  sub r0,#0x6
0c3dd0  mov r9,0xd008
0c3dd4  jb 0xfdae.0x1,0x0c3ddc
0c3dd8  jmpa cc_UC,0x0c4012
0c3ddc  LAB_0c3ddc: mov r1,r9
0c3dde  add r1,#0x10
0c3de2  mov r4,[r1]
0c3de4  cmp r4,#0x7
0c3de6  default: jmpa cc_UGT,0x0c400c
0c3dea  shl r4,#0x1
0c3dec  add r4,#0x72bc
0c3df0  mov r4,[r4]
0c3df2  switchD: jmpi cc_UC,[r4]
0c3df4  caseD_0: mov r4,#0x1
0c3df6  mov [r1],r4
0c3df8  caseD_1: movb RL4,0xe2c0
0c3dfc  cmpb RL4,0x1bee
0c3e00  jmpr cc_NC,0x0c3e14
0c3e02  mov r4,0xd0fa
0c3e06  cmp r4,0x1bf4
0c3e0a  jmpr cc_NC,0x0c3e14
0c3e0c  mov r5,#0x4
0c3e0e  mov [r1],r5
0c3e10  jmpa cc_UC,0x0c4018
0c3e14  LAB_0c3e14: movb RL4,0xe2c0
0c3e18  cmpb RL4,0x1bf2
0c3e1c  jmpr cc_ULE,0x0c3e3c
0c3e1e  cmpb RL4,0x1bf1
0c3e22  jmpr cc_NC,0x0c3e3c
0c3e24  mov r4,0xd0fa
0c3e28  cmp r4,0x1c00
0c3e2c  jmpr cc_ULE,0x0c3e3c
0c3e2e  cmp r4,0x1bfe
0c3e32  jmpr cc_NC,0x0c3e3c
0c3e34  mov r5,#0x2
0c3e36  mov [r1],r5
0c3e38  jmpa cc_UC,0x0c4018
0c3e3c  LAB_0c3e3c: movb RL4,0xe2c0
0c3e40  cmpb RL4,0x1bf0
0c3e44  jmpa cc_ULE,0x0c4018
0c3e48  cmpb RL4,0x1bef
0c3e4c  jmpa cc_NC,0x0c4018
0c3e50  mov r4,0xd0fa
0c3e54  cmp r4,0x1bfa
0c3e58  jmpa cc_ULE,0x0c4018
0c3e5c  cmp r4,0x1bf8
0c3e60  jmpa cc_NC,0x0c4018
0c3e64  mov r5,#0x3
0c3e66  mov [r1],r5
0c3e68  jmpa cc_UC,0x0c4018
0c3e6c  caseD_2: movb RL4,0xe2c0
0c3e70  cmpb RL4,0x1bf2
0c3e74  jmpr cc_C,0x0c3e8c
0c3e76  cmpb RL4,0x1bf1
0c3e7a  jmpr cc_UGT,0x0c3e8c
0c3e7c  mov r4,0xd0fa
0c3e80  cmp r4,0x1c00
0c3e84  jmpr cc_C,0x0c3e8c
0c3e86  cmp r4,0x1bfe
0c3e8a  jmpr cc_ULE,0x0c3e94
0c3e8c  LAB_0c3e8c: mov r4,#0x1
0c3e8e  mov [r1],r4
0c3e90  jmpa cc_UC,0x0c4018
0c3e94  LAB_0c3e94: jb 0xfd2a.0xe,0x0c3e9c
0c3e98  jmpa cc_UC,0x0c4018
0c3e9c  LAB_0c3e9c: jb 0xfdae.0x0,0x0c3ea4
0c3ea0  jmpa cc_UC,0x0c4018
0c3ea4  LAB_0c3ea4: jb 0xfdae.0x5,0x0c3eac
0c3ea8  jmpa cc_UC,0x0c4018
0c3eac  LAB_0c3eac: jb 0xfd4a.0x7,0x0c3eb4
0c3eb0  jmpa cc_UC,0x0c4018
0c3eb4  LAB_0c3eb4: mov r4,#0x5
0c3eb6  mov [r1],r4
0c3eb8  movb RL4,#0x0
0c3eba  movb [r9+#0x2e],RL4
0c3ebe  jmpa cc_UC,0x0c4018
0c3ec2  caseD_3: movb RL4,0xe2c0
0c3ec6  cmpb RL4,0x1bf0
0c3eca  jmpr cc_C,0x0c3ee2
0c3ecc  cmpb RL4,0x1bef
0c3ed0  jmpr cc_UGT,0x0c3ee2
0c3ed2  mov r4,0xd0fa
0c3ed6  cmp r4,0x1bfa
0c3eda  jmpr cc_C,0x0c3ee2
0c3edc  cmp r4,0x1bf8
0c3ee0  jmpr cc_ULE,0x0c3eea
0c3ee2  LAB_0c3ee2: mov r4,#0x1
0c3ee4  mov [r1],r4
0c3ee6  jmpa cc_UC,0x0c4018
0c3eea  LAB_0c3eea: jb 0xfd2a.0xe,0x0c3ef2
0c3eee  jmpa cc_UC,0x0c4018
0c3ef2  LAB_0c3ef2: bclr 0xfd48.0xa
0c3ef4  jb 0xfdae.0x0,0x0c3efc
0c3ef8  jmpa cc_UC,0x0c4018
0c3efc  LAB_0c3efc: jb 0xfdae.0x5,0x0c3f04
0c3f00  jmpa cc_UC,0x0c4018
0c3f04  LAB_0c3f04: jb 0xfd4a.0x7,0x0c3f0c
0c3f08  jmpa cc_UC,0x0c4018
0c3f0c  LAB_0c3f0c: mov r4,#0x6
0c3f0e  mov [r1],r4
0c3f10  movb RL4,#0x0
0c3f12  movb [r9+#0x2e],RL4
0c3f16  jmpa cc_UC,0x0c4018
0c3f1a  caseD_4: movb RL4,0xe2c0
0c3f1e  cmpb RL4,0x1bee
0c3f22  jmpr cc_UGT,0x0c3f2e
0c3f24  mov r4,0xd0fa
0c3f28  cmp r4,0x1bf4
0c3f2c  jmpr cc_ULE,0x0c3f36
0c3f2e  LAB_0c3f2e: mov r4,#0x1
0c3f30  mov [r1],r4
0c3f32  jmpa cc_UC,0x0c4018
0c3f36  LAB_0c3f36: jb 0xfd2a.0xe,0x0c3f3e
0c3f3a  jmpa cc_UC,0x0c4018
0c3f3e  LAB_0c3f3e: jb 0xfdae.0x0,0x0c3f46
0c3f42  jmpa cc_UC,0x0c4018
0c3f46  LAB_0c3f46: jb 0xfdae.0x5,0x0c3f4e
0c3f4a  jmpa cc_UC,0x0c4018
0c3f4e  LAB_0c3f4e: jb 0xfd4a.0x7,0x0c3f56
0c3f52  jmpa cc_UC,0x0c4018
0c3f56  LAB_0c3f56: mov r4,#0x7
0c3f58  mov [r1],r4
0c3f5a  movb RL4,#0x0
0c3f5c  movb [r9+#0x2e],RL4
0c3f60  jmpa cc_UC,0x0c4018
0c3f64  caseD_5: movb RL4,0xe2c0
0c3f68  cmpb RL4,0x1bf2
0c3f6c  jmpr cc_C,0x0c3f84
0c3f6e  cmpb RL4,0x1bf1
0c3f72  jmpr cc_UGT,0x0c3f84
0c3f74  mov r4,0xd0fa
0c3f78  cmp r4,0x1c00
0c3f7c  jmpr cc_C,0x0c3f84
0c3f7e  cmp r4,0x1bfe
0c3f82  jmpr cc_ULE,0x0c3f8a
0c3f84  LAB_0c3f84: mov r4,#0x1
0c3f86  mov [r1],r4
0c3f88  jmpr cc_UC,0x0c4018
0c3f8a  LAB_0c3f8a: jnb 0xfd2a.0xe,0x0c3f9a
0c3f8e  jnb 0xfdae.0x0,0x0c3f9a
0c3f92  jnb 0xfdae.0x5,0x0c3f9a
0c3f96  jb 0xfd4a.0x7,0x0c4018
0c3f9a  LAB_0c3f9a: mov r4,#0x2
0c3f9c  mov [r1],r4
0c3f9e  jmpr cc_UC,0x0c4018
0c3fa0  caseD_6: movb RL4,0xe2c0
0c3fa4  cmpb RL4,0x1bf0
0c3fa8  jmpr cc_C,0x0c3fc0
0c3faa  cmpb RL4,0x1bef
0c3fae  jmpr cc_UGT,0x0c3fc0
0c3fb0  mov r4,0xd0fa
0c3fb4  cmp r4,0x1bfa
0c3fb8  jmpr cc_C,0x0c3fc0
0c3fba  cmp r4,0x1bf8
0c3fbe  jmpr cc_ULE,0x0c3fc6
0c3fc0  LAB_0c3fc0: mov r4,#0x1
0c3fc2  mov [r1],r4
0c3fc4  jmpr cc_UC,0x0c4018
0c3fc6  LAB_0c3fc6: jnb 0xfd2a.0xe,0x0c3fd6
0c3fca  jnb 0xfdae.0x0,0x0c3fd6
0c3fce  jnb 0xfdae.0x5,0x0c3fd6
0c3fd2  jb 0xfd4a.0x7,0x0c4018
0c3fd6  LAB_0c3fd6: mov r4,#0x3
0c3fd8  mov [r1],r4
0c3fda  jmpr cc_UC,0x0c4018
0c3fdc  caseD_7: movb RL4,0xe2c0
0c3fe0  cmpb RL4,0x1bee
0c3fe4  jmpr cc_UGT,0x0c3ff0
0c3fe6  mov r4,0xd0fa
0c3fea  cmp r4,0x1bf4
0c3fee  jmpr cc_ULE,0x0c3ff6
0c3ff0  LAB_0c3ff0: mov r4,#0x1
0c3ff2  mov [r1],r4
0c3ff4  jmpr cc_UC,0x0c4018
0c3ff6  LAB_0c3ff6: jnb 0xfd2a.0xe,0x0c4006
0c3ffa  jnb 0xfdae.0x0,0x0c4006
0c3ffe  jnb 0xfdae.0x5,0x0c4006
0c4002  jb 0xfd4a.0x7,0x0c4018
0c4006  LAB_0c4006: mov r4,#0x4
0c4008  mov [r1],r4
0c400a  jmpr cc_UC,0x0c4018
0c400c  LAB_0c400c: mov r4,#0x0
0c400e  mov [r1],r4
0c4010  jmpr cc_UC,0x0c4018
0c4012  LAB_0c4012: mov r4,#0x0
0c4014  mov [r9+#0x10],r4
0c4018  LAB_0c4018: mov r4,[r9+#0x10]
0c401c  cmp r4,#0x7
0c401e  jmpa cc_UGT,0x0c43a4
0c4022  shl r4,#0x1
0c4024  add r4,#0x72cc
0c4028  mov r4,[r4]
0c402a  switchD: jmpi cc_UC,[r4]
0c402c  caseD_0: bclr 0xfd48.0xc
0c402e  bclr 0xfd48.0xb
0c4030  jmpa cc_UC,0x0c43a4
0c4034  caseD_1: mov r12,#0x72a4
0c4038  mov r13,[r9+#0x18]
0c403c  add r13,#0x8000
0c4040  calls 0x0982c8
0c4044  mov r6,r4
0c4046  mov r12,#0x72ac
0c404a  mov r13,[r9+#0x24]
0c404e  add r13,#0x8000
0c4052  calls 0x0982c8
0c4056  mov r7,r4
0c4058  mov r12,#0x72b4
0c405c  mov r13,[r9+#0x26]
0c4060  add r13,#0x8000
0c4064  calls 0x0982c8
0c4068  mov r8,r4
0c406a  cmp r6,r7
0c406c  jmpr cc_ULE,0x0c4088
0c406e  cmp r6,r8
0c4070  jmpr cc_ULE,0x0c4078
0c4072  mov [r9+#0x2a],r6
0c4076  jmpr cc_UC,0x0c4096
0c4078  LAB_0c4078: cmp r7,r8
0c407a  jmpr cc_ULE,0x0c4082
0c407c  mov [r9+#0x2a],r7
0c4080  jmpr cc_UC,0x0c4096
0c4082  LAB_0c4082: mov [r9+#0x2a],r8
0c4086  jmpr cc_UC,0x0c4096
0c4088  LAB_0c4088: cmp r7,r8
0c408a  jmpr cc_ULE,0x0c4092
0c408c  mov [r9+#0x2a],r7
0c4090  jmpr cc_UC,0x0c4096
0c4092  LAB_0c4092: mov [r9+#0x2a],r8
0c4096  LAB_0c4096: bclr 0xfd48.0xc
0c4098  bclr 0xfd48.0xb
0c409a  jmpa cc_UC,0x0c43a4
0c409e  caseD_2: mov r12,#0x72ac
0c40a2  mov r13,[r9+#0x24]
0c40a6  sub r13,#0x8000
0c40aa  calls 0x0982c8
0c40ae  mov [r9+#0x2a],r4
0c40b2  bset 0xfd48.0xc
0c40b4  bclr 0xfd48.0xa
0c40b6  jnb 0xfd2a.0xe,0x0c40c8
0c40ba  movb RL4,0x2291
0c40be  cmpb RL4,#0x0
0c40c0  jmpr cc_EQ,0x0c40c8
0c40c2  bset 0xfd48.0xb
0c40c4  jmpa cc_UC,0x0c43a4
0c40c8  LAB_0c40c8: bclr 0xfd48.0xb
0c40ca  jmpa cc_UC,0x0c43a4
0c40ce  caseD_3: mov r12,#0x72b4
0c40d2  mov r13,[r9+#0x26]
0c40d6  sub r13,#0x8000
0c40da  calls 0x0982c8
0c40de  mov [r9+#0x2a],r4
0c40e2  bset 0xfd48.0xc
0c40e4  bclr 0xfd48.0xa
0c40e6  jnb 0xfd2a.0xe,0x0c40f8
0c40ea  movb RL4,0x2290
0c40ee  cmpb RL4,#0x0
0c40f0  jmpr cc_EQ,0x0c40f8
0c40f2  bset 0xfd48.0xb
0c40f4  jmpa cc_UC,0x0c43a4
0c40f8  LAB_0c40f8: bclr 0xfd48.0xb
0c40fa  jmpa cc_UC,0x0c43a4
0c40fe  caseD_4: mov r12,#0x72a4
0c4102  mov r13,[r9+#0x18]
0c4106  sub r13,#0x8000
0c410a  calls 0x0982c8
0c410e  mov [r9+#0x2a],r4
0c4112  bset 0xfd48.0xc
0c4114  bclr 0xfd48.0xa
0c4116  jnb 0xfd2a.0xe,0x0c4128
0c411a  movb RL4,0x228f
0c411e  cmpb RL4,#0x0
0c4120  jmpr cc_EQ,0x0c4128
0c4122  bset 0xfd48.0xb
0c4124  jmpa cc_UC,0x0c43a4
0c4128  LAB_0c4128: bclr 0xfd48.0xb
0c412a  jmpa cc_UC,0x0c43a4
0c412e  caseD_5: jb 0xfdb6.0x1,0x0c41b8
0c4132  movb RL4,[r9+#0x2f]
0c4136  movb RL5,[r9+#0x30]
0c413a  cmpb RL4,RL5
0c413c  jmpr cc_EQ,0x0c41b8
0c413e  mov r1,r9
0c4140  add r1,#0x2e
0c4144  movb RL4,[r1]
0c4146  cmpb RL4,#0xff
0c414a  jmpr cc_NC,0x0c4152
0c414c  movb RL4,[r1]
0c414e  addb RL4,#0x1
0c4150  movb [r1],RL4
0c4152  LAB_0c4152: movb RL4,[r1]
0c4154  cmpb RL4,0xe247
0c4158  jmpr cc_C,0x0c41b8
0c415a  mov r12,[r9+#0xa]
0c415e  movbz r13,0xe246
0c4162  calls 0x098e22
0c4166  mov r1,r9
0c4168  add r1,#0x28
0c416c  mov [r1],r4
0c416e  mov r4,r9
0c4170  add r4,#0x24
0c4174  mov [r4],[r1]
0c4176  mov r4,r9
0c4178  add r4,#0x20
0c417c  mov r12,[r4]
0c417e  mov r13,[r9+#0x24]
0c4182  calls 0x0984b2
0c4186  mov [r0],r4
0c4188  cmp r4,0x1be0
0c418c  jmpr cc_SGE,0x0c419a
0c418e  mov r5,0x1be0
0c4192  mov [r9+#0x20],r5
0c4196  bset 0xfdb6.0x7
0c4198  jmpr cc_UC,0x0c41b6
0c419a  LAB_0c419a: mov r4,[r0]
0c419c  cmp r4,0x1bde
0c41a0  jmpr cc_SLE,0x0c41ae
0c41a2  mov r5,0x1bde
0c41a6  mov [r9+#0x20],r5
0c41aa  bset 0xfdb6.0x7
0c41ac  jmpr cc_UC,0x0c41b6
0c41ae  LAB_0c41ae: mov r4,[r0]
0c41b0  mov [r9+#0x20],r4
0c41b4  bclr 0xfdb6.0x7
0c41b6  LAB_0c41b6: bset 0xfdb6.0x1
0c41b8  LAB_0c41b8: movb RL4,[r9+#0x2f]
0c41bc  movb [r9+#0x30],RL4
0c41c0  mov r12,#0x72ac
0c41c4  mov r13,[r9+#0x24]
0c41c8  sub r13,#0x8000
0c41cc  calls 0x0982c8
0c41d0  mov [r9+#0x2a],r4
0c41d4  jmpa cc_UC,0x0c43a4
0c41d8  caseD_6: jb 0xfdb6.0x1,0x0c4262
0c41dc  movb RL4,[r9+#0x2f]
0c41e0  movb RL5,[r9+#0x30]
0c41e4  cmpb RL4,RL5
0c41e6  jmpr cc_EQ,0x0c4262
0c41e8  mov r1,r9
0c41ea  add r1,#0x2e
0c41ee  movb RL4,[r1]
0c41f0  cmpb RL4,#0xff
0c41f4  jmpr cc_NC,0x0c41fc
0c41f6  movb RL4,[r1]
0c41f8  addb RL4,#0x1
0c41fa  movb [r1],RL4
0c41fc  LAB_0c41fc: movb RL4,[r1]
0c41fe  cmpb RL4,0xe247
0c4202  jmpr cc_C,0x0c4262
0c4204  mov r12,[r9+#0xa]
0c4208  movbz r13,0xe246
0c420c  calls 0x098e22
0c4210  mov r1,r9
0c4212  add r1,#0x28
0c4216  mov [r1],r4
0c4218  mov r4,r9
0c421a  add r4,#0x26
0c421e  mov [r4],[r1]
0c4220  mov r4,r9
0c4222  add r4,#0x22
0c4226  mov r12,[r4]
0c4228  mov r13,[r9+#0x26]
0c422c  calls 0x0984b2
0c4230  mov [r0],r4
0c4232  cmp r4,0x1bdc
0c4236  jmpr cc_SGE,0x0c4244
0c4238  mov r5,0x1bdc
0c423c  mov [r9+#0x22],r5
0c4240  bset 0xfdb6.0x8
0c4242  jmpr cc_UC,0x0c4260
0c4244  LAB_0c4244: mov r4,[r0]
0c4246  cmp r4,0x1bda
0c424a  jmpr cc_SLE,0x0c4258
0c424c  mov r5,0x1bda
0c4250  mov [r9+#0x22],r5
0c4254  bset 0xfdb6.0x8
0c4256  jmpr cc_UC,0x0c4260
0c4258  LAB_0c4258: mov r4,[r0]
0c425a  mov [r9+#0x22],r4
0c425e  bclr 0xfdb6.0x8
0c4260  LAB_0c4260: bset 0xfdb6.0x1
0c4262  LAB_0c4262: movb RL4,[r9+#0x2f]
0c4266  movb [r9+#0x30],RL4
0c426a  mov r12,#0x72b4
0c426e  mov r13,[r9+#0x26]
0c4272  sub r13,#0x8000
0c4276  calls 0x0982c8
0c427a  mov [r9+#0x2a],r4
0c427e  jmpa cc_UC,0x0c43a4
0c4282  caseD_7: jnb 0xfdb6.0x1,0x0c428a
0c4286  jmpa cc_UC,0x0c4388
0c428a  LAB_0c428a: movb RL4,[r9+#0x2f]
0c428e  movb RL5,[r9+#0x30]
0c4292  cmpb RL4,RL5
0c4294  jmpa cc_EQ,0x0c4388
0c4298  mov r1,r9
0c429a  add r1,#0x2e
0c429e  movb RL4,[r1]
0c42a0  cmpb RL4,#0xff
0c42a4  jmpr cc_NC,0x0c42ac
0c42a6  movb RL4,[r1]
0c42a8  addb RL4,#0x1
0c42aa  movb [r1],RL4
0c42ac  LAB_0c42ac: movb RL4,[r1]
0c42ae  cmpb RL4,0xe247
0c42b2  jmpr cc_C,0x0c4388
0c42b4  mov r12,[r9+#0xa]
0c42b8  movbz r13,0xe246
0c42bc  calls 0x098e22
0c42c0  mov r5,r9
0c42c2  add r5,#0x28
0c42c6  mov [r5],r4
0c42c8  mov r12,[r9+#0x28]
0c42cc  mov r13,0xd0fa
0c42d0  calls 0x098bfa
0c42d4  mov [r0+#0x2],r4
0c42d8  mov [r0+#0x4],r5
0c42dc  mov r10,#0xa
0c42de  mov r4,#0x2
0c42e0  add r4,r0
0c42e2  calls 0x0df4ea
0c42e6  mov r12,[r0+#0x2]
0c42ea  mov r13,[r0+#0x4]
0c42ee  calls 0x098f22
0c42f2  mov r13,r4
0c42f4  mov r4,r9
0c42f6  add r4,#0x1a
0c42fa  mov r12,[r4]
0c42fc  calls 0x0984b2
0c4300  mov r5,r9
0c4302  add r5,#0x1a
0c4306  mov [r5],r4
0c4308  mov r12,[r9+#0x1a]
0c430c  calls 0x098f44
0c4310  cmp r4,#0x40
0c4314  jmpr cc_NC,0x0c431e
0c4316  mov r4,#0x0
0c4318  mov [r9+#0x18],r4
0c431c  jmpr cc_UC,0x0c4334
0c431e  LAB_0c431e: mov r4,[r9+#0x1a]
0c4322  mov r5,#0x40
0c4326  mov 0xfe0e,r4
0c432a  div r5
0c432c  mov r4,0xfe0e
0c4330  mov [r9+#0x18],r4
0c4334  LAB_0c4334: mov r4,r9
0c4336  add r4,#0x18
0c433a  mov r5,[r4]
0c433c  cmp r5,#0x0
0c433e  jmpr cc_EQ,0x0c4388
0c4340  mov r4,r9
0c4342  add r4,#0x16
0c4346  mov r12,[r4]
0c4348  mov r13,[r9+#0x18]
0c434c  calls 0x0984b2
0c4350  mov [r0],r4
0c4352  cmp r4,0x1bd6
0c4356  jmpr cc_SGE,0x0c4364
0c4358  mov r5,0x1bd6
0c435c  mov [r9+#0x16],r5
0c4360  bset 0xfdb6.0x9
0c4362  jmpr cc_UC,0x0c4380
0c4364  LAB_0c4364: mov r4,[r0]
0c4366  cmp r4,0x1bd4
0c436a  jmpr cc_SLE,0x0c4378
0c436c  mov r5,0x1bd4
0c4370  mov [r9+#0x16],r5
0c4374  bset 0xfdb6.0x9
0c4376  jmpr cc_UC,0x0c4380
0c4378  LAB_0c4378: mov r4,[r0]
0c437a  mov [r9+#0x16],r4
0c437e  bclr 0xfdb6.0x9
0c4380  LAB_0c4380: mov r4,#0x0
0c4382  mov [r9+#0x1a],r4
0c4386  bset 0xfdb6.0x1
0c4388  LAB_0c4388: movb RL4,[r9+#0x2f]
0c438c  movb [r9+#0x30],RL4
0c4390  mov r12,#0x72a4
0c4394  mov r13,[r9+#0x18]
0c4398  sub r13,#0x8000
0c439c  calls 0x0982c8
0c43a0  mov [r9+#0x2a],r4
0c43a4  default: mov r4,0xd0fa
0c43a8  cmp r4,0x1bfc
0c43ac  jmpr cc_NC,0x0c43b8
0c43ae  mov r5,[r9+#0x20]
0c43b2  mov [r9+#0x1c],r5
0c43b6  jmpr cc_UC,0x0c4410
0c43b8  LAB_0c43b8: mov r4,0xd0fa
0c43bc  cmp r4,0x1bf6
0c43c0  jmpr cc_ULE,0x0c43cc
0c43c2  mov r5,[r9+#0x22]
0c43c6  mov [r9+#0x1c],r5
0c43ca  jmpr cc_UC,0x0c4410
0c43cc  LAB_0c43cc: mov r12,0x1bf6
0c43d0  mov r13,0x1bfc
0c43d4  calls 0x09909e
0c43d8  mov [-r0],r4
0c43da  mov r12,[r9+#0x22]
0c43de  mov r4,r9
0c43e0  add r4,#0x20
0c43e4  mov r13,[r4]
0c43e6  calls 0x09904a
0c43ea  mov [-r0],r4
0c43ec  mov r12,0xd0fa
0c43f0  mov r13,0x1bfc
0c43f4  calls 0x09909e
0c43f8  mov r12,r4
0c43fa  mov r13,[r0+]
0c43fc  mov r14,[r0+]
0c43fe  calls 0x098924
0c4402  mov r13,r4
0c4404  mov r12,[r9+#0x20]
0c4408  calls 0x0984b2
0c440c  mov [r9+#0x1c],r4
0c4410  LAB_0c4410: movb RL4,0xe30e
0c4414  cmpb RL4,0x1c07
0c4418  jmpr cc_UGT,0x0c4498
0c441a  mov r12,#0x7294
0c441e  movbz r13,0xe2c0
0c4422  calls 0x0979ca
0c4426  movbz r4,RL4
0c4428  mov [-r0],r4
0c442a  mov r12,#0x727c
0c442e  movbz r13,0xe30e
0c4432  mov r4,r9
0c4434  add r4,#0x16
0c4438  mov r14,[r4]
0c443a  calls 0x097a54
0c443e  movbz r4,RL4
0c4440  mov r5,[r0+]
0c4442  mul r5,r4
0c4444  mov r5,0xfe0e
0c4448  mov [-r0],r5
0c444a  mov r12,[r9+#0x16]
0c444e  mov r13,[r0+]
0c4450  calls 0x098cfc
0c4454  mov [r9+#0x12],r4
0c4458  mov r12,#0x729c
0c445c  movbz r13,0xe2c0
0c4460  calls 0x0979ca
0c4464  movbz r4,RL4
0c4466  mov [-r0],r4
0c4468  mov r12,#0x7288
0c446c  movbz r13,0xe30e
0c4470  mov r4,r9
0c4472  add r4,#0x1c
0c4476  mov r14,[r4]
0c4478  calls 0x097a54
0c447c  movbz r4,RL4
0c447e  mov r5,[r0+]
0c4480  mul r5,r4
0c4482  mov r5,0xfe0e
0c4486  mov [-r0],r5
0c4488  mov r12,[r9+#0x1c]
0c448c  mov r13,[r0+]
0c448e  calls 0x098cfc
0c4492  mov [r9+#0x1e],r4
0c4496  jmpr cc_UC,0x0c44cc
0c4498  LAB_0c4498: mov r12,#0x7294
0c449c  movbz r13,0xe2c0
0c44a0  calls 0x0979ca
0c44a4  movbz r13,RL4
0c44a6  mov r12,[r9+#0x16]
0c44aa  calls 0x098e22
0c44ae  mov [r9+#0x12],r4
0c44b2  mov r12,#0x729c
0c44b6  movbz r13,0xe2c0
0c44ba  calls 0x0979ca
0c44be  movbz r13,RL4
0c44c0  mov r12,[r9+#0x1c]
0c44c4  calls 0x098e22
0c44c8  mov [r9+#0x1e],r4
0c44cc  LAB_0c44cc: mov r12,[r9+#0x12]
0c44d0  mov r13,0xd0fa
0c44d4  shl r13,#0x1
0c44d6  calls 0x0986d2
0c44da  mov r5,r9
0c44dc  add r5,#0x14
0c44e0  mov [r5],r4
0c44e2  jnb 0xfdaa.0xc,0x0c4506
0c44e6  jnb 0xfd30.0xf,0x0c4506
0c44ea  mov r12,[r9+#0x1e]
0c44ee  mov r4,#0x2
0c44f0  mov 0xfe0e,r12
0c44f4  div r4
0c44f6  mov r12,0xfe0e
0c44fa  mov r13,[r9+#0x14]
0c44fe  calls 0x0984b2
0c4502  mov [r9+#0x2c],r4
0c4506  LAB_0c4506: jnb 0xfdae.0x1,0x0c4536
0c450a  jnb 0xfdb6.0x1,0x0c4510
0c450e  bset 0xfdb6.0x0
0c4510  LAB_0c4510: jnb 0xfdb6.0x2,0x0c451e
0c4514  bclr 0xfdb6.0x0
0c4516  bclr 0xfdb6.0x1
0c4518  movb RL4,#0x0
0c451a  movb [r9+#0x2e],RL4
0c451e  LAB_0c451e: mov r4,0xce52
0c4522  mov 0xd00a,r4
0c4526  jnb 0xfdb6.0x1,0x0c4536
0c452a  cmp r4,0x1ea2
0c452e  jmpr cc_C,0x0c4534
0c4530  bset 0xfd48.0xa
0c4532  jmpr cc_UC,0x0c4536
0c4534  LAB_0c4534: bclr 0xfd48.0xa
0c4536  LAB_0c4536: add r0,#0x6
0c4538  mov r6,[r0+]
0c453a  mov r7,[r0+]
0c453c  mov r8,[r0+]
0c453e  mov r9,[r0+]
0c4540  rets
*/
