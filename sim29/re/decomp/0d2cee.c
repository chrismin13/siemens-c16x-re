// cat_temp_model_1s @ 0d2cee  (1132 bytes)

/* 1 s (task 0x33 0d2a58) 2-zone exhaust manifold (0xD266/0xD25C) & catalyst (0xD260/0xD25E/0xD262)
   thermal model: integrates cum-air 0xD274 against light-off maps 93762/937ce (0xF9E84 smaller in
   Caterham), PT1 tracks EGT 0d31e8 + exotherm */

void cat_temp_model_1s(void)

{
  ushort uVar1;
  byte bVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  ushort uVar6;
  ushort uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  undefined2 uVar10;
  short sVar11;
  short sVar12;
  
  uVar7 = v_eng_state_flags;
  if (((uVar7 & 0x8000) != 0) && (uVar7 = v_eng_state_flags, (uVar7 & 0x100) == 0)) {
    uVar7 = DAT_00fd72;
    if (((uVar7 & 0x1000) == 0) || (uVar7 = DAT_00fd72, (uVar7 & 0x2000) == 0)) {
      uVar7 = v_eng_state_flags;
      if ((uVar7 & 0x2000) == 0) {
        DAT_00e309 = 0x40;
        uVar9 = v_ign_eff_final;
        uVar8 = v_air_maf_pi_ref;
        uVar7 = lib_map2d_u8_x16y16(0x7756,uVar9,uVar8);
        uVar9 = v_air_maf_pi_ref;
        uVar8 = lib_mul_u16_shrn_sat((uVar7 & 0xff) << 6,uVar9,0xe);
        uVar9 = v_cat_cum_air;
        uVar9 = lib_add_sat_u16(uVar9,uVar8);
        v_cat_cum_air = uVar9;
      }
      uVar5 = DAT_00c286;
      uVar5 = lib_step1d_u8_x8(0x776e,uVar5);
      DAT_00e30a = uVar5;
      uVar7 = DAT_00fd72;
      if ((uVar7 & 0x1000) == 0) {
        uVar5 = v_ect_at_start;
        uVar4 = v_iat;
        uVar9 = lib_map2d_u16_x8y8(0x7762,uVar5,uVar4);
        bVar2 = DAT_00e30a;
        bVar3 = DAT_00e30b;
        uVar6 = lib_mul_u16_shrn_sat(uVar9,(ushort)bVar2 * (ushort)bVar3,10);
        uVar7 = v_cat_cum_air;
        uVar1 = v_cat_cum_air;
        if (uVar6 == uVar1 || uVar6 < uVar7) {
          uVar7 = DAT_00fd72;
          DAT_00fd72 = uVar7 | 0x1000;
          uVar5 = v_ect_at_start;
          uVar9 = lib_map1d_u16_x8(0x77be,uVar5);
          DAT_00e4bc = uVar9;
        }
      }
      uVar7 = DAT_00fd72;
      if ((uVar7 & 0x2000) == 0) {
        uVar5 = v_ect_at_start;
        uVar4 = v_iat;
        uVar9 = lib_map2d_u16_x8y8(0x77ce,uVar5,uVar4);
        bVar2 = DAT_00e30a;
        bVar3 = DAT_00e30c;
        uVar6 = lib_mul_u16_shrn_sat(uVar9,(ushort)bVar2 * (ushort)bVar3,10);
        uVar7 = v_cat_cum_air;
        uVar1 = v_cat_cum_air;
        if (uVar6 == uVar1 || uVar6 < uVar7) {
          uVar7 = DAT_00fd72;
          DAT_00fd72 = uVar7 | 0x2000;
          uVar5 = v_ect_at_start;
          uVar9 = lib_map1d_u16_x8(0x77f6,uVar5);
          DAT_00e4be = uVar9;
        }
      }
      uVar7 = DAT_00fd72;
      if (((uVar7 & 0x1000) != 0) && (uVar7 = DAT_00fd72, (uVar7 & 0x2000) != 0)) {
        DAT_00c286 = 0;
      }
    }
    uVar7 = DAT_00fd72;
    if ((uVar7 & 0x1000) == 0) {
      uVar7 = DAT_00d27e;
      uVar7 = lib_add_u16_s16_sat_u16(DAT_0f1fae,(uVar7 >> 2) - 0x210);
      DAT_00d268 = uVar7;
      if (0x7ff0 < uVar7) {
        DAT_00d268 = 0x7ff0;
      }
    }
    else {
      uVar9 = v_ign_eff_final;
      uVar8 = lib_sub_u16_sat_s16(0x8000,uVar9);
      uVar9 = v_tq_act_ind;
      uVar7 = lib_mul_q15_sat(uVar8,uVar9);
      if (uVar7 < 0x8000) {
        bVar2 = v_rpm_u8;
        uVar7 = lib_mul_u16_shr8_sat(uVar7,(ushort)bVar2 << 2);
        if (uVar7 < 0xfd03) {
          DAT_00e4ba = uVar7;
        }
        else {
          DAT_00e4ba = 0xfd03;
        }
      }
      else {
        DAT_00e4ba = 0;
      }
      uVar9 = cat_egt_target_calc();
      DAT_00d268 = uVar9;
    }
    uVar7 = DAT_00fd72;
    if ((uVar7 & 0x8000) == 0) {
      uVar9 = DAT_00d268;
      v_exh_manif_temp = uVar9;
    }
    uVar1 = DAT_00d268;
    uVar7 = v_exh_manif_temp;
    if (uVar1 < uVar7) {
      uVar7 = v_eng_state_flags;
      if (((uVar7 & 0x1000) == 0) && (uVar7 = v_eng_state_flags, (uVar7 & 0x2000) == 0)) {
        uVar9 = v_air_maf_pi_ref;
        uVar9 = lib_map1d_u16_x16(0x77b6,uVar9);
      }
      else {
        uVar7 = v_eng_state_flags;
        uVar9 = DAT_0f18da;
        if ((uVar7 & 0x2000) == 0) {
          uVar9 = DAT_0f18d8;
        }
      }
    }
    else {
      uVar9 = v_air_maf_pi_ref;
      uVar9 = lib_map1d_u16_x16(0x77ae,uVar9);
    }
    sVar12 = DAT_00e4bc;
    if (sVar12 == 0) {
      uVar8 = DAT_00d268;
    }
    else {
      uVar7 = DAT_00fd72;
      if ((uVar7 & 0x1000) != 0) {
        uVar8 = v_air_maf_pi_ref;
        uVar10 = lib_map1d_u16_x16(0x77c6,uVar8);
        uVar8 = DAT_00e4bc;
        uVar8 = lib_sub_sat_u16(uVar8,uVar10);
        DAT_00e4bc = uVar8;
      }
      uVar8 = DAT_00d268;
      uVar10 = DAT_00e4bc;
      uVar8 = lib_sub_sat_u16(uVar8,uVar10);
    }
    uVar10 = v_exh_manif_temp;
    uVar9 = lib_lerp_u16(uVar10,uVar8,uVar9);
    v_exh_manif_temp = uVar9;
    uVar7 = DAT_00fd72;
    if ((uVar7 & 0x2000) == 0) {
      uVar7 = DAT_00d27e;
      uVar7 = lib_add_u16_s16_sat_u16(DAT_0f1fae,(uVar7 >> 2) - 0x210);
      DAT_00d272 = uVar7;
      if (0x7ff0 < uVar7) {
        DAT_00d272 = 0x7ff0;
      }
    }
    else {
      uVar9 = v_lam_target;
      uVar8 = v_air_maf_pi_ref;
      sVar11 = lib_map2d_u16_x16y16(0x77da,uVar9,uVar8);
      sVar12 = v_exh_manif_temp;
      uVar7 = sVar11 + sVar12;
      if (0x7ff0 < uVar7) {
        uVar7 = 0x7ff0;
      }
      DAT_00d272 = uVar7;
    }
    uVar7 = DAT_00fd72;
    if ((uVar7 & 0x8000) == 0) {
      uVar9 = DAT_00d272;
      v_cat_temp_model = uVar9;
      uVar9 = v_air_maf_pi_ref;
      uVar9 = lib_map1d_u16_x16(0x77e6,uVar9);
      uVar7 = DAT_00fd72;
      DAT_00fd72 = uVar7 | 0x8000;
    }
    else {
      uVar1 = DAT_00d272;
      uVar7 = v_cat_temp_model;
      if (uVar1 < uVar7) {
        uVar7 = v_eng_state_flags;
        if (((uVar7 & 0x1000) == 0) && (uVar7 = v_eng_state_flags, (uVar7 & 0x2000) == 0)) {
          uVar9 = v_air_maf_pi_ref;
          uVar9 = lib_map1d_u16_x16(0x77ee,uVar9);
        }
        else {
          uVar7 = v_eng_state_flags;
          uVar9 = DAT_0f18de;
          if ((uVar7 & 0x2000) == 0) {
            uVar9 = DAT_0f18dc;
          }
        }
      }
      else {
        uVar9 = v_air_maf_pi_ref;
        uVar9 = lib_map1d_u16_x16(0x77e6,uVar9);
      }
    }
    sVar12 = DAT_00e4be;
    if (sVar12 == 0) {
      uVar8 = DAT_00d272;
    }
    else {
      uVar7 = DAT_00fd72;
      if ((uVar7 & 0x2000) != 0) {
        uVar8 = v_air_maf_pi_ref;
        uVar10 = lib_map1d_u16_x16(0x77fe,uVar8);
        uVar8 = DAT_00e4be;
        uVar8 = lib_sub_sat_u16(uVar8,uVar10);
        DAT_00e4be = uVar8;
      }
      uVar8 = DAT_00d272;
      uVar10 = DAT_00e4be;
      uVar8 = lib_sub_sat_u16(uVar8,uVar10);
    }
    uVar10 = v_cat_temp_model;
    uVar7 = lib_lerp_u16(uVar10,uVar8,uVar9);
    v_cat_temp_model = uVar7;
    DAT_00d264 = uVar7;
    if (DAT_0f1fc6 < uVar7) {
      uVar7 = DAT_00fd72;
      DAT_00fd72 = uVar7 | 0x4000;
    }
    else {
      uVar7 = DAT_00fd72;
      DAT_00fd72 = uVar7 & 0xbfff;
    }
    uVar9 = v_exh_manif_temp;
    DAT_00d25c = uVar9;
    uVar9 = v_cat_temp_model;
    DAT_00d25e = uVar9;
    uVar7 = DAT_00d264;
    if (uVar7 < 0x3de1) {
      sVar12 = DAT_00d264;
      DAT_00d262 = sVar12 * 4 + 0x840;
    }
    else {
      DAT_00d262 = 0xffff;
    }
    bVar2 = v_amb_temp;
    sVar12 = (ushort)bVar2 * 0xc + -0x300;
    uVar5 = v_vss_kmh;
    uVar9 = v_air_maf_pi_ref;
    uVar5 = lib_map2d_u8_x8y16(0x783a,uVar5,uVar9);
    uVar9 = v_exh_manif_temp;
    uVar9 = lib_sub_sat_s16(uVar9,sVar12);
    uVar9 = lib_mul_s16_u8_shr7_sat(uVar9,uVar5);
    sVar11 = lib_add_sat_s16(uVar9,sVar12);
    if (sVar11 < 0) {
      DAT_00d26e = 0;
    }
    else if (sVar11 < 0x7ff1) {
      DAT_00d26e = sVar11;
    }
    else {
      DAT_00d26e = 0x7ff0;
    }
    uVar1 = DAT_00d26e;
    uVar7 = DAT_00d26c;
    if (uVar1 < uVar7) {
      uVar5 = v_vss_kmh;
      uVar9 = lib_map1d_u16_x8(0x785a,uVar5);
    }
    else {
      uVar5 = v_vss_kmh;
      uVar9 = lib_map1d_u16_x8(0x7852,uVar5);
    }
    uVar8 = DAT_00d26c;
    uVar10 = DAT_00d26e;
    uVar9 = lib_lerp_u16(uVar8,uVar10,uVar9);
    DAT_00d26c = uVar9;
    uVar5 = v_vss_kmh;
    uVar9 = v_air_maf_pi_ref;
    uVar5 = lib_map2d_u8_x8y16(0x7846,uVar5,uVar9);
    uVar9 = v_cat_temp_model;
    uVar9 = lib_sub_sat_s16(uVar9,sVar12);
    uVar9 = lib_mul_s16_u8_shr7_sat(uVar9,uVar5);
    sVar12 = lib_add_sat_s16(uVar9,sVar12);
    if (sVar12 < 0) {
      DAT_00d27a = 0;
    }
    else if (sVar12 < 0x7ff1) {
      DAT_00d27a = sVar12;
    }
    else {
      DAT_00d27a = 0x7ff0;
    }
    uVar1 = DAT_00d27a;
    uVar7 = DAT_00d270;
    if (uVar1 < uVar7) {
      uVar5 = v_vss_kmh;
      uVar9 = lib_map1d_u16_x8(0x786a,uVar5);
    }
    else {
      uVar5 = v_vss_kmh;
      uVar9 = lib_map1d_u16_x8(0x7862,uVar5);
    }
    uVar8 = DAT_00d270;
    uVar10 = DAT_00d27a;
    uVar9 = lib_lerp_u16(uVar8,uVar10,uVar9);
    DAT_00d270 = uVar9;
  }
  return;
}


