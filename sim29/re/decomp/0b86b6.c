// cam_target_schedule @ 0b86b6  (1760 bytes)

/* VVT coordinator (0bd1ea): intake (0xCC73) & exhaust (0xCD89) target schedule selecting idle 6x6 /
   full-load 16x1 / part-load 16x12 maps, cold/warm blend, slew limit, stroke clamp, PT1, park snap
   (homolog S75 0c15e0) */

void cam_target_schedule(void)

{
  short sVar1;
  undefined2 uVar2;
  char cVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  byte bVar7;
  byte bVar8;
  ushort uVar9;
  
  bVar8 = 0;
  bVar7 = 0;
  sVar1 = v_cam_ctrl_state;
  if (((sVar1 != 4) || (uVar9 = v_cam_flags_a, (uVar9 & 4) == 0)) &&
     (sVar1 = v_cam_ctrl_state, sVar1 != 2)) {
    cam_tgt_park();
    goto LAB_0b8d74;
  }
  sVar1 = v_cam_ctrl_substate;
  if ((sVar1 == 0xb) && (cVar3 = DAT_00e199, cVar3 != '\v')) {
    cVar3 = v_cam_in_struct;
    if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x4000) == 0)) {
      DAT_00f7ee = (ushort)DAT_0f1e09;
      v_cam_in_ramp_active = 1;
    }
    cVar3 = v_cam_ex_struct;
    if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x8000) == 0)) {
      DAT_00f7f0 = (ushort)DAT_0f1e09;
      v_cam_ex_ramp_active = 1;
    }
  }
  uVar9 = v_cam_flags_b;
  if ((uVar9 & 2) == 0) {
    cVar3 = v_cam_mode_sel;
    if (cVar3 == '\0') {
      uVar9 = v_eng_state_flags;
      if ((uVar9 & 0x400) == 0) {
        uVar9 = v_cam_flags_a;
        if ((uVar9 & 2) == 0) {
          uVar2 = v_rpm_u16;
          lib_axis_set_a_u16(0x120a,0x3d,uVar2);
          uVar2 = v_cam_load;
          lib_axis_set_b_u16(0x10f6,0x3d,uVar2);
          cVar3 = v_cam_in_struct;
          if (((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x4000) == 0)) &&
             (cVar3 = DAT_00cc8d, cVar3 != '\0')) {
            uVar5 = lib_split2d_u8(0x2e18,0x3d);
            uVar6 = lib_split2d_u8(0x2c30,0x3d);
            cVar3 = v_cam_in_blend_pl;
            bVar8 = lib_blend_u8_q5(uVar6,uVar5,(short)cVar3);
          }
          cVar3 = v_cam_ex_struct;
          if (((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x8000) == 0)) &&
             (cVar3 = DAT_00cda3, cVar3 != '\0')) {
            uVar5 = lib_split2d_u8(0x2d58,0x3d);
            uVar6 = lib_split2d_u8(0x2b70,0x3d);
            cVar3 = v_cam_ex_blend_pl;
            bVar7 = lib_blend_u8_q5(uVar6,uVar5,(short)cVar3);
          }
        }
        else {
          uVar2 = v_rpm_u16;
          lib_axis_set_a_u16(0x120a,0x3d,uVar2);
          cVar3 = v_cam_in_struct;
          if (((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x4000) == 0)) &&
             (cVar3 = DAT_00cc8d, cVar3 != '\0')) {
            uVar5 = lib_split1d_u8(0x2d00,0x3d);
            uVar6 = lib_split1d_u8(0x2b18,0x3d);
            cVar3 = v_cam_in_blend_pl;
            bVar8 = lib_blend_u8_q5(uVar6,uVar5,(short)cVar3);
          }
          cVar3 = v_cam_ex_struct;
          if (((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x8000) == 0)) &&
             (cVar3 = DAT_00cda3, cVar3 != '\0')) {
            uVar5 = lib_split1d_u8(0x2cf0,0x3d);
            uVar6 = lib_split1d_u8(0x2b08,0x3d);
            cVar3 = v_cam_ex_blend_pl;
            bVar7 = lib_blend_u8_q5(uVar6,uVar5,(short)cVar3);
          }
        }
        cVar3 = v_cam_in_struct;
        if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x4000) == 0)) {
          cVar3 = DAT_00cc8d;
          if (cVar3 == '\0') {
            uVar5 = DAT_00cc8c;
            v_cam_in_tgt_raw = uVar5;
          }
          else {
            uVar2 = v_cam_in_tgt_ofs;
            uVar9 = lib_add_u16_s16_sat_u16(bVar8,uVar2);
            if (uVar9 < 0x100) {
              v_cam_in_tgt_raw = (char)uVar9;
            }
            else {
              v_cam_in_tgt_raw = 0xff;
            }
          }
        }
        cVar3 = v_cam_ex_struct;
        if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x8000) == 0)) {
          cVar3 = DAT_00cda3;
          if (cVar3 == '\0') {
            uVar5 = DAT_00cda2;
            v_cam_ex_tgt_raw = uVar5;
          }
          else {
            uVar2 = v_cam_ex_tgt_ofs;
            uVar9 = lib_sub_u16_s16_sat_u16(bVar7,uVar2);
            if (uVar9 < 0x100) {
              v_cam_ex_tgt_raw = (char)uVar9;
            }
            else {
              v_cam_ex_tgt_raw = 0xff;
            }
          }
        }
      }
      else {
        uVar2 = v_rpm_u16;
        lib_axis_set_a_u16(0x1234,0x3d,uVar2);
        uVar2 = v_cam_load;
        lib_axis_set_b_u16(0x10e8,0x3d,uVar2);
        cVar3 = v_cam_in_struct;
        if (((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x4000) == 0)) &&
           (cVar3 = DAT_00cc8d, cVar3 != '\0')) {
          uVar5 = lib_split2d_u8(0x2d34,0x3d);
          uVar6 = lib_split2d_u8(0x2b4c,0x3d);
          cVar3 = v_cam_in_blend_idle;
          bVar8 = lib_blend_u8_q5(uVar6,uVar5,(short)cVar3);
        }
        cVar3 = v_cam_ex_struct;
        if (((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x8000) == 0)) &&
           (cVar3 = DAT_00cda3, cVar3 != '\0')) {
          uVar5 = lib_split2d_u8(0x2d10,0x3d);
          uVar6 = lib_split2d_u8(0x2b28,0x3d);
          cVar3 = v_cam_ex_blend_idle;
          bVar7 = lib_blend_u8_q5(uVar6,uVar5,(short)cVar3);
        }
        cVar3 = v_cam_in_struct;
        if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x4000) == 0)) {
          cVar3 = DAT_00cc8d;
          if (cVar3 == '\0') {
            uVar5 = DAT_00cc8c;
            v_cam_in_tgt_raw = uVar5;
          }
          else {
            uVar2 = v_cam_in_tgt_ofs;
            uVar9 = lib_add_u16_s16_sat_u16(bVar8,uVar2);
            if (uVar9 < 0x100) {
              v_cam_in_tgt_raw = (char)uVar9;
            }
            else {
              v_cam_in_tgt_raw = 0xff;
            }
          }
        }
        cVar3 = v_cam_ex_struct;
        if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x8000) == 0)) {
          cVar3 = DAT_00cda3;
          if ((cVar3 == '\0') || (uVar9 = v_cam_flags_b, (uVar9 & 0x8000) != 0)) {
            uVar5 = DAT_00cda2;
            v_cam_ex_tgt_raw = uVar5;
          }
          else {
            uVar2 = v_cam_ex_tgt_ofs;
            uVar9 = lib_sub_u16_s16_sat_u16(bVar7,uVar2);
            if (uVar9 < 0x100) {
              v_cam_ex_tgt_raw = (char)uVar9;
            }
            else {
              v_cam_ex_tgt_raw = 0xff;
            }
          }
        }
      }
      cVar3 = v_cam_in_struct;
      if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x4000) == 0)) {
        uVar5 = v_cam_in_tgt_raw;
        uVar9 = lib_add_u16_s16_sat_u16(uVar5,DAT_0f1876);
        if (0xff < uVar9) {
          uVar9 = 0xff;
        }
        bVar8 = DAT_00cc71;
        if (uVar9 < bVar8) {
          uVar5 = DAT_00cc71;
          uVar6 = DAT_00cc8e;
          uVar5 = lib_sub_sat_u8(uVar5,uVar6);
          bVar8 = lib_max_u16(uVar9,uVar5);
          DAT_00cc74 = bVar8;
        }
        else {
          uVar5 = DAT_00cc71;
          uVar6 = DAT_00cc8f;
          uVar5 = lib_add_sat_u8(uVar5,uVar6);
          bVar8 = lib_min_u16(uVar9,uVar5);
          DAT_00cc74 = bVar8;
        }
      }
      cVar3 = v_cam_ex_struct;
      if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x8000) == 0)) {
        uVar5 = v_cam_ex_tgt_raw;
        uVar9 = lib_sub_u16_s16_sat_u16(uVar5,DAT_0f1874);
        if (0xff < uVar9) {
          uVar9 = 0xff;
        }
        bVar7 = DAT_00cd87;
        if (bVar7 < uVar9) {
          uVar5 = DAT_00cd87;
          uVar6 = DAT_00cda4;
          uVar5 = lib_add_sat_u8(uVar5,uVar6);
          bVar7 = lib_min_u16(uVar9,uVar5);
          DAT_00cd8a = bVar7;
        }
        else {
          uVar5 = DAT_00cd87;
          uVar6 = DAT_00cda5;
          uVar5 = lib_sub_sat_u8(uVar5,uVar6);
          bVar7 = lib_max_u16(uVar9,uVar5);
          DAT_00cd8a = bVar7;
        }
      }
    }
    else {
      cVar3 = v_cam_mode_sel;
      if (cVar3 == '\x01') {
        cVar3 = v_cam_in_struct;
        if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x4000) == 0)) {
          bVar8 = DAT_00cc6e;
        }
        cVar3 = v_cam_ex_struct;
        if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x8000) == 0)) {
          bVar7 = DAT_00cd84;
        }
      }
      else {
        cVar3 = v_cam_in_struct;
        if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x4000) == 0)) {
          bVar8 = v_cam_in_param;
        }
        cVar3 = v_cam_ex_struct;
        if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x8000) == 0)) {
          bVar7 = v_cam_ex_param;
        }
      }
      cVar3 = v_cam_in_struct;
      if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x4000) == 0)) {
        uVar9 = lib_add_u16_s16_sat_u16(bVar8,DAT_0f1876);
        if (0xff < uVar9) {
          uVar9 = 0xff;
        }
        bVar8 = (byte)uVar9;
        DAT_00cc74 = bVar8;
      }
      cVar3 = v_cam_ex_struct;
      if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x8000) == 0)) {
        uVar9 = lib_sub_u16_s16_sat_u16(bVar7,DAT_0f1874);
        if (0xff < uVar9) {
          uVar9 = 0xff;
        }
        bVar7 = (byte)uVar9;
        DAT_00cd8a = bVar7;
      }
    }
    cVar3 = v_cam_in_struct;
    if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x4000) == 0)) {
      cVar3 = v_cam_in_ramp_active;
      if (cVar3 != '\0') {
        cVar3 = DAT_00cc72;
        DAT_00cc72 = cVar3 + -1;
        bVar4 = DAT_00cc72;
        if (bVar4 <= bVar8) {
          DAT_00f7ee = 0;
          v_cam_in_ramp_active = 0;
        }
        bVar8 = DAT_00cc72;
      }
      DAT_00cc71 = bVar8;
    }
    cVar3 = v_cam_ex_struct;
    if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x8000) == 0)) {
      cVar3 = v_cam_ex_ramp_active;
      if (cVar3 != '\0') {
        cVar3 = DAT_00cd88;
        DAT_00cd88 = cVar3 + -1;
        bVar8 = DAT_00cd88;
        if (bVar8 <= bVar7) {
          DAT_00f7f0 = 0;
          v_cam_ex_ramp_active = 0;
        }
        bVar7 = DAT_00cd88;
      }
      DAT_00cd87 = bVar7;
    }
  }
  else {
    cVar3 = v_cam_in_struct;
    if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x4000) == 0)) {
      uVar5 = DAT_00cc84;
      DAT_00cc71 = uVar5;
    }
    cVar3 = v_cam_ex_struct;
    if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x8000) == 0)) {
      uVar5 = DAT_00cd9a;
      DAT_00cd87 = uVar5;
    }
  }
  cVar3 = v_cam_in_struct;
  if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x4000) == 0)) {
    sVar1 = DAT_00cbb0;
    if (sVar1 == 3) {
LAB_0b8c38:
      uVar6 = lib_sub_sat_u8(c_cam_in_park,c_cam_in_max_stroke);
      uVar5 = DAT_00cc71;
      bVar8 = lib_clamp_u8(uVar5,uVar6,c_cam_in_park);
    }
    else {
      uVar5 = v_cam_in_tgt;
      uVar6 = DAT_00cc71;
      bVar8 = lib_absdiff_u8(uVar5,uVar6);
      if (DAT_0f1878 < bVar8) goto LAB_0b8c38;
      bVar8 = v_cam_in_tgt;
    }
    bVar7 = lib_sub_sat_u8(c_cam_in_park,c_cam_in_park_snap);
    if (bVar7 < bVar8) {
      v_cam_in_tgt = c_cam_in_park;
    }
    else {
      v_cam_in_tgt = bVar8;
    }
  }
  cVar3 = v_cam_ex_struct;
  if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x8000) == 0)) {
    sVar1 = DAT_00ccc6;
    if (sVar1 == 3) {
LAB_0b8ca0:
      uVar6 = lib_sub_sat_u8(c_cam_ex_park,c_cam_ex_max_stroke);
      uVar5 = DAT_00cd87;
      bVar8 = lib_clamp_u8(uVar5,uVar6,c_cam_ex_park);
    }
    else {
      uVar5 = v_cam_ex_tgt;
      uVar6 = DAT_00cd87;
      bVar8 = lib_absdiff_u8(uVar5,uVar6);
      if (DAT_0f1878 < bVar8) goto LAB_0b8ca0;
      bVar8 = v_cam_ex_tgt;
    }
    bVar7 = lib_sub_sat_u8(c_cam_ex_park,c_cam_ex_park_snap);
    if (bVar7 < bVar8) {
      v_cam_ex_tgt = c_cam_ex_park;
    }
    else {
      v_cam_ex_tgt = bVar8;
    }
  }
  cVar3 = v_cam_in_struct;
  if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x4000) == 0)) {
    uVar6 = DAT_00cc78;
    uVar5 = v_cam_in_tgt;
    bVar8 = lib_absdiff_u8(uVar6,uVar5);
    if (DAT_0f1879 < bVar8) {
      DAT_00cc79 = 0;
      uVar5 = v_cam_in_tgt;
      DAT_00cc78 = uVar5;
    }
    else {
      DAT_00cc79 = 1;
    }
    cVar3 = DAT_00cc7a;
    if (cVar3 == '\0') {
      DAT_00cc7a = 1;
    }
    else {
      DAT_00cc7a = 0;
    }
  }
  cVar3 = v_cam_ex_struct;
  if ((cVar3 == '\0') && (uVar9 = v_cam_flags_b, (uVar9 & 0x8000) == 0)) {
    uVar6 = DAT_00cd8e;
    uVar5 = v_cam_ex_tgt;
    bVar8 = lib_absdiff_u8(uVar6,uVar5);
    if (DAT_0f1879 < bVar8) {
      DAT_00cd8f = 0;
      uVar5 = v_cam_ex_tgt;
      DAT_00cd8e = uVar5;
    }
    else {
      DAT_00cd8f = 1;
    }
    cVar3 = DAT_00cd90;
    if (cVar3 == '\0') {
      DAT_00cd90 = 1;
    }
    else {
      DAT_00cd90 = 0;
    }
  }
