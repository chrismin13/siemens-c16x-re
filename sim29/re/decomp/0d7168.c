// tq_antijerk_ctrl_10ms @ 0d7168  (1740 bytes)

/* 10 ms (task 0x14 0d2894) active driveline anti-jerk controller: Luenberger RPM observer
   (0xD316:0xD314, gear inv-inertia 0xF5846, obs-fb 0xF58D4), 2nd-order IIR filter
   (0xF1A38..0xF1A40), per-gear 8x8 gain maps 0xF8C8A..0xF8E8A/0xF1250 -> spark torque damp 0xD318
   (S75 0d23ee/0d2758) */

void tq_antijerk_ctrl_10ms(void)

{
  int iVar1;
  undefined2 uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  undefined1 uVar7;
  byte bVar8;
  char cVar9;
  undefined2 uVar10;
  ushort uVar11;
  short sVar12;
  undefined2 uVar13;
  ushort uVar14;
  ushort unaff_r7;
  undefined4 uVar15;
  
  uVar10 = v_tq_antijerk_out;
  DAT_00d322 = uVar10;
  uVar11 = v_mon_flags_fd2c;
  if (((uVar11 & 0x2000) == 0) ||
     ((uVar11 = v_eng_state_flags, (uVar11 & 0x1000) != 0 && (DAT_0f222d == '\0')))) {
    uVar11 = PSW;
    PSW = uVar11 | 0x40;
  }
  else {
    uVar11 = PSW;
    PSW = uVar11 & 0xffbf;
  }
  uVar14 = PSW;
  uVar11 = v_eng_state_flags;
  if ((uVar11 & 0x100) == 0) {
    uVar11 = v_baro_hist_flags;
    if ((((uVar11 & 0x1000) == 0) && (DAT_0f222c == '\0')) ||
       (uVar11 = v_baro_hist_flags, (uVar11 & 0x8000) != 0)) {
      uVar11 = DAT_00fd7e;
      DAT_00fd7e = uVar11 | 0x8000;
    }
    else {
      uVar11 = DAT_00fd7e;
      if ((uVar11 & 0x8000) == 0) {
        cVar9 = DAT_00e33f;
        if (cVar9 != '\0') {
          DAT_00e33f = cVar9 + -1;
        }
      }
      else {
        uVar11 = DAT_00fd7e;
        DAT_00fd7e = uVar11 & 0x7fff;
        DAT_00e33f = DAT_0f1ed0;
      }
    }
    uVar11 = DAT_00fd7e;
    if ((((uVar11 & 0x8000) == 0) && (uVar11 = v_tq_flags_a, (uVar11 & 0x40) == 0)) &&
       ((uVar11 = v_inj_cut_flags, (uVar11 & 0x10) == 0 &&
        ((DAT_0f222b != '\0' || (uVar11 = v_sys_cfg_flags, (uVar11 & 8) == 0)))))) {
      cVar9 = DAT_00e33e;
      if (cVar9 != '\0') {
        DAT_00e33e = cVar9 + -1;
      }
      uVar11 = DAT_00fd7e;
      if ((uVar11 & 0x4000) != 0) {
        uVar11 = DAT_00fd7e;
        DAT_00fd7e = uVar11 & 0xbfff;
        DAT_00d320 = 0;
        uVar10 = v_rpm_u16;
        v_tq_antijerk_rpm_obs = uVar10;
        DAT_00d314 = 0;
        DAT_00d324 = 0;
        DAT_00d326 = 0;
        DAT_00d32a = 0;
        DAT_00d32c = 0;
        DAT_00d32e = 0;
      }
    }
    else {
      uVar11 = DAT_00fd7e;
      if ((uVar11 & 0x4000) == 0) {
        uVar11 = DAT_00fd7e;
        DAT_00fd7e = uVar11 | 0x4000;
        DAT_00e33e = DAT_0f1ecf;
      }
    }
    if ((((((uVar14 & 0x40) == 0) || (uVar11 = DAT_00fd7e, (uVar11 & 0x4000) != 0)) ||
         (cVar9 = DAT_00e33e, cVar9 != '\0')) ||
        ((uVar11 = DAT_00fd7e, (uVar11 & 0x8000) != 0 || (cVar9 = DAT_00e33f, cVar9 != '\0')))) ||
       ((uVar11 = v_rpm_u16, c_antijerk_rpm_max <= uVar11 || (uVar11 <= c_antijerk_rpm_min)))) {
      uVar11 = DAT_00fd7e;
      DAT_00fd7e = uVar11 & 0xefff;
    }
    else {
      uVar11 = DAT_00fd7e;
      DAT_00fd7e = uVar11 | 0x1000;
    }
    uVar2 = v_tq_spark_lim;
    uVar10 = v_tq_loss;
    uVar10 = lib_add_sat_s16(uVar2,uVar10);
    DAT_00d332 = uVar10;
    uVar11 = v_sys_cfg_flags;
    if ((uVar11 & 8) == 0) {
      uVar7 = v_gear_mt;
      uVar10 = lib_step1d_u16_x8(0x79d6,uVar7);
    }
    else {
      uVar7 = v_gear_at;
      uVar10 = lib_step1d_u16_x8(0x79ce,uVar7);
    }
    uVar2 = DAT_00d32a;
    uVar15 = lib_mul_s16_u16_s32(uVar2,uVar10);
    sVar12 = (short)((uint)uVar15 >> 0x10);
    uVar11 = (ushort)uVar15;
    if ((short)((sVar12 + 0xb) - (ushort)(uVar11 < 0xc290)) < 0 ==
        (SBORROW2(sVar12,-0xb) != SBORROW2(sVar12 + 0xb,(ushort)(uVar11 < 0xc290)))) {
      uVar14 = (ushort)(uVar11 < 0x3d5d);
      if ((sVar12 - 10U != uVar14 || uVar11 != 0x3d5d) &&
          (short)((sVar12 - 10U) - uVar14) < 0 ==
          (SBORROW2(sVar12,10) != SBORROW2(sVar12 + -10,(ushort)(uVar11 < 0x3d5d)))) {
        uVar15 = 0xa3d5d;
      }
    }
    else {
      uVar15 = 0xfff5c290;
    }
    uVar15 = lib_mul_s32_u16_sat((short)uVar15,(short)((uint)uVar15 >> 0x10),0x19);
    uVar11 = (ushort)uVar15 >> 9 | (short)((uint)uVar15 >> 0x10) << 7;
    DAT_00d334 = uVar11;
    uVar10 = DAT_00d332;
    lib_sub_sat_s16(uVar10,uVar11);
    uVar11 = v_sys_cfg_flags;
    if ((uVar11 & 8) == 0) {
      uVar7 = v_gear_mt;
      lib_axis_idx_a_u8(0xfb5,0x3d,uVar7);
      lib_split1d_step_u16((short)&DAT_0f1846,0x3d);
      uVar15 = lib_rt_mul_32x32();
      uVar15 = lib_shr_s32((short)uVar15,(short)((uint)uVar15 >> 0x10),5);
    }
    else {
      uVar7 = v_gear_at;
      lib_axis_idx_a_u8(0xf9a,0x3d,uVar7);
      lib_split1d_step_u16((short)&DAT_0f1836,0x3d);
      uVar15 = lib_rt_mul_32x32();
      uVar15 = lib_shr_s32((short)uVar15,(short)((uint)uVar15 >> 0x10),5);
    }
    uVar10 = DAT_00d314;
    uVar2 = v_tq_antijerk_rpm_obs;
    uVar15 = lib_add_sat_s32((short)uVar15,(short)((uint)uVar15 >> 0x10),uVar10,uVar2);
    DAT_00d314 = (short)uVar15;
    v_tq_antijerk_rpm_obs = (short)((uint)uVar15 >> 0x10);
    uVar10 = DAT_00d326;
    DAT_00d328 = uVar10;
    uVar10 = DAT_00d324;
    DAT_00d326 = uVar10;
    uVar2 = v_tq_antijerk_rpm_obs;
    uVar10 = v_rpm_u16;
    sVar12 = lib_sub_s16_u16_sat_s16(uVar2,uVar10);
    DAT_00d32a = sVar12;
    if (DAT_0f1cb4 < sVar12) {
      DAT_00d324 = DAT_0f1cb4;
    }
    else {
      sVar12 = DAT_00d32a;
      if (sVar12 < DAT_0f1cb6) {
        DAT_00d324 = DAT_0f1cb6;
      }
      else {
        uVar10 = DAT_00d32a;
        DAT_00d324 = uVar10;
      }
    }
    uVar10 = DAT_00d32e;
    DAT_00d330 = uVar10;
    uVar10 = DAT_00d32c;
    DAT_00d32e = uVar10;
    sVar12 = DAT_00d324;
    sVar3 = DAT_00d326;
    sVar4 = DAT_00d328;
    sVar5 = DAT_00d32e;
    sVar6 = DAT_00d330;
    iVar1 = (((int)c_antijerk_iir_b0 * (int)sVar12 + (int)c_antijerk_iir_b1 * (int)sVar3 +
             (int)c_antijerk_iir_b2 * (int)sVar4) - (int)c_antijerk_iir_a1 * (int)sVar5) -
            (int)c_antijerk_iir_a2 * (int)sVar6;
    uVar15 = lib_shr_s32((short)iVar1,(short)((uint)iVar1 >> 0x10),0xe,iVar1);
    uVar14 = (ushort)((uint)uVar15 >> 0x10);
    uVar11 = (ushort)uVar15;
    if (uVar14 == uVar11 < 0x7fff && uVar11 == 0x7fff ||
        (short)uVar14 < (short)(ushort)(uVar11 < 0x7fff)) {
      if ((short)((uVar14 + 1) - (ushort)(uVar11 < 0x8000)) < 0 ==
          (SBORROW2(uVar14,-1) != SBORROW2(uVar14 + 1,(ushort)(uVar11 < 0x8000)))) {
        DAT_00d32c = uVar11;
      }
      else {
        DAT_00d32c = 0x8000;
      }
    }
    else {
      DAT_00d32c = 0x7fff;
    }
    uVar10 = DAT_00d324;
    sVar12 = DAT_00d32c;
    uVar10 = lib_sub_sat_s16(uVar10,sVar12 >> 6);
    DAT_00d31a = uVar10;
    uVar11 = v_sys_cfg_flags;
    if ((uVar11 & 8) == 0) {
      uVar7 = v_gear_mt;
      uVar13 = lib_step1d_u16_x8(0x79e6,uVar7);
      uVar2 = DAT_00d320;
      uVar10 = DAT_00d31a;
      sVar12 = lib_lerp_s16(uVar2,uVar10,uVar13);
      DAT_00d320 = sVar12;
      uVar7 = v_gear_mt;
      sVar12 = lib_map2d_u16_x16y8(0x79fa,sVar12 + -0x8000,uVar7);
      DAT_00d31c = sVar12 + -0x8000;
      uVar10 = DAT_00d31a;
      sVar12 = lib_add_sat_s16(uVar10,sVar12 + -0x8000);
      DAT_00d31e = sVar12;
      uVar7 = v_gear_mt;
      sVar12 = lib_map2d_u16_x16y8(0x7a12,sVar12 + -0x8000,uVar7);
      v_tq_antijerk_out = sVar12 + -0x8000;
    }
    else {
      uVar7 = v_gear_at;
      uVar13 = lib_step1d_u16_x8(0x79de,uVar7);
      uVar2 = DAT_00d320;
      uVar10 = DAT_00d31a;
      sVar12 = lib_lerp_s16(uVar2,uVar10,uVar13);
      DAT_00d320 = sVar12;
      uVar7 = v_gear_at;
      sVar12 = lib_map2d_u16_x16y8(0x79ee,sVar12 + -0x8000,uVar7);
      DAT_00d31c = sVar12 + -0x8000;
      uVar10 = DAT_00d31a;
      sVar12 = lib_add_sat_s16(uVar10,sVar12 + -0x8000);
      DAT_00d31e = sVar12;
      uVar7 = v_gear_at;
      sVar12 = lib_map2d_u16_x16y8(0x7a06,sVar12 + -0x8000,uVar7);
      v_tq_antijerk_out = sVar12 + -0x8000;
    }
    uVar7 = v_rpm_u8;
    lib_axis_set_a_u8(0x12d8,0x3d,uVar7);
    uVar10 = v_tq_damped_ind;
    lib_axis_set_b_u16((short)&DAT_0f1710,0x3d,uVar10);
    uVar11 = v_sys_cfg_flags;
    if ((uVar11 & 8) == 0) {
      uVar7 = v_gear_mt;
      switch(uVar7) {
      case 0:
        uVar10 = lib_split2d_u16(0xc8a,0x3e);
        break;
      case 1:
        uVar10 = lib_split2d_u16(0xd0a,0x3e);
        break;
      case 2:
        uVar10 = lib_split2d_u16(0xd8a,0x3e);
        break;
      case 3:
        uVar10 = lib_split2d_u16(0xe0a,0x3e);
        break;
      case 4:
        uVar10 = lib_split2d_u16(0xe8a,0x3e);
        break;
      default:
        uVar10 = lib_split2d_u16((short)&m_antijerk_gain_mt_g5,0x3c);
      }
    }
    else {
      bVar8 = DAT_00e09f;
      if ((bVar8 & 1) == 0) {
        uVar7 = v_gear_at;
        switch(uVar7) {
        case 0:
          uVar10 = lib_split2d_u16(0xa0a,0x3e);
          break;
        case 1:
          uVar10 = lib_split2d_u16(0xa8a,0x3e);
          break;
        case 2:
          uVar10 = lib_split2d_u16(0xb0a,0x3e);
          break;
        case 3:
          uVar10 = lib_split2d_u16(0xb8a,0x3e);
          break;
        case 4:
          uVar10 = lib_split2d_u16(0xc0a,0x3e);
          break;
        default:
          uVar10 = lib_split2d_u16(0x11d0,0x3c);
        }
      }
      else {
        uVar7 = v_gear_at;
        switch(uVar7) {
        case 0:
          uVar10 = lib_split2d_u16(0x70a,0x3e);
          break;
        case 1:
          uVar10 = lib_split2d_u16(0x78a,0x3e);
          break;
        case 2:
          uVar10 = lib_split2d_u16(0x80a,0x3e);
          break;
        case 3:
          uVar10 = lib_split2d_u16(0x88a,0x3e);
          break;
        case 4:
          uVar10 = lib_split2d_u16(0x90a,0x3e);
          break;
        default:
          uVar10 = lib_split2d_u16(0x98a,0x3e);
        }
      }
    }
    uVar2 = v_tq_antijerk_out;
    uVar15 = lib_mul_s16_u16_s32(uVar2,uVar10);
    sVar12 = (short)((uint)uVar15 >> 0x10);
    uVar11 = (ushort)uVar15;
    if ((short)((sVar12 + 0xcd) - (ushort)(uVar11 < 0x3334)) < 0 ==
        (SBORROW2(sVar12,-0xcd) != SBORROW2(sVar12 + 0xcd,(ushort)(uVar11 < 0x3334)))) {
      uVar14 = (ushort)(uVar11 < 0xcb34);
      if ((sVar12 - 0xccU != uVar14 || uVar11 != 0xcb34) &&
          (short)((sVar12 - 0xccU) - uVar14) < 0 ==
          (SBORROW2(sVar12,0xcc) != SBORROW2(sVar12 + -0xcc,(ushort)(uVar11 < 0xcb34)))) {
        uVar15 = 0xcccb34;
      }
    }
    else {
      uVar15 = 0xff333334;
    }
    uVar15 = lib_mul_s32_u16_sat((short)uVar15,(short)((uint)uVar15 >> 0x10),5);
    unaff_r7 = (ushort)uVar15 >> 0xb | (short)((uint)uVar15 >> 0x10) << 5;
  }
  uVar11 = DAT_00fd7e;
  if (((uVar11 & 0x2000) == 0) && (uVar11 = DAT_00fd7e, (uVar11 & 0x1000) != 0)) {
    sVar12 = v_tq_antijerk_out;
    if (((DAT_0f1ca4 < sVar12) && (uVar11 = DAT_00fd7e, (uVar11 & 0x400) == 0)) ||
       (uVar11 = v_tq_flags_a, (uVar11 & 1) != 0)) {
      uVar11 = v_tq_flags_a;
      v_tq_flags_a = uVar11 | 1;
      if (DAT_0f222a == '\0') {
        sVar12 = v_tq_antijerk_out;
        if (sVar12 < DAT_0f1ca6) {
          sVar4 = DAT_00d322;
          sVar12 = v_tq_antijerk_out;
          sVar3 = v_tq_antijerk_out;
          if (sVar4 != sVar3 && sVar4 - sVar3 < 0 == SBORROW2(sVar4,sVar12)) {
            uVar11 = v_tq_flags_a;
            v_tq_flags_a = uVar11 & 0xfffe;
            uVar11 = DAT_00fd7e;
            DAT_00fd7e = uVar11 | 0x400;
          }
        }
      }
      else {
        uVar11 = v_tq_flags_a;
        v_tq_flags_a = uVar11 & 0xfffe;
        uVar11 = DAT_00fd7e;
        DAT_00fd7e = uVar11 | 0x400;
      }
    }
    sVar12 = v_tq_antijerk_out;
    if (((sVar12 < DAT_0f1ca0) && (uVar11 = DAT_00fd7e, (uVar11 & 0x400) == 0)) ||
       (uVar11 = v_tq_flags_a, (uVar11 & 2) != 0)) {
      uVar11 = v_tq_flags_a;
      v_tq_flags_a = uVar11 | 2;
      if (DAT_0f2229 == '\0') {
        sVar12 = v_tq_antijerk_out;
        if (DAT_0f1ca2 < sVar12) {
          sVar4 = DAT_00d322;
          sVar12 = v_tq_antijerk_out;
          sVar3 = v_tq_antijerk_out;
          if (sVar4 - sVar3 < 0 != SBORROW2(sVar4,sVar12)) {
            uVar11 = v_tq_flags_a;
            v_tq_flags_a = uVar11 & 0xfffd;
            uVar11 = DAT_00fd7e;
            DAT_00fd7e = uVar11 | 0x400;
          }
        }
      }
      else {
        uVar11 = v_tq_flags_a;
        v_tq_flags_a = uVar11 & 0xfffd;
        uVar11 = DAT_00fd7e;
        DAT_00fd7e = uVar11 | 0x400;
      }
    }
  }
  else {
    uVar11 = DAT_00fd7e;
    DAT_00fd7e = uVar11 & 0xdfff;
    uVar11 = DAT_00fd7e;
    DAT_00fd7e = uVar11 & 0xfbff;
    DAT_00f80c = 0;
    uVar11 = v_tq_flags_a;
    v_tq_flags_a = uVar11 & 0xfffd;
    uVar11 = v_tq_flags_a;
    v_tq_flags_a = uVar11 & 0xfffe;
  }
  uVar11 = DAT_00fd7e;
  if (((uVar11 & 0x400) != 0) && (uVar11 = DAT_00fd7e, (uVar11 & 0x800) == 0)) {
    DAT_00f80c = (ushort)(byte)PTR_DAT_0f1dee;
  }
  uVar10 = DAT_00fd7e;
  uVar11 = DAT_00fd7e;
  uVar14 = DAT_00fd7e;
  DAT_00fd7e = uVar14 & 0xf7ff | ((uVar11 & 0x400) >> 10) << 0xb;
  uVar11 = DAT_00fd7e;
  if ((uVar11 & 0x400) == 0) {
    DAT_00d312 = 0;
  }
  else {
    DAT_00d312 = unaff_r7;
  }
  return;
}


