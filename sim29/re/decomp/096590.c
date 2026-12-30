// mon_idle_tq_check @ 096590  (1602 bytes)

/* slot 0 (40 ms, flow 0xE3C4): idle err 0xE364 = min(0xD18C>>5, 0x93F94(ECT))-rpm+128; checks P/D
   max(0xCB26,0xCB28)->0xD428 vs 0x93F9C*0x93FA4/2 (+ramp/off-idle 0xF3F51/52/56/2E/3E) -> 0xFD84.5
   (sub 3); checks I 0xCB24->0xD42A vs ramp/caps 0xF3F4F/50/54/57/2C/3E -> 0xFD84.6 (sub 4) (S75
   0a78ca) */

void mon_idle_tq_check(void)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  undefined1 uVar5;
  byte bVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  short sVar10;
  undefined2 uVar11;
  short sVar12;
  ushort uVar13;
  undefined4 uVar14;
  
  cVar4 = v_mon_flow_slot0;
  v_mon_flow_slot0 = cVar4 + 'O';
  bVar3 = v_mon_idle_err;
  bVar2 = v_mon_idle_err_cpl;
  if (bVar3 != (byte)~bVar2) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  uVar9 = v_mon_enable_flags;
  if ((uVar9 & 0x8000) != 0) {
    uVar1 = v_mon_ect;
    bVar3 = lib_map1d_u8_x8(0x7f94,uVar1);
    uVar9 = v_mon_idle_target;
    uVar9 = uVar9 >> 5;
    if (bVar3 <= (byte)uVar9) {
      uVar9 = (ushort)bVar3;
    }
    uVar1 = v_mon_rpm;
    cVar4 = lib_sub_u8_sat_s8(uVar9 & 0xff,uVar1);
    bVar3 = cVar4 + 0x80;
    v_mon_idle_err = bVar3;
    v_mon_idle_err_cpl = ~bVar3;
    bVar2 = v_mon_idle_err;
    if (bVar3 != bVar2) {
      uVar9 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar9 | 0x80;
      uVar9 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar9 & 0xbfff;
    }
  }
  uVar9 = v_mon_idle_p_tq;
  uVar13 = v_mon_idle_p_tq_cpl;
  if (uVar9 != ~uVar13) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  uVar9 = v_mon_cpl_bits_b;
  uVar13 = PSW;
  PSW = uVar13 & 0xffbf | ((uVar9 & 0x40) >> 6 ^ 1) << 6;
  uVar9 = PSW;
  if ((uVar9 & 1) != 0) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  uVar9 = v_mon_idle_p_allow;
  uVar13 = v_mon_idle_p_allow;
  uVar7 = v_mon_idle_p_allow_cpl;
  if (uVar13 != ~uVar7) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  bVar3 = v_mon_idle_p_reason;
  bVar2 = v_mon_idle_p_reason_cpl;
  if (bVar3 != (byte)~bVar2) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  bVar3 = v_mon_idle_p_cnt;
  bVar2 = v_mon_idle_p_cnt_cpl;
  if (bVar3 != (byte)~bVar2) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  bVar3 = v_mon_idle_p_excess;
  bVar2 = v_mon_idle_p_excess_cpl;
  if (bVar3 != (byte)~bVar2) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  uVar13 = v_mon_cpl_bits_b;
  uVar7 = PSW;
  PSW = uVar7 & 0xffbf | ((uVar13 & 0x80) >> 7 ^ 1) << 6;
  uVar13 = PSW;
  if ((uVar13 & 1) != 0) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  uVar13 = v_mon_enable_flags;
  if ((uVar13 & 0x8000) == 0) goto LAB_096930;
  uVar13 = v_mon_cpl_bits_b;
  uVar7 = PSW;
  PSW = uVar7 & 0xffbf | ((uVar13 & 0x200) >> 9 ^ 1) << 6;
  uVar13 = PSW;
  if ((uVar13 & 1) != 0) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  uVar7 = PSW;
  uVar13 = v_mon_tq_flags;
  v_mon_tq_flags = uVar13 & 0xfeff | ((uVar7 & 8) >> 3 ^ 1) << 8;
  uVar13 = PSW;
  uVar7 = PSW;
  PSW = uVar7 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
  uVar7 = PSW;
  uVar13 = v_mon_cpl_bits_b;
  v_mon_cpl_bits_b = uVar13 & 0xfdff | ((uVar7 & 0x40) >> 6 ^ 1) << 9;
  uVar13 = PSW;
  uVar7 = PSW;
  PSW = uVar7 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
  uVar13 = PSW;
  if ((uVar13 & 1) != 0) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  uVar13 = v_mon_cpl_bits_b;
  uVar7 = PSW;
  PSW = uVar7 & 0xffbf | ((uVar13 & 0x400) >> 10 ^ 1) << 6;
  uVar13 = PSW;
  if ((uVar13 & 1) != 0) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  uVar7 = PSW;
  uVar13 = v_mon_tq_flags;
  v_mon_tq_flags = uVar13 & 0xfdff | ((uVar7 & 8) >> 3 ^ 1) << 9;
  uVar13 = PSW;
  uVar7 = PSW;
  PSW = uVar7 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
  uVar7 = PSW;
  uVar13 = v_mon_cpl_bits_b;
  v_mon_cpl_bits_b = uVar13 & 0xfbff | ((uVar7 & 0x40) >> 6 ^ 1) << 10;
  uVar13 = PSW;
  uVar7 = PSW;
  PSW = uVar7 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
  uVar13 = PSW;
  if ((uVar13 & 1) != 0) {
    uVar13 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar13 | 0x80;
    uVar13 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar13 & 0xbfff;
  }
  uVar13 = DAT_00cb26;
  uVar7 = DAT_00cb28;
  if ((short)uVar13 <= (short)uVar7) {
    uVar13 = uVar7;
  }
  v_mon_idle_p_tq = uVar13;
  v_mon_idle_p_tq_cpl = ~uVar13;
  uVar7 = v_mon_idle_p_tq;
  if (uVar13 != uVar7) {
    uVar7 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar7 | 0x80;
    uVar7 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar7 & 0xbfff;
  }
  bVar3 = DAT_00e182;
  uVar1 = v_mon_idle_err;
  uVar5 = lib_map1d_u8_x8(0x7f9c,uVar1);
  uVar1 = v_mon_ect;
  uVar7 = lib_map1d_u8_x8(0x7fa4,uVar1);
  uVar8 = lib_mul_s16_shr8_sat(uVar5,(uVar7 & 0xff) << 7);
  uVar7 = v_mon_state_flags;
  if ((uVar7 & 2) == 0) {
    uVar7 = uVar8;
    if ((bVar3 & 1) != 0) {
      if ((short)uVar13 < 1) {
        uVar7 = 0;
      }
      else {
        uVar11 = v_mon_idle_p_ramp_step;
        uVar13 = v_mon_idle_p_ramp_step;
        uVar7 = v_mon_idle_p_ramp_step_cpl;
        if (uVar13 != ~uVar7) {
          uVar13 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar13 | 0x80;
          uVar13 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar13 & 0xbfff;
        }
        uVar7 = lib_add_sat_s16(uVar9,uVar11);
        if ((short)uVar7 < 0) {
          uVar7 = 0;
        }
      }
    }
  }
  else if ((short)uVar13 < 1) {
    v_mon_idle_p_ramp_step = 0;
    v_mon_idle_p_ramp_step_cpl = 0xffff;
    sVar10 = v_mon_idle_p_ramp_step;
    if (sVar10 != 0) {
      uVar9 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar9 | 0x80;
      uVar9 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar9 & 0xbfff;
    }
    uVar9 = v_mon_tq_flags;
    v_mon_tq_flags = uVar9 & 0xff7f;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 | 0x80;
    uVar9 = v_mon_tq_flags;
    uVar7 = 0;
    if ((uVar9 & 0x80) != 0) {
      uVar9 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar9 | 0x80;
      uVar9 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar9 & 0xbfff;
    }
  }
  else {
    sVar10 = lib_add_u16_s16_sat_s16((ushort)c_mon_idle_p_margin << 5,uVar8);
    if (sVar10 < (short)uVar13) {
      uVar13 = v_mon_tq_flags;
      v_mon_tq_flags = uVar13 | 0x80;
      uVar13 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar13 & 0xff7f;
      uVar11 = PSW;
      uVar13 = v_mon_tq_flags;
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf | ((uVar13 & 0x80) >> 7 ^ 1) << 6;
      uVar13 = PSW;
      uVar7 = uVar9;
      if ((uVar13 & 0x40) != 0) {
        uVar9 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar9 | 0x80;
        uVar9 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar9 & 0xbfff;
      }
    }
    else {
      uVar7 = lib_add_u16_s16_sat_s16((ushort)c_mon_idle_p_ramp_ofs << 5,uVar13);
      lib_mul_s16_u16_s32(-uVar13,c_mon_idle_p_ramp_k);
      uVar14 = lib_rt_div_s32();
      uVar9 = lib_s32_to_s16_sat((short)uVar14,(short)((uint)uVar14 >> 0x10));
      if (uVar9 == 0) {
        uVar9 = 0xffff;
      }
      v_mon_idle_p_ramp_step = uVar9;
      v_mon_idle_p_ramp_step_cpl = ~uVar9;
      uVar13 = v_mon_idle_p_ramp_step;
      if (uVar9 != uVar13) {
        uVar9 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar9 | 0x80;
        uVar9 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar9 & 0xbfff;
      }
      uVar9 = v_mon_tq_flags;
      v_mon_tq_flags = uVar9 & 0xff7f;
      uVar9 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar9 | 0x80;
      uVar9 = v_mon_tq_flags;
      if ((uVar9 & 0x80) != 0) {
        uVar9 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar9 | 0x80;
        uVar9 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar9 & 0xbfff;
      }
    }
  }
  uVar11 = v_mon_idle_p_tq;
  sVar10 = lib_sub_sat_s16(uVar11,uVar7);
  bVar6 = lib_s16_to_s8_sat(sVar10 / 0x40);
  v_mon_idle_p_excess = bVar6;
  v_mon_idle_p_excess_cpl = ~bVar6;
  bVar2 = v_mon_idle_p_excess;
  if (bVar6 != bVar2) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  uVar9 = v_mon_tq_flags;
  if ((uVar9 & 0x100) == 0) {
    if ((bVar3 & 1) == 1) {
      sVar10 = v_mon_idle_p_tq;
      sVar12 = v_mon_idle_p_tq;
      if (((short)(uVar7 - sVar12) < 0 != SBORROW2(uVar7,sVar10)) ||
         (uVar9 = v_mon_tq_flags, (uVar9 & 0x80) != 0)) {
        bVar3 = 1;
        goto LAB_0968ce;
      }
    }
    if ((((bVar3 & 1) == 0) && (sVar10 = v_mon_idle_p_tq, 0 < sVar10)) &&
       (bVar3 = v_mon_idle_err, bVar3 < c_mon_idle_err_off_thr)) {
      bVar3 = 2;
    }
    else {
      bVar3 = 0;
    }
  }
  else {
    uVar9 = v_mon_tq_flags;
    if ((uVar9 & 0x200) != 0) {
      sVar10 = v_mon_idle_p_tq;
      sVar12 = v_mon_idle_p_tq;
      if (((short)(uVar8 - sVar12) < 0 != SBORROW2(uVar8,sVar10)) &&
         (bVar3 = v_mon_idle_err, c_mon_idle_err_off_thr < bVar3)) {
        bVar3 = 3;
        goto LAB_0968ce;
      }
    }
    sVar10 = v_mon_idle_p_tq;
    sVar12 = v_mon_idle_p_tq;
    if (((short)((ushort)c_mon_idle_p_off_max * 0x20 - sVar12) < 0 ==
         SBORROW2((ushort)c_mon_idle_p_off_max * 0x20,sVar10)) ||
       (bVar3 = v_mon_idle_err, c_mon_idle_err_off_thr <= bVar3)) {
      bVar3 = 0;
    }
    else {
      bVar3 = 4;
    }
  }
