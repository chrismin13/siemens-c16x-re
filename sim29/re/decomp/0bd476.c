// cam_target_offsets_rates @ 0bd476  (702 bytes)

/* Hot-oil exhaust park protection (0x6FE4: 106C<=1400rpm / 135C>=1500rpm), cat-heat offsets
   (0x6FC0, cal 0) & load-grad slew rates (S75 twin 0c0ec2) */

void cam_target_offsets_rates(void)

{
  char cVar1;
  undefined2 uVar2;
  byte bVar3;
  undefined1 uVar4;
  byte bVar5;
  undefined1 uVar6;
  short sVar7;
  short sVar8;
  undefined2 uVar9;
  ushort uVar10;
  
  sVar7 = v_cam_ctrl_state;
  if (((sVar7 == 4) && (uVar10 = v_cam_flags_a, (uVar10 & 4) != 0)) ||
     (sVar7 = v_cam_ctrl_state, sVar7 == 2)) {
    uVar9 = v_rpm_u16;
    bVar5 = lib_step1d_u8_x16(0x6fe4,uVar9);
    bVar3 = DAT_00e2d4;
    if (bVar5 < bVar3) {
      uVar10 = v_cam_flags_c;
      v_cam_flags_c = uVar10 | 0x1000;
    }
    else {
      uVar9 = v_rpm_u16;
      uVar6 = lib_step1d_u8_x16(0x6fe4,uVar9);
      bVar5 = lib_sub_sat_u8(uVar6,c_cam_oil_temp_hyst);
      bVar3 = DAT_00e2d4;
      if (bVar3 <= bVar5) {
        uVar10 = v_cam_flags_c;
        v_cam_flags_c = uVar10 & 0xefff;
      }
    }
    uVar10 = v_cam_flags_c;
    if ((uVar10 & 0x1000) == 0) {
      uVar9 = v_cam_ex_tgt_ofs;
      sVar7 = lib_add_u16_s16_sat_s16(c_cam_hotoil_recov_step,uVar9);
      if (sVar7 < 1) {
        v_cam_ex_tgt_ofs = sVar7;
      }
      else {
        v_cam_ex_tgt_ofs = 0;
      }
    }
    else {
      v_cam_ex_tgt_ofs = -(ushort)c_cam_ex_max_stroke;
    }
    uVar9 = v_exh_manif_temp;
    DAT_00cdb0 = uVar9;
    uVar10 = v_cam_flags_c;
    v_cam_flags_c = uVar10 | 0x800;
    uVar10 = v_eng_state_flags;
    if (((uVar10 & 0x1000) == 0) && (uVar10 = v_eng_state_flags, (uVar10 & 0x2000) == 0)) {
      uVar10 = v_can_cat_flags_fd24;
      if (((uVar10 & 0x800) == 0) || (uVar10 = v_eng_run_time_100ms, uVar10 <= DAT_0f1e04)) {
        cVar1 = v_cam_in_struct;
        if (cVar1 == '\0') {
          v_cam_in_tgt_ofs = 0;
        }
      }
      else {
        uVar9 = DAT_00cdb0;
        lib_axis_set_a_u16(0x1616,0x3d,uVar9);
        uVar10 = v_eng_state_flags;
        if ((uVar10 & 0x400) == 0) {
          uVar9 = v_rpm_u16;
          bVar5 = lib_step1d_u8_x16(0x6fb8,uVar9);
          bVar3 = v_pedal_u8;
          if (bVar5 < bVar3) {
            cVar1 = v_cam_in_struct;
            if (cVar1 == '\0') {
              v_cam_in_tgt_ofs = 0;
            }
          }
          else {
            uVar2 = v_rpm_u16;
            uVar9 = v_cam_load;
            uVar6 = lib_map2d_u8_x16y16(0x6fc0,uVar2,uVar9);
            cVar1 = v_cam_in_struct;
            if (cVar1 == '\0') {
              sVar8 = lib_split1d_u16(0x2a38,0x3d);
              sVar7 = DAT_00cc8a;
              uVar9 = lib_mul_s16_u8_shr8(sVar8 + -0xa0 + sVar7,uVar6);
              uVar9 = lib_clamp_s16(uVar9,0xff60,0xa0);
              v_cam_in_tgt_ofs = uVar9;
            }
            cVar1 = v_cam_ex_struct;
            if ((cVar1 == '\0') && (uVar10 = v_cam_flags_c, (uVar10 & 0x1000) == 0)) {
              sVar8 = lib_split1d_u16(0x2a28,0x3d);
              sVar7 = DAT_00cda0;
              uVar9 = lib_mul_s16_u8_shr8(sVar8 + -0xa0 + sVar7,uVar6);
              uVar9 = lib_clamp_s16(uVar9,0xff60,0xa0);
              v_cam_ex_tgt_ofs = uVar9;
            }
          }
        }
        else {
          cVar1 = v_cam_in_struct;
          if (cVar1 == '\0') {
            sVar8 = lib_split1d_u16(0x2a38,0x3d);
            sVar7 = DAT_00cc88;
            uVar9 = lib_clamp_s16(sVar8 + -0xa0 + sVar7,0xff60,0xa0);
            v_cam_in_tgt_ofs = uVar9;
          }
          cVar1 = v_cam_ex_struct;
          if ((cVar1 == '\0') && (uVar10 = v_cam_flags_c, (uVar10 & 0x1000) == 0)) {
            sVar8 = lib_split1d_u16(0x2a28,0x3d);
            sVar7 = DAT_00cd9e;
            uVar9 = lib_clamp_s16(sVar8 + -0xa0 + sVar7,0xff60,0xa0);
            v_cam_ex_tgt_ofs = uVar9;
          }
        }
      }
    }
    else {
      v_cam_in_tgt_ofs = DAT_0f1872;
      uVar10 = v_cam_flags_c;
      if ((uVar10 & 0x1000) == 0) {
        v_cam_ex_tgt_ofs = DAT_0f1870;
      }
    }
    uVar10 = DAT_00caa8;
    if ((uVar10 & 0x80) == 0) {
      DAT_00cc8c = 0xff;
      DAT_00cc8d = 1;
    }
    else {
      uVar9 = DAT_00cadc;
      uVar10 = lib_add_u16_s16_sat_u16(c_cam_in_park,uVar9);
      if (uVar10 < 0x100) {
        uVar6 = (undefined1)uVar10;
      }
      else {
        uVar6 = 0xff;
      }
      DAT_00cc8c = uVar6;
      DAT_00cc8d = 0;
    }
    uVar10 = DAT_00caaa;
    if ((uVar10 & 0x80) == 0) {
      DAT_00cda2 = 0xff;
      DAT_00cda3 = 1;
    }
    else {
      uVar9 = DAT_00cade;
      uVar10 = lib_sub_u16_s16_sat_u16(c_cam_ex_park,uVar9);
      if (uVar10 < 0x100) {
        uVar6 = (undefined1)uVar10;
      }
      else {
        uVar6 = 0xff;
      }
      DAT_00cda2 = uVar6;
      DAT_00cda3 = 0;
    }
    cVar1 = v_cam_in_struct;
    if (cVar1 == '\0') {
      uVar6 = v_rpm_u8;
      uVar4 = DAT_00e2d4;
      uVar6 = lib_map2d_u8_x8y8(0x6fcc,uVar6,uVar4);
      DAT_00cc8e = uVar6;
      uVar6 = lib_mul_u8_u16_shr8_sat(uVar6,(ushort)DAT_0f19c8 << 3);
      DAT_00cc8f = uVar6;
    }
    cVar1 = v_cam_ex_struct;
    if (cVar1 == '\0') {
      uVar6 = v_rpm_u8;
      uVar4 = DAT_00e2d4;
      uVar6 = lib_map2d_u8_x8y8(0x6fd8,uVar6,uVar4);
      DAT_00cda5 = uVar6;
      uVar6 = lib_mul_u8_u16_shr8_sat(uVar6,(ushort)DAT_0f19c7 << 3);
      DAT_00cda4 = uVar6;
    }
  }
  return;
}


