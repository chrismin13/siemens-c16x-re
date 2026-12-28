// tq_loadchange_damping @ 0d1538  (2460 bytes)

/* tip-in/tip-out 3-zone ramp filter 0xE4E6 -> 0xE58A; zones from 1D maps 0x9241C/24/2C/34 (rpm);
   passes from 2D maps (rpm, gear) per zone, normal/Sport, idle-state one-zone maps 0x923F8/0x923D4;
   tip-in pedal factor; step scaled by rate 0x92444 and gap 0x9244C factors; 0xE588 = 0xE58A +
   abs(loss) (indicated) */

void tq_loadchange_damping(void)

{
  byte bVar1;
  undefined1 uVar2;
  short sVar3;
  undefined2 uVar4;
  
  v_pedal_delta = (undefined1)(((ushort)v_pedal_pos - (ushort)v_pedal_prev_cb8e) + 0xff >> 1);
  v_pedal_prev_cb8e = v_pedal_pos;
  sVar3 = lib_map1d_u16_x8(0xa43c,v_rpm32);
  v_damp_deadband = sVar3 + -0x8000;
  sVar3 = lib_map1d_u16_x8(0xa41c,v_rpm32);
  v_damp_tipin_z1 = sVar3 + -0x8000;
  sVar3 = lib_map1d_u16_x8((short)&m_ve_slp_ex171_b1a1,v_rpm32);
  v_damp_tipin_z2 = sVar3 + -0x8000;
  sVar3 = lib_map1d_u16_x8(0xa42c,v_rpm32);
  v_damp_tipout_z1 = sVar3 + -0x8000;
  sVar3 = lib_map1d_u16_x8(0xa434,v_rpm32);
  v_damp_tipout_z2 = sVar3 + -0x8000;
  sVar3 = lib_add_sat_s16(v_tq_damped,v_damp_deadband);
  if (((((sVar3 < v_tq_target) ||
        (sVar3 = lib_sub_sat_s16(v_tq_damped,v_damp_deadband), v_tq_target < sVar3)) &&
       (c_damp_disable == '\0')) && ((v_drv_flags & 0x8000) == 0)) &&
     (((c_damp_auto_bypass == '\0' || (v_trans_mode != '\x02')) ||
      ((v_tq_interv_flags & 0x100) == 0)))) {
    v_tq_flags = v_tq_flags | 1;
  }
  else {
    v_tq_flags = v_tq_flags & 0xfffe;
    v_tq_damped = v_tq_target;
    v_damp_dir = 0;
  }
  v_tq_target_avg = lib_lerp_s16(v_tq_target,v_tq_target_prev,0x8000);
  v_tq_damp_gap = lib_sub_sat_s16(v_tq_target_avg,v_tq_damped_prev);
  uVar4 = lib_sub_sat_s16(v_tq_target_rate,v_tq_target_avg_prev);
  uVar4 = lib_add_sat_s16(uVar4,v_tq_target_avg);
  v_tq_target_rate = lib_mul_s16_u8_shr8(uVar4,c_tq_rate_decay);
  v_damp_rate_fac = lib_map1d_u8_x16(0xa444,v_tq_target_rate + -0x8000);
  v_damp_gap_fac = lib_map1d_u8_x16(0xa44c,v_tq_damp_gap + -0x8000);
  bVar1 = lib_step1d_u8_x8(0xa2d0,v_gear);
  if ((v_tq_flags & 1) == 0) goto LAB_0d1e72;
  if (v_tq_damp_gap < 1) {
    v_damp_dir = 2;
    if ((v_eng_flags & 4) == 0) {
      if (v_damp_tipout_z2 < v_tq_damped) {
        v_damp_zone = 3;
        if (v_trans_mode == '\0') {
          if ((v_tps_start_flags & 0x8000) == 0) {
            v_damp_passes = lib_map2d_u8_x8y8(0xa380,v_rpm32,v_gear_copy_a);
          }
          else {
            v_damp_passes = lib_map2d_u8_x8y8(0xa490,v_rpm32,v_gear_copy_a);
          }
          if ((DAT_00fd74 & 0x400) != 0) {
            v_damp_passes = lib_mul_u8_u16_shr8_sat(v_damp_passes,(ushort)bVar1 << 3);
          }
        }
        else if ((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) {
          v_damp_passes = lib_map2d_u8_x8y8(0xa3a4,v_rpm32,v_gear_copy_b);
        }
        else if (v_trans_mode == '\x02') {
          v_damp_passes = lib_map2d_u8_x8y8(0xa3c8,v_rpm32,v_gear_copy_a);
        }
        if (v_damp_passes == '\0') {
          v_tq_damped = v_tq_target;
        }
        else {
          uVar4 = lib_sub_sat_s16(v_damp_tipout_z2,v_tq_max);
          uVar4 = lib_min_s16(uVar4,-c_tq_zone_min_width);
          uVar4 = lib_div_s16_u16_rnd(uVar4,v_damp_passes);
          v_tq_damp_step = lib_max_s16(uVar4,v_tq_damp_gap);
          uVar4 = lib_mul_s16_u16_shr16
                            (v_tq_damp_step,(ushort)v_damp_rate_fac * (ushort)v_damp_gap_fac);
          v_tq_damped = lib_add_sat_s16(v_tq_damped,uVar4);
        }
        if (v_tq_damped < v_damp_tipout_z2) {
          v_tq_damped = v_damp_tipout_z2;
        }
      }
      if ((v_tq_damped <= v_damp_tipout_z2) && (v_damp_tipout_z1 < v_tq_damped)) {
        v_damp_zone = 2;
        if (v_trans_mode == '\0') {
          if ((v_tps_start_flags & 0x8000) == 0) {
            v_damp_passes = lib_map2d_u8_x8y8(0xa374,v_rpm32,v_gear_copy_a);
          }
          else {
            v_damp_passes = lib_map2d_u8_x8y8(0xa484,v_rpm32,v_gear_copy_a);
          }
          if ((DAT_00fd74 & 0x400) != 0) {
            v_damp_passes = lib_mul_u8_u16_shr8_sat(v_damp_passes,(ushort)bVar1 << 3);
          }
        }
        else if ((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) {
          v_damp_passes = lib_map2d_u8_x8y8(0xa398,v_rpm32,v_gear_copy_b);
        }
        else if (v_trans_mode == '\x02') {
          v_damp_passes = lib_map2d_u8_x8y8(0xa3bc,v_rpm32,v_gear_copy_a);
        }
        if (v_damp_passes == '\0') {
          v_tq_damped = v_tq_target;
        }
        else {
          uVar4 = lib_sub_sat_s16(v_damp_tipout_z1,v_damp_tipout_z2);
          uVar4 = lib_min_s16(uVar4,-c_tq_zone_min_width);
          uVar4 = lib_div_s16_u16_rnd(uVar4,v_damp_passes);
          v_tq_damp_step = lib_max_s16(uVar4,v_tq_damp_gap);
          uVar4 = lib_mul_s16_u16_shr16
                            (v_tq_damp_step,(ushort)v_damp_rate_fac * (ushort)v_damp_gap_fac);
          v_tq_damped = lib_add_sat_s16(v_tq_damped,uVar4);
          if (v_tq_damped < v_damp_tipout_z1) {
            v_tq_damped = v_damp_tipout_z1;
          }
        }
      }
      if (v_damp_tipout_z1 < v_tq_damped) goto LAB_0d1e72;
      v_damp_zone = 1;
      if (v_trans_mode == '\0') {
        if ((v_tps_start_flags & 0x8000) == 0) {
          v_damp_passes = lib_map2d_u8_x8y8(0xa368,v_rpm32,v_gear_copy_a);
        }
        else {
          v_damp_passes = lib_map2d_u8_x8y8(0xa478,v_rpm32,v_gear_copy_a);
        }
        if ((DAT_00fd74 & 0x400) != 0) {
          v_damp_passes = lib_mul_u8_u16_shr8_sat(v_damp_passes,(ushort)bVar1 << 3);
        }
      }
      else if ((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) {
        v_damp_passes = lib_map2d_u8_x8y8(0xa38c,v_rpm32,v_gear_copy_b);
      }
      else if (v_trans_mode == '\x02') {
        v_damp_passes = lib_map2d_u8_x8y8(0xa3b0,v_rpm32,v_gear_copy_a);
      }
      if (v_damp_passes == '\0') goto LAB_0d1e6a;
      uVar4 = lib_sub_sat_s16(v_tq_loss,v_damp_tipout_z1);
      uVar4 = lib_min_s16(uVar4,-c_tq_zone_min_width);
      uVar4 = lib_div_s16_u16_rnd(uVar4,v_damp_passes);
      v_tq_damp_step = lib_max_s16(uVar4,v_tq_damp_gap);
    }
    else {
      v_damp_zone = 1;
      if (v_trans_mode == '\0') {
        v_damp_passes = lib_map2d_u8_x8y8(0xa3d4,v_rpm32,v_gear_copy_a);
        if ((DAT_00fd74 & 0x400) != 0) {
          v_damp_passes = lib_mul_u8_u16_shr8_sat(v_damp_passes,(ushort)bVar1 << 3);
        }
      }
      else if ((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) {
        v_damp_passes = lib_map2d_u8_x8y8(0xa3e0,v_rpm32,v_gear_copy_b);
      }
      else if (v_trans_mode == '\x02') {
        v_damp_passes = lib_map2d_u8_x8y8(0xa3ec,v_rpm32,v_gear_copy_a);
      }
      if (v_damp_passes == '\0') {
LAB_0d1e6a:
        v_tq_damped = v_tq_target;
        goto LAB_0d1e72;
      }
      uVar4 = lib_sub_sat_s16(v_tq_loss,v_tq_max);
      uVar4 = lib_min_s16(uVar4,-c_tq_zone_min_width);
      uVar4 = lib_div_s16_u16_rnd(uVar4,v_damp_passes);
      v_tq_damp_step = lib_max_s16(uVar4,v_tq_damp_gap);
    }
  }
  else {
    v_damp_dir = 1;
    if ((v_eng_flags & 4) == 0) {
      if (v_tq_damped < v_damp_tipin_z1) {
        v_damp_zone = 1;
        if (v_trans_mode == '\0') {
          if ((v_tps_start_flags & 0x8000) == 0) {
            v_damp_passes = lib_map2d_u8_x8y8(0xa2d8,v_rpm32,v_gear_copy_a);
          }
          else {
            v_damp_passes = lib_map2d_u8_x8y8(0xa454,v_rpm32,v_gear_copy_a);
          }
          if ((DAT_00fd74 & 0x400) != 0) {
            v_damp_passes = lib_mul_u8_u16_shr8_sat(v_damp_passes,(ushort)bVar1 << 3);
          }
        }
        else if ((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) {
          v_damp_passes = lib_map2d_u8_x8y8(0xa2fc,v_rpm32,v_gear_copy_b);
        }
        else if (v_trans_mode == '\x02') {
          v_damp_passes = lib_map2d_u8_x8y8(0xa320,v_rpm32,v_gear_copy_a);
        }
        if (v_damp_passes == '\0') {
          v_tq_damped = v_tq_target;
        }
        else {
          uVar2 = lib_map2d_u8_x8y8(0xa344,v_pedal_pos,v_rpm32);
          v_damp_passes = lib_mul_u8_shr8(v_damp_passes,uVar2);
          uVar4 = lib_sub_sat_s16(v_damp_tipin_z1,v_tq_loss);
          uVar4 = lib_max_s16(uVar4,c_tq_zone_min_width);
          uVar4 = lib_div_s16_u16_rnd(uVar4,v_damp_passes);
          v_tq_damp_step = lib_min_s16(uVar4,v_tq_damp_gap);
          uVar4 = lib_mul_s16_u16_shr16
                            (v_tq_damp_step,(ushort)v_damp_rate_fac * (ushort)v_damp_gap_fac);
          v_tq_damped = lib_add_sat_s16(v_tq_damped,uVar4);
        }
        if (v_damp_tipin_z1 < v_tq_damped) {
          v_tq_damped = v_damp_tipin_z1;
        }
      }
      if ((v_damp_tipin_z1 <= v_tq_damped) && (v_tq_damped < v_damp_tipin_z2)) {
        v_damp_zone = 2;
        if (v_trans_mode == '\0') {
          if ((v_tps_start_flags & 0x8000) == 0) {
            v_damp_passes = lib_map2d_u8_x8y8((short)&m_ve_slp_ex53_b1a1,v_rpm32,v_gear_copy_a);
          }
          else {
            v_damp_passes = lib_map2d_u8_x8y8(0xa460,v_rpm32,v_gear_copy_a);
          }
          if ((DAT_00fd74 & 0x400) != 0) {
            v_damp_passes = lib_mul_u8_u16_shr8_sat(v_damp_passes,(ushort)bVar1 << 3);
          }
        }
        else if ((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) {
          v_damp_passes = lib_map2d_u8_x8y8(0xa308,v_rpm32,v_gear_copy_b);
        }
        else if (v_trans_mode == '\x02') {
          v_damp_passes = lib_map2d_u8_x8y8(0xa32c,v_rpm32,v_gear_copy_a);
        }
        if (v_damp_passes == '\0') {
          v_tq_damped = v_tq_target;
        }
        else {
          uVar2 = lib_map2d_u8_x8y8(0xa350,v_pedal_pos,v_rpm32);
          v_damp_passes = lib_mul_u8_shr8(v_damp_passes,uVar2);
          uVar4 = lib_sub_sat_s16(v_damp_tipin_z2,v_damp_tipin_z1);
          uVar4 = lib_max_s16(uVar4,c_tq_zone_min_width);
          uVar4 = lib_div_s16_u16_rnd(uVar4,v_damp_passes);
          v_tq_damp_step = lib_min_s16(uVar4,v_tq_damp_gap);
          uVar4 = lib_mul_s16_u16_shr16
                            (v_tq_damp_step,(ushort)v_damp_rate_fac * (ushort)v_damp_gap_fac);
          v_tq_damped = lib_add_sat_s16(v_tq_damped,uVar4);
          if (v_damp_tipin_z2 < v_tq_damped) {
            v_tq_damped = v_damp_tipin_z2;
          }
        }
      }
      if (v_tq_damped < v_damp_tipin_z2) goto LAB_0d1e72;
      v_damp_zone = 3;
      if (v_trans_mode == '\0') {
        if ((v_tps_start_flags & 0x8000) == 0) {
          v_damp_passes = lib_map2d_u8_x8y8(0xa2f0,v_rpm32,v_gear_copy_a);
        }
        else {
          v_damp_passes = lib_map2d_u8_x8y8(0xa46c,v_rpm32,v_gear_copy_a);
        }
        if ((DAT_00fd74 & 0x400) != 0) {
          v_damp_passes = lib_mul_u8_u16_shr8_sat(v_damp_passes,(ushort)bVar1 << 3);
        }
      }
      else if ((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) {
        v_damp_passes = lib_map2d_u8_x8y8(0xa314,v_rpm32,v_gear_copy_b);
      }
      else if (v_trans_mode == '\x02') {
        v_damp_passes = lib_map2d_u8_x8y8(0xa338,v_rpm32,v_gear_copy_a);
      }
      if (v_damp_passes == '\0') goto LAB_0d1e6a;
      uVar2 = lib_map2d_u8_x8y8(0xa35c,v_pedal_pos,v_rpm32);
      v_damp_passes = lib_mul_u8_shr8(v_damp_passes,uVar2);
      uVar4 = lib_sub_sat_s16(v_tq_max,v_damp_tipin_z2);
      uVar4 = lib_max_s16(uVar4,c_tq_zone_min_width);
      uVar4 = lib_div_s16_u16_rnd(uVar4,v_damp_passes);
      v_tq_damp_step = lib_min_s16(uVar4,v_tq_damp_gap);
    }
    else {
      v_damp_zone = 1;
      if (v_trans_mode == '\0') {
        v_damp_passes = lib_map2d_u8_x8y8(0xa3f8,v_rpm32,v_gear_copy_a);
        if ((DAT_00fd74 & 0x400) != 0) {
          v_damp_passes = lib_mul_u8_u16_shr8_sat(v_damp_passes,(ushort)bVar1 << 3);
        }
      }
      else if ((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) {
        v_damp_passes = lib_map2d_u8_x8y8(0xa404,v_rpm32,v_gear_copy_b);
      }
      else if (v_trans_mode == '\x02') {
        v_damp_passes = lib_map2d_u8_x8y8(42000,v_rpm32,v_gear_copy_a);
      }
      if (v_damp_passes == '\0') goto LAB_0d1e6a;
      uVar4 = lib_sub_sat_s16(v_tq_max,v_tq_loss);
      uVar4 = lib_max_s16(uVar4,c_tq_zone_min_width);
      uVar4 = lib_div_s16_u16_rnd(uVar4,v_damp_passes);
      v_tq_damp_step = lib_min_s16(uVar4,v_tq_damp_gap);
    }
  }
  uVar4 = lib_mul_s16_u16_shr16(v_tq_damp_step,(ushort)v_damp_rate_fac * (ushort)v_damp_gap_fac);
  v_tq_damped = lib_add_sat_s16(v_tq_damped,uVar4);
LAB_0d1e72:
  v_tq_target_avg_prev = v_tq_target_avg;
  v_tq_target_prev = v_tq_target;
  v_tq_damped_prev = v_tq_damped;
  sVar3 = v_tq_loss;
  if (v_tq_loss < 0) {
    sVar3 = -v_tq_loss;
  }
  v_tq_ind_req = lib_add_u16_s16_sat_s16(sVar3,v_tq_damped);
  if (v_tq_ind_req < 1) {
    v_tq_ind_req = 0;
  }
  v_tq_damp_lag = lib_sub_sat_s16(v_tq_target,v_tq_damped);
  if (v_tq_damp_lag < 1) {
    v_tq_damp_lag = 0;
  }
  return;
}


/* ---- disassembly ----
0d1538  mov [-r0],r8
0d153a  mov [-r0],r6
0d153c  movbz r12,0xcb35
0d1540  movbz r13,0xcb8e
0d1544  sub r12,r13
0d1546  add r12,#0xff
0d154a  shr r12,#0x1
0d154c  mov r1,r12
0d154e  movb 0xcb8d,RL1
0d1552  movb RL2,0xcb35
0d1556  movb 0xcb8e,RL2
0d155a  mov r12,#0xa43c
0d155e  movbz r13,0xcada
0d1562  calls 0x0a35ae
0d1566  add r4,#0x8000
0d156a  mov 0xe5ac,r4
0d156e  mov r12,#0xa41c
0d1572  movbz r13,0xcada
0d1576  calls 0x0a35ae
0d157a  add r4,#0x8000
0d157e  mov 0xe5ae,r4
0d1582  mov r12,#0xa424
0d1586  movbz r13,0xcada
0d158a  calls 0x0a35ae
0d158e  add r4,#0x8000
0d1592  mov 0xe5b0,r4
0d1596  mov r12,#0xa42c
0d159a  movbz r13,0xcada
0d159e  calls 0x0a35ae
0d15a2  add r4,#0x8000
0d15a6  mov 0xe5b2,r4
0d15aa  mov r12,#0xa434
0d15ae  movbz r13,0xcada
0d15b2  calls 0x0a35ae
0d15b6  add r4,#0x8000
0d15ba  mov 0xe5b4,r4
0d15be  mov r12,0xe58a
0d15c2  mov r13,0xe5ac
0d15c6  calls 0x0a4270
0d15ca  cmp r4,0xe4e6
0d15ce  jmpr cc_SLT,0x0d15e2
0d15d0  mov r12,0xe58a
0d15d4  mov r13,0xe5ac
0d15d8  calls 0x0a4e2a
0d15dc  cmp r4,0xe4e6
0d15e0  jmpr cc_SLE,0x0d1602
0d15e2  LAB_0d15e2: movb RL6,0x4dc
0d15e6  jmpr cc_NE,0x0d1602
0d15e8  jb 0xfd40.0xf,0x0d1602
0d15ec  movb RL1,0x4dd
0d15f0  jmpr cc_EQ,0x0d15fe
0d15f2  movb RL2,0xcbba
0d15f6  cmpb RL2,#0x2
0d15f8  jmpr cc_NE,0x0d15fe
0d15fa  jb 0xfd72.0x8,0x0d1602
0d15fe  LAB_0d15fe: bset 0xfd70.0x0
0d1600  jmpr cc_UC,0x0d1610
0d1602  LAB_0d1602: bclr 0xfd70.0x0
0d1604  mov r8,0xe4e6
0d1608  mov 0xe58a,r8
0d160c  mov 0xe5a0,0xff1c
0d1610  LAB_0d1610: mov r12,0xe4e6
0d1614  mov r13,0xe5b8
0d1618  mov r14,#0x8000
0d161c  calls 0x0a4352
0d1620  mov 0xe598,r4
0d1624  mov r12,r4
0d1626  mov r13,0xe5ba
0d162a  calls 0x0a4e2a
0d162e  mov 0xe59a,r4
0d1632  mov r12,0xe59c
0d1636  mov r13,0xe5bc
0d163a  calls 0x0a4e2a
0d163e  mov r12,r4
0d1640  mov r13,0xe598
0d1644  calls 0x0a4270
0d1648  mov r12,r4
0d164a  movbz r13,0x3e0
0d164e  calls 0x0a4970
0d1652  mov 0xe59c,r4
0d1656  mov r12,#0xa444
0d165a  mov r13,r4
0d165c  add r13,#0x8000
0d1660  calls 0x0a3524
0d1664  movb 0xcb90,RL4
0d1668  mov r12,#0xa44c
0d166c  mov r13,0xe59a
0d1670  add r13,#0x8000
0d1674  calls 0x0a3524
0d1678  movb 0xcb91,RL4
0d167c  mov r12,#0xa2d0
0d1680  movbz r13,0xcbc5
0d1684  calls 0x0a3fdc
0d1688  movb RL6,RL4
0d168a  jb 0xfd70.0x0,0x0d1692
0d168e  jmpa cc_UC,0x0d1e72
0d1692  LAB_0d1692: mov r8,0xe59a
0d1696  cmp r8,#0x0
0d1698  jmpa cc_SLE,0x0d1a9c
0d169c  mov r12,#0x1
0d169e  mov 0xe5a0,r12
0d16a2  jnb 0xfdbe.0x2,0x0d1750
0d16a6  mov 0xe5a2,r12
0d16aa  movb RL1,0xcbba
0d16ae  jmpr cc_NE,0x0d16d8
0d16b0  mov r12,#0xa3f8
0d16b4  movbz r13,0xcada
0d16b8  movbz r14,0xcbc2
0d16bc  calls 0x0a36bc
0d16c0  movb 0xcb8f,RL4
0d16c4  jnb 0xfd74.0xa,0x0d1716
0d16c8  movbz r12,RL4
0d16ca  movbz r13,RL6
0d16cc  shl r13,#0x3
0d16ce  calls 0x0a4abc
0d16d2  movb 0xcb8f,RL4
0d16d6  jmpr cc_UC,0x0d1716
0d16d8  LAB_0d16d8: movb RL6,0xcbba
0d16dc  cmpb RL6,#0x1
0d16de  jmpr cc_EQ,0x0d16e4
0d16e0  cmpb RL6,#0x3
0d16e2  jmpr cc_NE,0x0d16fa
0d16e4  LAB_0d16e4: mov r12,#0xa404
0d16e8  movbz r13,0xcada
0d16ec  movbz r14,0xcbc3
0d16f0  calls 0x0a36bc
0d16f4  movb 0xcb8f,RL4
0d16f8  jmpr cc_UC,0x0d1716
0d16fa  LAB_0d16fa: movb RL6,0xcbba
0d16fe  cmpb RL6,#0x2
0d1700  jmpr cc_NE,0x0d1716
0d1702  mov r12,#0xa410
0d1706  movbz r13,0xcada
0d170a  movbz r14,0xcbc2
0d170e  calls 0x0a36bc
0d1712  movb 0xcb8f,RL4
0d1716  LAB_0d1716: movb RL6,0xcb8f
0d171a  jmpa cc_EQ,0x0d1e6a
0d171e  mov r12,0xe4cc
0d1722  mov r13,0xe646
0d1726  calls 0x0a4e2a
0d172a  mov r12,r4
0d172c  mov r13,0x808
0d1730  calls 0x0a4848
0d1734  mov r12,r4
0d1736  movbz r13,0xcb8f
0d173a  calls 0x0a449e
0d173e  mov r12,r4
0d1740  mov r13,0xe59a
0d1744  calls 0x0a4830
0d1748  mov 0xe59e,r4
0d174c  jmpa cc_UC,0x0d1e44
0d1750  LAB_0d1750: mov r8,0xe58a
0d1754  cmp r8,0xe5ae
0d1758  jmpa cc_SGE,0x0d187a
0d175c  mov r12,#0x1
0d175e  mov 0xe5a2,r12
0d1762  movb RL1,0xcbba
0d1766  jmpr cc_NE,0x0d17ac
0d1768  jnb 0xfd6a.0xf,0x0d1782
0d176c  mov r12,#0xa454
0d1770  movbz r13,0xcada
0d1774  movbz r14,0xcbc2
0d1778  calls 0x0a36bc
0d177c  movb 0xcb8f,RL4
0d1780  jmpr cc_UC,0x0d1796
0d1782  LAB_0d1782: mov r12,#0xa2d8
0d1786  movbz r13,0xcada
0d178a  movbz r14,0xcbc2
0d178e  calls 0x0a36bc
0d1792  movb 0xcb8f,RL4
0d1796  LAB_0d1796: jnb 0xfd74.0xa,0x0d17ea
0d179a  movbz r12,0xcb8f
0d179e  movbz r13,RL6
0d17a0  shl r13,#0x3
0d17a2  calls 0x0a4abc
0d17a6  movb 0xcb8f,RL4
0d17aa  jmpr cc_UC,0x0d17ea
0d17ac  LAB_0d17ac: movb RL1,0xcbba
0d17b0  cmpb RL1,#0x1
0d17b2  jmpr cc_EQ,0x0d17b8
0d17b4  cmpb RL1,#0x3
0d17b6  jmpr cc_NE,0x0d17ce
0d17b8  LAB_0d17b8: mov r12,#0xa2fc
0d17bc  movbz r13,0xcada
0d17c0  movbz r14,0xcbc3
0d17c4  calls 0x0a36bc
0d17c8  movb 0xcb8f,RL4
0d17cc  jmpr cc_UC,0x0d17ea
0d17ce  LAB_0d17ce: movb RL1,0xcbba
0d17d2  cmpb RL1,#0x2
0d17d4  jmpr cc_NE,0x0d17ea
0d17d6  mov r12,#0xa320
0d17da  movbz r13,0xcada
0d17de  movbz r14,0xcbc2
0d17e2  calls 0x0a36bc
0d17e6  movb 0xcb8f,RL4
0d17ea  LAB_0d17ea: movb RL1,0xcb8f
0d17ee  jmpr cc_EQ,0x0d1860
0d17f0  mov r12,#0xa344
0d17f4  movbz r13,0xcb35
0d17f8  movbz r14,0xcada
0d17fc  calls 0x0a36bc
0d1800  movbz r13,RL4
0d1802  movbz r12,0xcb8f
0d1806  calls 0x0a4ad0
0d180a  movb 0xcb8f,RL4
0d180e  mov r12,0xe5ae
0d1812  mov r13,0xe646
0d1816  calls 0x0a4e2a
0d181a  mov r12,r4
0d181c  mov r13,0x808
0d1820  calls 0x0a4848
0d1824  mov r12,r4
0d1826  movbz r13,0xcb8f
0d182a  calls 0x0a449e
0d182e  mov r12,r4
0d1830  mov r13,0xe59a
0d1834  calls 0x0a4830
0d1838  mov 0xe59e,r4
0d183c  mov r12,r4
0d183e  movbz r8,0xcb90
0d1842  movbz r13,0xcb91
0d1846  mulu r8,r13
0d1848  mov r13,0xfe0e
0d184c  calls 0x0a4a42
0d1850  mov r13,r4
0d1852  mov r12,0xe58a
0d1856  calls 0x0a4270
0d185a  mov 0xe58a,r4
0d185e  jmpr cc_UC,0x0d1868
0d1860  LAB_0d1860: mov r8,0xe4e6
0d1864  mov 0xe58a,r8
0d1868  LAB_0d1868: mov r8,0xe58a
0d186c  cmp r8,0xe5ae
0d1870  jmpr cc_SLE,0x0d187a
0d1872  mov r12,0xe5ae
0d1876  mov 0xe58a,r12
0d187a  LAB_0d187a: mov r8,0xe58a
0d187e  cmp r8,0xe5ae
0d1882  jmpa cc_SLT,0x0d19aa
0d1886  cmp r8,0xe5b0
0d188a  jmpa cc_SGE,0x0d19aa
0d188e  mov r12,#0x2
0d1890  mov 0xe5a2,r12
0d1894  movb RL1,0xcbba
0d1898  jmpr cc_NE,0x0d18de
0d189a  jnb 0xfd6a.0xf,0x0d18b4
0d189e  mov r12,#0xa460
0d18a2  movbz r13,0xcada
0d18a6  movbz r14,0xcbc2
0d18aa  calls 0x0a36bc
0d18ae  movb 0xcb8f,RL4
0d18b2  jmpr cc_UC,0x0d18c8
0d18b4  LAB_0d18b4: mov r12,#0xa2e4
0d18b8  movbz r13,0xcada
0d18bc  movbz r14,0xcbc2
0d18c0  calls 0x0a36bc
0d18c4  movb 0xcb8f,RL4
0d18c8  LAB_0d18c8: jnb 0xfd74.0xa,0x0d191c
0d18cc  movbz r12,0xcb8f
0d18d0  movbz r13,RL6
0d18d2  shl r13,#0x3
0d18d4  calls 0x0a4abc
0d18d8  movb 0xcb8f,RL4
0d18dc  jmpr cc_UC,0x0d191c
0d18de  LAB_0d18de: movb RL1,0xcbba
0d18e2  cmpb RL1,#0x1
0d18e4  jmpr cc_EQ,0x0d18ea
0d18e6  cmpb RL1,#0x3
0d18e8  jmpr cc_NE,0x0d1900
0d18ea  LAB_0d18ea: mov r12,#0xa308
0d18ee  movbz r13,0xcada
0d18f2  movbz r14,0xcbc3
0d18f6  calls 0x0a36bc
0d18fa  movb 0xcb8f,RL4
0d18fe  jmpr cc_UC,0x0d191c
0d1900  LAB_0d1900: movb RL1,0xcbba
0d1904  cmpb RL1,#0x2
0d1906  jmpr cc_NE,0x0d191c
0d1908  mov r12,#0xa32c
0d190c  movbz r13,0xcada
0d1910  movbz r14,0xcbc2
0d1914  calls 0x0a36bc
0d1918  movb 0xcb8f,RL4
0d191c  LAB_0d191c: movb RL1,0xcb8f
0d1920  jmpa cc_EQ,0x0d19a2
0d1924  mov r12,#0xa350
0d1928  movbz r13,0xcb35
0d192c  movbz r14,0xcada
0d1930  calls 0x0a36bc
0d1934  movbz r13,RL4
0d1936  movbz r12,0xcb8f
0d193a  calls 0x0a4ad0
0d193e  movb 0xcb8f,RL4
0d1942  mov r12,0xe5b0
0d1946  mov r13,0xe5ae
0d194a  calls 0x0a4e2a
0d194e  mov r12,r4
0d1950  mov r13,0x808
0d1954  calls 0x0a4848
0d1958  mov r12,r4
0d195a  movbz r13,0xcb8f
0d195e  calls 0x0a449e
0d1962  mov r12,r4
0d1964  mov r13,0xe59a
0d1968  calls 0x0a4830
0d196c  mov 0xe59e,r4
0d1970  mov r12,r4
0d1972  movbz r8,0xcb90
0d1976  movbz r13,0xcb91
0d197a  mulu r8,r13
0d197c  mov r13,0xfe0e
0d1980  calls 0x0a4a42
0d1984  mov r13,r4
0d1986  mov r12,0xe58a
0d198a  calls 0x0a4270
0d198e  mov 0xe58a,r4
0d1992  cmp r4,0xe5b0
0d1996  jmpr cc_SLE,0x0d19aa
0d1998  mov r8,0xe5b0
0d199c  mov 0xe58a,r8
0d19a0  jmpr cc_UC,0x0d19aa
0d19a2  LAB_0d19a2: mov r8,0xe4e6
0d19a6  mov 0xe58a,r8
0d19aa  LAB_0d19aa: mov r8,0xe58a
0d19ae  cmp r8,0xe5b0
0d19b2  jmpa cc_SLT,0x0d1e72
0d19b6  mov r12,#0x3
0d19b8  mov 0xe5a2,r12
0d19bc  movb RL1,0xcbba
0d19c0  jmpr cc_NE,0x0d1a06
0d19c2  jnb 0xfd6a.0xf,0x0d19dc
0d19c6  mov r12,#0xa46c
0d19ca  movbz r13,0xcada
0d19ce  movbz r14,0xcbc2
0d19d2  calls 0x0a36bc
0d19d6  movb 0xcb8f,RL4
0d19da  jmpr cc_UC,0x0d19f0
0d19dc  LAB_0d19dc: mov r12,#0xa2f0
0d19e0  movbz r13,0xcada
0d19e4  movbz r14,0xcbc2
0d19e8  calls 0x0a36bc
0d19ec  movb 0xcb8f,RL4
0d19f0  LAB_0d19f0: jnb 0xfd74.0xa,0x0d1a44
0d19f4  movbz r12,0xcb8f
0d19f8  movbz r13,RL6
0d19fa  shl r13,#0x3
0d19fc  calls 0x0a4abc
0d1a00  movb 0xcb8f,RL4
0d1a04  jmpr cc_UC,0x0d1a44
0d1a06  LAB_0d1a06: movb RL6,0xcbba
0d1a0a  cmpb RL6,#0x1
0d1a0c  jmpr cc_EQ,0x0d1a12
0d1a0e  cmpb RL6,#0x3
0d1a10  jmpr cc_NE,0x0d1a28
0d1a12  LAB_0d1a12: mov r12,#0xa314
0d1a16  movbz r13,0xcada
0d1a1a  movbz r14,0xcbc3
0d1a1e  calls 0x0a36bc
0d1a22  movb 0xcb8f,RL4
0d1a26  jmpr cc_UC,0x0d1a44
0d1a28  LAB_0d1a28: movb RL6,0xcbba
0d1a2c  cmpb RL6,#0x2
0d1a2e  jmpr cc_NE,0x0d1a44
0d1a30  mov r12,#0xa338
0d1a34  movbz r13,0xcada
0d1a38  movbz r14,0xcbc2
0d1a3c  calls 0x0a36bc
0d1a40  movb 0xcb8f,RL4
0d1a44  LAB_0d1a44: movb RL6,0xcb8f
0d1a48  jmpa cc_EQ,0x0d1e6a
0d1a4c  mov r12,#0xa35c
0d1a50  movbz r13,0xcb35
0d1a54  movbz r14,0xcada
0d1a58  calls 0x0a36bc
0d1a5c  movbz r13,RL4
0d1a5e  movbz r12,0xcb8f
0d1a62  calls 0x0a4ad0
0d1a66  movb 0xcb8f,RL4
0d1a6a  mov r12,0xe4cc
0d1a6e  mov r13,0xe5b0
0d1a72  calls 0x0a4e2a
0d1a76  mov r12,r4
0d1a78  mov r13,0x808
0d1a7c  calls 0x0a4848
0d1a80  mov r12,r4
0d1a82  movbz r13,0xcb8f
0d1a86  calls 0x0a449e
0d1a8a  mov r12,r4
0d1a8c  mov r13,0xe59a
0d1a90  calls 0x0a4830
0d1a94  mov 0xe59e,r4
0d1a98  jmpa cc_UC,0x0d1e44
0d1a9c  LAB_0d1a9c: mov r8,#0x2
0d1a9e  mov 0xe5a0,r8
0d1aa2  jnb 0xfdbe.0x2,0x0d1b54
0d1aa6  mov r12,#0x1
0d1aa8  mov 0xe5a2,r12
0d1aac  movb RL1,0xcbba
0d1ab0  jmpr cc_NE,0x0d1ada
0d1ab2  mov r12,#0xa3d4
0d1ab6  movbz r13,0xcada
0d1aba  movbz r14,0xcbc2
0d1abe  calls 0x0a36bc
0d1ac2  movb 0xcb8f,RL4
0d1ac6  jnb 0xfd74.0xa,0x0d1b18
0d1aca  movbz r12,RL4
0d1acc  movbz r13,RL6
0d1ace  shl r13,#0x3
0d1ad0  calls 0x0a4abc
0d1ad4  movb 0xcb8f,RL4
0d1ad8  jmpr cc_UC,0x0d1b18
0d1ada  LAB_0d1ada: movb RL6,0xcbba
0d1ade  cmpb RL6,#0x1
0d1ae0  jmpr cc_EQ,0x0d1ae6
0d1ae2  cmpb RL6,#0x3
0d1ae4  jmpr cc_NE,0x0d1afc
0d1ae6  LAB_0d1ae6: mov r12,#0xa3e0
0d1aea  movbz r13,0xcada
0d1aee  movbz r14,0xcbc3
0d1af2  calls 0x0a36bc
0d1af6  movb 0xcb8f,RL4
0d1afa  jmpr cc_UC,0x0d1b18
0d1afc  LAB_0d1afc: movb RL6,0xcbba
0d1b00  cmpb RL6,#0x2
0d1b02  jmpr cc_NE,0x0d1b18
0d1b04  mov r12,#0xa3ec
0d1b08  movbz r13,0xcada
0d1b0c  movbz r14,0xcbc2
0d1b10  calls 0x0a36bc
0d1b14  movb 0xcb8f,RL4
0d1b18  LAB_0d1b18: movb RL6,0xcb8f
0d1b1c  jmpa cc_EQ,0x0d1e6a
0d1b20  mov r12,0xe646
0d1b24  mov r13,0xe4cc
0d1b28  calls 0x0a4e2a
0d1b2c  mov r12,r4
0d1b2e  mov r13,0x808
0d1b32  neg r13
0d1b34  calls 0x0a4830
0d1b38  mov r12,r4
0d1b3a  movbz r13,0xcb8f
0d1b3e  calls 0x0a449e
0d1b42  mov r12,r4
0d1b44  mov r13,0xe59a
0d1b48  calls 0x0a4848
0d1b4c  mov 0xe59e,r4
0d1b50  jmpa cc_UC,0x0d1e44
0d1b54  LAB_0d1b54: mov r8,0xe58a
0d1b58  cmp r8,0xe5b4
0d1b5c  jmpa cc_SLE,0x0d1c62
0d1b60  mov r12,#0x3
0d1b62  mov 0xe5a2,r12
0d1b66  movb RL1,0xcbba
0d1b6a  jmpr cc_NE,0x0d1bb0
0d1b6c  jnb 0xfd6a.0xf,0x0d1b86
0d1b70  mov r12,#0xa490
0d1b74  movbz r13,0xcada
0d1b78  movbz r14,0xcbc2
0d1b7c  calls 0x0a36bc
0d1b80  movb 0xcb8f,RL4
0d1b84  jmpr cc_UC,0x0d1b9a
0d1b86  LAB_0d1b86: mov r12,#0xa380
0d1b8a  movbz r13,0xcada
0d1b8e  movbz r14,0xcbc2
0d1b92  calls 0x0a36bc
0d1b96  movb 0xcb8f,RL4
0d1b9a  LAB_0d1b9a: jnb 0xfd74.0xa,0x0d1bee
0d1b9e  movbz r12,0xcb8f
0d1ba2  movbz r13,RL6
0d1ba4  shl r13,#0x3
0d1ba6  calls 0x0a4abc
0d1baa  movb 0xcb8f,RL4
0d1bae  jmpr cc_UC,0x0d1bee
0d1bb0  LAB_0d1bb0: movb RL1,0xcbba
0d1bb4  cmpb RL1,#0x1
0d1bb6  jmpr cc_EQ,0x0d1bbc
0d1bb8  cmpb RL1,#0x3
0d1bba  jmpr cc_NE,0x0d1bd2
0d1bbc  LAB_0d1bbc: mov r12,#0xa3a4
0d1bc0  movbz r13,0xcada
0d1bc4  movbz r14,0xcbc3
0d1bc8  calls 0x0a36bc
0d1bcc  movb 0xcb8f,RL4
0d1bd0  jmpr cc_UC,0x0d1bee
0d1bd2  LAB_0d1bd2: movb RL1,0xcbba
0d1bd6  cmpb RL1,#0x2
0d1bd8  jmpr cc_NE,0x0d1bee
0d1bda  mov r12,#0xa3c8
0d1bde  movbz r13,0xcada
0d1be2  movbz r14,0xcbc2
0d1be6  calls 0x0a36bc
0d1bea  movb 0xcb8f,RL4
0d1bee  LAB_0d1bee: movb RL1,0xcb8f
0d1bf2  jmpr cc_EQ,0x0d1c48
0d1bf4  mov r12,0xe5b4
0d1bf8  mov r13,0xe4cc
0d1bfc  calls 0x0a4e2a
0d1c00  mov r12,r4
0d1c02  mov r13,0x808
0d1c06  neg r13
0d1c08  calls 0x0a4830
0d1c0c  mov r12,r4
0d1c0e  movbz r13,0xcb8f
0d1c12  calls 0x0a449e
0d1c16  mov r12,r4
0d1c18  mov r13,0xe59a
0d1c1c  calls 0x0a4848
0d1c20  mov 0xe59e,r4
0d1c24  mov r12,r4
0d1c26  movbz r8,0xcb90
0d1c2a  movbz r13,0xcb91
0d1c2e  mulu r8,r13
0d1c30  mov r13,0xfe0e
0d1c34  calls 0x0a4a42
0d1c38  mov r13,r4
0d1c3a  mov r12,0xe58a
0d1c3e  calls 0x0a4270
0d1c42  mov 0xe58a,r4
0d1c46  jmpr cc_UC,0x0d1c50
0d1c48  LAB_0d1c48: mov r8,0xe4e6
0d1c4c  mov 0xe58a,r8
0d1c50  LAB_0d1c50: mov r8,0xe58a
0d1c54  cmp r8,0xe5b4
0d1c58  jmpr cc_SGE,0x0d1c62
0d1c5a  mov r12,0xe5b4
0d1c5e  mov 0xe58a,r12
0d1c62  LAB_0d1c62: mov r8,0xe58a
0d1c66  cmp r8,0xe5b4
0d1c6a  jmpa cc_SGT,0x0d1d74
0d1c6e  cmp r8,0xe5b2
0d1c72  jmpa cc_SLE,0x0d1d74
0d1c76  mov r12,#0x2
0d1c78  mov 0xe5a2,r12
0d1c7c  movb RL1,0xcbba
0d1c80  jmpr cc_NE,0x0d1cc6
0d1c82  jnb 0xfd6a.0xf,0x0d1c9c
0d1c86  mov r12,#0xa484
0d1c8a  movbz r13,0xcada
0d1c8e  movbz r14,0xcbc2
0d1c92  calls 0x0a36bc
0d1c96  movb 0xcb8f,RL4
0d1c9a  jmpr cc_UC,0x0d1cb0
0d1c9c  LAB_0d1c9c: mov r12,#0xa374
0d1ca0  movbz r13,0xcada
0d1ca4  movbz r14,0xcbc2
0d1ca8  calls 0x0a36bc
0d1cac  movb 0xcb8f,RL4
0d1cb0  LAB_0d1cb0: jnb 0xfd74.0xa,0x0d1d04
0d1cb4  movbz r12,0xcb8f
0d1cb8  movbz r13,RL6
0d1cba  shl r13,#0x3
0d1cbc  calls 0x0a4abc
0d1cc0  movb 0xcb8f,RL4
0d1cc4  jmpr cc_UC,0x0d1d04
0d1cc6  LAB_0d1cc6: movb RL1,0xcbba
0d1cca  cmpb RL1,#0x1
0d1ccc  jmpr cc_EQ,0x0d1cd2
0d1cce  cmpb RL1,#0x3
0d1cd0  jmpr cc_NE,0x0d1ce8
0d1cd2  LAB_0d1cd2: mov r12,#0xa398
0d1cd6  movbz r13,0xcada
0d1cda  movbz r14,0xcbc3
0d1cde  calls 0x0a36bc
0d1ce2  movb 0xcb8f,RL4
0d1ce6  jmpr cc_UC,0x0d1d04
0d1ce8  LAB_0d1ce8: movb RL1,0xcbba
0d1cec  cmpb RL1,#0x2
0d1cee  jmpr cc_NE,0x0d1d04
0d1cf0  mov r12,#0xa3bc
0d1cf4  movbz r13,0xcada
0d1cf8  movbz r14,0xcbc2
0d1cfc  calls 0x0a36bc
0d1d00  movb 0xcb8f,RL4
0d1d04  LAB_0d1d04: movb RL1,0xcb8f
0d1d08  jmpr cc_EQ,0x0d1d6c
0d1d0a  mov r12,0xe5b2
0d1d0e  mov r13,0xe5b4
0d1d12  calls 0x0a4e2a
0d1d16  mov r12,r4
0d1d18  mov r13,0x808
0d1d1c  neg r13
0d1d1e  calls 0x0a4830
0d1d22  mov r12,r4
0d1d24  movbz r13,0xcb8f
0d1d28  calls 0x0a449e
0d1d2c  mov r12,r4
0d1d2e  mov r13,0xe59a
0d1d32  calls 0x0a4848
0d1d36  mov 0xe59e,r4
0d1d3a  mov r12,r4
0d1d3c  movbz r8,0xcb90
0d1d40  movbz r13,0xcb91
0d1d44  mulu r8,r13
0d1d46  mov r13,0xfe0e
0d1d4a  calls 0x0a4a42
0d1d4e  mov r13,r4
0d1d50  mov r12,0xe58a
0d1d54  calls 0x0a4270
0d1d58  mov 0xe58a,r4
0d1d5c  cmp r4,0xe5b2
0d1d60  jmpr cc_SGE,0x0d1d74
0d1d62  mov r8,0xe5b2
0d1d66  mov 0xe58a,r8
0d1d6a  jmpr cc_UC,0x0d1d74
0d1d6c  LAB_0d1d6c: mov r8,0xe4e6
0d1d70  mov 0xe58a,r8
0d1d74  LAB_0d1d74: mov r8,0xe58a
0d1d78  cmp r8,0xe5b2
0d1d7c  jmpa cc_SGT,0x0d1e72
0d1d80  mov r12,#0x1
0d1d82  mov 0xe5a2,r12
0d1d86  movb RL1,0xcbba
0d1d8a  jmpr cc_NE,0x0d1dd0
0d1d8c  jnb 0xfd6a.0xf,0x0d1da6
0d1d90  mov r12,#0xa478
0d1d94  movbz r13,0xcada
0d1d98  movbz r14,0xcbc2
0d1d9c  calls 0x0a36bc
0d1da0  movb 0xcb8f,RL4
0d1da4  jmpr cc_UC,0x0d1dba
0d1da6  LAB_0d1da6: mov r12,#0xa368
0d1daa  movbz r13,0xcada
0d1dae  movbz r14,0xcbc2
0d1db2  calls 0x0a36bc
0d1db6  movb 0xcb8f,RL4
0d1dba  LAB_0d1dba: jnb 0xfd74.0xa,0x0d1e0e
0d1dbe  movbz r12,0xcb8f
0d1dc2  movbz r13,RL6
0d1dc4  shl r13,#0x3
0d1dc6  calls 0x0a4abc
0d1dca  movb 0xcb8f,RL4
0d1dce  jmpr cc_UC,0x0d1e0e
0d1dd0  LAB_0d1dd0: movb RL6,0xcbba
0d1dd4  cmpb RL6,#0x1
0d1dd6  jmpr cc_EQ,0x0d1ddc
0d1dd8  cmpb RL6,#0x3
0d1dda  jmpr cc_NE,0x0d1df2
0d1ddc  LAB_0d1ddc: mov r12,#0xa38c
0d1de0  movbz r13,0xcada
0d1de4  movbz r14,0xcbc3
0d1de8  calls 0x0a36bc
0d1dec  movb 0xcb8f,RL4
0d1df0  jmpr cc_UC,0x0d1e0e
0d1df2  LAB_0d1df2: movb RL6,0xcbba
0d1df6  cmpb RL6,#0x2
0d1df8  jmpr cc_NE,0x0d1e0e
0d1dfa  mov r12,#0xa3b0
0d1dfe  movbz r13,0xcada
0d1e02  movbz r14,0xcbc2
0d1e06  calls 0x0a36bc
0d1e0a  movb 0xcb8f,RL4
0d1e0e  LAB_0d1e0e: movb RL6,0xcb8f
0d1e12  jmpr cc_EQ,0x0d1e6a
0d1e14  mov r12,0xe646
0d1e18  mov r13,0xe5b2
0d1e1c  calls 0x0a4e2a
0d1e20  mov r12,r4
0d1e22  mov r13,0x808
0d1e26  neg r13
0d1e28  calls 0x0a4830
0d1e2c  mov r12,r4
0d1e2e  movbz r13,0xcb8f
0d1e32  calls 0x0a449e
0d1e36  mov r12,r4
0d1e38  mov r13,0xe59a
0d1e3c  calls 0x0a4848
0d1e40  mov 0xe59e,r4
0d1e44  LAB_0d1e44: mov r12,0xe59e
0d1e48  movbz r8,0xcb90
0d1e4c  movbz r6,0xcb91
0d1e50  mulu r8,r6
0d1e52  mov r13,0xfe0e
0d1e56  calls 0x0a4a42
0d1e5a  mov r13,r4
0d1e5c  mov r12,0xe58a
0d1e60  calls 0x0a4270
0d1e64  mov 0xe58a,r4
0d1e68  jmpr cc_UC,0x0d1e72
0d1e6a  LAB_0d1e6a: mov r8,0xe4e6
0d1e6e  mov 0xe58a,r8
0d1e72  LAB_0d1e72: mov r8,0xe598
0d1e76  mov 0xe5bc,r8
0d1e7a  mov r6,0xe4e6
0d1e7e  mov 0xe5b8,r6
0d1e82  mov r12,0xe58a
0d1e86  mov 0xe5ba,r12
0d1e8a  mov r13,0xe646
0d1e8e  cmp r13,#0x0
0d1e90  jmpr cc_SGE,0x0d1e9a
0d1e92  mov r12,0xe646
0d1e96  neg r12
0d1e98  jmpr cc_UC,0x0d1e9e
0d1e9a  LAB_0d1e9a: mov r12,0xe646
0d1e9e  LAB_0d1e9e: mov r13,0xe58a
0d1ea2  calls 0x0a4280
0d1ea6  mov r8,r4
0d1ea8  cmp r8,#0x0
0d1eaa  jmpr cc_SLE,0x0d1eae
0d1eac  jmpr cc_UC,0x0d1eb0
0d1eae  LAB_0d1eae: mov r8,#0x0
0d1eb0  LAB_0d1eb0: mov 0xe588,r8
0d1eb4  mov r12,0xe4e6
0d1eb8  mov r13,0xe58a
0d1ebc  calls 0x0a4e2a
0d1ec0  mov r8,r4
0d1ec2  cmp r8,#0x0
0d1ec4  jmpr cc_SLE,0x0d1ec8
0d1ec6  jmpr cc_UC,0x0d1eca
0d1ec8  LAB_0d1ec8: mov r8,#0x0
0d1eca  LAB_0d1eca: mov 0xe58c,r8
0d1ece  mov r6,[r0+]
0d1ed0  mov r8,[r0+]
0d1ed2  rets
*/