LAB_0968ce:
  if (bVar3 == 0) {
    mon_cnt_dec(0xe366,0xe36c);
  }
  else {
    mon_cnt_inc(0xe366,0xe36c,c_mon_idle_p_step,c_mon_idle_p_lim);
    uVar9 = PSW;
    if ((uVar9 & 0x40) != 0) {
      uVar9 = v_mon_tq_flags;
      v_mon_tq_flags = uVar9 | 0x20;
      uVar9 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar9 & 0xffbf;
      uVar9 = v_mon_tq_flags;
      if ((uVar9 & 0x20) == 0) {
        uVar9 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar9 | 0x80;
        uVar9 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar9 & 0xbfff;
      }
    }
  }
  v_mon_idle_p_allow = uVar7;
  v_mon_idle_p_allow_cpl = ~uVar7;
  uVar9 = v_mon_idle_p_allow;
  if (uVar7 != uVar9) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  v_mon_idle_p_reason = bVar3;
  v_mon_idle_p_reason_cpl = ~bVar3;
  bVar2 = v_mon_idle_p_reason;
  if (bVar3 != bVar2) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
LAB_096930:
  uVar9 = v_mon_cpl_bits_b;
  uVar13 = PSW;
  PSW = uVar13 & 0xffbf | ((uVar9 & 0x100) >> 8 ^ 1) << 6;
  uVar9 = PSW;
  if ((uVar9 & 1) != 0) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  uVar9 = v_mon_idle_i_tq;
  uVar13 = v_mon_idle_i_tq_cpl;
  if (uVar9 != ~uVar13) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  sVar10 = v_mon_idle_i_allow;
  uVar9 = v_mon_idle_i_allow;
  uVar13 = v_mon_idle_i_allow_cpl;
  if (uVar9 != ~uVar13) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  bVar3 = v_mon_idle_i_excess;
  bVar2 = v_mon_idle_i_excess_cpl;
  if (bVar3 != (byte)~bVar2) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  bVar3 = v_mon_idle_i_cnt;
  bVar2 = v_mon_idle_i_cnt_cpl;
  if (bVar3 != (byte)~bVar2) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  bVar3 = v_mon_idle_i_reason;
  bVar2 = v_mon_idle_i_reason_cpl;
  if (bVar3 != (byte)~bVar2) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  uVar9 = v_mon_enable_flags;
  if ((uVar9 & 0x8000) != 0) {
    uVar9 = v_idle_i_tq;
    v_mon_idle_i_tq = uVar9;
    v_mon_idle_i_tq_cpl = ~uVar9;
    uVar13 = v_mon_idle_i_tq;
    if (uVar9 != uVar13) {
      uVar13 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar13 | 0x80;
      uVar13 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar13 & 0xbfff;
    }
    bVar3 = DAT_00e181;
    uVar13 = v_mon_state_flags;
    if ((uVar13 & 4) == 0) {
      if ((bVar3 & 1) == 0) {
        uVar7 = 0x7fff;
      }
      else {
        uVar13 = v_mon_idle_i_ramp_step;
        uVar7 = v_mon_idle_i_ramp_step;
        uVar8 = v_mon_idle_i_ramp_step_cpl;
        if (uVar7 != ~uVar8) {
          uVar7 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar7 | 0x80;
          uVar7 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar7 & 0xbfff;
        }
        sVar12 = lib_sub_u16_s16_sat_s16((ushort)c_mon_idle_i_floor << 5,uVar9);
        if (sVar12 < 0) {
          uVar14 = lib_add_sat_s32(sVar10 >> 0xf,uVar13 * 4,
                                   (((short)uVar13 >> 0xf) * 2 + (ushort)CARRY2(uVar13,uVar13)) * 2
                                   + (ushort)CARRY2(uVar13 * 2,uVar13 * 2));
          uVar7 = lib_s32_to_s16_sat((short)uVar14,(short)((uint)uVar14 >> 0x10));
          if ((short)uVar7 <= (short)((ushort)c_mon_idle_i_floor * 0x80)) {
            uVar7 = (ushort)c_mon_idle_i_floor * 0x80;
          }
        }
        else {
          uVar7 = (ushort)c_mon_idle_i_floor << 7;
        }
      }
    }
    else {
      sVar10 = lib_sub_u16_s16_sat_s16((ushort)c_mon_idle_i_floor << 5,uVar9);
      if (sVar10 < 0) {
        uVar11 = lib_add_u16_s16_sat_s16((ushort)c_mon_idle_i_ramp_ofs << 5,uVar9);
        uVar7 = lib_shl2_sat_s16(uVar11);
        lib_mul_s16_u16_s32(sVar10,c_mon_idle_i_ramp_k);
        uVar14 = lib_rt_div_s32();
        uVar13 = lib_s32_to_s16_sat((short)uVar14,(short)((uint)uVar14 >> 0x10));
        if (uVar13 == 0) {
          uVar13 = 0xffff;
        }
      }
      else {
        uVar7 = (ushort)c_mon_idle_i_floor << 7;
        uVar13 = 0;
      }
      v_mon_idle_i_ramp_step = uVar13;
      v_mon_idle_i_ramp_step_cpl = ~uVar13;
      uVar8 = v_mon_idle_i_ramp_step;
      if (uVar13 != uVar8) {
        uVar13 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar13 | 0x80;
        uVar13 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar13 & 0xbfff;
      }
    }
    sVar10 = lib_sub_sat_s16(uVar9,(short)uVar7 / 4);
    bVar6 = lib_s16_to_s8_sat(sVar10 / 0x40);
    v_mon_idle_i_excess = bVar6;
    v_mon_idle_i_excess_cpl = ~bVar6;
    bVar2 = v_mon_idle_i_excess;
    if (bVar6 != bVar2) {
      uVar13 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar13 | 0x80;
      uVar13 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar13 & 0xbfff;
    }
    uVar13 = v_mon_tq_flags;
    if ((uVar13 & 0x100) == 0) {
      if (((bVar3 & 1) == 1) &&
         (((short)uVar7 >> 2 < (short)uVar9 ||
          ((short)((ushort)c_mon_idle_i_max * 0x20) < (short)uVar9)))) {
        bVar3 = 1;
      }
      else if ((((bVar3 & 1) == 0) && (bVar3 = v_mon_idle_err, bVar3 < c_mon_idle_err_off_thr)) &&
              ((short)((ushort)c_mon_idle_i_floor * 0x20) < (short)uVar9)) {
        bVar3 = 2;
      }
      else {
        bVar3 = 0;
      }
    }
    else {
      uVar13 = v_mon_tq_flags;
      if ((((uVar13 & 0x200) == 0) || ((short)uVar9 <= (short)((ushort)c_mon_idle_i_max * 0x20))) ||
         (bVar3 = v_mon_idle_err, bVar3 <= c_mon_idle_err_off_thr)) {
        if ((c_mon_idle_i_off_max < (short)uVar9) &&
           (bVar3 = v_mon_idle_err, bVar3 < c_mon_idle_err_off_thr)) {
          bVar3 = 4;
        }
        else {
          bVar3 = 0;
        }
      }
      else {
        bVar3 = 3;
      }
    }
    if (bVar3 == 0) {
      mon_cnt_dec(0xe369,0xe36f);
    }
    else {
      mon_cnt_inc(0xe369,0xe36f,c_mon_idle_i_step,c_mon_idle_i_lim);
      uVar9 = PSW;
      if ((uVar9 & 0x40) != 0) {
        uVar9 = v_mon_tq_flags;
        v_mon_tq_flags = uVar9 | 0x40;
        uVar9 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar9 & 0xfeff;
        uVar9 = v_mon_tq_flags;
        if ((uVar9 & 0x40) == 0) {
          uVar9 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar9 | 0x80;
          uVar9 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar9 & 0xbfff;
        }
      }
    }
    v_mon_idle_i_allow = uVar7;
    v_mon_idle_i_allow_cpl = ~uVar7;
    uVar9 = v_mon_idle_i_allow;
    if (uVar7 != uVar9) {
      uVar9 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar9 | 0x80;
      uVar9 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar9 & 0xbfff;
    }
    v_mon_idle_i_reason = bVar3;
    v_mon_idle_i_reason_cpl = ~bVar3;
    bVar2 = v_mon_idle_i_reason;
    if (bVar3 != bVar2) {
      uVar9 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar9 | 0x80;
      uVar9 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar9 & 0xbfff;
    }
  }
  cVar4 = v_mon_flow_slot0;
  v_mon_flow_slot0 = cVar4 << 4;
  return;
}


