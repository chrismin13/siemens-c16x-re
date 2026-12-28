// air_ve_vvt_vis_interp @ 0c5e78  (1896 bytes)

/* VE line (offset E0AA, slope E0AC) from 20 map pairs: exhaust cam bin x flap B (FD56.7) x flap A
   (FD56.4), rows intake cam D534, columns rpm; linear between exhaust bins; timed blend on flap
   change */

void air_ve_vvt_vis_interp(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  short sVar5;
  ushort uVar6;
  undefined2 uVar7;
  
  uVar7 = 0;
  if (c_vvt_ex_bp_first._1_1_ < v_cam_ex_pos_ve) {
    v_air_cam_bin = '\0';
    DAT_00ca88 = (byte)c_vvt_ex_bp_first;
    DAT_00ca89 = c_vvt_ex_bp_first._1_1_;
  }
  else if ((byte)c_ve_ex_bp2 < v_cam_ex_pos_ve) {
    v_air_cam_bin = '\x01';
    DAT_00ca88 = c_vvt_ex_bp_first._1_1_;
    DAT_00ca89 = (byte)c_ve_ex_bp2;
  }
  else if (c_ve_ex_bp2._1_1_ < v_cam_ex_pos_ve) {
    v_air_cam_bin = '\x02';
    DAT_00ca88 = (byte)c_ve_ex_bp2;
    DAT_00ca89 = c_ve_ex_bp2._1_1_;
  }
  else {
    if ((byte)c_vvt_ex_bp_last < v_cam_ex_pos_ve) {
      v_air_cam_bin = '\x03';
      DAT_00ca88 = c_ve_ex_bp2._1_1_;
    }
    else {
      v_air_cam_bin = '\x04';
      DAT_00ca88 = (byte)c_vvt_ex_bp_last;
    }
    DAT_00ca89 = (byte)c_vvt_ex_bp_last;
  }
  v_air_ve_idx = v_air_cam_bin * '\x04' + (char)(((v_air_sens_flags & 0x80) >> 7) << 1) +
                 (char)((v_air_sens_flags & 0x10) >> 4);
  lib_axis_set_a_u8(0xde4,0x1c,v_cam_in_pos_ve);
  switch(v_air_ve_idx) {
  case 0:
  case 4:
  case 8:
  case 0xc:
  case 0x10:
    lib_axis_set_b_u16(0x1498,0x1c,v_rpm);
    break;
  case 1:
  case 5:
  case 9:
  case 0xd:
  case 0x11:
    lib_axis_set_b_u16(0x14e6,0x1c,v_rpm);
    break;
  case 2:
  case 6:
  case 10:
  case 0xe:
  case 0x12:
    lib_axis_set_b_u16(0x14d0,0x1c,v_rpm);
    break;
  case 3:
  case 7:
  case 0xb:
  case 0xf:
  case 0x13:
    lib_axis_set_b_u16(0x14ba,0x1c,v_rpm);
  }
  v_ve_slp_lo = lib_split2d_u16(*(undefined2 *)((uint3)v_air_ve_idx * 8 + 0x91e0c),
                                *(undefined2 *)((uint3)v_air_ve_idx * 8 + 0x91e0e));
  v_ve_ofs_lo = lib_split2d_u16(*(undefined2 *)((uint3)v_air_ve_idx * 8 + 0x91e08),
                                *(undefined2 *)((uint3)v_air_ve_idx * 8 + 0x91e0a));
  if (v_air_ve_idx < 0x10) {
    DAT_00e0c4 = lib_split2d_u16(*(undefined2 *)((uint3)v_air_ve_idx * 8 + 0x91e2c),
                                 *(undefined2 *)((uint3)v_air_ve_idx * 8 + 0x91e2e));
    DAT_00e0c2 = lib_split2d_u16(*(undefined2 *)((uint3)v_air_ve_idx * 8 + 0x91e28),
                                 *(undefined2 *)((uint3)v_air_ve_idx * 8 + 0x91e2a));
    uVar2 = lib_sub_sat_u8(DAT_00ca88,v_cam_ex_pos_ve);
    uVar3 = lib_sub_sat_u8(DAT_00ca88,DAT_00ca89);
    uVar7 = lib_div_shl16_rnd_sat(uVar2,uVar3);
    uVar4 = lib_sub_u16_sat_s16(DAT_00e0c4,v_ve_slp_lo);
    uVar4 = lib_mul_s16_u16_shr16(uVar4,uVar7);
    DAT_00e0c8 = lib_add_u16_s16_sat_u16(v_ve_slp_lo,uVar4);
    uVar4 = lib_sub_u16_sat_s16(DAT_00e0c2,v_ve_ofs_lo);
    uVar4 = lib_mul_s16_u16_shr16(uVar4,uVar7);
    DAT_00e0c6 = lib_add_u16_s16_sat_u16(v_ve_ofs_lo,uVar4);
  }
  else {
    DAT_00e0c4 = v_ve_slp_lo;
    DAT_00e0c8 = v_ve_slp_lo;
    DAT_00e0c2 = v_ve_ofs_lo;
    DAT_00e0c6 = v_ve_ofs_lo;
  }
  if (((v_air_sens_flags & 0x20) == 0) && ((v_air_sens_flags & 0x10) != 0)) {
    DAT_00e0ca = c_ve_blend_a_on_ms;
    v_air_sens_flags = v_air_sens_flags | 0x40;
  }
  else if (((v_air_sens_flags & 0x20) != 0) && ((v_air_sens_flags & 0x10) == 0)) {
    DAT_00e0ca = c_ve_blend_a_off_ms;
    v_air_sens_flags = v_air_sens_flags & 0xffbf;
  }
  uVar1 = ((v_air_sens_flags & 0x10) >> 4) << 5;
  uVar6 = v_air_sens_flags & 0xffdf | uVar1;
  if (((v_air_sens_flags & 0x100) == 0) && ((v_air_sens_flags & 0x80) != 0)) {
    DAT_00e0d8 = c_ve_blend_b_on_ms;
    uVar6 = uVar6 | 0x200;
  }
  else if (((v_air_sens_flags & 0x100) != 0) && ((v_air_sens_flags & 0x80) == 0)) {
    DAT_00e0d8 = c_ve_blend_b_off_ms;
    uVar6 = v_air_sens_flags & 0xfddf | uVar1;
  }
  v_air_sens_flags = uVar6;
  uVar6 = v_air_sens_flags & 0xfeff | ((v_air_sens_flags & 0x80) >> 7) << 8;
  if ((DAT_00e0ca == 0) && (DAT_00e0d8 == 0)) {
    if (((v_air_sens_flags & 0x10) != 0) && (v_air_swirl_blend != 100)) {
      v_air_swirl_blend = 100;
    }
    if (((v_air_sens_flags & 0x10) == 0) && (v_air_swirl_blend != 0)) {
      v_air_swirl_blend = 0;
    }
    if (((v_air_sens_flags & 0x80) != 0) && (v_air_vis_blend != 100)) {
      v_air_vis_blend = 100;
    }
    if (((v_air_sens_flags & 0x80) == 0) && (v_air_vis_blend != 0)) {
      v_air_vis_blend = 0;
    }
    v_air_ve_slope_base = DAT_00e0c8;
    v_air_ve_offset_base = DAT_00e0c6;
    v_air_sens_flags = uVar6;
  }
  else {
    if (DAT_00e0ca == 0) {
      if (DAT_00e0d8 != 0) {
        if ((v_air_sens_flags & 0x80) == 0) {
          DAT_00ca8d = v_air_ve_idx + 2;
          v_air_sens_flags = uVar6;
          uVar6 = lib_muldiv_u16_rnd_sat(DAT_00e0d8,100,c_ve_blend_b_off_ms);
          if (100 < uVar6) {
            uVar6 = 100;
          }
          v_air_vis_blend = (byte)uVar6;
          uVar6 = v_air_sens_flags;
        }
        else {
          DAT_00ca8d = v_air_ve_idx - 2;
          v_air_sens_flags = uVar6;
          uVar6 = lib_muldiv_u16_rnd_sat(DAT_00e0d8,100,c_ve_blend_b_on_ms);
          if (100 < uVar6) {
            uVar6 = 100;
          }
          v_air_vis_blend = 100 - (char)uVar6;
          uVar6 = v_air_sens_flags;
        }
      }
    }
    else if ((v_air_sens_flags & 0x10) == 0) {
      DAT_00ca8d = v_air_ve_idx + 1;
      v_air_sens_flags = uVar6;
      uVar6 = lib_muldiv_u16_rnd_sat(DAT_00e0ca,100,c_ve_blend_a_off_ms);
      if (100 < uVar6) {
        uVar6 = 100;
      }
      v_air_swirl_blend = (byte)uVar6;
      uVar6 = v_air_sens_flags;
    }
    else {
      DAT_00ca8d = v_air_ve_idx - 1;
      v_air_sens_flags = uVar6;
      uVar6 = lib_muldiv_u16_rnd_sat(DAT_00e0ca,100,c_ve_blend_a_on_ms);
      if (100 < uVar6) {
        uVar6 = 100;
      }
      v_air_swirl_blend = 100 - (char)uVar6;
      uVar6 = v_air_sens_flags;
    }
    v_air_sens_flags = uVar6;
    if ((v_air_sens_flags & 0x40) == 0) {
      sVar5 = lib_mul_u16_u8_shr8(v_air_pratio,c_ve_blend_a_off_pr_gain);
      uVar6 = lib_mul_u16_shr16(v_air_dt_seg,-1 - sVar5);
      DAT_00e0ca = lib_sub_sat_u16(DAT_00e0ca,uVar6 / 0xfa);
    }
    else {
      sVar5 = lib_mul_u16_u8_shr8(v_air_pratio,c_ve_blend_a_on_pr_gain);
      uVar6 = lib_mul_u16_shr16(v_air_dt_seg,-1 - sVar5);
      DAT_00e0ca = lib_sub_sat_u16(DAT_00e0ca,uVar6 / 0xfa);
    }
    if ((v_air_sens_flags & 0x200) == 0) {
      sVar5 = lib_mul_u16_u8_shr8(v_air_pratio,c_ve_blend_b_off_pr_gain);
      uVar6 = lib_mul_u16_shr16(v_air_dt_seg,-1 - sVar5);
      DAT_00e0d8 = lib_sub_sat_u16(DAT_00e0d8,uVar6 / 0xfa);
    }
    else {
      sVar5 = lib_mul_u16_u8_shr8(v_air_pratio,c_ve_blend_b_on_pr_gain);
      uVar6 = lib_mul_u16_shr16(v_air_dt_seg,-1 - sVar5);
      DAT_00e0d8 = lib_sub_sat_u16(DAT_00e0d8,uVar6 / 0xfa);
    }
    switch(DAT_00ca8d) {
    case 0:
    case 4:
    case 8:
    case 0xc:
    case 0x10:
      lib_axis_set_b_u16(0x1498,0x1c,v_rpm);
      break;
    case 1:
    case 5:
    case 9:
    case 0xd:
    case 0x11:
      lib_axis_set_b_u16(0x14e6,0x1c,v_rpm);
      break;
    case 2:
    case 6:
    case 10:
    case 0xe:
    case 0x12:
      lib_axis_set_b_u16(0x14d0,0x1c,v_rpm);
      break;
    case 3:
    case 7:
    case 0xb:
    case 0xf:
    case 0x13:
      lib_axis_set_b_u16(0x14ba,0x1c,v_rpm);
    }
    DAT_00e0ce = lib_split2d_u16(*(undefined2 *)((uint3)DAT_00ca8d * 8 + 0x91e0c),
                                 *(undefined2 *)((uint3)DAT_00ca8d * 8 + 0x91e0e));
    DAT_00e0cc = lib_split2d_u16(*(undefined2 *)((uint3)DAT_00ca8d * 8 + 0x91e08),
                                 *(undefined2 *)((uint3)DAT_00ca8d * 8 + 0x91e0a));
    if (DAT_00ca8d < 0x10) {
      DAT_00e0d2 = lib_split2d_u16(*(undefined2 *)((uint3)DAT_00ca8d * 8 + 0x91e2c),
                                   *(undefined2 *)((uint3)DAT_00ca8d * 8 + 0x91e2e));
      DAT_00e0d0 = lib_split2d_u16(*(undefined2 *)((uint3)DAT_00ca8d * 8 + 0x91e28),
                                   *(undefined2 *)((uint3)DAT_00ca8d * 8 + 0x91e2a));
      uVar4 = lib_sub_u16_sat_s16(DAT_00e0d2,DAT_00e0ce);
      uVar4 = lib_mul_s16_u16_shr16(uVar4,uVar7);
      DAT_00e0d6 = lib_add_u16_s16_sat_u16(DAT_00e0ce,uVar4);
      uVar4 = lib_sub_u16_sat_s16(DAT_00e0d0,DAT_00e0cc);
      uVar7 = lib_mul_s16_u16_shr16(uVar4,uVar7);
      DAT_00e0d4 = lib_add_u16_s16_sat_u16(DAT_00e0cc,uVar7);
    }
    else {
      DAT_00e0d2 = DAT_00e0ce;
      DAT_00e0d6 = DAT_00e0ce;
      DAT_00e0d0 = DAT_00e0cc;
      DAT_00e0d4 = DAT_00e0cc;
    }
    if (DAT_00e0ca != 0) {
      if ((v_air_sens_flags & 0x40) == 0) {
        uVar7 = lib_muldiv_u16_rnd_sat(DAT_00e0c8,100 - (ushort)v_air_swirl_blend,100);
        uVar4 = lib_muldiv_u16_rnd_sat(DAT_00e0d6,v_air_swirl_blend,100);
        v_air_ve_slope_base = lib_add_sat_u16(uVar4,uVar7);
        uVar7 = lib_muldiv_u16_rnd_sat(DAT_00e0c6,100 - (ushort)v_air_swirl_blend,100);
        uVar4 = lib_muldiv_u16_rnd_sat(DAT_00e0d4,v_air_swirl_blend,100);
        v_air_ve_offset_base = lib_add_sat_u16(uVar4,uVar7);
      }
      else {
        uVar7 = lib_muldiv_u16_rnd_sat(DAT_00e0c8,v_air_swirl_blend,100);
        uVar4 = lib_muldiv_u16_rnd_sat(DAT_00e0d6,100 - (ushort)v_air_swirl_blend,100);
        v_air_ve_slope_base = lib_add_sat_u16(uVar4,uVar7);
        uVar7 = lib_muldiv_u16_rnd_sat(DAT_00e0c6,v_air_swirl_blend,100);
        uVar4 = lib_muldiv_u16_rnd_sat(DAT_00e0d4,100 - (ushort)v_air_swirl_blend,100);
        v_air_ve_offset_base = lib_add_sat_u16(uVar4,uVar7);
      }
    }
    if (DAT_00e0d8 != 0) {
      if ((v_air_sens_flags & 0x200) == 0) {
        uVar7 = lib_muldiv_u16_rnd_sat(DAT_00e0c8,100 - (ushort)v_air_vis_blend,100);
        uVar4 = lib_muldiv_u16_rnd_sat(DAT_00e0d6,v_air_vis_blend,100);
        v_air_ve_slope_base = lib_add_sat_u16(uVar4,uVar7);
        uVar7 = lib_muldiv_u16_rnd_sat(DAT_00e0c6,100 - (ushort)v_air_vis_blend,100);
        uVar4 = lib_muldiv_u16_rnd_sat(DAT_00e0d4,v_air_vis_blend,100);
        v_air_ve_offset_base = lib_add_sat_u16(uVar4,uVar7);
      }
      else {
        uVar7 = lib_muldiv_u16_rnd_sat(DAT_00e0c8,v_air_vis_blend,100);
        uVar4 = lib_muldiv_u16_rnd_sat(DAT_00e0d6,100 - (ushort)v_air_vis_blend,100);
        v_air_ve_slope_base = lib_add_sat_u16(uVar4,uVar7);
        uVar7 = lib_muldiv_u16_rnd_sat(DAT_00e0c6,v_air_vis_blend,100);
        uVar4 = lib_muldiv_u16_rnd_sat(DAT_00e0d4,100 - (ushort)v_air_vis_blend,100);
        v_air_ve_offset_base = lib_add_sat_u16(uVar4,uVar7);
      }
    }
  }
  return;
}


