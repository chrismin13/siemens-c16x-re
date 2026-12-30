// mon_prep @ 095332  (1568 bytes)

/* WARNING: Removing unreachable block (ram,0x095844) */
/* WARNING: Removing unreachable block (ram,0x0958f2) */
/* slot 0 first (40 ms): updates 0xFD58.13 (run), .14 (limp rpm req), .15 (mon active after
   0xF3F4B=25 passes >0xF3F3C=416 rpm), 0xFD5A.0 (brake), .1/.2 (idle ramp-out flags); copies ext tq
   0xE095<<6->0xD188, per-cyl ign -> ~0xE2AC-0xE2AF/0xE2B0-0xE2B3, idle target 0xD1AC->0xD18C, speed
   0xE39E->0xE2B4, 0xD18A=0; reports WDM reset DTCs 0x35 (>=2) and 0x29 (>=8) (S75 0a6a92) */

ushort mon_prep(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  undefined1 uVar4;
  char cVar5;
  undefined2 uVar6;
  ushort uVar7;
  char cVar8;
  short sVar9;
  byte bVar10;
  ushort uVar11;
  
  uVar11 = v_mon_cpl_bits_a;
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf | ((uVar11 & 0x200) >> 9 ^ 1) << 6;
  uVar11 = PSW;
  if ((uVar11 & 1) != 0) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  uVar11 = DAT_00fdaa;
  if ((uVar11 & 0x4000) == 0) {
    uVar11 = v_mon_enable_flags;
    v_mon_enable_flags = uVar11 & 0xdfff;
    uVar11 = v_mon_cpl_bits_a;
    v_mon_cpl_bits_a = uVar11 | 0x200;
    uVar11 = v_mon_enable_flags;
    if ((uVar11 & 0x2000) != 0) {
      uVar11 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar11 | 0x80;
      uVar11 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar11 & 0xbfff;
    }
  }
  else {
    uVar11 = v_mon_enable_flags;
    v_mon_enable_flags = uVar11 | 0x2000;
    uVar11 = v_mon_cpl_bits_a;
    v_mon_cpl_bits_a = uVar11 & 0xfdff;
    uVar11 = v_mon_enable_flags;
    if ((uVar11 & 0x2000) == 0) {
      uVar11 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar11 | 0x80;
      uVar11 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar11 & 0xbfff;
    }
  }
  uVar11 = v_mon_cpl_bits_a;
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf | ((uVar11 & 0x400) >> 10 ^ 1) << 6;
  uVar11 = PSW;
  if ((uVar11 & 1) != 0) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  uVar11 = v_mon_enable_flags;
  if ((((uVar11 & 0x2000) == 0) || (uVar11 = v_mon_reaction_flags, (uVar11 & 0x400) != 0)) ||
     (uVar11 = v_mon_flags_fd5c, (uVar11 & 4) != 0)) {
    uVar11 = v_mon_enable_flags;
    v_mon_enable_flags = uVar11 | 0x4000;
    uVar11 = v_mon_cpl_bits_a;
    v_mon_cpl_bits_a = uVar11 & 0xfbff;
    uVar11 = v_mon_enable_flags;
    if ((uVar11 & 0x4000) == 0) {
      uVar11 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar11 | 0x80;
      uVar11 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar11 & 0xbfff;
    }
  }
  else {
    uVar11 = v_mon_enable_flags;
    v_mon_enable_flags = uVar11 & 0xbfff;
    uVar11 = v_mon_cpl_bits_a;
    v_mon_cpl_bits_a = uVar11 | 0x400;
    uVar11 = v_mon_enable_flags;
    if ((uVar11 & 0x4000) != 0) {
      uVar11 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar11 | 0x80;
      uVar11 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar11 & 0xbfff;
    }
  }
  uVar11 = v_mon_cpl_bits_a;
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf | ((uVar11 & 0x800) >> 0xb ^ 1) << 6;
  uVar11 = PSW;
  if ((uVar11 & 1) != 0) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  cVar8 = v_mon_active_delay;
  bVar10 = v_mon_active_delay;
  bVar3 = v_mon_active_delay_cpl;
  if (bVar10 != (byte)~bVar3) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  uVar11 = v_mon_enable_flags;
  if ((((uVar11 & 0x2000) == 0) || (uVar11 = DAT_00fd92, (uVar11 & 0x4000) != 0)) ||
     (bVar10 = v_mon_rpm, bVar10 < c_mon_active_rpm_min)) {
    uVar11 = v_mon_enable_flags;
    v_mon_enable_flags = uVar11 & 0x7fff;
    uVar11 = v_mon_cpl_bits_a;
    v_mon_cpl_bits_a = uVar11 | 0x800;
    uVar11 = v_mon_enable_flags;
    bVar10 = c_mon_active_delay_cnt;
    if ((uVar11 & 0x8000) != 0) {
      uVar11 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar11 | 0x80;
      uVar11 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar11 & 0xbfff;
    }
  }
  else if (cVar8 == '\0') {
    uVar11 = v_mon_enable_flags;
    v_mon_enable_flags = uVar11 | 0x8000;
    uVar11 = v_mon_cpl_bits_a;
    v_mon_cpl_bits_a = uVar11 & 0xf7ff;
    uVar11 = v_mon_enable_flags;
    bVar10 = 0;
    if ((uVar11 & 0x8000) == 0) {
      uVar11 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar11 | 0x80;
      uVar11 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar11 & 0xbfff;
    }
  }
  else {
    bVar10 = cVar8 - 1;
  }
  v_mon_active_delay = bVar10;
  v_mon_active_delay_cpl = ~bVar10;
  bVar3 = v_mon_active_delay;
  if (bVar10 != bVar3) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  uVar11 = v_mon_cpl_bits_a;
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf | ((uVar11 & 0x1000) >> 0xc ^ 1) << 6;
  uVar11 = PSW;
  if ((uVar11 & 1) != 0) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  uVar11 = v_eng_thst_flags;
  if ((((uVar11 & 0x10) == 0) && (uVar11 = v_can_rx_flags_a, (uVar11 & 8) == 0)) &&
     (uVar11 = v_mon_ped_flags, (uVar11 & 0x200) == 0)) {
    uVar11 = v_mon_state_flags;
    v_mon_state_flags = uVar11 & 0xfffe;
    uVar11 = v_mon_cpl_bits_a;
    v_mon_cpl_bits_a = uVar11 | 0x1000;
    uVar11 = v_mon_state_flags;
    if ((uVar11 & 1) != 0) {
      uVar11 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar11 | 0x80;
      uVar11 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar11 & 0xbfff;
    }
  }
  else {
    uVar11 = v_mon_state_flags;
    v_mon_state_flags = uVar11 | 1;
    uVar11 = v_mon_cpl_bits_a;
    v_mon_cpl_bits_a = uVar11 & 0xefff;
    uVar11 = v_mon_state_flags;
    if ((uVar11 & 1) == 0) {
      uVar11 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar11 | 0x80;
      uVar11 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar11 & 0xbfff;
    }
  }
  uVar11 = v_mon_ext_tq_inc;
  uVar1 = v_mon_ext_tq_inc_cpl;
  if (uVar11 != ~uVar1) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  bVar10 = v_mon_ext_tq_req;
  uVar11 = (ushort)bVar10 << 6;
  v_mon_ext_tq_inc = uVar11;
  v_mon_ext_tq_inc_cpl = ~uVar11;
  uVar1 = v_mon_ext_tq_inc;
  if (uVar11 != uVar1) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  uVar11 = 0;
  do {
    if (*(byte *)((uint3)(uVar11 - 0xad5 & 0x3fff) + 0xf0000) < 0x10) {
      (&v_mon_ign_clamped)[uVar11] = 0x10;
    }
    else {
      (&v_mon_ign_clamped)[uVar11] = *(undefined1 *)((uint3)(uVar11 - 0xad5 & 0x3fff) + 0xf0000);
    }
    uVar11 = uVar11 + 1;
  } while (uVar11 < 4);
  bVar10 = v_mon_ign_cyl_cpl;
  bVar3 = v_mon_ign_cyl_raw;
  if (bVar10 != (byte)~bVar3) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  sVar9 = lib_rt_div_u32();
  uVar11 = lib_sub_u16_s16_sat_u16(sVar9 + 0x28af,(short)DAT_00f533 << 8);
  if (uVar11 / 0xfa < 0x100) {
    bVar10 = (byte)(uVar11 / 0xfa);
  }
  else {
    bVar10 = 0xff;
  }
  v_mon_ign_cyl_cpl = ~bVar10;
  v_mon_ign_cyl_raw = bVar10;
  bVar3 = v_mon_ign_cyl_cpl;
  if ((byte)~bVar10 != bVar3) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  bVar10 = DAT_00e2ad;
  bVar3 = DAT_00e2b6;
  if (bVar10 != (byte)~bVar3) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  sVar9 = lib_rt_div_u32();
  uVar11 = lib_sub_u16_s16_sat_u16(sVar9 + 0x28af,(short)DAT_00f533 << 8);
  if (uVar11 / 0xfa < 0x100) {
    bVar10 = (byte)(uVar11 / 0xfa);
  }
  else {
    bVar10 = 0xff;
  }
  DAT_00e2ad = ~bVar10;
  DAT_00e2b6 = bVar10;
  bVar3 = DAT_00e2ad;
  if ((byte)~bVar10 != bVar3) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  bVar10 = DAT_00e2ae;
  bVar3 = DAT_00e2b7;
  if (bVar10 != (byte)~bVar3) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  sVar9 = lib_rt_div_u32();
  uVar11 = lib_sub_u16_s16_sat_u16(sVar9 + 0x28af,(short)DAT_00f533 << 8);
  if (uVar11 / 0xfa < 0x100) {
    bVar10 = (byte)(uVar11 / 0xfa);
  }
  else {
    bVar10 = 0xff;
  }
  DAT_00e2ae = ~bVar10;
  DAT_00e2b7 = bVar10;
  bVar3 = DAT_00e2ae;
  if ((byte)~bVar10 != bVar3) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  bVar10 = DAT_00e2af;
  bVar3 = DAT_00e2b8;
  if (bVar10 != (byte)~bVar3) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  sVar9 = lib_rt_div_u32();
  uVar11 = lib_sub_u16_s16_sat_u16(sVar9 + 0x28af,(short)DAT_00f533 << 8);
  if (uVar11 / 0xfa < 0x100) {
    bVar10 = (byte)(uVar11 / 0xfa);
  }
  else {
    bVar10 = 0xff;
  }
  DAT_00e2af = ~bVar10;
  DAT_00e2b8 = bVar10;
  bVar3 = DAT_00e2af;
  if ((byte)~bVar10 != bVar3) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  uVar4 = v_mon_ign_cyl_cpl;
  v_mon_ign_cyl_snap = uVar4;
  uVar4 = DAT_00e2ad;
  DAT_00e2b1 = uVar4;
  uVar4 = DAT_00e2ae;
  DAT_00e2b2 = uVar4;
  uVar4 = DAT_00e2af;
  DAT_00e2b3 = uVar4;
  uVar11 = v_mon_enable_flags;
  if ((uVar11 & 0x8000) != 0) {
    uVar11 = v_mon_idle_target;
    uVar1 = v_mon_idle_target_cpl;
    if (uVar11 != ~uVar1) {
      uVar11 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar11 | 0x80;
      uVar11 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar11 & 0xbfff;
    }
    uVar11 = v_idle_rpm_target;
    v_mon_idle_target = uVar11;
    v_mon_idle_target_cpl = ~uVar11;
    sVar9 = v_mon_idle_target;
    sVar2 = v_idle_rpm_target;
    if (sVar9 != sVar2) {
      uVar11 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar11 | 0x80;
      uVar11 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar11 & 0xbfff;
    }
    uVar11 = v_mon_cpl_bits_a;
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf | ((uVar11 & 0x2000) >> 0xd ^ 1) << 6;
    uVar11 = PSW;
    if ((uVar11 & 1) != 0) {
      uVar11 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar11 | 0x80;
      uVar11 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar11 & 0xbfff;
    }
    bVar10 = DAT_00e182;
    if (((bVar10 & 0x11) == 1) ||
       (((bVar10 & 0x11) == 0x11 && (bVar10 = DAT_00e182, (bVar10 & 0xe) != 0xe)))) {
      uVar11 = v_mon_state_flags;
      v_mon_state_flags = uVar11 | 2;
      uVar11 = v_mon_cpl_bits_a;
      v_mon_cpl_bits_a = uVar11 & 0xdfff;
      uVar11 = v_mon_state_flags;
      if ((uVar11 & 2) == 0) {
        uVar11 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar11 | 0x80;
        uVar11 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar11 & 0xbfff;
      }
    }
    else {
      uVar11 = v_mon_state_flags;
      v_mon_state_flags = uVar11 & 0xfffd;
      uVar11 = v_mon_cpl_bits_a;
      v_mon_cpl_bits_a = uVar11 | 0x2000;
      uVar11 = v_mon_state_flags;
      if ((uVar11 & 2) != 0) {
        uVar11 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar11 | 0x80;
        uVar11 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar11 & 0xbfff;
      }
    }
    uVar11 = v_mon_cpl_bits_a;
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf | ((uVar11 & 0x4000) >> 0xe ^ 1) << 6;
    uVar11 = PSW;
    if ((uVar11 & 1) != 0) {
      uVar11 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar11 | 0x80;
      uVar11 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar11 & 0xbfff;
    }
    bVar10 = DAT_00e181;
    if (((bVar10 & 5) == 1) || (bVar10 = DAT_00e181, (bVar10 & 7) == 5)) {
      uVar11 = v_mon_state_flags;
      v_mon_state_flags = uVar11 | 4;
      uVar11 = v_mon_cpl_bits_a;
      v_mon_cpl_bits_a = uVar11 & 0xbfff;
      uVar11 = v_mon_state_flags;
      if ((uVar11 & 4) == 0) {
        uVar11 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar11 | 0x80;
        uVar11 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar11 & 0xbfff;
      }
    }
    else {
      uVar11 = v_mon_state_flags;
      v_mon_state_flags = uVar11 & 0xfffb;
      uVar11 = v_mon_cpl_bits_a;
      v_mon_cpl_bits_a = uVar11 | 0x4000;
      uVar11 = v_mon_state_flags;
      if ((uVar11 & 4) != 0) {
        uVar11 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar11 | 0x80;
        uVar11 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar11 & 0xbfff;
      }
    }
  }
  v_mon_min_tq_ofs_zero = 0;
  v_mon_min_tq_ofs_zero_cpl = 0xffff;
  sVar9 = v_mon_min_tq_ofs_zero;
  if (sVar9 != 0) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  bVar10 = v_mon_vss_copy;
  bVar3 = v_mon_vss_copy_cpl;
  if (bVar10 != (byte)~bVar3) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  bVar10 = v_vss_kmh;
  v_mon_vss_copy = bVar10;
  v_mon_vss_copy_cpl = ~bVar10;
  cVar8 = v_mon_vss_copy;
  cVar5 = v_vss_kmh;
  if (cVar8 != cVar5) {
    uVar11 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar11 | 0x80;
    uVar11 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar11 & 0xbfff;
  }
  uVar11 = v_mon_enable_flags;
  uVar1 = DAT_00fdf8;
  DAT_00fdf8 = uVar1 & 0xfffe | (uVar11 & 0x1000) >> 0xc;
  bVar10 = v_wdm_srst_cnt;
  if ((bVar10 < 2) || (cVar8 = v_wdm_last_fault, cVar8 == '\0')) {
    bVar10 = DAT_00e3cd;
    uVar11 = CONCAT11((char)((ushort)sVar9 >> 8),bVar10);
    if ((bVar10 < 2) || (cVar8 = DAT_00e3cc, cVar8 == '\0')) goto LAB_0958ac;
  }
  DAT_00f67e = 8;
  DAT_00f67e = 0x18;
  *(ushort *)((uint3)((ushort)PTR_DAT_09252e & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_09252e & 0x3fff) + 0xf0000) & 0xffef | 0x10;
  if (((*(ushort *)((uint3)((ushort)PTR_DAT_09252e & 0x3fff) + 0xf0000) & 0x200) == 0) ||
     (uVar11 = DAT_00f67e, (uVar11 & 0xf) != 0)) {
    uVar6 = DAT_00f67e;
    obd_fault_report_deb(0x35,uVar6,1,1,1);
  }
  uVar11 = PSW;
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf | ((uVar11 & 8) >> 3 ^ 1) << 6;
  uVar1 = PSW;
  uVar11 = v_ign_coil_fault_flags;
  v_ign_coil_fault_flags = uVar11 & 0x7fff | ((uVar1 & 0x40) >> 6) << 0xf;
  bVar10 = v_wdm_last_fault;
  uVar11 = (ushort)bVar10;
  DAT_00c281 = bVar10;
  uVar4 = DAT_00e3cc;
  DAT_00c282 = uVar4;
LAB_0958ac:
  uVar1 = v_ign_coil_fault_flags;
  if (((uVar1 & 0x4000) == 0) && (uVar1 = v_ign_coil_fault_flags, (uVar1 & 0x8000) != 0)) {
    bVar10 = v_wdm_srst_cnt;
    if ((bVar10 < 8) || (cVar8 = v_wdm_last_fault, cVar8 == '\0')) {
      bVar10 = DAT_00e3cd;
      uVar11 = CONCAT11((char)(uVar11 >> 8),bVar10);
      if (bVar10 < 8) {
        return uVar11;
      }
      cVar8 = DAT_00e3cc;
      if (cVar8 == '\0') {
        return uVar11;
      }
    }
    DAT_00f67e = 8;
    DAT_00f67e = 0x18;
    *(ushort *)((uint3)((ushort)PTR_DAT_0924b6 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0924b6 & 0x3fff) + 0xf0000) & 0xffef | 0x10;
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_0924b6 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       (uVar11 = DAT_00f67e, (uVar11 & 0xf) != 0)) {
      uVar6 = DAT_00f67e;
      obd_fault_report_deb(0x29,uVar6,1,1,1);
      uVar11 = PSW;
      cVar8 = (char)((uVar11 & 0x40) >> 6);
    }
    else {
      cVar8 = '\0';
    }
    uVar11 = (ushort)cVar8;
    uVar6 = PSW;
    uVar1 = PSW;
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar6 = v_ign_coil_fault_flags;
    uVar7 = PSW;
    uVar1 = v_ign_coil_fault_flags;
    v_ign_coil_fault_flags = uVar1 & 0xbfff | ((uVar7 & 0x40) >> 6) << 0xe;
  }
  return uVar11;
}


