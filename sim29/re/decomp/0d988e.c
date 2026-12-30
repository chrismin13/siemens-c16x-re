// tq_loadchange_step @ 0d988e  (2414 bytes)

/* called by 0d94aa: steps v_tq_damped_net (0xD3D4) per zone 1..3 & dir 1/2 using 16 MT/AT 8x8
   ramp-pass tables (0xFCAD6..0xFD1FE, rpm 0xF51B4 x gear 0xF4FBE/FA3); edge-resets anchor 0xD3DA on
   idle/overrun/grad */

void tq_loadchange_step(void)

{
  short sVar1;
  undefined2 uVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  short sVar8;
  short sVar9;
  
  sVar8 = v_tq_damp_zone;
  if (sVar8 == 1) {
    uVar4 = PSW;
    if (((uVar4 & 1) != 0) && (uVar4 = v_eng_state_flags, (uVar4 & 0x400) != 0)) {
      uVar4 = v_eng_state_flags;
      uVar5 = v_tq_flags_b;
      v_tq_flags_b = uVar5 & 0xf7ff | ((uVar4 & 0x400) >> 10) << 0xb;
      uVar7 = v_tq_damped_net;
      v_tq_damp_anchor = uVar7;
    }
    uVar4 = PSW;
    if (((uVar4 & 1) != 0) && (uVar4 = v_eng_state_flags, (uVar4 & 0x1000) != 0)) {
      uVar4 = v_eng_state_flags;
      uVar5 = v_tq_flags_b;
      v_tq_flags_b = uVar5 & 0xefff | uVar4 & 0x1000;
      uVar7 = v_tq_damped_net;
      v_tq_damp_anchor = uVar7;
    }
    sVar8 = v_tq_damp_dir;
    if (sVar8 == 1) {
      uVar4 = v_eng_state_flags;
      if ((uVar4 & 0x400) == 0) {
        uVar4 = v_eng_state_flags;
        if ((uVar4 & 0x1000) == 0) {
          uVar4 = v_sys_cfg_flags;
          if ((uVar4 & 8) == 0) {
            uVar6 = v_rpm_u8;
            lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
            uVar6 = v_gear_mt;
            lib_axis_set_b_u8(0xfbe,0x3d,uVar6);
            uVar6 = lib_split2d_u8(0xfbe,0x3f);
            v_tq_damp_passes = uVar6;
          }
          else {
            uVar6 = v_rpm_u8;
            lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
            uVar6 = v_gear_at;
            lib_axis_set_b_u8(0xfa3,0x3d,uVar6);
            uVar6 = lib_split2d_u8(0xf7e,0x3f);
            v_tq_damp_passes = uVar6;
          }
        }
        else {
          uVar4 = v_sys_cfg_flags;
          if ((uVar4 & 8) == 0) {
            uVar6 = v_rpm_u8;
            lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
            uVar6 = v_gear_mt;
            lib_axis_set_b_u8(0xfbe,0x3d,uVar6);
            uVar6 = lib_split2d_u8(0x11be,0x3f);
            v_tq_damp_passes = uVar6;
          }
          else {
            uVar6 = v_rpm_u8;
            lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
            uVar6 = v_gear_at;
            lib_axis_set_b_u8(0xfa3,0x3d,uVar6);
            uVar6 = lib_split2d_u8(0x117e,0x3f);
            v_tq_damp_passes = uVar6;
          }
        }
      }
      else {
        uVar4 = v_sys_cfg_flags;
        if ((uVar4 & 8) == 0) {
          uVar6 = v_rpm_u8;
          lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
          uVar6 = v_gear_mt;
          lib_axis_set_b_u8(0xfbe,0x3d,uVar6);
          uVar6 = lib_split2d_u8(0x113e,0x3f);
          v_tq_damp_passes = uVar6;
        }
        else {
          uVar6 = v_rpm_u8;
          lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
          uVar6 = v_gear_at;
          lib_axis_set_b_u8(0xfa3,0x3d,uVar6);
          uVar6 = lib_split2d_u8(0x10fe,0x3f);
          v_tq_damp_passes = uVar6;
        }
      }
      cVar3 = v_tq_damp_passes;
      if (cVar3 == '\0') {
        uVar7 = v_tq_target_net;
        v_tq_damped_net = uVar7;
      }
      else {
        uVar7 = v_tq_target_net;
        uVar2 = v_tq_damp_anchor;
        uVar7 = lib_sub_sat_s16(uVar7,uVar2);
        uVar6 = v_tq_damp_passes;
        sVar8 = lib_div_s16_u16_rnd(uVar7,uVar6);
        v_tq_damp_step = sVar8;
        if (sVar8 < 2) {
          uVar7 = 1;
        }
        else {
          uVar7 = v_tq_damp_step;
        }
        uVar2 = v_tq_damped_net;
        sVar8 = lib_add_sat_s16(uVar2,uVar7);
        v_tq_damped_net = sVar8;
        if (c_tq_damp_tipin_z12 <= sVar8) {
          v_tq_damped_net = c_tq_damp_tipin_z12;
          v_tq_damp_zone = 2;
        }
      }
    }
    else {
      uVar4 = v_eng_state_flags;
      if ((uVar4 & 0x400) == 0) {
        uVar4 = v_sys_cfg_flags;
        if ((uVar4 & 8) == 0) {
          uVar6 = v_rpm_u8;
          lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
          uVar6 = v_gear_mt;
          lib_axis_set_b_u8(0xfbe,0x3d,uVar6);
          uVar6 = lib_split2d_u8(0xb16,0x3f);
          v_tq_damp_passes = uVar6;
        }
        else {
          uVar6 = v_rpm_u8;
          lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
          uVar6 = v_gear_at;
          lib_axis_set_b_u8(0xfa3,0x3d,uVar6);
          uVar6 = lib_split2d_u8(0xad6,0x3f);
          v_tq_damp_passes = uVar6;
        }
      }
      else {
        uVar4 = v_sys_cfg_flags;
        if ((uVar4 & 8) == 0) {
          uVar6 = v_rpm_u8;
          lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
          uVar6 = v_gear_mt;
          lib_axis_set_b_u8(0xfbe,0x3d,uVar6);
          uVar6 = lib_split2d_u8(0xc96,0x3f);
          v_tq_damp_passes = uVar6;
        }
        else {
          uVar6 = v_rpm_u8;
          lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
          uVar6 = v_gear_at;
          lib_axis_set_b_u8(0xfa3,0x3d,uVar6);
          uVar6 = lib_split2d_u8(0xc56,0x3f);
          v_tq_damp_passes = uVar6;
        }
      }
      cVar3 = v_tq_damp_passes;
      if (cVar3 == '\0') {
        uVar7 = v_tq_target_net;
        v_tq_damped_net = uVar7;
      }
      else {
        uVar7 = v_tq_target_net;
        uVar2 = v_tq_damp_anchor;
        uVar7 = lib_sub_sat_s16(uVar7,uVar2);
        uVar6 = v_tq_damp_passes;
        sVar8 = lib_div_s16_u16_rnd(uVar7,uVar6);
        v_tq_damp_step = sVar8;
        if (sVar8 < -1) {
          uVar7 = v_tq_damp_step;
        }
        else {
          uVar7 = 0xffff;
        }
        uVar2 = v_tq_damped_net;
        uVar7 = lib_add_sat_s16(uVar2,uVar7);
        v_tq_damped_net = uVar7;
      }
    }
  }
  else if (sVar8 == 2) {
    uVar4 = v_tq_flags_b;
    v_tq_flags_b = uVar4 & 0xefff;
    uVar4 = v_tq_flags_b;
    v_tq_flags_b = uVar4 & 0xf7ff;
    sVar8 = v_tq_damp_dir;
    if (sVar8 == 1) {
      cVar3 = v_rpm_accel_s8;
      if ((cVar3 < c_tq_damp_z2_tipin_grad) && (uVar4 = v_tq_flags_b, (uVar4 & 0x400) == 0)) {
        uVar4 = v_tq_flags_b;
        v_tq_flags_b = uVar4 | 0x400;
        uVar7 = v_tq_damped_net;
        v_tq_damp_anchor = uVar7;
      }
      uVar4 = v_tq_flags_b;
      if ((uVar4 & 0x400) == 0) {
        uVar4 = v_sys_cfg_flags;
        if ((uVar4 & 8) == 0) {
          uVar6 = v_rpm_u8;
          lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
          uVar6 = v_gear_mt;
          lib_axis_set_b_u8(0xfbe,0x3d,uVar6);
          uVar6 = lib_split2d_u8((short)&DAT_0f103e,0x3f);
          v_tq_damp_passes = uVar6;
        }
        else {
          uVar6 = v_rpm_u8;
          lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
          uVar6 = v_gear_at;
          lib_axis_set_b_u8(0xfa3,0x3d,uVar6);
          uVar6 = lib_split2d_u8(0xffe,0x3f);
          v_tq_damp_passes = uVar6;
        }
        cVar3 = v_tq_damp_passes;
        if (cVar3 == '\0') {
          uVar7 = v_tq_target_net;
          v_tq_damped_net = uVar7;
        }
        else {
          uVar7 = lib_sub_sat_s16(c_tq_damp_tipin_z23,c_tq_damp_tipin_z12);
          uVar6 = v_tq_damp_passes;
          sVar8 = lib_div_s16_u16_rnd(uVar7,uVar6);
          v_tq_damp_step = sVar8;
          if (sVar8 < 2) {
            uVar7 = 1;
          }
          else {
            uVar7 = v_tq_damp_step;
          }
          uVar2 = v_tq_damped_net;
          sVar8 = lib_add_sat_s16(uVar2,uVar7);
          v_tq_damped_net = sVar8;
          if (c_tq_damp_tipin_z23 <= sVar8) {
            v_tq_damped_net = c_tq_damp_tipin_z23;
            v_tq_damp_zone = 3;
          }
        }
      }
      else {
        uVar4 = v_sys_cfg_flags;
        if ((uVar4 & 8) == 0) {
          uVar6 = v_rpm_u8;
          lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
          uVar6 = v_gear_mt;
          lib_axis_set_b_u8(0xfbe,0x3d,uVar6);
          uVar6 = lib_split2d_u8(0x10be,0x3f);
          v_tq_damp_passes = uVar6;
        }
        else {
          uVar6 = v_rpm_u8;
          lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
          uVar6 = v_gear_at;
          lib_axis_set_b_u8(0xfa3,0x3d,uVar6);
          uVar6 = lib_split2d_u8(0x107e,0x3f);
          v_tq_damp_passes = uVar6;
        }
        cVar3 = v_tq_damp_passes;
        if (cVar3 == '\0') {
          uVar7 = v_tq_target_net;
          v_tq_damped_net = uVar7;
        }
        else {
          sVar8 = v_tq_target_net;
          if (c_tq_damp_tipin_z23 < sVar8) {
            uVar7 = v_tq_damp_anchor;
            uVar7 = lib_sub_sat_s16(sVar8,uVar7);
            uVar6 = v_tq_damp_passes;
            uVar7 = lib_div_s16_u16_rnd(uVar7,uVar6);
            v_tq_damp_step = uVar7;
          }
          else {
            uVar7 = lib_sub_sat_s16(c_tq_damp_tipin_z23,c_tq_damp_tipin_z12);
            uVar6 = v_tq_damp_passes;
            uVar7 = lib_div_s16_u16_rnd(uVar7,uVar6);
            v_tq_damp_step = uVar7;
          }
          sVar8 = v_tq_damp_step;
          if (sVar8 < 2) {
            uVar7 = 1;
          }
          else {
            uVar7 = v_tq_damp_step;
          }
          uVar2 = v_tq_damped_net;
          sVar8 = lib_add_sat_s16(uVar2,uVar7);
          v_tq_damped_net = sVar8;
          if (c_tq_damp_tipin_z23 <= sVar8) {
            v_tq_damp_zone = 3;
          }
        }
      }
    }
    else {
      cVar3 = v_rpm_accel_s8;
      if ((c_tq_damp_z2_tipout_grad < cVar3) && (uVar4 = v_tq_flags_b, (uVar4 & 0x400) == 0)) {
        uVar4 = v_tq_flags_b;
        v_tq_flags_b = uVar4 | 0x400;
        uVar7 = v_tq_damped_net;
        v_tq_damp_anchor = uVar7;
      }
      uVar4 = v_tq_flags_b;
      if ((uVar4 & 0x400) == 0) {
        uVar4 = v_sys_cfg_flags;
        if ((uVar4 & 8) == 0) {
          uVar6 = v_rpm_u8;
          lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
          uVar6 = v_gear_mt;
          lib_axis_set_b_u8(0xfbe,0x3d,uVar6);
          uVar6 = lib_split2d_u8(0xb96,0x3f);
          v_tq_damp_passes = uVar6;
          uVar6 = v_gear_mt;
          lib_axis_idx_a_u8(0xfbe,0x3d,uVar6);
        }
        else {
          uVar6 = v_rpm_u8;
          lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
          uVar6 = v_gear_at;
          lib_axis_set_b_u8(0xfa3,0x3d,uVar6);
          uVar6 = lib_split2d_u8(0xb56,0x3f);
          v_tq_damp_passes = uVar6;
          uVar6 = v_gear_at;
          lib_axis_idx_a_u8(0xfa3,0x3d,uVar6);
        }
        uVar4 = v_sys_cfg_flags;
        if ((uVar4 & 8) == 0) {
          sVar8 = lib_split1d_step_u16((short)&DAT_0f1ed2,0x3d);
        }
        else {
          sVar8 = lib_split1d_step_u16(0x1ec2,0x3d);
        }
        cVar3 = v_tq_damp_passes;
        if (cVar3 == '\0') {
          uVar7 = v_tq_target_net;
          v_tq_damped_net = uVar7;
        }
        else {
          uVar4 = v_sys_cfg_flags;
          if ((uVar4 & 8) == 0) {
            uVar7 = lib_split1d_step_u16((short)&DAT_0f1ef2,0x3d);
          }
          else {
            uVar7 = lib_split1d_step_u16((short)&DAT_0f1ee2,0x3d);
          }
          uVar7 = lib_sub_sat_s16(sVar8,uVar7);
          uVar6 = v_tq_damp_passes;
          sVar9 = lib_div_s16_u16_rnd(uVar7,uVar6);
          v_tq_damp_step = sVar9;
          if (sVar9 < -1) {
            uVar7 = v_tq_damp_step;
          }
          else {
            uVar7 = 0xffff;
          }
          uVar2 = v_tq_damped_net;
          uVar7 = lib_add_sat_s16(uVar2,uVar7);
          v_tq_damped_net = uVar7;
          sVar9 = v_tq_damped_net;
          sVar1 = v_tq_damped_net;
          if (sVar8 != sVar1 && sVar8 - sVar1 < 0 == SBORROW2(sVar8,sVar9)) {
            v_tq_damped_net = sVar8;
            v_tq_damp_zone = 1;
          }
        }
      }
      else {
        uVar4 = v_sys_cfg_flags;
        if ((uVar4 & 8) == 0) {
          uVar6 = v_rpm_u8;
          lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
          uVar6 = v_gear_mt;
          lib_axis_set_b_u8(0xfbe,0x3d,uVar6);
          uVar6 = lib_split2d_u8(0xb16,0x3f);
          v_tq_damp_passes = uVar6;
          uVar6 = v_gear_mt;
          lib_axis_idx_a_u8(0xfbe,0x3d,uVar6);
        }
        else {
          uVar6 = v_rpm_u8;
          lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
          uVar6 = v_gear_at;
          lib_axis_set_b_u8(0xfa3,0x3d,uVar6);
          uVar6 = lib_split2d_u8(0xad6,0x3f);
          v_tq_damp_passes = uVar6;
          uVar6 = v_gear_at;
          lib_axis_idx_a_u8(0xfa3,0x3d,uVar6);
        }
        uVar4 = v_sys_cfg_flags;
        if ((uVar4 & 8) == 0) {
          sVar8 = lib_split1d_step_u16((short)&DAT_0f1ed2,0x3d);
        }
        else {
          sVar8 = lib_split1d_step_u16(0x1ec2,0x3d);
        }
        cVar3 = v_tq_damp_passes;
        if (cVar3 == '\0') {
          uVar7 = v_tq_target_net;
          v_tq_damped_net = uVar7;
        }
        else {
          sVar9 = v_tq_target_net;
          sVar1 = v_tq_target_net;
          if (sVar8 == sVar1 || sVar8 - sVar1 < 0 != SBORROW2(sVar8,sVar9)) {
            uVar4 = v_sys_cfg_flags;
            if ((uVar4 & 8) == 0) {
              uVar7 = lib_split1d_step_u16((short)&DAT_0f1ef2,0x3d);
            }
            else {
              uVar7 = lib_split1d_step_u16((short)&DAT_0f1ee2,0x3d);
            }
            uVar7 = lib_sub_sat_s16(sVar8,uVar7);
            uVar6 = v_tq_damp_passes;
            uVar7 = lib_div_s16_u16_rnd(uVar7,uVar6);
            v_tq_damp_step = uVar7;
          }
          else {
            uVar7 = v_tq_target_net;
            uVar2 = v_tq_damp_anchor;
            uVar7 = lib_sub_sat_s16(uVar7,uVar2);
            uVar6 = v_tq_damp_passes;
            uVar7 = lib_div_s16_u16_rnd(uVar7,uVar6);
            v_tq_damp_step = uVar7;
          }
          sVar9 = v_tq_damp_step;
          if (sVar9 < -1) {
            uVar7 = v_tq_damp_step;
          }
          else {
            uVar7 = 0xffff;
          }
          uVar2 = v_tq_damped_net;
          uVar7 = lib_add_sat_s16(uVar2,uVar7);
          v_tq_damped_net = uVar7;
          sVar9 = v_tq_damped_net;
          sVar1 = v_tq_damped_net;
          if (sVar8 != sVar1 && sVar8 - sVar1 < 0 == SBORROW2(sVar8,sVar9)) {
            v_tq_damp_zone = 1;
          }
        }
      }
    }
  }
  else if (sVar8 == 3) {
    uVar4 = v_tq_flags_b;
    v_tq_flags_b = uVar4 & 0xefff;
    uVar4 = v_tq_flags_b;
    v_tq_flags_b = uVar4 & 0xf7ff;
    sVar8 = v_tq_damp_dir;
    if (sVar8 == 1) {
      uVar4 = v_sys_cfg_flags;
      if ((uVar4 & 8) == 0) {
        uVar6 = v_rpm_u8;
        lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
        uVar6 = v_gear_mt;
        lib_axis_set_b_u8(0xfbe,0x3d,uVar6);
        uVar6 = lib_split2d_u8(0x10be,0x3f);
        v_tq_damp_passes = uVar6;
      }
      else {
        uVar6 = v_rpm_u8;
        lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
        uVar6 = v_gear_at;
        lib_axis_set_b_u8(0xfa3,0x3d,uVar6);
        uVar6 = lib_split2d_u8(0x107e,0x3f);
        v_tq_damp_passes = uVar6;
      }
      cVar3 = v_tq_damp_passes;
      if (cVar3 == '\0') {
        uVar7 = v_tq_target_net;
        v_tq_damped_net = uVar7;
      }
      else {
        uVar7 = v_tq_target_net;
        uVar2 = v_tq_damp_anchor;
        uVar7 = lib_sub_sat_s16(uVar7,uVar2);
        uVar6 = v_tq_damp_passes;
        sVar8 = lib_div_s16_u16_rnd(uVar7,uVar6);
        v_tq_damp_step = sVar8;
        if (sVar8 < 2) {
          uVar7 = 1;
        }
        else {
          uVar7 = v_tq_damp_step;
        }
        uVar2 = v_tq_damped_net;
        uVar7 = lib_add_sat_s16(uVar2,uVar7);
        v_tq_damped_net = uVar7;
      }
    }
    else {
      uVar4 = v_sys_cfg_flags;
      if ((uVar4 & 8) == 0) {
        uVar6 = v_rpm_u8;
        lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
        uVar6 = v_gear_mt;
        lib_axis_set_b_u8(0xfbe,0x3d,uVar6);
        uVar6 = lib_split2d_u8(0xc16,0x3f);
        v_tq_damp_passes = uVar6;
        uVar6 = v_gear_mt;
        lib_axis_idx_a_u8(0xfbe,0x3d,uVar6);
      }
      else {
        uVar6 = v_rpm_u8;
        lib_axis_set_a_u8(0x11b4,0x3d,uVar6);
        uVar6 = v_gear_at;
        lib_axis_set_b_u8(0xfa3,0x3d,uVar6);
        uVar6 = lib_split2d_u8(0xbd6,0x3f);
        v_tq_damp_passes = uVar6;
        uVar6 = v_gear_at;
        lib_axis_idx_a_u8(0xfa3,0x3d,uVar6);
      }
      cVar3 = v_tq_damp_passes;
      if (cVar3 == '\0') {
        uVar7 = v_tq_target_net;
        v_tq_damped_net = uVar7;
      }
      else {
        uVar7 = v_tq_target_net;
        uVar2 = v_tq_damp_anchor;
        uVar7 = lib_sub_sat_s16(uVar7,uVar2);
        uVar6 = v_tq_damp_passes;
        sVar8 = lib_div_s16_u16_rnd(uVar7,uVar6);
        v_tq_damp_step = sVar8;
        if (sVar8 < -1) {
          uVar7 = v_tq_damp_step;
        }
        else {
          uVar7 = 0xffff;
        }
        uVar2 = v_tq_damped_net;
        uVar7 = lib_add_sat_s16(uVar2,uVar7);
        v_tq_damped_net = uVar7;
        uVar4 = v_sys_cfg_flags;
        if ((uVar4 & 8) == 0) {
          sVar8 = lib_split1d_step_u16((short)&DAT_0f1ef2,0x3d);
        }
        else {
          sVar8 = lib_split1d_step_u16((short)&DAT_0f1ee2,0x3d);
        }
        sVar9 = v_tq_damped_net;
        sVar1 = v_tq_damped_net;
        if (sVar8 != sVar1 && sVar8 - sVar1 < 0 == SBORROW2(sVar8,sVar9)) {
          v_tq_damped_net = sVar8;
          v_tq_damp_zone = 2;
        }
      }
    }
  }
  else {
    v_tq_damp_zone = 1;
  }
  return;
}