/* ---- disassembly ----
0bd476  mov [-r0],r9
0bd478  mov [-r0],r8
0bd47a  mov [-r0],r6
0bd47c  mov r4,0xcb58
0bd480  cmp r4,#0x4
0bd482  jmpr cc_NE,0x0bd488
0bd484  jb 0xfd40.0x2,0x0bd492
0bd488  LAB_0bd488: mov r4,0xcb58
0bd48c  cmp r4,#0x2
0bd48e  jmpa cc_NE,0x0bd72c
0bd492  LAB_0bd492: mov r12,#0x6fe4
0bd496  mov r13,0xd198
0bd49a  calls 0x0982fc
0bd49e  cmpb RL4,0xe2d4
0bd4a2  jmpr cc_NC,0x0bd4a8
0bd4a4  bset 0xfd44.0xc
0bd4a6  jmpr cc_UC,0x0bd4c6
0bd4a8  LAB_0bd4a8: mov r12,#0x6fe4
0bd4ac  mov r13,0xd198
0bd4b0  calls 0x0982fc
0bd4b4  movbz r12,RL4
0bd4b6  movbz r13,0x2020
0bd4ba  calls 0x099064
0bd4be  cmpb RL4,0xe2d4
0bd4c2  jmpr cc_C,0x0bd4c6
0bd4c4  bclr 0xfd44.0xc
0bd4c6  LAB_0bd4c6: jnb 0xfd44.0xc,0x0bd4d6
0bd4ca  movbz r4,0x1844
0bd4ce  neg r4
0bd4d0  mov 0xcd9c,r4
0bd4d4  jmpr cc_UC,0x0bd4f2
0bd4d6  LAB_0bd4d6: movbz r12,0x186e
0bd4da  mov r13,0xcd9c
0bd4de  calls 0x098570
0bd4e2  mov r8,r4
0bd4e4  cmp r8,#0x0
0bd4e6  jmpr cc_SLE,0x0bd4ee
0bd4e8  mov 0xcd9c,0xff1c
0bd4ec  jmpr cc_UC,0x0bd4f2
0bd4ee  LAB_0bd4ee: mov 0xcd9c,r8
0bd4f2  LAB_0bd4f2: mov r4,0xd266
0bd4f6  mov 0xcdb0,r4
0bd4fa  bset 0xfd44.0xb
0bd4fc  jb 0xfd30.0xc,0x0bd504
0bd500  jnb 0xfd30.0xd,0x0bd520
0bd504  LAB_0bd504: mov r4,0x1872
0bd508  mov 0xcc86,r4
0bd50c  jnb 0xfd44.0xc,0x0bd514
0bd510  jmpa cc_UC,0x0bd660
0bd514  LAB_0bd514: mov r5,0x1870
0bd518  mov 0xcd9c,r5
0bd51c  jmpa cc_UC,0x0bd660
0bd520  LAB_0bd520: jb 0xfd24.0xb,0x0bd528
0bd524  jmpa cc_UC,0x0bd654
0bd528  LAB_0bd528: mov r4,0xc92a
0bd52c  cmp r4,0x1e04
0bd530  jmpa cc_ULE,0x0bd654
0bd534  mov r12,#0x1616
0bd538  mov r13,#0x3d
0bd53c  mov r14,0xcdb0
0bd540  calls 0x09749e
0bd544  jnb 0xfd30.0xa,0x0bd5ac
0bd548  movb RL4,0xcb7e
0bd54c  cmpb RL4,#0x0
0bd54e  jmpr cc_NE,0x0bd576
0bd550  mov r12,#0x2a38
0bd554  mov r13,#0x3d
0bd558  calls 0x0975b4
0bd55c  mov r12,r4
0bd55e  sub r12,#0xa0
0bd562  add r12,0xcc88
0bd566  mov r13,#0xff60
0bd56a  mov r14,#0xa0
0bd56e  calls 0x0989e8
0bd572  mov 0xcc86,r4
0bd576  LAB_0bd576: movb RL4,0xcc94
0bd57a  cmpb RL4,#0x0
0bd57c  jmpa cc_NE,0x0bd660
0bd580  jb 0xfd44.0xc,0x0bd660
0bd584  mov r12,#0x2a28
0bd588  mov r13,#0x3d
0bd58c  calls 0x0975b4
0bd590  mov r12,r4
0bd592  sub r12,#0xa0
0bd596  add r12,0xcd9e
0bd59a  mov r13,#0xff60
0bd59e  mov r14,#0xa0
0bd5a2  calls 0x0989e8
0bd5a6  mov 0xcd9c,r4
0bd5aa  jmpr cc_UC,0x0bd660
0bd5ac  LAB_0bd5ac: mov r12,#0x6fb8
0bd5b0  mov r13,0xd198
0bd5b4  calls 0x0982fc
0bd5b8  cmpb RL4,0xe2d7
0bd5bc  jmpr cc_C,0x0bd646
0bd5be  mov r12,#0x6fc0
0bd5c2  mov r13,0xd198
0bd5c6  mov r14,0xcb72
0bd5ca  calls 0x0981a0
0bd5ce  movb RL6,RL4
0bd5d0  movb RL4,0xcb7e
0bd5d4  cmpb RL4,#0x0
0bd5d6  jmpr cc_NE,0x0bd608
0bd5d8  mov r12,#0x2a38
0bd5dc  mov r13,#0x3d
0bd5e0  calls 0x0975b4
0bd5e4  mov r8,r4
0bd5e6  sub r8,#0xa0
0bd5ea  add r8,0xcc8a
0bd5ee  mov r12,r8
0bd5f0  movbz r13,RL6
0bd5f2  calls 0x098e22
0bd5f6  mov r12,r4
0bd5f8  mov r13,#0xff60
0bd5fc  mov r14,#0xa0
0bd600  calls 0x0989e8
0bd604  mov 0xcc86,r4
0bd608  LAB_0bd608: movb RL4,0xcc94
0bd60c  cmpb RL4,#0x0
0bd60e  jmpr cc_NE,0x0bd660
0bd610  jb 0xfd44.0xc,0x0bd660
0bd614  mov r12,#0x2a28
0bd618  mov r13,#0x3d
0bd61c  calls 0x0975b4
0bd620  mov r8,r4
0bd622  sub r8,#0xa0
0bd626  add r8,0xcda0
0bd62a  mov r12,r8
0bd62c  movbz r13,RL6
0bd62e  calls 0x098e22
0bd632  mov r12,r4
0bd634  mov r13,#0xff60
0bd638  mov r14,#0xa0
0bd63c  calls 0x0989e8
0bd640  mov 0xcd9c,r4
0bd644  jmpr cc_UC,0x0bd660
0bd646  LAB_0bd646: movb RL4,0xcb7e
0bd64a  cmpb RL4,#0x0
0bd64c  jmpr cc_NE,0x0bd660
0bd64e  mov 0xcc86,0xff1c
0bd652  jmpr cc_UC,0x0bd660
0bd654  LAB_0bd654: movb RL4,0xcb7e
0bd658  cmpb RL4,#0x0
0bd65a  jmpr cc_NE,0x0bd660
0bd65c  mov 0xcc86,0xff1c
0bd660  LAB_0bd660: mov r4,0xcaa8
0bd664  jnb r4.0x7,0x0bd690
0bd668  movbz r12,0x1864
0bd66c  mov r13,0xcadc
0bd670  calls 0x0984de
0bd674  mov r9,r4
0bd676  cmp r9,#0xff
0bd67a  jmpr cc_ULE,0x0bd684
0bd67c  jmpr cc_UC,0x0bd67e
0bd67e  LAB_0bd67e: mov r4,#0xff
0bd682  jmpr cc_UC,0x0bd686
0bd684  LAB_0bd684: mov r4,r9
0bd686  LAB_0bd686: movb 0xcc8c,RL4
0bd68a  movb 0xcc8d,0xff1c
0bd68e  jmpr cc_UC,0x0bd69a
0bd690  LAB_0bd690: movb 0xcc8c,0xff1e
0bd694  movb RL4,#0x1
0bd696  movb 0xcc8d,RL4
0bd69a  LAB_0bd69a: mov r4,0xcaaa
0bd69e  jnb r4.0x7,0x0bd6ca
0bd6a2  movbz r12,0x1863
0bd6a6  mov r13,0xcade
0bd6aa  calls 0x099016
0bd6ae  mov r9,r4
0bd6b0  cmp r9,#0xff
0bd6b4  jmpr cc_ULE,0x0bd6be
0bd6b6  jmpr cc_UC,0x0bd6b8
0bd6b8  LAB_0bd6b8: mov r4,#0xff
0bd6bc  jmpr cc_UC,0x0bd6c0
0bd6be  LAB_0bd6be: mov r4,r9
0bd6c0  LAB_0bd6c0: movb 0xcda2,RL4
0bd6c4  movb 0xcda3,0xff1c
0bd6c8  jmpr cc_UC,0x0bd6d4
0bd6ca  LAB_0bd6ca: movb 0xcda2,0xff1e
0bd6ce  movb RL4,#0x1
0bd6d0  movb 0xcda3,RL4
0bd6d4  LAB_0bd6d4: movb RL4,0xcb7e
0bd6d8  cmpb RL4,#0x0
0bd6da  jmpr cc_NE,0x0bd700
0bd6dc  mov r12,#0x6fcc
0bd6e0  movbz r13,0xe2c0
0bd6e4  movbz r14,0xe2d4
0bd6e8  calls 0x0978a6
0bd6ec  movb 0xcc8e,RL4
0bd6f0  movbz r12,RL4
0bd6f2  movbz r13,0x19c8
0bd6f6  shl r13,#0x3
0bd6f8  calls 0x098c96
0bd6fc  movb 0xcc8f,RL4
0bd700  LAB_0bd700: movb RL4,0xcc94
0bd704  cmpb RL4,#0x0
0bd706  jmpr cc_NE,0x0bd72c
0bd708  mov r12,#0x6fd8
0bd70c  movbz r13,0xe2c0
0bd710  movbz r14,0xe2d4
0bd714  calls 0x0978a6
0bd718  movb 0xcda5,RL4
0bd71c  movbz r12,RL4
0bd71e  movbz r13,0x19c7
0bd722  shl r13,#0x3
0bd724  calls 0x098c96
0bd728  movb 0xcda4,RL4
0bd72c  LAB_0bd72c: mov r6,[r0+]
0bd72e  mov r8,[r0+]
0bd730  mov r9,[r0+]
0bd732  rets
*/
