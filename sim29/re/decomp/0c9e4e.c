// misf_detect_task @ 0c9e4e  (5784 bytes)

/* Per-rev task 0x1B (0d279e, 5784B): core misfire detector — DFCO flywheel segment-error
   adaptation (0xC344/0xC348), angular decel/roughness LU, rough-road correlation filter
   (0xD150[0..3]), RPM threshold maps (0xFC782/0xFAB06/0xF7E64/0xF9510), cylinder attribution 0xE273
   & rev counters 0xD164/0xC350 */

short misf_detect_task(void)

{
  bool bVar1;
  short *psVar2;
  ushort uVar3;
  ushort uVar4;
  int iVar5;
  uint uVar6;
  short sVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  ushort uVar12;
  ushort uVar13;
  byte bVar14;
  byte bVar15;
  char cVar16;
  byte bVar17;
  ushort uVar18;
  undefined1 uVar19;
  undefined2 uVar20;
  ushort uVar21;
  ushort uVar22;
  short sVar23;
  undefined2 uVar24;
  short sVar25;
  ushort uVar26;
  ushort unaff_r9;
  ushort uVar27;
  undefined4 uVar28;
  ushort local_1a;
  ushort local_18;
  byte local_16;
  byte local_15;
  ushort local_12;
  short local_10;
  short local_e;
  
  if ((v_crk_misf_cyl == 0) || (v_crk_misf_cyl == 2)) {
    local_16 = 0;
  }
  else {
    local_16 = 1;
  }
  uVar27 = v_crk_sync_flags;
  if ((uVar27 & 0x200) == 0) {
    misf_adapt_state_reset();
    misf_roughroad_reset();
    sVar25 = misf_qual_reset();
    return sVar25;
  }
  cVar16 = DAT_00e274;
  if (cVar16 == '\x01') {
    uVar27 = DAT_00fda8;
    if ((((uVar27 & 0x100) != 0) && (uVar27 = v_misf_seg_rpm, DAT_0f1cf8 < uVar27)) &&
       (uVar27 < DAT_0f1cde)) {
      DAT_00e274 = 2;
    }
  }
  else if (cVar16 == '\x02') {
    uVar27 = DAT_00fda8;
    if ((((uVar27 & 0x100) == 0) || (uVar27 = v_misf_seg_rpm, uVar27 <= DAT_0f1cf8)) ||
       (DAT_0f1cde <= uVar27)) {
      DAT_00e274 = 1;
      DAT_00d10c = 0;
      DAT_00d122 = 0;
      DAT_00d124 = 0;
      DAT_00d10e = 0;
      uVar27 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar27 | 0x40;
    }
  }
  else {
    DAT_00e274 = 1;
    DAT_00d11c = 0;
    DAT_00d11e = 0;
    DAT_00d126 = 0;
    DAT_00d10c = 0;
    uVar27 = v_mon_flags_fd52;
    v_mon_flags_fd52 = uVar27 | 0x40;
  }
  cVar16 = DAT_00e274;
  if (cVar16 == '\x02') {
    uVar24 = v_misf_seg_rpm;
    lib_axis_set_a_u16(0x7ce,0x3d,uVar24);
    uVar24 = v_misf_load_norm;
    lib_axis_set_b_u16(0x300,0x3d,uVar24);
    uVar19 = lib_split2d_u8(0x364,0x3e);
    DAT_00e272 = uVar19;
    uVar27 = v_mon_flags_fd52;
    v_mon_flags_fd52 = uVar27 & 0xfbff;
    uVar27 = v_mon_flags_fd52;
    v_mon_flags_fd52 = uVar27 & 0xf7ff;
    uVar27 = DAT_00fda8;
    if (((uVar27 & 0x40) == 0) && (uVar27 = DAT_00fda8, (uVar27 & 0x80) == 0)) {
      uVar27 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar27 & 0xffbf;
    }
    else {
      uVar27 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar27 | 0x40;
    }
    uVar27 = v_ign_coil_fault_flags;
    if ((uVar27 & 0x1000) == 0) {
      uVar26 = v_misf_cyl_wheel_off;
      uVar27 = uVar26 + DAT_0f19c0;
      uVar26 = ((short)uVar26 >> 0xf) + (ushort)CARRY2(uVar26,DAT_0f19c0);
      if (uVar26 == uVar27 < 0x7fff && uVar27 == 0x7fff ||
          (short)uVar26 < (short)(ushort)(uVar27 < 0x7fff)) {
        if ((short)((uVar26 + 1) - (ushort)(uVar27 < 0x8000)) < 0 !=
            (SBORROW2(uVar26,-1) != SBORROW2(uVar26 + 1,(ushort)(uVar27 < 0x8000)))) {
          uVar27 = 0x8000;
        }
      }
      else {
        uVar27 = 0x7fff;
      }
      DAT_00d120 = uVar27;
    }
    else {
      uVar27 = (&v_misf_fw_adapt_a_nvm)[local_16];
      uVar22 = v_misf_cyl_wheel_off;
      uVar26 = uVar22 + DAT_0f19c0 + uVar27;
      uVar27 = ((short)uVar22 >> 0xf) + (ushort)CARRY2(uVar22,DAT_0f19c0) + ((short)uVar27 >> 0xf) +
               (ushort)CARRY2(uVar22 + DAT_0f19c0,uVar27);
      if (uVar27 == uVar26 < 0x7fff && uVar26 == 0x7fff ||
          (short)uVar27 < (short)(ushort)(uVar26 < 0x7fff)) {
        if ((short)((uVar27 + 1) - (ushort)(uVar26 < 0x8000)) < 0 !=
            (SBORROW2(uVar27,-1) != SBORROW2(uVar27 + 1,(ushort)(uVar26 < 0x8000)))) {
          uVar26 = 0x8000;
        }
      }
      else {
        uVar26 = 0x7fff;
      }
      DAT_00d120 = uVar26;
    }
    sVar25 = DAT_00d120;
    if (sVar25 < 0) {
      uVar27 = unaff_r9 | 1;
      local_12 = -sVar25;
    }
    else {
      uVar27 = 0;
      local_12 = DAT_00d120;
    }
    uVar21 = DAT_00d174;
    uVar3 = v_misf_180deg_scaled;
    uVar18 = DAT_00d172;
    uVar22 = DAT_00d170;
    uVar26 = v_misf_30deg_scaled;
    iVar5 = (((uint)uVar21 * 3 + (uint)uVar3 * -3 + (uint)uVar18 * -3) -
            (uint)CONCAT12(CARRY2(uVar22,uVar22),uVar22 * 2)) + (uint)uVar26 * 5;
    iVar5 = (iVar5 >> 1) + (uint)((ushort)iVar5 & 1);
    if (iVar5 < 0) {
      uVar26 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar26 | 0x400;
      if (iVar5 == -0x80000000) {
        iVar5 = 0x7fffffff;
      }
      else {
        iVar5 = CONCAT22(-((short)((uint)iVar5 >> 0x10) + (ushort)((short)iVar5 != 0)),-(short)iVar5
                        );
      }
    }
    else {
      uVar26 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar26 & 0xfbff;
    }
    local_18 = (ushort)((uint)iVar5 >> 0x10);
    local_1a = (ushort)iVar5;
    if ((local_18 != (local_1a != 0xffff) || local_1a != 0xffff) &&
        (short)(ushort)(local_1a != 0xffff) <= (short)local_18) {
      local_1a = 0xffff;
      uVar26 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar26 | 0x40;
    }
    uVar26 = v_misf_seg_rpm;
    iVar5 = ((uint)uVar26 * (uint)local_1a >> 9) +
            (uint)((byte)((uint)uVar26 * (uint)local_1a >> 8) & 1);
    uVar26 = (ushort)iVar5;
    if ((short)((uint)iVar5 >> 0x10) == 0) {
      uVar22 = (ushort)(uVar26 != 0xffff) << 1 | (ushort)(uVar26 == 0xffff) << 3;
    }
    else {
      uVar22 = 0;
    }
    if (!(bool)((byte)(uVar22 >> 3) | (byte)(uVar22 >> 1) & 1)) {
      uVar26 = 0xffff;
      uVar22 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar22 | 0x40;
    }
    uVar22 = PSW;
    if ((uVar22 & 1) == 0) {
      uVar22 = PSW;
      if ((uVar22 & 2) == 0) {
        DAT_00d11c = uVar26 + local_12;
      }
      else {
        DAT_00d11c = 0xffff;
        uVar26 = v_mon_flags_fd52;
        v_mon_flags_fd52 = uVar26 | 0x40;
      }
    }
    else if (uVar26 < local_12) {
      uVar24 = lib_sub_sat_u16(local_12,uVar26);
      DAT_00d11c = uVar24;
      uVar26 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar26 & 0xfbff | (uVar27 & 1) << 10;
    }
    else {
      uVar24 = lib_sub_sat_u16(uVar26,local_12);
      DAT_00d11c = uVar24;
    }
    uVar22 = DAT_00d11c;
    uVar26 = v_misf_seg_rpm;
    iVar5 = ((uint)uVar22 * (uint)uVar26 >> 0xb) +
            (uint)((ushort)((uint)uVar22 * (uint)uVar26 >> 10) & 1);
    uVar26 = (ushort)iVar5;
    if ((short)((uint)iVar5 >> 0x10) == 0) {
      uVar22 = (ushort)(uVar26 != 0xffff) << 1 | (ushort)(uVar26 == 0xffff) << 3;
    }
    else {
      uVar22 = 0;
    }
    if (!(bool)((byte)(uVar22 >> 3) | (byte)(uVar22 >> 1) & 1)) {
      uVar26 = 0xffff;
      uVar22 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar22 | 0x40;
    }
    uVar22 = v_misf_seg_rpm;
    iVar5 = ((uint)uVar22 * (uint)uVar26 >> 0xb) +
            (uint)((ushort)((uint)uVar22 * (uint)uVar26 >> 10) & 1);
    uVar26 = (ushort)iVar5;
    if ((short)((uint)iVar5 >> 0x10) == 0) {
      uVar22 = (ushort)(uVar26 != 0xffff) << 1 | (ushort)(uVar26 == 0xffff) << 3;
    }
    else {
      uVar22 = 0;
    }
    if (!(bool)((byte)(uVar22 >> 3) | (byte)(uVar22 >> 1) & 1)) {
      uVar26 = 0xffff;
      uVar22 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar22 | 0x40;
    }
    uVar26 = (short)((uint)DAT_0f1a0a * (uint)uVar26 >> 0x10) -
             ((short)((uint)DAT_0f1a0a * (uint)uVar26) >> 0xf);
    uVar22 = v_mon_flags_fd52;
    if ((uVar22 & 0x400) == 0) {
      if (uVar26 < 0x8000) {
        DAT_00d124 = uVar26;
      }
      else {
        DAT_00d124 = 0x7fff;
        uVar26 = v_mon_flags_fd52;
        v_mon_flags_fd52 = uVar26 | 0x40;
      }
    }
    else if (uVar26 < 0x8001) {
      DAT_00d124 = -uVar26;
    }
    else {
      DAT_00d124 = 0x8000;
      uVar26 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar26 | 0x40;
    }
    uVar26 = v_ign_coil_fault_flags;
    if ((uVar26 & 0x1000) == 0) {
      uVar22 = v_misf_cyl_wheel_off;
      uVar26 = uVar22 + DAT_0f19be;
      uVar22 = ((short)uVar22 >> 0xf) + (ushort)CARRY2(uVar22,DAT_0f19be);
      if (uVar22 == uVar26 < 0x7fff && uVar26 == 0x7fff ||
          (short)uVar22 < (short)(ushort)(uVar26 < 0x7fff)) {
        if ((short)((uVar22 + 1) - (ushort)(uVar26 < 0x8000)) < 0 !=
            (SBORROW2(uVar22,-1) != SBORROW2(uVar22 + 1,(ushort)(uVar26 < 0x8000)))) {
          uVar26 = 0x8000;
        }
      }
      else {
        uVar26 = 0x7fff;
      }
      DAT_00d120 = uVar26;
    }
    else {
      uVar26 = (&v_misf_fw_adapt_b_nvm)[local_16];
      uVar18 = v_misf_cyl_wheel_off;
      uVar22 = uVar18 + DAT_0f19be + uVar26;
      uVar26 = ((short)uVar18 >> 0xf) + (ushort)CARRY2(uVar18,DAT_0f19be) + ((short)uVar26 >> 0xf) +
               (ushort)CARRY2(uVar18 + DAT_0f19be,uVar26);
      if (uVar26 == uVar22 < 0x7fff && uVar22 == 0x7fff ||
          (short)uVar26 < (short)(ushort)(uVar22 < 0x7fff)) {
        if ((short)((uVar26 + 1) - (ushort)(uVar22 < 0x8000)) < 0 !=
            (SBORROW2(uVar26,-1) != SBORROW2(uVar26 + 1,(ushort)(uVar22 < 0x8000)))) {
          uVar22 = 0x8000;
        }
      }
      else {
        uVar22 = 0x7fff;
      }
      DAT_00d120 = uVar22;
    }
    sVar25 = DAT_00d120;
    if (sVar25 < 0) {
      uVar27 = uVar27 | 1;
      local_12 = -sVar25;
    }
    else {
      uVar27 = 0;
      local_12 = DAT_00d120;
    }
    uVar13 = v_misf_180deg_scaled;
    uVar8 = v_misf_30deg_scaled;
    uVar3 = (ushort)((uint)uVar8 * 3);
    uVar26 = uVar13 + uVar3;
    uVar9 = DAT_00d16c;
    uVar22 = uVar26 + uVar9 * 2;
    uVar10 = DAT_00d16e;
    uVar18 = uVar22 + uVar10 * -2;
    uVar11 = DAT_00d170;
    uVar4 = (ushort)((uint)uVar11 * 3);
    uVar21 = uVar18 - uVar4;
    uVar12 = DAT_00d172;
    local_1a = uVar21 - uVar12;
    local_18 = ((((((short)((uint)uVar8 * 3 >> 0x10) + (ushort)CARRY2(uVar13,uVar3) +
                    (ushort)CARRY2(uVar9,uVar9) + (ushort)CARRY2(uVar26,uVar9 * 2)) -
                  (ushort)CARRY2(uVar10,uVar10)) - (ushort)(uVar22 < uVar10 * 2)) -
                (short)((uint)uVar11 * 3 >> 0x10)) - (ushort)(uVar18 < uVar4)) -
               (ushort)(uVar21 < uVar12);
    if ((short)local_18 < 0) {
      uVar26 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar26 | 0x800;
      if (local_18 == 0x8000 && local_1a == 0) {
        local_1a = 0xffff;
        local_18 = 0x7fff;
      }
      else {
        bVar1 = local_1a != 0;
        local_1a = -local_1a;
        local_18 = -(local_18 + bVar1);
      }
    }
    else {
      uVar26 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar26 & 0xf7ff;
    }
    if ((local_18 != (local_1a != 0xffff) || local_1a != 0xffff) &&
        (short)(ushort)(local_1a != 0xffff) <= (short)local_18) {
      local_1a = 0xffff;
      uVar26 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar26 | 0x40;
    }
    uVar26 = v_misf_seg_rpm;
    iVar5 = ((uint)uVar26 * (uint)local_1a >> 9) +
            (uint)((byte)((uint)uVar26 * (uint)local_1a >> 8) & 1);
    uVar26 = (ushort)iVar5;
    if ((short)((uint)iVar5 >> 0x10) == 0) {
      uVar22 = (ushort)(uVar26 != 0xffff) << 1 | (ushort)(uVar26 == 0xffff) << 3;
    }
    else {
      uVar22 = 0;
    }
    if (!(bool)((byte)(uVar22 >> 3) | (byte)(uVar22 >> 1) & 1)) {
      uVar26 = 0xffff;
      uVar22 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar22 | 0x40;
    }
    uVar22 = PSW;
    if ((uVar22 & 1) == 0) {
      uVar27 = PSW;
      if ((uVar27 & 2) == 0) {
        DAT_00d11e = uVar26 + local_12;
      }
      else {
        DAT_00d11e = 0xffff;
        uVar27 = v_mon_flags_fd52;
        v_mon_flags_fd52 = uVar27 | 0x40;
      }
    }
    else if (uVar26 < local_12) {
      uVar24 = lib_sub_sat_u16(local_12,uVar26);
      DAT_00d11e = uVar24;
      uVar26 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar26 & 0xf7ff | (uVar27 & 1) << 0xb;
    }
    else {
      uVar24 = lib_sub_sat_u16(uVar26,local_12);
      DAT_00d11e = uVar24;
    }
    uVar26 = DAT_00d11e;
    uVar27 = v_misf_seg_rpm;
    iVar5 = ((uint)uVar26 * (uint)uVar27 >> 0xb) +
            (uint)((ushort)((uint)uVar26 * (uint)uVar27 >> 10) & 1);
    uVar27 = (ushort)iVar5;
    if ((short)((uint)iVar5 >> 0x10) == 0) {
      uVar26 = (ushort)(uVar27 != 0xffff) << 1 | (ushort)(uVar27 == 0xffff) << 3;
    }
    else {
      uVar26 = 0;
    }
    if (!(bool)((byte)(uVar26 >> 3) | (byte)(uVar26 >> 1) & 1)) {
      uVar27 = 0xffff;
      uVar26 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar26 | 0x40;
    }
    uVar26 = v_misf_seg_rpm;
    iVar5 = ((uint)uVar26 * (uint)uVar27 >> 0xb) +
            (uint)((ushort)((uint)uVar26 * (uint)uVar27 >> 10) & 1);
    uVar27 = (ushort)iVar5;
    if ((short)((uint)iVar5 >> 0x10) == 0) {
      uVar26 = (ushort)(uVar27 != 0xffff) << 1 | (ushort)(uVar27 == 0xffff) << 3;
    }
    else {
      uVar26 = 0;
    }
    if (!(bool)((byte)(uVar26 >> 3) | (byte)(uVar26 >> 1) & 1)) {
      uVar27 = 0xffff;
      uVar26 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar26 | 0x40;
    }
    uVar27 = (short)((uint)DAT_0f1a08 * (uint)uVar27 >> 0x10) -
             ((short)((uint)DAT_0f1a08 * (uint)uVar27) >> 0xf);
    uVar26 = v_mon_flags_fd52;
    if ((uVar26 & 0x800) == 0) {
      if (uVar27 < 0x8000) {
        DAT_00d122 = uVar27;
      }
      else {
        DAT_00d122 = 0x7fff;
        uVar27 = v_mon_flags_fd52;
        v_mon_flags_fd52 = uVar27 | 0x40;
      }
    }
    else if (uVar27 < 0x8001) {
      DAT_00d122 = -uVar27;
    }
    else {
      DAT_00d122 = 0x8000;
      uVar27 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar27 | 0x40;
    }
    uVar24 = v_misf_seg_per;
    uVar20 = DAT_00d118;
    uVar20 = lib_absdiff_u16(uVar24,uVar20);
    uVar24 = v_misf_seg_rpm;
    uVar26 = lib_mul_u16_shrn_sat(uVar24,uVar20,4);
    DAT_00d126 = uVar26;
    uVar27 = v_misf_seg_rpm;
    iVar5 = ((uint)uVar26 * (uint)uVar27 >> 0xb) +
            (uint)((ushort)((uint)uVar26 * (uint)uVar27 >> 10) & 1);
    uVar27 = (ushort)iVar5;
    if ((short)((uint)iVar5 >> 0x10) == 0) {
      uVar26 = (ushort)(uVar27 != 0xffff) << 1 | (ushort)(uVar27 == 0xffff) << 3;
    }
    else {
      uVar26 = 0;
    }
    if (!(bool)((byte)(uVar26 >> 3) | (byte)(uVar26 >> 1) & 1)) {
      uVar27 = 0xffff;
    }
    uVar26 = v_misf_seg_rpm;
    iVar5 = ((uint)uVar26 * (uint)uVar27 >> 0xb) +
            (uint)((ushort)((uint)uVar26 * (uint)uVar27 >> 10) & 1);
    uVar27 = (ushort)iVar5;
    if ((short)((uint)iVar5 >> 0x10) == 0) {
      uVar26 = (ushort)(uVar27 != 0xffff) << 1 | (ushort)(uVar27 == 0xffff) << 3;
    }
    else {
      uVar26 = 0;
    }
    if (!(bool)((byte)(uVar26 >> 3) | (byte)(uVar26 >> 1) & 1)) {
      uVar27 = 0xffff;
    }
    bVar14 = DAT_00e272;
    uVar26 = (ushort)((uint)DAT_0f1a08 * (uint)bVar14);
    bVar15 = DAT_00e272;
    iVar5 = (uint)DAT_0f1a0a * (uint)(0x100 - bVar15);
    uVar22 = (ushort)iVar5;
    iVar5 = (uint)CONCAT11((char)((uint)iVar5 >> 0x10) +
                           (char)((uint)DAT_0f1a08 * (uint)bVar14 >> 0x10) + CARRY2(uVar22,uVar26),
                           (char)(uVar22 + uVar26 >> 8)) * (uint)uVar27;
    DAT_00d10e = (short)((uint)iVar5 >> 0x10) - ((short)iVar5 >> 0xf);
    bVar14 = DAT_00e272;
    sVar25 = DAT_00d122;
    bVar15 = DAT_00e272;
    uVar21 = (ushort)((uint)((int)sVar25 * (int)(short)(ushort)bVar15) >> 8);
    sVar23 = DAT_00d124;
    iVar5 = (int)sVar23 * (int)(short)(0x100 - (ushort)bVar14);
    uVar18 = (ushort)((uint)iVar5 >> 8);
    uVar27 = uVar21 + uVar18;
    uVar22 = DAT_00d17c;
    uVar26 = uVar27 + uVar22;
    uVar27 = (short)((int)sVar25 * (int)(short)(ushort)bVar15 >> 0x18) + (short)(iVar5 >> 0x18) +
             (ushort)CARRY2(uVar21,uVar18) + ((short)uVar22 >> 0xf) + (ushort)CARRY2(uVar27,uVar22);
    if ((short)((uVar27 + 1) - (ushort)(uVar26 < 0x8000)) < 0 ==
        (SBORROW2(uVar27,-1) != SBORROW2(uVar27 + 1,(ushort)(uVar26 < 0x8000)))) {
      if (uVar27 == uVar26 < 0x7fff && uVar26 == 0x7fff ||
          (short)uVar27 < (short)(ushort)(uVar26 < 0x7fff)) {
        DAT_00d10c = uVar26;
      }
      else {
        DAT_00d10c = 0x7fff;
      }
    }
    else {
      DAT_00d10c = 0x8000;
    }
  }
  uVar27 = v_misf_flags_b;
  if ((((((uVar27 & 0x100) == 0) || (uVar27 = v_mon_flags_fd52, (uVar27 & 0x40) != 0)) ||
       (uVar27 = v_misf_seg_rpm, uVar27 <= DAT_0f1cfc)) ||
      ((uVar27 = v_misf_seg_rpm, DAT_0f1ce6 <= uVar27 ||
       (uVar27 = v_misf_flags_b, (uVar27 & 0x400) == 0)))) ||
     (uVar27 = v_mon_flags_fd5c, (uVar27 & 0x4000) != 0)) {
    uVar27 = PSW;
    PSW = uVar27 & 0xffbf;
  }
  else {
    uVar27 = PSW;
    PSW = uVar27 | 0x40;
  }
  uVar26 = PSW;
  uVar27 = v_mon_flags_fd52;
  v_mon_flags_fd52 = uVar27 & 0xff7f | ((uVar26 & 0x40) >> 6) << 7;
  cVar16 = DAT_00e275;
  if (cVar16 == '\x01') {
    uVar27 = v_mon_flags_fd52;
    if ((uVar27 & 0x80) != 0) {
      uVar27 = v_ign_coil_fault_flags;
      if ((uVar27 & 0x1000) == 0) {
        DAT_00e275 = 2;
      }
      else {
        DAT_00e275 = 3;
      }
    }
  }
  else if (cVar16 == '\x02') {
    uVar27 = v_mon_flags_fd52;
    if ((uVar27 & 0x80) == 0) {
      DAT_00e275 = 1;
      local_15 = 0;
      do {
        (&DAT_00d138)[local_15] = 0;
        (&DAT_00d13c)[local_15] = 0;
        local_15 = local_15 + 1;
      } while (local_15 < 2);
    }
  }
  else if (cVar16 == '\x03') {
    uVar27 = v_mon_flags_fd52;
    if ((uVar27 & 0x80) == 0) {
      DAT_00e275 = 1;
      local_15 = 0;
      do {
        (&DAT_00d138)[local_15] = 0;
        (&DAT_00d13c)[local_15] = 0;
        local_15 = local_15 + 1;
      } while (local_15 < 2);
    }
  }
  else {
    DAT_00e275 = 1;
    local_15 = 0;
    do {
      (&DAT_00d138)[local_15] = 0;
      (&DAT_00d13c)[local_15] = 0;
      local_15 = local_15 + 1;
    } while (local_15 < 2);
  }
  cVar16 = DAT_00e275;
  if (cVar16 == '\x02') {
    uVar24 = v_misf_seg_per;
    uVar20 = v_misf_seg_per;
    uVar26 = lib_mul_u16_shrn_sat(uVar24,uVar20,0xc);
    uVar27 = v_air_map_model;
    uVar6 = ((uint)DAT_0f1bc7 * ((uint)uVar27 * (uint)uVar26 >> 0x10) >> 8) * 0x90e8 >> 0xd;
    uVar27 = v_mon_flags_fd52;
    if ((uVar27 & 0x400) == 0) {
      uVar27 = DAT_00d11c;
      uVar24 = lib_s32_to_s16_sat((ushort)uVar6 - uVar27,
                                  (short)(uVar6 >> 0x10) - (ushort)((ushort)uVar6 < uVar27));
      (&DAT_00d138)[local_16] = uVar24;
    }
    else {
      uVar26 = DAT_00d11c;
      uVar27 = (ushort)(uVar6 + uVar26);
      if ((short)(uVar6 + uVar26 >> 0x10) == 0) {
        uVar26 = (ushort)(uVar27 < 0x7fff) << 1 | (ushort)(uVar27 == 0x7fff) << 3;
      }
      else {
        uVar26 = 0;
      }
      if ((bool)((byte)(uVar26 >> 3) | (byte)(uVar26 >> 1) & 1)) {
        (&DAT_00d138)[local_16] = uVar27;
      }
      else {
        (&DAT_00d138)[local_16] = 0x7fff;
      }
    }
    uVar27 = (ushort)local_16 * 2 + 0xc34c;
    if (*(ushort *)((uint3)(uVar27 & 0x3fff) + 0xf0000) < (ushort)DAT_0f1d36) {
      if (DAT_0f1d36 == 0) {
        if ((short)(&DAT_00d138)[local_16] < 0) {
          uVar28 = 0x80000000;
        }
        else {
          uVar28 = 0x7fffffff;
        }
      }
      else {
        uVar28 = lib_rt_div_s32();
      }
      local_18 = (ushort)((uint)uVar28 >> 0x10);
      local_1a = (ushort)uVar28;
      sVar25 = (ushort)local_16 * 4;
      uVar28 = lib_add_sat_s32(*(undefined2 *)((uint3)(sVar25 + 0xd128U & 0x3fff) + 0xf0000),
                               *(undefined2 *)((uint3)(sVar25 + 0xd12aU & 0x3fff) + 0xf0000),
                               local_1a,local_18);
      *(short *)((uint3)(sVar25 + 0xd12aU & 0x3fff) + 0xf0000) = (short)((uint)uVar28 >> 0x10);
      *(short *)((uint3)(sVar25 + 0xd128U & 0x3fff) + 0xf0000) = (short)uVar28;
    }
    uVar24 = v_misf_seg_per;
    uVar20 = v_misf_seg_per;
    uVar22 = lib_mul_u16_shrn_sat(uVar24,uVar20,0xc);
    uVar26 = v_air_map_model;
    uVar6 = ((uint)DAT_0f1bc6 * ((uint)uVar26 * (uint)uVar22 >> 0x10) >> 8) * 0x90e8 >> 0xd;
    uVar26 = v_mon_flags_fd52;
    if ((uVar26 & 0x800) == 0) {
      uVar26 = DAT_00d11e;
      uVar24 = lib_s32_to_s16_sat((ushort)uVar6 - uVar26,
                                  (short)(uVar6 >> 0x10) - (ushort)((ushort)uVar6 < uVar26));
      (&DAT_00d13c)[local_16] = uVar24;
    }
    else {
      uVar22 = DAT_00d11e;
      uVar26 = (ushort)(uVar6 + uVar22);
      if ((short)(uVar6 + uVar22 >> 0x10) == 0) {
        uVar22 = (ushort)(uVar26 < 0x7fff) << 1 | (ushort)(uVar26 == 0x7fff) << 3;
      }
      else {
        uVar22 = 0;
      }
      if ((bool)((byte)(uVar22 >> 3) | (byte)(uVar22 >> 1) & 1)) {
        (&DAT_00d13c)[local_16] = uVar26;
      }
      else {
        (&DAT_00d13c)[local_16] = 0x7fff;
      }
    }
    if (*(ushort *)((uint3)(uVar27 & 0x3fff) + 0xf0000) < (ushort)DAT_0f1d36) {
      if (DAT_0f1d36 == 0) {
        if ((short)(&DAT_00d13c)[local_16] < 0) {
          uVar28 = 0x80000000;
        }
        else {
          uVar28 = 0x7fffffff;
        }
      }
      else {
        uVar28 = lib_rt_div_s32();
      }
      local_18 = (ushort)((uint)uVar28 >> 0x10);
      local_1a = (ushort)uVar28;
      sVar25 = (ushort)local_16 * 4;
      uVar28 = lib_add_sat_s32(*(undefined2 *)((uint3)(sVar25 + 0xd130U & 0x3fff) + 0xf0000),
                               *(undefined2 *)((uint3)(sVar25 + 0xd132U & 0x3fff) + 0xf0000),
                               local_1a,local_18);
      *(short *)((uint3)(sVar25 + 0xd132U & 0x3fff) + 0xf0000) = (short)((uint)uVar28 >> 0x10);
      *(short *)((uint3)(sVar25 + 0xd130U & 0x3fff) + 0xf0000) = (short)uVar28;
    }
    if (*(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000) != -1) {
      *(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000) =
           *(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000) + 1;
    }
    (&v_misf_fw_adapt_a_nvm)[local_16] = (&DAT_00d12a)[(uint3)local_16 * 2];
    (&v_misf_fw_adapt_b_nvm)[local_16] = (&DAT_00d132)[(uint3)local_16 * 2];
    uVar27 = DAT_00c34c;
    uVar26 = DAT_00c34c;
    if (DAT_0f1d36 == uVar26 || DAT_0f1d36 < uVar27) {
      uVar27 = DAT_00c34e;
      uVar26 = DAT_00c34e;
      if (DAT_0f1d36 == uVar26 || DAT_0f1d36 < uVar27) {
        uVar27 = v_ign_coil_fault_flags;
        v_ign_coil_fault_flags = uVar27 | 0x1000;
        DAT_00e275 = 3;
        uVar27 = v_ign_coil_fault_flags;
        v_ign_coil_fault_flags = uVar27 | 0x800;
        local_15 = 0;
        do {
          uVar27 = v_ign_coil_fault_flags;
          if ((uVar27 & 0x800) == 0) {
LAB_0cab6e:
            uVar27 = PSW;
            PSW = uVar27 & 0xffbf;
          }
          else {
            uVar27 = (ushort)local_15 * 2 + 0xc344;
            if (*(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000) < 0) {
              sVar25 = -*(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000);
            }
            else {
              sVar25 = *(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000);
            }
            if (DAT_0f19c4 <= sVar25) goto LAB_0cab6e;
            uVar27 = (ushort)local_15 * 2 + 0xc348;
            if (*(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000) < 0) {
              sVar25 = -*(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000);
            }
            else {
              sVar25 = *(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000);
            }
            if (DAT_0f19c2 <= sVar25) goto LAB_0cab6e;
            uVar27 = PSW;
            PSW = uVar27 | 0x40;
          }
          uVar26 = PSW;
          uVar27 = v_ign_coil_fault_flags;
          v_ign_coil_fault_flags = uVar27 & 0xf7ff | ((uVar26 & 0x40) >> 6) << 0xb;
          local_15 = local_15 + 1;
        } while (local_15 < 2);
      }
    }
  }
  else if (cVar16 == '\x03') {
    uVar24 = v_misf_seg_per;
    uVar20 = v_misf_seg_per;
    uVar26 = lib_mul_u16_shrn_sat(uVar24,uVar20,0xc);
    uVar27 = v_air_map_model;
    uVar6 = ((uint)DAT_0f1bc7 * ((uint)uVar27 * (uint)uVar26 >> 0x10) >> 8) * 0x90e8 >> 0xd;
    uVar27 = v_mon_flags_fd52;
    if ((uVar27 & 0x400) == 0) {
      uVar27 = DAT_00d11c;
      uVar24 = lib_s32_to_s16_sat((ushort)uVar6 - uVar27,
                                  (short)(uVar6 >> 0x10) - (ushort)((ushort)uVar6 < uVar27));
      (&DAT_00d138)[local_16] = uVar24;
    }
    else {
      uVar26 = DAT_00d11c;
      uVar27 = (ushort)(uVar6 + uVar26);
      if ((short)(uVar6 + uVar26 >> 0x10) == 0) {
        uVar26 = (ushort)(uVar27 < 0x7fff) << 1 | (ushort)(uVar27 == 0x7fff) << 3;
      }
      else {
        uVar26 = 0;
      }
      if ((bool)((byte)(uVar26 >> 3) | (byte)(uVar26 >> 1) & 1)) {
        (&DAT_00d138)[local_16] = uVar27;
      }
      else {
        (&DAT_00d138)[local_16] = 0x7fff;
      }
    }
    uVar28 = lib_mul_s16_u16_s32((&DAT_00d138)[local_16],(ushort)DAT_0f19bc << 8);
    sVar25 = (ushort)local_16 * 4;
    uVar28 = lib_add_sat_s32(*(undefined2 *)((uint3)(sVar25 + 0xd128U & 0x3fff) + 0xf0000),
                             *(undefined2 *)((uint3)(sVar25 + 0xd12aU & 0x3fff) + 0xf0000),
                             (short)uVar28,(short)((uint)uVar28 >> 0x10));
    *(short *)((uint3)(sVar25 + 0xd12aU & 0x3fff) + 0xf0000) = (short)((uint)uVar28 >> 0x10);
    *(short *)((uint3)(sVar25 + 0xd128U & 0x3fff) + 0xf0000) = (short)uVar28;
    (&v_misf_fw_adapt_a_nvm)[local_16] =
         *(undefined2 *)((uint3)(sVar25 + 0xd12aU & 0x3fff) + 0xf0000);
    uVar24 = v_misf_seg_per;
    uVar20 = v_misf_seg_per;
    uVar26 = lib_mul_u16_shrn_sat(uVar24,uVar20,0xc);
    uVar27 = v_air_map_model;
    uVar6 = ((uint)DAT_0f1bc6 * ((uint)uVar27 * (uint)uVar26 >> 0x10) >> 8) * 0x90e8 >> 0xd;
    uVar27 = v_mon_flags_fd52;
    if ((uVar27 & 0x800) == 0) {
      uVar27 = DAT_00d11e;
      uVar24 = lib_s32_to_s16_sat((ushort)uVar6 - uVar27,
                                  (short)(uVar6 >> 0x10) - (ushort)((ushort)uVar6 < uVar27));
      (&DAT_00d13c)[local_16] = uVar24;
    }
    else {
      uVar26 = DAT_00d11e;
      uVar27 = (ushort)(uVar6 + uVar26);
      if ((short)(uVar6 + uVar26 >> 0x10) == 0) {
        uVar26 = (ushort)(uVar27 < 0x7fff) << 1 | (ushort)(uVar27 == 0x7fff) << 3;
      }
      else {
        uVar26 = 0;
      }
      if ((bool)((byte)(uVar26 >> 3) | (byte)(uVar26 >> 1) & 1)) {
        (&DAT_00d13c)[local_16] = uVar27;
      }
      else {
        (&DAT_00d13c)[local_16] = 0x7fff;
      }
    }
    uVar28 = lib_mul_s16_u16_s32((&DAT_00d13c)[local_16],(ushort)DAT_0f19bc << 8);
    sVar25 = (ushort)local_16 * 4;
    uVar28 = lib_add_sat_s32(*(undefined2 *)((uint3)(sVar25 + 0xd130U & 0x3fff) + 0xf0000),
                             *(undefined2 *)((uint3)(sVar25 + 0xd132U & 0x3fff) + 0xf0000),
                             (short)uVar28,(short)((uint)uVar28 >> 0x10));
    *(short *)((uint3)(sVar25 + 0xd132U & 0x3fff) + 0xf0000) = (short)((uint)uVar28 >> 0x10);
    *(short *)((uint3)(sVar25 + 0xd130U & 0x3fff) + 0xf0000) = (short)uVar28;
    (&v_misf_fw_adapt_b_nvm)[local_16] =
         *(undefined2 *)((uint3)(sVar25 + 0xd132U & 0x3fff) + 0xf0000);
    uVar27 = (ushort)local_16 * 2 + 0xc34c;
    if (*(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000) != -1) {
      *(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000) =
           *(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000) + 1;
    }
    if (DAT_0f2261 != '\0') {
      uVar27 = v_ign_coil_fault_flags;
      v_ign_coil_fault_flags = uVar27 | 0x800;
    }
    local_15 = 0;
    do {
      uVar27 = v_ign_coil_fault_flags;
      if ((uVar27 & 0x800) == 0) {
LAB_0cae32:
        uVar27 = PSW;
        PSW = uVar27 & 0xffbf;
      }
      else {
        uVar27 = (ushort)local_15 * 2 + 0xc344;
        if (*(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000) < 0) {
          sVar25 = -*(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000);
        }
        else {
          sVar25 = *(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000);
        }
        if (DAT_0f19c4 <= sVar25) goto LAB_0cae32;
        uVar27 = (ushort)local_15 * 2 + 0xc348;
        if (*(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000) < 0) {
          sVar25 = -*(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000);
        }
        else {
          sVar25 = *(short *)((uint3)(uVar27 & 0x3fff) + 0xf0000);
        }
        if (DAT_0f19c2 <= sVar25) goto LAB_0cae32;
        uVar27 = PSW;
        PSW = uVar27 | 0x40;
      }
      uVar26 = PSW;
      uVar27 = v_ign_coil_fault_flags;
      v_ign_coil_fault_flags = uVar27 & 0xf7ff | ((uVar26 & 0x40) >> 6) << 0xb;
      local_15 = local_15 + 1;
    } while (local_15 < 2);
  }
  uVar27 = v_mon_flags_fd52;
  if ((uVar27 & 0x40) == 0) {
    uVar27 = v_misf_flags_a;
    if ((uVar27 & 0x40) != 0) {
      uVar24 = DAT_00d10c;
      DAT_00d144 = 0;
      DAT_00d146 = uVar24;
    }
    uVar24 = v_mon_flags_fd52;
    uVar27 = v_mon_flags_fd52;
    uVar26 = v_mon_flags_fd52;
    v_mon_flags_fd52 = uVar26 & 0x7fff | ((uVar27 & 0x4000) >> 0xe) << 0xf;
    uVar24 = v_mon_flags_fd52;
    uVar27 = v_mon_flags_fd52;
    uVar26 = v_mon_flags_fd52;
    v_mon_flags_fd52 = uVar26 & 0xbfff | ((uVar27 & 0x2000) >> 0xd) << 0xe;
    uVar24 = DAT_00d112;
    lib_axis_set_a_u16(0x30e,0x3d,uVar24);
    uVar20 = v_misf_load_norm;
    uVar24 = DAT_00d114;
    uVar27 = lib_absdiff_u16(uVar20,uVar24);
    uVar26 = lib_split1d_u16(0x782,0x3f);
    if (uVar26 < uVar27) {
      uVar27 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar27 | 0x2000;
    }
    else {
      uVar27 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar27 & 0xdfff;
    }
    bVar14 = DAT_00e272;
    iVar5 = ((uint)((0xff - (ushort)bVar14) * (ushort)DAT_0f1a60 + 0x100) * (uint)DAT_0f20a5 >> 8) *
            5;
    uVar27 = (ushort)iVar5 >> 3 | (short)((uint)iVar5 >> 0x10) << 0xd;
    uVar26 = v_misf_thresh_blend;
    uVar6 = (uint)uVar27 * (uint)uVar26 >> 4;
    sVar25 = (short)uVar6;
    if ((short)(uVar6 >> 0x10) == 0) {
      uVar26 = (ushort)(sVar25 != -1) << 1 | (ushort)(sVar25 == -1) << 3;
    }
    else {
      uVar26 = 0;
    }
    if ((bool)((byte)(uVar26 >> 3) | (byte)(uVar26 >> 1) & 1)) {
      DAT_00d15e = sVar25;
    }
    else {
      DAT_00d15e = 0xffff;
    }
    uVar26 = DAT_00d10e;
    uVar22 = DAT_00d15e;
    uVar18 = DAT_00d15e;
    if (uVar26 == uVar18 || uVar26 < uVar22) {
      uVar26 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar26 & 0xefff;
    }
    else {
      uVar26 = v_mon_flags_fd52;
      v_mon_flags_fd52 = uVar26 | 0x1000;
    }
    local_15 = 3;
    do {
      (&v_misf_rough_hist)[local_15] = (&DAT_00d14e)[local_15];
      local_15 = local_15 - 1;
    } while (local_15 != 0);
    uVar24 = DAT_00d10c;
    v_misf_rough_hist = uVar24;
    local_10 = DAT_00d10c;
    local_e = DAT_00d10c;
    local_15 = 1;
    do {
      psVar2 = (short *)((ushort)local_15 * 2 + -0x2eb0);
      if (local_10 < *psVar2) {
        local_10 = *(short *)((uint3)((ushort)psVar2 & 0x3fff) + 0xf0000);
      }
      if (local_e != *psVar2 && *psVar2 <= local_e) {
        local_e = *(short *)((uint3)((ushort)psVar2 & 0x3fff) + 0xf0000);
      }
      local_15 = local_15 + 1;
    } while (local_15 < 4);
    DAT_00d158 = local_10;
    DAT_00d15a = local_e;
    uVar24 = DAT_00d144;
    uVar20 = DAT_00d146;
    DAT_00d148 = uVar24;
    DAT_00d14a = uVar20;
    uVar24 = v_misf_flags_a;
    uVar26 = v_misf_flags_a;
    uVar22 = v_misf_flags_a;
    v_misf_flags_a = uVar22 & 0xffef | ((uVar26 & 8) >> 3) << 4;
    uVar26 = v_misf_flags_a;
    v_misf_flags_a = uVar26 & 0xfff7;
    uVar26 = v_misf_flags_a;
    v_misf_flags_a = uVar26 & 0xfffb;
    uVar26 = v_misf_flags_a;
    v_misf_flags_a = uVar26 & 0xfffe;
    uVar26 = v_misf_flags_a;
    v_misf_flags_a = uVar26 & 0xfffd;
    uVar24 = DAT_00d10c;
    sVar23 = lib_sub_sat_s16(uVar20,uVar24,uVar27);
    DAT_00d14e = sVar23;
    sVar25 = v_misf_thresh_blend;
    if (sVar25 == 0) {
      sVar25 = DAT_00d14e;
      if (sVar25 == 0) {
        DAT_00e276 = 0;
      }
      else {
        DAT_00e276 = DAT_093566;
      }
    }
    else {
      if (sVar23 < 0) {
        sVar25 = DAT_00d14e;
        sVar25 = -sVar25;
      }
      else {
        sVar25 = DAT_00d14e;
      }
      uVar24 = v_misf_thresh_blend;
      uVar27 = lib_muldiv_u16_rnd_sat(sVar25,DAT_093566,uVar24,sVar25);
      uVar19 = lib_u16_to_u8_sat(uVar27,uVar27);
      DAT_00e276 = uVar19;
    }
    uVar26 = v_mon_flags_fd52;
    if ((uVar26 & 0x2000) == 0) {
      uVar19 = DAT_00e276;
      lib_axis_set_a_u8(0xd52,0x3d,uVar19);
      uVar19 = lib_split1d_u8(0x3e64,0x3d);
      DAT_00e277 = uVar19;
    }
    else {
      DAT_00e277 = DAT_0f20a4;
    }
    sVar25 = DAT_00d14e;
    if (sVar25 < 0) {
      bVar14 = DAT_00e277;
      iVar5 = (uint)(ushort)-sVar25 * (uint)bVar14 * 0x100;
      sVar25 = (short)iVar5;
      local_1a = -sVar25;
      local_18 = -((short)((uint)iVar5 >> 0x10) + (ushort)(sVar25 != 0));
    }
    else {
      uVar26 = DAT_00d14e;
      bVar14 = DAT_00e277;
      local_18 = (ushort)((uint)uVar26 * (uint)bVar14 >> 8);
      local_1a = (short)((uint)uVar26 * (uint)bVar14) << 8;
    }
    uVar24 = DAT_00d148;
    uVar20 = DAT_00d14a;
    uVar28 = lib_add_sat_s32(uVar24,uVar20,-(local_18 + (local_1a != 0)));
    uVar20 = (undefined2)((uint)uVar28 >> 0x10);
    DAT_00d144 = (short)uVar28;
    DAT_00d146 = uVar20;
    uVar24 = DAT_00d10c;
    uVar24 = lib_sub_sat_s16(uVar20,uVar24,uVar27);
    DAT_00d14c = uVar24;
    uVar27 = v_misf_thresh_blend;
    DAT_00d15c = (short)((uint)uVar27 * (uint)DAT_0f1a42 >> 8);
    uVar19 = v_rpm_u8;
    lib_axis_set_a_u8(0x5d4,0x3d,uVar19);
    uVar26 = lib_split1d_u8(0x1510,0x3e);
    uVar27 = v_misf_thresh_blend;
    DAT_00d160 = (short)((uint)(uVar26 & 0xff) * (uint)uVar27 >> 8);
    uVar27 = DAT_00d15c;
    if (uVar27 < 0x8000) {
      sVar25 = DAT_00d15c;
    }
    else {
      sVar25 = 0x7fff;
    }
    sVar23 = DAT_00d14e;
    sVar7 = DAT_00d14e;
    if (sVar25 - sVar7 < 0 == SBORROW2(sVar25,sVar23)) {
      sVar23 = DAT_00d14e;
      sVar7 = DAT_00d14e;
      if (-sVar7 == sVar25 || -sVar25 + -sVar7 < 0 != SBORROW2(-sVar25,sVar23)) {
        sVar25 = DAT_00d14e;
        if (sVar25 < 0) {
          sVar25 = DAT_00d14e;
          uVar27 = -sVar25;
        }
        else {
          uVar27 = DAT_00d14e;
        }
        uVar26 = DAT_00d160;
        if (uVar26 < 0x8000) {
          uVar26 = DAT_00d160;
        }
        else {
          uVar26 = 0x7fff;
        }
        if (uVar26 < uVar27) {
          sVar25 = DAT_00d14e;
          if (sVar25 < 0) {
            sVar25 = DAT_00d14e;
            uVar27 = -sVar25;
          }
          else {
            uVar27 = DAT_00d14e;
          }
          uVar26 = DAT_00d15c;
          if (uVar26 < 0x8000) {
            uVar26 = DAT_00d15c;
          }
          else {
            uVar26 = 0x7fff;
          }
          if (uVar27 < uVar26) {
            uVar27 = v_misf_flags_a;
            v_misf_flags_a = uVar27 | 8;
            uVar27 = v_misf_flags_a;
            if ((uVar27 & 0x10) != 0) {
              uVar27 = v_misf_flags_a;
              v_misf_flags_a = uVar27 | 4;
            }
          }
        }
      }
      else {
        uVar27 = v_misf_flags_a;
        v_misf_flags_a = uVar27 | 2;
        uVar19 = v_rpm_u8;
        lib_axis_set_a_u8(0x5fe,0x3d,uVar19);
        sVar25 = DAT_00d146;
        sVar23 = DAT_00d15a;
        sVar7 = DAT_00d15a;
        if (sVar25 - sVar7 < 0 == SBORROW2(sVar25,sVar23)) {
          uVar22 = lib_split1d_u16(0x2b06,0x3e);
          uVar27 = v_misf_load_norm;
          uVar26 = v_misf_load_norm;
          if (uVar22 == uVar26 || uVar22 < uVar27) {
            uVar24 = DAT_00d158;
            DAT_00d144 = 0;
            DAT_00d146 = uVar24;
          }
        }
      }
    }
    else {
      uVar27 = v_misf_flags_a;
      v_misf_flags_a = uVar27 | 1;
      sVar25 = DAT_00d146;
      sVar23 = DAT_00d158;
      sVar7 = DAT_00d158;
      if (sVar25 != sVar7 && sVar25 - sVar7 < 0 == SBORROW2(sVar25,sVar23)) {
        uVar24 = DAT_00d158;
        DAT_00d144 = 0;
        DAT_00d146 = uVar24;
      }
    }
    uVar27 = v_mon_flags_fd52;
    if (((uVar27 & 0x1000) == 0) && (uVar27 = v_misf_flags_a, (uVar27 & 4) == 0)) {
      uVar27 = v_misf_flags_a;
      v_misf_flags_a = uVar27 & 0xffdf;
    }
    else {
      uVar27 = v_misf_flags_a;
      v_misf_flags_a = uVar27 | 0x20;
    }
  }
  else {
    uVar27 = v_misf_flags_a;
    if ((uVar27 & 0x40) == 0) {
      misf_roughroad_reset();
    }
  }
  uVar27 = v_mon_flags_fd52;
  uVar26 = v_misf_flags_a;
  v_misf_flags_a = uVar26 & 0xffbf | uVar27 & 0x40;
  DAT_00c87e = (char)(1 << (ushort)*(byte *)((uint3)v_crk_misf_cyl + 0x93562));
  uVar27 = v_misf_flags_b;
  if ((uVar27 & 0x1000) != 0) {
    bVar14 = DAT_00e279;
    bVar15 = v_misf_blank_tmr;
    bVar17 = v_misf_blank_tmr;
    if ((bVar14 == bVar17 || bVar14 < bVar15) && (cVar16 = v_misf_blank_tmr, cVar16 != '\0')) {
      DAT_00e279 = cVar16;
      DAT_00f7e2 = 5;
    }
  }
  uVar27 = v_misf_seg_rpm;
  if ((DAT_0f1d00 <= uVar27) && (uVar27 = v_misf_seg_rpm, uVar27 <= DAT_0f1cec)) {
    uVar27 = DAT_00d112;
    uVar26 = v_misf_base_thresh;
    uVar22 = v_misf_base_thresh;
    if ((uVar27 != uVar22 && uVar26 <= uVar27) && (uVar27 = v_air_p_ambient, DAT_0f180a < uVar27)) {
      bVar14 = v_ect;
      uVar19 = (undefined1)(uVar27 >> 8);
      uVar27 = CONCAT11(uVar19,bVar14);
      if ((((DAT_0f1f58 < bVar14) && (uVar26 = v_mon_flags_fd52, (uVar26 & 0x40) == 0)) &&
          (uVar26 = v_ign_coil_fault_flags, (uVar26 & 0x800) != 0)) &&
         ((uVar26 = v_misf_flags_b, (uVar26 & 0x200) == 0 &&
          (uVar26 = v_misf_flags_b, (uVar26 & 0x800) != 0)))) {
        uVar27 = PSW;
        PSW = uVar27 | 0x40;
        goto LAB_0cb304;
      }
    }
  }
  uVar19 = (undefined1)(uVar27 >> 8);
  uVar27 = PSW;
  PSW = uVar27 & 0xffbf;
LAB_0cb304:
  uVar26 = PSW;
  uVar27 = v_misf_flags_a;
  v_misf_flags_a = uVar27 & 0xfbff | ((uVar26 & 0x40) >> 6) << 10;
  cVar16 = DAT_00e27a;
  sVar25 = CONCAT11(uVar19,cVar16);
  if (cVar16 == '\x01') {
    uVar27 = DAT_00fda8;
    if ((((uVar27 & 0x100) != 0) && (uVar27 = v_misf_flags_a, (uVar27 & 0x400) != 0)) &&
       (uVar27 = v_misf_flags_b, (uVar27 & 0x1000) == 0)) {
      DAT_00e27a = 2;
      DAT_00d162 = DAT_0f1d38;
      sVar25 = DAT_0f1d38;
    }
  }
  else if (cVar16 == '\x02') {
    uVar27 = DAT_00fda8;
    if ((((uVar27 & 0x100) == 0) || (uVar27 = v_misf_flags_a, (uVar27 & 0x400) == 0)) ||
       (uVar27 = v_misf_flags_b, (uVar27 & 0x1000) != 0)) {
      sVar25 = CONCAT11(uVar19,1);
      DAT_00e27a = 1;
      uVar27 = v_misf_flags_a;
      v_misf_flags_a = uVar27 & 0xff7f;
      uVar27 = v_misf_flags_a;
      v_misf_flags_a = uVar27 & 0xfeff;
    }
    else {
      sVar25 = DAT_00d162;
      if (sVar25 == 0) {
        cVar16 = DAT_00e279;
        sVar25 = 0;
        if ((cVar16 == '\0') && (cVar16 = DAT_00e278, cVar16 == '\0')) {
          DAT_00e27a = 3;
          uVar27 = v_misf_flags_a;
          v_misf_flags_a = uVar27 | 0x200;
        }
      }
    }
  }
  else if (cVar16 == '\x03') {
    uVar27 = DAT_00fda8;
    if ((((uVar27 & 0x100) == 0) || (uVar27 = v_misf_flags_a, (uVar27 & 0x400) == 0)) ||
       ((uVar27 = v_misf_flags_a, (uVar27 & 0x20) != 0 ||
        (uVar27 = v_misf_flags_b, (uVar27 & 0x1000) != 0)))) {
      sVar25 = CONCAT11(uVar19,1);
      DAT_00e27a = 1;
      uVar27 = v_misf_flags_a;
      v_misf_flags_a = uVar27 & 0xff7f;
      uVar27 = v_misf_flags_a;
      v_misf_flags_a = uVar27 & 0xfeff;
      uVar27 = v_misf_flags_a;
      v_misf_flags_a = uVar27 & 0xfdff;
      v_misf_det_level = 0;
      uVar27 = v_misf_flags_a;
      if ((uVar27 & 0x20) != 0) {
        bVar14 = DAT_00e278;
        if (bVar14 <= DAT_0f1ee0) {
          DAT_00e278 = DAT_0f1ee0;
        }
        bVar17 = DAT_00e279;
        sVar25 = CONCAT11(uVar19,bVar17);
        bVar14 = DAT_00e278;
        bVar15 = DAT_00e278;
        if ((bVar17 == bVar15 || bVar17 < bVar14) && (cVar16 = DAT_00e278, cVar16 != '\0')) {
          sVar25 = 0;
          DAT_00f7e2 = 5;
        }
      }
    }
  }
  else {
    uVar27 = v_misf_flags_a;
    v_misf_flags_a = uVar27 & 0xff7f;
    uVar27 = v_misf_flags_a;
    v_misf_flags_a = uVar27 & 0xfeff;
    v_misf_det_level = 0;
    uVar27 = v_misf_flags_a;
    v_misf_flags_a = uVar27 & 0xfbff;
    DAT_00d162 = 0;
    DAT_00e279 = 0;
    DAT_00e278 = 0;
    DAT_00f7e2 = 0;
    sVar25 = CONCAT11(uVar19,1);
    DAT_00e27a = 1;
  }
  cVar16 = DAT_00e27a;
  sVar25 = CONCAT11((char)((ushort)sVar25 >> 8),cVar16);
  if (cVar16 == '\x02') {
    sVar25 = DAT_00d162;
    if (sVar25 == 0) {
      uVar27 = v_misf_flags_a;
      if ((uVar27 & 0x20) != 0) {
        bVar14 = DAT_00e278;
        if (bVar14 <= DAT_0f1ee0) {
          DAT_00e278 = DAT_0f1ee0;
        }
        bVar17 = DAT_00e279;
        sVar25 = 0;
        bVar14 = DAT_00e278;
        bVar15 = DAT_00e278;
        if ((bVar17 == bVar15 || bVar17 < bVar14) && (cVar16 = DAT_00e278, cVar16 != '\0')) {
          sVar25 = 0;
          DAT_00f7e2 = 5;
        }
      }
    }
    else {
      sVar23 = DAT_00d162;
      DAT_00d162 = sVar23 + -1;
    }
  }
  else if (cVar16 == '\x03') {
    uVar27 = v_misf_flags_a;
    uVar26 = v_misf_flags_a;
    v_misf_flags_a = uVar26 & 0xfeff | ((uVar27 & 0x80) >> 7) << 8;
    uVar27 = DAT_00d15c;
    if (uVar27 < 0x8000) {
      sVar25 = DAT_00d15c;
    }
    else {
      sVar25 = 0x7fff;
    }
    sVar23 = DAT_00d14c;
    sVar7 = DAT_00d14c;
    if (sVar25 - sVar7 < 0 == SBORROW2(sVar25,sVar23)) {
      uVar27 = v_misf_flags_a;
      v_misf_flags_a = uVar27 & 0xff7f;
    }
    else {
      uVar27 = v_misf_flags_a;
      v_misf_flags_a = uVar27 | 0x80;
    }
  }
  uVar27 = v_misf_flags_a;
  if (((((uVar27 & 0x200) == 0) || (uVar27 = v_misf_flags_a, (uVar27 & 0x100) == 0)) ||
      (uVar27 = v_mon_flags_fd52, (uVar27 & 0x1000) != 0)) ||
     (uVar27 = v_misf_flags_b, (uVar27 & 0x8000) != 0)) {
    uVar27 = v_mon_flags_fd52;
    v_mon_flags_fd52 = uVar27 & 0xfeff;
    v_misf_det_level = 0;
  }
  else {
    uVar27 = v_mon_flags_fd52;
    v_mon_flags_fd52 = uVar27 | 0x100;
    uVar19 = DAT_00c87e;
    v_misf_det_level = uVar19;
  }
  cVar16 = DAT_00e278;
  sVar25 = CONCAT11((char)((ushort)sVar25 >> 8),cVar16);
  if (cVar16 == '\0') {
    uVar27 = v_mon_flags_fd52;
    v_mon_flags_fd52 = uVar27 & 0xfdff;
  }
  else {
    uVar27 = v_mon_flags_fd52;
    v_mon_flags_fd52 = uVar27 | 0x200;
  }
  uVar27 = v_misf_flags_a;
  if (((uVar27 & 0x200) != 0) && (uVar27 = v_mon_flags_fd52, (uVar27 & 0x100) != 0)) {
    sVar25 = v_misf_rev_cnt;
    if (sVar25 != -1) {
      v_misf_rev_cnt = sVar25 + 1;
    }
    sVar23 = v_misf_rev_cnt_32;
    sVar7 = DAT_00c352;
    sVar25 = sVar23 + 1;
    if (sVar7 != -1 || sVar7 == -1 && sVar23 != -1) {
      sVar23 = v_misf_rev_cnt_32;
      v_misf_rev_cnt_32 = sVar23 + 1;
      sVar7 = DAT_00c352;
      DAT_00c352 = (sVar7 + 1) - (ushort)(sVar23 != -1);
    }
  }
  return sVar25;
}