/* ---- disassembly ----
0c5e78  mov [-r0],r9
0c5e7a  mov [-r0],r8
0c5e7c  mov r9,#0x0
0c5e7e  movb RL1,0xd668
0c5e82  cmpb RL1,0x106
0c5e86  jmpr cc_ULE,0x0c5ea0
0c5e88  movb 0xca86,0xff1c
0c5e8c  movb RL2,0x105
0c5e90  movb 0xca88,RL2
0c5e94  movb RL3,0x106
0c5e98  movb 0xca89,RL3
0c5e9c  jmpa cc_UC,0x0c5f14
0c5ea0  LAB_0c5ea0: movb RL1,0xd668
0c5ea4  cmpb RL1,0x107
0c5ea8  jmpr cc_ULE,0x0c5ec2
0c5eaa  movb RL2,#0x1
0c5eac  movb 0xca86,RL2
0c5eb0  movb RL3,0x106
0c5eb4  movb 0xca88,RL3
0c5eb8  movb RL4,0x107
0c5ebc  movb 0xca89,RL4
0c5ec0  jmpr cc_UC,0x0c5f14
0c5ec2  LAB_0c5ec2: movb RL1,0xd668
0c5ec6  cmpb RL1,0x108
0c5eca  jmpr cc_ULE,0x0c5ee4
0c5ecc  movb RL2,#0x2
0c5ece  movb 0xca86,RL2
0c5ed2  movb RL3,0x107
0c5ed6  movb 0xca88,RL3
0c5eda  movb RL4,0x108
0c5ede  movb 0xca89,RL4
0c5ee2  jmpr cc_UC,0x0c5f14
0c5ee4  LAB_0c5ee4: movb RL1,0xd668
0c5ee8  cmpb RL1,0x109
0c5eec  jmpr cc_ULE,0x0c5efe
0c5eee  movb RL2,#0x3
0c5ef0  movb 0xca86,RL2
0c5ef4  movb RL3,0x108
0c5ef8  movb 0xca88,RL3
0c5efc  jmpr cc_UC,0x0c5f0c
0c5efe  LAB_0c5efe: movb RL1,#0x4
0c5f00  movb 0xca86,RL1
0c5f04  movb RL2,0x109
0c5f08  movb 0xca88,RL2
0c5f0c  LAB_0c5f0c: movb RL1,0x109
0c5f10  movb 0xca89,RL1
0c5f14  LAB_0c5f14: movbz r8,0xca86
0c5f18  shl r8,#0x2
0c5f1a  mov r12,#0x0
0c5f1c  bmov r12.0x0,0xfd56.0x7
0c5f20  shl r12,#0x1
0c5f22  add r8,r12
0c5f24  mov r12,#0x0
0c5f26  bmov r12.0x0,0xfd56.0x4
0c5f2a  add r8,r12
0c5f2c  mov r1,r8
0c5f2e  movb 0xca87,RL1
0c5f32  mov r12,#0xde4
0c5f36  mov r13,#0x1c
0c5f3a  movbz r14,0xd534
0c5f3e  calls 0x0a3002
0c5f42  movb RL1,0xca87
0c5f46  cmpb RL1,#0x13
0c5f4a  jmpr cc_UGT,0x0c5f9e
0c5f4c  movbz r8,RL1
0c5f4e  shl r8,#0x1
0c5f50  add r8,#0x9ebc
0c5f54  mov r8,[r8]
0c5f56  switchD: jmpi cc_UC,[r8]
0c5f58  caseD_1: mov r12,#0x14e6
0c5f5c  mov r13,#0x1c
0c5f60  mov r14,0xe15a
0c5f64  calls 0x0a310a
0c5f68  jmpr cc_UC,0x0c5f9e
0c5f6a  caseD_2: mov r12,#0x14d0
0c5f6e  mov r13,#0x1c
0c5f72  mov r14,0xe15a
0c5f76  calls 0x0a310a
0c5f7a  jmpr cc_UC,0x0c5f9e
0c5f7c  caseD_3: mov r12,#0x14ba
0c5f80  mov r13,#0x1c
0c5f84  mov r14,0xe15a
0c5f88  calls 0x0a310a
0c5f8c  jmpr cc_UC,0x0c5f9e
0c5f8e  caseD_0: mov r12,#0x1498
0c5f92  mov r13,#0x1c
0c5f96  mov r14,0xe15a
0c5f9a  calls 0x0a310a
0c5f9e  default: movbz r8,0xca87
0c5fa2  shl r8,#0x3
0c5fa4  mov r12,[r8+#0x9e0c]
0c5fa8  mov r13,[r8+#0x9e0e]
0c5fac  calls 0x0a3296
0c5fb0  mov 0xe0c0,r4
0c5fb4  movbz r8,0xca87
0c5fb8  shl r8,#0x3
0c5fba  mov r12,[r8+#0x9e08]
0c5fbe  mov r13,[r8+#0x9e0a]
0c5fc2  calls 0x0a3296
0c5fc6  mov 0xe0be,r4
0c5fca  movb RL1,0xca87
0c5fce  cmpb RL1,#0x10
0c5fd2  jmpr cc_C,0x0c5fec
0c5fd4  mov r8,0xe0c0
0c5fd8  mov 0xe0c4,r8
0c5fdc  mov 0xe0c2,r4
0c5fe0  mov 0xe0c8,r8
0c5fe4  mov 0xe0c6,r4
0c5fe8  jmpa cc_UC,0x0c6086
0c5fec  LAB_0c5fec: movbz r8,0xca87
0c5ff0  shl r8,#0x3
0c5ff2  mov r12,[r8+#0x9e2c]
0c5ff6  mov r13,[r8+#0x9e2e]
0c5ffa  calls 0x0a3296
0c5ffe  mov 0xe0c4,r4
0c6002  movbz r8,0xca87
0c6006  shl r8,#0x3
0c6008  mov r12,[r8+#0x9e28]
0c600c  mov r13,[r8+#0x9e2a]
0c6010  calls 0x0a3296
0c6014  mov 0xe0c2,r4
0c6018  movbz r12,0xca88
0c601c  movbz r13,0xd668
0c6020  calls 0x0a4e94
0c6024  movbz r8,RL4
0c6026  movbz r12,0xca88
0c602a  movbz r13,0xca89
0c602e  calls 0x0a4e94
0c6032  movbz r9,RL4
0c6034  mov r13,r9
0c6036  mov r12,r8
0c6038  calls 0x0a4504
0c603c  mov r9,r4
0c603e  mov r12,0xe0c4
0c6042  mov r13,0xe0c0
0c6046  calls 0x0a4e66
0c604a  mov r8,r4
0c604c  mov r12,r8
0c604e  mov r13,r9
0c6050  calls 0x0a4a42
0c6054  mov r13,r4
0c6056  mov r12,0xe0c0
0c605a  calls 0x0a42f4
0c605e  mov 0xe0c8,r4
0c6062  mov r12,0xe0c2
0c6066  mov r13,0xe0be
0c606a  calls 0x0a4e66
0c606e  mov r8,r4
0c6070  mov r12,r8
0c6072  mov r13,r9
0c6074  calls 0x0a4a42
0c6078  mov r13,r4
0c607a  mov r12,0xe0be
0c607e  calls 0x0a42f4
0c6082  mov 0xe0c6,r4
0c6086  LAB_0c6086: jb 0xfd56.0x5,0x0c609a
0c608a  jnb 0xfd56.0x4,0x0c609a
0c608e  mov r8,0x71e
0c6092  mov 0xe0ca,r8
0c6096  bset 0xfd56.0x6
0c6098  jmpr cc_UC,0x0c60ac
0c609a  LAB_0c609a: jnb 0xfd56.0x5,0x0c60ac
0c609e  jb 0xfd56.0x4,0x0c60ac
0c60a2  mov r8,0x720
0c60a6  mov 0xe0ca,r8
0c60aa  bclr 0xfd56.0x6
0c60ac  LAB_0c60ac: bmov 0xfd56.0x5,0xfd56.0x4
0c60b0  jb 0xfd56.0x8,0x0c60c4
0c60b4  jnb 0xfd56.0x7,0x0c60c4
0c60b8  mov r8,0x718
0c60bc  mov 0xe0d8,r8
0c60c0  bset 0xfd56.0x9
0c60c2  jmpr cc_UC,0x0c60d6
0c60c4  LAB_0c60c4: jnb 0xfd56.0x8,0x0c60d6
0c60c8  jb 0xfd56.0x7,0x0c60d6
0c60cc  mov r8,0x71a
0c60d0  mov 0xe0d8,r8
0c60d4  bclr 0xfd56.0x9
0c60d6  LAB_0c60d6: bmov 0xfd56.0x8,0xfd56.0x7
0c60da  mov r8,0xe0ca
0c60de  jmpr cc_NE,0x0c6142
0c60e0  mov r12,0xe0d8
0c60e4  jmpr cc_NE,0x0c6142
0c60e6  jnb 0xfd56.0x4,0x0c60fc
0c60ea  movb RL1,0xca8a
0c60ee  cmpb RL1,#0x64
0c60f2  jmpr cc_EQ,0x0c60fc
0c60f4  movb RL2,#0x64
0c60f8  movb 0xca8a,RL2
0c60fc  LAB_0c60fc: jb 0xfd56.0x4,0x0c610a
0c6100  movb RL1,0xca8a
0c6104  jmpr cc_EQ,0x0c610a
0c6106  movb 0xca8a,0xff1c
0c610a  LAB_0c610a: jnb 0xfd56.0x7,0x0c6120
0c610e  movb RL1,0xca8b
0c6112  cmpb RL1,#0x64
0c6116  jmpr cc_EQ,0x0c6120
0c6118  movb RL2,#0x64
0c611c  movb 0xca8b,RL2
0c6120  LAB_0c6120: jb 0xfd56.0x7,0x0c612e
0c6124  movb RL1,0xca8b
0c6128  jmpr cc_EQ,0x0c612e
0c612a  movb 0xca8b,0xff1c
0c612e  LAB_0c612e: mov r8,0xe0c8
0c6132  mov 0xe0ac,r8
0c6136  mov r9,0xe0c6
0c613a  mov 0xe0aa,r9
0c613e  jmpa cc_UC,0x0c65da
0c6142  LAB_0c6142: mov r8,0xe0ca
0c6146  cmp r8,#0x0
0c6148  jmpr cc_ULE,0x0c61b0
0c614a  jnb 0xfd56.0x4,0x0c6182
0c614e  movb RL1,0xca87
0c6152  subb RL1,#0x1
0c6154  movb 0xca8d,RL1
0c6158  mov r12,r8
0c615a  mov r13,#0x64
0c615e  mov r14,0x71e
0c6162  calls 0x0a461a
0c6166  mov r8,r4
0c6168  cmp r8,#0x64
0c616c  jmpr cc_ULE,0x0c6172
0c616e  mov r8,#0x64
0c6172  LAB_0c6172: mov r1,r8
0c6174  movb RL2,#0x64
0c6178  subb RL2,RL1
0c617a  movb 0xca8a,RL2
0c617e  jmpa cc_UC,0x0c621a
0c6182  LAB_0c6182: movb RL1,0xca87
0c6186  addb RL1,#0x1
0c6188  movb 0xca8d,RL1
0c618c  mov r12,0xe0ca
0c6190  mov r13,#0x64
0c6194  mov r14,0x720
0c6198  calls 0x0a461a
0c619c  mov r8,r4
0c619e  cmp r8,#0x64
0c61a2  jmpr cc_ULE,0x0c61a8
0c61a4  mov r8,#0x64
0c61a8  LAB_0c61a8: mov r1,r8
0c61aa  movb 0xca8a,RL1
0c61ae  jmpr cc_UC,0x0c621a
0c61b0  LAB_0c61b0: mov r8,0xe0d8
0c61b4  cmp r8,#0x0
0c61b6  jmpr cc_ULE,0x0c621a
0c61b8  jnb 0xfd56.0x7,0x0c61ee
0c61bc  movb RL1,0xca87
0c61c0  subb RL1,#0x2
0c61c2  movb 0xca8d,RL1
0c61c6  mov r12,r8
0c61c8  mov r13,#0x64
0c61cc  mov r14,0x718
0c61d0  calls 0x0a461a
0c61d4  mov r8,r4
0c61d6  cmp r8,#0x64
0c61da  jmpr cc_ULE,0x0c61e0
0c61dc  mov r8,#0x64
0c61e0  LAB_0c61e0: mov r1,r8
0c61e2  movb RL2,#0x64
0c61e6  subb RL2,RL1
0c61e8  movb 0xca8b,RL2
0c61ec  jmpr cc_UC,0x0c621a
0c61ee  LAB_0c61ee: movb RL1,0xca87
0c61f2  addb RL1,#0x2
0c61f4  movb 0xca8d,RL1
0c61f8  mov r12,0xe0d8
0c61fc  mov r13,#0x64
0c6200  mov r14,0x71a
0c6204  calls 0x0a461a
0c6208  mov r8,r4
0c620a  cmp r8,#0x64
0c620e  jmpr cc_ULE,0x0c6214
0c6210  mov r8,#0x64
0c6214  LAB_0c6214: mov r1,r8
0c6216  movb 0xca8b,RL1
0c621a  LAB_0c621a: jnb 0xfd56.0x6,0x0c6256
0c621e  mov r12,0xd6fe
0c6222  movbz r13,0x2ae
0c6226  calls 0x0a4b1a
0c622a  mov r13,#0xffff
0c622e  sub r13,r4
0c6230  mov r12,0xd716
0c6234  calls 0x0a4b74
0c6238  mov r13,r4
0c623a  mov r8,#0xfa
0c623e  mov 0xfe0e,r13
0c6242  divu r8
0c6244  mov r13,0xfe0e
0c6248  mov r12,0xe0ca
0c624c  calls 0x0a4eb2
0c6250  mov 0xe0ca,r4
0c6254  jmpr cc_UC,0x0c628c
0c6256  LAB_0c6256: mov r12,0xd6fe
0c625a  movbz r13,0x2af
0c625e  calls 0x0a4b1a
0c6262  mov r13,#0xffff
0c6266  sub r13,r4
0c6268  mov r12,0xd716
0c626c  calls 0x0a4b74
0c6270  mov r13,r4
0c6272  mov r8,#0xfa
0c6276  mov 0xfe0e,r13
0c627a  divu r8
0c627c  mov r13,0xfe0e
0c6280  mov r12,0xe0ca
0c6284  calls 0x0a4eb2
0c6288  mov 0xe0ca,r4
0c628c  LAB_0c628c: jnb 0xfd56.0x9,0x0c62c8
0c6290  mov r12,0xd6fe
0c6294  movbz r13,0x2ac
0c6298  calls 0x0a4b1a
0c629c  mov r13,#0xffff
0c62a0  sub r13,r4
0c62a2  mov r12,0xd716
0c62a6  calls 0x0a4b74
0c62aa  mov r13,r4
0c62ac  mov r8,#0xfa
0c62b0  mov 0xfe0e,r13
0c62b4  divu r8
0c62b6  mov r13,0xfe0e
0c62ba  mov r12,0xe0d8
0c62be  calls 0x0a4eb2
0c62c2  mov 0xe0d8,r4
0c62c6  jmpr cc_UC,0x0c62fe
0c62c8  LAB_0c62c8: mov r12,0xd6fe
0c62cc  movbz r13,0x2ad
0c62d0  calls 0x0a4b1a
0c62d4  mov r13,#0xffff
0c62d8  sub r13,r4
0c62da  mov r12,0xd716
0c62de  calls 0x0a4b74
0c62e2  mov r13,r4
0c62e4  mov r8,#0xfa
0c62e8  mov 0xfe0e,r13
0c62ec  divu r8
0c62ee  mov r13,0xfe0e
0c62f2  mov r12,0xe0d8
0c62f6  calls 0x0a4eb2
0c62fa  mov 0xe0d8,r4
0c62fe  LAB_0c62fe: movb RL1,0xca8d
0c6302  cmpb RL1,#0x13
0c6306  jmpr cc_UGT,0x0c635a
0c6308  movbz r8,RL1
0c630a  shl r8,#0x1
0c630c  add r8,#0x9ee4
0c6310  mov r8,[r8]
0c6312  switchD: jmpi cc_UC,[r8]
0c6314  caseD_1: mov r12,#0x14e6
0c6318  mov r13,#0x1c
0c631c  mov r14,0xe15a
0c6320  calls 0x0a310a
0c6324  jmpr cc_UC,0x0c635a
0c6326  caseD_2: mov r12,#0x14d0
0c632a  mov r13,#0x1c
0c632e  mov r14,0xe15a
0c6332  calls 0x0a310a
0c6336  jmpr cc_UC,0x0c635a
0c6338  caseD_3: mov r12,#0x14ba
0c633c  mov r13,#0x1c
0c6340  mov r14,0xe15a
0c6344  calls 0x0a310a
0c6348  jmpr cc_UC,0x0c635a
0c634a  caseD_0: mov r12,#0x1498
0c634e  mov r13,#0x1c
0c6352  mov r14,0xe15a
0c6356  calls 0x0a310a
0c635a  default: movbz r8,0xca8d
0c635e  shl r8,#0x3
0c6360  mov r12,[r8+#0x9e0c]
0c6364  mov r13,[r8+#0x9e0e]
0c6368  calls 0x0a3296
0c636c  mov 0xe0ce,r4
0c6370  movbz r8,0xca8d
0c6374  shl r8,#0x3
0c6376  mov r12,[r8+#0x9e08]
0c637a  mov r13,[r8+#0x9e0a]
0c637e  calls 0x0a3296
0c6382  mov 0xe0cc,r4
0c6386  movb RL1,0xca8d
0c638a  cmpb RL1,#0x10
0c638e  jmpr cc_C,0x0c63a6
0c6390  mov r8,0xe0ce
0c6394  mov 0xe0d2,r8
0c6398  mov 0xe0d0,r4
0c639c  mov 0xe0d6,r8
0c63a0  mov 0xe0d4,r4
0c63a4  jmpr cc_UC,0x0c641a
0c63a6  LAB_0c63a6: movbz r8,0xca8d
0c63aa  shl r8,#0x3
0c63ac  mov r12,[r8+#0x9e2c]
0c63b0  mov r13,[r8+#0x9e2e]
0c63b4  calls 0x0a3296
0c63b8  mov 0xe0d2,r4
0c63bc  movbz r8,0xca8d
0c63c0  shl r8,#0x3
0c63c2  mov r12,[r8+#0x9e28]
0c63c6  mov r13,[r8+#0x9e2a]
0c63ca  calls 0x0a3296
0c63ce  mov 0xe0d0,r4
0c63d2  mov r12,0xe0d2
0c63d6  mov r13,0xe0ce
0c63da  calls 0x0a4e66
0c63de  mov r8,r4
0c63e0  mov r12,r8
0c63e2  mov r13,r9
0c63e4  calls 0x0a4a42
0c63e8  mov r13,r4
0c63ea  mov r12,0xe0ce
0c63ee  calls 0x0a42f4
0c63f2  mov 0xe0d6,r4
0c63f6  mov r12,0xe0d0
0c63fa  mov r13,0xe0cc
0c63fe  calls 0x0a4e66
0c6402  mov r8,r4
0c6404  mov r12,r8
0c6406  mov r13,r9
0c6408  calls 0x0a4a42
0c640c  mov r13,r4
0c640e  mov r12,0xe0cc
0c6412  calls 0x0a42f4
0c6416  mov 0xe0d4,r4
0c641a  LAB_0c641a: mov r8,0xe0ca
0c641e  cmp r8,#0x0
0c6420  jmpa cc_ULE,0x0c64fa
0c6424  jb 0xfd56.0x6,0x0c6492
0c6428  mov r12,0xe0c8
0c642c  movbz r9,0xca8a
0c6430  mov r13,#0x64
0c6434  sub r13,r9
0c6436  mov r14,#0x64
0c643a  calls 0x0a461a
0c643e  mov r8,r4
0c6440  mov r12,0xe0d6
0c6444  movbz r13,0xca8a
0c6448  mov r14,#0x64
0c644c  calls 0x0a461a
0c6450  mov r12,r4
0c6452  mov r13,r8
0c6454  calls 0x0a42e6
0c6458  mov 0xe0ac,r4
0c645c  mov r12,0xe0c6
0c6460  movbz r8,0xca8a
0c6464  mov r13,#0x64
0c6468  sub r13,r8
0c646a  mov r14,#0x64
0c646e  calls 0x0a461a
0c6472  mov r8,r4
0c6474  mov r12,0xe0d4
0c6478  movbz r13,0xca8a
0c647c  mov r14,#0x64
0c6480  calls 0x0a461a
0c6484  mov r12,r4
0c6486  mov r13,r8
0c6488  calls 0x0a42e6
0c648c  mov 0xe0aa,r4
0c6490  jmpr cc_UC,0x0c64fa
0c6492  LAB_0c6492: mov r12,0xe0c8
0c6496  movbz r13,0xca8a
0c649a  mov r14,#0x64
0c649e  calls 0x0a461a
0c64a2  mov r8,r4
0c64a4  mov r12,0xe0d6
0c64a8  movbz r9,0xca8a
0c64ac  mov r13,#0x64
0c64b0  sub r13,r9
0c64b2  mov r14,#0x64
0c64b6  calls 0x0a461a
0c64ba  mov r12,r4
0c64bc  mov r13,r8
0c64be  calls 0x0a42e6
0c64c2  mov 0xe0ac,r4
0c64c6  mov r12,0xe0c6
0c64ca  movbz r13,0xca8a
0c64ce  mov r14,#0x64
0c64d2  calls 0x0a461a
0c64d6  mov r8,r4
0c64d8  mov r12,0xe0d4
0c64dc  movbz r9,0xca8a
0c64e0  mov r13,#0x64
0c64e4  sub r13,r9
0c64e6  mov r14,#0x64
0c64ea  calls 0x0a461a
0c64ee  mov r12,r4
0c64f0  mov r13,r8
0c64f2  calls 0x0a42e6
0c64f6  mov 0xe0aa,r4
0c64fa  LAB_0c64fa: mov r8,0xe0d8
0c64fe  cmp r8,#0x0
0c6500  jmpa cc_ULE,0x0c65da
0c6504  jb 0xfd56.0x9,0x0c6572
0c6508  mov r12,0xe0c8
0c650c  movbz r9,0xca8b
0c6510  mov r13,#0x64
0c6514  sub r13,r9
0c6516  mov r14,#0x64
0c651a  calls 0x0a461a
0c651e  mov r8,r4
0c6520  mov r12,0xe0d6
0c6524  movbz r13,0xca8b
0c6528  mov r14,#0x64
0c652c  calls 0x0a461a
0c6530  mov r12,r4
0c6532  mov r13,r8
0c6534  calls 0x0a42e6
0c6538  mov 0xe0ac,r4
0c653c  mov r12,0xe0c6
0c6540  movbz r8,0xca8b
0c6544  mov r13,#0x64
0c6548  sub r13,r8
0c654a  mov r14,#0x64
0c654e  calls 0x0a461a
0c6552  mov r8,r4
0c6554  mov r12,0xe0d4
0c6558  movbz r13,0xca8b
0c655c  mov r14,#0x64
0c6560  calls 0x0a461a
0c6564  mov r12,r4
0c6566  mov r13,r8
0c6568  calls 0x0a42e6
0c656c  mov 0xe0aa,r4
0c6570  jmpr cc_UC,0x0c65da
0c6572  LAB_0c6572: mov r12,0xe0c8
0c6576  movbz r13,0xca8b
0c657a  mov r14,#0x64
0c657e  calls 0x0a461a
0c6582  mov r8,r4
0c6584  mov r12,0xe0d6
0c6588  movbz r9,0xca8b
0c658c  mov r13,#0x64
0c6590  sub r13,r9
0c6592  mov r14,#0x64
0c6596  calls 0x0a461a
0c659a  mov r12,r4
0c659c  mov r13,r8
0c659e  calls 0x0a42e6
0c65a2  mov 0xe0ac,r4
0c65a6  mov r12,0xe0c6
0c65aa  movbz r13,0xca8b
0c65ae  mov r14,#0x64
0c65b2  calls 0x0a461a
0c65b6  mov r8,r4
0c65b8  mov r12,0xe0d4
0c65bc  movbz r9,0xca8b
0c65c0  mov r13,#0x64
0c65c4  sub r13,r9
0c65c6  mov r14,#0x64
0c65ca  calls 0x0a461a
0c65ce  mov r12,r4
0c65d0  mov r13,r8
0c65d2  calls 0x0a42e6
0c65d6  mov 0xe0aa,r4
0c65da  LAB_0c65da: mov r8,[r0+]
0c65dc  mov r9,[r0+]
0c65de  ret
*/