/* ---- disassembly ----
0d988e  mov [-r0],r9
0d9890  mov [-r0],r8
0d9892  mov r4,0xd3de
0d9896  cmp r4,#0x1
0d9898  jmpr cc_EQ,0x0d98aa
0d989a  cmp r4,#0x2
0d989c  jmpa cc_EQ,0x0d9bac
0d98a0  cmp r4,#0x3
0d98a2  jmpa cc_EQ,0x0da028
0d98a6  jmpa cc_UC,0x0da1f0
0d98aa  LAB_0d98aa: bcmp 0xfd30.0xa,0xfd82.0xb
0d98ae  jnb 0xff10.0x0,0x0d98c2
0d98b2  jnb 0xfd30.0xa,0x0d98c2
0d98b6  bmov 0xfd82.0xb,0xfd30.0xa
0d98ba  mov r4,0xd3d4
0d98be  mov 0xd3da,r4
0d98c2  LAB_0d98c2: bcmp 0xfd30.0xc,0xfd82.0xc
0d98c6  jnb 0xff10.0x0,0x0d98da
0d98ca  jnb 0xfd30.0xc,0x0d98da
0d98ce  bmov 0xfd82.0xc,0xfd30.0xc
0d98d2  mov r4,0xd3d4
0d98d6  mov 0xd3da,r4
0d98da  LAB_0d98da: mov r4,0xd3dc
0d98de  cmp r4,#0x1
0d98e0  jmpa cc_NE,0x0d9a88
0d98e4  jnb 0xfd30.0xa,0x0d9952
0d98e8  jnb 0xfdf4.0x3,0x0d9920
0d98ec  mov r12,#0x11b4
0d98f0  mov r13,#0x3d
0d98f4  movbz r14,0xe2c0
0d98f8  calls 0x0973ea
0d98fc  mov r12,#0xfa3
0d9900  mov r13,#0x3d
0d9904  movbz r14,0xe063
0d9908  calls 0x09738c
0d990c  mov r12,#0x10fe
0d9910  mov r13,#0x3f
0d9914  calls 0x097624
0d9918  movb 0xe35a,RL4
0d991c  jmpa cc_UC,0x0d9a24
0d9920  LAB_0d9920: mov r12,#0x11b4
0d9924  mov r13,#0x3d
0d9928  movbz r14,0xe2c0
0d992c  calls 0x0973ea
0d9930  mov r12,#0xfbe
0d9934  mov r13,#0x3d
0d9938  movbz r14,0xe062
0d993c  calls 0x09738c
0d9940  mov r12,#0x113e
0d9944  mov r13,#0x3f
0d9948  calls 0x097624
0d994c  movb 0xe35a,RL4
0d9950  jmpr cc_UC,0x0d9a24
0d9952  LAB_0d9952: jnb 0xfd30.0xc,0x0d99be
0d9956  jnb 0xfdf4.0x3,0x0d998c
0d995a  mov r12,#0x11b4
0d995e  mov r13,#0x3d
0d9962  movbz r14,0xe2c0
0d9966  calls 0x0973ea
0d996a  mov r12,#0xfa3
0d996e  mov r13,#0x3d
0d9972  movbz r14,0xe063
0d9976  calls 0x09738c
0d997a  mov r12,#0x117e
0d997e  mov r13,#0x3f
0d9982  calls 0x097624
0d9986  movb 0xe35a,RL4
0d998a  jmpr cc_UC,0x0d9a24
0d998c  LAB_0d998c: mov r12,#0x11b4
0d9990  mov r13,#0x3d
0d9994  movbz r14,0xe2c0
0d9998  calls 0x0973ea
0d999c  mov r12,#0xfbe
0d99a0  mov r13,#0x3d
0d99a4  movbz r14,0xe062
0d99a8  calls 0x09738c
0d99ac  mov r12,#0x11be
0d99b0  mov r13,#0x3f
0d99b4  calls 0x097624
0d99b8  movb 0xe35a,RL4
0d99bc  jmpr cc_UC,0x0d9a24
0d99be  LAB_0d99be: jnb 0xfdf4.0x3,0x0d99f4
0d99c2  mov r12,#0x11b4
0d99c6  mov r13,#0x3d
0d99ca  movbz r14,0xe2c0
0d99ce  calls 0x0973ea
0d99d2  mov r12,#0xfa3
0d99d6  mov r13,#0x3d
0d99da  movbz r14,0xe063
0d99de  calls 0x09738c
0d99e2  mov r12,#0xf7e
0d99e6  mov r13,#0x3f
0d99ea  calls 0x097624
0d99ee  movb 0xe35a,RL4
0d99f2  jmpr cc_UC,0x0d9a24
0d99f4  LAB_0d99f4: mov r12,#0x11b4
0d99f8  mov r13,#0x3d
0d99fc  movbz r14,0xe2c0
0d9a00  calls 0x0973ea
0d9a04  mov r12,#0xfbe
0d9a08  mov r13,#0x3d
0d9a0c  movbz r14,0xe062
0d9a10  calls 0x09738c
0d9a14  mov r12,#0xfbe
0d9a18  mov r13,#0x3f
0d9a1c  calls 0x097624
0d9a20  movb 0xe35a,RL4
0d9a24  LAB_0d9a24: movb RL4,0xe35a
0d9a28  cmpb RL4,#0x0
0d9a2a  jmpr cc_EQ,0x0d9a7c
0d9a2c  mov r12,0xd3b2
0d9a30  mov r13,0xd3da
0d9a34  calls 0x09904a
0d9a38  mov r12,r4
0d9a3a  movbz r13,0xe35a
0d9a3e  calls 0x0987fa
0d9a42  mov 0xd3d8,r4
0d9a46  cmp r4,#0x1
0d9a48  jmpr cc_SLE,0x0d9a52
0d9a4a  jmpr cc_UC,0x0d9a4c
0d9a4c  LAB_0d9a4c: mov r8,0xd3d8
0d9a50  jmpr cc_UC,0x0d9a54
0d9a52  LAB_0d9a52: mov r8,#0x1
0d9a54  LAB_0d9a54: mov r12,0xd3d4
0d9a58  mov r13,r8
0d9a5a  calls 0x0984b2
0d9a5e  mov 0xd3d4,r4
0d9a62  cmp r4,0x20c8
0d9a66  jmpa cc_SLT,0x0da1f6
0d9a6a  mov r5,0x20c8
0d9a6e  mov 0xd3d4,r5
0d9a72  mov r4,#0x2
0d9a74  mov 0xd3de,r4
0d9a78  jmpa cc_UC,0x0da1f6
0d9a7c  LAB_0d9a7c: mov r4,0xd3b2
0d9a80  mov 0xd3d4,r4
0d9a84  jmpa cc_UC,0x0da1f6
0d9a88  LAB_0d9a88: jnb 0xfd30.0xa,0x0d9af4
0d9a8c  jnb 0xfdf4.0x3,0x0d9ac2
0d9a90  mov r12,#0x11b4
0d9a94  mov r13,#0x3d
0d9a98  movbz r14,0xe2c0
0d9a9c  calls 0x0973ea
0d9aa0  mov r12,#0xfa3
0d9aa4  mov r13,#0x3d
0d9aa8  movbz r14,0xe063
0d9aac  calls 0x09738c
0d9ab0  mov r12,#0xc56
0d9ab4  mov r13,#0x3f
0d9ab8  calls 0x097624
0d9abc  movb 0xe35a,RL4
0d9ac0  jmpr cc_UC,0x0d9b5a
0d9ac2  LAB_0d9ac2: mov r12,#0x11b4
0d9ac6  mov r13,#0x3d
0d9aca  movbz r14,0xe2c0
0d9ace  calls 0x0973ea
0d9ad2  mov r12,#0xfbe
0d9ad6  mov r13,#0x3d
0d9ada  movbz r14,0xe062
0d9ade  calls 0x09738c
0d9ae2  mov r12,#0xc96
0d9ae6  mov r13,#0x3f
0d9aea  calls 0x097624
0d9aee  movb 0xe35a,RL4
0d9af2  jmpr cc_UC,0x0d9b5a
0d9af4  LAB_0d9af4: jnb 0xfdf4.0x3,0x0d9b2a
0d9af8  mov r12,#0x11b4
0d9afc  mov r13,#0x3d
0d9b00  movbz r14,0xe2c0
0d9b04  calls 0x0973ea
0d9b08  mov r12,#0xfa3
0d9b0c  mov r13,#0x3d
0d9b10  movbz r14,0xe063
0d9b14  calls 0x09738c
0d9b18  mov r12,#0xad6
0d9b1c  mov r13,#0x3f
0d9b20  calls 0x097624
0d9b24  movb 0xe35a,RL4
0d9b28  jmpr cc_UC,0x0d9b5a
0d9b2a  LAB_0d9b2a: mov r12,#0x11b4
0d9b2e  mov r13,#0x3d
0d9b32  movbz r14,0xe2c0
0d9b36  calls 0x0973ea
0d9b3a  mov r12,#0xfbe
0d9b3e  mov r13,#0x3d
0d9b42  movbz r14,0xe062
0d9b46  calls 0x09738c
0d9b4a  mov r12,#0xb16
0d9b4e  mov r13,#0x3f
0d9b52  calls 0x097624
0d9b56  movb 0xe35a,RL4
0d9b5a  LAB_0d9b5a: movb RL4,0xe35a
0d9b5e  cmpb RL4,#0x0
0d9b60  jmpr cc_EQ,0x0d9ba0
0d9b62  mov r12,0xd3b2
0d9b66  mov r13,0xd3da
0d9b6a  calls 0x09904a
0d9b6e  mov r12,r4
0d9b70  movbz r13,0xe35a
0d9b74  calls 0x0987fa
0d9b78  mov 0xd3d8,r4
0d9b7c  cmp r4,#0xffff
0d9b80  jmpr cc_SGE,0x0d9b8a
0d9b82  jmpr cc_UC,0x0d9b84
0d9b84  LAB_0d9b84: mov r8,0xd3d8
0d9b88  jmpr cc_UC,0x0d9b8e
0d9b8a  LAB_0d9b8a: mov r8,#0xffff
0d9b8e  LAB_0d9b8e: mov r12,0xd3d4
0d9b92  mov r13,r8
0d9b94  calls 0x0984b2
0d9b98  mov 0xd3d4,r4
0d9b9c  jmpa cc_UC,0x0da1f6
0d9ba0  LAB_0d9ba0: mov r4,0xd3b2
0d9ba4  mov 0xd3d4,r4
0d9ba8  jmpa cc_UC,0x0da1f6
0d9bac  LAB_0d9bac: bclr 0xfd82.0xc
0d9bae  bclr 0xfd82.0xb
0d9bb0  mov r4,0xd3dc
0d9bb4  cmp r4,#0x1
0d9bb6  jmpa cc_NE,0x0d9d8e
0d9bba  movb RL4,0xe2c1
0d9bbe  cmpb RL4,0x1ccf
0d9bc2  jmpr cc_SGE,0x0d9bd2
0d9bc4  jb 0xfd82.0xa,0x0d9bd2
0d9bc8  bset 0xfd82.0xa
0d9bca  mov r4,0xd3d4
0d9bce  mov 0xd3da,r4
0d9bd2  LAB_0d9bd2: jb 0xfd82.0xa,0x0d9bda
0d9bd6  jmpa cc_UC,0x0d9cc4
0d9bda  LAB_0d9bda: jnb 0xfdf4.0x3,0x0d9c10
0d9bde  mov r12,#0x11b4
0d9be2  mov r13,#0x3d
0d9be6  movbz r14,0xe2c0
0d9bea  calls 0x0973ea
0d9bee  mov r12,#0xfa3
0d9bf2  mov r13,#0x3d
0d9bf6  movbz r14,0xe063
0d9bfa  calls 0x09738c
0d9bfe  mov r12,#0x107e
0d9c02  mov r13,#0x3f
0d9c06  calls 0x097624
0d9c0a  movb 0xe35a,RL4
0d9c0e  jmpr cc_UC,0x0d9c40
0d9c10  LAB_0d9c10: mov r12,#0x11b4
0d9c14  mov r13,#0x3d
0d9c18  movbz r14,0xe2c0
0d9c1c  calls 0x0973ea
0d9c20  mov r12,#0xfbe
0d9c24  mov r13,#0x3d
0d9c28  movbz r14,0xe062
0d9c2c  calls 0x09738c
0d9c30  mov r12,#0x10be
0d9c34  mov r13,#0x3f
0d9c38  calls 0x097624
0d9c3c  movb 0xe35a,RL4
0d9c40  LAB_0d9c40: movb RL4,0xe35a
0d9c44  cmpb RL4,#0x0
0d9c46  jmpr cc_EQ,0x0d9cb8
0d9c48  mov r4,0xd3b2
0d9c4c  cmp r4,0x20ca
0d9c50  jmpr cc_SLE,0x0d9c6c
0d9c52  mov r12,r4
0d9c54  mov r13,0xd3da
0d9c58  calls 0x09904a
0d9c5c  mov r12,r4
0d9c5e  movbz r13,0xe35a
0d9c62  calls 0x0987fa
0d9c66  mov 0xd3d8,r4
0d9c6a  jmpr cc_UC,0x0d9c86
0d9c6c  LAB_0d9c6c: mov r12,0x20ca
0d9c70  mov r13,0x20c8
0d9c74  calls 0x09904a
0d9c78  mov r12,r4
0d9c7a  movbz r13,0xe35a
0d9c7e  calls 0x0987fa
0d9c82  mov 0xd3d8,r4
0d9c86  LAB_0d9c86: mov r4,0xd3d8
0d9c8a  cmp r4,#0x1
0d9c8c  jmpr cc_SLE,0x0d9c96
0d9c8e  jmpr cc_UC,0x0d9c90
0d9c90  LAB_0d9c90: mov r8,0xd3d8
0d9c94  jmpr cc_UC,0x0d9c98
0d9c96  LAB_0d9c96: mov r8,#0x1
0d9c98  LAB_0d9c98: mov r12,0xd3d4
0d9c9c  mov r13,r8
0d9c9e  calls 0x0984b2
0d9ca2  mov 0xd3d4,r4
0d9ca6  cmp r4,0x20ca
0d9caa  jmpa cc_SLT,0x0da1f6
0d9cae  mov r5,#0x3
0d9cb0  mov 0xd3de,r5
0d9cb4  jmpa cc_UC,0x0da1f6
0d9cb8  LAB_0d9cb8: mov r4,0xd3b2
0d9cbc  mov 0xd3d4,r4
0d9cc0  jmpa cc_UC,0x0da1f6
0d9cc4  LAB_0d9cc4: jnb 0xfdf4.0x3,0x0d9cfa
0d9cc8  mov r12,#0x11b4
0d9ccc  mov r13,#0x3d
0d9cd0  movbz r14,0xe2c0
0d9cd4  calls 0x0973ea
0d9cd8  mov r12,#0xfa3
0d9cdc  mov r13,#0x3d
0d9ce0  movbz r14,0xe063
0d9ce4  calls 0x09738c
0d9ce8  mov r12,#0xffe
0d9cec  mov r13,#0x3f
0d9cf0  calls 0x097624
0d9cf4  movb 0xe35a,RL4
0d9cf8  jmpr cc_UC,0x0d9d2a
0d9cfa  LAB_0d9cfa: mov r12,#0x11b4
0d9cfe  mov r13,#0x3d
0d9d02  movbz r14,0xe2c0
0d9d06  calls 0x0973ea
0d9d0a  mov r12,#0xfbe
0d9d0e  mov r13,#0x3d
0d9d12  movbz r14,0xe062
0d9d16  calls 0x09738c
0d9d1a  mov r12,#0x103e
0d9d1e  mov r13,#0x3f
0d9d22  calls 0x097624
0d9d26  movb 0xe35a,RL4
0d9d2a  LAB_0d9d2a: movb RL4,0xe35a
0d9d2e  cmpb RL4,#0x0
0d9d30  jmpr cc_EQ,0x0d9d82
0d9d32  mov r12,0x20ca
0d9d36  mov r13,0x20c8
0d9d3a  calls 0x09904a
0d9d3e  mov r12,r4
0d9d40  movbz r13,0xe35a
0d9d44  calls 0x0987fa
0d9d48  mov 0xd3d8,r4
0d9d4c  cmp r4,#0x1
0d9d4e  jmpr cc_SLE,0x0d9d58
0d9d50  jmpr cc_UC,0x0d9d52
0d9d52  LAB_0d9d52: mov r8,0xd3d8
0d9d56  jmpr cc_UC,0x0d9d5a
0d9d58  LAB_0d9d58: mov r8,#0x1
0d9d5a  LAB_0d9d5a: mov r12,0xd3d4
0d9d5e  mov r13,r8
0d9d60  calls 0x0984b2
0d9d64  mov 0xd3d4,r4
0d9d68  cmp r4,0x20ca
0d9d6c  jmpa cc_SLT,0x0da1f6
0d9d70  mov r5,0x20ca
0d9d74  mov 0xd3d4,r5
0d9d78  mov r4,#0x3
0d9d7a  mov 0xd3de,r4
0d9d7e  jmpa cc_UC,0x0da1f6
0d9d82  LAB_0d9d82: mov r4,0xd3b2
0d9d86  mov 0xd3d4,r4
0d9d8a  jmpa cc_UC,0x0da1f6
0d9d8e  LAB_0d9d8e: movb RL4,0xe2c1
0d9d92  cmpb RL4,0x1cd1
0d9d96  jmpr cc_SLE,0x0d9da6
0d9d98  jb 0xfd82.0xa,0x0d9da6
0d9d9c  bset 0xfd82.0xa
0d9d9e  mov r4,0xd3d4
0d9da2  mov 0xd3da,r4
0d9da6  LAB_0d9da6: jb 0xfd82.0xa,0x0d9dae
0d9daa  jmpa cc_UC,0x0d9efc
0d9dae  LAB_0d9dae: jnb 0xfdf4.0x3,0x0d9df4
0d9db2  mov r12,#0x11b4
0d9db6  mov r13,#0x3d
0d9dba  movbz r14,0xe2c0
0d9dbe  calls 0x0973ea
0d9dc2  mov r12,#0xfa3
0d9dc6  mov r13,#0x3d
0d9dca  movbz r14,0xe063
0d9dce  calls 0x09738c
0d9dd2  mov r12,#0xad6
0d9dd6  mov r13,#0x3f
0d9dda  calls 0x097624
0d9dde  movb 0xe35a,RL4
0d9de2  mov r12,#0xfa3
0d9de6  mov r13,#0x3d
0d9dea  movbz r14,0xe063
0d9dee  calls 0x097756
0d9df2  jmpr cc_UC,0x0d9e34
0d9df4  LAB_0d9df4: mov r12,#0x11b4
0d9df8  mov r13,#0x3d
0d9dfc  movbz r14,0xe2c0
0d9e00  calls 0x0973ea
0d9e04  mov r12,#0xfbe
0d9e08  mov r13,#0x3d
0d9e0c  movbz r14,0xe062
0d9e10  calls 0x09738c
0d9e14  mov r12,#0xb16
0d9e18  mov r13,#0x3f
0d9e1c  calls 0x097624
0d9e20  movb 0xe35a,RL4
0d9e24  mov r12,#0xfbe
0d9e28  mov r13,#0x3d
0d9e2c  movbz r14,0xe062
0d9e30  calls 0x097756
0d9e34  LAB_0d9e34: jnb 0xfdf4.0x3,0x0d9e4a
0d9e38  jmpr cc_UC,0x0d9e3a
0d9e3a  LAB_0d9e3a: mov r12,#0x1ec2
0d9e3e  mov r13,#0x3d
0d9e42  calls 0x097748
0d9e46  mov r9,r4
0d9e48  jmpr cc_UC,0x0d9e58
0d9e4a  LAB_0d9e4a: mov r12,#0x1ed2
0d9e4e  mov r13,#0x3d
0d9e52  calls 0x097748
0d9e56  mov r9,r4
0d9e58  LAB_0d9e58: movb RL4,0xe35a
0d9e5c  cmpb RL4,#0x0
0d9e5e  jmpr cc_EQ,0x0d9ef0
0d9e60  cmp r9,0xd3b2
0d9e64  jmpr cc_SLE,0x0d9e82
0d9e66  mov r12,0xd3b2
0d9e6a  mov r13,0xd3da
0d9e6e  calls 0x09904a
0d9e72  mov r12,r4
0d9e74  movbz r13,0xe35a
0d9e78  calls 0x0987fa
0d9e7c  mov 0xd3d8,r4
0d9e80  jmpr cc_UC,0x0d9eba
0d9e82  LAB_0d9e82: jnb 0xfdf4.0x3,0x0d9e96
0d9e86  jmpr cc_UC,0x0d9e88
0d9e88  LAB_0d9e88: mov r12,#0x1ee2
0d9e8c  mov r13,#0x3d
0d9e90  calls 0x097748
0d9e94  jmpr cc_UC,0x0d9ea2
0d9e96  LAB_0d9e96: mov r12,#0x1ef2
0d9e9a  mov r13,#0x3d
0d9e9e  calls 0x097748
0d9ea2  LAB_0d9ea2: mov [-r0],r4
0d9ea4  mov r12,r9
0d9ea6  mov r13,[r0+]
0d9ea8  calls 0x09904a
0d9eac  mov r12,r4
0d9eae  movbz r13,0xe35a
0d9eb2  calls 0x0987fa
0d9eb6  mov 0xd3d8,r4
0d9eba  LAB_0d9eba: mov r4,0xd3d8
0d9ebe  cmp r4,#0xffff
0d9ec2  jmpr cc_SGE,0x0d9ecc
0d9ec4  jmpr cc_UC,0x0d9ec6
0d9ec6  LAB_0d9ec6: mov r8,0xd3d8
0d9eca  jmpr cc_UC,0x0d9ed0
0d9ecc  LAB_0d9ecc: mov r8,#0xffff
0d9ed0  LAB_0d9ed0: mov r12,0xd3d4
0d9ed4  mov r13,r8
0d9ed6  calls 0x0984b2
0d9eda  mov 0xd3d4,r4
0d9ede  cmp r9,0xd3d4
0d9ee2  jmpa cc_SLE,0x0da1f6
0d9ee6  mov r5,#0x1
0d9ee8  mov 0xd3de,r5
0d9eec  jmpa cc_UC,0x0da1f6
0d9ef0  LAB_0d9ef0: mov r4,0xd3b2
0d9ef4  mov 0xd3d4,r4
0d9ef8  jmpa cc_UC,0x0da1f6
0d9efc  LAB_0d9efc: jnb 0xfdf4.0x3,0x0d9f42
0d9f00  mov r12,#0x11b4
0d9f04  mov r13,#0x3d
0d9f08  movbz r14,0xe2c0
0d9f0c  calls 0x0973ea
0d9f10  mov r12,#0xfa3
0d9f14  mov r13,#0x3d
0d9f18  movbz r14,0xe063
0d9f1c  calls 0x09738c
0d9f20  mov r12,#0xb56
0d9f24  mov r13,#0x3f
0d9f28  calls 0x097624
0d9f2c  movb 0xe35a,RL4
0d9f30  mov r12,#0xfa3
0d9f34  mov r13,#0x3d
0d9f38  movbz r14,0xe063
0d9f3c  calls 0x097756
0d9f40  jmpr cc_UC,0x0d9f82
0d9f42  LAB_0d9f42: mov r12,#0x11b4
0d9f46  mov r13,#0x3d
0d9f4a  movbz r14,0xe2c0
0d9f4e  calls 0x0973ea
0d9f52  mov r12,#0xfbe
0d9f56  mov r13,#0x3d
0d9f5a  movbz r14,0xe062
0d9f5e  calls 0x09738c
0d9f62  mov r12,#0xb96
0d9f66  mov r13,#0x3f
0d9f6a  calls 0x097624
0d9f6e  movb 0xe35a,RL4
0d9f72  mov r12,#0xfbe
0d9f76  mov r13,#0x3d
0d9f7a  movbz r14,0xe062
0d9f7e  calls 0x097756
0d9f82  LAB_0d9f82: jnb 0xfdf4.0x3,0x0d9f98
0d9f86  jmpr cc_UC,0x0d9f88
0d9f88  LAB_0d9f88: mov r12,#0x1ec2
0d9f8c  mov r13,#0x3d
0d9f90  calls 0x097748
0d9f94  mov r9,r4
0d9f96  jmpr cc_UC,0x0d9fa6
0d9f98  LAB_0d9f98: mov r12,#0x1ed2
0d9f9c  mov r13,#0x3d
0d9fa0  calls 0x097748
0d9fa4  mov r9,r4
0d9fa6  LAB_0d9fa6: movb RL4,0xe35a
0d9faa  cmpb RL4,#0x0
0d9fac  jmpr cc_EQ,0x0da01c
0d9fae  jnb 0xfdf4.0x3,0x0d9fc2
0d9fb2  jmpr cc_UC,0x0d9fb4
0d9fb4  LAB_0d9fb4: mov r12,#0x1ee2
0d9fb8  mov r13,#0x3d
0d9fbc  calls 0x097748
0d9fc0  jmpr cc_UC,0x0d9fce
0d9fc2  LAB_0d9fc2: mov r12,#0x1ef2
0d9fc6  mov r13,#0x3d
0d9fca  calls 0x097748
0d9fce  LAB_0d9fce: mov [-r0],r4
0d9fd0  mov r12,r9
0d9fd2  mov r13,[r0+]
0d9fd4  calls 0x09904a
0d9fd8  mov r12,r4
0d9fda  movbz r13,0xe35a
0d9fde  calls 0x0987fa
0d9fe2  mov 0xd3d8,r4
0d9fe6  cmp r4,#0xffff
0d9fea  jmpr cc_SGE,0x0d9ff4
0d9fec  jmpr cc_UC,0x0d9fee
0d9fee  LAB_0d9fee: mov r8,0xd3d8
0d9ff2  jmpr cc_UC,0x0d9ff8
0d9ff4  LAB_0d9ff4: mov r8,#0xffff
0d9ff8  LAB_0d9ff8: mov r12,0xd3d4
0d9ffc  mov r13,r8
0d9ffe  calls 0x0984b2
0da002  mov 0xd3d4,r4
0da006  cmp r9,0xd3d4
0da00a  jmpa cc_SLE,0x0da1f6
0da00e  mov 0xd3d4,r9
0da012  mov r4,#0x1
0da014  mov 0xd3de,r4
0da018  jmpa cc_UC,0x0da1f6
0da01c  LAB_0da01c: mov r4,0xd3b2
0da020  mov 0xd3d4,r4
0da024  jmpa cc_UC,0x0da1f6
0da028  LAB_0da028: bclr 0xfd82.0xc
0da02a  bclr 0xfd82.0xb
0da02c  mov r4,0xd3dc
0da030  cmp r4,#0x1
0da032  jmpr cc_NE,0x0da0e8
0da034  jnb 0xfdf4.0x3,0x0da06a
0da038  mov r12,#0x11b4
0da03c  mov r13,#0x3d
0da040  movbz r14,0xe2c0
0da044  calls 0x0973ea
0da048  mov r12,#0xfa3
0da04c  mov r13,#0x3d
0da050  movbz r14,0xe063
0da054  calls 0x09738c
0da058  mov r12,#0x107e
0da05c  mov r13,#0x3f
0da060  calls 0x097624
0da064  movb 0xe35a,RL4
0da068  jmpr cc_UC,0x0da09a
0da06a  LAB_0da06a: mov r12,#0x11b4
0da06e  mov r13,#0x3d
0da072  movbz r14,0xe2c0
0da076  calls 0x0973ea
0da07a  mov r12,#0xfbe
0da07e  mov r13,#0x3d
0da082  movbz r14,0xe062
0da086  calls 0x09738c
0da08a  mov r12,#0x10be
0da08e  mov r13,#0x3f
0da092  calls 0x097624
0da096  movb 0xe35a,RL4
0da09a  LAB_0da09a: movb RL4,0xe35a
0da09e  cmpb RL4,#0x0
0da0a0  jmpr cc_EQ,0x0da0dc
0da0a2  mov r12,0xd3b2
0da0a6  mov r13,0xd3da
0da0aa  calls 0x09904a
0da0ae  mov r12,r4
0da0b0  movbz r13,0xe35a
0da0b4  calls 0x0987fa
0da0b8  mov 0xd3d8,r4
0da0bc  cmp r4,#0x1
0da0be  jmpr cc_SLE,0x0da0c8
0da0c0  jmpr cc_UC,0x0da0c2
0da0c2  LAB_0da0c2: mov r8,0xd3d8
0da0c6  jmpr cc_UC,0x0da0ca
0da0c8  LAB_0da0c8: mov r8,#0x1
0da0ca  LAB_0da0ca: mov r12,0xd3d4
0da0ce  mov r13,r8
0da0d0  calls 0x0984b2
0da0d4  mov 0xd3d4,r4
0da0d8  jmpa cc_UC,0x0da1f6
0da0dc  LAB_0da0dc: mov r4,0xd3b2
0da0e0  mov 0xd3d4,r4
0da0e4  jmpa cc_UC,0x0da1f6
0da0e8  LAB_0da0e8: jnb 0xfdf4.0x3,0x0da12e
0da0ec  mov r12,#0x11b4
0da0f0  mov r13,#0x3d
0da0f4  movbz r14,0xe2c0
0da0f8  calls 0x0973ea
0da0fc  mov r12,#0xfa3
0da100  mov r13,#0x3d
0da104  movbz r14,0xe063
0da108  calls 0x09738c
0da10c  mov r12,#0xbd6
0da110  mov r13,#0x3f
0da114  calls 0x097624
0da118  movb 0xe35a,RL4
0da11c  mov r12,#0xfa3
0da120  mov r13,#0x3d
0da124  movbz r14,0xe063
0da128  calls 0x097756
0da12c  jmpr cc_UC,0x0da16e
0da12e  LAB_0da12e: mov r12,#0x11b4
0da132  mov r13,#0x3d
0da136  movbz r14,0xe2c0
0da13a  calls 0x0973ea
0da13e  mov r12,#0xfbe
0da142  mov r13,#0x3d
0da146  movbz r14,0xe062
0da14a  calls 0x09738c
0da14e  mov r12,#0xc16
0da152  mov r13,#0x3f
0da156  calls 0x097624
0da15a  movb 0xe35a,RL4
0da15e  mov r12,#0xfbe
0da162  mov r13,#0x3d
0da166  movbz r14,0xe062
0da16a  calls 0x097756
0da16e  LAB_0da16e: movb RL4,0xe35a
0da172  cmpb RL4,#0x0
0da174  jmpr cc_EQ,0x0da1e6
0da176  mov r12,0xd3b2
0da17a  mov r13,0xd3da
0da17e  calls 0x09904a
0da182  mov r12,r4
0da184  movbz r13,0xe35a
0da188  calls 0x0987fa
0da18c  mov 0xd3d8,r4
0da190  cmp r4,#0xffff
0da194  jmpr cc_SGE,0x0da19e
0da196  jmpr cc_UC,0x0da198
0da198  LAB_0da198: mov r8,0xd3d8
0da19c  jmpr cc_UC,0x0da1a2
0da19e  LAB_0da19e: mov r8,#0xffff
0da1a2  LAB_0da1a2: mov r12,0xd3d4
0da1a6  mov r13,r8
0da1a8  calls 0x0984b2
0da1ac  mov 0xd3d4,r4
0da1b0  jnb 0xfdf4.0x3,0x0da1c6
0da1b4  jmpr cc_UC,0x0da1b6
0da1b6  LAB_0da1b6: mov r12,#0x1ee2
0da1ba  mov r13,#0x3d
0da1be  calls 0x097748
0da1c2  mov r9,r4
0da1c4  jmpr cc_UC,0x0da1d4
0da1c6  LAB_0da1c6: mov r12,#0x1ef2
0da1ca  mov r13,#0x3d
0da1ce  calls 0x097748
0da1d2  mov r9,r4
0da1d4  LAB_0da1d4: cmp r9,0xd3d4
0da1d8  jmpr cc_SLE,0x0da1f6
0da1da  mov 0xd3d4,r9
0da1de  mov r4,#0x2
0da1e0  mov 0xd3de,r4
0da1e4  jmpr cc_UC,0x0da1f6
0da1e6  LAB_0da1e6: mov r4,0xd3b2
0da1ea  mov 0xd3d4,r4
0da1ee  jmpr cc_UC,0x0da1f6
0da1f0  LAB_0da1f0: mov r4,#0x1
0da1f2  mov 0xd3de,r4
0da1f6  LAB_0da1f6: mov r8,[r0+]
0da1f8  mov r9,[r0+]
0da1fa  rets
*/