/* ---- disassembly ----
0c9e4e  mov [-r0],r9
0c9e50  mov [-r0],r8
0c9e52  mov [-r0],r7
0c9e54  mov [-r0],r6
0c9e56  sub r0,#0x4
0c9e58  sub r0,#0xe
0c9e5c  movb RL4,0xf573
0c9e60  cmpb RL4,#0x0
0c9e62  jmpr cc_EQ,0x0c9e68
0c9e64  cmpb RL4,#0x2
0c9e66  jmpr cc_NE,0x0c9e70
0c9e68  LAB_0c9e68: movb RL4,#0x0
0c9e6a  movb [r0+#0x4],RL4
0c9e6e  jmpr cc_UC,0x0c9e76
0c9e70  LAB_0c9e70: movb RL4,#0x1
0c9e72  movb [r0+#0x4],RL4
0c9e76  LAB_0c9e76: jb 0xfdd4.0x9,0x0c9e7e
0c9e7a  jmpa cc_UC,0x0cb4ca
0c9e7e  LAB_0c9e7e: movb RL4,0xe274
0c9e82  cmpb RL4,#0x1
0c9e84  jmpr cc_EQ,0x0c9e8c
0c9e86  cmpb RL4,#0x2
0c9e88  jmpr cc_EQ,0x0c9ea8
0c9e8a  jmpr cc_UC,0x0c9ed6
0c9e8c  LAB_0c9e8c: jnb 0xfda8.0x8,0x0c9eee
0c9e90  mov r4,0xd108
0c9e94  cmp r4,0x1cf8
0c9e98  jmpr cc_ULE,0x0c9eee
0c9e9a  cmp r4,0x1cde
0c9e9e  jmpr cc_NC,0x0c9eee
0c9ea0  movb RL4,#0x2
0c9ea2  movb 0xe274,RL4
0c9ea6  jmpr cc_UC,0x0c9eee
0c9ea8  LAB_0c9ea8: jnb 0xfda8.0x8,0x0c9ebc
0c9eac  mov r4,0xd108
0c9eb0  cmp r4,0x1cf8
0c9eb4  jmpr cc_ULE,0x0c9ebc
0c9eb6  cmp r4,0x1cde
0c9eba  jmpr cc_C,0x0c9eee
0c9ebc  LAB_0c9ebc: movb RL4,#0x1
0c9ebe  movb 0xe274,RL4
0c9ec2  mov 0xd10c,0xff1c
0c9ec6  mov 0xd122,0xff1c
0c9eca  mov 0xd124,0xff1c
0c9ece  mov 0xd10e,0xff1c
0c9ed2  bset 0xfd52.0x6
0c9ed4  jmpr cc_UC,0x0c9eee
0c9ed6  LAB_0c9ed6: movb RL4,#0x1
0c9ed8  movb 0xe274,RL4
0c9edc  mov 0xd11c,0xff1c
0c9ee0  mov 0xd11e,0xff1c
0c9ee4  mov 0xd126,0xff1c
0c9ee8  mov 0xd10c,0xff1c
0c9eec  bset 0xfd52.0x6
0c9eee  LAB_0c9eee: movb RL4,0xe274
0c9ef2  cmpb RL4,#0x2
0c9ef4  jmpr cc_EQ,0x0c9efa
0c9ef6  jmpa cc_UC,0x0ca6fc
0c9efa  LAB_0c9efa: mov r12,#0x7ce
0c9efe  mov r13,#0x3d
0c9f02  mov r14,0xd108
0c9f06  calls 0x09749e
0c9f0a  mov r12,#0x300
0c9f0e  mov r13,#0x3d
0c9f12  mov r14,0xd17e
0c9f16  calls 0x097440
0c9f1a  mov r12,#0x364
0c9f1e  mov r13,#0x3e
0c9f22  calls 0x097624
0c9f26  movb 0xe272,RL4
0c9f2a  bclr 0xfd52.0xa
0c9f2c  bclr 0xfd52.0xb
0c9f2e  jb 0xfda8.0x6,0x0c9f36
0c9f32  jnb 0xfda8.0x7,0x0c9f3a
0c9f36  LAB_0c9f36: bset 0xfd52.0x6
0c9f38  jmpr cc_UC,0x0c9f3c
0c9f3a  LAB_0c9f3a: bclr 0xfd52.0x6
0c9f3c  LAB_0c9f3c: jnb 0xfdf6.0xc,0x0c9f9e
0c9f40  movb RL4,[r0+#0x4]
0c9f44  movbz r4,RL4
0c9f46  shl r4,#0x1
0c9f48  mov r5,[r4+#0xc344]
0c9f4c  mov r10,r5
0c9f4e  mov r11,r10
0c9f50  ashr r11,#0xf
0c9f52  mov r4,0xd168
0c9f56  mov r5,r4
0c9f58  ashr r5,#0xf
0c9f5a  mov r2,0x19c0
0c9f5e  mov r3,#0x0
0c9f60  add r4,r2
0c9f62  addc r5,r3
0c9f64  add r4,r10
0c9f66  addc r5,r11
0c9f68  mov [r0],r4
0c9f6a  mov [r0+#0x2],r5
0c9f6e  sub r4,#0x7fff
0c9f72  subc r5,#0x0
0c9f74  jmpr cc_SLE,0x0c9f7e
0c9f76  jmpr cc_UC,0x0c9f78
0c9f78  LAB_0c9f78: mov r4,#0x7fff
0c9f7c  jmpr cc_UC,0x0c9f98
0c9f7e  LAB_0c9f7e: mov r4,[r0]
0c9f80  mov r5,[r0+#0x2]
0c9f84  sub r4,#0x8000
0c9f88  subc r5,#0xffff
0c9f8c  jmpr cc_SGE,0x0c9f96
0c9f8e  jmpr cc_UC,0x0c9f90
0c9f90  LAB_0c9f90: mov r4,#0x8000
0c9f94  jmpr cc_UC,0x0c9f98
0c9f96  LAB_0c9f96: mov r4,[r0]
0c9f98  LAB_0c9f98: mov 0xd120,r4
0c9f9c  jmpr cc_UC,0x0c9fe4
0c9f9e  LAB_0c9f9e: mov r4,0xd168
0c9fa2  mov r5,r4
0c9fa4  ashr r5,#0xf
0c9fa6  mov r10,0x19c0
0c9faa  mov r11,#0x0
0c9fac  add r4,r10
0c9fae  addc r5,r11
0c9fb0  mov [r0],r4
0c9fb2  mov [r0+#0x2],r5
0c9fb6  sub r4,#0x7fff
0c9fba  subc r5,#0x0
0c9fbc  jmpr cc_SLE,0x0c9fc6
0c9fbe  jmpr cc_UC,0x0c9fc0
0c9fc0  LAB_0c9fc0: mov r4,#0x7fff
0c9fc4  jmpr cc_UC,0x0c9fe0
0c9fc6  LAB_0c9fc6: mov r4,[r0]
0c9fc8  mov r5,[r0+#0x2]
0c9fcc  sub r4,#0x8000
0c9fd0  subc r5,#0xffff
0c9fd4  jmpr cc_SGE,0x0c9fde
0c9fd6  jmpr cc_UC,0x0c9fd8
0c9fd8  LAB_0c9fd8: mov r4,#0x8000
0c9fdc  jmpr cc_UC,0x0c9fe0
0c9fde  LAB_0c9fde: mov r4,[r0]
0c9fe0  LAB_0c9fe0: mov 0xd120,r4
0c9fe4  LAB_0c9fe4: mov r4,0xd120
0c9fe8  cmp r4,#0x0
0c9fea  jmpr cc_SGE,0x0c9ff6
0c9fec  bset r9.0x0
0c9fee  neg r4
0c9ff0  mov [r0+#0x8],r4
0c9ff4  jmpr cc_UC,0x0ca000
0c9ff6  LAB_0c9ff6: bclr r9.0x0
0c9ff8  mov r4,0xd120
0c9ffc  mov [r0+#0x8],r4
0ca000  LAB_0ca000: mov r4,0xd174
0ca004  mov r2,#0x3
0ca006  mulu r4,r2
0ca008  mov r5,0xfe0c
0ca00c  mov r4,0xfe0e
0ca010  mov r2,0xd176
0ca014  mov r1,#0x3
0ca016  mulu r2,r1
0ca018  mov r3,0xfe0c
0ca01c  mov r2,0xfe0e
0ca020  sub r4,r2
0ca022  subc r5,r3
0ca024  mov r2,0xd172
0ca028  mulu r2,r1
0ca02a  mov r3,0xfe0c
0ca02e  mov r2,0xfe0e
0ca032  sub r4,r2
0ca034  subc r5,r3
0ca036  mov r10,0xd170
0ca03a  mov r11,#0x0
0ca03c  add r10,r10
0ca03e  addc r11,r11
0ca040  sub r4,r10
0ca042  subc r5,r11
0ca044  mov r2,0xd16a
0ca048  mov r1,#0x5
0ca04a  mulu r2,r1
0ca04c  mov r3,0xfe0c
0ca050  mov r2,0xfe0e
0ca054  add r4,r2
0ca056  addc r5,r3
0ca058  mov [r0],r4
0ca05a  mov [r0+#0x2],r5
0ca05e  and r4,#0x1
0ca060  and r5,#0x0
0ca062  mov r10,[r0]
0ca064  mov r11,[r0+#0x2]
0ca068  shr r10,#0x1
0ca06a  bmov r10.0xf,r11.0x0
0ca06e  ashr r11,#0x1
0ca070  add r4,r10
0ca072  addc r5,r11
0ca074  mov [r0],r4
0ca076  mov [r0+#0x2],r5
0ca07a  sub r4,#0x0
0ca07c  subc r5,#0x0
0ca07e  jmpr cc_SGE,0x0ca0b4
0ca080  bset 0xfd52.0xa
0ca082  mov r4,[r0]
0ca084  mov r5,[r0+#0x2]
0ca088  sub r4,#0x0
0ca08a  subc r5,#0x8000
0ca08e  jmpr cc_NE,0x0ca0a0
0ca090  mov r4,#0xffff
0ca094  mov r5,#0x7fff
0ca098  mov [r0],r4
0ca09a  mov [r0+#0x2],r5
0ca09e  jmpr cc_UC,0x0ca0b6
0ca0a0  LAB_0ca0a0: mov r4,[r0]
0ca0a2  mov r5,[r0+#0x2]
0ca0a6  neg r4
0ca0a8  addc r5,#0x0
0ca0aa  neg r5
0ca0ac  mov [r0],r4
0ca0ae  mov [r0+#0x2],r5
0ca0b2  jmpr cc_UC,0x0ca0b6
0ca0b4  LAB_0ca0b4: bclr 0xfd52.0xa
0ca0b6  LAB_0ca0b6: mov r4,[r0]
0ca0b8  mov r5,[r0+#0x2]
0ca0bc  sub r4,#0xffff
0ca0c0  subc r5,#0x0
0ca0c2  jmpr cc_SGT,0x0ca0c8
0ca0c4  mov r6,[r0]
0ca0c6  jmpr cc_UC,0x0ca0ce
0ca0c8  LAB_0ca0c8: mov r6,#0xffff
0ca0cc  bset 0xfd52.0x6
0ca0ce  LAB_0ca0ce: mov r7,0xd108
0ca0d2  mulu r7,r6
0ca0d4  mov r8,0xfe0c
0ca0d8  mov r7,0xfe0e
0ca0dc  mov r4,r7
0ca0de  mov r5,r8
0ca0e0  movb RL4,RH4
0ca0e2  movb RH4,RL5
0ca0e4  shr r5,#0x8
0ca0e6  and r4,#0x1
0ca0e8  and r5,#0x0
0ca0ea  mov r10,r7
0ca0ec  mov r11,r8
0ca0ee  mov r2,r11
0ca0f0  shr r10,#0x9
0ca0f2  shr r11,#0x9
0ca0f4  shl r2,#0x7
0ca0f6  or r10,r2
0ca0f8  add r4,r10
0ca0fa  addc r5,r11
0ca0fc  mov r7,r4
0ca0fe  mov r8,r5
0ca100  cmp r8,#0x0
0ca102  jmpr cc_NE,0x0ca108
0ca104  cmp r7,#0xffff
0ca108  LAB_0ca108: jmpr cc_UGT,0x0ca10e
0ca10a  mov r6,r7
0ca10c  jmpr cc_UC,0x0ca114
0ca10e  LAB_0ca10e: mov r6,#0xffff
0ca112  bset 0xfd52.0x6
0ca114  LAB_0ca114: bcmp 0xfd52.0xa,r9.0x0
0ca118  jnb 0xff10.0x0,0x0ca146
0ca11c  mov r4,[r0+#0x8]
0ca120  cmp r4,r6
0ca122  jmpr cc_ULE,0x0ca136
0ca124  mov r12,r4
0ca126  mov r13,r6
0ca128  calls 0x09909e
0ca12c  mov 0xd11c,r4
0ca130  bmov 0xfd52.0xa,r9.0x0
0ca134  jmpr cc_UC,0x0ca15c
0ca136  LAB_0ca136: mov r12,r6
0ca138  mov r13,[r0+#0x8]
0ca13c  calls 0x09909e
0ca140  mov 0xd11c,r4
0ca144  jmpr cc_UC,0x0ca15c
0ca146  LAB_0ca146: mov r4,[r0+#0x8]
0ca14a  add r6,r4
0ca14c  jnb 0xff10.0x1,0x0ca158
0ca150  mov 0xd11c,0xff1e
0ca154  bset 0xfd52.0x6
0ca156  jmpr cc_UC,0x0ca15c
0ca158  LAB_0ca158: mov 0xd11c,r6
0ca15c  LAB_0ca15c: mov r7,0xd11c
0ca160  mov r4,0xd108
0ca164  mulu r7,r4
0ca166  mov r8,0xfe0c
0ca16a  mov r7,0xfe0e
0ca16e  mov r4,r7
0ca170  mov r5,r8
0ca172  mov r2,r5
0ca174  shr r4,#0xa
0ca176  shr r5,#0xa
0ca178  shl r2,#0x6
0ca17a  or r4,r2
0ca17c  and r4,#0x1
0ca17e  and r5,#0x0
0ca180  mov r10,r7
0ca182  mov r11,r8
0ca184  mov r2,r11
0ca186  shr r10,#0xb
0ca188  shr r11,#0xb
0ca18a  shl r2,#0x5
0ca18c  or r10,r2
0ca18e  add r4,r10
0ca190  addc r5,r11
0ca192  mov r7,r4
0ca194  mov r8,r5
0ca196  cmp r8,#0x0
0ca198  jmpr cc_NE,0x0ca19e
0ca19a  cmp r7,#0xffff
0ca19e  LAB_0ca19e: jmpr cc_UGT,0x0ca1a4
0ca1a0  mov r6,r7
0ca1a2  jmpr cc_UC,0x0ca1aa
0ca1a4  LAB_0ca1a4: mov r6,#0xffff
0ca1a8  bset 0xfd52.0x6
0ca1aa  LAB_0ca1aa: mov r7,0xd108
0ca1ae  mulu r7,r6
0ca1b0  mov r8,0xfe0c
0ca1b4  mov r7,0xfe0e
0ca1b8  mov r4,r7
0ca1ba  mov r5,r8
0ca1bc  mov r2,r5
0ca1be  shr r4,#0xa
0ca1c0  shr r5,#0xa
0ca1c2  shl r2,#0x6
0ca1c4  or r4,r2
0ca1c6  and r4,#0x1
0ca1c8  and r5,#0x0
0ca1ca  mov r10,r7
0ca1cc  mov r11,r8
0ca1ce  mov r2,r11
0ca1d0  shr r10,#0xb
0ca1d2  shr r11,#0xb
0ca1d4  shl r2,#0x5
0ca1d6  or r10,r2
0ca1d8  add r4,r10
0ca1da  addc r5,r11
0ca1dc  mov r7,r4
0ca1de  mov r8,r5
0ca1e0  cmp r8,#0x0
0ca1e2  jmpr cc_NE,0x0ca1e8
0ca1e4  cmp r7,#0xffff
0ca1e8  LAB_0ca1e8: jmpr cc_UGT,0x0ca1ee
0ca1ea  mov r6,r7
0ca1ec  jmpr cc_UC,0x0ca1f4
0ca1ee  LAB_0ca1ee: mov r6,#0xffff
0ca1f2  bset 0xfd52.0x6
0ca1f4  LAB_0ca1f4: mov r7,0x1a0a
0ca1f8  mulu r7,r6
0ca1fa  mov r8,0xfe0c
0ca1fe  mov r7,0xfe0e
0ca202  mov r4,r7
0ca204  mov r5,r8
0ca206  mov r2,r5
0ca208  shr r4,#0xf
0ca20a  shr r5,#0xf
0ca20c  shl r2,#0x1
0ca20e  or r4,r2
0ca210  mov r6,r4
0ca212  and r6,#0x1
0ca214  mov r4,r7
0ca216  mov r5,r8
0ca218  mov r4,r5
0ca21a  mov r5,0xff1c
0ca21e  add r6,r4
0ca220  jb 0xfd52.0xa,0x0ca23e
0ca224  cmp r6,#0x7fff
0ca228  jmpr cc_ULE,0x0ca236
0ca22a  mov r4,#0x7fff
0ca22e  mov 0xd124,r4
0ca232  bset 0xfd52.0x6
0ca234  jmpr cc_UC,0x0ca258
0ca236  LAB_0ca236: mov r4,r6
0ca238  mov 0xd124,r4
0ca23c  jmpr cc_UC,0x0ca258
0ca23e  LAB_0ca23e: cmp r6,#0x8000
0ca242  jmpr cc_ULE,0x0ca250
0ca244  mov r4,#0x8000
0ca248  mov 0xd124,r4
0ca24c  bset 0xfd52.0x6
0ca24e  jmpr cc_UC,0x0ca258
0ca250  LAB_0ca250: mov r4,r6
0ca252  neg r4
0ca254  mov 0xd124,r4
0ca258  LAB_0ca258: jnb 0xfdf6.0xc,0x0ca2ba
0ca25c  movb RL4,[r0+#0x4]
0ca260  movbz r4,RL4
0ca262  shl r4,#0x1
0ca264  mov r5,[r4+#0xc348]
0ca268  mov r10,r5
0ca26a  mov r11,r10
0ca26c  ashr r11,#0xf
0ca26e  mov r4,0xd168
0ca272  mov r5,r4
0ca274  ashr r5,#0xf
0ca276  mov r2,0x19be
0ca27a  mov r3,#0x0
0ca27c  add r4,r2
0ca27e  addc r5,r3
0ca280  add r4,r10
0ca282  addc r5,r11
0ca284  mov [r0],r4
0ca286  mov [r0+#0x2],r5
0ca28a  sub r4,#0x7fff
0ca28e  subc r5,#0x0
0ca290  jmpr cc_SLE,0x0ca29a
0ca292  jmpr cc_UC,0x0ca294
0ca294  LAB_0ca294: mov r4,#0x7fff
0ca298  jmpr cc_UC,0x0ca2b4
0ca29a  LAB_0ca29a: mov r4,[r0]
0ca29c  mov r5,[r0+#0x2]
0ca2a0  sub r4,#0x8000
0ca2a4  subc r5,#0xffff
0ca2a8  jmpr cc_SGE,0x0ca2b2
0ca2aa  jmpr cc_UC,0x0ca2ac
0ca2ac  LAB_0ca2ac: mov r4,#0x8000
0ca2b0  jmpr cc_UC,0x0ca2b4
0ca2b2  LAB_0ca2b2: mov r4,[r0]
0ca2b4  LAB_0ca2b4: mov 0xd120,r4
0ca2b8  jmpr cc_UC,0x0ca300
0ca2ba  LAB_0ca2ba: mov r4,0xd168
0ca2be  mov r5,r4
0ca2c0  ashr r5,#0xf
0ca2c2  mov r10,0x19be
0ca2c6  mov r11,#0x0
0ca2c8  add r4,r10
0ca2ca  addc r5,r11
0ca2cc  mov [r0],r4
0ca2ce  mov [r0+#0x2],r5
0ca2d2  sub r4,#0x7fff
0ca2d6  subc r5,#0x0
0ca2d8  jmpr cc_SLE,0x0ca2e2
0ca2da  jmpr cc_UC,0x0ca2dc
0ca2dc  LAB_0ca2dc: mov r4,#0x7fff
0ca2e0  jmpr cc_UC,0x0ca2fc
0ca2e2  LAB_0ca2e2: mov r4,[r0]
0ca2e4  mov r5,[r0+#0x2]
0ca2e8  sub r4,#0x8000
0ca2ec  subc r5,#0xffff
0ca2f0  jmpr cc_SGE,0x0ca2fa
0ca2f2  jmpr cc_UC,0x0ca2f4
0ca2f4  LAB_0ca2f4: mov r4,#0x8000
0ca2f8  jmpr cc_UC,0x0ca2fc
0ca2fa  LAB_0ca2fa: mov r4,[r0]
0ca2fc  LAB_0ca2fc: mov 0xd120,r4
0ca300  LAB_0ca300: mov r4,0xd120
0ca304  cmp r4,#0x0
0ca306  jmpr cc_SGE,0x0ca312
0ca308  bset r9.0x0
0ca30a  neg r4
0ca30c  mov [r0+#0x8],r4
0ca310  jmpr cc_UC,0x0ca31c
0ca312  LAB_0ca312: bclr r9.0x0
0ca314  mov r4,0xd120
0ca318  mov [r0+#0x8],r4
0ca31c  LAB_0ca31c: mov r4,0xd176
0ca320  mov r5,#0x0
0ca322  mov r2,0xd16a
0ca326  mov r1,#0x3
0ca328  mulu r2,r1
0ca32a  mov r3,0xfe0c
0ca32e  mov r2,0xfe0e
0ca332  add r4,r2
0ca334  addc r5,r3
0ca336  mov r10,0xd16c
0ca33a  mov r11,#0x0
0ca33c  add r10,r10
0ca33e  addc r11,r11
0ca340  add r4,r10
0ca342  addc r5,r11
0ca344  mov r10,0xd16e
0ca348  mov r11,#0x0
0ca34a  add r10,r10
0ca34c  addc r11,r11
0ca34e  sub r4,r10
0ca350  subc r5,r11
0ca352  mov r2,0xd170
0ca356  mulu r2,r1
0ca358  mov r3,0xfe0c
0ca35c  mov r2,0xfe0e
0ca360  sub r4,r2
0ca362  subc r5,r3
0ca364  mov r10,0xd172
0ca368  mov r11,#0x0
0ca36a  sub r4,r10
0ca36c  subc r5,r11
0ca36e  mov [r0],r4
0ca370  mov [r0+#0x2],r5
0ca374  sub r4,#0x0
0ca376  subc r5,#0x0
0ca378  jmpr cc_SGE,0x0ca3ae
0ca37a  bset 0xfd52.0xb
0ca37c  mov r4,[r0]
0ca37e  mov r5,[r0+#0x2]
0ca382  sub r4,#0x0
0ca384  subc r5,#0x8000
0ca388  jmpr cc_NE,0x0ca39a
0ca38a  mov r4,#0xffff
0ca38e  mov r5,#0x7fff
0ca392  mov [r0],r4
0ca394  mov [r0+#0x2],r5
0ca398  jmpr cc_UC,0x0ca3b0
0ca39a  LAB_0ca39a: mov r4,[r0]
0ca39c  mov r5,[r0+#0x2]
0ca3a0  neg r4
0ca3a2  addc r5,#0x0
0ca3a4  neg r5
0ca3a6  mov [r0],r4
0ca3a8  mov [r0+#0x2],r5
0ca3ac  jmpr cc_UC,0x0ca3b0
0ca3ae  LAB_0ca3ae: bclr 0xfd52.0xb
0ca3b0  LAB_0ca3b0: mov r4,[r0]
0ca3b2  mov r5,[r0+#0x2]
0ca3b6  sub r4,#0xffff
0ca3ba  subc r5,#0x0
0ca3bc  jmpr cc_SGT,0x0ca3c2
0ca3be  mov r6,[r0]
0ca3c0  jmpr cc_UC,0x0ca3c8
0ca3c2  LAB_0ca3c2: mov r6,#0xffff
0ca3c6  bset 0xfd52.0x6
0ca3c8  LAB_0ca3c8: mov r7,0xd108
0ca3cc  mulu r7,r6
0ca3ce  mov r8,0xfe0c
0ca3d2  mov r7,0xfe0e
0ca3d6  mov r4,r7
0ca3d8  mov r5,r8
0ca3da  movb RL4,RH4
0ca3dc  movb RH4,RL5
0ca3de  shr r5,#0x8
0ca3e0  and r4,#0x1
0ca3e2  and r5,#0x0
0ca3e4  mov r10,r7
0ca3e6  mov r11,r8
0ca3e8  mov r2,r11
0ca3ea  shr r10,#0x9
0ca3ec  shr r11,#0x9
0ca3ee  shl r2,#0x7
0ca3f0  or r10,r2
0ca3f2  add r4,r10
0ca3f4  addc r5,r11
0ca3f6  mov r7,r4
0ca3f8  mov r8,r5
0ca3fa  cmp r8,#0x0
0ca3fc  jmpr cc_NE,0x0ca402
0ca3fe  cmp r7,#0xffff
0ca402  LAB_0ca402: jmpr cc_UGT,0x0ca408
0ca404  mov r6,r7
0ca406  jmpr cc_UC,0x0ca40e
0ca408  LAB_0ca408: mov r6,#0xffff
0ca40c  bset 0xfd52.0x6
0ca40e  LAB_0ca40e: bcmp 0xfd52.0xb,r9.0x0
0ca412  jnb 0xff10.0x0,0x0ca440
0ca416  mov r4,[r0+#0x8]
0ca41a  cmp r4,r6
0ca41c  jmpr cc_ULE,0x0ca430
0ca41e  mov r12,r4
0ca420  mov r13,r6
0ca422  calls 0x09909e
0ca426  mov 0xd11e,r4
0ca42a  bmov 0xfd52.0xb,r9.0x0
0ca42e  jmpr cc_UC,0x0ca456
0ca430  LAB_0ca430: mov r12,r6
0ca432  mov r13,[r0+#0x8]
0ca436  calls 0x09909e
0ca43a  mov 0xd11e,r4
0ca43e  jmpr cc_UC,0x0ca456
0ca440  LAB_0ca440: mov r4,[r0+#0x8]
0ca444  add r6,r4
0ca446  jnb 0xff10.0x1,0x0ca452
0ca44a  mov 0xd11e,0xff1e
0ca44e  bset 0xfd52.0x6
0ca450  jmpr cc_UC,0x0ca456
0ca452  LAB_0ca452: mov 0xd11e,r6
0ca456  LAB_0ca456: mov r7,0xd11e
0ca45a  mov r4,0xd108
0ca45e  mulu r7,r4
0ca460  mov r8,0xfe0c
0ca464  mov r7,0xfe0e
0ca468  mov r4,r7
0ca46a  mov r5,r8
0ca46c  mov r2,r5
0ca46e  shr r4,#0xa
0ca470  shr r5,#0xa
0ca472  shl r2,#0x6
0ca474  or r4,r2
0ca476  and r4,#0x1
0ca478  and r5,#0x0
0ca47a  mov r10,r7
0ca47c  mov r11,r8
0ca47e  mov r2,r11
0ca480  shr r10,#0xb
0ca482  shr r11,#0xb
0ca484  shl r2,#0x5
0ca486  or r10,r2
0ca488  add r4,r10
0ca48a  addc r5,r11
0ca48c  mov r7,r4
0ca48e  mov r8,r5
0ca490  cmp r8,#0x0
0ca492  jmpr cc_NE,0x0ca498
0ca494  cmp r7,#0xffff
0ca498  LAB_0ca498: jmpr cc_UGT,0x0ca49e
0ca49a  mov r6,r7
0ca49c  jmpr cc_UC,0x0ca4a4
0ca49e  LAB_0ca49e: mov r6,#0xffff
0ca4a2  bset 0xfd52.0x6
0ca4a4  LAB_0ca4a4: mov r7,0xd108
0ca4a8  mulu r7,r6
0ca4aa  mov r8,0xfe0c
0ca4ae  mov r7,0xfe0e
0ca4b2  mov r4,r7
0ca4b4  mov r5,r8
0ca4b6  mov r2,r5
0ca4b8  shr r4,#0xa
0ca4ba  shr r5,#0xa
0ca4bc  shl r2,#0x6
0ca4be  or r4,r2
0ca4c0  and r4,#0x1
0ca4c2  and r5,#0x0
0ca4c4  mov r10,r7
0ca4c6  mov r11,r8
0ca4c8  mov r2,r11
0ca4ca  shr r10,#0xb
0ca4cc  shr r11,#0xb
0ca4ce  shl r2,#0x5
0ca4d0  or r10,r2
0ca4d2  add r4,r10
0ca4d4  addc r5,r11
0ca4d6  mov r7,r4
0ca4d8  mov r8,r5
0ca4da  cmp r8,#0x0
0ca4dc  jmpr cc_NE,0x0ca4e2
0ca4de  cmp r7,#0xffff
0ca4e2  LAB_0ca4e2: jmpr cc_UGT,0x0ca4e8
0ca4e4  mov r6,r7
0ca4e6  jmpr cc_UC,0x0ca4ee
0ca4e8  LAB_0ca4e8: mov r6,#0xffff
0ca4ec  bset 0xfd52.0x6
0ca4ee  LAB_0ca4ee: mov r7,0x1a08
0ca4f2  mulu r7,r6
0ca4f4  mov r8,0xfe0c
0ca4f8  mov r7,0xfe0e
0ca4fc  mov r4,r7
0ca4fe  mov r5,r8
0ca500  mov r2,r5
0ca502  shr r4,#0xf
0ca504  shr r5,#0xf
0ca506  shl r2,#0x1
0ca508  or r4,r2
0ca50a  mov r6,r4
0ca50c  and r6,#0x1
0ca50e  mov r4,r7
0ca510  mov r5,r8
0ca512  mov r4,r5
0ca514  mov r5,0xff1c
0ca518  add r6,r4
0ca51a  jb 0xfd52.0xb,0x0ca538
0ca51e  cmp r6,#0x7fff
0ca522  jmpr cc_ULE,0x0ca530
0ca524  mov r4,#0x7fff
0ca528  mov 0xd122,r4
0ca52c  bset 0xfd52.0x6
0ca52e  jmpr cc_UC,0x0ca552
0ca530  LAB_0ca530: mov r4,r6
0ca532  mov 0xd122,r4
0ca536  jmpr cc_UC,0x0ca552
0ca538  LAB_0ca538: cmp r6,#0x8000
0ca53c  jmpr cc_ULE,0x0ca54a
0ca53e  mov r4,#0x8000
0ca542  mov 0xd122,r4
0ca546  bset 0xfd52.0x6
0ca548  jmpr cc_UC,0x0ca552
0ca54a  LAB_0ca54a: mov r4,r6
0ca54c  neg r4
0ca54e  mov 0xd122,r4
0ca552  LAB_0ca552: mov r12,0xd110
0ca556  mov r13,0xd118
0ca55a  calls 0x099070
0ca55e  mov r6,r4
0ca560  mov r12,0xd108
0ca564  mov r13,r6
0ca566  mov r14,#0x4
0ca568  calls 0x098cda
0ca56c  mov 0xd126,r4
0ca570  mov r7,r4
0ca572  mov r5,0xd108
0ca576  mulu r7,r5
0ca578  mov r8,0xfe0c
0ca57c  mov r7,0xfe0e
0ca580  mov r4,r7
0ca582  mov r5,r8
0ca584  mov r2,r5
0ca586  shr r4,#0xa
0ca588  shr r5,#0xa
0ca58a  shl r2,#0x6
0ca58c  or r4,r2
0ca58e  and r4,#0x1
0ca590  and r5,#0x0
0ca592  mov r10,r7
0ca594  mov r11,r8
0ca596  mov r2,r11
0ca598  shr r10,#0xb
0ca59a  shr r11,#0xb
0ca59c  shl r2,#0x5
0ca59e  or r10,r2
0ca5a0  add r4,r10
0ca5a2  addc r5,r11
0ca5a4  mov r7,r4
0ca5a6  mov r8,r5
0ca5a8  cmp r8,#0x0
0ca5aa  jmpr cc_NE,0x0ca5b0
0ca5ac  cmp r7,#0xffff
0ca5b0  LAB_0ca5b0: jmpr cc_UGT,0x0ca5b6
0ca5b2  mov r6,r7
0ca5b4  jmpr cc_UC,0x0ca5ba
0ca5b6  LAB_0ca5b6: mov r6,#0xffff
0ca5ba  LAB_0ca5ba: mov r7,0xd108
0ca5be  mulu r7,r6
0ca5c0  mov r8,0xfe0c
0ca5c4  mov r7,0xfe0e
0ca5c8  mov r4,r7
0ca5ca  mov r5,r8
0ca5cc  mov r2,r5
0ca5ce  shr r4,#0xa
0ca5d0  shr r5,#0xa
0ca5d2  shl r2,#0x6
0ca5d4  or r4,r2
0ca5d6  and r4,#0x1
0ca5d8  and r5,#0x0
0ca5da  mov r10,r7
0ca5dc  mov r11,r8
0ca5de  mov r2,r11
0ca5e0  shr r10,#0xb
0ca5e2  shr r11,#0xb
0ca5e4  shl r2,#0x5
0ca5e6  or r10,r2
0ca5e8  add r4,r10
0ca5ea  addc r5,r11
0ca5ec  mov r7,r4
0ca5ee  mov r8,r5
0ca5f0  cmp r8,#0x0
0ca5f2  jmpr cc_NE,0x0ca5f8
0ca5f4  cmp r7,#0xffff
0ca5f8  LAB_0ca5f8: jmpr cc_UGT,0x0ca5fe
0ca5fa  mov r6,r7
0ca5fc  jmpr cc_UC,0x0ca602
0ca5fe  LAB_0ca5fe: mov r6,#0xffff
0ca602  LAB_0ca602: mov r4,0x1a08
0ca606  mov r7,r4
0ca608  movbz r5,0xe272
0ca60c  mulu r7,r5
0ca60e  mov r8,0xfe0c
0ca612  mov r7,0xfe0e
0ca616  movbz r5,0xe272
0ca61a  mov r2,#0x100
0ca61e  sub r2,r5
0ca620  mov [r0+#0x6],r2
0ca624  mov r5,0x1a0a
0ca628  mulu r5,r2
0ca62a  mov r5,0xfe0c
0ca62e  mov r4,0xfe0e
0ca632  add r4,r7
0ca634  addc r5,r8
0ca636  movb RL4,RH4
0ca638  movb RH4,RL5
0ca63a  shr r5,#0x8
0ca63c  mov [r0+#0x6],r4
0ca640  mov r7,r4
0ca642  mulu r7,r6
0ca644  mov r8,0xfe0c
0ca648  mov r7,0xfe0e
0ca64c  mov r4,r7
0ca64e  mov r5,r8
0ca650  mov r2,r5
0ca652  shr r4,#0xf
0ca654  shr r5,#0xf
0ca656  shl r2,#0x1
0ca658  or r4,r2
0ca65a  and r4,#0x1
0ca65c  mov r10,r7
0ca65e  mov r11,r8
0ca660  mov r10,r11
0ca662  mov r11,0xff1c
0ca666  add r4,r10
0ca668  mov 0xd10e,r4
0ca66c  movbz r5,0xe272
0ca670  mov r6,#0x100
0ca674  sub r6,r5
0ca676  mov r5,0xd122
0ca67a  movbz r2,0xe272
0ca67e  mul r5,r2
0ca680  mov r5,0xfe0c
0ca684  mov r4,0xfe0e
0ca688  movb RL4,RH4
0ca68a  movb RH4,RL5
0ca68c  ashr r5,#0x8
0ca68e  mov [r0],r4
0ca690  mov [r0+#0x2],r5
0ca694  mov r2,0xd124
0ca698  mul r2,r6
0ca69a  mov r3,0xfe0c
0ca69e  mov r2,0xfe0e
0ca6a2  movb RL2,RH2
0ca6a4  movb RH2,RL3
0ca6a6  ashr r3,#0x8
0ca6a8  add r4,r2
0ca6aa  addc r5,r3
0ca6ac  mov [r0],r4
0ca6ae  mov [r0+#0x2],r5
0ca6b2  mov r4,0xd17c
0ca6b6  mov r5,r4
0ca6b8  ashr r5,#0xf
0ca6ba  mov r10,[r0]
0ca6bc  mov r11,[r0+#0x2]
0ca6c0  add r10,r4
0ca6c2  addc r11,r5
0ca6c4  mov [r0],r10
0ca6c6  mov [r0+#0x2],r11
0ca6ca  sub r10,#0x8000
0ca6ce  subc r11,#0xffff
0ca6d2  jmpr cc_SGE,0x0ca6de
0ca6d4  mov r5,#0x8000
0ca6d8  mov 0xd10c,r5
0ca6dc  jmpr cc_UC,0x0ca6fc
0ca6de  LAB_0ca6de: mov r4,[r0]
0ca6e0  mov r5,[r0+#0x2]
0ca6e4  sub r4,#0x7fff
0ca6e8  subc r5,#0x0
0ca6ea  jmpr cc_SLE,0x0ca6f6
0ca6ec  mov r4,#0x7fff
0ca6f0  mov 0xd10c,r4
0ca6f4  jmpr cc_UC,0x0ca6fc
0ca6f6  LAB_0ca6f6: mov r4,[r0]
0ca6f8  mov 0xd10c,r4
0ca6fc  LAB_0ca6fc: jnb 0xfd56.0x8,0x0ca730
0ca700  jmpr cc_UC,0x0ca702
0ca702  LAB_0ca702: jb 0xfd52.0x6,0x0ca730
0ca706  jmpr cc_UC,0x0ca708
0ca708  LAB_0ca708: mov r4,0xd108
0ca70c  cmp r4,0x1cfc
0ca710  jmpr cc_UGT,0x0ca714
0ca712  jmpr cc_UC,0x0ca730
0ca714  LAB_0ca714: mov r4,0xd108
0ca718  cmp r4,0x1ce6
0ca71c  jmpr cc_C,0x0ca720
0ca71e  jmpr cc_UC,0x0ca730
0ca720  LAB_0ca720: jb 0xfd56.0xa,0x0ca726
0ca724  jmpr cc_UC,0x0ca730
0ca726  LAB_0ca726: jnb 0xfd5c.0xe,0x0ca72c
0ca72a  jmpr cc_UC,0x0ca730
0ca72c  LAB_0ca72c: bset 0xff10.0x6
0ca72e  jmpr cc_UC,0x0ca732
0ca730  LAB_0ca730: bclr 0xff10.0x6
0ca732  LAB_0ca732: bmov 0xfd52.0x7,0xff10.0x6
0ca736  movb RL4,0xe275
0ca73a  cmpb RL4,#0x1
0ca73c  jmpr cc_EQ,0x0ca748
0ca73e  cmpb RL4,#0x2
0ca740  jmpr cc_EQ,0x0ca760
0ca742  cmpb RL4,#0x3
0ca744  jmpr cc_EQ,0x0ca790
0ca746  jmpr cc_UC,0x0ca7c0
0ca748  LAB_0ca748: jnb 0xfd52.0x7,0x0ca7ea
0ca74c  jnb 0xfdf6.0xc,0x0ca758
0ca750  movb RL4,#0x3
0ca752  movb 0xe275,RL4
0ca756  jmpr cc_UC,0x0ca7ea
0ca758  LAB_0ca758: movb RL4,#0x2
0ca75a  movb 0xe275,RL4
0ca75e  jmpr cc_UC,0x0ca7ea
0ca760  LAB_0ca760: jb 0xfd52.0x7,0x0ca7ea
0ca764  movb RL4,#0x1
0ca766  movb 0xe275,RL4
0ca76a  movb RL5,#0x0
0ca76c  movb [r0+#0x5],RL5
0ca770  LAB_0ca770: mov r4,#0x0
0ca772  movb RL5,[r0+#0x5]
0ca776  movbz r1,RL5
0ca778  shl r1,#0x1
0ca77a  mov [r1+#0xd138],r4
0ca77e  mov [r1+#0xd13c],r4
0ca782  addb RL5,#0x1
0ca784  movb [r0+#0x5],RL5
0ca788  movbz r4,RL5
0ca78a  cmp r4,#0x1
0ca78c  jmpr cc_SLE,0x0ca770
0ca78e  jmpr cc_UC,0x0ca7ea
0ca790  LAB_0ca790: jb 0xfd52.0x7,0x0ca7ea
0ca794  movb RL4,#0x1
0ca796  movb 0xe275,RL4
0ca79a  movb RL5,#0x0
0ca79c  movb [r0+#0x5],RL5
0ca7a0  LAB_0ca7a0: mov r4,#0x0
0ca7a2  movb RL5,[r0+#0x5]
0ca7a6  movbz r1,RL5
0ca7a8  shl r1,#0x1
0ca7aa  mov [r1+#0xd138],r4
0ca7ae  mov [r1+#0xd13c],r4
0ca7b2  addb RL5,#0x1
0ca7b4  movb [r0+#0x5],RL5
0ca7b8  movbz r4,RL5
0ca7ba  cmp r4,#0x1
0ca7bc  jmpr cc_SLE,0x0ca7a0
0ca7be  jmpr cc_UC,0x0ca7ea
0ca7c0  LAB_0ca7c0: movb RL4,#0x1
0ca7c2  movb 0xe275,RL4
0ca7c6  movb RL5,#0x0
0ca7c8  movb [r0+#0x5],RL5
0ca7cc  LAB_0ca7cc: mov r4,#0x0
0ca7ce  movb RL5,[r0+#0x5]
0ca7d2  movbz r1,RL5
0ca7d4  shl r1,#0x1
0ca7d6  mov [r1+#0xd138],r4
0ca7da  mov [r1+#0xd13c],r4
0ca7de  addb RL5,#0x1
0ca7e0  movb [r0+#0x5],RL5
0ca7e4  movbz r4,RL5
0ca7e6  cmp r4,#0x1
0ca7e8  jmpr cc_SLE,0x0ca7cc
0ca7ea  LAB_0ca7ea: movb RL4,0xe275
0ca7ee  cmpb RL4,#0x2
0ca7f0  jmpr cc_EQ,0x0ca7fc
0ca7f2  cmpb RL4,#0x3
0ca7f4  jmpa cc_EQ,0x0cab88
0ca7f8  jmpa cc_UC,0x0cae48
0ca7fc  LAB_0ca7fc: mov r12,0xd110
0ca800  mov r13,0xd110
0ca804  mov r14,#0xc
0ca806  calls 0x098cda
0ca80a  mov r6,r4
0ca80c  mov r4,0xd05c
0ca810  mulu r4,r6
0ca812  mov r5,0xfe0c
0ca816  mov r4,0xfe0e
0ca81a  mov r4,r5
0ca81c  mov r5,0xff1c
0ca820  mov r6,r4
0ca822  movbz r5,0x1bc7
0ca826  mulu r5,r6
0ca828  mov r5,0xfe0c
0ca82c  mov r4,0xfe0e
0ca830  movb RL4,RH4
0ca832  movb RH4,RL5
0ca834  shr r5,#0x8
0ca836  mov r6,r4
0ca838  mov r7,#0x90e8
0ca83c  mulu r7,r6
0ca83e  mov r8,0xfe0c
0ca842  mov r7,0xfe0e
0ca846  mov r4,r8
0ca848  shr r7,#0x8
0ca84a  shr r8,#0x8
0ca84c  shl r4,#0x8
0ca84e  or r7,r4
0ca850  mov r4,r8
0ca852  shr r7,#0x5
0ca854  shr r8,#0x5
0ca856  shl r4,#0xb
0ca858  or r7,r4
0ca85a  jb 0xfd52.0xa,0x0ca87e
0ca85e  mov r4,0xd11c
0ca862  mov r5,#0x0
0ca864  mov r12,r7
0ca866  mov r13,r8
0ca868  sub r12,r4
0ca86a  subc r13,r5
0ca86c  calls 0x098f22
0ca870  movb RL5,[r0+#0x4]
0ca874  movbz r5,RL5
0ca876  shl r5,#0x1
0ca878  mov [r5+#0xd138],r4
0ca87c  jmpr cc_UC,0x0ca8b2
0ca87e  LAB_0ca87e: mov r4,0xd11c
0ca882  mov r5,#0x0
0ca884  add r7,r4
0ca886  addc r8,r5
0ca888  cmp r8,#0x0
0ca88a  jmpr cc_NE,0x0ca890
0ca88c  cmp r7,#0x7fff
0ca890  LAB_0ca890: jmpr cc_ULE,0x0ca8a4
0ca892  mov r2,#0x7fff
0ca896  movb RL4,[r0+#0x4]
0ca89a  movbz r4,RL4
0ca89c  shl r4,#0x1
0ca89e  mov [r4+#0xd138],r2
0ca8a2  jmpr cc_UC,0x0ca8b2
0ca8a4  LAB_0ca8a4: mov r4,r7
0ca8a6  movb RL5,[r0+#0x4]
0ca8aa  movbz r5,RL5
0ca8ac  shl r5,#0x1
0ca8ae  mov [r5+#0xd138],r4
0ca8b2  LAB_0ca8b2: mov r4,#0xc34c
0ca8b6  movb RL5,[r0+#0x4]
0ca8ba  movbz r5,RL5
0ca8bc  shl r5,#0x1
0ca8be  add r4,r5
0ca8c0  mov [r0+#0xe],r4
0ca8c4  mov r5,[r4]
0ca8c6  movbz r2,0x1d36
0ca8ca  cmp r5,r2
0ca8cc  jmpr cc_NC,0x0ca958
0ca8ce  movb RL4,0x1d36
0ca8d2  cmpb RL4,#0x0
0ca8d4  jmpr cc_EQ,0x0ca902
0ca8d6  movb RL5,[r0+#0x4]
0ca8da  movbz r4,RL5
0ca8dc  shl r4,#0x1
0ca8de  mov r5,[r4+#0xd138]
0ca8e2  mov r10,r5
0ca8e4  mov r4,r10
0ca8e6  mov r5,r4
0ca8e8  ashr r5,#0xf
0ca8ea  mov r5,r4
0ca8ec  mov r4,0xff1c
0ca8f0  movbz r10,0x1d36
0ca8f4  mov r11,#0x0
0ca8f6  calls 0x0df60a
0ca8fa  mov [r0],r4
0ca8fc  mov [r0+#0x2],r5
0ca900  jmpr cc_UC,0x0ca92e
0ca902  LAB_0ca902: movb RL4,[r0+#0x4]
0ca906  movbz r4,RL4
0ca908  shl r4,#0x1
0ca90a  mov r5,[r4+#0xd138]
0ca90e  cmp r5,#0x0
0ca910  jmpr cc_SGE,0x0ca920
0ca912  mov r4,#0x0
0ca914  mov r5,#0x8000
0ca918  mov [r0],r4
0ca91a  mov [r0+#0x2],r5
0ca91e  jmpr cc_UC,0x0ca92e
0ca920  LAB_0ca920: mov r4,#0xffff
0ca924  mov r5,#0x7fff
0ca928  mov [r0],r4
0ca92a  mov [r0+#0x2],r5
0ca92e  LAB_0ca92e: mov r4,#0xd128
0ca932  movb RL5,[r0+#0x4]
0ca936  movbz r5,RL5
0ca938  shl r5,#0x2
0ca93a  add r4,r5
0ca93c  mov [r0+#0x10],r4
0ca940  mov r12,[r4+]
0ca942  mov r13,[r4]
0ca944  mov r14,[r0]
0ca946  mov r15,[r0+#0x2]
0ca94a  calls 0x098480
0ca94e  mov r2,[r0+#0x10]
0ca952  mov [r2+#0x2],r5
0ca956  mov [r2],r4
0ca958  LAB_0ca958: mov r12,0xd110
0ca95c  mov r13,0xd110
0ca960  mov r14,#0xc
0ca962  calls 0x098cda
0ca966  mov r6,r4
0ca968  mov r4,0xd05c
0ca96c  mulu r4,r6
0ca96e  mov r5,0xfe0c
0ca972  mov r4,0xfe0e
0ca976  mov r4,r5
0ca978  mov r5,0xff1c
0ca97c  mov r6,r4
0ca97e  movbz r5,0x1bc6
0ca982  mulu r5,r6
0ca984  mov r5,0xfe0c
0ca988  mov r4,0xfe0e
0ca98c  movb RL4,RH4
0ca98e  movb RH4,RL5
0ca990  shr r5,#0x8
0ca992  mov r6,r4
0ca994  mov r7,#0x90e8
0ca998  mulu r7,r6
0ca99a  mov r8,0xfe0c
0ca99e  mov r7,0xfe0e
0ca9a2  mov r4,r8
0ca9a4  shr r7,#0x8
0ca9a6  shr r8,#0x8
0ca9a8  shl r4,#0x8
0ca9aa  or r7,r4
0ca9ac  mov r4,r8
0ca9ae  shr r7,#0x5
0ca9b0  shr r8,#0x5
0ca9b2  shl r4,#0xb
0ca9b4  or r7,r4
0ca9b6  jb 0xfd52.0xb,0x0ca9da
0ca9ba  mov r4,0xd11e
0ca9be  mov r5,#0x0
0ca9c0  mov r12,r7
0ca9c2  mov r13,r8
0ca9c4  sub r12,r4
0ca9c6  subc r13,r5
0ca9c8  calls 0x098f22
0ca9cc  movb RL5,[r0+#0x4]
0ca9d0  movbz r5,RL5
0ca9d2  shl r5,#0x1
0ca9d4  mov [r5+#0xd13c],r4
0ca9d8  jmpr cc_UC,0x0caa0e
0ca9da  LAB_0ca9da: mov r4,0xd11e
0ca9de  mov r5,#0x0
0ca9e0  add r7,r4
0ca9e2  addc r8,r5
0ca9e4  cmp r8,#0x0
0ca9e6  jmpr cc_NE,0x0ca9ec
0ca9e8  cmp r7,#0x7fff
0ca9ec  LAB_0ca9ec: jmpr cc_ULE,0x0caa00
0ca9ee  mov r2,#0x7fff
0ca9f2  movb RL4,[r0+#0x4]
0ca9f6  movbz r4,RL4
0ca9f8  shl r4,#0x1
0ca9fa  mov [r4+#0xd13c],r2
0ca9fe  jmpr cc_UC,0x0caa0e
0caa00  LAB_0caa00: mov r4,r7
0caa02  movb RL5,[r0+#0x4]
0caa06  movbz r5,RL5
0caa08  shl r5,#0x1
0caa0a  mov [r5+#0xd13c],r4
0caa0e  LAB_0caa0e: mov r4,[r0+#0xe]
0caa12  mov r5,[r4]
0caa14  movbz r2,0x1d36
0caa18  cmp r5,r2
0caa1a  jmpr cc_NC,0x0caaa6
0caa1c  movb RL4,0x1d36
0caa20  cmpb RL4,#0x0
0caa22  jmpr cc_EQ,0x0caa50
0caa24  movb RL5,[r0+#0x4]
0caa28  movbz r4,RL5
0caa2a  shl r4,#0x1
0caa2c  mov r5,[r4+#0xd13c]
0caa30  mov r10,r5
0caa32  mov r4,r10
0caa34  mov r5,r4
0caa36  ashr r5,#0xf
0caa38  mov r5,r4
0caa3a  mov r4,0xff1c
0caa3e  movbz r10,0x1d36
0caa42  mov r11,#0x0
0caa44  calls 0x0df60a
0caa48  mov [r0],r4
0caa4a  mov [r0+#0x2],r5
0caa4e  jmpr cc_UC,0x0caa7c
0caa50  LAB_0caa50: movb RL4,[r0+#0x4]
0caa54  movbz r4,RL4
0caa56  shl r4,#0x1
0caa58  mov r5,[r4+#0xd13c]
0caa5c  cmp r5,#0x0
0caa5e  jmpr cc_SGE,0x0caa6e
0caa60  mov r4,#0x0
0caa62  mov r5,#0x8000
0caa66  mov [r0],r4
0caa68  mov [r0+#0x2],r5
0caa6c  jmpr cc_UC,0x0caa7c
0caa6e  LAB_0caa6e: mov r4,#0xffff
0caa72  mov r5,#0x7fff
0caa76  mov [r0],r4
0caa78  mov [r0+#0x2],r5
0caa7c  LAB_0caa7c: mov r4,#0xd130
0caa80  movb RL5,[r0+#0x4]
0caa84  movbz r5,RL5
0caa86  shl r5,#0x2
0caa88  add r4,r5
0caa8a  mov [r0+#0x10],r4
0caa8e  mov r12,[r4+]
0caa90  mov r13,[r4]
0caa92  mov r14,[r0]
0caa94  mov r15,[r0+#0x2]
0caa98  calls 0x098480
0caa9c  mov r2,[r0+#0x10]
0caaa0  mov [r2+#0x2],r5
0caaa4  mov [r2],r4
0caaa6  LAB_0caaa6: mov r4,[r0+#0xe]
0caaaa  mov r5,[r4]
0caaac  cmp r5,#0xffff
0caab0  jmpr cc_NC,0x0caab8
0caab2  mov r5,[r4]
0caab4  add r5,#0x1
0caab6  mov [r4],r5
0caab8  LAB_0caab8: movb RL4,[r0+#0x4]
0caabc  movbz r1,RL4
0caabe  shl r1,#0x2
0caac0  mov r4,[r1+#0xd128]
0caac4  mov r5,[r1+#0xd12a]
0caac8  mov r4,r5
0caaca  ashr r5,#0xf
0caacc  movb RL5,[r0+#0x4]
0caad0  movbz r5,RL5
0caad2  shl r5,#0x1
0caad4  mov [r5+#0xc344],r4
0caad8  mov r4,[r1+#0xd130]
0caadc  mov r5,[r1+#0xd132]
0caae0  mov r4,r5
0caae2  ashr r5,#0xf
0caae4  movb RL5,[r0+#0x4]
0caae8  movbz r5,RL5
0caaea  shl r5,#0x1
0caaec  mov [r5+#0xc348],r4
0caaf0  movbz r4,0x1d36
0caaf4  cmp r4,0xc34c
0caaf8  jmpa cc_UGT,0x0cae48
0caafc  movbz r4,0x1d36
0cab00  cmp r4,0xc34e
0cab04  jmpa cc_UGT,0x0cae48
0cab08  bset 0xfdf6.0xc
0cab0a  movb RL4,#0x3
0cab0c  movb 0xe275,RL4
0cab10  bset 0xfdf6.0xb
0cab12  movb RL5,#0x0
0cab14  movb [r0+#0x5],RL5
0cab18  LAB_0cab18: jnb 0xfdf6.0xb,0x0cab6e
0cab1c  jmpr cc_UC,0x0cab1e
0cab1e  LAB_0cab1e: mov r1,#0xc344
0cab22  movb RL4,[r0+#0x5]
0cab26  movbz r4,RL4
0cab28  shl r4,#0x1
0cab2a  add r1,r4
0cab2c  mov r4,[r1]
0cab2e  cmp r4,#0x0
0cab30  jmpr cc_SGE,0x0cab3a
0cab32  jmpr cc_UC,0x0cab34
0cab34  LAB_0cab34: mov r4,[r1]
0cab36  neg r4
0cab38  jmpr cc_UC,0x0cab3c
0cab3a  LAB_0cab3a: mov r4,[r1]
0cab3c  LAB_0cab3c: cmp r4,0x19c4
0cab40  jmpr cc_SLT,0x0cab44
0cab42  jmpr cc_UC,0x0cab6e
0cab44  LAB_0cab44: mov r1,#0xc348
0cab48  movb RL4,[r0+#0x5]
0cab4c  movbz r4,RL4
0cab4e  shl r4,#0x1
0cab50  add r1,r4
0cab52  mov r4,[r1]
0cab54  cmp r4,#0x0
0cab56  jmpr cc_SGE,0x0cab60
0cab58  jmpr cc_UC,0x0cab5a
0cab5a  LAB_0cab5a: mov r4,[r1]
0cab5c  neg r4
0cab5e  jmpr cc_UC,0x0cab62
0cab60  LAB_0cab60: mov r4,[r1]
0cab62  LAB_0cab62: cmp r4,0x19c2
0cab66  jmpr cc_SGE,0x0cab6e
0cab68  jmpr cc_UC,0x0cab6a
0cab6a  LAB_0cab6a: bset 0xff10.0x6
0cab6c  jmpr cc_UC,0x0cab70
0cab6e  LAB_0cab6e: bclr 0xff10.0x6
0cab70  LAB_0cab70: bmov 0xfdf6.0xb,0xff10.0x6
0cab74  movb RL4,[r0+#0x5]
0cab78  addb RL4,#0x1
0cab7a  movb [r0+#0x5],RL4
0cab7e  movbz r4,RL4
0cab80  cmp r4,#0x1
0cab82  jmpr cc_SLE,0x0cab18
0cab84  jmpa cc_UC,0x0cae48
0cab88  LAB_0cab88: mov r12,0xd110
0cab8c  mov r13,0xd110
0cab90  mov r14,#0xc
0cab92  calls 0x098cda
0cab96  mov r6,r4
0cab98  mov r4,0xd05c
0cab9c  mulu r4,r6
0cab9e  mov r5,0xfe0c
0caba2  mov r4,0xfe0e
0caba6  mov r4,r5
0caba8  mov r5,0xff1c
0cabac  mov r6,r4
0cabae  movbz r5,0x1bc7
0cabb2  mulu r5,r6
0cabb4  mov r5,0xfe0c
0cabb8  mov r4,0xfe0e
0cabbc  movb RL4,RH4
0cabbe  movb RH4,RL5
0cabc0  shr r5,#0x8
0cabc2  mov r6,r4
0cabc4  mov r7,#0x90e8
0cabc8  mulu r7,r6
0cabca  mov r8,0xfe0c
0cabce  mov r7,0xfe0e
0cabd2  mov r4,r8
0cabd4  shr r7,#0x8
0cabd6  shr r8,#0x8
0cabd8  shl r4,#0x8
0cabda  or r7,r4
0cabdc  mov r4,r8
0cabde  shr r7,#0x5
0cabe0  shr r8,#0x5
0cabe2  shl r4,#0xb
0cabe4  or r7,r4
0cabe6  jb 0xfd52.0xa,0x0cac0a
0cabea  mov r4,0xd11c
0cabee  mov r5,#0x0
0cabf0  mov r12,r7
0cabf2  mov r13,r8
0cabf4  sub r12,r4
0cabf6  subc r13,r5
0cabf8  calls 0x098f22
0cabfc  movb RL5,[r0+#0x4]
0cac00  movbz r5,RL5
0cac02  shl r5,#0x1
0cac04  mov [r5+#0xd138],r4
0cac08  jmpr cc_UC,0x0cac3e
0cac0a  LAB_0cac0a: mov r4,0xd11c
0cac0e  mov r5,#0x0
0cac10  add r7,r4
0cac12  addc r8,r5
0cac14  cmp r8,#0x0
0cac16  jmpr cc_NE,0x0cac1c
0cac18  cmp r7,#0x7fff
0cac1c  LAB_0cac1c: jmpr cc_ULE,0x0cac30
0cac1e  mov r2,#0x7fff
0cac22  movb RL4,[r0+#0x4]
0cac26  movbz r4,RL4
0cac28  shl r4,#0x1
0cac2a  mov [r4+#0xd138],r2
0cac2e  jmpr cc_UC,0x0cac3e
0cac30  LAB_0cac30: mov r4,r7
0cac32  movb RL5,[r0+#0x4]
0cac36  movbz r5,RL5
0cac38  shl r5,#0x1
0cac3a  mov [r5+#0xd138],r4
0cac3e  LAB_0cac3e: movb RL4,[r0+#0x4]
0cac42  movbz r4,RL4
0cac44  shl r4,#0x1
0cac46  mov r12,[r4+#0xd138]
0cac4a  movbz r13,0x19bc
0cac4e  shl r13,#0x8
0cac50  calls 0x098bfa
0cac54  mov [r0],r4
0cac56  mov [r0+#0x2],r5
0cac5a  mov r2,#0xd128
0cac5e  movb RL4,[r0+#0x4]
0cac62  movbz r4,RL4
0cac64  shl r4,#0x2
0cac66  add r2,r4
0cac68  mov [r0+#0xe],r2
0cac6c  mov r12,[r2+]
0cac6e  mov r13,[r2]
0cac70  mov r14,[r0]
0cac72  mov r15,[r0+#0x2]
0cac76  calls 0x098480
0cac7a  mov r2,[r0+#0xe]
0cac7e  mov [r2+#0x2],r5
0cac82  mov [r2],r4
0cac84  mov r4,[r0+#0xe]
0cac88  mov r10,[r4+]
0cac8a  mov r11,[r4]
0cac8c  mov r10,r11
0cac8e  ashr r11,#0xf
0cac90  movb RL4,[r0+#0x4]
0cac94  movbz r4,RL4
0cac96  shl r4,#0x1
0cac98  mov [r4+#0xc344],r10
0cac9c  mov r12,0xd110
0caca0  mov r13,0xd110
0caca4  mov r14,#0xc
0caca6  calls 0x098cda
0cacaa  mov r6,r4
0cacac  mov r4,0xd05c
0cacb0  mulu r4,r6
0cacb2  mov r5,0xfe0c
0cacb6  mov r4,0xfe0e
0cacba  mov r4,r5
0cacbc  mov r5,0xff1c
0cacc0  mov r6,r4
0cacc2  movbz r5,0x1bc6
0cacc6  mulu r5,r6
0cacc8  mov r5,0xfe0c
0caccc  mov r4,0xfe0e
0cacd0  movb RL4,RH4
0cacd2  movb RH4,RL5
0cacd4  shr r5,#0x8
0cacd6  mov r6,r4
0cacd8  mov r7,#0x90e8
0cacdc  mulu r7,r6
0cacde  mov r8,0xfe0c
0cace2  mov r7,0xfe0e
0cace6  mov r4,r8
0cace8  shr r7,#0x8
0cacea  shr r8,#0x8
0cacec  shl r4,#0x8
0cacee  or r7,r4
0cacf0  mov r4,r8
0cacf2  shr r7,#0x5
0cacf4  shr r8,#0x5
0cacf6  shl r4,#0xb
0cacf8  or r7,r4
0cacfa  jb 0xfd52.0xb,0x0cad1e
0cacfe  mov r4,0xd11e
0cad02  mov r5,#0x0
0cad04  mov r12,r7
0cad06  mov r13,r8
0cad08  sub r12,r4
0cad0a  subc r13,r5
0cad0c  calls 0x098f22
0cad10  movb RL5,[r0+#0x4]
0cad14  movbz r5,RL5
0cad16  shl r5,#0x1
0cad18  mov [r5+#0xd13c],r4
0cad1c  jmpr cc_UC,0x0cad52
0cad1e  LAB_0cad1e: mov r4,0xd11e
0cad22  mov r5,#0x0
0cad24  add r7,r4
0cad26  addc r8,r5
0cad28  cmp r8,#0x0
0cad2a  jmpr cc_NE,0x0cad30
0cad2c  cmp r7,#0x7fff
0cad30  LAB_0cad30: jmpr cc_ULE,0x0cad44
0cad32  mov r2,#0x7fff
0cad36  movb RL4,[r0+#0x4]
0cad3a  movbz r4,RL4
0cad3c  shl r4,#0x1
0cad3e  mov [r4+#0xd13c],r2
0cad42  jmpr cc_UC,0x0cad52
0cad44  LAB_0cad44: mov r4,r7
0cad46  movb RL5,[r0+#0x4]
0cad4a  movbz r5,RL5
0cad4c  shl r5,#0x1
0cad4e  mov [r5+#0xd13c],r4
0cad52  LAB_0cad52: movb RL4,[r0+#0x4]
0cad56  movbz r4,RL4
0cad58  shl r4,#0x1
0cad5a  mov r12,[r4+#0xd13c]
0cad5e  movbz r13,0x19bc
0cad62  shl r13,#0x8
0cad64  calls 0x098bfa
0cad68  mov [r0],r4
0cad6a  mov [r0+#0x2],r5
0cad6e  mov r2,#0xd130
0cad72  movb RL4,[r0+#0x4]
0cad76  movbz r4,RL4
0cad78  shl r4,#0x2
0cad7a  add r2,r4
0cad7c  mov [r0+#0xe],r2
0cad80  mov r12,[r2+]
0cad82  mov r13,[r2]
0cad84  mov r14,[r0]
0cad86  mov r15,[r0+#0x2]
0cad8a  calls 0x098480
0cad8e  mov r2,[r0+#0xe]
0cad92  mov [r2+#0x2],r5
0cad96  mov [r2],r4
0cad98  mov r4,[r0+#0xe]
0cad9c  mov r10,[r4+]
0cad9e  mov r11,[r4]
0cada0  mov r10,r11
0cada2  ashr r11,#0xf
0cada4  movb RL4,[r0+#0x4]
0cada8  movbz r4,RL4
0cadaa  shl r4,#0x1
0cadac  mov [r4+#0xc348],r10
0cadb0  mov r1,#0xc34c
0cadb4  movb RL4,[r0+#0x4]
0cadb8  movbz r4,RL4
0cadba  shl r4,#0x1
0cadbc  add r1,r4
0cadbe  mov r4,[r1]
0cadc0  cmp r4,#0xffff
0cadc4  jmpr cc_NC,0x0cadcc
0cadc6  mov r4,[r1]
0cadc8  add r4,#0x1
0cadca  mov [r1],r4
0cadcc  LAB_0cadcc: movb RL4,0x2261
0cadd0  cmpb RL4,#0x0
0cadd2  jmpr cc_EQ,0x0cadd6
0cadd4  bset 0xfdf6.0xb
0cadd6  LAB_0cadd6: movb RL4,#0x0
0cadd8  movb [r0+#0x5],RL4
0caddc  LAB_0caddc: jnb 0xfdf6.0xb,0x0cae32
0cade0  jmpr cc_UC,0x0cade2
0cade2  LAB_0cade2: mov r1,#0xc344
0cade6  movb RL4,[r0+#0x5]
0cadea  movbz r4,RL4
0cadec  shl r4,#0x1
0cadee  add r1,r4
0cadf0  mov r4,[r1]
0cadf2  cmp r4,#0x0
0cadf4  jmpr cc_SGE,0x0cadfe
0cadf6  jmpr cc_UC,0x0cadf8
0cadf8  LAB_0cadf8: mov r4,[r1]
0cadfa  neg r4
0cadfc  jmpr cc_UC,0x0cae00
0cadfe  LAB_0cadfe: mov r4,[r1]
0cae00  LAB_0cae00: cmp r4,0x19c4
0cae04  jmpr cc_SLT,0x0cae08
0cae06  jmpr cc_UC,0x0cae32
0cae08  LAB_0cae08: mov r1,#0xc348
0cae0c  movb RL4,[r0+#0x5]
0cae10  movbz r4,RL4
0cae12  shl r4,#0x1
0cae14  add r1,r4
0cae16  mov r4,[r1]
0cae18  cmp r4,#0x0
0cae1a  jmpr cc_SGE,0x0cae24
0cae1c  jmpr cc_UC,0x0cae1e
0cae1e  LAB_0cae1e: mov r4,[r1]
0cae20  neg r4
0cae22  jmpr cc_UC,0x0cae26
0cae24  LAB_0cae24: mov r4,[r1]
0cae26  LAB_0cae26: cmp r4,0x19c2
0cae2a  jmpr cc_SGE,0x0cae32
0cae2c  jmpr cc_UC,0x0cae2e
0cae2e  LAB_0cae2e: bset 0xff10.0x6
0cae30  jmpr cc_UC,0x0cae34
0cae32  LAB_0cae32: bclr 0xff10.0x6
0cae34  LAB_0cae34: bmov 0xfdf6.0xb,0xff10.0x6
0cae38  movb RL4,[r0+#0x5]
0cae3c  addb RL4,#0x1
0cae3e  movb [r0+#0x5],RL4
0cae42  movbz r4,RL4
0cae44  cmp r4,#0x1
0cae46  jmpr cc_SLE,0x0caddc
0cae48  LAB_0cae48: jnb 0xfd52.0x6,0x0cae50
0cae4c  jmpa cc_UC,0x0cb26c
0cae50  LAB_0cae50: jnb 0xfd54.0x6,0x0cae6a
0cae54  mov r4,0xd10c
0cae58  mov r5,r4
0cae5a  ashr r5,#0xf
0cae5c  mov r5,r4
0cae5e  mov r4,0xff1c
0cae62  mov 0xd144,r4
0cae66  mov 0xd146,r5
0cae6a  LAB_0cae6a: bmov 0xfd52.0xf,0xfd52.0xe
0cae6e  bmov 0xfd52.0xe,0xfd52.0xd
0cae72  mov r12,#0x30e
0cae76  mov r13,#0x3d
0cae7a  mov r14,0xd112
0cae7e  calls 0x09749e
0cae82  mov r12,0xd17e
0cae86  mov r13,0xd114
0cae8a  calls 0x099070
0cae8e  mov [-r0],r4
0cae90  mov r12,#0x782
0cae94  mov r13,#0x3f
0cae98  calls 0x0975b4
0cae9c  mov r5,[r0+]
0cae9e  cmp r5,r4
0caea0  jmpr cc_ULE,0x0caea6
0caea2  bset 0xfd52.0xd
0caea4  jmpr cc_UC,0x0caea8
0caea6  LAB_0caea6: bclr 0xfd52.0xd
0caea8  LAB_0caea8: movbz r4,0xe272
0caeac  mov r5,#0xff
0caeb0  sub r5,r4
0caeb2  movbz r4,0x1a60
0caeb6  mulu r5,r4
0caeb8  mov r5,0xfe0e
0caebc  add r5,#0x100
0caec0  mov [r0+#0x6],r5
0caec4  movbz r2,0x20a5
0caec8  mulu r5,r2
0caeca  mov r5,0xfe0c
0caece  mov r4,0xfe0e
0caed2  movb RL4,RH4
0caed4  movb RH4,RL5
0caed6  shr r5,#0x8
0caed8  mov [r0+#0x6],r4
0caedc  mov r2,#0x5
0caede  mulu r4,r2
0caee0  mov r5,0xfe0c
0caee4  mov r4,0xfe0e
0caee8  mov r2,r5
0caeea  shr r4,#0x3
0caeec  shr r5,#0x3
0caeee  shl r2,#0xd
0caef0  or r4,r2
0caef2  mov [r0+#0x6],r4
0caef6  mov r7,r4
0caef8  mov r5,0xd182
0caefc  mulu r7,r5
0caefe  mov r8,0xfe0c
0caf02  mov r7,0xfe0e
0caf06  mov r2,r8
0caf08  shr r7,#0x4
0caf0a  shr r8,#0x4
0caf0c  shl r2,#0xc
0caf0e  or r7,r2
0caf10  cmp r8,#0x0
0caf12  jmpr cc_NE,0x0caf18
0caf14  cmp r7,#0xffff
0caf18  LAB_0caf18: jmpr cc_ULE,0x0caf20
0caf1a  mov 0xd15e,0xff1e
0caf1e  jmpr cc_UC,0x0caf26
0caf20  LAB_0caf20: mov r4,r7
0caf22  mov 0xd15e,r4
0caf26  LAB_0caf26: mov r4,0xd10e
0caf2a  cmp r4,0xd15e
0caf2e  jmpr cc_ULE,0x0caf34
0caf30  bset 0xfd52.0xc
0caf32  jmpr cc_UC,0x0caf36
0caf34  LAB_0caf34: bclr 0xfd52.0xc
0caf36  LAB_0caf36: movb RL4,#0x3
0caf38  movb [r0+#0x5],RL4
0caf3c  LAB_0caf3c: movb RL4,[r0+#0x5]
0caf40  movbz r1,RL4
0caf42  shl r1,#0x1
0caf44  mov r4,[r1+#0xd14e]
0caf48  mov [r1+#0xd150],r4
0caf4c  movb RL4,[r0+#0x5]
0caf50  subb RL4,#0x1
0caf52  movb [r0+#0x5],RL4
0caf56  cmpb RL4,#0x1
0caf58  jmpr cc_NC,0x0caf3c
0caf5a  mov r4,0xd10c
0caf5e  mov 0xd150,r4
0caf62  mov r5,0xd10c
0caf66  mov [r0+#0xa],r5
0caf6a  mov r2,0xd10c
0caf6e  mov [r0+#0xc],r2
0caf72  movb RL4,#0x1
0caf74  movb [r0+#0x5],RL4
0caf78  LAB_0caf78: mov r1,#0xd150
0caf7c  movb RL4,[r0+#0x5]
0caf80  movbz r4,RL4
0caf82  shl r4,#0x1
0caf84  add r1,r4
0caf86  mov r4,[r0+#0xa]
0caf8a  cmp r4,[r1]
0caf8c  jmpr cc_SGE,0x0caf94
0caf8e  mov r5,[r1]
0caf90  mov [r0+#0xa],r5
0caf94  LAB_0caf94: mov r4,[r0+#0xc]
0caf98  cmp r4,[r1]
0caf9a  jmpr cc_SLE,0x0cafa2
0caf9c  mov r5,[r1]
0caf9e  mov [r0+#0xc],r5
0cafa2  LAB_0cafa2: movb RL4,[r0+#0x5]
0cafa6  addb RL4,#0x1
0cafa8  movb [r0+#0x5],RL4
0cafac  movbz r4,RL4
0cafae  cmp r4,#0x3
0cafb0  jmpr cc_SLE,0x0caf78
0cafb2  mov r4,[r0+#0xa]
0cafb6  mov 0xd158,r4
0cafba  mov r5,[r0+#0xc]
0cafbe  mov 0xd15a,r5
0cafc2  mov r4,0xd144
0cafc6  mov r5,0xd146
0cafca  mov 0xd148,r4
0cafce  mov 0xd14a,r5
0cafd2  bmov 0xfd54.0x4,0xfd54.0x3
0cafd6  bclr 0xfd54.0x3
0cafd8  bclr 0xfd54.0x2
0cafda  bclr 0xfd54.0x0
0cafdc  bclr 0xfd54.0x1
0cafde  mov r4,r5
0cafe0  ashr r5,#0xf
0cafe2  mov r12,r4
0cafe4  mov r13,0xd10c
0cafe8  calls 0x09904a
0cafec  mov 0xd14e,r4
0caff0  mov r5,0xd182
0caff4  cmp r5,#0x0
0caff6  jmpr cc_EQ,0x0cb02c
0caff8  cmp r4,#0x0
0caffa  jmpr cc_SGE,0x0cb006
0caffc  jmpr cc_UC,0x0caffe
0caffe  LAB_0caffe: mov r4,0xd14e
0cb002  neg r4
0cb004  jmpr cc_UC,0x0cb00a
0cb006  LAB_0cb006: mov r4,0xd14e
0cb00a  LAB_0cb00a: mov [r0+#0x6],r4
0cb00e  mov r12,r4
0cb010  movbz r13,0x7566
0cb014  mov r14,0xd182
0cb018  calls 0x098794
0cb01c  mov [r0+#0x6],r4
0cb020  mov r12,r4
0cb022  calls 0x098fac
0cb026  movb 0xe276,RL4
0cb02a  jmpr cc_UC,0x0cb042
0cb02c  LAB_0cb02c: mov r4,0xd14e
0cb030  cmp r4,#0x0
0cb032  jmpr cc_EQ,0x0cb03e
0cb034  movb RL4,0x7566
0cb038  movb 0xe276,RL4
0cb03c  jmpr cc_UC,0x0cb042
0cb03e  LAB_0cb03e: movb 0xe276,0xff1c
0cb042  LAB_0cb042: jnb 0xfd52.0xd,0x0cb050
0cb046  movb RL4,0x20a4
0cb04a  movb 0xe277,RL4
0cb04e  jmpr cc_UC,0x0cb070
0cb050  LAB_0cb050: mov r12,#0xd52
0cb054  mov r13,#0x3d
0cb058  movbz r14,0xe276
0cb05c  calls 0x0973ea
0cb060  mov r12,#0x3e64
0cb064  mov r13,#0x3d
0cb068  calls 0x0975ec
0cb06c  movb 0xe277,RL4
0cb070  LAB_0cb070: mov r4,0xd14e
0cb074  cmp r4,#0x0
0cb076  jmpr cc_SGE,0x0cb0a6
0cb078  mov r7,r4
0cb07a  neg r7
0cb07c  movbz r5,0xe277
0cb080  mulu r7,r5
0cb082  mov r8,0xfe0c
0cb086  mov r7,0xfe0e
0cb08a  mov r5,r7
0cb08c  shl r7,#0x8
0cb08e  shl r8,#0x8
0cb090  shr r5,#0x8
0cb092  or r8,r5
0cb094  mov r4,r7
0cb096  mov r5,r8
0cb098  neg r4
0cb09a  addc r5,#0x0
0cb09c  neg r5
0cb09e  mov [r0],r4
0cb0a0  mov [r0+#0x2],r5
0cb0a4  jmpr cc_UC,0x0cb0c4
0cb0a6  LAB_0cb0a6: mov r4,0xd14e
0cb0aa  movbz r2,0xe277
0cb0ae  mulu r4,r2
0cb0b0  mov r5,0xfe0c
0cb0b4  mov r4,0xfe0e
0cb0b8  movb RH5,RL5
0cb0ba  movb RL5,RH4
0cb0bc  shl r4,#0x8
0cb0be  mov [r0],r4
0cb0c0  mov [r0+#0x2],r5
0cb0c4  LAB_0cb0c4: mov r12,0xd148
0cb0c8  mov r13,0xd14a
0cb0cc  mov r14,[r0]
0cb0ce  mov r15,[r0+#0x2]
0cb0d2  neg r14
0cb0d4  addc r15,#0x0
0cb0d6  neg r15
0cb0d8  calls 0x098480
0cb0dc  mov 0xd144,r4
0cb0e0  mov 0xd146,r5
0cb0e4  mov r4,r5
0cb0e6  ashr r5,#0xf
0cb0e8  mov r12,r4
0cb0ea  mov r13,0xd10c
0cb0ee  calls 0x09904a
0cb0f2  mov 0xd14c,r4
0cb0f6  mov r5,0xd182
0cb0fa  movbz r2,0x1a42
0cb0fe  mulu r5,r2
0cb100  mov r5,0xfe0c
0cb104  mov r4,0xfe0e
0cb108  movb RL4,RH4
0cb10a  movb RH4,RL5
0cb10c  shr r5,#0x8
0cb10e  mov 0xd15c,r4
0cb112  mov r12,#0x5d4
0cb116  mov r13,#0x3d
0cb11a  movbz r14,0xe2c0
0cb11e  calls 0x0973ea
0cb122  mov r12,#0x1510
0cb126  mov r13,#0x3e
0cb12a  calls 0x0975ec
0cb12e  movbz r4,RL4
0cb130  mov r2,0xd182
0cb134  mulu r4,r2
0cb136  mov r5,0xfe0c
0cb13a  mov r4,0xfe0e
0cb13e  movb RL4,RH4
0cb140  movb RH4,RL5
0cb142  shr r5,#0x8
0cb144  mov 0xd160,r4
0cb148  mov r5,0xd15c
0cb14c  cmp r5,#0x7fff
0cb150  jmpr cc_ULE,0x0cb15a
0cb152  jmpr cc_UC,0x0cb154
0cb154  LAB_0cb154: mov r1,#0x7fff
0cb158  jmpr cc_UC,0x0cb15e
0cb15a  LAB_0cb15a: mov r1,0xd15c
0cb15e  LAB_0cb15e: mov r4,r1
0cb160  cmp r4,0xd14e
0cb164  jmpr cc_SGE,0x0cb194
0cb166  bset 0xfd54.0x0
0cb168  mov r4,0xd144
0cb16c  mov r5,0xd146
0cb170  mov r4,r5
0cb172  ashr r5,#0xf
0cb174  cmp r4,0xd158
0cb178  jmpa cc_SLE,0x0cb25c
0cb17c  mov r4,0xd158
0cb180  mov r5,r4
0cb182  ashr r5,#0xf
0cb184  mov r5,r4
0cb186  mov r4,0xff1c
0cb18a  mov 0xd144,r4
0cb18e  mov 0xd146,r5
0cb192  jmpr cc_UC,0x0cb25c
0cb194  LAB_0cb194: mov r4,r1
0cb196  neg r4
0cb198  cmp r4,0xd14e
0cb19c  jmpr cc_SLE,0x0cb1ec
0cb19e  bset 0xfd54.0x1
0cb1a0  mov r12,#0x5fe
0cb1a4  mov r13,#0x3d
0cb1a8  movbz r14,0xe2c0
0cb1ac  calls 0x0973ea
0cb1b0  mov r4,0xd144
0cb1b4  mov r5,0xd146
0cb1b8  mov r4,r5
0cb1ba  ashr r5,#0xf
0cb1bc  cmp r4,0xd15a
0cb1c0  jmpr cc_SLT,0x0cb25c
0cb1c2  mov r12,#0x2b06
0cb1c6  mov r13,#0x3e
0cb1ca  calls 0x0975b4
0cb1ce  cmp r4,0xd17e
0cb1d2  jmpr cc_UGT,0x0cb25c
0cb1d4  mov r4,0xd158
0cb1d8  mov r5,r4
0cb1da  ashr r5,#0xf
0cb1dc  mov r5,r4
0cb1de  mov r4,0xff1c
0cb1e2  mov 0xd144,r4
0cb1e6  mov 0xd146,r5
0cb1ea  jmpr cc_UC,0x0cb25c
0cb1ec  LAB_0cb1ec: mov r4,0xd14e
0cb1f0  cmp r4,#0x0
0cb1f2  jmpr cc_SGE,0x0cb1fe
0cb1f4  jmpr cc_UC,0x0cb1f6
0cb1f6  LAB_0cb1f6: mov r4,0xd14e
0cb1fa  neg r4
0cb1fc  jmpr cc_UC,0x0cb202
0cb1fe  LAB_0cb1fe: mov r4,0xd14e
0cb202  LAB_0cb202: mov [-r0],r4
0cb204  mov r4,0xd160
0cb208  cmp r4,#0x7fff
0cb20c  jmpr cc_ULE,0x0cb216
0cb20e  jmpr cc_UC,0x0cb210
0cb210  LAB_0cb210: mov r4,#0x7fff
0cb214  jmpr cc_UC,0x0cb21a
0cb216  LAB_0cb216: mov r4,0xd160
0cb21a  LAB_0cb21a: mov r5,[r0+]
0cb21c  cmp r5,r4
0cb21e  jmpr cc_ULE,0x0cb25c
0cb220  mov r4,0xd14e
0cb224  cmp r4,#0x0
0cb226  jmpr cc_SGE,0x0cb232
0cb228  jmpr cc_UC,0x0cb22a
0cb22a  LAB_0cb22a: mov r4,0xd14e
0cb22e  neg r4
0cb230  jmpr cc_UC,0x0cb236
0cb232  LAB_0cb232: mov r4,0xd14e
0cb236  LAB_0cb236: mov [-r0],r4
0cb238  mov r4,0xd15c
0cb23c  cmp r4,#0x7fff
0cb240  jmpr cc_ULE,0x0cb24a
0cb242  jmpr cc_UC,0x0cb244
0cb244  LAB_0cb244: mov r4,#0x7fff
0cb248  jmpr cc_UC,0x0cb24e
0cb24a  LAB_0cb24a: mov r4,0xd15c
0cb24e  LAB_0cb24e: mov r5,[r0+]
0cb250  cmp r5,r4
0cb252  jmpr cc_NC,0x0cb25c
0cb254  bset 0xfd54.0x3
0cb256  jnb 0xfd54.0x4,0x0cb25c
0cb25a  bset 0xfd54.0x2
0cb25c  LAB_0cb25c: jb 0xfd52.0xc,0x0cb264
0cb260  jnb 0xfd54.0x2,0x0cb268
0cb264  LAB_0cb264: bset 0xfd54.0x5
0cb266  jmpr cc_UC,0x0cb274
0cb268  LAB_0cb268: bclr 0xfd54.0x5
0cb26a  jmpr cc_UC,0x0cb274
0cb26c  LAB_0cb26c: jb 0xfd54.0x6,0x0cb274
0cb270  calls 0x0cb5d0
0cb274  LAB_0cb274: bmov 0xfd54.0x6,0xfd52.0x6
0cb278  movbz r4,0xf573
0cb27c  movb RL5,[r4+#0x7562]
0cb280  movbz r4,RL5
0cb282  mov r5,#0x1
0cb284  shl r5,r4
0cb286  movb 0xc87e,RL5
0cb28a  jnb 0xfd56.0xc,0x0cb2aa
0cb28e  movb RL4,0xe279
0cb292  cmpb RL4,0xe285
0cb296  jmpr cc_UGT,0x0cb2aa
0cb298  movb RL3,0xe285
0cb29c  cmpb RL3,#0x0
0cb29e  jmpr cc_EQ,0x0cb2aa
0cb2a0  movb 0xe279,RL3
0cb2a4  mov r4,#0x5
0cb2a6  mov 0xf7e2,r4
0cb2aa  LAB_0cb2aa: mov r4,0xd108
0cb2ae  cmp r4,0x1d00
0cb2b2  jmpr cc_C,0x0cb302
0cb2b4  jmpr cc_UC,0x0cb2b6
0cb2b6  LAB_0cb2b6: mov r4,0xd108
0cb2ba  cmp r4,0x1cec
0cb2be  jmpr cc_ULE,0x0cb2c2
0cb2c0  jmpr cc_UC,0x0cb302
0cb2c2  LAB_0cb2c2: mov r4,0xd112
0cb2c6  cmp r4,0xd184
0cb2ca  jmpr cc_UGT,0x0cb2ce
0cb2cc  jmpr cc_UC,0x0cb302
0cb2ce  LAB_0cb2ce: mov r4,0xd0d8
0cb2d2  cmp r4,0x180a
0cb2d6  jmpr cc_UGT,0x0cb2da
0cb2d8  jmpr cc_UC,0x0cb302
0cb2da  LAB_0cb2da: movb RL4,0xe30e
0cb2de  cmpb RL4,0x1f58
0cb2e2  jmpr cc_UGT,0x0cb2e6
0cb2e4  jmpr cc_UC,0x0cb302
0cb2e6  LAB_0cb2e6: jb 0xfd52.0x6,0x0cb302
0cb2ea  jmpr cc_UC,0x0cb2ec
0cb2ec  LAB_0cb2ec: jb 0xfdf6.0xb,0x0cb2f2
0cb2f0  jmpr cc_UC,0x0cb302
0cb2f2  LAB_0cb2f2: jb 0xfd56.0x9,0x0cb302
0cb2f6  jmpr cc_UC,0x0cb2f8
0cb2f8  LAB_0cb2f8: jnb 0xfd56.0xb,0x0cb302
0cb2fc  jmpr cc_UC,0x0cb2fe
0cb2fe  LAB_0cb2fe: bset 0xff10.0x6
0cb300  jmpr cc_UC,0x0cb304
0cb302  LAB_0cb302: bclr 0xff10.0x6
0cb304  LAB_0cb304: bmov 0xfd54.0xa,0xff10.0x6
0cb308  movb RL4,0xe27a
0cb30c  cmpb RL4,#0x1
0cb30e  jmpr cc_EQ,0x0cb31a
0cb310  cmpb RL4,#0x2
0cb312  jmpr cc_EQ,0x0cb342
0cb314  cmpb RL4,#0x3
0cb316  jmpr cc_EQ,0x0cb37c
0cb318  jmpr cc_UC,0x0cb3d0
0cb31a  LAB_0cb31a: jb 0xfda8.0x8,0x0cb322
0cb31e  jmpa cc_UC,0x0cb3f0
0cb322  LAB_0cb322: jb 0xfd54.0xa,0x0cb32a
0cb326  jmpa cc_UC,0x0cb3f0
0cb32a  LAB_0cb32a: jnb 0xfd56.0xc,0x0cb332
0cb32e  jmpa cc_UC,0x0cb3f0
0cb332  LAB_0cb332: movb RL4,#0x2
0cb334  movb 0xe27a,RL4
0cb338  mov r4,0x1d38
0cb33c  mov 0xd162,r4
0cb340  jmpr cc_UC,0x0cb3f0
0cb342  LAB_0cb342: jnb 0xfda8.0x8,0x0cb370
0cb346  jnb 0xfd54.0xa,0x0cb370
0cb34a  jb 0xfd56.0xc,0x0cb370
0cb34e  mov r4,0xd162
0cb352  cmp r4,#0x0
0cb354  jmpr cc_NE,0x0cb3f0
0cb356  movb RL4,0xe279
0cb35a  cmpb RL4,#0x0
0cb35c  jmpr cc_NE,0x0cb3f0
0cb35e  movb RL5,0xe278
0cb362  cmpb RL5,#0x0
0cb364  jmpr cc_NE,0x0cb3f0
0cb366  movb RL3,#0x3
0cb368  movb 0xe27a,RL3
0cb36c  bset 0xfd54.0x9
0cb36e  jmpr cc_UC,0x0cb3f0
0cb370  LAB_0cb370: movb RL4,#0x1
0cb372  movb 0xe27a,RL4
0cb376  bclr 0xfd54.0x7
0cb378  bclr 0xfd54.0x8
0cb37a  jmpr cc_UC,0x0cb3f0
0cb37c  LAB_0cb37c: jnb 0xfda8.0x8,0x0cb38c
0cb380  jnb 0xfd54.0xa,0x0cb38c
0cb384  jb 0xfd54.0x5,0x0cb38c
0cb388  jnb 0xfd56.0xc,0x0cb3f0
0cb38c  LAB_0cb38c: movb RL4,#0x1
0cb38e  movb 0xe27a,RL4
0cb392  bclr 0xfd54.0x7
0cb394  bclr 0xfd54.0x8
0cb396  bclr 0xfd54.0x9
0cb398  movb 0xe273,0xff1c
0cb39c  jnb 0xfd54.0x5,0x0cb3f0
0cb3a0  movb RL5,0xe278
0cb3a4  cmpb RL5,0x1ee0
0cb3a8  jmpr cc_ULE,0x0cb3ae
0cb3aa  jmpr cc_UC,0x0cb3ac
0cb3ac  LAB_0cb3ac: jmpr cc_UC,0x0cb3b6
0cb3ae  LAB_0cb3ae: movb RL4,0x1ee0
0cb3b2  movb 0xe278,RL4
0cb3b6  LAB_0cb3b6: movb RL4,0xe279
0cb3ba  cmpb RL4,0xe278
0cb3be  jmpr cc_UGT,0x0cb3f0
0cb3c0  movb RL5,0xe278
0cb3c4  cmpb RL5,#0x0
0cb3c6  jmpr cc_EQ,0x0cb3f0
0cb3c8  mov r4,#0x5
0cb3ca  mov 0xf7e2,r4
0cb3ce  jmpr cc_UC,0x0cb3f0
0cb3d0  LAB_0cb3d0: bclr 0xfd54.0x7
0cb3d2  bclr 0xfd54.0x8
0cb3d4  movb 0xe273,0xff1c
0cb3d8  bclr 0xfd54.0xa
0cb3da  mov 0xd162,0xff1c
0cb3de  movb 0xe279,0xff1c
0cb3e2  movb 0xe278,0xff1c
0cb3e6  mov 0xf7e2,0xff1c
0cb3ea  movb RL4,#0x1
0cb3ec  movb 0xe27a,RL4
0cb3f0  LAB_0cb3f0: movb RL4,0xe27a
0cb3f4  cmpb RL4,#0x2
0cb3f6  jmpr cc_EQ,0x0cb3fe
0cb3f8  cmpb RL4,#0x3
0cb3fa  jmpr cc_EQ,0x0cb43a
0cb3fc  jmpr cc_UC,0x0cb466
0cb3fe  LAB_0cb3fe: mov r4,0xd162
0cb402  cmp r4,#0x0
0cb404  jmpr cc_UGT,0x0cb462
0cb406  jnb 0xfd54.0x5,0x0cb466
0cb40a  movb RL4,0xe278
0cb40e  cmpb RL4,0x1ee0
0cb412  jmpr cc_ULE,0x0cb418
0cb414  jmpr cc_UC,0x0cb416
0cb416  LAB_0cb416: jmpr cc_UC,0x0cb420
0cb418  LAB_0cb418: movb RL4,0x1ee0
0cb41c  movb 0xe278,RL4
0cb420  LAB_0cb420: movb RL4,0xe279
0cb424  cmpb RL4,0xe278
0cb428  jmpr cc_UGT,0x0cb466
0cb42a  movb RL5,0xe278
0cb42e  cmpb RL5,#0x0
0cb430  jmpr cc_EQ,0x0cb466
0cb432  mov r4,#0x5
0cb434  mov 0xf7e2,r4
0cb438  jmpr cc_UC,0x0cb466
0cb43a  LAB_0cb43a: bmov 0xfd54.0x8,0xfd54.0x7
0cb43e  mov r4,0xd15c
0cb442  cmp r4,#0x7fff
0cb446  jmpr cc_ULE,0x0cb450
0cb448  jmpr cc_UC,0x0cb44a
0cb44a  LAB_0cb44a: mov r4,#0x7fff
0cb44e  jmpr cc_UC,0x0cb454
0cb450  LAB_0cb450: mov r4,0xd15c
0cb454  LAB_0cb454: cmp r4,0xd14c
0cb458  jmpr cc_SGE,0x0cb45e
0cb45a  bset 0xfd54.0x7
0cb45c  jmpr cc_UC,0x0cb466
0cb45e  LAB_0cb45e: bclr 0xfd54.0x7
0cb460  jmpr cc_UC,0x0cb466
0cb462  LAB_0cb462: add 0xd162,0xff1e
0cb466  LAB_0cb466: jnb 0xfd54.0x9,0x0cb482
0cb46a  jnb 0xfd54.0x8,0x0cb482
0cb46e  jb 0xfd52.0xc,0x0cb482
0cb472  jb 0xfd56.0xf,0x0cb482
0cb476  bset 0xfd52.0x8
0cb478  movb RL4,0xc87e
0cb47c  movb 0xe273,RL4
0cb480  jmpr cc_UC,0x0cb488
0cb482  LAB_0cb482: bclr 0xfd52.0x8
0cb484  movb 0xe273,0xff1c
0cb488  LAB_0cb488: movb RL4,0xe278
0cb48c  cmpb RL4,#0x0
0cb48e  jmpr cc_EQ,0x0cb494
0cb490  bset 0xfd52.0x9
0cb492  jmpr cc_UC,0x0cb496
0cb494  LAB_0cb494: bclr 0xfd52.0x9
0cb496  LAB_0cb496: jnb 0xfd54.0x9,0x0cb4d6
0cb49a  jnb 0xfd52.0x8,0x0cb4d6
0cb49e  mov r4,0xd164
0cb4a2  cmp r4,#0xffff
0cb4a6  jmpr cc_NC,0x0cb4ae
0cb4a8  add r4,#0x1
0cb4aa  mov 0xd164,r4
0cb4ae  LAB_0cb4ae: mov r4,0xc350
0cb4b2  mov r5,0xc352
0cb4b6  sub r4,#0xffff
0cb4ba  subc r5,#0xffff
0cb4be  jmpr cc_NC,0x0cb4d6
0cb4c0  sub 0xc350,0xff1e
0cb4c4  subc 0xc352,0xff1e
0cb4c8  jmpr cc_UC,0x0cb4d6
0cb4ca  LAB_0cb4ca: calls 0x0cb51a
0cb4ce  calls 0x0cb5d0
0cb4d2  calls 0x0cb612
0cb4d6  LAB_0cb4d6: add r0,#0xe
0cb4da  add r0,#0x4
0cb4dc  mov r6,[r0+]
0cb4de  mov r7,[r0+]
0cb4e0  mov r8,[r0+]
0cb4e2  mov r9,[r0+]
0cb4e4  rets
*/
