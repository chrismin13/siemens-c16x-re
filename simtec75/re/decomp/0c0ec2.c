// cam_target_offsets_rates @ 0c0ec2  (1608 bytes)

/* compute cold lock, overrun ramp, cat-heat offset, park unstick pulse, $AE override, load-grad
   slew limits */

void cam_target_offsets_rates(void)

{
  int iVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  
  if (((v_cam_ctrl_state != 4) || ((v_idle_cl_flags & 0x80) == 0)) && (v_cam_ctrl_state != 2)) {
    cam_tgt_offset_reset();
    DAT_00d682 = DAT_00d680;
    if ((v_cam_in_struct == '\0') && (c_cam_unstick_en != '\0')) {
      DAT_00d530 = 0;
    }
    if (v_cam_ex_struct != '\0') {
      DAT_00d680 = v_cam_load;
      DAT_00d684 = v_cam_ctrl_state;
      return;
    }
    if (c_cam_unstick_en == '\0') {
      DAT_00d680 = v_cam_load;
      DAT_00d684 = v_cam_ctrl_state;
      return;
    }
    DAT_00d664 = 0;
    DAT_00d680 = v_cam_load;
    DAT_00d684 = v_cam_ctrl_state;
    return;
  }
  if ((v_pwr_flags & 0x800) == 0) {
    if (v_cam_in_struct == '\0') {
      DAT_00d529 = 0;
      DAT_00d528 = c_cam_in_park;
      DAT_00d524 = 0;
    }
    if (v_cam_ex_struct != '\0') goto LAB_0c1308;
    DAT_00d65c = c_cam_ex_park;
  }
  else if (c_cam_const_ovrd_en == '\0') {
    if ((c_cam_cool_min < v_ect) && (c_cam_oil_min < v_oil_temp)) {
      if (((((v_eng_flags & 0x10) == 0) && ((v_eng_flags & 0x20) == 0)) ||
          (v_ect < c_cam_ovr_ect_min)) ||
         ((c_cam_ovr_oil_max < v_oil_temp || (v_oil_temp < c_cam_ovr_oil_min)))) {
        if (((v_start_gear_flags & 0x1000) == 0) || (v_run_time_100ms <= c_cam_catheat_delay)) {
          if (v_cam_in_struct == '\0') {
            DAT_00d529 = 1;
            v_cam_in_tgt_ofs = 0;
            DAT_00d524 = 0;
          }
          if (v_cam_ex_struct == '\0') goto LAB_0c10f2;
        }
        else {
          if ((v_eng_flags & 4) == 0) {
            if ((v_cam_flags & 0x1000) == 0) {
              uVar2 = lib_map2d_u8_x16y16(0x9cde,v_rpm,v_cam_load);
              if (v_cam_in_struct == '\0') {
                v_cam_in_tgt_ofs = lib_mul_s16_u8_shr8(v_cam_in_catheat_pl,uVar2);
              }
              if (v_cam_ex_struct == '\0') {
                v_cam_ex_tgt_ofs = lib_mul_s16_u8_shr8(v_cam_ex_catheat_pl,uVar2);
              }
            }
            else {
              if (v_cam_in_struct == '\0') {
                v_cam_in_tgt_ofs = 0;
              }
              if (v_cam_ex_struct == '\0') {
                v_cam_ex_tgt_ofs = 0;
              }
            }
          }
          else {
            if (v_cam_in_struct == '\0') {
              v_cam_in_tgt_ofs = v_cam_in_catheat_idle;
            }
            if (v_cam_ex_struct == '\0') {
              v_cam_ex_tgt_ofs = v_cam_ex_catheat_idle;
            }
          }
          if (v_cam_in_struct == '\0') {
            DAT_00d529 = 1;
            DAT_00d524 = 0;
          }
          if (v_cam_ex_struct == '\0') {
            DAT_00d65d = 1;
            goto LAB_0c10f6;
          }
        }
      }
      else {
        if (v_cam_in_struct == '\0') {
          DAT_00d529 = 1;
          if ((v_idle_cl_flags & 0x400) == 0) {
            v_cam_in_tgt_ofs = 0;
            DAT_00d524 = 0;
          }
          else {
            uVar2 = lib_step1d_u8_x8(0x9cd6,v_rpm32);
            uVar3 = lib_add_u16_s16_sat_s16(uVar2,DAT_00d524);
            v_cam_in_tgt_ofs = lib_limit_s16_signed(uVar3,0xa0);
            DAT_00d524 = v_cam_in_tgt_ofs;
          }
        }
        if (v_cam_ex_struct == '\0') {
          DAT_00d65d = 1;
          if ((v_idle_cl_flags & 0x400) == 0) {
LAB_0c10f2:
            DAT_00d65d = 1;
            v_cam_ex_tgt_ofs = 0;
            goto LAB_0c10f6;
          }
          uVar2 = lib_step1d_u8_x8(0x9cd6,v_rpm32);
          uVar3 = lib_sub_s16_u16_sat_s16(DAT_00d658,uVar2);
          v_cam_ex_tgt_ofs = lib_limit_s16_signed(uVar3,0xff60);
          DAT_00d658 = v_cam_ex_tgt_ofs;
        }
      }
    }
    else {
      if (v_cam_in_struct == '\0') {
        DAT_00d529 = 0;
        DAT_00d528 = c_cam_in_cold_tgt;
        DAT_00d524 = 0;
      }
      if (v_cam_ex_struct == '\0') {
        DAT_00d65d = 0;
        DAT_00d65c = c_cam_ex_cold_tgt;
LAB_0c10f6:
        DAT_00d658 = 0;
      }
    }
    if (v_cam_in_struct == '\0') {
      if (DAT_00d4f2 == '\0') {
        DAT_00d530 = 0;
      }
      else if (DAT_00d530 < (byte)c_cam_unstick_max_cnt) {
        if (DAT_00d52f == '\0') {
          uVar4 = (ushort)DAT_00d530;
          DAT_00d52f = '\x01';
          uVar2 = lib_step1d_u8_x8(0x9cce,v_rpm32);
          DAT_00d52e = lib_mul_u8_shr7_sat(uVar2,*(undefined1 *)
                                                  ((uint3)(uVar4 % 3 + 0x17c) + 0x70000));
        }
        if (DAT_00d52e != '\0') {
          DAT_00d52e = DAT_00d52e + -1;
        }
        if (DAT_00d52e == '\0') {
          DAT_00d52f = '\0';
          if (DAT_00d531 == '\0') {
            DAT_00d531 = '\x01';
            DAT_00d526 = 0xa0;
            DAT_00d533 = 1;
          }
          else {
            DAT_00d531 = '\0';
            if ((c_cam_cool_min < v_ect) && (c_cam_oil_min < v_oil_temp)) {
              DAT_00d526 = 0;
              DAT_00d533 = 1;
            }
            else {
              DAT_00d532 = c_cam_in_cold_tgt;
              DAT_00d533 = 0;
            }
            if (DAT_00d530 != 0xff) {
              DAT_00d530 = DAT_00d530 + 1;
            }
          }
        }
        DAT_00d529 = DAT_00d533;
        v_cam_in_tgt_ofs = DAT_00d526;
        DAT_00d528 = DAT_00d532;
      }
    }
    if (v_cam_ex_struct == '\0') {
      if (DAT_00d626 == '\0') {
        DAT_00d664 = 0;
      }
      else if (DAT_00d664 < (byte)c_cam_unstick_max_cnt) {
        if (DAT_00d663 == '\0') {
          uVar4 = (ushort)DAT_00d664;
          DAT_00d663 = '\x01';
          uVar2 = lib_step1d_u8_x8(0x9cce,v_rpm32);
          DAT_00d662 = lib_mul_u8_shr7_sat(uVar2,*(undefined1 *)
                                                  ((uint3)(uVar4 % 3 + 0x17c) + 0x70000));
        }
        if (DAT_00d662 != '\0') {
          DAT_00d662 = DAT_00d662 + -1;
        }
        if (DAT_00d662 == '\0') {
          DAT_00d663 = '\0';
          if (DAT_00d665 == '\0') {
            DAT_00d665 = '\x01';
            DAT_00d65a = 0xff60;
            DAT_00d667 = 1;
          }
          else {
            DAT_00d665 = '\0';
            if ((c_cam_cool_min < v_ect) && (c_cam_oil_min < v_oil_temp)) {
              DAT_00d65a = 0;
              DAT_00d667 = 1;
            }
            else {
              DAT_00d666 = c_cam_ex_cold_tgt;
              DAT_00d667 = 0;
            }
            if (DAT_00d664 != 0xff) {
              DAT_00d664 = DAT_00d664 + 1;
            }
          }
        }
        DAT_00d65d = DAT_00d667;
        v_cam_ex_tgt_ofs = DAT_00d65a;
        DAT_00d65c = DAT_00d666;
      }
    }
    if ((v_diag_ign_flags & 8) == 0) goto LAB_0c1308;
    if ((bRam0918db & v_eng_flags) == 0) {
      DAT_00d0cd = 0;
      DAT_00d0ce = 3;
      diag_devctl_abort_e3();
      goto LAB_0c1308;
    }
    if (v_cam_in_struct == '\0') {
      DAT_00d529 = 0;
      DAT_00d528 = DAT_00c8fe;
      DAT_00d524 = 0;
    }
    if (v_cam_ex_struct != '\0') goto LAB_0c1308;
    DAT_00d65c = DAT_00c8ff;
  }
  else {
    if (v_cam_in_struct == '\0') {
      DAT_00d529 = 0;
      DAT_00d528 = c_cam_in_fixed_tgt;
      DAT_00d524 = 0;
    }
    if (v_cam_ex_struct != '\0') goto LAB_0c1308;
    DAT_00d65c = c_cam_ex_fixed_tgt;
  }
  DAT_00d65d = 0;
  DAT_00d658 = 0;
LAB_0c1308:
  if (c_cam_load_grad_alt == '\0') {
    uVar3 = lib_sub_u16_sat_s16(v_cam_load,DAT_00d682);
    v_cam_load_grad = lib_muldiv_u16_s16_u16_rnd_sat(0x7a2,uVar3,v_cam_seg_dt);
  }
  else {
    uVar3 = lib_sub_u16_sat_s16(v_cam_load,DAT_00d680);
    v_cam_load_grad = lib_muldiv_u16_s16_u16_rnd_sat(0xf44,uVar3,v_cam_seg_dt);
  }
  if (v_cam_in_struct == '\0') {
    if ((((DAT_00d4f2 == '\0') && ((v_pwr_flags & 0x800) != 0)) && (c_cam_slew_dis == '\0')) &&
       ((v_cam_flags & 0x10) == 0)) {
      lib_axis_idx_a_u16(0x6d0,0x1d,v_rpm);
      lib_axis_idx_b_u16(0x6e2,0x1d,v_cam_load_grad + -0x8000);
      uVar4 = lib_map1d_u8_x8(0x9cea,v_ect);
      uVar5 = lib_map1d_u8_x8(0x9cf2,v_oil_temp);
      sVar6 = lib_split2d_step_u8(0xbd0,0x1d);
      iVar1 = (uint)(ushort)(sVar6 << 8) * (uint)v_cam_seg_dt;
      uVar3 = lib_div_u32_u16_rnd_sat((short)iVar1,(short)((uint)iVar1 >> 0x10),0x3d11);
      v_cam_in_slew_adv = lib_mul_u16_shr16(uVar3,(uVar4 & 0xff) * (uVar5 & 0xff));
      uVar3 = lib_mul_u16_shrn_sat(v_cam_in_slew_adv,(ushort)c_cam_in_slew_ret_fac << 8,0xb);
      v_cam_in_slew_ret = lib_add_sat_u16(uVar3,c_cam_in_slew_ret_ofs);
    }
    else {
      v_cam_in_slew_adv = 0xffff;
      v_cam_in_slew_ret = 0xffff;
    }
  }
  if (v_cam_ex_struct == '\0') {
    if (((DAT_00d626 == '\0') && ((v_pwr_flags & 0x800) != 0)) &&
       ((c_cam_slew_dis == '\0' && ((v_cam_flags & 0x10) == 0)))) {
      lib_axis_idx_a_u16(0x6d0,0x1d,v_rpm);
      lib_axis_idx_b_u16(0x6e2,0x1d,v_cam_load_grad + -0x8000);
      uVar4 = lib_map1d_u8_x8(0x9cea,v_ect);
      uVar5 = lib_map1d_u8_x8(0x9cfa,v_oil_temp);
      sVar6 = lib_split2d_step_u8(0xb70,0x1d);
      iVar1 = (uint)(ushort)(sVar6 << 8) * (uint)v_cam_seg_dt;
      uVar3 = lib_div_u32_u16_rnd_sat((short)iVar1,(short)((uint)iVar1 >> 0x10),0x3d11);
      v_cam_ex_slew_adv = lib_mul_u16_shr16(uVar3,(uVar4 & 0xff) * (uVar5 & 0xff));
      uVar3 = lib_mul_u16_shrn_sat(v_cam_ex_slew_adv,(ushort)c_cru_ki_ramp_scale._1_1_ << 8,0xb);
      v_cam_ex_slew_ret = lib_add_sat_u16(uVar3,c_cam_ex_slew_ret_ofs);
    }
    else {
      v_cam_ex_slew_ret = 0xffff;
      v_cam_ex_slew_adv = 0xffff;
    }
  }
  DAT_00d684 = v_cam_ctrl_state;
  DAT_00d682 = DAT_00d680;
  DAT_00d680 = v_cam_load;
  return;
}