/* ---- disassembly ----
0d2cee  mov [-r0],r9
0d2cf0  mov [-r0],r8
0d2cf2  mov [-r0],r7
0d2cf4  mov [-r0],r6
0d2cf6  jb 0xfd30.0xf,0x0d2cfe
0d2cfa  jmpa cc_UC,0x0d3150
0d2cfe  LAB_0d2cfe: jnb 0xfd30.0x8,0x0d2d06
0d2d02  jmpa cc_UC,0x0d3150
0d2d06  LAB_0d2d06: jnb 0xfd72.0xc,0x0d2d0e
0d2d0a  jb 0xfd72.0xd,0x0d2de8
0d2d0e  LAB_0d2d0e: jb 0xfd30.0xd,0x0d2d48
0d2d12  movb RL4,#0x40
0d2d16  movb 0xe309,RL4
0d2d1a  mov r12,#0x7756
0d2d1e  mov r13,0xcb0c
0d2d22  mov r14,0xd0da
0d2d26  calls 0x0981a0
0d2d2a  movbz r8,RL4
0d2d2c  shl r8,#0x6
0d2d2e  mov r12,r8
0d2d30  mov r13,0xd0da
0d2d34  mov r14,#0xe
0d2d36  calls 0x098cda
0d2d3a  mov r13,r4
0d2d3c  mov r12,0xd274
0d2d40  calls 0x09854e
0d2d44  mov 0xd274,r4
0d2d48  LAB_0d2d48: mov r12,#0x776e
0d2d4c  movbz r13,0xc286
0d2d50  calls 0x09836c
0d2d54  movb 0xe30a,RL4
0d2d58  jb 0xfd72.0xc,0x0d2d9a
0d2d5c  mov r12,#0x7762
0d2d60  movbz r13,0xe310
0d2d64  movbz r14,0xe311
0d2d68  calls 0x097e3e
0d2d6c  mov r12,r4
0d2d6e  movbz r13,0xe30a
0d2d72  movbz r4,0xe30b
0d2d76  mul r13,r4
0d2d78  mov r13,0xfe0e
0d2d7c  mov r14,#0xa
0d2d7e  calls 0x098cda
0d2d82  cmp r4,0xd274
0d2d86  jmpr cc_UGT,0x0d2d9a
0d2d88  bset 0xfd72.0xc
0d2d8a  mov r12,#0x77be
0d2d8e  movbz r13,0xe310
0d2d92  calls 0x09808a
0d2d96  mov 0xe4bc,r4
0d2d9a  LAB_0d2d9a: jb 0xfd72.0xd,0x0d2ddc
0d2d9e  mov r12,#0x77ce
0d2da2  movbz r13,0xe310
0d2da6  movbz r14,0xe311
0d2daa  calls 0x097e3e
0d2dae  mov r12,r4
0d2db0  movbz r13,0xe30a
0d2db4  movbz r4,0xe30c
0d2db8  mul r13,r4
0d2dba  mov r13,0xfe0e
0d2dbe  mov r14,#0xa
0d2dc0  calls 0x098cda
0d2dc4  cmp r4,0xd274
0d2dc8  jmpr cc_UGT,0x0d2ddc
0d2dca  bset 0xfd72.0xd
0d2dcc  mov r12,#0x77f6
0d2dd0  movbz r13,0xe310
0d2dd4  calls 0x09808a
0d2dd8  mov 0xe4be,r4
0d2ddc  LAB_0d2ddc: jnb 0xfd72.0xc,0x0d2de8
0d2de0  jnb 0xfd72.0xd,0x0d2de8
0d2de4  movb 0xc286,0xff1c
0d2de8  LAB_0d2de8: jnb 0xfd72.0xc,0x0d2e3c
0d2dec  mov r12,#0x8000
0d2df0  mov r13,0xcb0c
0d2df4  calls 0x098ffa
0d2df8  mov r12,r4
0d2dfa  mov r13,0xd3bc
0d2dfe  calls 0x098ca6
0d2e02  mov r8,r4
0d2e04  cmp r8,#0x8000
0d2e08  jmpr cc_NC,0x0d2e2e
0d2e0a  mov r12,r8
0d2e0c  movbz r13,0xe2c0
0d2e10  shl r13,#0x2
0d2e12  calls 0x098df0
0d2e16  mov r8,r4
0d2e18  cmp r8,#0xfd03
0d2e1c  jmpr cc_NC,0x0d2e24
0d2e1e  mov 0xe4ba,r8
0d2e22  jmpr cc_UC,0x0d2e32
0d2e24  LAB_0d2e24: mov r4,#0xfd03
0d2e28  mov 0xe4ba,r4
0d2e2c  jmpr cc_UC,0x0d2e32
0d2e2e  LAB_0d2e2e: mov 0xe4ba,0xff1c
0d2e32  LAB_0d2e32: calls 0x0d31e8
0d2e36  mov 0xd268,r4
0d2e3a  jmpr cc_UC,0x0d2e60
0d2e3c  LAB_0d2e3c: mov r12,0x1fae
0d2e40  mov r13,0xd27e
0d2e44  shr r13,#0x2
0d2e46  sub r13,#0x210
0d2e4a  calls 0x0984de
0d2e4e  mov 0xd268,r4
0d2e52  cmp r4,#0x7ff0
0d2e56  jmpr cc_ULE,0x0d2e60
0d2e58  mov r5,#0x7ff0
0d2e5c  mov 0xd268,r5
0d2e60  LAB_0d2e60: jb 0xfd72.0xf,0x0d2e6c
0d2e64  mov r4,0xd268
0d2e68  mov 0xd266,r4
0d2e6c  LAB_0d2e6c: mov r4,0xd268
0d2e70  cmp r4,0xd266
0d2e74  jmpr cc_C,0x0d2e86
0d2e76  mov r12,#0x77ae
0d2e7a  mov r13,0xd0da
0d2e7e  calls 0x097dbc
0d2e82  mov r9,r4
0d2e84  jmpr cc_UC,0x0d2eac
0d2e86  LAB_0d2e86: jb 0xfd30.0xc,0x0d2e8e
0d2e8a  jnb 0xfd30.0xd,0x0d2e9e
0d2e8e  LAB_0d2e8e: jnb 0xfd30.0xd,0x0d2e98
0d2e92  mov r9,0x18da
0d2e96  jmpr cc_UC,0x0d2eac
0d2e98  LAB_0d2e98: mov r9,0x18d8
0d2e9c  jmpr cc_UC,0x0d2eac
0d2e9e  LAB_0d2e9e: mov r12,#0x77b6
0d2ea2  mov r13,0xd0da
0d2ea6  calls 0x097dbc
0d2eaa  mov r9,r4
0d2eac  LAB_0d2eac: mov r4,0xe4bc
0d2eb0  cmp r4,#0x0
0d2eb2  jmpr cc_NE,0x0d2eba
0d2eb4  mov r8,0xd268
0d2eb8  jmpr cc_UC,0x0d2ee6
0d2eba  LAB_0d2eba: jnb 0xfd72.0xc,0x0d2ed8
0d2ebe  mov r12,#0x77c6
0d2ec2  mov r13,0xd0da
0d2ec6  calls 0x097dbc
0d2eca  mov r13,r4
0d2ecc  mov r12,0xe4bc
0d2ed0  calls 0x09909e
0d2ed4  mov 0xe4bc,r4
0d2ed8  LAB_0d2ed8: mov r12,0xd268
0d2edc  mov r13,0xe4bc
0d2ee0  calls 0x09909e
0d2ee4  mov r8,r4
0d2ee6  LAB_0d2ee6: mov r12,0xd266
0d2eea  mov r13,r8
0d2eec  mov r14,r9
0d2eee  calls 0x098580
0d2ef2  mov 0xd266,r4
0d2ef6  jnb 0xfd72.0xd,0x0d2f20
0d2efa  mov r12,#0x77da
0d2efe  mov r13,0xd022
0d2f02  mov r14,0xd0da
0d2f06  calls 0x09778e
0d2f0a  mov r8,r4
0d2f0c  add r8,0xd266
0d2f10  cmp r8,#0x7ff0
0d2f14  jmpr cc_ULE,0x0d2f1a
0d2f16  mov r8,#0x7ff0
0d2f1a  LAB_0d2f1a: mov 0xd272,r8
0d2f1e  jmpr cc_UC,0x0d2f44
0d2f20  LAB_0d2f20: mov r12,0x1fae
0d2f24  mov r13,0xd27e
0d2f28  shr r13,#0x2
0d2f2a  sub r13,#0x210
0d2f2e  calls 0x0984de
0d2f32  mov 0xd272,r4
0d2f36  cmp r4,#0x7ff0
0d2f3a  jmpr cc_ULE,0x0d2f44
0d2f3c  mov r5,#0x7ff0
0d2f40  mov 0xd272,r5
0d2f44  LAB_0d2f44: jb 0xfd72.0xf,0x0d2f62
0d2f48  mov r4,0xd272
0d2f4c  mov 0xd260,r4
0d2f50  mov r12,#0x77e6
0d2f54  mov r13,0xd0da
0d2f58  calls 0x097dbc
0d2f5c  mov r9,r4
0d2f5e  bset 0xfd72.0xf
0d2f60  jmpr cc_UC,0x0d2fa2
0d2f62  LAB_0d2f62: mov r4,0xd272
0d2f66  cmp r4,0xd260
0d2f6a  jmpr cc_C,0x0d2f7c
0d2f6c  mov r12,#0x77e6
0d2f70  mov r13,0xd0da
0d2f74  calls 0x097dbc
0d2f78  mov r9,r4
0d2f7a  jmpr cc_UC,0x0d2fa2
0d2f7c  LAB_0d2f7c: jb 0xfd30.0xc,0x0d2f84
0d2f80  jnb 0xfd30.0xd,0x0d2f94
0d2f84  LAB_0d2f84: jnb 0xfd30.0xd,0x0d2f8e
0d2f88  mov r9,0x18de
0d2f8c  jmpr cc_UC,0x0d2fa2
0d2f8e  LAB_0d2f8e: mov r9,0x18dc
0d2f92  jmpr cc_UC,0x0d2fa2
0d2f94  LAB_0d2f94: mov r12,#0x77ee
0d2f98  mov r13,0xd0da
0d2f9c  calls 0x097dbc
0d2fa0  mov r9,r4
0d2fa2  LAB_0d2fa2: mov r4,0xe4be
0d2fa6  cmp r4,#0x0
0d2fa8  jmpr cc_NE,0x0d2fb0
0d2faa  mov r8,0xd272
0d2fae  jmpr cc_UC,0x0d2fdc
0d2fb0  LAB_0d2fb0: jnb 0xfd72.0xd,0x0d2fce
0d2fb4  mov r12,#0x77fe
0d2fb8  mov r13,0xd0da
0d2fbc  calls 0x097dbc
0d2fc0  mov r13,r4
0d2fc2  mov r12,0xe4be
0d2fc6  calls 0x09909e
0d2fca  mov 0xe4be,r4
0d2fce  LAB_0d2fce: mov r12,0xd272
0d2fd2  mov r13,0xe4be
0d2fd6  calls 0x09909e
0d2fda  mov r8,r4
0d2fdc  LAB_0d2fdc: mov r12,0xd260
0d2fe0  mov r13,r8
0d2fe2  mov r14,r9
0d2fe4  calls 0x098580
0d2fe8  mov r8,r4
0d2fea  mov 0xd260,r4
0d2fee  mov 0xd264,r8
0d2ff2  cmp r8,0x1fc6
0d2ff6  jmpr cc_ULE,0x0d2ffc
0d2ff8  bset 0xfd72.0xe
0d2ffa  jmpr cc_UC,0x0d2ffe
0d2ffc  LAB_0d2ffc: bclr 0xfd72.0xe
0d2ffe  LAB_0d2ffe: mov r4,0xd266
0d3002  mov 0xd25c,r4
0d3006  mov r5,0xd260
0d300a  mov 0xd25e,r5
0d300e  mov r2,0xd264
0d3012  cmp r2,#0x3de0
0d3016  jmpr cc_ULE,0x0d301e
0d3018  mov 0xd262,0xff1e
0d301c  jmpr cc_UC,0x0d302c
0d301e  LAB_0d301e: mov r4,0xd264
0d3022  shl r4,#0x2
0d3024  add r4,#0x840
0d3028  mov 0xd262,r4
0d302c  LAB_0d302c: movbz r4,0xe02f
0d3030  mov r6,r4
0d3032  shl r6,#0x2
0d3034  sub r6,r4
0d3036  shl r6,#0x2
0d3038  sub r6,#0x300
0d303c  mov r12,#0x783a
0d3040  movbz r13,0xe39e
0d3044  mov r14,0xd0da
0d3048  calls 0x097a54
0d304c  movbz r4,RL4
0d304e  mov [-r0],r4
0d3050  mov r12,0xd266
0d3054  mov r13,r6
0d3056  calls 0x09904a
0d305a  mov r12,r4
0d305c  mov r13,[r0+]
0d305e  calls 0x098ab8
0d3062  mov r12,r4
0d3064  mov r13,r6
0d3066  calls 0x0984b2
0d306a  mov r7,r4
0d306c  cmp r7,#0x0
0d306e  jmpr cc_SGE,0x0d3076
0d3070  mov 0xd26e,0xff1c
0d3074  jmpr cc_UC,0x0d308c
0d3076  LAB_0d3076: cmp r7,#0x7ff0
0d307a  jmpr cc_SLE,0x0d3086
0d307c  mov r4,#0x7ff0
0d3080  mov 0xd26e,r4
0d3084  jmpr cc_UC,0x0d308c
0d3086  LAB_0d3086: mov r4,r7
0d3088  mov 0xd26e,r4
0d308c  LAB_0d308c: mov r4,0xd26e
0d3090  cmp r4,0xd26c
0d3094  jmpr cc_C,0x0d30a6
0d3096  mov r12,#0x7852
0d309a  movbz r13,0xe39e
0d309e  calls 0x09808a
0d30a2  mov r8,r4
0d30a4  jmpr cc_UC,0x0d30b4
0d30a6  LAB_0d30a6: mov r12,#0x785a
0d30aa  movbz r13,0xe39e
0d30ae  calls 0x09808a
0d30b2  mov r8,r4
0d30b4  LAB_0d30b4: mov r12,0xd26c
0d30b8  mov r13,0xd26e
0d30bc  mov r14,r8
0d30be  calls 0x098580
0d30c2  mov 0xd26c,r4
0d30c6  mov r12,#0x7846
0d30ca  movbz r13,0xe39e
0d30ce  mov r14,0xd0da
0d30d2  calls 0x097a54
0d30d6  movbz r4,RL4
0d30d8  mov [-r0],r4
0d30da  mov r12,0xd260
0d30de  mov r13,r6
0d30e0  calls 0x09904a
0d30e4  mov r12,r4
0d30e6  mov r13,[r0+]
0d30e8  calls 0x098ab8
0d30ec  mov r12,r4
0d30ee  mov r13,r6
0d30f0  calls 0x0984b2
0d30f4  mov r7,r4
0d30f6  cmp r7,#0x0
0d30f8  jmpr cc_SGE,0x0d3100
0d30fa  mov 0xd27a,0xff1c
0d30fe  jmpr cc_UC,0x0d3116
0d3100  LAB_0d3100: cmp r7,#0x7ff0
0d3104  jmpr cc_SLE,0x0d3110
0d3106  mov r4,#0x7ff0
0d310a  mov 0xd27a,r4
0d310e  jmpr cc_UC,0x0d3116
0d3110  LAB_0d3110: mov r4,r7
0d3112  mov 0xd27a,r4
0d3116  LAB_0d3116: mov r4,0xd27a
0d311a  cmp r4,0xd270
0d311e  jmpr cc_C,0x0d3130
0d3120  mov r12,#0x7862
0d3124  movbz r13,0xe39e
0d3128  calls 0x09808a
0d312c  mov r8,r4
0d312e  jmpr cc_UC,0x0d313e
0d3130  LAB_0d3130: mov r12,#0x786a
0d3134  movbz r13,0xe39e
0d3138  calls 0x09808a
0d313c  mov r8,r4
0d313e  LAB_0d313e: mov r12,0xd270
0d3142  mov r13,0xd27a
0d3146  mov r14,r8
0d3148  calls 0x098580
0d314c  mov 0xd270,r4
0d3150  LAB_0d3150: mov r6,[r0+]
0d3152  mov r7,[r0+]
0d3154  mov r8,[r0+]
0d3156  mov r9,[r0+]
0d3158  rets
*/