/* ---- disassembly ----
096590  mov [-r0],r9
096592  mov [-r0],r8
096594  mov [-r0],r7
096596  mov [-r0],r6
096598  movb RL4,#0x4f
09659c  addb 0xe3c4,RL4
0965a0  movb RL4,0xe364
0965a4  movb RL5,0xe36b
0965a8  cplb RL5
0965aa  cmpb RL4,RL5
0965ac  jmpr cc_EQ,0x0965b2
0965ae  bset 0xfd9a.0x7
0965b0  bclr 0xfdf0.0xe
0965b2  LAB_0965b2: jnb 0xfd58.0xf,0x0965fe
0965b6  mov r12,#0x7f94
0965ba  movbz r13,0xe305
0965be  calls 0x0979ca
0965c2  movb RL6,RL4
0965c4  mov r7,0xd18c
0965c8  shr r7,#0x5
0965ca  mov r4,r7
0965cc  cmpb RL4,RL6
0965ce  jmpr cc_NC,0x0965d6
0965d0  jmpr cc_UC,0x0965d2
0965d2  LAB_0965d2: mov r4,r7
0965d4  jmpr cc_UC,0x0965d8
0965d6  LAB_0965d6: movb RL4,RL6
0965d8  LAB_0965d8: movbz r12,RL4
0965da  movbz r13,0xe2ce
0965de  calls 0x0990aa
0965e2  addb RL4,#0x80
0965e6  movb RL6,RL4
0965e8  movb 0xe364,RL6
0965ec  movb RL4,RL6
0965ee  cplb RL4
0965f0  movb 0xe36b,RL4
0965f4  cmpb RL6,0xe364
0965f8  jmpr cc_EQ,0x0965fe
0965fa  bset 0xfd9a.0x7
0965fc  bclr 0xfdf0.0xe
0965fe  LAB_0965fe: mov r4,0xd428
096602  mov r5,0xd434
096606  cpl r5
096608  cmp r4,r5
09660a  jmpr cc_EQ,0x096610
09660c  bset 0xfd9a.0x7
09660e  bclr 0xfdf0.0xe
096610  LAB_096610: bmovn 0xff10.0x6,0xfdf0.0x6
096614  bcmp 0xfd84.0x5,0xff10.0x6
096618  jnb 0xff10.0x0,0x096620
09661c  bset 0xfd9a.0x7
09661e  bclr 0xfdf0.0xe
096620  LAB_096620: mov r8,0xd42c
096624  mov r4,0xd42c
096628  mov r5,0xd436
09662c  cpl r5
09662e  cmp r4,r5
096630  jmpr cc_EQ,0x096636
096632  bset 0xfd9a.0x7
096634  bclr 0xfdf0.0xe
096636  LAB_096636: movb RL4,0xe367
09663a  movb RL5,0xe36e
09663e  cplb RL5
096640  cmpb RL4,RL5
096642  jmpr cc_EQ,0x096648
096644  bset 0xfd9a.0x7
096646  bclr 0xfdf0.0xe
096648  LAB_096648: movb RL4,0xe366
09664c  movb RL5,0xe36c
096650  cplb RL5
096652  cmpb RL4,RL5
096654  jmpr cc_EQ,0x09665a
096656  bset 0xfd9a.0x7
096658  bclr 0xfdf0.0xe
09665a  LAB_09665a: movb RL4,0xe365
09665e  movb RL5,0xe36d
096662  cplb RL5
096664  cmpb RL4,RL5
096666  jmpr cc_EQ,0x09666c
096668  bset 0xfd9a.0x7
09666a  bclr 0xfdf0.0xe
09666c  LAB_09666c: bmovn 0xff10.0x6,0xfdf0.0x7
096670  bcmp 0xfd84.0x7,0xff10.0x6
096674  jnb 0xff10.0x0,0x09667c
096678  bset 0xfd9a.0x7
09667a  bclr 0xfdf0.0xe
09667c  LAB_09667c: jb 0xfd58.0xf,0x096684
096680  jmpa cc_UC,0x096930
096684  LAB_096684: bmovn 0xff10.0x6,0xfdf0.0x9
096688  bcmp 0xfd84.0x8,0xff10.0x6
09668c  jnb 0xff10.0x0,0x096694
096690  bset 0xfd9a.0x7
096692  bclr 0xfdf0.0xe
096694  LAB_096694: movb RL6,#0x0
096696  bmov r6.0x0,0xfd3c.0xe
09669a  cmpb RL6,#0x0
09669c  bmovn 0xfd84.0x8,0xff10.0x3
0966a0  cmpb RL6,#0x0
0966a2  bmovn 0xff10.0x6,0xff10.0x3
0966a6  bmovn 0xfdf0.0x9,0xff10.0x6
0966aa  cmpb RL6,#0x0
0966ac  bmovn 0xff10.0x6,0xff10.0x3
0966b0  bcmp 0xfd84.0x8,0xff10.0x6
0966b4  jnb 0xff10.0x0,0x0966bc
0966b8  bset 0xfd9a.0x7
0966ba  bclr 0xfdf0.0xe
0966bc  LAB_0966bc: bmovn 0xff10.0x6,0xfdf0.0xa
0966c0  bcmp 0xfd84.0x9,0xff10.0x6
0966c4  jnb 0xff10.0x0,0x0966cc
0966c8  bset 0xfd9a.0x7
0966ca  bclr 0xfdf0.0xe
0966cc  LAB_0966cc: movb RL6,#0x0
0966ce  bmov r6.0x0,0xfd30.0xa
0966d2  cmpb RL6,#0x0
0966d4  bmovn 0xfd84.0x9,0xff10.0x3
0966d8  cmpb RL6,#0x0
0966da  bmovn 0xff10.0x6,0xff10.0x3
0966de  bmovn 0xfdf0.0xa,0xff10.0x6
0966e2  cmpb RL6,#0x0
0966e4  bmovn 0xff10.0x6,0xff10.0x3
0966e8  bcmp 0xfd84.0x9,0xff10.0x6
0966ec  jnb 0xff10.0x0,0x0966f4
0966f0  bset 0xfd9a.0x7
0966f2  bclr 0xfdf0.0xe
0966f4  LAB_0966f4: mov r7,0xcb26
0966f8  mov r9,0xcb28
0966fc  cmp r7,r9
0966fe  jmpr cc_SLE,0x096706
096700  jmpr cc_UC,0x096702
096702  LAB_096702: mov r9,r7
096704  jmpr cc_UC,0x096706
096706  LAB_096706: mov 0xd428,r9
09670a  mov r4,r9
09670c  cpl r4
09670e  mov 0xd434,r4
096712  cmp r9,0xd428
096716  jmpr cc_EQ,0x09671c
096718  bset 0xfd9a.0x7
09671a  bclr 0xfdf0.0xe
09671c  LAB_09671c: movb RL6,0xe182
096720  mov r12,#0x7f9c
096724  movbz r13,0xe364
096728  calls 0x0979ca
09672c  movbz r7,RL4
09672e  mov r12,#0x7fa4
096732  movbz r13,0xe305
096736  calls 0x0979ca
09673a  movbz r13,RL4
09673c  shl r13,#0x7
09673e  mov r12,r7
096740  calls 0x098d14
096744  mov r7,r4
096746  jnb 0xfd5a.0x1,0x0967ec
09674a  cmp r9,#0x0
09674c  jmpr cc_SLE,0x0967c8
09674e  movbz r12,0x3f52
096752  shl r12,#0x5
096754  mov r13,r7
096756  calls 0x098570
09675a  cmp r9,r4
09675c  jmpr cc_SLE,0x096770
09675e  bset 0xfd84.0x7
096760  bclr 0xfdf0.0x7
096762  bmovn 0xff10.0x6,0xfd84.0x7
096766  jnb 0xff10.0x6,0x096826
09676a  bset 0xfd9a.0x7
09676c  bclr 0xfdf0.0xe
09676e  jmpr cc_UC,0x096826
096770  LAB_096770: movbz r12,0x3f51
096774  shl r12,#0x5
096776  mov r13,r9
096778  calls 0x098570
09677c  mov r8,r4
09677e  mov r12,r9
096780  neg r12
096782  mov r13,0x3f2e
096786  calls 0x098bfa
09678a  mov r10,#0x1f40
09678e  mov r11,#0x0
096790  calls 0x0df60a
096794  mov r12,r4
096796  mov r13,r5
096798  calls 0x098f22
09679c  mov r9,r4
09679e  cmp r9,#0x0
0967a0  jmpr cc_NE,0x0967a4
0967a2  sub r9,#0x1
0967a4  LAB_0967a4: mov 0xd430,r9
0967a8  mov r4,r9
0967aa  cpl r4
0967ac  mov 0xd438,r4
0967b0  cmp r9,0xd430
0967b4  jmpr cc_EQ,0x0967ba
0967b6  bset 0xfd9a.0x7
0967b8  bclr 0xfdf0.0xe
0967ba  LAB_0967ba: bclr 0xfd84.0x7
0967bc  bset 0xfdf0.0x7
0967be  jnb 0xfd84.0x7,0x096826
0967c2  bset 0xfd9a.0x7
0967c4  bclr 0xfdf0.0xe
0967c6  jmpr cc_UC,0x096826
0967c8  LAB_0967c8: mov r8,#0x0
0967ca  mov 0xd430,0xff1c
0967ce  mov 0xd438,0xff1e
0967d2  mov r4,0xd430
0967d6  cmp r4,#0x0
0967d8  jmpr cc_EQ,0x0967de
0967da  bset 0xfd9a.0x7
0967dc  bclr 0xfdf0.0xe
0967de  LAB_0967de: bclr 0xfd84.0x7
0967e0  bset 0xfdf0.0x7
0967e2  jnb 0xfd84.0x7,0x096826
0967e6  bset 0xfd9a.0x7
0967e8  bclr 0xfdf0.0xe
0967ea  jmpr cc_UC,0x096826
0967ec  LAB_0967ec: movbz r4,RL6
0967ee  and r4,#0x1
0967f0  cmp r4,#0x0
0967f2  jmpr cc_NE,0x0967f8
0967f4  mov r8,r7
0967f6  jmpr cc_UC,0x096826
0967f8  LAB_0967f8: cmp r9,#0x0
0967fa  jmpr cc_SLE,0x096824
0967fc  mov r9,0xd430
096800  mov r4,0xd430
096804  mov r5,0xd438
096808  cpl r5
09680a  cmp r4,r5
09680c  jmpr cc_EQ,0x096812
09680e  bset 0xfd9a.0x7
096810  bclr 0xfdf0.0xe
096812  LAB_096812: mov r12,r8
096814  mov r13,r9
096816  calls 0x0984b2
09681a  mov r8,r4
09681c  cmp r8,#0x0
09681e  jmpr cc_SGE,0x096826
096820  mov r8,#0x0
096822  jmpr cc_UC,0x096826
096824  LAB_096824: mov r8,#0x0
096826  LAB_096826: mov r12,0xd428
09682a  mov r13,r8
09682c  calls 0x09904a
096830  mov r12,r4
096832  mov r4,#0x40
096836  mov 0xfe0e,r12
09683a  div r4
09683c  mov r12,0xfe0e
096840  calls 0x098f5c
096844  movbs r9,RL4
096846  mov r1,r9
096848  movb 0xe365,RL1
09684c  movb RL4,RL1
09684e  cplb RL4
096850  movb 0xe36d,RL4
096854  cmpb RL1,0xe365
096858  jmpr cc_EQ,0x09685e
09685a  bset 0xfd9a.0x7
09685c  bclr 0xfdf0.0xe
09685e  LAB_09685e: jb 0xfd84.0x8,0x09689a
096862  movbz r4,RL6
096864  and r4,#0x1
096866  cmp r4,#0x1
096868  jmpr cc_NE,0x096878
09686a  cmp r8,0xd428
09686e  jmpr cc_SLT,0x096874
096870  jnb 0xfd84.0x7,0x096878
096874  LAB_096874: movb RL6,#0x1
096876  jmpr cc_UC,0x0968ce
096878  LAB_096878: movbz r4,RL6
09687a  and r4,#0x1
09687c  cmp r4,#0x0
09687e  jmpr cc_NE,0x096896
096880  mov r4,0xd428
096884  cmp r4,#0x0
096886  jmpr cc_SLE,0x096896
096888  movb RL4,0xe364
09688c  cmpb RL4,0x3f3e
096890  jmpr cc_NC,0x096896
096892  movb RL6,#0x2
096894  jmpr cc_UC,0x0968ce
096896  LAB_096896: movb RL6,#0x0
096898  jmpr cc_UC,0x0968ce
09689a  LAB_09689a: jnb 0xfd84.0x9,0x0968b2
09689e  cmp r7,0xd428
0968a2  jmpr cc_SGE,0x0968b2
0968a4  movb RL4,0xe364
0968a8  cmpb RL4,0x3f3e
0968ac  jmpr cc_ULE,0x0968b2
0968ae  movb RL6,#0x3
0968b0  jmpr cc_UC,0x0968ce
0968b2  LAB_0968b2: movbz r4,0x3f56
0968b6  shl r4,#0x5
0968b8  cmp r4,0xd428
0968bc  jmpr cc_SGE,0x0968cc
0968be  movb RL4,0xe364
0968c2  cmpb RL4,0x3f3e
0968c6  jmpr cc_NC,0x0968cc
0968c8  movb RL6,#0x4
0968ca  jmpr cc_UC,0x0968ce
0968cc  LAB_0968cc: movb RL6,#0x0
0968ce  LAB_0968ce: cmpb RL6,#0x0
0968d0  jmpr cc_EQ,0x0968f8
0968d2  mov r12,#0xe366
0968d6  mov r13,#0xe36c
0968da  movbz r14,0x3f0b
0968de  movbz r15,0x3f1a
0968e2  calls 0x094002
0968e6  jnb 0xff10.0x6,0x096904
0968ea  bset 0xfd84.0x5
0968ec  bclr 0xfdf0.0x6
0968ee  jb 0xfd84.0x5,0x096904
0968f2  bset 0xfd9a.0x7
0968f4  bclr 0xfdf0.0xe
0968f6  jmpr cc_UC,0x096904
0968f8  LAB_0968f8: mov r12,#0xe366
0968fc  mov r13,#0xe36c
096900  calls 0x094046
096904  LAB_096904: mov 0xd42c,r8
096908  mov r4,r8
09690a  cpl r4
09690c  mov 0xd436,r4
096910  cmp r8,0xd42c
096914  jmpr cc_EQ,0x09691a
096916  bset 0xfd9a.0x7
096918  bclr 0xfdf0.0xe
09691a  LAB_09691a: movb 0xe367,RL6
09691e  movb RL4,RL6
096920  cplb RL4
096922  movb 0xe36e,RL4
096926  cmpb RL6,0xe367
09692a  jmpr cc_EQ,0x096930
09692c  bset 0xfd9a.0x7
09692e  bclr 0xfdf0.0xe
096930  LAB_096930: bmovn 0xff10.0x6,0xfdf0.0x8
096934  bcmp 0xfd84.0x6,0xff10.0x6
096938  jnb 0xff10.0x0,0x096940
09693c  bset 0xfd9a.0x7
09693e  bclr 0xfdf0.0xe
096940  LAB_096940: mov r4,0xd42a
096944  mov r5,0xd43a
096948  cpl r5
09694a  cmp r4,r5
09694c  jmpr cc_EQ,0x096952
09694e  bset 0xfd9a.0x7
096950  bclr 0xfdf0.0xe
096952  LAB_096952: mov r8,0xd42e
096956  mov r4,0xd42e
09695a  mov r5,0xd43c
09695e  cpl r5
096960  cmp r4,r5
096962  jmpr cc_EQ,0x096968
096964  bset 0xfd9a.0x7
096966  bclr 0xfdf0.0xe
096968  LAB_096968: movb RL4,0xe368
09696c  movb RL5,0xe370
096970  cplb RL5
096972  cmpb RL4,RL5
096974  jmpr cc_EQ,0x09697a
096976  bset 0xfd9a.0x7
096978  bclr 0xfdf0.0xe
09697a  LAB_09697a: movb RL4,0xe369
09697e  movb RL5,0xe36f
096982  cplb RL5
096984  cmpb RL4,RL5
096986  jmpr cc_EQ,0x09698c
096988  bset 0xfd9a.0x7
09698a  bclr 0xfdf0.0xe
09698c  LAB_09698c: movb RL4,0xe36a
096990  movb RL5,0xe371
096994  cplb RL5
096996  cmpb RL4,RL5
096998  jmpr cc_EQ,0x09699e
09699a  bset 0xfd9a.0x7
09699c  bclr 0xfdf0.0xe
09699e  LAB_09699e: jb 0xfd58.0xf,0x0969a6
0969a2  jmpa cc_UC,0x096bbe
0969a6  LAB_0969a6: mov r7,0xcb24
0969aa  mov 0xd42a,r7
0969ae  mov r4,r7
0969b0  cpl r4
0969b2  mov 0xd43a,r4
0969b6  cmp r7,0xd42a
0969ba  jmpr cc_EQ,0x0969c0
0969bc  bset 0xfd9a.0x7
0969be  bclr 0xfdf0.0xe
0969c0  LAB_0969c0: movb RL6,0xe181
0969c4  jnb 0xfd5a.0x2,0x096a34
0969c8  movbz r12,0x3f57
0969cc  shl r12,#0x5
0969ce  mov r13,r7
0969d0  calls 0x0990c6
0969d4  mov r9,r4
0969d6  cmp r4,#0x0
0969d8  jmpr cc_SGE,0x096a14
0969da  movbz r12,0x3f4f
0969de  shl r12,#0x5
0969e0  mov r13,r7
0969e2  calls 0x098570
0969e6  mov r12,r4
0969e8  calls 0x098e9a
0969ec  mov r8,r4
0969ee  mov r12,r9
0969f0  mov r13,0x3f2c
0969f4  calls 0x098bfa
0969f8  mov r10,#0x1f40
0969fc  mov r11,#0x0
0969fe  calls 0x0df60a
096a02  mov r12,r4
096a04  mov r13,r5
096a06  calls 0x098f22
096a0a  mov r9,r4
096a0c  cmp r9,#0x0
096a0e  jmpr cc_NE,0x096a1c
096a10  sub r9,#0x1
096a12  jmpr cc_UC,0x096a1c
096a14  LAB_096a14: movbz r8,0x3f57
096a18  shl r8,#0x7
096a1a  mov r9,#0x0
096a1c  LAB_096a1c: mov 0xd432,r9
096a20  mov r4,r9
096a22  cpl r4
096a24  mov 0xd43e,r4
096a28  cmp r9,0xd432
096a2c  jmpr cc_EQ,0x096aa2
096a2e  bset 0xfd9a.0x7
096a30  bclr 0xfdf0.0xe
096a32  jmpr cc_UC,0x096aa2
096a34  LAB_096a34: movbz r4,RL6
096a36  and r4,#0x1
096a38  cmp r4,#0x0
096a3a  jmpr cc_NE,0x096a42
096a3c  mov r8,#0x7fff
096a40  jmpr cc_UC,0x096aa2
096a42  LAB_096a42: mov r9,0xd432
096a46  mov r4,0xd432
096a4a  mov r5,0xd43e
096a4e  cpl r5
096a50  cmp r4,r5
096a52  jmpr cc_EQ,0x096a58
096a54  bset 0xfd9a.0x7
096a56  bclr 0xfdf0.0xe
096a58  LAB_096a58: movbz r12,0x3f57
096a5c  shl r12,#0x5
096a5e  mov r13,r7
096a60  calls 0x0990c6
096a64  cmp r4,#0x0
096a66  jmpr cc_SGE,0x096a9c
096a68  mov r12,r8
096a6a  mov r13,r12
096a6c  ashr r13,#0xf
096a6e  mov r14,r9
096a70  mov r15,r14
096a72  ashr r15,#0xf
096a74  add r14,r14
096a76  addc r15,r15
096a78  add r14,r14
096a7a  addc r15,r15
096a7c  calls 0x098480
096a80  mov r12,r4
096a82  mov r13,r5
096a84  calls 0x098f22
096a88  mov r8,r4
096a8a  movbz r1,0x3f57
096a8e  shl r1,#0x7
096a90  cmp r8,r1
096a92  jmpr cc_SLE,0x096a98
096a94  jmpr cc_UC,0x096a96
096a96  LAB_096a96: jmpr cc_UC,0x096a9a
096a98  LAB_096a98: mov r8,r1
096a9a  LAB_096a9a: jmpr cc_UC,0x096aa2
096a9c  LAB_096a9c: movbz r8,0x3f57
096aa0  shl r8,#0x7
096aa2  LAB_096aa2: mov r12,r7
096aa4  mov r4,#0x4
096aa6  mov r13,r8
096aa8  mov 0xfe0e,r13
096aac  div r4
096aae  mov r13,0xfe0e
096ab2  calls 0x09904a
096ab6  mov r12,r4
096ab8  mov r4,#0x40
096abc  mov 0xfe0e,r12
096ac0  div r4
096ac2  mov r12,0xfe0e
096ac6  calls 0x098f5c
096aca  movbs r9,RL4
096acc  mov r1,r9
096ace  movb 0xe368,RL1
096ad2  movb RL4,RL1
096ad4  cplb RL4
096ad6  movb 0xe370,RL4
096ada  cmpb RL1,0xe368
096ade  jmpr cc_EQ,0x096ae4
096ae0  bset 0xfd9a.0x7
096ae2  bclr 0xfdf0.0xe
096ae4  LAB_096ae4: jb 0xfd84.0x8,0x096b2a
096ae8  movbz r4,RL6
096aea  and r4,#0x1
096aec  cmp r4,#0x1
096aee  jmpr cc_NE,0x096b06
096af0  mov r4,r8
096af2  ashr r4,#0x2
096af4  cmp r7,r4
096af6  jmpr cc_SGT,0x096b02
096af8  movbz r4,0x3f50
096afc  shl r4,#0x5
096afe  cmp r7,r4
096b00  jmpr cc_SLE,0x096b06
096b02  LAB_096b02: movb RL6,#0x1
096b04  jmpr cc_UC,0x096b5c
096b06  LAB_096b06: movbz r4,RL6
096b08  and r4,#0x1
096b0a  cmp r4,#0x0
096b0c  jmpr cc_NE,0x096b26
096b0e  movb RL4,0xe364
096b12  cmpb RL4,0x3f3e
096b16  jmpr cc_NC,0x096b26
096b18  movbz r4,0x3f57
096b1c  shl r4,#0x5
096b1e  cmp r7,r4
096b20  jmpr cc_SLE,0x096b26
096b22  movb RL6,#0x2
096b24  jmpr cc_UC,0x096b5c
096b26  LAB_096b26: movb RL6,#0x0
096b28  jmpr cc_UC,0x096b5c
096b2a  LAB_096b2a: jnb 0xfd84.0x9,0x096b46
096b2e  movbz r4,0x3f50
096b32  shl r4,#0x5
096b34  cmp r7,r4
096b36  jmpr cc_SLE,0x096b46
096b38  movb RL4,0xe364
096b3c  cmpb RL4,0x3f3e
096b40  jmpr cc_ULE,0x096b46
096b42  movb RL6,#0x3
096b44  jmpr cc_UC,0x096b5c
096b46  LAB_096b46: cmp r7,0x3f54
096b4a  jmpr cc_SLE,0x096b5a
096b4c  movb RL4,0xe364
096b50  cmpb RL4,0x3f3e
096b54  jmpr cc_NC,0x096b5a
096b56  movb RL6,#0x4
096b58  jmpr cc_UC,0x096b5c
096b5a  LAB_096b5a: movb RL6,#0x0
096b5c  LAB_096b5c: cmpb RL6,#0x0
096b5e  jmpr cc_EQ,0x096b86
096b60  mov r12,#0xe369
096b64  mov r13,#0xe36f
096b68  movbz r14,0x3f0a
096b6c  movbz r15,0x3f19
096b70  calls 0x094002
096b74  jnb 0xff10.0x6,0x096b92
096b78  bset 0xfd84.0x6
096b7a  bclr 0xfdf0.0x8
096b7c  jb 0xfd84.0x6,0x096b92
096b80  bset 0xfd9a.0x7
096b82  bclr 0xfdf0.0xe
096b84  jmpr cc_UC,0x096b92
096b86  LAB_096b86: mov r12,#0xe369
096b8a  mov r13,#0xe36f
096b8e  calls 0x094046
096b92  LAB_096b92: mov 0xd42e,r8
096b96  mov r4,r8
096b98  cpl r4
096b9a  mov 0xd43c,r4
096b9e  cmp r8,0xd42e
096ba2  jmpr cc_EQ,0x096ba8
096ba4  bset 0xfd9a.0x7
096ba6  bclr 0xfdf0.0xe
096ba8  LAB_096ba8: movb 0xe36a,RL6
096bac  movb RL4,RL6
096bae  cplb RL4
096bb0  movb 0xe371,RL4
096bb4  cmpb RL6,0xe36a
096bb8  jmpr cc_EQ,0x096bbe
096bba  bset 0xfd9a.0x7
096bbc  bclr 0xfdf0.0xe
096bbe  LAB_096bbe: movbz r4,0xe3c4
096bc2  shl r4,#0x4
096bc4  movb 0xe3c4,RL4
096bc8  mov r6,[r0+]
096bca  mov r7,[r0+]
096bcc  mov r8,[r0+]
096bce  mov r9,[r0+]
096bd0  rets
*/