LAB_0b8d74:
  uVar5 = v_cam_ctrl_substate._0_1_;
  DAT_00e199 = uVar5;
  uVar2 = DAT_00cb5c;
  DAT_00cb5e = uVar2;
  uVar2 = v_cam_load;
  DAT_00cb5c = uVar2;
  return;
}


/* ---- disassembly ----
0b86b6  mov [-r0],r9
0b86b8  mov [-r0],r8
0b86ba  mov [-r0],r7
0b86bc  mov [-r0],r6
0b86be  mov r6,#0x0
0b86c0  mov r8,#0x0
0b86c2  mov r4,0xcb58
0b86c6  cmp r4,#0x4
0b86c8  jmpr cc_NE,0x0b86ce
0b86ca  jb 0xfd40.0x2,0x0b86d8
0b86ce  LAB_0b86ce: mov r4,0xcb58
0b86d2  cmp r4,#0x2
0b86d4  jmpa cc_NE,0x0b8d70
0b86d8  LAB_0b86d8: mov r4,0xcb5a
0b86dc  cmp r4,#0xb
0b86e0  jmpr cc_NE,0x0b8720
0b86e2  movb RL4,0xe199
0b86e6  cmpb RL4,#0xb
0b86ea  jmpr cc_EQ,0x0b8720
0b86ec  movb RL5,0xcb7e
0b86f0  cmpb RL5,#0x0
0b86f2  jmpr cc_NE,0x0b8706
0b86f4  jb 0xfd42.0xe,0x0b8706
0b86f8  movbz r4,0x1e09
0b86fc  mov 0xf7ee,r4
0b8700  movb RL4,#0x1
0b8702  movb 0xcc77,RL4
0b8706  LAB_0b8706: movb RL4,0xcc94
0b870a  cmpb RL4,#0x0
0b870c  jmpr cc_NE,0x0b8720
0b870e  jb 0xfd42.0xf,0x0b8720
0b8712  movbz r4,0x1e09
0b8716  mov 0xf7f0,r4
0b871a  movb RL4,#0x1
0b871c  movb 0xcd8d,RL4
0b8720  LAB_0b8720: jnb 0xfd42.0x1,0x0b8728
0b8724  jmpa cc_UC,0x0b8bea
0b8728  LAB_0b8728: movb RL4,0xe198
0b872c  cmpb RL4,#0x0
0b872e  jmpa cc_NE,0x0b8ae2
0b8732  jb 0xfd30.0xa,0x0b873a
0b8736  jmpa cc_UC,0x0b8860
0b873a  LAB_0b873a: mov r12,#0x1234
0b873e  mov r13,#0x3d
0b8742  mov r14,0xd198
0b8746  calls 0x09749e
0b874a  mov r12,#0x10e8
0b874e  mov r13,#0x3d
0b8752  mov r14,0xcb72
0b8756  calls 0x097440
0b875a  movb RL4,0xcb7e
0b875e  cmpb RL4,#0x0
0b8760  jmpr cc_NE,0x0b8798
0b8762  jb 0xfd42.0xe,0x0b8798
0b8766  movb RL5,0xcc8d
0b876a  cmpb RL5,#0x0
0b876c  jmpr cc_EQ,0x0b8798
0b876e  mov r12,#0x2d34
0b8772  mov r13,#0x3d
0b8776  calls 0x097624
0b877a  movbz r4,RL4
0b877c  mov [-r0],r4
0b877e  mov r12,#0x2b4c
0b8782  mov r13,#0x3d
0b8786  calls 0x097624
0b878a  movbz r12,RL4
0b878c  movbs r14,0xcc75
0b8790  mov r13,[r0+]
0b8792  calls 0x098af8
0b8796  movbz r6,RL4
0b8798  LAB_0b8798: movb RL4,0xcc94
0b879c  cmpb RL4,#0x0
0b879e  jmpr cc_NE,0x0b87d6
0b87a0  jb 0xfd42.0xf,0x0b87d6
0b87a4  movb RL5,0xcda3
0b87a8  cmpb RL5,#0x0
0b87aa  jmpr cc_EQ,0x0b87d6
0b87ac  mov r12,#0x2d10
0b87b0  mov r13,#0x3d
0b87b4  calls 0x097624
0b87b8  movbz r4,RL4
0b87ba  mov [-r0],r4
0b87bc  mov r12,#0x2b28
0b87c0  mov r13,#0x3d
0b87c4  calls 0x097624
0b87c8  movbz r12,RL4
0b87ca  movbs r14,0xcd8b
0b87ce  mov r13,[r0+]
0b87d0  calls 0x098af8
0b87d4  movbz r8,RL4
0b87d6  LAB_0b87d6: movb RL4,0xcb7e
0b87da  cmpb RL4,#0x0
0b87dc  jmpr cc_NE,0x0b8812
0b87de  jb 0xfd42.0xe,0x0b8812
0b87e2  movb RL5,0xcc8d
0b87e6  cmpb RL5,#0x0
0b87e8  jmpr cc_EQ,0x0b880a
0b87ea  mov r12,r6
0b87ec  mov r13,0xcc86
0b87f0  calls 0x0984de
0b87f4  mov r7,r4
0b87f6  cmp r7,#0xff
0b87fa  jmpr cc_ULE,0x0b8802
0b87fc  movb 0xcc73,0xff1e
0b8800  jmpr cc_UC,0x0b8812
0b8802  LAB_0b8802: mov r4,r7
0b8804  movb 0xcc73,RL4
0b8808  jmpr cc_UC,0x0b8812
0b880a  LAB_0b880a: movb RL4,0xcc8c
0b880e  movb 0xcc73,RL4
0b8812  LAB_0b8812: movb RL4,0xcc94
0b8816  cmpb RL4,#0x0
0b8818  jmpa cc_NE,0x0b8a06
0b881c  jnb 0xfd42.0xf,0x0b8824
0b8820  jmpa cc_UC,0x0b8a06
0b8824  LAB_0b8824: movb RL5,0xcda3
0b8828  cmpb RL5,#0x0
0b882a  jmpr cc_EQ,0x0b8854
0b882c  jb 0xfd42.0xf,0x0b8854
0b8830  mov r12,r8
0b8832  mov r13,0xcd9c
0b8836  calls 0x099016
0b883a  mov r9,r4
0b883c  cmp r9,#0xff
0b8840  jmpr cc_ULE,0x0b884a
0b8842  movb 0xcd89,0xff1e
0b8846  jmpa cc_UC,0x0b8a06
0b884a  LAB_0b884a: mov r4,r9
0b884c  movb 0xcd89,RL4
0b8850  jmpa cc_UC,0x0b8a06
0b8854  LAB_0b8854: movb RL4,0xcda2
0b8858  movb 0xcd89,RL4
0b885c  jmpa cc_UC,0x0b8a06
0b8860  LAB_0b8860: jnb 0xfd40.0x1,0x0b88f2
0b8864  mov r12,#0x120a
0b8868  mov r13,#0x3d
0b886c  mov r14,0xd198
0b8870  calls 0x09749e
0b8874  movb RL4,0xcb7e
0b8878  cmpb RL4,#0x0
0b887a  jmpr cc_NE,0x0b88b2
0b887c  jb 0xfd42.0xe,0x0b88b2
0b8880  movb RL5,0xcc8d
0b8884  cmpb RL5,#0x0
0b8886  jmpr cc_EQ,0x0b88b2
0b8888  mov r12,#0x2d00
0b888c  mov r13,#0x3d
0b8890  calls 0x0975ec
0b8894  movbz r4,RL4
0b8896  mov [-r0],r4
0b8898  mov r12,#0x2b18
0b889c  mov r13,#0x3d
0b88a0  calls 0x0975ec
0b88a4  movbz r12,RL4
0b88a6  movbs r14,0xcc76
0b88aa  mov r13,[r0+]
0b88ac  calls 0x098af8
0b88b0  movbz r6,RL4
0b88b2  LAB_0b88b2: movb RL4,0xcc94
0b88b6  cmpb RL4,#0x0
0b88b8  jmpr cc_NE,0x0b898e
0b88ba  jb 0xfd42.0xf,0x0b898e
0b88be  movb RL5,0xcda3
0b88c2  cmpb RL5,#0x0
0b88c4  jmpr cc_EQ,0x0b898e
0b88c6  mov r12,#0x2cf0
0b88ca  mov r13,#0x3d
0b88ce  calls 0x0975ec
0b88d2  movbz r4,RL4
0b88d4  mov [-r0],r4
0b88d6  mov r12,#0x2b08
0b88da  mov r13,#0x3d
0b88de  calls 0x0975ec
0b88e2  movbz r12,RL4
0b88e4  movbs r14,0xcd8c
0b88e8  mov r13,[r0+]
0b88ea  calls 0x098af8
0b88ee  movbz r8,RL4
0b88f0  jmpr cc_UC,0x0b898e
0b88f2  LAB_0b88f2: mov r12,#0x120a
0b88f6  mov r13,#0x3d
0b88fa  mov r14,0xd198
0b88fe  calls 0x09749e
0b8902  mov r12,#0x10f6
0b8906  mov r13,#0x3d
0b890a  mov r14,0xcb72
0b890e  calls 0x097440
0b8912  movb RL4,0xcb7e
0b8916  cmpb RL4,#0x0
0b8918  jmpr cc_NE,0x0b8950
0b891a  jb 0xfd42.0xe,0x0b8950
0b891e  movb RL5,0xcc8d
0b8922  cmpb RL5,#0x0
0b8924  jmpr cc_EQ,0x0b8950
0b8926  mov r12,#0x2e18
0b892a  mov r13,#0x3d
0b892e  calls 0x097624
0b8932  movbz r4,RL4
0b8934  mov [-r0],r4
0b8936  mov r12,#0x2c30
0b893a  mov r13,#0x3d
0b893e  calls 0x097624
0b8942  movbz r12,RL4
0b8944  movbs r14,0xcc76
0b8948  mov r13,[r0+]
0b894a  calls 0x098af8
0b894e  movbz r6,RL4
0b8950  LAB_0b8950: movb RL4,0xcc94
0b8954  cmpb RL4,#0x0
0b8956  jmpr cc_NE,0x0b898e
0b8958  jb 0xfd42.0xf,0x0b898e
0b895c  movb RL5,0xcda3
0b8960  cmpb RL5,#0x0
0b8962  jmpr cc_EQ,0x0b898e
0b8964  mov r12,#0x2d58
0b8968  mov r13,#0x3d
0b896c  calls 0x097624
0b8970  movbz r4,RL4
0b8972  mov [-r0],r4
0b8974  mov r12,#0x2b70
0b8978  mov r13,#0x3d
0b897c  calls 0x097624
0b8980  movbz r12,RL4
0b8982  movbs r14,0xcd8c
0b8986  mov r13,[r0+]
0b8988  calls 0x098af8
0b898c  movbz r8,RL4
0b898e  LAB_0b898e: movb RL4,0xcb7e
0b8992  cmpb RL4,#0x0
0b8994  jmpr cc_NE,0x0b89ca
0b8996  jb 0xfd42.0xe,0x0b89ca
0b899a  movb RL5,0xcc8d
0b899e  cmpb RL5,#0x0
0b89a0  jmpr cc_EQ,0x0b89c2
0b89a2  mov r12,r6
0b89a4  mov r13,0xcc86
0b89a8  calls 0x0984de
0b89ac  mov r7,r4
0b89ae  cmp r7,#0xff
0b89b2  jmpr cc_ULE,0x0b89ba
0b89b4  movb 0xcc73,0xff1e
0b89b8  jmpr cc_UC,0x0b89ca
0b89ba  LAB_0b89ba: mov r4,r7
0b89bc  movb 0xcc73,RL4
0b89c0  jmpr cc_UC,0x0b89ca
0b89c2  LAB_0b89c2: movb RL4,0xcc8c
0b89c6  movb 0xcc73,RL4
0b89ca  LAB_0b89ca: movb RL4,0xcc94
0b89ce  cmpb RL4,#0x0
0b89d0  jmpr cc_NE,0x0b8a06
0b89d2  jb 0xfd42.0xf,0x0b8a06
0b89d6  movb RL5,0xcda3
0b89da  cmpb RL5,#0x0
0b89dc  jmpr cc_EQ,0x0b89fe
0b89de  mov r12,r8
0b89e0  mov r13,0xcd9c
0b89e4  calls 0x099016
0b89e8  mov r9,r4
0b89ea  cmp r9,#0xff
0b89ee  jmpr cc_ULE,0x0b89f6
0b89f0  movb 0xcd89,0xff1e
0b89f4  jmpr cc_UC,0x0b8a06
0b89f6  LAB_0b89f6: mov r4,r9
0b89f8  movb 0xcd89,RL4
0b89fc  jmpr cc_UC,0x0b8a06
0b89fe  LAB_0b89fe: movb RL4,0xcda2
0b8a02  movb 0xcd89,RL4
0b8a06  LAB_0b8a06: movb RL4,0xcb7e
0b8a0a  cmpb RL4,#0x0
0b8a0c  jmpr cc_NE,0x0b8a70
0b8a0e  jb 0xfd42.0xe,0x0b8a70
0b8a12  movbz r12,0xcc73
0b8a16  mov r13,0x1876
0b8a1a  calls 0x0984de
0b8a1e  mov r7,r4
0b8a20  cmp r7,#0xff
0b8a24  jmpr cc_ULE,0x0b8a2c
0b8a26  mov r6,#0xff
0b8a2a  jmpr cc_UC,0x0b8a2e
0b8a2c  LAB_0b8a2c: mov r6,r7
0b8a2e  LAB_0b8a2e: movbz r4,0xcc71
0b8a32  cmp r6,r4
0b8a34  jmpr cc_NC,0x0b8a54
0b8a36  movbz r12,0xcc71
0b8a3a  movbz r13,0xcc8e
0b8a3e  calls 0x099064
0b8a42  movbz r13,RL4
0b8a44  mov r12,r6
0b8a46  calls 0x098a34
0b8a4a  movb 0xcc74,RL4
0b8a4e  movbz r4,RL4
0b8a50  mov r6,r4
0b8a52  jmpr cc_UC,0x0b8a70
0b8a54  LAB_0b8a54: movbz r12,0xcc71
0b8a58  movbz r13,0xcc8f
0b8a5c  calls 0x09853e
0b8a60  movbz r13,RL4
0b8a62  mov r12,r6
0b8a64  calls 0x0989c6
0b8a68  movb 0xcc74,RL4
0b8a6c  movbz r4,RL4
0b8a6e  mov r6,r4
0b8a70  LAB_0b8a70: movb RL4,0xcc94
0b8a74  cmpb RL4,#0x0
0b8a76  jmpa cc_NE,0x0b8b84
0b8a7a  jnb 0xfd42.0xf,0x0b8a82
0b8a7e  jmpa cc_UC,0x0b8b84
0b8a82  LAB_0b8a82: movbz r12,0xcd89
0b8a86  mov r13,0x1874
0b8a8a  calls 0x099016
0b8a8e  mov r9,r4
0b8a90  cmp r9,#0xff
0b8a94  jmpr cc_ULE,0x0b8a9c
0b8a96  mov r8,#0xff
0b8a9a  jmpr cc_UC,0x0b8a9e
0b8a9c  LAB_0b8a9c: mov r8,r9
0b8a9e  LAB_0b8a9e: movbz r4,0xcd87
0b8aa2  cmp r8,r4
0b8aa4  jmpr cc_ULE,0x0b8ac4
0b8aa6  movbz r12,0xcd87
0b8aaa  movbz r13,0xcda4
0b8aae  calls 0x09853e
0b8ab2  movbz r13,RL4
0b8ab4  mov r12,r8
0b8ab6  calls 0x0989c6
0b8aba  movb 0xcd8a,RL4
0b8abe  movbz r4,RL4
0b8ac0  mov r8,r4
0b8ac2  jmpr cc_UC,0x0b8b84
0b8ac4  LAB_0b8ac4: movbz r12,0xcd87
0b8ac8  movbz r13,0xcda5
0b8acc  calls 0x099064
0b8ad0  movbz r13,RL4
0b8ad2  mov r12,r8
0b8ad4  calls 0x098a34
0b8ad8  movb 0xcd8a,RL4
0b8adc  movbz r4,RL4
0b8ade  mov r8,r4
0b8ae0  jmpr cc_UC,0x0b8b84
0b8ae2  LAB_0b8ae2: movb RL4,0xe198
0b8ae6  cmpb RL4,#0x1
0b8ae8  jmpr cc_NE,0x0b8b0c
0b8aea  movb RL5,0xcb7e
0b8aee  cmpb RL5,#0x0
0b8af0  jmpr cc_NE,0x0b8afa
0b8af2  jb 0xfd42.0xe,0x0b8afa
0b8af6  movbz r6,0xcc6e
0b8afa  LAB_0b8afa: movb RL4,0xcc94
0b8afe  cmpb RL4,#0x0
0b8b00  jmpr cc_NE,0x0b8b2c
0b8b02  jb 0xfd42.0xf,0x0b8b2c
0b8b06  movbz r8,0xcd84
0b8b0a  jmpr cc_UC,0x0b8b2c
0b8b0c  LAB_0b8b0c: movb RL4,0xcb7e
0b8b10  cmpb RL4,#0x0
0b8b12  jmpr cc_NE,0x0b8b1c
0b8b14  jb 0xfd42.0xe,0x0b8b1c
0b8b18  movbz r6,0xcc6c
0b8b1c  LAB_0b8b1c: movb RL4,0xcc94
0b8b20  cmpb RL4,#0x0
0b8b22  jmpr cc_NE,0x0b8b2c
0b8b24  jb 0xfd42.0xf,0x0b8b2c
0b8b28  movbz r8,0xcd82
0b8b2c  LAB_0b8b2c: movb RL4,0xcb7e
0b8b30  cmpb RL4,#0x0
0b8b32  jmpr cc_NE,0x0b8b58
0b8b34  jb 0xfd42.0xe,0x0b8b58
0b8b38  mov r12,r6
0b8b3a  mov r13,0x1876
0b8b3e  calls 0x0984de
0b8b42  mov r7,r4
0b8b44  cmp r7,#0xff
0b8b48  jmpr cc_ULE,0x0b8b50
0b8b4a  mov r6,#0xff
0b8b4e  jmpr cc_UC,0x0b8b52
0b8b50  LAB_0b8b50: mov r6,r7
0b8b52  LAB_0b8b52: mov r4,r6
0b8b54  movb 0xcc74,RL4
0b8b58  LAB_0b8b58: movb RL4,0xcc94
0b8b5c  cmpb RL4,#0x0
0b8b5e  jmpr cc_NE,0x0b8b84
0b8b60  jb 0xfd42.0xf,0x0b8b84
0b8b64  mov r12,r8
0b8b66  mov r13,0x1874
0b8b6a  calls 0x099016
0b8b6e  mov r9,r4
0b8b70  cmp r9,#0xff
0b8b74  jmpr cc_ULE,0x0b8b7c
0b8b76  mov r8,#0xff
0b8b7a  jmpr cc_UC,0x0b8b7e
0b8b7c  LAB_0b8b7c: mov r8,r9
0b8b7e  LAB_0b8b7e: mov r4,r8
0b8b80  movb 0xcd8a,RL4
0b8b84  LAB_0b8b84: movb RL4,0xcb7e
0b8b88  cmpb RL4,#0x0
0b8b8a  jmpr cc_NE,0x0b8bb6
0b8b8c  jb 0xfd42.0xe,0x0b8bb6
0b8b90  movb RL5,0xcc77
0b8b94  cmpb RL5,#0x0
0b8b96  jmpr cc_EQ,0x0b8bb0
0b8b98  addb 0xcc72,0xff1e
0b8b9c  mov r3,r6
0b8b9e  cmpb RL3,0xcc72
0b8ba2  jmpr cc_C,0x0b8bac
0b8ba4  mov 0xf7ee,0xff1c
0b8ba8  movb 0xcc77,0xff1c
0b8bac  LAB_0b8bac: movbz r6,0xcc72
0b8bb0  LAB_0b8bb0: mov r4,r6
0b8bb2  movb 0xcc71,RL4
0b8bb6  LAB_0b8bb6: movb RL4,0xcc94
0b8bba  cmpb RL4,#0x0
0b8bbc  jmpr cc_NE,0x0b8c12
0b8bbe  jb 0xfd42.0xf,0x0b8c12
0b8bc2  movb RL5,0xcd8d
0b8bc6  cmpb RL5,#0x0
0b8bc8  jmpr cc_EQ,0x0b8be2
0b8bca  addb 0xcd88,0xff1e
0b8bce  mov r3,r8
0b8bd0  cmpb RL3,0xcd88
0b8bd4  jmpr cc_C,0x0b8bde
0b8bd6  mov 0xf7f0,0xff1c
0b8bda  movb 0xcd8d,0xff1c
0b8bde  LAB_0b8bde: movbz r8,0xcd88
0b8be2  LAB_0b8be2: mov r4,r8
0b8be4  movb 0xcd87,RL4
0b8be8  jmpr cc_UC,0x0b8c12
0b8bea  LAB_0b8bea: movb RL4,0xcb7e
0b8bee  cmpb RL4,#0x0
0b8bf0  jmpr cc_NE,0x0b8bfe
0b8bf2  jb 0xfd42.0xe,0x0b8bfe
0b8bf6  movb RL5,0xcc84
0b8bfa  movb 0xcc71,RL5
0b8bfe  LAB_0b8bfe: movb RL4,0xcc94
0b8c02  cmpb RL4,#0x0
0b8c04  jmpr cc_NE,0x0b8c12
0b8c06  jb 0xfd42.0xf,0x0b8c12
0b8c0a  movb RL5,0xcd9a
0b8c0e  movb 0xcd87,RL5
0b8c12  LAB_0b8c12: movb RL4,0xcb7e
0b8c16  cmpb RL4,#0x0
0b8c18  jmpr cc_NE,0x0b8c7a
0b8c1a  jb 0xfd42.0xe,0x0b8c7a
0b8c1e  mov r4,0xcbb0
0b8c22  cmp r4,#0x3
0b8c24  jmpr cc_EQ,0x0b8c38
0b8c26  movbz r12,0xcc70
0b8c2a  movbz r13,0xcc71
0b8c2e  calls 0x0990e2
0b8c32  cmpb RL4,0x1878
0b8c36  jmpr cc_ULE,0x0b8c56
0b8c38  LAB_0b8c38: movbz r12,0x1864
0b8c3c  movbz r13,0x1845
0b8c40  calls 0x099064
0b8c44  movbz r13,RL4
0b8c46  movbz r12,0xcc71
0b8c4a  movbz r14,0x1864
0b8c4e  calls 0x098a74
0b8c52  movbz r7,RL4
0b8c54  jmpr cc_UC,0x0b8c5a
0b8c56  LAB_0b8c56: movbz r7,0xcc70
0b8c5a  LAB_0b8c5a: movbz r12,0x1864
0b8c5e  movbz r13,0x187b
0b8c62  calls 0x099064
0b8c66  mov r1,r7
0b8c68  cmpb RL1,RL4
0b8c6a  jmpr cc_ULE,0x0b8c76
0b8c6c  movb RL4,0x1864
0b8c70  movb 0xcc70,RL4
0b8c74  jmpr cc_UC,0x0b8c7a
0b8c76  LAB_0b8c76: movb 0xcc70,RL1
0b8c7a  LAB_0b8c7a: movb RL4,0xcc94
0b8c7e  cmpb RL4,#0x0
0b8c80  jmpr cc_NE,0x0b8ce2
0b8c82  jb 0xfd42.0xf,0x0b8ce2
0b8c86  mov r4,0xccc6
0b8c8a  cmp r4,#0x3
0b8c8c  jmpr cc_EQ,0x0b8ca0
0b8c8e  movbz r12,0xcd86
0b8c92  movbz r13,0xcd87
0b8c96  calls 0x0990e2
0b8c9a  cmpb RL4,0x1878
0b8c9e  jmpr cc_ULE,0x0b8cbe
0b8ca0  LAB_0b8ca0: movbz r12,0x1863
0b8ca4  movbz r13,0x1844
0b8ca8  calls 0x099064
0b8cac  movbz r13,RL4
0b8cae  movbz r12,0xcd87
0b8cb2  movbz r14,0x1863
0b8cb6  calls 0x098a74
0b8cba  movbz r9,RL4
0b8cbc  jmpr cc_UC,0x0b8cc2
0b8cbe  LAB_0b8cbe: movbz r9,0xcd86
0b8cc2  LAB_0b8cc2: movbz r12,0x1863
0b8cc6  movbz r13,0x187a
0b8cca  calls 0x099064
0b8cce  mov r1,r9
0b8cd0  cmpb RL1,RL4
0b8cd2  jmpr cc_ULE,0x0b8cde
0b8cd4  movb RL4,0x1863
0b8cd8  movb 0xcd86,RL4
0b8cdc  jmpr cc_UC,0x0b8ce2
0b8cde  LAB_0b8cde: movb 0xcd86,RL1
0b8ce2  LAB_0b8ce2: movb RL4,0xcb7e
0b8ce6  cmpb RL4,#0x0
0b8ce8  jmpr cc_NE,0x0b8d28
0b8cea  jb 0xfd42.0xe,0x0b8d28
0b8cee  movbz r12,0xcc78
0b8cf2  movbz r13,0xcc70
0b8cf6  calls 0x0990e2
0b8cfa  cmpb RL4,0x1879
0b8cfe  jmpr cc_UGT,0x0b8d08
0b8d00  movb RL4,#0x1
0b8d02  movb 0xcc79,RL4
0b8d06  jmpr cc_UC,0x0b8d14
0b8d08  LAB_0b8d08: movb 0xcc79,0xff1c
0b8d0c  movb RL4,0xcc70
0b8d10  movb 0xcc78,RL4
0b8d14  LAB_0b8d14: movb RL4,0xcc7a
0b8d18  cmpb RL4,#0x0
0b8d1a  jmpr cc_NE,0x0b8d24
0b8d1c  movb RL5,#0x1
0b8d1e  movb 0xcc7a,RL5
0b8d22  jmpr cc_UC,0x0b8d28
0b8d24  LAB_0b8d24: movb 0xcc7a,0xff1c
0b8d28  LAB_0b8d28: movb RL4,0xcc94
0b8d2c  cmpb RL4,#0x0
0b8d2e  jmpr cc_NE,0x0b8d74
0b8d30  jb 0xfd42.0xf,0x0b8d74
0b8d34  movbz r12,0xcd8e
0b8d38  movbz r13,0xcd86
0b8d3c  calls 0x0990e2
0b8d40  cmpb RL4,0x1879
0b8d44  jmpr cc_UGT,0x0b8d4e
0b8d46  movb RL4,#0x1
0b8d48  movb 0xcd8f,RL4
0b8d4c  jmpr cc_UC,0x0b8d5a
0b8d4e  LAB_0b8d4e: movb 0xcd8f,0xff1c
0b8d52  movb RL4,0xcd86
0b8d56  movb 0xcd8e,RL4
0b8d5a  LAB_0b8d5a: movb RL4,0xcd90
0b8d5e  cmpb RL4,#0x0
0b8d60  jmpr cc_NE,0x0b8d6a
0b8d62  movb RL5,#0x1
0b8d64  movb 0xcd90,RL5
0b8d68  jmpr cc_UC,0x0b8d74
0b8d6a  LAB_0b8d6a: movb 0xcd90,0xff1c
0b8d6e  jmpr cc_UC,0x0b8d74
0b8d70  LAB_0b8d70: calls 0x0b8632
0b8d74  LAB_0b8d74: movb RL4,0xcb5a
0b8d78  movb 0xe199,RL4
0b8d7c  mov r4,0xcb5c
0b8d80  mov 0xcb5e,r4
0b8d84  mov r5,0xcb72
0b8d88  mov 0xcb5c,r5
0b8d8c  mov r6,[r0+]
0b8d8e  mov r7,[r0+]
0b8d90  mov r8,[r0+]
0b8d92  mov r9,[r0+]
0b8d94  rets
*/
