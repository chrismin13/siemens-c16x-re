// tq_loadchange_damping @ 0d94aa  (996 bytes)

/* 10 ms (task 0x12): 3-zone tip-in/tip-out ramp state machine (0xD3DC: 0=steady, 1=tip-in,
   2=tip-out; zone 0xD3DE 1..3) calling 0d988e; converts 0xD3D4->ind 0xD3D2; computes damping air
   reserve 0xD3D6 capped by 0xFE382 */

void tq_loadchange_damping(void)

{
  short sVar1;
  undefined2 uVar2;
  short sVar3;
  undefined1 uVar4;
  char cVar5;
  ushort uVar6;
  short sVar7;
  undefined2 uVar8;
  
  sVar7 = v_tq_damp_dir;
  if (sVar7 == 0) {
    uVar6 = v_tq_flags_b;
    v_tq_flags_b = uVar6 & 0xfdff;
    sVar7 = v_tq_target_net;
    sVar1 = v_tq_damped_net;
    if (sVar7 != sVar1) {
      if (c_tq_damp_bypass == '\0') {
        uVar8 = v_tq_target_net;
        uVar2 = v_tq_damped_net;
        uVar6 = lib_absdiff_s16(uVar8,uVar2);
        sVar7 = v_tq_target_net;
        sVar1 = v_tq_damped_net;
        sVar3 = v_tq_damped_net;
        if (sVar7 == sVar3 || sVar7 - sVar3 < 0 != SBORROW2(sVar7,sVar1)) {
          if (c_tq_damp_deadband < uVar6) {
            uVar6 = v_tq_flags_b;
            v_tq_flags_b = uVar6 | 0x200;
            uVar6 = v_sys_cfg_flags;
            if ((uVar6 & 8) == 0) {
              uVar4 = v_gear_mt;
              lib_axis_idx_a_u8(0xfbe,0x3d,uVar4);
            }
            else {
              uVar4 = v_gear_at;
              lib_axis_idx_a_u8(0xfa3,0x3d,uVar4);
            }
            uVar6 = v_sys_cfg_flags;
            if ((uVar6 & 8) == 0) {
              sVar7 = lib_split1d_step_u16((short)&DAT_0f1ed2,0x3d);
            }
            else {
              sVar7 = lib_split1d_step_u16(0x1ec2,0x3d);
            }
            sVar1 = v_tq_damped_net;
            sVar3 = v_tq_damped_net;
            if (sVar7 == sVar3 || sVar7 - sVar3 < 0 != SBORROW2(sVar7,sVar1)) {
              uVar6 = v_sys_cfg_flags;
              if ((uVar6 & 8) == 0) {
                sVar7 = lib_split1d_step_u16((short)&DAT_0f1ef2,0x3d);
              }
              else {
                sVar7 = lib_split1d_step_u16((short)&DAT_0f1ee2,0x3d);
              }
              sVar1 = v_tq_damped_net;
              sVar3 = v_tq_damped_net;
              if (sVar7 == sVar3 || sVar7 - sVar3 < 0 != SBORROW2(sVar7,sVar1)) {
                v_tq_damp_zone = 3;
              }
              else {
                v_tq_damp_zone = 2;
              }
            }
            else {
              v_tq_damp_zone = 1;
            }
            v_tq_damp_dir = 2;
            tq_loadchange_step();
            sVar3 = v_tq_damped_net;
            sVar7 = v_tq_target_net;
            sVar1 = v_tq_target_net;
            if (sVar3 == sVar1 || sVar3 - sVar1 < 0 != SBORROW2(sVar3,sVar7)) {
              uVar8 = v_tq_target_net;
              v_tq_damped_net = uVar8;
              uVar8 = v_tq_target_net;
              v_tq_damp_anchor = uVar8;
              uVar6 = v_tq_flags_b;
              v_tq_flags_b = uVar6 & 0xfbff;
              v_tq_damp_dir = 0;
            }
          }
          else {
            uVar8 = v_tq_target_net;
            v_tq_damped_net = uVar8;
            uVar8 = v_tq_target_net;
            v_tq_damp_anchor = uVar8;
          }
        }
        else if (c_tq_damp_deadband < uVar6) {
          uVar6 = v_tq_flags_b;
          v_tq_flags_b = uVar6 | 0x200;
          sVar7 = v_tq_damped_net;
          if (sVar7 < c_tq_damp_tipin_z12) {
            v_tq_damp_zone = 1;
          }
          else {
            sVar7 = v_tq_damped_net;
            if (sVar7 < c_tq_damp_tipin_z23) {
              v_tq_damp_zone = 2;
            }
            else {
              v_tq_damp_zone = 3;
            }
          }
          v_tq_damp_dir = 1;
          tq_loadchange_step();
          sVar3 = v_tq_damped_net;
          sVar7 = v_tq_target_net;
          sVar1 = v_tq_target_net;
          if (sVar3 - sVar1 < 0 == SBORROW2(sVar3,sVar7)) {
            uVar8 = v_tq_target_net;
            v_tq_damped_net = uVar8;
            uVar8 = v_tq_target_net;
            v_tq_damp_anchor = uVar8;
            uVar6 = v_tq_flags_b;
            v_tq_flags_b = uVar6 & 0xfbff;
            v_tq_damp_dir = 0;
          }
        }
        else {
          uVar8 = v_tq_target_net;
          v_tq_damped_net = uVar8;
          uVar8 = v_tq_target_net;
          v_tq_damp_anchor = uVar8;
        }
      }
      else {
        uVar8 = v_tq_target_net;
        v_tq_damped_net = uVar8;
        uVar8 = v_tq_target_net;
        v_tq_damp_anchor = uVar8;
        uVar6 = v_tq_flags_b;
        v_tq_flags_b = uVar6 & 0xfbff;
        v_tq_damp_dir = 0;
      }
    }
  }
  else if (sVar7 == 1) {
    sVar7 = v_tq_target_net;
    sVar1 = v_tq_damped_net;
    sVar3 = v_tq_damped_net;
    if (sVar7 - sVar3 < 0 == SBORROW2(sVar7,sVar1)) {
      tq_loadchange_step();
      sVar3 = v_tq_damped_net;
      sVar7 = v_tq_target_net;
      sVar1 = v_tq_target_net;
      if ((sVar3 - sVar1 < 0 == SBORROW2(sVar3,sVar7)) ||
         (((uVar6 = v_eng_state_flags, (uVar6 & 0x400) != 0 && (sVar7 = v_tq_damp_zone, sVar7 == 1))
          && (cVar5 = v_rpm_accel_s8, cVar5 < c_tq_damp_z1_idle_grad)))) {
        uVar8 = v_tq_target_net;
        v_tq_damped_net = uVar8;
        uVar8 = v_tq_target_net;
        v_tq_damp_anchor = uVar8;
        uVar6 = v_tq_flags_b;
        v_tq_flags_b = uVar6 & 0xfbff;
        v_tq_damp_dir = 0;
      }
    }
    else {
      uVar8 = v_tq_damped_net;
      v_tq_damp_anchor = uVar8;
      v_tq_damp_dir = 2;
      uVar6 = v_sys_cfg_flags;
      if ((uVar6 & 8) == 0) {
        uVar4 = v_gear_mt;
        lib_axis_idx_a_u8(0xfbe,0x3d,uVar4);
      }
      else {
        uVar4 = v_gear_at;
        lib_axis_idx_a_u8(0xfa3,0x3d,uVar4);
      }
      uVar6 = v_sys_cfg_flags;
      if ((uVar6 & 8) == 0) {
        sVar7 = lib_split1d_step_u16((short)&DAT_0f1ed2,0x3d);
      }
      else {
        sVar7 = lib_split1d_step_u16(0x1ec2,0x3d);
      }
      sVar1 = v_tq_damped_net;
      sVar3 = v_tq_damped_net;
      if (sVar7 == sVar3 || sVar7 - sVar3 < 0 != SBORROW2(sVar7,sVar1)) {
        uVar6 = v_sys_cfg_flags;
        if ((uVar6 & 8) == 0) {
          sVar7 = lib_split1d_step_u16((short)&DAT_0f1ef2,0x3d);
        }
        else {
          sVar7 = lib_split1d_step_u16((short)&DAT_0f1ee2,0x3d);
        }
        sVar1 = v_tq_damped_net;
        sVar3 = v_tq_damped_net;
        if (sVar7 == sVar3 || sVar7 - sVar3 < 0 != SBORROW2(sVar7,sVar1)) {
          v_tq_damp_zone = 3;
        }
        else {
          v_tq_damp_zone = 2;
        }
      }
      else {
        v_tq_damp_zone = 1;
      }
      tq_loadchange_step();
      sVar3 = v_tq_damped_net;
      sVar7 = v_tq_target_net;
      sVar1 = v_tq_target_net;
      if (sVar3 == sVar1 || sVar3 - sVar1 < 0 != SBORROW2(sVar3,sVar7)) {
        uVar8 = v_tq_target_net;
        v_tq_damped_net = uVar8;
        uVar8 = v_tq_target_net;
        v_tq_damp_anchor = uVar8;
        uVar6 = v_tq_flags_b;
        v_tq_flags_b = uVar6 & 0xfbff;
        v_tq_damp_dir = 0;
      }
    }
  }
  else if (sVar7 == 2) {
    sVar7 = v_tq_target_net;
    sVar1 = v_tq_damped_net;
    sVar3 = v_tq_damped_net;
    if (sVar7 == sVar3 || sVar7 - sVar3 < 0 != SBORROW2(sVar7,sVar1)) {
      tq_loadchange_step();
      sVar3 = v_tq_damped_net;
      sVar7 = v_tq_target_net;
      sVar1 = v_tq_target_net;
      if (sVar3 == sVar1 || sVar3 - sVar1 < 0 != SBORROW2(sVar3,sVar7)) {
        uVar8 = v_tq_target_net;
        v_tq_damped_net = uVar8;
        uVar8 = v_tq_target_net;
        v_tq_damp_anchor = uVar8;
        uVar6 = v_tq_flags_b;
        v_tq_flags_b = uVar6 & 0xfbff;
        v_tq_damp_dir = 0;
      }
    }
    else {
      uVar8 = v_tq_damped_net;
      v_tq_damp_anchor = uVar8;
      v_tq_damp_dir = 1;
      sVar7 = v_tq_damped_net;
      if (sVar7 < c_tq_damp_tipin_z12) {
        v_tq_damp_zone = 1;
      }
      else {
        sVar7 = v_tq_damped_net;
        if (sVar7 < c_tq_damp_tipin_z23) {
          v_tq_damp_zone = 2;
        }
        else {
          v_tq_damp_zone = 3;
        }
      }
      tq_loadchange_step();
      sVar3 = v_tq_damped_net;
      sVar7 = v_tq_target_net;
      sVar1 = v_tq_target_net;
      if (sVar3 - sVar1 < 0 == SBORROW2(sVar3,sVar7)) {
        uVar8 = v_tq_target_net;
        v_tq_damped_net = uVar8;
        uVar8 = v_tq_target_net;
        v_tq_damp_anchor = uVar8;
        uVar6 = v_tq_flags_b;
        v_tq_flags_b = uVar6 & 0xfbff;
        v_tq_damp_dir = 0;
      }
    }
  }
  else {
    uVar8 = v_tq_target_net;
    v_tq_damped_net = uVar8;
    uVar8 = v_tq_target_net;
    v_tq_damp_anchor = uVar8;
    uVar6 = v_tq_flags_b;
    v_tq_flags_b = uVar6 & 0xfbff;
    v_tq_damp_dir = 0;
  }
  sVar7 = v_tq_loss;
  if (sVar7 < 0) {
    sVar7 = v_tq_loss;
    sVar7 = -sVar7;
  }
  else {
    sVar7 = v_tq_loss;
  }
  uVar8 = v_tq_damped_net;
  sVar7 = lib_add_u16_s16_sat_s16(sVar7,uVar8);
  if (sVar7 < 1) {
    sVar7 = 0;
  }
  v_tq_damped_ind = sVar7;
  uVar6 = v_tq_flags_b;
  if ((uVar6 & 0x200) != 0) {
    uVar4 = v_rpm_u8;
    lib_axis_set_a_u8(0x818,0x3d,uVar4);
    uVar8 = lib_split1d_u16(0x2382,0x3f);
    DAT_00e4e6 = uVar8;
    uVar8 = v_tq_target_net;
    uVar2 = v_tq_damped_net;
    sVar7 = lib_sub_sat_s16(uVar8,uVar2);
    if (sVar7 < 1) {
      sVar7 = 0;
    }
    sVar1 = DAT_00e4e6;
    sVar3 = DAT_00e4e6;
    if (sVar7 - sVar3 < 0 == SBORROW2(sVar7,sVar1)) {
      sVar7 = DAT_00e4e6;
    }
    v_tq_damp_res = sVar7;
  }
  return;
}