/* ---- disassembly ----
0c0ec2  mov [-r0],r6
0c0ec4  mov r12,0xd3ea
0c0ec8  cmp r12,#0x4
0c0eca  jmpr cc_NE,0x0c0ed0
0c0ecc  jb 0xfd4e.0x7,0x0c0eda
0c0ed0  LAB_0c0ed0: mov r6,0xd3ea
0c0ed4  cmp r6,#0x2
0c0ed6  jmpa cc_NE,0x0c14ca
0c0eda  LAB_0c0eda: jb 0xfd8a.0xb,0x0c0f0c
0c0ede  movb RL6,0xd40c
0c0ee2  jmpr cc_NE,0x0c0ef4
0c0ee4  movb 0xd529,0xff1c
0c0ee8  movb RL1,0x104
0c0eec  movb 0xd528,RL1
0c0ef0  mov 0xd524,0xff1c
0c0ef4  LAB_0c0ef4: movb RL6,0xd540
0c0ef8  jmpa cc_NE,0x0c1308
0c0efc  movb 0xd65d,0xff1c
0c0f00  movb RL1,0x103
0c0f04  movb 0xd65c,RL1
0c0f08  jmpa cc_UC,0x0c12f4
0c0f0c  LAB_0c0f0c: movb RL6,0x471
0c0f10  jmpr cc_EQ,0x0c0f40
0c0f12  movb RL1,0xd40c
0c0f16  jmpr cc_NE,0x0c0f28
0c0f18  movb 0xd529,0xff1c
0c0f1c  movb RL2,0x117
0c0f20  movb 0xd528,RL2
0c0f24  mov 0xd524,0xff1c
0c0f28  LAB_0c0f28: movb RL6,0xd540
0c0f2c  jmpa cc_NE,0x0c1308
0c0f30  movb 0xd65d,0xff1c
0c0f34  movb RL1,0x116
0c0f38  movb 0xd65c,RL1
0c0f3c  jmpa cc_UC,0x0c12f4
0c0f40  LAB_0c0f40: movb RL6,0xcb55
0c0f44  cmpb RL6,0x360
0c0f48  jmpr cc_ULE,0x0c0f54
0c0f4a  movb RL1,0xcb19
0c0f4e  cmpb RL1,0x3bf
0c0f52  jmpr cc_UGT,0x0c0f82
0c0f54  LAB_0c0f54: movb RL6,0xd40c
0c0f58  jmpr cc_NE,0x0c0f6a
0c0f5a  movb 0xd529,0xff1c
0c0f5e  movb RL1,0x110
0c0f62  movb 0xd528,RL1
0c0f66  mov 0xd524,0xff1c
0c0f6a  LAB_0c0f6a: movb RL6,0xd540
0c0f6e  jmpa cc_NE,0x0c10fa
0c0f72  movb 0xd65d,0xff1c
0c0f76  movb RL1,0x10f
0c0f7a  movb 0xd65c,RL1
0c0f7e  jmpa cc_UC,0x0c10f6
0c0f82  LAB_0c0f82: jb 0xfdbe.0x4,0x0c0f8a
0c0f86  jnb 0xfdbe.0x5,0x0c102e
0c0f8a  LAB_0c0f8a: movb RL6,0xcb55
0c0f8e  cmpb RL6,0x35f
0c0f92  jmpa cc_C,0x0c102e
0c0f96  movb RL1,0xcb19
0c0f9a  cmpb RL1,0x3c9
0c0f9e  jmpa cc_UGT,0x0c102e
0c0fa2  cmpb RL1,0x3cf
0c0fa6  jmpa cc_C,0x0c102e
0c0faa  movb RL2,0xd40c
0c0fae  jmpr cc_NE,0x0c0fec
0c0fb0  movb RL3,#0x1
0c0fb2  movb 0xd529,RL3
0c0fb6  jnb 0xfd4e.0xa,0x0c0fe4
0c0fba  mov r12,#0x9cd6
0c0fbe  movbz r13,0xcada
0c0fc2  calls 0x0a3fdc
0c0fc6  movbz r12,RL4
0c0fc8  mov r13,0xd524
0c0fcc  calls 0x0a4280
0c0fd0  mov r12,r4
0c0fd2  mov r13,#0xa0
0c0fd6  calls 0x0a4744
0c0fda  mov 0xd524,r4
0c0fde  mov 0xd51e,r4
0c0fe2  jmpr cc_UC,0x0c0fec
0c0fe4  LAB_0c0fe4: mov 0xd51e,0xff1c
0c0fe8  mov 0xd524,0xff1c
0c0fec  LAB_0c0fec: movb RL6,0xd540
0c0ff0  jmpa cc_NE,0x0c10fa
0c0ff4  movb RL1,#0x1
0c0ff6  movb 0xd65d,RL1
0c0ffa  jb 0xfd4e.0xa,0x0c1002
0c0ffe  jmpa cc_UC,0x0c10f2
0c1002  LAB_0c1002: mov r12,#0x9cd6
0c1006  movbz r13,0xcada
0c100a  calls 0x0a3fdc
0c100e  movbz r13,RL4
0c1010  mov r12,0xd658
0c1014  calls 0x0a4e3a
0c1018  mov r12,r4
0c101a  mov r13,#0xff60
0c101e  calls 0x0a4744
0c1022  mov 0xd658,r4
0c1026  mov 0xd652,r4
0c102a  jmpa cc_UC,0x0c10fa
0c102e  LAB_0c102e: jnb 0xfdc4.0xc,0x0c10d2
0c1032  mov r6,0xe742
0c1036  cmp r6,0x6f4
0c103a  jmpa cc_ULE,0x0c10d2
0c103e  jnb 0xfdbe.0x2,0x0c1060
0c1042  movb RL1,0xd40c
0c1046  jmpr cc_NE,0x0c1050
0c1048  mov r12,0xd520
0c104c  mov 0xd51e,r12
0c1050  LAB_0c1050: movb RL6,0xd540
0c1054  jmpr cc_NE,0x0c10b4
0c1056  mov r12,0xd654
0c105a  mov 0xd652,r12
0c105e  jmpr cc_UC,0x0c10b4
0c1060  LAB_0c1060: jb 0xfd50.0xc,0x0c10a0
0c1064  mov r12,#0x9cde
0c1068  mov r13,0xe15a
0c106c  mov r14,0xd402
0c1070  calls 0x0a3a34
0c1074  movb RL6,RL4
0c1076  movb RL1,0xd40c
0c107a  jmpr cc_NE,0x0c108a
0c107c  mov r12,0xd522
0c1080  movbz r13,RL6
0c1082  calls 0x0a4970
0c1086  mov 0xd51e,r4
0c108a  LAB_0c108a: movb RL1,0xd540
0c108e  jmpr cc_NE,0x0c10b4
0c1090  mov r12,0xd656
0c1094  movbz r13,RL6
0c1096  calls 0x0a4970
0c109a  mov 0xd652,r4
0c109e  jmpr cc_UC,0x0c10b4
0c10a0  LAB_0c10a0: movb RL6,0xd40c
0c10a4  jmpr cc_NE,0x0c10aa
0c10a6  mov 0xd51e,0xff1c
0c10aa  LAB_0c10aa: movb RL6,0xd540
0c10ae  jmpr cc_NE,0x0c10b4
0c10b0  mov 0xd652,0xff1c
0c10b4  LAB_0c10b4: movb RL6,0xd40c
0c10b8  jmpr cc_NE,0x0c10c4
0c10ba  movb RL1,#0x1
0c10bc  movb 0xd529,RL1
0c10c0  mov 0xd524,0xff1c
0c10c4  LAB_0c10c4: movb RL6,0xd540
0c10c8  jmpr cc_NE,0x0c10fa
0c10ca  movb RL1,#0x1
0c10cc  movb 0xd65d,RL1
0c10d0  jmpr cc_UC,0x0c10f6
0c10d2  LAB_0c10d2: movb RL6,0xd40c
0c10d6  jmpr cc_NE,0x0c10e6
0c10d8  movb RL1,#0x1
0c10da  movb 0xd529,RL1
0c10de  mov 0xd51e,0xff1c
0c10e2  mov 0xd524,0xff1c
0c10e6  LAB_0c10e6: movb RL6,0xd540
0c10ea  jmpr cc_NE,0x0c10fa
0c10ec  movb RL1,#0x1
0c10ee  movb 0xd65d,RL1
0c10f2  LAB_0c10f2: mov 0xd652,0xff1c
0c10f6  LAB_0c10f6: mov 0xd658,0xff1c
0c10fa  LAB_0c10fa: movb RL6,0xd40c
0c10fe  jmpa cc_NE,0x0c11dc
0c1102  movb RL1,0xd4f2
0c1106  jmpa cc_EQ,0x0c11d8
0c110a  movb RL2,0xd530
0c110e  cmpb RL2,0x139
0c1112  jmpa cc_NC,0x0c11dc
0c1116  movb RL3,0xd52f
0c111a  jmpr cc_NE,0x0c1150
0c111c  movbz r4,RL2
0c111e  mov r12,#0x3
0c1120  mov 0xfe0e,r4
0c1124  divu r12
0c1126  mov r4,0xfe0c
0c112a  movb RL6,RL4
0c112c  movb RL5,#0x1
0c112e  movb 0xd52f,RL5
0c1132  mov r12,#0x9cce
0c1136  movbz r13,0xcada
0c113a  calls 0x0a3fdc
0c113e  movbz r12,RL4
0c1140  movbz r6,RL6
0c1142  movb RL1,[r6+#0x17c]
0c1146  movbz r13,RL1
0c1148  calls 0x0a4ae0
0c114c  movb 0xd52e,RL4
0c1150  LAB_0c1150: movb RL6,0xd52e
0c1154  cmpb RL6,#0x0
0c1156  jmpr cc_ULE,0x0c115c
0c1158  addb 0xd52e,0xff1e
0c115c  LAB_0c115c: movb RL6,0xd52e
0c1160  jmpr cc_NE,0x0c11be
0c1162  movb 0xd52f,0xff1c
0c1166  movb RL1,0xd531
0c116a  jmpr cc_NE,0x0c1180
0c116c  movb RL2,#0x1
0c116e  movb 0xd531,RL2
0c1172  mov r12,#0xa0
0c1176  mov 0xd526,r12
0c117a  movb 0xd533,RL2
0c117e  jmpr cc_UC,0x0c11be
0c1180  LAB_0c1180: movb 0xd531,0xff1c
0c1184  movb RL6,0xcb55
0c1188  cmpb RL6,0x360
0c118c  jmpr cc_ULE,0x0c1198
0c118e  movb RL1,0xcb19
0c1192  cmpb RL1,0x3bf
0c1196  jmpr cc_UGT,0x0c11a6
0c1198  LAB_0c1198: movb RL6,0x110
0c119c  movb 0xd532,RL6
0c11a0  movb 0xd533,0xff1c
0c11a4  jmpr cc_UC,0x0c11b0
0c11a6  LAB_0c11a6: mov 0xd526,0xff1c
0c11aa  movb RL6,#0x1
0c11ac  movb 0xd533,RL6
0c11b0  LAB_0c11b0: movb RL6,0xd530
0c11b4  cmpb RL6,#0xff
0c11b8  jmpr cc_NC,0x0c11be
0c11ba  subb 0xd530,0xff1e
0c11be  LAB_0c11be: movb RL6,0xd533
0c11c2  movb 0xd529,RL6
0c11c6  mov r12,0xd526
0c11ca  mov 0xd51e,r12
0c11ce  movb RL1,0xd532
0c11d2  movb 0xd528,RL1
0c11d6  jmpr cc_UC,0x0c11dc
0c11d8  LAB_0c11d8: movb 0xd530,0xff1c
0c11dc  LAB_0c11dc: movb RL6,0xd540
0c11e0  jmpa cc_NE,0x0c12be
0c11e4  movb RL1,0xd626
0c11e8  jmpa cc_EQ,0x0c12ba
0c11ec  movb RL2,0xd664
0c11f0  cmpb RL2,0x139
0c11f4  jmpa cc_NC,0x0c12be
0c11f8  movb RL3,0xd663
0c11fc  jmpr cc_NE,0x0c1232
0c11fe  movbz r4,RL2
0c1200  mov r12,#0x3
0c1202  mov 0xfe0e,r4
0c1206  divu r12
0c1208  mov r4,0xfe0c
0c120c  movb RL6,RL4
0c120e  movb RL5,#0x1
0c1210  movb 0xd663,RL5
0c1214  mov r12,#0x9cce
0c1218  movbz r13,0xcada
0c121c  calls 0x0a3fdc
0c1220  movbz r12,RL4
0c1222  movbz r6,RL6
0c1224  movb RL1,[r6+#0x17c]
0c1228  movbz r13,RL1
0c122a  calls 0x0a4ae0
0c122e  movb 0xd662,RL4
0c1232  LAB_0c1232: movb RL6,0xd662
0c1236  cmpb RL6,#0x0
0c1238  jmpr cc_ULE,0x0c123e
0c123a  addb 0xd662,0xff1e
0c123e  LAB_0c123e: movb RL6,0xd662
0c1242  jmpr cc_NE,0x0c12a0
0c1244  movb 0xd663,0xff1c
0c1248  movb RL1,0xd665
0c124c  jmpr cc_NE,0x0c1262
0c124e  movb RL2,#0x1
0c1250  movb 0xd665,RL2
0c1254  mov r12,#0xff60
0c1258  mov 0xd65a,r12
0c125c  movb 0xd667,RL2
0c1260  jmpr cc_UC,0x0c12a0
0c1262  LAB_0c1262: movb 0xd665,0xff1c
0c1266  movb RL6,0xcb55
0c126a  cmpb RL6,0x360
0c126e  jmpr cc_ULE,0x0c127a
0c1270  movb RL1,0xcb19
0c1274  cmpb RL1,0x3bf
0c1278  jmpr cc_UGT,0x0c1288
0c127a  LAB_0c127a: movb RL6,0x10f
0c127e  movb 0xd666,RL6
0c1282  movb 0xd667,0xff1c
0c1286  jmpr cc_UC,0x0c1292
0c1288  LAB_0c1288: mov 0xd65a,0xff1c
0c128c  movb RL6,#0x1
0c128e  movb 0xd667,RL6
0c1292  LAB_0c1292: movb RL6,0xd664
0c1296  cmpb RL6,#0xff
0c129a  jmpr cc_NC,0x0c12a0
0c129c  subb 0xd664,0xff1e
0c12a0  LAB_0c12a0: movb RL6,0xd667
0c12a4  movb 0xd65d,RL6
0c12a8  mov r12,0xd65a
0c12ac  mov 0xd652,r12
0c12b0  movb RL1,0xd666
0c12b4  movb 0xd65c,RL1
0c12b8  jmpr cc_UC,0x0c12be
0c12ba  LAB_0c12ba: movb 0xd664,0xff1c
0c12be  LAB_0c12be: jnb 0xfd4a.0x3,0x0c1308
0c12c2  movbz r6,0x98db
0c12c6  and r6,0xfdbe
0c12ca  jmpr cc_EQ,0x0c12fa
0c12cc  movb RL6,0xd40c
0c12d0  jmpr cc_NE,0x0c12e2
0c12d2  movb 0xd529,0xff1c
0c12d6  movb RL1,0xc8fe
0c12da  movb 0xd528,RL1
0c12de  mov 0xd524,0xff1c
0c12e2  LAB_0c12e2: movb RL6,0xd540
0c12e6  jmpr cc_NE,0x0c1308
0c12e8  movb 0xd65d,0xff1c
0c12ec  movb RL1,0xc8ff
0c12f0  movb 0xd65c,RL1
0c12f4  LAB_0c12f4: mov 0xd658,0xff1c
0c12f8  jmpr cc_UC,0x0c1308
0c12fa  LAB_0c12fa: movb 0xd0cd,0xff1c
0c12fe  movb RL6,#0x3
0c1300  movb 0xd0ce,RL6
0c1304  calls 0x0ae094
0c1308  LAB_0c1308: movb RL6,0x4a6
0c130c  jmpr cc_EQ,0x0c132e
0c130e  mov r12,0xd402
0c1312  mov r13,0xd680
0c1316  calls 0x0a4e66
0c131a  mov r13,r4
0c131c  mov r12,#0xf44
0c1320  mov r14,0xd67c
0c1324  calls 0x0a45be
0c1328  mov 0xd67e,r4
0c132c  jmpr cc_UC,0x0c134c
0c132e  LAB_0c132e: mov r12,0xd402
0c1332  mov r13,0xd682
0c1336  calls 0x0a4e66
0c133a  mov r13,r4
0c133c  mov r12,#0x7a2
0c1340  mov r14,0xd67c
0c1344  calls 0x0a45be
0c1348  mov 0xd67e,r4
0c134c  LAB_0c134c: movb RL6,0xd40c
0c1350  jmpa cc_NE,0x0c140a
0c1354  movb RL1,0xd4f2
0c1358  jmpa cc_NE,0x0c1402
0c135c  jnb 0xfd8a.0xb,0x0c1402
0c1360  movb RL2,0x46f
0c1364  jmpa cc_NE,0x0c1402
0c1368  jb 0xfd50.0x4,0x0c1402
0c136c  mov r12,#0x6d0
0c1370  mov r13,#0x1d
0c1374  mov r14,0xe15a
0c1378  calls 0x0a3420
0c137c  mov r12,#0x6e2
0c1380  mov r13,#0x1d
0c1384  mov r14,0xd67e
0c1388  add r14,#0x8000
0c138c  calls 0x0a3458
0c1390  mov r12,#0x9cea
0c1394  movbz r13,0xcb55
0c1398  calls 0x0a349a
0c139c  movbz r6,RL4
0c139e  mov r12,#0x9cf2
0c13a2  movbz r13,0xcb19
0c13a6  calls 0x0a349a
0c13aa  movbz r12,RL4
0c13ac  mulu r6,r12
0c13ae  mov r6,0xfe0e
0c13b2  mov r12,#0xbd0
0c13b6  mov r13,#0x1d
0c13ba  calls 0x0a3372
0c13be  movbz r12,RL4
0c13c0  shl r12,#0x8
0c13c2  mov r14,0xd67c
0c13c6  mulu r12,r14
0c13c8  mov r13,0xfe0c
0c13cc  mov r12,0xfe0e
0c13d0  mov r14,#0x3d11
0c13d4  calls 0x0a4528
0c13d8  mov r12,r4
0c13da  mov r13,r6
0c13dc  calls 0x0a4b74
0c13e0  mov 0xd52a,r4
0c13e4  mov r12,r4
0c13e6  movbz r13,0x189
0c13ea  shl r13,#0x8
0c13ec  mov r14,#0xb
0c13ee  calls 0x0a4b52
0c13f2  mov r12,r4
0c13f4  mov r13,0x524
0c13f8  calls 0x0a42e6
0c13fc  mov 0xd52c,r4
0c1400  jmpr cc_UC,0x0c140a
0c1402  LAB_0c1402: mov 0xd52a,0xff1e
0c1406  mov 0xd52c,0xff1e
0c140a  LAB_0c140a: movb RL6,0xd540
0c140e  jmpa cc_NE,0x0c14ee
0c1412  movb RL1,0xd626
0c1416  jmpa cc_NE,0x0c14c0
0c141a  jnb 0xfd8a.0xb,0x0c14c0
0c141e  movb RL2,0x46f
0c1422  jmpa cc_NE,0x0c14c0
0c1426  jb 0xfd50.0x4,0x0c14c0
0c142a  mov r12,#0x6d0
0c142e  mov r13,#0x1d
0c1432  mov r14,0xe15a
0c1436  calls 0x0a3420
0c143a  mov r12,#0x6e2
0c143e  mov r13,#0x1d
0c1442  mov r14,0xd67e
0c1446  add r14,#0x8000
0c144a  calls 0x0a3458
0c144e  mov r12,#0x9cea
0c1452  movbz r13,0xcb55
0c1456  calls 0x0a349a
0c145a  movbz r6,RL4
0c145c  mov r12,#0x9cfa
0c1460  movbz r13,0xcb19
0c1464  calls 0x0a349a
0c1468  movbz r12,RL4
0c146a  mulu r6,r12
0c146c  mov r6,0xfe0e
0c1470  mov r12,#0xb70
0c1474  mov r13,#0x1d
0c1478  calls 0x0a3372
0c147c  movbz r12,RL4
0c147e  shl r12,#0x8
0c1480  mov r14,0xd67c
0c1484  mulu r12,r14
0c1486  mov r13,0xfe0c
0c148a  mov r12,0xfe0e
0c148e  mov r14,#0x3d11
0c1492  calls 0x0a4528
0c1496  mov r12,r4
0c1498  mov r13,r6
0c149a  calls 0x0a4b74
0c149e  mov 0xd660,r4
0c14a2  mov r12,r4
0c14a4  movbz r13,0x188
0c14a8  shl r13,#0x8
0c14aa  mov r14,#0xb
0c14ac  calls 0x0a4b52
0c14b0  mov r12,r4
0c14b2  mov r13,0x522
0c14b6  calls 0x0a42e6
0c14ba  mov 0xd65e,r4
0c14be  jmpr cc_UC,0x0c14ee
0c14c0  LAB_0c14c0: mov 0xd65e,0xff1e
0c14c4  mov 0xd660,0xff1e
0c14c8  jmpr cc_UC,0x0c14ee
0c14ca  LAB_0c14ca: calls 0x0c1524
0c14ce  movb RL6,0xd40c
0c14d2  jmpr cc_NE,0x0c14de
0c14d4  movb RL1,0x479
0c14d8  jmpr cc_EQ,0x0c14de
0c14da  movb 0xd530,0xff1c
0c14de  LAB_0c14de: movb RL6,0xd540
0c14e2  jmpr cc_NE,0x0c14ee
0c14e4  movb RL1,0x479
0c14e8  jmpr cc_EQ,0x0c14ee
0c14ea  movb 0xd664,0xff1c
0c14ee  LAB_0c14ee: mov r6,0xd3ea
0c14f2  mov 0xd684,r6
0c14f6  mov r12,0xd680
0c14fa  mov 0xd682,r12
0c14fe  mov r13,0xd402
0c1502  mov 0xd680,r13
0c1506  mov r6,[r0+]
0c1508  rets
*/