/* ---- disassembly ----
0d7168  mov [-r0],r9
0d716a  mov [-r0],r8
0d716c  mov [-r0],r7
0d716e  sub r0,#0x4
0d7170  mov r4,0xd318
0d7174  mov 0xd322,r4
0d7178  jb 0xfd2c.0xd,0x0d717e
0d717c  jmpr cc_UC,0x0d718e
0d717e  LAB_0d717e: jnb 0xfd30.0xc,0x0d7192
0d7182  jmpr cc_UC,0x0d7184
0d7184  LAB_0d7184: movb RL4,0x222d
0d7188  cmpb RL4,#0x0
0d718a  jmpr cc_NE,0x0d7192
0d718c  jmpr cc_UC,0x0d718e
0d718e  LAB_0d718e: bset 0xff10.0x6
0d7190  jmpr cc_UC,0x0d7194
0d7192  LAB_0d7192: bclr 0xff10.0x6
0d7194  LAB_0d7194: bmov r9.0x0,0xff10.0x6
0d7198  jnb 0xfd30.0x8,0x0d71a0
0d719c  jmpa cc_UC,0x0d777e
0d71a0  LAB_0d71a0: jb 0xfd1c.0xc,0x0d71ac
0d71a4  movb RL4,0x222c
0d71a8  cmpb RL4,#0x0
0d71aa  jmpr cc_EQ,0x0d71b0
0d71ac  LAB_0d71ac: jnb 0xfd1c.0xf,0x0d71b4
0d71b0  LAB_0d71b0: bset 0xfd7e.0xf
0d71b2  jmpr cc_UC,0x0d71d2
0d71b4  LAB_0d71b4: jnb 0xfd7e.0xf,0x0d71c4
0d71b8  bclr 0xfd7e.0xf
0d71ba  movb RL4,0x1ed0
0d71be  movb 0xe33f,RL4
0d71c2  jmpr cc_UC,0x0d71d2
0d71c4  LAB_0d71c4: movb RL4,0xe33f
0d71c8  cmpb RL4,#0x0
0d71ca  jmpr cc_EQ,0x0d71d2
0d71cc  subb RL4,#0x1
0d71ce  movb 0xe33f,RL4
0d71d2  LAB_0d71d2: jb 0xfd7e.0xf,0x0d71ea
0d71d6  jb 0xfd80.0x6,0x0d71ea
0d71da  jb 0xfd3e.0x4,0x0d71ea
0d71de  movb RL4,0x222b
0d71e2  cmpb RL4,#0x0
0d71e4  jmpr cc_NE,0x0d71fa
0d71e6  jnb 0xfdf4.0x3,0x0d71fa
0d71ea  LAB_0d71ea: jb 0xfd7e.0xe,0x0d7232
0d71ee  bset 0xfd7e.0xe
0d71f0  movb RL4,0x1ecf
0d71f4  movb 0xe33e,RL4
0d71f8  jmpr cc_UC,0x0d7232
0d71fa  LAB_0d71fa: movb RL4,0xe33e
0d71fe  cmpb RL4,#0x0
0d7200  jmpr cc_EQ,0x0d7208
0d7202  subb RL4,#0x1
0d7204  movb 0xe33e,RL4
0d7208  LAB_0d7208: jnb 0xfd7e.0xe,0x0d7232
0d720c  bclr 0xfd7e.0xe
0d720e  mov 0xd320,0xff1c
0d7212  mov r4,0xd198
0d7216  mov 0xd316,r4
0d721a  mov 0xd314,0xff1c
0d721e  mov 0xd324,0xff1c
0d7222  mov 0xd326,0xff1c
0d7226  mov 0xd32a,0xff1c
0d722a  mov 0xd32c,0xff1c
0d722e  mov 0xd32e,0xff1c
0d7232  LAB_0d7232: jnb r9.0x0,0x0d7262
0d7236  jb 0xfd7e.0xe,0x0d7262
0d723a  movb RL4,0xe33e
0d723e  cmpb RL4,#0x0
0d7240  jmpr cc_NE,0x0d7262
0d7242  jb 0xfd7e.0xf,0x0d7262
0d7246  movb RL5,0xe33f
0d724a  cmpb RL5,#0x0
0d724c  jmpr cc_NE,0x0d7262
0d724e  mov r4,0xd198
0d7252  cmp r4,0x1d1e
0d7256  jmpr cc_NC,0x0d7262
0d7258  cmp r4,0x1d20
0d725c  jmpr cc_ULE,0x0d7262
0d725e  bset 0xfd7e.0xc
0d7260  jmpr cc_UC,0x0d7264
0d7262  LAB_0d7262: bclr 0xfd7e.0xc
0d7264  LAB_0d7264: mov r12,0xd3ee
0d7268  mov r13,0xd376
0d726c  calls 0x0984b2
0d7270  mov 0xd332,r4
0d7274  jnb 0xfdf4.0x3,0x0d7288
0d7278  mov r12,#0x79ce
0d727c  movbz r13,0xe063
0d7280  calls 0x098332
0d7284  mov r8,r4
0d7286  jmpr cc_UC,0x0d7296
0d7288  LAB_0d7288: mov r12,#0x79d6
0d728c  movbz r13,0xe062
0d7290  calls 0x098332
0d7294  mov r8,r4
0d7296  LAB_0d7296: mov r12,0xd32a
0d729a  mov r13,r8
0d729c  calls 0x098bfa
0d72a0  mov [r0],r4
0d72a2  mov [r0+#0x2],r5
0d72a6  sub r4,#0xc290
0d72aa  subc r5,#0xfff5
0d72ae  jmpr cc_SGE,0x0d72c0
0d72b0  mov r4,#0xc290
0d72b4  mov r5,#0xfff5
0d72b8  mov [r0],r4
0d72ba  mov [r0+#0x2],r5
0d72be  jmpr cc_UC,0x0d72dc
0d72c0  LAB_0d72c0: mov r4,[r0]
0d72c2  mov r5,[r0+#0x2]
0d72c6  sub r4,#0x3d5d
0d72ca  subc r5,#0xa
0d72ce  jmpr cc_SLE,0x0d72dc
0d72d0  mov r4,#0x3d5d
0d72d4  mov r5,#0xa
0d72d6  mov [r0],r4
0d72d8  mov [r0+#0x2],r5
0d72dc  LAB_0d72dc: mov r12,[r0]
0d72de  mov r13,[r0+#0x2]
0d72e2  mov r14,#0x19
0d72e6  calls 0x098d44
0d72ea  mov r2,r5
0d72ec  shr r4,#0x9
0d72ee  ashr r5,#0x9
0d72f0  shl r2,#0x7
0d72f2  or r4,r2
0d72f4  mov 0xd334,r4
0d72f8  mov r12,0xd332
0d72fc  mov r13,r4
0d72fe  calls 0x09904a
0d7302  mov r7,r4
0d7304  jnb 0xfdf4.0x3,0x0d7342
0d7308  mov r12,#0xf9a
0d730c  mov r13,#0x3d
0d7310  movbz r14,0xe063
0d7314  calls 0x097756
0d7318  mov r12,#0x1836
0d731c  mov r13,#0x3d
0d7320  calls 0x097748
0d7324  mov r5,#0x0
0d7326  mov r10,r7
0d7328  mov r11,r10
0d732a  ashr r11,#0xf
0d732c  calls 0x0df5ea
0d7330  mov r12,r4
0d7332  mov r13,r5
0d7334  mov r14,#0x5
0d7336  calls 0x098fba
0d733a  mov [r0],r4
0d733c  mov [r0+#0x2],r5
0d7340  jmpr cc_UC,0x0d737a
0d7342  LAB_0d7342: mov r12,#0xfb5
0d7346  mov r13,#0x3d
0d734a  movbz r14,0xe062
0d734e  calls 0x097756
0d7352  mov r12,#0x1846
0d7356  mov r13,#0x3d
0d735a  calls 0x097748
0d735e  mov r5,#0x0
0d7360  mov r10,r7
0d7362  mov r11,r10
0d7364  ashr r11,#0xf
0d7366  calls 0x0df5ea
0d736a  mov r12,r4
0d736c  mov r13,r5
0d736e  mov r14,#0x5
0d7370  calls 0x098fba
0d7374  mov [r0],r4
0d7376  mov [r0+#0x2],r5
0d737a  LAB_0d737a: mov r12,[r0]
0d737c  mov r13,[r0+#0x2]
0d7380  mov r14,0xd314
0d7384  mov r15,0xd316
0d7388  calls 0x098480
0d738c  mov 0xd314,r4
0d7390  mov 0xd316,r5
0d7394  mov r2,0xd326
0d7398  mov 0xd328,r2
0d739c  mov r3,0xd324
0d73a0  mov 0xd326,r3
0d73a4  mov r12,0xd316
0d73a8  mov r13,0xd198
0d73ac  calls 0x09910c
0d73b0  mov 0xd32a,r4
0d73b4  cmp r4,0x1cb4
0d73b8  jmpr cc_SLE,0x0d73c4
0d73ba  mov r5,0x1cb4
0d73be  mov 0xd324,r5
0d73c2  jmpr cc_UC,0x0d73e0
0d73c4  LAB_0d73c4: mov r4,0xd32a
0d73c8  cmp r4,0x1cb6
0d73cc  jmpr cc_SGE,0x0d73d8
0d73ce  mov r5,0x1cb6
0d73d2  mov 0xd324,r5
0d73d6  jmpr cc_UC,0x0d73e0
0d73d8  LAB_0d73d8: mov r4,0xd32a
0d73dc  mov 0xd324,r4
0d73e0  LAB_0d73e0: mov r4,0xd32e
0d73e4  mov 0xd330,r4
0d73e8  mov r5,0xd32c
0d73ec  mov 0xd32e,r5
0d73f0  mov r2,0x1a38
0d73f4  mov r1,0xd324
0d73f8  mul r2,r1
0d73fa  mov r3,0xfe0c
0d73fe  mov r2,0xfe0e
0d7402  mov r1,0x1a3a
0d7406  mov r4,r1
0d7408  mov r1,0xd326
0d740c  mul r4,r1
0d740e  mov r5,0xfe0c
0d7412  mov r4,0xfe0e
0d7416  add r2,r4
0d7418  addc r3,r5
0d741a  mov r1,0x1a3c
0d741e  mov r4,r1
0d7420  mov r1,0xd328
0d7424  mul r4,r1
0d7426  mov r5,0xfe0c
0d742a  mov r4,0xfe0e
0d742e  add r2,r4
0d7430  addc r3,r5
0d7432  mov r1,0x1a3e
0d7436  mov r4,r1
0d7438  mov r1,0xd32e
0d743c  mul r4,r1
0d743e  mov r5,0xfe0c
0d7442  mov r4,0xfe0e
0d7446  sub r2,r4
0d7448  subc r3,r5
0d744a  mov r1,0x1a40
0d744e  mov r4,r1
0d7450  mov r1,0xd330
0d7454  mul r4,r1
0d7456  mov r5,0xfe0c
0d745a  mov r4,0xfe0e
0d745e  sub r2,r4
0d7460  subc r3,r5
0d7462  mov [r0],r2
0d7464  mov [r0+#0x2],r3
0d7468  mov r12,r2
0d746a  mov r13,r3
0d746c  mov r14,#0xe
0d746e  calls 0x098fba
0d7472  mov [r0],r4
0d7474  mov [r0+#0x2],r5
0d7478  sub r4,#0x7fff
0d747c  subc r5,#0x0
0d747e  jmpr cc_SLE,0x0d748a
0d7480  mov r4,#0x7fff
0d7484  mov 0xd32c,r4
0d7488  jmpr cc_UC,0x0d74aa
0d748a  LAB_0d748a: mov r4,[r0]
0d748c  mov r5,[r0+#0x2]
0d7490  sub r4,#0x8000
0d7494  subc r5,#0xffff
0d7498  jmpr cc_SGE,0x0d74a4
0d749a  mov r4,#0x8000
0d749e  mov 0xd32c,r4
0d74a2  jmpr cc_UC,0x0d74aa
0d74a4  LAB_0d74a4: mov r4,[r0]
0d74a6  mov 0xd32c,r4
0d74aa  LAB_0d74aa: mov r12,0xd324
0d74ae  mov r13,0xd32c
0d74b2  ashr r13,#0x6
0d74b4  calls 0x09904a
0d74b8  mov 0xd31a,r4
0d74bc  jnb 0xfdf4.0x3,0x0d7524
0d74c0  mov r12,#0x79de
0d74c4  movbz r13,0xe063
0d74c8  calls 0x098332
0d74cc  mov r8,r4
0d74ce  mov r12,0xd320
0d74d2  mov r13,0xd31a
0d74d6  mov r14,r8
0d74d8  calls 0x0985e2
0d74dc  mov 0xd320,r4
0d74e0  mov r12,#0x79ee
0d74e4  mov r13,r4
0d74e6  add r13,#0x8000
0d74ea  movbz r14,0xe063
0d74ee  calls 0x097c9a
0d74f2  add r4,#0x8000
0d74f6  mov 0xd31c,r4
0d74fa  mov r12,0xd31a
0d74fe  mov r13,r4
0d7500  calls 0x0984b2
0d7504  mov 0xd31e,r4
0d7508  mov r12,#0x7a06
0d750c  mov r13,r4
0d750e  add r13,#0x8000
0d7512  movbz r14,0xe063
0d7516  calls 0x097c9a
0d751a  add r4,#0x8000
0d751e  mov 0xd318,r4
0d7522  jmpr cc_UC,0x0d7586
0d7524  LAB_0d7524: mov r12,#0x79e6
0d7528  movbz r13,0xe062
0d752c  calls 0x098332
0d7530  mov r8,r4
0d7532  mov r12,0xd320
0d7536  mov r13,0xd31a
0d753a  mov r14,r8
0d753c  calls 0x0985e2
0d7540  mov 0xd320,r4
0d7544  mov r12,#0x79fa
0d7548  mov r13,r4
0d754a  add r13,#0x8000
0d754e  movbz r14,0xe062
0d7552  calls 0x097c9a
0d7556  add r4,#0x8000
0d755a  mov 0xd31c,r4
0d755e  mov r12,0xd31a
0d7562  mov r13,r4
0d7564  calls 0x0984b2
0d7568  mov 0xd31e,r4
0d756c  mov r12,#0x7a12
0d7570  mov r13,r4
0d7572  add r13,#0x8000
0d7576  movbz r14,0xe062
0d757a  calls 0x097c9a
0d757e  add r4,#0x8000
0d7582  mov 0xd318,r4
0d7586  LAB_0d7586: mov r12,#0x12d8
0d758a  mov r13,#0x3d
0d758e  movbz r14,0xe2c0
0d7592  calls 0x0973ea
0d7596  mov r12,#0x1710
0d759a  mov r13,#0x3d
0d759e  mov r14,0xd3d2
0d75a2  calls 0x097440
0d75a6  jb 0xfdf4.0x3,0x0d75ae
0d75aa  jmpa cc_UC,0x0d76ac
0d75ae  LAB_0d75ae: movb RL4,0xe09f
0d75b2  andb RL4,#0x1
0d75b4  cmpb RL4,#0x0
0d75b6  jmpr cc_EQ,0x0d7638
0d75b8  movb RL4,0xe063
0d75bc  cmpb RL4,#0x4
0d75be  default: jmpr cc_UGT,0x0d7626
0d75c0  movbz r4,RL4
0d75c2  shl r4,#0x1
0d75c4  add r4,#0x7a1e
0d75c8  mov r4,[r4]
0d75ca  switchD: jmpi cc_UC,[r4]
0d75cc  caseD_0: mov r12,#0x70a
0d75d0  mov r13,#0x3e
0d75d4  calls 0x0974f2
0d75d8  mov r8,r4
0d75da  jmpa cc_UC,0x0d771e
0d75de  caseD_1: mov r12,#0x78a
0d75e2  mov r13,#0x3e
0d75e6  calls 0x0974f2
0d75ea  mov r8,r4
0d75ec  jmpa cc_UC,0x0d771e
0d75f0  caseD_2: mov r12,#0x80a
0d75f4  mov r13,#0x3e
0d75f8  calls 0x0974f2
0d75fc  mov r8,r4
0d75fe  jmpa cc_UC,0x0d771e
0d7602  caseD_3: mov r12,#0x88a
0d7606  mov r13,#0x3e
0d760a  calls 0x0974f2
0d760e  mov r8,r4
0d7610  jmpa cc_UC,0x0d771e
0d7614  caseD_4: mov r12,#0x90a
0d7618  mov r13,#0x3e
0d761c  calls 0x0974f2
0d7620  mov r8,r4
0d7622  jmpa cc_UC,0x0d771e
0d7626  LAB_0d7626: mov r12,#0x98a
0d762a  mov r13,#0x3e
0d762e  calls 0x0974f2
0d7632  mov r8,r4
0d7634  jmpa cc_UC,0x0d771e
0d7638  LAB_0d7638: movb RL4,0xe063
0d763c  cmpb RL4,#0x4
0d763e  default: jmpr cc_UGT,0x0d769c
0d7640  movbz r4,RL4
0d7642  shl r4,#0x1
0d7644  add r4,#0x7a28
0d7648  mov r4,[r4]
0d764a  switchD: jmpi cc_UC,[r4]
0d764c  caseD_0: mov r12,#0xa0a
0d7650  mov r13,#0x3e
0d7654  calls 0x0974f2
0d7658  mov r8,r4
0d765a  jmpr cc_UC,0x0d771e
0d765c  caseD_1: mov r12,#0xa8a
0d7660  mov r13,#0x3e
0d7664  calls 0x0974f2
0d7668  mov r8,r4
0d766a  jmpr cc_UC,0x0d771e
0d766c  caseD_2: mov r12,#0xb0a
0d7670  mov r13,#0x3e
0d7674  calls 0x0974f2
0d7678  mov r8,r4
0d767a  jmpr cc_UC,0x0d771e
0d767c  caseD_3: mov r12,#0xb8a
0d7680  mov r13,#0x3e
0d7684  calls 0x0974f2
0d7688  mov r8,r4
0d768a  jmpr cc_UC,0x0d771e
0d768c  caseD_4: mov r12,#0xc0a
0d7690  mov r13,#0x3e
0d7694  calls 0x0974f2
0d7698  mov r8,r4
0d769a  jmpr cc_UC,0x0d771e
0d769c  LAB_0d769c: mov r12,#0x11d0
0d76a0  mov r13,#0x3c
0d76a4  calls 0x0974f2
0d76a8  mov r8,r4
0d76aa  jmpr cc_UC,0x0d771e
0d76ac  LAB_0d76ac: movb RL4,0xe062
0d76b0  cmpb RL4,#0x4
0d76b2  default: jmpr cc_UGT,0x0d7710
0d76b4  movbz r4,RL4
0d76b6  shl r4,#0x1
0d76b8  add r4,#0x7a32
0d76bc  mov r4,[r4]
0d76be  switchD: jmpi cc_UC,[r4]
0d76c0  caseD_0: mov r12,#0xc8a
0d76c4  mov r13,#0x3e
0d76c8  calls 0x0974f2
0d76cc  mov r8,r4
0d76ce  jmpr cc_UC,0x0d771e
0d76d0  caseD_1: mov r12,#0xd0a
0d76d4  mov r13,#0x3e
0d76d8  calls 0x0974f2
0d76dc  mov r8,r4
0d76de  jmpr cc_UC,0x0d771e
0d76e0  caseD_2: mov r12,#0xd8a
0d76e4  mov r13,#0x3e
0d76e8  calls 0x0974f2
0d76ec  mov r8,r4
0d76ee  jmpr cc_UC,0x0d771e
0d76f0  caseD_3: mov r12,#0xe0a
0d76f4  mov r13,#0x3e
0d76f8  calls 0x0974f2
0d76fc  mov r8,r4
0d76fe  jmpr cc_UC,0x0d771e
0d7700  caseD_4: mov r12,#0xe8a
0d7704  mov r13,#0x3e
0d7708  calls 0x0974f2
0d770c  mov r8,r4
0d770e  jmpr cc_UC,0x0d771e
0d7710  LAB_0d7710: mov r12,#0x1250
0d7714  mov r13,#0x3c
0d7718  calls 0x0974f2
0d771c  mov r8,r4
0d771e  LAB_0d771e: mov r12,0xd318
0d7722  mov r13,r8
0d7724  calls 0x098bfa
0d7728  mov [r0],r4
0d772a  mov [r0+#0x2],r5
0d772e  sub r4,#0x3334
0d7732  subc r5,#0xff33
0d7736  jmpr cc_SGE,0x0d7748
0d7738  mov r4,#0x3334
0d773c  mov r5,#0xff33
0d7740  mov [r0],r4
0d7742  mov [r0+#0x2],r5
0d7746  jmpr cc_UC,0x0d7766
0d7748  LAB_0d7748: mov r4,[r0]
0d774a  mov r5,[r0+#0x2]
0d774e  sub r4,#0xcb34
0d7752  subc r5,#0xcc
0d7756  jmpr cc_SLE,0x0d7766
0d7758  mov r4,#0xcb34
0d775c  mov r5,#0xcc
0d7760  mov [r0],r4
0d7762  mov [r0+#0x2],r5
0d7766  LAB_0d7766: mov r12,[r0]
0d7768  mov r13,[r0+#0x2]
0d776c  mov r14,#0x5
0d776e  calls 0x098d44
0d7772  mov r2,r5
0d7774  shr r4,#0xb
0d7776  ashr r5,#0xb
0d7778  shl r2,#0x5
0d777a  or r4,r2
0d777c  mov r7,r4
0d777e  LAB_0d777e: jb 0xfd7e.0xd,0x0d7786
0d7782  jb 0xfd7e.0xc,0x0d7794
0d7786  LAB_0d7786: bclr 0xfd7e.0xd
0d7788  bclr 0xfd7e.0xa
0d778a  mov 0xf80c,0xff1c
0d778e  bclr 0xfd80.0x1
0d7790  bclr 0xfd80.0x0
0d7792  jmpr cc_UC,0x0d7808
0d7794  LAB_0d7794: mov r4,0xd318
0d7798  cmp r4,0x1ca4
0d779c  jmpr cc_SLE,0x0d77a2
0d779e  jnb 0xfd7e.0xa,0x0d77a6
0d77a2  LAB_0d77a2: jnb 0xfd80.0x0,0x0d77ce
0d77a6  LAB_0d77a6: bset 0xfd80.0x0
0d77a8  movb RL4,0x222a
0d77ac  cmpb RL4,#0x0
0d77ae  jmpr cc_EQ,0x0d77b6
0d77b0  bclr 0xfd80.0x0
0d77b2  bset 0xfd7e.0xa
0d77b4  jmpr cc_UC,0x0d77ce
0d77b6  LAB_0d77b6: mov r4,0xd318
0d77ba  cmp r4,0x1ca6
0d77be  jmpr cc_SGE,0x0d77ce
0d77c0  mov r5,0xd322
0d77c4  cmp r5,0xd318
0d77c8  jmpr cc_SLE,0x0d77ce
0d77ca  bclr 0xfd80.0x0
0d77cc  bset 0xfd7e.0xa
0d77ce  LAB_0d77ce: mov r4,0xd318
0d77d2  cmp r4,0x1ca0
0d77d6  jmpr cc_SGE,0x0d77dc
0d77d8  jnb 0xfd7e.0xa,0x0d77e0
0d77dc  LAB_0d77dc: jnb 0xfd80.0x1,0x0d7808
0d77e0  LAB_0d77e0: bset 0xfd80.0x1
0d77e2  movb RL4,0x2229
0d77e6  cmpb RL4,#0x0
0d77e8  jmpr cc_EQ,0x0d77f0
0d77ea  bclr 0xfd80.0x1
0d77ec  bset 0xfd7e.0xa
0d77ee  jmpr cc_UC,0x0d7808
0d77f0  LAB_0d77f0: mov r4,0xd318
0d77f4  cmp r4,0x1ca2
0d77f8  jmpr cc_SLE,0x0d7808
0d77fa  mov r5,0xd322
0d77fe  cmp r5,0xd318
0d7802  jmpr cc_SGE,0x0d7808
0d7804  bclr 0xfd80.0x1
0d7806  bset 0xfd7e.0xa
0d7808  LAB_0d7808: jnb 0xfd7e.0xa,0x0d7818
0d780c  jb 0xfd7e.0xb,0x0d7818
0d7810  movbz r4,0x1dee
0d7814  mov 0xf80c,r4
0d7818  LAB_0d7818: bmov 0xfd7e.0xb,0xfd7e.0xa
0d781c  jnb 0xfd7e.0xa,0x0d7826
0d7820  mov 0xd312,r7
0d7824  jmpr cc_UC,0x0d782a
0d7826  LAB_0d7826: mov 0xd312,0xff1c
0d782a  LAB_0d782a: add r0,#0x4
0d782c  mov r7,[r0+]
0d782e  mov r8,[r0+]
0d7830  mov r9,[r0+]
0d7832  rets
*/