/* ---- disassembly ----
0d94aa  mov [-r0],r9
0d94ac  mov [-r0],r8
0d94ae  mov r4,0xd3dc
0d94b2  cmp r4,#0x0
0d94b4  jmpr cc_EQ,0x0d94c6
0d94b6  cmp r4,#0x1
0d94b8  jmpa cc_EQ,0x0d965e
0d94bc  cmp r4,#0x2
0d94be  jmpa cc_EQ,0x0d9764
0d94c2  jmpa cc_UC,0x0d97f2
0d94c6  LAB_0d94c6: bclr 0xfd82.0x9
0d94c8  mov r4,0xd3b2
0d94cc  cmp r4,0xd3d4
0d94d0  jmpa cc_EQ,0x0d9808
0d94d4  movb RL4,0x22cd
0d94d8  cmpb RL4,#0x0
0d94da  jmpa cc_NE,0x0d9644
0d94de  mov r12,0xd3b2
0d94e2  mov r13,0xd3d4
0d94e6  calls 0x09905a
0d94ea  mov r9,r4
0d94ec  mov r4,0xd3b2
0d94f0  cmp r4,0xd3d4
0d94f4  jmpr cc_SLE,0x0d956e
0d94f6  mov r5,0x20c6
0d94fa  cmp r9,r5
0d94fc  jmpr cc_ULE,0x0d955a
0d94fe  bset 0xfd82.0x9
0d9500  mov r2,0xd3d4
0d9504  cmp r2,0x20c8
0d9508  jmpr cc_SGE,0x0d9512
0d950a  mov r3,#0x1
0d950c  mov 0xd3de,r3
0d9510  jmpr cc_UC,0x0d952a
0d9512  LAB_0d9512: mov r4,0xd3d4
0d9516  cmp r4,0x20ca
0d951a  jmpr cc_SGE,0x0d9524
0d951c  mov r5,#0x2
0d951e  mov 0xd3de,r5
0d9522  jmpr cc_UC,0x0d952a
0d9524  LAB_0d9524: mov r4,#0x3
0d9526  mov 0xd3de,r4
0d952a  LAB_0d952a: mov r4,#0x1
0d952c  mov 0xd3dc,r4
0d9530  calls 0x0d988e
0d9534  mov r4,0xd3d4
0d9538  cmp r4,0xd3b2
0d953c  jmpa cc_SLT,0x0d9808
0d9540  mov r5,0xd3b2
0d9544  mov 0xd3d4,r5
0d9548  mov r4,0xd3b2
0d954c  mov 0xd3da,r4
0d9550  bclr 0xfd82.0xa
0d9552  mov 0xd3dc,0xff1c
0d9556  jmpa cc_UC,0x0d9808
0d955a  LAB_0d955a: mov r4,0xd3b2
0d955e  mov 0xd3d4,r4
0d9562  mov r5,0xd3b2
0d9566  mov 0xd3da,r5
0d956a  jmpa cc_UC,0x0d9808
0d956e  LAB_0d956e: mov r4,0x20c6
0d9572  cmp r9,r4
0d9574  jmpr cc_ULE,0x0d9630
0d9576  bset 0xfd82.0x9
0d9578  jnb 0xfdf4.0x3,0x0d958e
0d957c  mov r12,#0xfa3
0d9580  mov r13,#0x3d
0d9584  movbz r14,0xe063
0d9588  calls 0x097756
0d958c  jmpr cc_UC,0x0d959e
0d958e  LAB_0d958e: mov r12,#0xfbe
0d9592  mov r13,#0x3d
0d9596  movbz r14,0xe062
0d959a  calls 0x097756
0d959e  LAB_0d959e: jnb 0xfdf4.0x3,0x0d95b2
0d95a2  jmpr cc_UC,0x0d95a4
0d95a4  LAB_0d95a4: mov r12,#0x1ec2
0d95a8  mov r13,#0x3d
0d95ac  calls 0x097748
0d95b0  jmpr cc_UC,0x0d95be
0d95b2  LAB_0d95b2: mov r12,#0x1ed2
0d95b6  mov r13,#0x3d
0d95ba  calls 0x097748
0d95be  LAB_0d95be: cmp r4,0xd3d4
0d95c2  jmpr cc_SLE,0x0d95cc
0d95c4  mov r4,#0x1
0d95c6  mov 0xd3de,r4
0d95ca  jmpr cc_UC,0x0d9600
0d95cc  LAB_0d95cc: jnb 0xfdf4.0x3,0x0d95e0
0d95d0  jmpr cc_UC,0x0d95d2
0d95d2  LAB_0d95d2: mov r12,#0x1ee2
0d95d6  mov r13,#0x3d
0d95da  calls 0x097748
0d95de  jmpr cc_UC,0x0d95ec
0d95e0  LAB_0d95e0: mov r12,#0x1ef2
0d95e4  mov r13,#0x3d
0d95e8  calls 0x097748
0d95ec  LAB_0d95ec: cmp r4,0xd3d4
0d95f0  jmpr cc_SLE,0x0d95fa
0d95f2  mov r4,#0x2
0d95f4  mov 0xd3de,r4
0d95f8  jmpr cc_UC,0x0d9600
0d95fa  LAB_0d95fa: mov r4,#0x3
0d95fc  mov 0xd3de,r4
0d9600  LAB_0d9600: mov r4,#0x2
0d9602  mov 0xd3dc,r4
0d9606  calls 0x0d988e
0d960a  mov r4,0xd3d4
0d960e  cmp r4,0xd3b2
0d9612  jmpa cc_SGT,0x0d9808
0d9616  mov r5,0xd3b2
0d961a  mov 0xd3d4,r5
0d961e  mov r4,0xd3b2
0d9622  mov 0xd3da,r4
0d9626  bclr 0xfd82.0xa
0d9628  mov 0xd3dc,0xff1c
0d962c  jmpa cc_UC,0x0d9808
0d9630  LAB_0d9630: mov r4,0xd3b2
0d9634  mov 0xd3d4,r4
0d9638  mov r5,0xd3b2
0d963c  mov 0xd3da,r5
0d9640  jmpa cc_UC,0x0d9808
0d9644  LAB_0d9644: mov r4,0xd3b2
0d9648  mov 0xd3d4,r4
0d964c  mov r5,0xd3b2
0d9650  mov 0xd3da,r5
0d9654  bclr 0xfd82.0xa
0d9656  mov 0xd3dc,0xff1c
0d965a  jmpa cc_UC,0x0d9808
0d965e  LAB_0d965e: mov r4,0xd3b2
0d9662  cmp r4,0xd3d4
0d9666  jmpr cc_SGE,0x0d9728
0d9668  mov r5,0xd3d4
0d966c  mov 0xd3da,r5
0d9670  mov r2,#0x2
0d9672  mov 0xd3dc,r2
0d9676  jnb 0xfdf4.0x3,0x0d968c
0d967a  mov r12,#0xfa3
0d967e  mov r13,#0x3d
0d9682  movbz r14,0xe063
0d9686  calls 0x097756
0d968a  jmpr cc_UC,0x0d969c
0d968c  LAB_0d968c: mov r12,#0xfbe
0d9690  mov r13,#0x3d
0d9694  movbz r14,0xe062
0d9698  calls 0x097756
0d969c  LAB_0d969c: jnb 0xfdf4.0x3,0x0d96b0
0d96a0  jmpr cc_UC,0x0d96a2
0d96a2  LAB_0d96a2: mov r12,#0x1ec2
0d96a6  mov r13,#0x3d
0d96aa  calls 0x097748
0d96ae  jmpr cc_UC,0x0d96bc
0d96b0  LAB_0d96b0: mov r12,#0x1ed2
0d96b4  mov r13,#0x3d
0d96b8  calls 0x097748
0d96bc  LAB_0d96bc: cmp r4,0xd3d4
0d96c0  jmpr cc_SLE,0x0d96ca
0d96c2  mov r4,#0x1
0d96c4  mov 0xd3de,r4
0d96c8  jmpr cc_UC,0x0d96fe
0d96ca  LAB_0d96ca: jnb 0xfdf4.0x3,0x0d96de
0d96ce  jmpr cc_UC,0x0d96d0
0d96d0  LAB_0d96d0: mov r12,#0x1ee2
0d96d4  mov r13,#0x3d
0d96d8  calls 0x097748
0d96dc  jmpr cc_UC,0x0d96ea
0d96de  LAB_0d96de: mov r12,#0x1ef2
0d96e2  mov r13,#0x3d
0d96e6  calls 0x097748
0d96ea  LAB_0d96ea: cmp r4,0xd3d4
0d96ee  jmpr cc_SLE,0x0d96f8
0d96f0  mov r4,#0x2
0d96f2  mov 0xd3de,r4
0d96f6  jmpr cc_UC,0x0d96fe
0d96f8  LAB_0d96f8: mov r4,#0x3
0d96fa  mov 0xd3de,r4
0d96fe  LAB_0d96fe: calls 0x0d988e
0d9702  mov r4,0xd3d4
0d9706  cmp r4,0xd3b2
0d970a  jmpa cc_SGT,0x0d9808
0d970e  mov r5,0xd3b2
0d9712  mov 0xd3d4,r5
0d9716  mov r4,0xd3b2
0d971a  mov 0xd3da,r4
0d971e  bclr 0xfd82.0xa
0d9720  mov 0xd3dc,0xff1c
0d9724  jmpa cc_UC,0x0d9808
0d9728  LAB_0d9728: calls 0x0d988e
0d972c  mov r4,0xd3d4
0d9730  cmp r4,0xd3b2
0d9734  jmpr cc_SGE,0x0d974c
0d9736  jnb 0xfd30.0xa,0x0d9808
0d973a  mov r5,0xd3de
0d973e  cmp r5,#0x1
0d9740  jmpr cc_NE,0x0d9808
0d9742  movb RL4,0xe2c1
0d9746  cmpb RL4,0x1cd0
0d974a  jmpr cc_SGE,0x0d9808
0d974c  LAB_0d974c: mov r4,0xd3b2
0d9750  mov 0xd3d4,r4
0d9754  mov r5,0xd3b2
0d9758  mov 0xd3da,r5
0d975c  bclr 0xfd82.0xa
0d975e  mov 0xd3dc,0xff1c
0d9762  jmpr cc_UC,0x0d9808
0d9764  LAB_0d9764: mov r4,0xd3b2
0d9768  cmp r4,0xd3d4
0d976c  jmpr cc_SLE,0x0d97cc
0d976e  mov r5,0xd3d4
0d9772  mov 0xd3da,r5
0d9776  mov r2,#0x1
0d9778  mov 0xd3dc,r2
0d977c  mov r3,0xd3d4
0d9780  cmp r3,0x20c8
0d9784  jmpr cc_SGE,0x0d978e
0d9786  mov r1,#0x1
0d9788  mov 0xd3de,r1
0d978c  jmpr cc_UC,0x0d97a6
0d978e  LAB_0d978e: mov r4,0xd3d4
0d9792  cmp r4,0x20ca
0d9796  jmpr cc_SGE,0x0d97a0
0d9798  mov r5,#0x2
0d979a  mov 0xd3de,r5
0d979e  jmpr cc_UC,0x0d97a6
0d97a0  LAB_0d97a0: mov r4,#0x3
0d97a2  mov 0xd3de,r4
0d97a6  LAB_0d97a6: calls 0x0d988e
0d97aa  mov r4,0xd3d4
0d97ae  cmp r4,0xd3b2
0d97b2  jmpr cc_SLT,0x0d9808
0d97b4  mov r5,0xd3b2
0d97b8  mov 0xd3d4,r5
0d97bc  mov r4,0xd3b2
0d97c0  mov 0xd3da,r4
0d97c4  bclr 0xfd82.0xa
0d97c6  mov 0xd3dc,0xff1c
0d97ca  jmpr cc_UC,0x0d9808
0d97cc  LAB_0d97cc: calls 0x0d988e
0d97d0  mov r4,0xd3d4
0d97d4  cmp r4,0xd3b2
0d97d8  jmpr cc_SGT,0x0d9808
0d97da  mov r5,0xd3b2
0d97de  mov 0xd3d4,r5
0d97e2  mov r4,0xd3b2
0d97e6  mov 0xd3da,r4
0d97ea  bclr 0xfd82.0xa
0d97ec  mov 0xd3dc,0xff1c
0d97f0  jmpr cc_UC,0x0d9808
0d97f2  LAB_0d97f2: mov r4,0xd3b2
0d97f6  mov 0xd3d4,r4
0d97fa  mov r5,0xd3b2
0d97fe  mov 0xd3da,r5
0d9802  bclr 0xfd82.0xa
0d9804  mov 0xd3dc,0xff1c
0d9808  LAB_0d9808: mov r4,0xd376
0d980c  cmp r4,#0x0
0d980e  jmpr cc_SGE,0x0d981a
0d9810  jmpr cc_UC,0x0d9812
0d9812  LAB_0d9812: mov r12,0xd376
0d9816  neg r12
0d9818  jmpr cc_UC,0x0d981e
0d981a  LAB_0d981a: mov r12,0xd376
0d981e  LAB_0d981e: mov r13,0xd3d4
0d9822  calls 0x098570
0d9826  mov r8,r4
0d9828  cmp r8,#0x0
0d982a  jmpr cc_SLE,0x0d9832
0d982c  jmpr cc_UC,0x0d982e
0d982e  LAB_0d982e: mov r4,r8
0d9830  jmpr cc_UC,0x0d9834
0d9832  LAB_0d9832: mov r4,#0x0
0d9834  LAB_0d9834: mov 0xd3d2,r4
0d9838  jnb 0xfd82.0x9,0x0d9888
0d983c  mov r12,#0x818
0d9840  mov r13,#0x3d
0d9844  movbz r14,0xe2c0
0d9848  calls 0x0973ea
0d984c  mov r12,#0x2382
0d9850  mov r13,#0x3f
0d9854  calls 0x0975b4
0d9858  mov 0xe4e6,r4
0d985c  mov r12,0xd3b2
0d9860  mov r13,0xd3d4
0d9864  calls 0x09904a
0d9868  mov r8,r4
0d986a  cmp r8,#0x0
0d986c  jmpr cc_SLE,0x0d9872
0d986e  jmpr cc_UC,0x0d9870
0d9870  LAB_0d9870: jmpr cc_UC,0x0d9874
0d9872  LAB_0d9872: mov r8,#0x0
0d9874  LAB_0d9874: cmp r8,0xe4e6
0d9878  jmpr cc_SGE,0x0d9880
0d987a  jmpr cc_UC,0x0d987c
0d987c  LAB_0d987c: mov r4,r8
0d987e  jmpr cc_UC,0x0d9884
0d9880  LAB_0d9880: mov r4,0xe4e6
0d9884  LAB_0d9884: mov 0xd3d6,r4
0d9888  LAB_0d9888: mov r8,[r0+]
0d988a  mov r9,[r0+]
0d988c  rets
*/