/* ---- disassembly ----
095332  mov [-r0],r9
095334  mov [-r0],r8
095336  mov [-r0],r6
095338  bmovn 0xff10.0x6,0xfdee.0x9
09533c  bcmp 0xfd58.0xd,0xff10.0x6
095340  jnb 0xff10.0x0,0x095348
095344  bset 0xfd9a.0x7
095346  bclr 0xfdf0.0xe
095348  LAB_095348: jnb 0xfdaa.0xe,0x09535a
09534c  bset 0xfd58.0xd
09534e  bclr 0xfdee.0x9
095350  jb 0xfd58.0xd,0x095366
095354  bset 0xfd9a.0x7
095356  bclr 0xfdf0.0xe
095358  jmpr cc_UC,0x095366
09535a  LAB_09535a: bclr 0xfd58.0xd
09535c  bset 0xfdee.0x9
09535e  jnb 0xfd58.0xd,0x095366
095362  bset 0xfd9a.0x7
095364  bclr 0xfdf0.0xe
095366  LAB_095366: bmovn 0xff10.0x6,0xfdee.0xa
09536a  bcmp 0xfd58.0xe,0xff10.0x6
09536e  jnb 0xff10.0x0,0x095376
095372  bset 0xfd9a.0x7
095374  bclr 0xfdf0.0xe
095376  LAB_095376: jnb 0xfd58.0xd,0x095382
09537a  jb 0xfd34.0xa,0x095382
09537e  jnb 0xfd5c.0x2,0x095390
095382  LAB_095382: bset 0xfd58.0xe
095384  bclr 0xfdee.0xa
095386  jb 0xfd58.0xe,0x09539c
09538a  bset 0xfd9a.0x7
09538c  bclr 0xfdf0.0xe
09538e  jmpr cc_UC,0x09539c
095390  LAB_095390: bclr 0xfd58.0xe
095392  bset 0xfdee.0xa
095394  jnb 0xfd58.0xe,0x09539c
095398  bset 0xfd9a.0x7
09539a  bclr 0xfdf0.0xe
09539c  LAB_09539c: bmovn 0xff10.0x6,0xfdee.0xb
0953a0  bcmp 0xfd58.0xf,0xff10.0x6
0953a4  jnb 0xff10.0x0,0x0953ac
0953a8  bset 0xfd9a.0x7
0953aa  bclr 0xfdf0.0xe
0953ac  LAB_0953ac: movb RL6,0xe2b9
0953b0  movb RL4,0xe2b9
0953b4  movb RL5,0xe2ba
0953b8  cplb RL5
0953ba  cmpb RL4,RL5
0953bc  jmpr cc_EQ,0x0953c2
0953be  bset 0xfd9a.0x7
0953c0  bclr 0xfdf0.0xe
0953c2  LAB_0953c2: jnb 0xfd58.0xd,0x0953ea
0953c6  jb 0xfd92.0xe,0x0953ea
0953ca  movb RL4,0xe2ce
0953ce  cmpb RL4,0x3f3c
0953d2  jmpr cc_C,0x0953ea
0953d4  cmpb RL6,#0x0
0953d6  jmpr cc_NE,0x0953e6
0953d8  bset 0xfd58.0xf
0953da  bclr 0xfdee.0xb
0953dc  jb 0xfd58.0xf,0x0953fa
0953e0  bset 0xfd9a.0x7
0953e2  bclr 0xfdf0.0xe
0953e4  jmpr cc_UC,0x0953fa
0953e6  LAB_0953e6: subb RL6,#0x1
0953e8  jmpr cc_UC,0x0953fa
0953ea  LAB_0953ea: bclr 0xfd58.0xf
0953ec  bset 0xfdee.0xb
0953ee  jnb 0xfd58.0xf,0x0953f6
0953f2  bset 0xfd9a.0x7
0953f4  bclr 0xfdf0.0xe
0953f6  LAB_0953f6: movb RL6,0x3f4b
0953fa  LAB_0953fa: movb 0xe2b9,RL6
0953fe  movb RL4,RL6
095400  cplb RL4
095402  movb 0xe2ba,RL4
095406  cmpb RL6,0xe2b9
09540a  jmpr cc_EQ,0x095410
09540c  bset 0xfd9a.0x7
09540e  bclr 0xfdf0.0xe
095410  LAB_095410: bmovn 0xff10.0x6,0xfdee.0xc
095414  bcmp 0xfd5a.0x0,0xff10.0x6
095418  jnb 0xff10.0x0,0x095420
09541c  bset 0xfd9a.0x7
09541e  bclr 0xfdf0.0xe
095420  LAB_095420: jb 0xfd1e.0x4,0x095430
095424  mov r4,0xc946
095428  jb r4.0x3,0x095430
09542c  jnb 0xfd64.0x9,0x09543e
095430  LAB_095430: bset 0xfd5a.0x0
095432  bclr 0xfdee.0xc
095434  jb 0xfd5a.0x0,0x09544a
095438  bset 0xfd9a.0x7
09543a  bclr 0xfdf0.0xe
09543c  jmpr cc_UC,0x09544a
09543e  LAB_09543e: bclr 0xfd5a.0x0
095440  bset 0xfdee.0xc
095442  jnb 0xfd5a.0x0,0x09544a
095446  bset 0xfd9a.0x7
095448  bclr 0xfdf0.0xe
09544a  LAB_09544a: mov r4,0xd188
09544e  mov r5,0xd18e
095452  cpl r5
095454  cmp r4,r5
095456  jmpr cc_EQ,0x09545c
095458  bset 0xfd9a.0x7
09545a  bclr 0xfdf0.0xe
09545c  LAB_09545c: movbz r9,0xe095
095460  shl r9,#0x6
095462  mov 0xd188,r9
095466  mov r4,r9
095468  cpl r4
09546a  mov 0xd18e,r4
09546e  cmp r9,0xd188
095472  jmpr cc_EQ,0x095478
095474  bset 0xfd9a.0x7
095476  bclr 0xfdf0.0xe
095478  LAB_095478: mov r8,#0x0
09547a  LAB_09547a: mov r1,#0xf52b
09547e  add r1,r8
095480  movb RL4,[r1]
095482  cmpb RL4,#0x10
095486  jmpr cc_NC,0x095492
095488  movb RL4,#0x10
09548c  movb [r8+#0xe2bb],RL4
095490  jmpr cc_UC,0x095498
095492  LAB_095492: movb RL4,[r1]
095494  movb [r8+#0xe2bb],RL4
095498  LAB_095498: add r8,#0x1
09549a  cmp r8,#0x4
09549c  jmpr cc_C,0x09547a
09549e  movb RL4,0xe2ac
0954a2  movb RL5,0xe2b5
0954a6  cplb RL5
0954a8  cmpb RL4,RL5
0954aa  jmpr cc_EQ,0x0954b0
0954ac  bset 0xfd9a.0x7
0954ae  bclr 0xfdf0.0xe
0954b0  LAB_0954b0: movb RL6,0xe2bb
0954b4  movbz r4,RL6
0954b6  mov r5,#0x1c7
0954ba  mulu r4,r5
0954bc  mov r4,0xfe0e
0954c0  shr r4,#0x8
0954c2  movb RL6,RL4
0954c4  movb RL4,RL6
0954c6  cplb RL4
0954c8  movb RL6,RL4
0954ca  movbz r4,RL6
0954cc  mov r5,#0x0
0954ce  mov r5,r4
0954d0  shl r5,#0x8
0954d2  mov r4,0xff1c
0954d6  mov r10,#0x1690
0954da  mov r11,#0x1
0954dc  calls 0x0df670
0954e0  mov r8,r4
0954e2  add r8,#0x28af
0954e6  mov r12,r8
0954e8  movbs r13,0xf533
0954ec  shl r13,#0x8
0954ee  calls 0x099016
0954f2  mov r8,r4
0954f4  mov r4,#0xfa
0954f8  mov 0xfe0e,r8
0954fc  divu r4
0954fe  mov r8,0xfe0e
095502  cmp r8,#0xff
095506  jmpr cc_ULE,0x095510
095508  jmpr cc_UC,0x09550a
09550a  LAB_09550a: mov r4,#0xff
09550e  jmpr cc_UC,0x095512
095510  LAB_095510: mov r4,r8
095512  LAB_095512: movb RL6,RL4
095514  movb RL4,RL6
095516  cplb RL4
095518  movb RL6,RL4
09551a  movb 0xe2ac,RL6
09551e  movb RL4,RL6
095520  cplb RL4
095522  movb 0xe2b5,RL4
095526  cmpb RL6,0xe2ac
09552a  jmpr cc_EQ,0x095530
09552c  bset 0xfd9a.0x7
09552e  bclr 0xfdf0.0xe
095530  LAB_095530: movb RL4,0xe2ad
095534  movb RL5,0xe2b6
095538  cplb RL5
09553a  cmpb RL4,RL5
09553c  jmpr cc_EQ,0x095542
09553e  bset 0xfd9a.0x7
095540  bclr 0xfdf0.0xe
095542  LAB_095542: movb RL6,0xe2bc
095546  movbz r4,RL6
095548  mov r5,#0x1c7
09554c  mulu r4,r5
09554e  mov r4,0xfe0e
095552  shr r4,#0x8
095554  movb RL6,RL4
095556  movb RL4,RL6
095558  cplb RL4
09555a  movb RL6,RL4
09555c  movbz r4,RL6
09555e  mov r5,#0x0
095560  mov r5,r4
095562  shl r5,#0x8
095564  mov r4,0xff1c
095568  mov r10,#0x1690
09556c  mov r11,#0x1
09556e  calls 0x0df670
095572  mov r8,r4
095574  add r8,#0x28af
095578  mov r12,r8
09557a  movbs r13,0xf533
09557e  shl r13,#0x8
095580  calls 0x099016
095584  mov r8,r4
095586  mov r4,#0xfa
09558a  mov 0xfe0e,r8
09558e  divu r4
095590  mov r8,0xfe0e
095594  cmp r8,#0xff
095598  jmpr cc_ULE,0x0955a2
09559a  jmpr cc_UC,0x09559c
09559c  LAB_09559c: mov r4,#0xff
0955a0  jmpr cc_UC,0x0955a4
0955a2  LAB_0955a2: mov r4,r8
0955a4  LAB_0955a4: movb RL6,RL4
0955a6  movb RL4,RL6
0955a8  cplb RL4
0955aa  movb RL6,RL4
0955ac  movb 0xe2ad,RL6
0955b0  movb RL4,RL6
0955b2  cplb RL4
0955b4  movb 0xe2b6,RL4
0955b8  cmpb RL6,0xe2ad
0955bc  jmpr cc_EQ,0x0955c2
0955be  bset 0xfd9a.0x7
0955c0  bclr 0xfdf0.0xe
0955c2  LAB_0955c2: movb RL4,0xe2ae
0955c6  movb RL5,0xe2b7
0955ca  cplb RL5
0955cc  cmpb RL4,RL5
0955ce  jmpr cc_EQ,0x0955d4
0955d0  bset 0xfd9a.0x7
0955d2  bclr 0xfdf0.0xe
0955d4  LAB_0955d4: movb RL6,0xe2bd
0955d8  movbz r4,RL6
0955da  mov r5,#0x1c7
0955de  mulu r4,r5
0955e0  mov r4,0xfe0e
0955e4  shr r4,#0x8
0955e6  movb RL6,RL4
0955e8  movb RL4,RL6
0955ea  cplb RL4
0955ec  movb RL6,RL4
0955ee  movbz r4,RL6
0955f0  mov r5,#0x0
0955f2  mov r5,r4
0955f4  shl r5,#0x8
0955f6  mov r4,0xff1c
0955fa  mov r10,#0x1690
0955fe  mov r11,#0x1
095600  calls 0x0df670
095604  mov r8,r4
095606  add r8,#0x28af
09560a  mov r12,r8
09560c  movbs r13,0xf533
095610  shl r13,#0x8
095612  calls 0x099016
095616  mov r8,r4
095618  mov r4,#0xfa
09561c  mov 0xfe0e,r8
095620  divu r4
095622  mov r8,0xfe0e
095626  cmp r8,#0xff
09562a  jmpr cc_ULE,0x095634
09562c  jmpr cc_UC,0x09562e
09562e  LAB_09562e: mov r4,#0xff
095632  jmpr cc_UC,0x095636
095634  LAB_095634: mov r4,r8
095636  LAB_095636: movb RL6,RL4
095638  movb RL4,RL6
09563a  cplb RL4
09563c  movb RL6,RL4
09563e  movb 0xe2ae,RL6
095642  movb RL4,RL6
095644  cplb RL4
095646  movb 0xe2b7,RL4
09564a  cmpb RL6,0xe2ae
09564e  jmpr cc_EQ,0x095654
095650  bset 0xfd9a.0x7
095652  bclr 0xfdf0.0xe
095654  LAB_095654: movb RL4,0xe2af
095658  movb RL5,0xe2b8
09565c  cplb RL5
09565e  cmpb RL4,RL5
095660  jmpr cc_EQ,0x095666
095662  bset 0xfd9a.0x7
095664  bclr 0xfdf0.0xe
095666  LAB_095666: movb RL6,0xe2be
09566a  movbz r4,RL6
09566c  mov r5,#0x1c7
095670  mulu r4,r5
095672  mov r4,0xfe0e
095676  shr r4,#0x8
095678  movb RL6,RL4
09567a  movb RL4,RL6
09567c  cplb RL4
09567e  movb RL6,RL4
095680  movbz r4,RL6
095682  mov r5,#0x0
095684  mov r5,r4
095686  shl r5,#0x8
095688  mov r4,0xff1c
09568c  mov r10,#0x1690
095690  mov r11,#0x1
095692  calls 0x0df670
095696  mov r8,r4
095698  add r8,#0x28af
09569c  mov r12,r8
09569e  movbs r13,0xf533
0956a2  shl r13,#0x8
0956a4  calls 0x099016
0956a8  mov r8,r4
0956aa  mov r4,#0xfa
0956ae  mov 0xfe0e,r8
0956b2  divu r4
0956b4  mov r8,0xfe0e
0956b8  cmp r8,#0xff
0956bc  jmpr cc_ULE,0x0956c6
0956be  jmpr cc_UC,0x0956c0
0956c0  LAB_0956c0: mov r4,#0xff
0956c4  jmpr cc_UC,0x0956c8
0956c6  LAB_0956c6: mov r4,r8
0956c8  LAB_0956c8: movb RL6,RL4
0956ca  movb RL4,RL6
0956cc  cplb RL4
0956ce  movb RL6,RL4
0956d0  movb 0xe2af,RL6
0956d4  movb RL4,RL6
0956d6  cplb RL4
0956d8  movb 0xe2b8,RL4
0956dc  cmpb RL6,0xe2af
0956e0  jmpr cc_EQ,0x0956e6
0956e2  bset 0xfd9a.0x7
0956e4  bclr 0xfdf0.0xe
0956e6  LAB_0956e6: movb RL4,0xe2ac
0956ea  movb 0xe2b0,RL4
0956ee  movb RL4,0xe2ad
0956f2  movb 0xe2b1,RL4
0956f6  movb RL4,0xe2ae
0956fa  movb 0xe2b2,RL4
0956fe  movb RL4,0xe2af
095702  movb 0xe2b3,RL4
095706  jnb 0xfd58.0xf,0x0957c0
09570a  mov r4,0xd18c
09570e  mov r5,0xd192
095712  cpl r5
095714  cmp r4,r5
095716  jmpr cc_EQ,0x09571c
095718  bset 0xfd9a.0x7
09571a  bclr 0xfdf0.0xe
09571c  LAB_09571c: mov r4,0xd1ac
095720  mov 0xd18c,r4
095724  cpl r4
095726  mov 0xd192,r4
09572a  mov r5,0xd18c
09572e  cmp r5,0xd1ac
095732  jmpr cc_EQ,0x095738
095734  bset 0xfd9a.0x7
095736  bclr 0xfdf0.0xe
095738  LAB_095738: bmovn 0xff10.0x6,0xfdee.0xd
09573c  bcmp 0xfd5a.0x1,0xff10.0x6
095740  jnb 0xff10.0x0,0x095748
095744  bset 0xfd9a.0x7
095746  bclr 0xfdf0.0xe
095748  LAB_095748: movbz r1,0xe182
09574c  and r1,#0x11
095750  cmp r1,#0x1
095752  jmpr cc_EQ,0x095768
095754  cmp r1,#0x11
095758  jmpr cc_NE,0x095776
09575a  movbz r4,0xe182
09575e  and r4,#0xe
095762  cmp r4,#0xe
095766  jmpr cc_EQ,0x095776
095768  LAB_095768: bset 0xfd5a.0x1
09576a  bclr 0xfdee.0xd
09576c  jb 0xfd5a.0x1,0x095782
095770  bset 0xfd9a.0x7
095772  bclr 0xfdf0.0xe
095774  jmpr cc_UC,0x095782
095776  LAB_095776: bclr 0xfd5a.0x1
095778  bset 0xfdee.0xd
09577a  jnb 0xfd5a.0x1,0x095782
09577e  bset 0xfd9a.0x7
095780  bclr 0xfdf0.0xe
095782  LAB_095782: bmovn 0xff10.0x6,0xfdee.0xe
095786  bcmp 0xfd5a.0x2,0xff10.0x6
09578a  jnb 0xff10.0x0,0x095792
09578e  bset 0xfd9a.0x7
095790  bclr 0xfdf0.0xe
095792  LAB_095792: movbz r4,0xe181
095796  and r4,#0x5
095798  cmp r4,#0x1
09579a  jmpr cc_EQ,0x0957a6
09579c  movbz r4,0xe181
0957a0  and r4,#0x7
0957a2  cmp r4,#0x5
0957a4  jmpr cc_NE,0x0957b4
0957a6  LAB_0957a6: bset 0xfd5a.0x2
0957a8  bclr 0xfdee.0xe
0957aa  jb 0xfd5a.0x2,0x0957c0
0957ae  bset 0xfd9a.0x7
0957b0  bclr 0xfdf0.0xe
0957b2  jmpr cc_UC,0x0957c0
0957b4  LAB_0957b4: bclr 0xfd5a.0x2
0957b6  bset 0xfdee.0xe
0957b8  jnb 0xfd5a.0x2,0x0957c0
0957bc  bset 0xfd9a.0x7
0957be  bclr 0xfdf0.0xe
0957c0  LAB_0957c0: mov 0xd18a,0xff1c
0957c4  mov 0xd190,0xff1e
0957c8  mov r4,0xd18a
0957cc  cmp r4,#0x0
0957ce  jmpr cc_EQ,0x0957d4
0957d0  bset 0xfd9a.0x7
0957d2  bclr 0xfdf0.0xe
0957d4  LAB_0957d4: movb RL4,0xe2b4
0957d8  movb RL5,0xe2bf
0957dc  cplb RL5
0957de  cmpb RL4,RL5
0957e0  jmpr cc_EQ,0x0957e6
0957e2  bset 0xfd9a.0x7
0957e4  bclr 0xfdf0.0xe
0957e6  LAB_0957e6: movb RL4,0xe39e
0957ea  movb 0xe2b4,RL4
0957ee  cplb RL4
0957f0  movb 0xe2bf,RL4
0957f4  movb RL5,0xe2b4
0957f8  cmpb RL5,0xe39e
0957fc  jmpr cc_EQ,0x095802
0957fe  bset 0xfd9a.0x7
095800  bclr 0xfdf0.0xe
095802  LAB_095802: bmov 0xfdf8.0x0,0xfd58.0xc
095806  movb RL4,0xe7d7
09580a  cmpb RL4,#0x1
09580c  jmpr cc_ULE,0x095816
09580e  movb RL5,0xe7d6
095812  cmpb RL5,#0x0
095814  jmpr cc_NE,0x095826
095816  LAB_095816: movb RL4,0xe3cd
09581a  cmpb RL4,#0x1
09581c  jmpr cc_ULE,0x0958ac
09581e  movb RL5,0xe3cc
095822  cmpb RL5,#0x0
095824  jmpr cc_EQ,0x0958ac
095826  LAB_095826: mov r4,#0x8
095828  mov 0xf67e,r4
09582c  mov r5,#0x18
095830  mov 0xf67e,r5
095834  mov r4,0x652e
095838  mov r2,[r4]
09583a  bfldl r2,#0x10,#0x10
09583e  mov [r4],r2
095840  mov r4,#0x1
095842  cmp r4,#0x0
095844  jmpr cc_EQ,0x095886
095846  jmpr cc_UC,0x095848
095848  LAB_095848: mov r4,0x652e
09584c  mov r5,[r4]
09584e  jnb r5.0x9,0x095866
095852  jmpr cc_UC,0x095854
095854  LAB_095854: mov r4,0xf67e
095858  and r4,#0xf
09585c  cmp r4,#0x0
09585e  jmpr cc_NE,0x095866
095860  jmpr cc_UC,0x095862
095862  LAB_095862: movb RL4,#0x0
095864  jmpr cc_UC,0x095882
095866  LAB_095866: mov r4,#0x1
095868  mov [-r0],r4
09586a  mov r12,#0x35
09586e  mov r13,0xf67e
095872  mov r14,r4
095874  mov r15,r4
095876  calls 0x0ae28c
09587a  add r0,#0x2
09587c  movb RL4,#0x0
09587e  bmov r4.0x0,0xff10.0x6
095882  LAB_095882: movbs r4,RL4
095884  jmpr cc_UC,0x095892
095886  LAB_095886: mov r4,0x652e
09588a  mov r5,[r4]
09588c  shr r5,#0x8
09588e  and r5,#0x1
095890  mov r4,r5
095892  LAB_095892: cmp r4,#0x0
095894  bmovn 0xff10.0x6,0xff10.0x3
095898  bmov 0xfdf6.0xf,0xff10.0x6
09589c  movb RL4,0xe7d6
0958a0  movb 0xc281,RL4
0958a4  movb RL5,0xe3cc
0958a8  movb 0xc282,RL5
0958ac  LAB_0958ac: jb 0xfdf6.0xe,0x09594a
0958b0  jnb 0xfdf6.0xf,0x09594a
0958b4  movb RL4,0xe7d7
0958b8  cmpb RL4,#0x7
0958ba  jmpr cc_ULE,0x0958c4
0958bc  movb RL5,0xe7d6
0958c0  cmpb RL5,#0x0
0958c2  jmpr cc_NE,0x0958d4
0958c4  LAB_0958c4: movb RL4,0xe3cd
0958c8  cmpb RL4,#0x7
0958ca  jmpr cc_ULE,0x09594a
0958cc  movb RL5,0xe3cc
0958d0  cmpb RL5,#0x0
0958d2  jmpr cc_EQ,0x09594a
0958d4  LAB_0958d4: mov r4,#0x8
0958d6  mov 0xf67e,r4
0958da  mov r5,#0x18
0958de  mov 0xf67e,r5
0958e2  mov r4,0x64b6
0958e6  mov r2,[r4]
0958e8  bfldl r2,#0x10,#0x10
0958ec  mov [r4],r2
0958ee  mov r4,#0x1
0958f0  cmp r4,#0x0
0958f2  jmpr cc_EQ,0x095934
0958f4  jmpr cc_UC,0x0958f6
0958f6  LAB_0958f6: mov r4,0x64b6
0958fa  mov r5,[r4]
0958fc  jnb r5.0x9,0x095914
095900  jmpr cc_UC,0x095902
095902  LAB_095902: mov r4,0xf67e
095906  and r4,#0xf
09590a  cmp r4,#0x0
09590c  jmpr cc_NE,0x095914
09590e  jmpr cc_UC,0x095910
095910  LAB_095910: movb RL4,#0x0
095912  jmpr cc_UC,0x095930
095914  LAB_095914: mov r4,#0x1
095916  mov [-r0],r4
095918  mov r12,#0x29
09591c  mov r13,0xf67e
095920  mov r14,r4
095922  mov r15,r4
095924  calls 0x0ae28c
095928  add r0,#0x2
09592a  movb RL4,#0x0
09592c  bmov r4.0x0,0xff10.0x6
095930  LAB_095930: movbs r4,RL4
095932  jmpr cc_UC,0x095940
095934  LAB_095934: mov r4,0x64b6
095938  mov r5,[r4]
09593a  shr r5,#0x8
09593c  and r5,#0x1
09593e  mov r4,r5
095940  LAB_095940: cmp r4,#0x0
095942  bmovn 0xff10.0x6,0xff10.0x3
095946  bmov 0xfdf6.0xe,0xff10.0x6
09594a  LAB_09594a: mov r6,[r0+]
09594c  mov r8,[r0+]
09594e  mov r9,[r0+]
095950  rets
*/
