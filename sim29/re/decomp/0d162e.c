// cru_target_speed_mgr @ 0d162e  (1476 bytes)

/* 40 ms (1/4 phase of 0d22ca) cruise target speed manager: handles SET/RES/tap+/tap-/hold+/hold-
   ramps (maps 93722/9372a vs speed 0xF5794), clamps 0xE492 to 38..200 km/h (0xF2204..0xF2202),
   updates 0xFD68/0xFD6A/0xFD6C */

void cru_target_speed_mgr(void)

{
  ushort uVar1;
  byte bVar2;
  char cVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  undefined1 uVar7;
  short sVar8;
  undefined2 uVar9;
  
  uVar1 = DAT_00fd70;
  if ((uVar1 & 1) == 0) {
    uVar1 = DAT_00fd6e;
    if ((((uVar1 & 0x400) != 0) && (cVar3 = DAT_00e2f2, cVar3 == '\0')) &&
       (uVar1 = DAT_00fd6e, (uVar1 & 4) != 0)) {
      uVar1 = DAT_00fd6c;
      DAT_00fd6c = uVar1 | 1;
    }
  }
  else {
    uVar1 = DAT_00fd6c;
    DAT_00fd6c = uVar1 & 0xfffe;
  }
  uVar1 = DAT_00fd6a;
  if ((((uVar1 & 0x8000) == 0) && (uVar1 = DAT_00fd6e, (uVar1 & 0x400) != 0)) &&
     ((uVar1 = DAT_00fd6e, (uVar1 & 8) != 0 || (uVar1 = DAT_00fd6e, (uVar1 & 0x10) != 0)))) {
    uVar1 = DAT_00fd6a;
    DAT_00fd6a = uVar1 | 0x40;
  }
  else {
    uVar1 = DAT_00fd6a;
    DAT_00fd6a = uVar1 & 0xffbf;
  }
  uVar4 = v_cru_vss_filt;
  uVar9 = v_cru_vss_target;
  sVar8 = lib_sub_u16_sat_s16(uVar4,uVar9);
  if ((sVar8 <= -DAT_0f220c) || (DAT_0f220c <= sVar8)) {
    uVar1 = DAT_00fd6c;
    if (((uVar1 & 2) != 0) &&
       ((uVar1 = DAT_00fd68, (uVar1 & 0x400) != 0 && (uVar1 = DAT_00fd6e, (uVar1 & 8) != 0)))) {
      uVar1 = DAT_00fd6c;
      DAT_00fd6c = uVar1 | 4;
    }
  }
  else {
    uVar1 = DAT_00fd6c;
    DAT_00fd6c = uVar1 & 0xfffb;
  }
  uVar1 = DAT_00fd6c;
  if ((uVar1 & 4) == 0) {
    if (sVar8 <= -DAT_0f220c) {
      uVar1 = DAT_00fd6c;
      DAT_00fd6c = uVar1 | 0x20;
    }
    else {
      uVar1 = DAT_00fd6c;
      DAT_00fd6c = uVar1 & 0xffdf;
    }
    if (DAT_0f220c <= sVar8) {
      uVar1 = DAT_00fd6c;
      DAT_00fd6c = uVar1 | 0x40;
    }
    else {
      uVar1 = DAT_00fd6c;
      DAT_00fd6c = uVar1 & 0xffbf;
    }
  }
  else {
    uVar1 = DAT_00fd6c;
    DAT_00fd6c = uVar1 | 0x40;
    uVar1 = DAT_00fd6c;
    DAT_00fd6c = uVar1 | 0x20;
  }
  uVar1 = DAT_00fd68;
  if ((((uVar1 & 0x10) == 0) || (uVar1 = DAT_00fd6e, (uVar1 & 0x1000) == 0)) ||
     (uVar1 = DAT_00fd6c, (uVar1 & 0x40) != 0)) {
    uVar1 = DAT_00fd6a;
    DAT_00fd6a = uVar1 & 0xfff7;
  }
  else {
    uVar1 = DAT_00fd6a;
    DAT_00fd6a = uVar1 | 8;
  }
  uVar1 = DAT_00fd6e;
  if (((((uVar1 & 4) == 0) && (uVar1 = DAT_00fd6e, (uVar1 & 0x10) == 0)) &&
      ((uVar1 = DAT_00fd6c, (uVar1 & 0x40) == 0 || (uVar1 = DAT_00fd6e, (uVar1 & 8) == 0)))) ||
     (uVar1 = DAT_00fd6e, (uVar1 & 0x1000) == 0)) {
    uVar1 = DAT_00fd6a;
    DAT_00fd6a = uVar1 & 0xffef;
  }
  else {
    uVar1 = DAT_00fd6a;
    DAT_00fd6a = uVar1 | 0x10;
  }
  uVar1 = DAT_00fd68;
  if (((uVar1 & 4) == 0) || (uVar1 = DAT_00fd6e, (uVar1 & 0x2000) == 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar1 = PSW;
  uVar1 = (uVar1 & 0x40) >> 6;
  uVar5 = DAT_00fd6e;
  if (((uVar5 & 0x2000) == 0) && (uVar5 = DAT_00fd68, (uVar5 & 0x4000) != 0)) {
    uVar5 = DAT_00fd68;
    DAT_00fd68 = uVar5 | 0x200;
  }
  else if ((uVar1 != 0) && (uVar5 = DAT_00fd68, (uVar5 & 0x40) == 0)) {
    uVar5 = DAT_00fd68;
    DAT_00fd68 = uVar5 & 0xfdff;
  }
  uVar5 = DAT_00fd6e;
  if (((((uVar5 & 4) == 0) && (uVar5 = DAT_00fd6e, (uVar5 & 0x10) == 0)) ||
      (uVar5 = DAT_00fd6e, (uVar5 & 0x2000) == 0)) || (uVar5 = DAT_00fd68, (uVar5 & 0x200) == 0)) {
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf;
  }
  else {
    uVar5 = PSW;
    PSW = uVar5 | 0x40;
  }
  uVar6 = PSW;
  uVar5 = DAT_00fd6a;
  DAT_00fd6a = uVar5 & 0xfffd | ((uVar6 & 0x40) >> 6) << 1;
  uVar5 = DAT_00fd68;
  DAT_00fd68 = uVar5 & 0xffbf | uVar1 << 6;
  uVar1 = DAT_00fd68;
  if (((uVar1 & 0x10) == 0) || (uVar1 = DAT_00fd6e, (uVar1 & 0x2000) == 0)) {
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 & 0x7fff;
  }
  else {
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 0x8000;
  }
  uVar1 = DAT_00fd68;
  if ((((uVar1 & 0x10) == 0) || (uVar1 = DAT_00fd6e, (uVar1 & 0x4000) == 0)) ||
     ((uVar1 = DAT_00fd6c, (uVar1 & 0x20) != 0 && (DAT_0f2249 != '\0')))) {
    uVar1 = DAT_00fd6a;
    DAT_00fd6a = uVar1 & 0xefff;
  }
  else {
    uVar1 = DAT_00fd6a;
    DAT_00fd6a = uVar1 | 0x1000;
  }
  uVar1 = DAT_00fd6e;
  if (((((uVar1 & 4) == 0) && (uVar1 = DAT_00fd6e, (uVar1 & 0x10) == 0)) &&
      ((uVar1 = DAT_00fd6c, (uVar1 & 0x20) == 0 || (uVar1 = DAT_00fd6e, (uVar1 & 8) == 0)))) ||
     ((uVar1 = DAT_00fd6e, (uVar1 & 0x4000) == 0 || (DAT_0f2249 == '\0')))) {
    uVar1 = DAT_00fd6a;
    DAT_00fd6a = uVar1 & 0xdfff;
  }
  else {
    uVar1 = DAT_00fd6a;
    DAT_00fd6a = uVar1 | 0x2000;
  }
  uVar1 = DAT_00fd68;
  if (((uVar1 & 4) == 0) || (uVar1 = DAT_00fd6e, (uVar1 & 0x8000) == 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar1 = PSW;
  uVar1 = (uVar1 & 0x40) >> 6;
  uVar5 = DAT_00fd6e;
  if (((uVar5 & 0x8000) == 0) && (uVar5 = DAT_00fd6a, (uVar5 & 0x80) != 0)) {
    uVar5 = DAT_00fd68;
    DAT_00fd68 = uVar5 | 0x100;
  }
  else if ((uVar1 != 0) && (uVar5 = DAT_00fd68, (uVar5 & 0x80) == 0)) {
    uVar5 = DAT_00fd68;
    DAT_00fd68 = uVar5 & 0xfeff;
  }
  uVar5 = DAT_00fd6e;
  if (((((uVar5 & 4) == 0) && (uVar5 = DAT_00fd6e, (uVar5 & 0x10) == 0)) ||
      (uVar5 = DAT_00fd6e, (uVar5 & 0x8000) == 0)) ||
     ((uVar5 = DAT_00fd68, (uVar5 & 0x100) == 0 || (DAT_0f2249 == '\0')))) {
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf;
  }
  else {
    uVar5 = PSW;
    PSW = uVar5 | 0x40;
  }
  uVar6 = PSW;
  uVar5 = DAT_00fd6a;
  DAT_00fd6a = uVar5 & 0xfbff | ((uVar6 & 0x40) >> 6) << 10;
  uVar5 = DAT_00fd68;
  DAT_00fd68 = uVar5 & 0xff7f | uVar1 << 7;
  uVar1 = DAT_00fd68;
  if (((uVar1 & 0x10) == 0) || (uVar1 = DAT_00fd6e, (uVar1 & 0x8000) == 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar5 = PSW;
  uVar1 = DAT_00fd6a;
  DAT_00fd6a = uVar1 & 0xfeff | ((uVar5 & 0x40) >> 6) << 8;
  uVar1 = v_eng_state_flags;
  if (((uVar1 & 0x100) == 0) && (uVar1 = v_eng_state_flags, (uVar1 & 0x200) == 0)) {
    cVar3 = DAT_00e2f0;
    if (cVar3 == '\0') {
      uVar1 = DAT_00fdaa;
      if ((((uVar1 & 0x1000) == 0) || (bVar2 = v_ubatt, bVar2 <= DAT_0f214f)) ||
         (DAT_0f2248 == '\0')) {
        uVar1 = PSW;
        PSW = uVar1 & 0xffbf;
      }
      else {
        uVar1 = PSW;
        PSW = uVar1 | 0x40;
      }
      uVar5 = PSW;
      uVar1 = DAT_00fd68;
      DAT_00fd68 = uVar1 & 0xffdf | ((uVar5 & 0x40) >> 6) << 5;
    }
    else {
      uVar7 = lib_sub_sat_u8(cVar3,1);
      DAT_00e2f0 = uVar7;
    }
  }
  else {
    DAT_00e2f0 = DAT_0f1e53;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 & 0xffdf;
  }
  uVar1 = DAT_00fd70;
  if (((uVar1 & 0x40) == 0) && (uVar1 = DAT_00fd70, (uVar1 & 0x20) == 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar1 = PSW;
  uVar1 = (uVar1 & 0x40) >> 6;
  uVar5 = DAT_00fdaa;
  if (((uVar5 & 0x1000) == 0) || (uVar5 = DAT_00fd68, (uVar5 & 0x800) != 0)) {
    if ((uVar1 != 0) && (uVar5 = DAT_00fd68, (uVar5 & 0x1000) == 0)) {
      uVar5 = DAT_00fd68;
      DAT_00fd68 = uVar5 & 0xdfff;
    }
  }
  else {
    uVar5 = DAT_00fd68;
    DAT_00fd68 = uVar5 | 0x2000;
  }
  uVar5 = DAT_00fd68;
  if ((((uVar5 & 0x20) == 0) || (uVar5 = DAT_00fd68, (uVar5 & 0x2000) == 0)) ||
     (uVar5 = DAT_00fd6e, (uVar5 & 0x200) == 0)) {
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf;
  }
  else {
    uVar5 = PSW;
    PSW = uVar5 | 0x40;
  }
  uVar6 = PSW;
  uVar5 = v_mon_ped_flags2;
  v_mon_ped_flags2 = uVar5 & 0xf7ff | ((uVar6 & 0x40) >> 6) << 0xb;
  uVar5 = DAT_00fd68;
  DAT_00fd68 = uVar5 & 0xefff | uVar1 << 0xc;
  DAT_00e2f1 = DAT_0f1e56;
  uVar1 = v_mon_ped_flags2;
  v_mon_ped_flags2 = uVar1 & 0xbfff;
  bVar2 = v_tq_gear_act;
  if ((bVar2 < DAT_0f1975) || (bVar2 = v_tq_gear_act, DAT_0f1974 < bVar2)) {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  uVar5 = PSW;
  uVar1 = v_mon_ped_flags2;
  v_mon_ped_flags2 = uVar1 & 0x7fff | ((uVar5 & 0x40) >> 6) << 0xf;
  uVar1 = v_rpm_u16;
  if (uVar1 < DAT_0f1cfa) {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  uVar5 = PSW;
  uVar1 = v_mon_ped_flags2;
  v_mon_ped_flags2 = uVar1 & 0xdfff | ((uVar5 & 0x40) >> 6) << 0xd;
  uVar1 = v_rpm_u16;
  if (DAT_0f1ce2 < uVar1) {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  uVar5 = PSW;
  uVar1 = v_mon_ped_flags2;
  v_mon_ped_flags2 = uVar1 & 0xefff | ((uVar5 & 0x40) >> 6) << 0xc;
  uVar1 = DAT_00fd6c;
  if ((((((uVar1 & 0x4000) == 0) && (uVar1 = v_baro_hist_flags, (uVar1 & 0x4000) == 0)) &&
       ((uVar1 = v_eng_thst_flags, (uVar1 & 0x10) == 0 &&
        ((((uVar1 = v_can_rx_flags_a, (uVar1 & 8) == 0 && (uVar1 = DAT_00fd6c, (uVar1 & 0x800) != 0)
           ) && (uVar1 = DAT_00fd6c, (uVar1 & 0x400) == 0)) &&
         ((uVar1 = DAT_00fd6c, (uVar1 & 0x200) == 0 && (uVar1 = DAT_00fd6e, (uVar1 & 1) == 0))))))))
      && ((uVar1 = DAT_00fd6c, (uVar1 & 0x8000) == 0 &&
          ((uVar1 = v_mon_ped_flags2, (uVar1 & 0x8000) == 0 &&
           (uVar1 = v_mon_ped_flags2, (uVar1 & 0x1000) == 0)))))) &&
     (uVar1 = v_mon_ped_flags2, (uVar1 & 0x2000) == 0)) {
    cVar3 = v_rpm_accel_s8;
    sVar8 = lib_abs_s16_sat((short)cVar3);
    if ((((sVar8 <= DAT_0f1cca) && (uVar1 = v_can_rx_flags_a, (uVar1 & 0x100) == 0)) &&
        (uVar1 = v_can_rx_flags_c, (uVar1 & 0x20) == 0)) &&
       (uVar1 = DAT_00fd6a, (uVar1 & 0x40) == 0)) {
      uVar1 = DAT_00fd6c;
      DAT_00fd6c = uVar1 | 8;
      goto LAB_0d194c;
    }
  }
  uVar1 = DAT_00fd6c;
  DAT_00fd6c = uVar1 & 0xfff7;
LAB_0d194c:
  uVar1 = v_tq_ped_demand;
  uVar5 = v_cru_tq_out;
  uVar6 = v_cru_tq_out;
  if (((uVar1 == uVar6 || uVar1 < uVar5) || (uVar1 = DAT_00fd6e, (uVar1 & 0x1000) != 0)) ||
     ((uVar1 = DAT_00fd6e, (uVar1 & 0x2000) != 0 ||
      ((uVar1 = DAT_00fd6e, (uVar1 & 0x4000) != 0 || (uVar1 = DAT_00fd6e, (uVar1 & 0x8000) != 0)))))
     ) {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  uVar5 = PSW;
  uVar1 = DAT_00fd68;
  DAT_00fd68 = uVar1 & 0xfff7 | ((uVar5 & 0x40) >> 6) << 3;
  uVar1 = DAT_00fd68;
  uVar5 = DAT_00fd68;
  DAT_00fd68 = uVar5 & 0xfffd | ((uVar1 & 8) >> 3 ^ 1) << 1;
  uVar1 = DAT_00fd6e;
  if ((uVar1 & 0x10) == 0) {
    DAT_00e494 = DAT_0f1e4e;
    uVar1 = DAT_00fd6c;
    DAT_00fd6c = uVar1 & 0xffef;
  }
  else {
    sVar8 = DAT_00e494;
    if (sVar8 == 0) {
      uVar1 = DAT_00fd6c;
      DAT_00fd6c = uVar1 | 0x10;
    }
    else {
      uVar9 = lib_sub_sat_u16(sVar8,1);
      DAT_00e494 = uVar9;
    }
  }
  uVar1 = DAT_00fd6c;
  if (((uVar1 & 8) == 0) || (uVar1 = DAT_00fd6c, (uVar1 & 0x10) != 0)) {
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 4;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 & 0xfffe;
  }
  else {
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 & 0xfffb;
    uVar1 = DAT_00fd6c;
    if (((((uVar1 & 1) == 0) || (uVar1 = DAT_00fd6c, (uVar1 & 0x2000) == 0)) ||
        (sVar8 = DAT_00e490, sVar8 == 0)) &&
       ((((uVar1 = DAT_00fd6a, (uVar1 & 0x10) == 0 && (uVar1 = DAT_00fd6a, (uVar1 & 2) == 0)) &&
         ((uVar1 = DAT_00fd6a, (uVar1 & 0x2000) == 0 && (uVar1 = DAT_00fd6a, (uVar1 & 0x400) == 0)))
         ) || (uVar1 = DAT_00fd6c, (uVar1 & 0x1000) == 0)))) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    uVar5 = PSW;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 & 0xfffe | (uVar5 & 0x40) >> 6;
  }
  uVar1 = DAT_00fd6e;
  if ((uVar1 & 2) == 0) {
    uVar1 = DAT_00fd6e;
    if (((((uVar1 & 8) == 0) && (uVar1 = DAT_00fd6e, (uVar1 & 0x10) == 0)) ||
        (((uVar1 = DAT_00fd6a, (uVar1 & 1) == 0 || (uVar1 = DAT_00fd68, (uVar1 & 0x8000) != 0)) &&
         ((uVar1 = DAT_00fd6a, (uVar1 & 0x200) == 0 || (uVar1 = DAT_00fd6a, (uVar1 & 0x100) != 0))))
        )) && ((((uVar1 = DAT_00fd6a, (uVar1 & 1) == 0 && (uVar1 = DAT_00fd6a, (uVar1 & 0x200) == 0)
                 ) || ((uVar1 = DAT_00fd6e, (uVar1 & 4) == 0 ||
                       (uVar1 = DAT_00fd68, (uVar1 & 0x10) == 0)))) &&
               ((uVar1 = DAT_00fd6e, (uVar1 & 8) == 0 ||
                ((((uVar1 = DAT_00fd6a, (uVar1 & 0x20) == 0 &&
                   (uVar1 = DAT_00fd6a, (uVar1 & 4) == 0)) &&
                  (uVar1 = DAT_00fd6a, (uVar1 & 0x4000) == 0)) &&
                 (uVar1 = DAT_00fd6a, (uVar1 & 0x800) == 0)))))))) {
      uVar1 = DAT_00fd6c;
      DAT_00fd6c = uVar1 & 0xff7f;
      uVar1 = DAT_00fd6a;
      if (((((uVar1 & 8) == 0) && (uVar1 = DAT_00fd68, (uVar1 & 0x8000) == 0)) &&
          ((uVar1 = DAT_00fd6a, (uVar1 & 0x1000) == 0 && (uVar1 = DAT_00fd6a, (uVar1 & 0x100) == 0))
          )) || (uVar1 = DAT_00fd6e, (uVar1 & 8) == 0)) {
        uVar1 = DAT_00fd6c;
        DAT_00fd6c = uVar1 & 0xfeff;
      }
      else {
        uVar1 = DAT_00fd6c;
        DAT_00fd6c = uVar1 | 0x100;
        if (DAT_0f22d6 == '\0') {
          uVar9 = DAT_00e490;
          DAT_00e49a = uVar9;
        }
        else {
          uVar9 = v_cru_vss_filt;
          DAT_00e49a = uVar9;
        }
        uVar9 = v_cru_vss_filt;
        uVar9 = lib_mul_u16_shr16(uVar9,DAT_0f1a16);
        DAT_00e49c = uVar9;
        uVar1 = DAT_00fd6a;
        if (((uVar1 & 8) == 0) && (uVar1 = DAT_00fd68, (uVar1 & 0x8000) == 0)) {
          uVar1 = DAT_00fd6a;
          if ((uVar1 & 0x100) == 0) {
            if (DAT_0f22d7 == '\0') {
              uVar9 = DAT_00e49a;
              uVar9 = lib_sub_sat_u16(uVar9,DAT_0f2206);
            }
            else {
              uVar9 = DAT_00e49a;
              uVar4 = DAT_00e49c;
              uVar9 = lib_sub_sat_u16(uVar9,uVar4);
            }
            uVar4 = DAT_00e490;
            uVar9 = lib_min_u16(uVar4,uVar9);
            DAT_00e490 = uVar9;
          }
          else {
            uVar9 = v_cru_vss_filt;
            uVar9 = lib_map1d_u16_x16(0x7722,uVar9);
            uVar1 = DAT_00fd6a;
            if ((uVar1 & 0x200) == 0) {
              uVar4 = DAT_00e49a;
              uVar9 = lib_sub_sat_u16(uVar4,uVar9);
              DAT_00e498 = uVar9;
            }
            else {
              uVar4 = DAT_00e498;
              uVar9 = lib_sub_sat_u16(uVar4,uVar9);
              DAT_00e498 = uVar9;
            }
            uVar9 = DAT_00e490;
            uVar4 = DAT_00e498;
            uVar9 = lib_min_u16(uVar9,uVar4);
            DAT_00e490 = uVar9;
          }
        }
        else {
          uVar1 = DAT_00fd68;
          if ((uVar1 & 0x8000) == 0) {
            if (DAT_0f22d7 == '\0') {
              uVar9 = DAT_00e49a;
              uVar9 = lib_add_sat_u16(uVar9,DAT_0f220e);
            }
            else {
              uVar9 = DAT_00e49a;
              uVar4 = DAT_00e49c;
              uVar9 = lib_add_sat_u16(uVar9,uVar4);
            }
            uVar4 = DAT_00e490;
            uVar9 = lib_max_u16(uVar4,uVar9);
            DAT_00e490 = uVar9;
          }
          else {
            uVar9 = v_cru_vss_filt;
            uVar9 = lib_map1d_u16_x16(0x772a,uVar9);
            uVar1 = DAT_00fd6a;
            if ((uVar1 & 1) == 0) {
              uVar4 = DAT_00e49a;
              uVar9 = lib_add_sat_u16(uVar4,uVar9);
              DAT_00e496 = uVar9;
            }
            else {
              uVar4 = DAT_00e496;
              uVar9 = lib_add_sat_u16(uVar4,uVar9);
              DAT_00e496 = uVar9;
            }
            uVar9 = DAT_00e490;
            uVar4 = DAT_00e496;
            uVar9 = lib_max_u16(uVar9,uVar4);
            DAT_00e490 = uVar9;
          }
        }
      }
    }
    else {
      uVar1 = DAT_00fd6c;
      DAT_00fd6c = uVar1 | 0x80;
      uVar9 = v_cru_vss_filt;
      DAT_00e490 = uVar9;
    }
    uVar9 = DAT_00e490;
    uVar9 = lib_clamp_u16(uVar9,DAT_0f2212,DAT_0f2210);
    v_cru_vss_target = uVar9;
  }
  else {
    DAT_00e490 = 0;
    v_cru_vss_target = 0;
  }
  uVar7 = v_cru_sw_cmd;
  DAT_00e2f2 = uVar7;
  uVar9 = DAT_00fd68;
  uVar5 = DAT_00fd6e;
  uVar1 = DAT_00fd68;
  DAT_00fd68 = uVar1 & 0xffef | ((uVar5 & 8) >> 3) << 4;
  uVar9 = DAT_00fd68;
  uVar5 = DAT_00fd6e;
  uVar1 = DAT_00fd68;
  DAT_00fd68 = uVar1 & 0xfbff | ((uVar5 & 4) >> 2) << 10;
  uVar9 = DAT_00fd68;
  uVar5 = DAT_00fdaa;
  uVar1 = DAT_00fd68;
  DAT_00fd68 = uVar1 & 0xf7ff | ((uVar5 & 0x1000) >> 0xc) << 0xb;
  uVar9 = DAT_00fd68;
  uVar5 = DAT_00fd6e;
  uVar1 = DAT_00fd68;
  DAT_00fd68 = uVar1 & 0xbfff | ((uVar5 & 0x2000) >> 0xd) << 0xe;
  uVar9 = DAT_00fd6a;
  uVar1 = DAT_00fd68;
  uVar5 = DAT_00fd6a;
  DAT_00fd6a = uVar5 & 0xfffe | uVar1 >> 0xf;
  uVar9 = DAT_00fd6a;
  uVar1 = DAT_00fd6a;
  uVar5 = DAT_00fd6a;
  DAT_00fd6a = uVar5 & 0xfffb | ((uVar1 & 2) >> 1) << 2;
  uVar9 = DAT_00fd6a;
  uVar1 = DAT_00fd6a;
  uVar5 = DAT_00fd6a;
  DAT_00fd6a = uVar5 & 0xffdf | ((uVar1 & 0x10) >> 4) << 5;
  uVar9 = DAT_00fd6a;
  uVar5 = DAT_00fd6e;
  uVar1 = DAT_00fd6a;
  DAT_00fd6a = uVar1 & 0xff7f | (uVar5 >> 0xf) << 7;
  uVar9 = DAT_00fd6a;
  uVar1 = DAT_00fd6a;
  uVar5 = DAT_00fd6a;
  DAT_00fd6a = uVar5 & 0xfdff | ((uVar1 & 0x100) >> 8) << 9;
  uVar9 = DAT_00fd6a;
  uVar1 = DAT_00fd6a;
  uVar5 = DAT_00fd6a;
  DAT_00fd6a = uVar5 & 0xf7ff | ((uVar1 & 0x400) >> 10) << 0xb;
  uVar9 = DAT_00fd6a;
  uVar1 = DAT_00fd6a;
  uVar5 = DAT_00fd6a;
  DAT_00fd6a = uVar5 & 0xbfff | ((uVar1 & 0x2000) >> 0xd) << 0xe;
  uVar9 = DAT_00fd6a;
  uVar5 = DAT_00fd6e;
  uVar1 = DAT_00fd6a;
  DAT_00fd6a = uVar1 & 0x7fff | ((uVar5 & 0x400) >> 10) << 0xf;
  uVar9 = DAT_00fd6c;
  uVar1 = DAT_00fd6c;
  uVar5 = DAT_00fd6c;
  DAT_00fd6c = uVar5 & 0xfffd | (uVar1 & 1) << 1;
  return;
}


/* ---- disassembly ----
0d162e  mov [-r0],r9
0d1630  mov [-r0],r8
0d1632  mov [-r0],r7
0d1634  jnb 0xfd70.0x0,0x0d163c
0d1638  bclr 0xfd6c.0x0
0d163a  jmpr cc_UC,0x0d164e
0d163c  LAB_0d163c: jnb 0xfd6e.0xa,0x0d164e
0d1640  movb RL4,0xe2f2
0d1644  cmpb RL4,#0x0
0d1646  jmpr cc_NE,0x0d164e
0d1648  jnb 0xfd6e.0x2,0x0d164e
0d164c  bset 0xfd6c.0x0
0d164e  LAB_0d164e: jb 0xfd6a.0xf,0x0d1662
0d1652  jnb 0xfd6e.0xa,0x0d1662
0d1656  jb 0xfd6e.0x3,0x0d165e
0d165a  jnb 0xfd6e.0x4,0x0d1662
0d165e  LAB_0d165e: bset 0xfd6a.0x6
0d1660  jmpr cc_UC,0x0d1664
0d1662  LAB_0d1662: bclr 0xfd6a.0x6
0d1664  LAB_0d1664: mov r12,0xe4a2
0d1668  mov r13,0xe492
0d166c  calls 0x098ffa
0d1670  mov r8,r4
0d1672  mov r4,0x220c
0d1676  neg r4
0d1678  cmp r4,r8
0d167a  jmpr cc_SLT,0x0d1680
0d167c  bset r9.0x0
0d167e  jmpr cc_UC,0x0d1682
0d1680  LAB_0d1680: bclr r9.0x0
0d1682  LAB_0d1682: cmp r8,0x220c
0d1686  jmpr cc_SLT,0x0d168c
0d1688  bset r9.0x1
0d168a  jmpr cc_UC,0x0d168e
0d168c  LAB_0d168c: bclr r9.0x1
0d168e  LAB_0d168e: jb r9.0x0,0x0d1696
0d1692  jnb r9.0x1,0x0d16a6
0d1696  LAB_0d1696: jnb 0xfd6c.0x1,0x0d16a8
0d169a  jnb 0xfd68.0xa,0x0d16a8
0d169e  jnb 0xfd6e.0x3,0x0d16a8
0d16a2  bset 0xfd6c.0x2
0d16a4  jmpr cc_UC,0x0d16a8
0d16a6  LAB_0d16a6: bclr 0xfd6c.0x2
0d16a8  LAB_0d16a8: jnb 0xfd6c.0x2,0x0d16b2
0d16ac  bset 0xfd6c.0x6
0d16ae  bset 0xfd6c.0x5
0d16b0  jmpr cc_UC,0x0d16c6
0d16b2  LAB_0d16b2: jnb r9.0x0,0x0d16ba
0d16b6  bset 0xfd6c.0x5
0d16b8  jmpr cc_UC,0x0d16bc
0d16ba  LAB_0d16ba: bclr 0xfd6c.0x5
0d16bc  LAB_0d16bc: jnb r9.0x1,0x0d16c4
0d16c0  bset 0xfd6c.0x6
0d16c2  jmpr cc_UC,0x0d16c6
0d16c4  LAB_0d16c4: bclr 0xfd6c.0x6
0d16c6  LAB_0d16c6: jnb 0xfd68.0x4,0x0d16d6
0d16ca  jnb 0xfd6e.0xc,0x0d16d6
0d16ce  jb 0xfd6c.0x6,0x0d16d6
0d16d2  bset 0xfd6a.0x3
0d16d4  jmpr cc_UC,0x0d16d8
0d16d6  LAB_0d16d6: bclr 0xfd6a.0x3
0d16d8  LAB_0d16d8: jb 0xfd6e.0x2,0x0d16e8
0d16dc  jb 0xfd6e.0x4,0x0d16e8
0d16e0  jnb 0xfd6c.0x6,0x0d16f0
0d16e4  jnb 0xfd6e.0x3,0x0d16f0
0d16e8  LAB_0d16e8: jnb 0xfd6e.0xc,0x0d16f0
0d16ec  bset 0xfd6a.0x4
0d16ee  jmpr cc_UC,0x0d16f2
0d16f0  LAB_0d16f0: bclr 0xfd6a.0x4
0d16f2  LAB_0d16f2: jnb 0xfd68.0x2,0x0d1702
0d16f6  jmpr cc_UC,0x0d16f8
0d16f8  LAB_0d16f8: jnb 0xfd6e.0xd,0x0d1702
0d16fc  jmpr cc_UC,0x0d16fe
0d16fe  LAB_0d16fe: bset 0xff10.0x6
0d1700  jmpr cc_UC,0x0d1704
0d1702  LAB_0d1702: bclr 0xff10.0x6
0d1704  LAB_0d1704: bmov r9.0x0,0xff10.0x6
0d1708  jb 0xfd6e.0xd,0x0d1714
0d170c  jnb 0xfd68.0xe,0x0d1714
0d1710  bset 0xfd68.0x9
0d1712  jmpr cc_UC,0x0d171e
0d1714  LAB_0d1714: jnb r9.0x0,0x0d171e
0d1718  jb 0xfd68.0x6,0x0d171e
0d171c  bclr 0xfd68.0x9
0d171e  LAB_0d171e: jb 0xfd6e.0x2,0x0d172a
0d1722  jmpr cc_UC,0x0d1724
0d1724  LAB_0d1724: jb 0xfd6e.0x4,0x0d172a
0d1728  jmpr cc_UC,0x0d173a
0d172a  LAB_0d172a: jb 0xfd6e.0xd,0x0d1730
0d172e  jmpr cc_UC,0x0d173a
0d1730  LAB_0d1730: jnb 0xfd68.0x9,0x0d173a
0d1734  jmpr cc_UC,0x0d1736
0d1736  LAB_0d1736: bset 0xff10.0x6
0d1738  jmpr cc_UC,0x0d173c
0d173a  LAB_0d173a: bclr 0xff10.0x6
0d173c  LAB_0d173c: bmov 0xfd6a.0x1,0xff10.0x6
0d1740  bmov 0xfd68.0x6,r9.0x0
0d1744  jnb 0xfd68.0x4,0x0d1750
0d1748  jnb 0xfd6e.0xd,0x0d1750
0d174c  bset 0xfd68.0xf
0d174e  jmpr cc_UC,0x0d1752
0d1750  LAB_0d1750: bclr 0xfd68.0xf
0d1752  LAB_0d1752: jnb 0xfd68.0x4,0x0d176a
0d1756  jnb 0xfd6e.0xe,0x0d176a
0d175a  jnb 0xfd6c.0x5,0x0d1766
0d175e  movb RL4,0x2249
0d1762  cmpb RL4,#0x0
0d1764  jmpr cc_NE,0x0d176a
0d1766  LAB_0d1766: bset 0xfd6a.0xc
0d1768  jmpr cc_UC,0x0d176c
0d176a  LAB_0d176a: bclr 0xfd6a.0xc
0d176c  LAB_0d176c: jb 0xfd6e.0x2,0x0d177c
0d1770  jb 0xfd6e.0x4,0x0d177c
0d1774  jnb 0xfd6c.0x5,0x0d178c
0d1778  jnb 0xfd6e.0x3,0x0d178c
0d177c  LAB_0d177c: jnb 0xfd6e.0xe,0x0d178c
0d1780  movb RL4,0x2249
0d1784  cmpb RL4,#0x0
0d1786  jmpr cc_EQ,0x0d178c
0d1788  bset 0xfd6a.0xd
0d178a  jmpr cc_UC,0x0d178e
0d178c  LAB_0d178c: bclr 0xfd6a.0xd
0d178e  LAB_0d178e: jnb 0xfd68.0x2,0x0d179e
0d1792  jmpr cc_UC,0x0d1794
0d1794  LAB_0d1794: jnb 0xfd6e.0xf,0x0d179e
0d1798  jmpr cc_UC,0x0d179a
0d179a  LAB_0d179a: bset 0xff10.0x6
0d179c  jmpr cc_UC,0x0d17a0
0d179e  LAB_0d179e: bclr 0xff10.0x6
0d17a0  LAB_0d17a0: bmov r9.0x0,0xff10.0x6
0d17a4  jb 0xfd6e.0xf,0x0d17b0
0d17a8  jnb 0xfd6a.0x7,0x0d17b0
0d17ac  bset 0xfd68.0x8
0d17ae  jmpr cc_UC,0x0d17ba
0d17b0  LAB_0d17b0: jnb r9.0x0,0x0d17ba
0d17b4  jb 0xfd68.0x7,0x0d17ba
0d17b8  bclr 0xfd68.0x8
0d17ba  LAB_0d17ba: jb 0xfd6e.0x2,0x0d17c6
0d17be  jmpr cc_UC,0x0d17c0
0d17c0  LAB_0d17c0: jb 0xfd6e.0x4,0x0d17c6
0d17c4  jmpr cc_UC,0x0d17e0
0d17c6  LAB_0d17c6: jb 0xfd6e.0xf,0x0d17cc
0d17ca  jmpr cc_UC,0x0d17e0
0d17cc  LAB_0d17cc: jb 0xfd68.0x8,0x0d17d2
0d17d0  jmpr cc_UC,0x0d17e0
0d17d2  LAB_0d17d2: movb RL4,0x2249
0d17d6  cmpb RL4,#0x0
0d17d8  jmpr cc_EQ,0x0d17e0
0d17da  jmpr cc_UC,0x0d17dc
0d17dc  LAB_0d17dc: bset 0xff10.0x6
0d17de  jmpr cc_UC,0x0d17e2
0d17e0  LAB_0d17e0: bclr 0xff10.0x6
0d17e2  LAB_0d17e2: bmov 0xfd6a.0xa,0xff10.0x6
0d17e6  bmov 0xfd68.0x7,r9.0x0
0d17ea  jnb 0xfd68.0x4,0x0d17fa
0d17ee  jmpr cc_UC,0x0d17f0
0d17f0  LAB_0d17f0: jnb 0xfd6e.0xf,0x0d17fa
0d17f4  jmpr cc_UC,0x0d17f6
0d17f6  LAB_0d17f6: bset 0xff10.0x6
0d17f8  jmpr cc_UC,0x0d17fc
0d17fa  LAB_0d17fa: bclr 0xff10.0x6
0d17fc  LAB_0d17fc: bmov 0xfd6a.0x8,0xff10.0x6
0d1800  jb 0xfd30.0x8,0x0d1808
0d1804  jnb 0xfd30.0x9,0x0d1814
0d1808  LAB_0d1808: movb RL4,0x1e53
0d180c  movb 0xe2f0,RL4
0d1810  bclr 0xfd68.0x5
0d1812  jmpr cc_UC,0x0d1850
0d1814  LAB_0d1814: movb RL4,0xe2f0
0d1818  cmpb RL4,#0x0
0d181a  jmpr cc_EQ,0x0d182a
0d181c  movbz r12,RL4
0d181e  mov r13,#0x1
0d1820  calls 0x099064
0d1824  movb 0xe2f0,RL4
0d1828  jmpr cc_UC,0x0d1850
0d182a  LAB_0d182a: jnb 0xfdaa.0xc,0x0d184a
0d182e  jmpr cc_UC,0x0d1830
0d1830  LAB_0d1830: movb RL4,0xe382
0d1834  cmpb RL4,0x214f
0d1838  jmpr cc_UGT,0x0d183c
0d183a  jmpr cc_UC,0x0d184a
0d183c  LAB_0d183c: movb RL4,0x2248
0d1840  cmpb RL4,#0x0
0d1842  jmpr cc_EQ,0x0d184a
0d1844  jmpr cc_UC,0x0d1846
0d1846  LAB_0d1846: bset 0xff10.0x6
0d1848  jmpr cc_UC,0x0d184c
0d184a  LAB_0d184a: bclr 0xff10.0x6
0d184c  LAB_0d184c: bmov 0xfd68.0x5,0xff10.0x6
0d1850  LAB_0d1850: jb 0xfd70.0x6,0x0d185c
0d1854  jmpr cc_UC,0x0d1856
0d1856  LAB_0d1856: jb 0xfd70.0x5,0x0d185c
0d185a  jmpr cc_UC,0x0d1860
0d185c  LAB_0d185c: bset 0xff10.0x6
0d185e  jmpr cc_UC,0x0d1862
0d1860  LAB_0d1860: bclr 0xff10.0x6
0d1862  LAB_0d1862: bmov r9.0x0,0xff10.0x6
0d1866  jnb 0xfdaa.0xc,0x0d1872
0d186a  jb 0xfd68.0xb,0x0d1872
0d186e  bset 0xfd68.0xd
0d1870  jmpr cc_UC,0x0d187c
0d1872  LAB_0d1872: jnb r9.0x0,0x0d187c
0d1876  jb 0xfd68.0xc,0x0d187c
0d187a  bclr 0xfd68.0xd
0d187c  LAB_0d187c: jnb 0xfd68.0x5,0x0d1892
0d1880  jmpr cc_UC,0x0d1882
0d1882  LAB_0d1882: jb 0xfd68.0xd,0x0d1888
0d1886  jmpr cc_UC,0x0d1892
0d1888  LAB_0d1888: jnb 0xfd6e.0x9,0x0d1892
0d188c  jmpr cc_UC,0x0d188e
0d188e  LAB_0d188e: bset 0xff10.0x6
0d1890  jmpr cc_UC,0x0d1894
0d1892  LAB_0d1892: bclr 0xff10.0x6
0d1894  LAB_0d1894: bmov 0xfd66.0xb,0xff10.0x6
0d1898  bmov 0xfd68.0xc,r9.0x0
0d189c  movb RL4,0x1e56
0d18a0  movb 0xe2f1,RL4
0d18a4  bclr 0xfd66.0xe
0d18a6  movb RL5,0xe013
0d18aa  cmpb RL5,0x1975
0d18ae  jmpr cc_C,0x0d18be
0d18b0  jmpr cc_UC,0x0d18b2
0d18b2  LAB_0d18b2: movb RL4,0xe013
0d18b6  cmpb RL4,0x1974
0d18ba  jmpr cc_UGT,0x0d18be
0d18bc  jmpr cc_UC,0x0d18c2
0d18be  LAB_0d18be: bset 0xff10.0x6
0d18c0  jmpr cc_UC,0x0d18c4
0d18c2  LAB_0d18c2: bclr 0xff10.0x6
0d18c4  LAB_0d18c4: bmov 0xfd66.0xf,0xff10.0x6
0d18c8  mov r4,0xd198
0d18cc  cmp r4,0x1cfa
0d18d0  jmpr cc_NC,0x0d18d6
0d18d2  bset 0xff10.0x6
0d18d4  jmpr cc_UC,0x0d18d8
0d18d6  LAB_0d18d6: bclr 0xff10.0x6
0d18d8  LAB_0d18d8: bmov 0xfd66.0xd,0xff10.0x6
0d18dc  mov r4,0xd198
0d18e0  cmp r4,0x1ce2
0d18e4  jmpr cc_ULE,0x0d18ea
0d18e6  bset 0xff10.0x6
0d18e8  jmpr cc_UC,0x0d18ec
0d18ea  LAB_0d18ea: bclr 0xff10.0x6
0d18ec  LAB_0d18ec: bmov 0xfd66.0xc,0xff10.0x6
0d18f0  jb 0xfd6c.0xe,0x0d1946
0d18f4  jb 0xfd1c.0xe,0x0d1946
0d18f8  jb 0xfd1e.0x4,0x0d1946
0d18fc  mov r4,0xc946
0d1900  jb r4.0x3,0x0d1946
0d1904  jnb 0xfd6c.0xb,0x0d1946
0d1908  jb 0xfd6c.0xa,0x0d1946
0d190c  jb 0xfd6c.0x9,0x0d1946
0d1910  jb 0xfd6e.0x0,0x0d1946
0d1914  jb 0xfd6c.0xf,0x0d1946
0d1918  jb 0xfd66.0xf,0x0d1946
0d191c  jb 0xfd66.0xc,0x0d1946
0d1920  jb 0xfd66.0xd,0x0d1946
0d1924  movbs r12,0xe2c1
0d1928  calls 0x098fee
0d192c  cmp r4,0x1cca
0d1930  jmpr cc_SGT,0x0d1946
0d1932  mov r4,0xc946
0d1936  jb r4.0x8,0x0d1946
0d193a  mov r5,0xc94a
0d193e  jb r5.0x5,0x0d1946
0d1942  jnb 0xfd6a.0x6,0x0d194a
0d1946  LAB_0d1946: bclr 0xfd6c.0x3
0d1948  jmpr cc_UC,0x0d194c
0d194a  LAB_0d194a: bset 0xfd6c.0x3
0d194c  LAB_0d194c: mov r4,0xd392
0d1950  cmp r4,0xe4a8
0d1954  jmpr cc_ULE,0x0d1970
0d1956  jmpr cc_UC,0x0d1958
0d1958  LAB_0d1958: jb 0xfd6e.0xc,0x0d1970
0d195c  jmpr cc_UC,0x0d195e
0d195e  LAB_0d195e: jb 0xfd6e.0xd,0x0d1970
0d1962  jmpr cc_UC,0x0d1964
0d1964  LAB_0d1964: jb 0xfd6e.0xe,0x0d1970
0d1968  jmpr cc_UC,0x0d196a
0d196a  LAB_0d196a: jb 0xfd6e.0xf,0x0d1970
0d196e  jmpr cc_UC,0x0d1974
0d1970  LAB_0d1970: bset 0xff10.0x6
0d1972  jmpr cc_UC,0x0d1976
0d1974  LAB_0d1974: bclr 0xff10.0x6
0d1976  LAB_0d1976: bmov 0xfd68.0x3,0xff10.0x6
0d197a  bmovn 0xfd68.0x1,0xfd68.0x3
0d197e  jnb 0xfd6e.0x4,0x0d199c
0d1982  mov r4,0xe494
0d1986  cmp r4,#0x0
0d1988  jmpr cc_EQ,0x0d1998
0d198a  mov r12,r4
0d198c  mov r13,#0x1
0d198e  calls 0x09909e
0d1992  mov 0xe494,r4
0d1996  jmpr cc_UC,0x0d19a6
0d1998  LAB_0d1998: bset 0xfd6c.0x4
0d199a  jmpr cc_UC,0x0d19a6
0d199c  LAB_0d199c: mov r4,0x1e4e
0d19a0  mov 0xe494,r4
0d19a4  bclr 0xfd6c.0x4
0d19a6  LAB_0d19a6: jnb 0xfd6c.0x3,0x0d19f0
0d19aa  jb 0xfd6c.0x4,0x0d19f0
0d19ae  bclr 0xfd68.0x2
0d19b0  jnb 0xfd6c.0x0,0x0d19c6
0d19b4  jmpr cc_UC,0x0d19b6
0d19b6  LAB_0d19b6: jb 0xfd6c.0xd,0x0d19bc
0d19ba  jmpr cc_UC,0x0d19c6
0d19bc  LAB_0d19bc: mov r4,0xe490
0d19c0  cmp r4,#0x0
0d19c2  jmpr cc_NE,0x0d19e4
0d19c4  jmpr cc_UC,0x0d19c6
0d19c6  LAB_0d19c6: jb 0xfd6a.0x4,0x0d19de
0d19ca  jmpr cc_UC,0x0d19cc
0d19cc  LAB_0d19cc: jb 0xfd6a.0x1,0x0d19de
0d19d0  jmpr cc_UC,0x0d19d2
0d19d2  LAB_0d19d2: jb 0xfd6a.0xd,0x0d19de
0d19d6  jmpr cc_UC,0x0d19d8
0d19d8  LAB_0d19d8: jb 0xfd6a.0xa,0x0d19de
0d19dc  jmpr cc_UC,0x0d19e8
0d19de  LAB_0d19de: jb 0xfd6c.0xc,0x0d19e4
0d19e2  jmpr cc_UC,0x0d19e8
0d19e4  LAB_0d19e4: bset 0xff10.0x6
0d19e6  jmpr cc_UC,0x0d19ea
0d19e8  LAB_0d19e8: bclr 0xff10.0x6
0d19ea  LAB_0d19ea: bmov 0xfd68.0x0,0xff10.0x6
0d19ee  jmpr cc_UC,0x0d19f4
0d19f0  LAB_0d19f0: bset 0xfd68.0x2
0d19f2  bclr 0xfd68.0x0
0d19f4  LAB_0d19f4: jnb 0xfd6e.0x1,0x0d1a04
0d19f8  mov 0xe490,0xff1c
0d19fc  mov 0xe492,0xff1c
0d1a00  jmpa cc_UC,0x0d1bae
0d1a04  LAB_0d1a04: jb 0xfd6e.0x3,0x0d1a0c
0d1a08  jnb 0xfd6e.0x4,0x0d1a1c
0d1a0c  LAB_0d1a0c: jnb 0xfd6a.0x0,0x0d1a14
0d1a10  jnb 0xfd68.0xf,0x0d1a40
0d1a14  LAB_0d1a14: jnb 0xfd6a.0x9,0x0d1a1c
0d1a18  jnb 0xfd6a.0x8,0x0d1a40
0d1a1c  LAB_0d1a1c: jb 0xfd6a.0x0,0x0d1a24
0d1a20  jnb 0xfd6a.0x9,0x0d1a2c
0d1a24  LAB_0d1a24: jnb 0xfd6e.0x2,0x0d1a2c
0d1a28  jb 0xfd68.0x4,0x0d1a40
0d1a2c  LAB_0d1a2c: jnb 0xfd6e.0x3,0x0d1a4e
0d1a30  jb 0xfd6a.0x5,0x0d1a40
0d1a34  jb 0xfd6a.0x2,0x0d1a40
0d1a38  jb 0xfd6a.0xe,0x0d1a40
0d1a3c  jnb 0xfd6a.0xb,0x0d1a4e
0d1a40  LAB_0d1a40: bset 0xfd6c.0x7
0d1a42  mov r4,0xe4a2
0d1a46  mov 0xe490,r4
0d1a4a  jmpa cc_UC,0x0d1b9a
0d1a4e  LAB_0d1a4e: bclr 0xfd6c.0x7
0d1a50  jb 0xfd6a.0x3,0x0d1a64
0d1a54  jb 0xfd68.0xf,0x0d1a64
0d1a58  jb 0xfd6a.0xc,0x0d1a64
0d1a5c  jb 0xfd6a.0x8,0x0d1a64
0d1a60  jmpa cc_UC,0x0d1b98
0d1a64  LAB_0d1a64: jb 0xfd6e.0x3,0x0d1a6c
0d1a68  jmpa cc_UC,0x0d1b98
0d1a6c  LAB_0d1a6c: bset 0xfd6c.0x8
0d1a6e  movb RL4,0x22d6
0d1a72  cmpb RL4,#0x0
0d1a74  jmpr cc_EQ,0x0d1a80
0d1a76  mov r4,0xe4a2
0d1a7a  mov 0xe49a,r4
0d1a7e  jmpr cc_UC,0x0d1a88
0d1a80  LAB_0d1a80: mov r4,0xe490
0d1a84  mov 0xe49a,r4
0d1a88  LAB_0d1a88: mov r12,0xe4a2
0d1a8c  mov r13,0x1a16
0d1a90  calls 0x098c20
0d1a94  mov 0xe49c,r4
0d1a98  jb 0xfd6a.0x3,0x0d1aa0
0d1a9c  jnb 0xfd68.0xf,0x0d1b1c
0d1aa0  LAB_0d1aa0: jnb 0xfd68.0xf,0x0d1ae6
0d1aa4  mov r12,#0x772a
0d1aa8  mov r13,0xe4a2
0d1aac  calls 0x097dbc
0d1ab0  mov r7,r4
0d1ab2  jnb 0xfd6a.0x0,0x0d1ac6
0d1ab6  mov r12,0xe496
0d1aba  mov r13,r7
0d1abc  calls 0x09854e
0d1ac0  mov 0xe496,r4
0d1ac4  jmpr cc_UC,0x0d1ad4
0d1ac6  LAB_0d1ac6: mov r12,0xe49a
0d1aca  mov r13,r7
0d1acc  calls 0x09854e
0d1ad0  mov 0xe496,r4
0d1ad4  LAB_0d1ad4: mov r12,0xe490
0d1ad8  mov r13,0xe496
0d1adc  calls 0x098a34
0d1ae0  mov 0xe490,r4
0d1ae4  jmpr cc_UC,0x0d1b9a
0d1ae6  LAB_0d1ae6: movb RL4,0x22d7
0d1aea  cmpb RL4,#0x0
0d1aec  jmpr cc_EQ,0x0d1afe
0d1aee  mov r12,0xe49a
0d1af2  mov r13,0xe49c
0d1af6  calls 0x09854e
0d1afa  mov r7,r4
0d1afc  jmpr cc_UC,0x0d1b0c
0d1afe  LAB_0d1afe: mov r12,0xe49a
0d1b02  mov r13,0x220e
0d1b06  calls 0x09854e
0d1b0a  mov r7,r4
0d1b0c  LAB_0d1b0c: mov r12,0xe490
0d1b10  mov r13,r7
0d1b12  calls 0x098a34
0d1b16  mov 0xe490,r4
0d1b1a  jmpr cc_UC,0x0d1b9a
0d1b1c  LAB_0d1b1c: jnb 0xfd6a.0x8,0x0d1b62
0d1b20  mov r12,#0x7722
0d1b24  mov r13,0xe4a2
0d1b28  calls 0x097dbc
0d1b2c  mov r7,r4
0d1b2e  jnb 0xfd6a.0x9,0x0d1b42
0d1b32  mov r12,0xe498
0d1b36  mov r13,r7
0d1b38  calls 0x09909e
0d1b3c  mov 0xe498,r4
0d1b40  jmpr cc_UC,0x0d1b50
0d1b42  LAB_0d1b42: mov r12,0xe49a
0d1b46  mov r13,r7
0d1b48  calls 0x09909e
0d1b4c  mov 0xe498,r4
0d1b50  LAB_0d1b50: mov r12,0xe490
0d1b54  mov r13,0xe498
0d1b58  calls 0x0989c6
0d1b5c  mov 0xe490,r4
0d1b60  jmpr cc_UC,0x0d1b9a
0d1b62  LAB_0d1b62: movb RL4,0x22d7
0d1b66  cmpb RL4,#0x0
0d1b68  jmpr cc_EQ,0x0d1b7a
0d1b6a  mov r12,0xe49a
0d1b6e  mov r13,0xe49c
0d1b72  calls 0x09909e
0d1b76  mov r7,r4
0d1b78  jmpr cc_UC,0x0d1b88
0d1b7a  LAB_0d1b7a: mov r12,0xe49a
0d1b7e  mov r13,0x2206
0d1b82  calls 0x09909e
0d1b86  mov r7,r4
0d1b88  LAB_0d1b88: mov r12,0xe490
0d1b8c  mov r13,r7
0d1b8e  calls 0x0989c6
0d1b92  mov 0xe490,r4
0d1b96  jmpr cc_UC,0x0d1b9a
0d1b98  LAB_0d1b98: bclr 0xfd6c.0x8
0d1b9a  LAB_0d1b9a: mov r12,0xe490
0d1b9e  mov r13,0x2212
0d1ba2  mov r14,0x2210
0d1ba6  calls 0x098a20
0d1baa  mov 0xe492,r4
0d1bae  LAB_0d1bae: movb RL4,0xe2f6
0d1bb2  movb 0xe2f2,RL4
0d1bb6  bmov 0xfd68.0x4,0xfd6e.0x3
0d1bba  bmov 0xfd68.0xa,0xfd6e.0x2
0d1bbe  bmov 0xfd68.0xb,0xfdaa.0xc
0d1bc2  bmov 0xfd68.0xe,0xfd6e.0xd
0d1bc6  bmov 0xfd6a.0x0,0xfd68.0xf
0d1bca  bmov 0xfd6a.0x2,0xfd6a.0x1
0d1bce  bmov 0xfd6a.0x5,0xfd6a.0x4
0d1bd2  bmov 0xfd6a.0x7,0xfd6e.0xf
0d1bd6  bmov 0xfd6a.0x9,0xfd6a.0x8
0d1bda  bmov 0xfd6a.0xb,0xfd6a.0xa
0d1bde  bmov 0xfd6a.0xe,0xfd6a.0xd
0d1be2  bmov 0xfd6a.0xf,0xfd6e.0xa
0d1be6  bmov 0xfd6c.0x1,0xfd6c.0x0
0d1bea  mov r7,[r0+]
0d1bec  mov r8,[r0+]
0d1bee  mov r9,[r0+]
0d1bf0  rets
*/
