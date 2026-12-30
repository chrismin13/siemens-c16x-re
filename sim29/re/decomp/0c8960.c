// air_charge_to_throttle @ 0c8960  (724 bytes)

/* 10 ms task 0x10 (0d2840, 724B): inverse air-path model turning v_tq_air_charge_sp (0xD3E2) into
   throttle setpoint 0xD0AA via psi (0xFAD2A/0xFAE2A), near-WOT area boost 0xD0A8 (0xFDB6E), area
   PT1 (0xF7102), 20x20 inverse map 0xFDD86, WOT clamp 0xFE0A6 (or override 0xF206C when 0xF22BE=1
   on Caterham) */

void air_charge_to_throttle(void)

{
  undefined1 uVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  short sVar6;
  ushort uVar7;
  ushort uVar8;
  
  uVar4 = v_tq_air_charge_sp;
  sVar6 = v_rpm_u16;
  uVar3 = lib_muldiv_u16_rnd_sat(uVar4,sVar6 << 2,0xc000);
  DAT_00d0ae = uVar3;
  uVar7 = v_air_ve_offset;
  uVar4 = v_air_ve_slope;
  uVar3 = lib_div_u32_u16_rnd_sat
                    ((uVar3 + uVar7) * 0x800,(ushort)CARRY2(uVar3,uVar7) << 0xb | uVar3 + uVar7 >> 5
                     ,uVar4);
  uVar7 = v_air_p_upstream;
  if (uVar7 <= uVar3) {
    uVar4 = v_air_p_upstream;
    uVar3 = lib_sub_sat_u16(uVar4,DAT_0f1d56);
  }
  DAT_00d0b0 = uVar3;
  uVar4 = v_air_p_upstream;
  uVar3 = lib_div_shl16_rnd_sat(uVar3,uVar4);
  uVar7 = DAT_0f1d4c;
  if (uVar3 <= DAT_0f1d4c) {
    uVar7 = uVar3;
  }
  DAT_00d0b2 = uVar7;
  lib_axis_set_a_u16(0x1492,0x3d,uVar7);
  uVar1 = DAT_00cc90;
  lib_axis_set_b_u8(0xf32,0x3d,uVar1);
  uVar4 = lib_split2d_u16(0x2e2a,0x3e);
  uVar4 = lib_mul_u16_shr16(uVar4,uVar7);
  uVar5 = lib_split2d_u16(0x2d2a,0x3e);
  uVar5 = lib_sub_sat_u16(uVar5,uVar4);
  DAT_00d0b4 = uVar5;
  uVar4 = v_air_p_upstream;
  uVar5 = lib_mul_u16_shr16(uVar4,uVar5);
  uVar4 = v_air_thr_temp_fac;
  uVar5 = lib_mul_u16_shr16(uVar5,uVar4);
  uVar4 = DAT_00d0ae;
  uVar7 = DAT_00c990;
  uVar4 = lib_sub_sat_u16(uVar4,uVar7 >> 8);
  uVar4 = lib_muldiv_u16_rnd_sat(uVar4,0x40,uVar5);
  v_thr_area_req_raw = uVar4;
  sVar6 = v_tq_damped_ind;
  if (sVar6 == 0) {
    uVar4 = 0;
  }
  else {
    uVar5 = v_tq_damped_ind;
    uVar4 = v_tq_target_ind;
    uVar4 = lib_div_shl16_rnd_sat(uVar5,uVar4);
  }
  uVar5 = v_tq_demand_lim;
  uVar4 = lib_mul_u16_shr16(uVar4,uVar5);
  DAT_00d0b6 = uVar4;
  uVar4 = v_tq_air_res_req;
  uVar5 = v_tq_coord_air;
  sVar6 = lib_sub_sat_s16(uVar4,uVar5);
  if (sVar6 < DAT_0f20d0) {
    uVar7 = v_air_flags;
    v_air_flags = uVar7 & 0xffbf;
  }
  if (DAT_0f20d2 < sVar6) {
    uVar7 = v_air_flags;
    v_air_flags = uVar7 | 0x40;
  }
  uVar7 = v_air_flags;
  if ((uVar7 & 0x40) == 0) {
    uVar4 = DAT_00d0b6;
    lib_axis_set_a_u16(0xf6c,0x3d,uVar4);
    uVar4 = v_rpm_u16;
    lib_axis_set_b_u16(0x1454,0x3d,uVar4);
    uVar5 = lib_split2d_u16((short)&DAT_0f1b6e,0x3f);
    uVar4 = v_thr_wot_area_boost;
    uVar7 = lib_sub_sat_u16(uVar5,uVar4);
    if (DAT_0f1828 < uVar7) {
      uVar4 = v_thr_wot_area_boost;
      uVar4 = lib_add_sat_u16(uVar4,DAT_0f1828);
      v_thr_wot_area_boost = uVar4;
    }
    else {
      v_thr_wot_area_boost = uVar5;
    }
  }
  else {
    v_thr_wot_area_boost = 0;
  }
  uVar5 = v_thr_area_req_raw;
  uVar4 = v_thr_wot_area_boost;
  uVar4 = lib_add_sat_u16(uVar5,uVar4);
  DAT_00d0b8 = uVar4;
  uVar8 = DAT_00d0b2;
  uVar7 = v_air_pratio;
  uVar3 = v_air_pratio;
  if (uVar8 != uVar3 && uVar7 <= uVar8) {
    uVar8 = v_air_pratio;
  }
  lib_axis_set_a_u16(0x87c,0x3d,uVar8);
  sVar6 = lib_split1d_u8(0x3102,0x3d);
  uVar5 = v_thr_area_req_filt;
  uVar4 = DAT_00d0b8;
  uVar5 = lib_lerp_u16(uVar5,uVar4,sVar6 << 8);
  v_thr_area_req_filt = uVar5;
  uVar4 = v_air_area_add_nvm;
  uVar7 = lib_sub_u16_s16_sat_u16(uVar5,uVar4);
  sVar6 = v_air_area_mult_w;
  sVar2 = v_air_pi_int_filt;
  uVar4 = lib_div_shl16_rnd_sat(uVar7 >> 1,(sVar6 >> 1) + (sVar2 >> 1) + -0x8000);
  DAT_00d0ba = uVar4;
  uVar4 = v_rpm_u16;
  lib_axis_set_a_u16(0x11e0,0x3d,uVar4);
  uVar4 = DAT_00d0ba;
  lib_axis_set_b_u16(0xa0,0x3d,uVar4);
  uVar4 = lib_split2d_u16(0x1d86,0x3f);
  v_thr_ang_raw = uVar4;
  uVar1 = v_rpm_u8;
  lib_axis_set_a_u8(0x129f,0x3d,uVar1);
  uVar4 = v_tq_air_charge_sp;
  lib_axis_set_b_u16(0x486,0x3d,uVar4);
  uVar4 = lib_split2d_u16((short)&DAT_0f20a6,0x3f);
  v_thr_ang_wot_lim = uVar4;
  if (c_thr_sp_override_en == '\0') {
    uVar7 = DAT_00fdaa;
    if (((uVar7 & 0x1000) == 0) && (uVar7 = v_eng_state_flags, (uVar7 & 0x100) == 0)) {
      uVar1 = v_rpm_u8;
      lib_axis_set_a_u8(0x129f,0x3d,uVar1);
      uVar8 = lib_split1d_u16((short)&DAT_0f1caa,0x3f);
      uVar7 = v_thr_ang_raw;
      uVar3 = v_thr_ang_raw;
      if (uVar8 != uVar3 && uVar7 <= uVar8) {
        uVar8 = v_thr_ang_raw;
      }
      v_thr_ang_sp = uVar8;
    }
    else {
      uVar7 = v_thr_ang_raw;
      uVar3 = v_thr_ang_wot_lim;
      if (uVar7 < uVar3) {
        uVar4 = v_thr_ang_raw;
      }
      else {
        uVar4 = v_thr_ang_wot_lim;
      }
      v_thr_ang_sp = uVar4;
    }
  }
  else {
    v_thr_ang_sp = DAT_0f206c;
  }
  return;
}


/* ---- disassembly ----
0c8960  mov [-r0],r9
0c8962  mov [-r0],r8
0c8964  mov r12,0xd3e2
0c8968  mov r13,0xd198
0c896c  shl r13,#0x2
0c896e  mov r14,#0xc000
0c8972  calls 0x098794
0c8976  mov 0xd0ae,r4
0c897a  mov r5,#0x0
0c897c  mov r12,r4
0c897e  mov r13,r5
0c8980  mov r4,0xd0a4
0c8984  add r12,r4
0c8986  addc r13,r5
0c8988  mov r2,r12
0c898a  shl r12,#0xb
0c898c  shl r13,#0xb
0c898e  shr r2,#0x5
0c8990  or r13,r2
0c8992  mov r14,0xd0a6
0c8996  calls 0x09888e
0c899a  mov r9,r4
0c899c  cmp r9,0xd0d6
0c89a0  jmpr cc_C,0x0c89b0
0c89a2  mov r12,0xd0d6
0c89a6  mov r13,0x1d56
0c89aa  calls 0x09909e
0c89ae  mov r9,r4
0c89b0  LAB_0c89b0: mov 0xd0b0,r9
0c89b4  mov r12,r9
0c89b6  mov r13,0xd0d6
0c89ba  calls 0x098770
0c89be  mov r9,r4
0c89c0  cmp r9,0x1d4c
0c89c4  jmpr cc_ULE,0x0c89ca
0c89c6  mov r9,0x1d4c
0c89ca  LAB_0c89ca: mov 0xd0b2,r9
0c89ce  mov r12,#0x1492
0c89d2  mov r13,#0x3d
0c89d6  mov r14,r9
0c89d8  calls 0x09749e
0c89dc  mov r12,#0xf32
0c89e0  mov r13,#0x3d
0c89e4  movbz r14,0xcc90
0c89e8  calls 0x09738c
0c89ec  mov r12,#0x2e2a
0c89f0  mov r13,#0x3e
0c89f4  calls 0x0974f2
0c89f8  mov r12,r4
0c89fa  mov r13,r9
0c89fc  calls 0x098c20
0c8a00  mov [-r0],r4
0c8a02  mov r12,#0x2d2a
0c8a06  mov r13,#0x3e
0c8a0a  calls 0x0974f2
0c8a0e  mov r12,r4
0c8a10  mov r13,[r0+]
0c8a12  calls 0x09909e
0c8a16  mov 0xd0b4,r4
0c8a1a  mov r12,0xd0d6
0c8a1e  mov r13,r4
0c8a20  calls 0x098c20
0c8a24  mov r12,r4
0c8a26  mov r13,0xd04e
0c8a2a  calls 0x098c20
0c8a2e  mov [-r0],r4
0c8a30  mov r12,0xd0ae
0c8a34  mov r13,0xc990
0c8a38  shr r13,#0x8
0c8a3a  calls 0x09909e
0c8a3e  mov r12,r4
0c8a40  mov r13,#0x40
0c8a44  mov r14,[r0+]
0c8a46  calls 0x098794
0c8a4a  mov 0xd0ac,r4
0c8a4e  mov r5,0xd3d2
0c8a52  cmp r5,#0x0
0c8a54  jmpr cc_NE,0x0c8a5a
0c8a56  mov r9,#0x0
0c8a58  jmpr cc_UC,0x0c8a68
0c8a5a  LAB_0c8a5a: mov r12,0xd3d2
0c8a5e  mov r13,0xd3b8
0c8a62  calls 0x098770
0c8a66  mov r9,r4
0c8a68  LAB_0c8a68: mov r12,r9
0c8a6a  mov r13,0xd3ba
0c8a6e  calls 0x098c20
0c8a72  mov 0xd0b6,r4
0c8a76  mov r12,0xd3f4
0c8a7a  mov r13,0xd3f6
0c8a7e  calls 0x09904a
0c8a82  mov r8,r4
0c8a84  cmp r8,0x20d0
0c8a88  jmpr cc_SGE,0x0c8a8c
0c8a8a  bclr 0xfd4e.0x6
0c8a8c  LAB_0c8a8c: cmp r8,0x20d2
0c8a90  jmpr cc_SLE,0x0c8a94
0c8a92  bset 0xfd4e.0x6
0c8a94  LAB_0c8a94: jb 0xfd4e.0x6,0x0c8aee
0c8a98  mov r12,#0xf6c
0c8a9c  mov r13,#0x3d
0c8aa0  mov r14,0xd0b6
0c8aa4  calls 0x09749e
0c8aa8  mov r12,#0x1454
0c8aac  mov r13,#0x3d
0c8ab0  mov r14,0xd198
0c8ab4  calls 0x097440
0c8ab8  mov r12,#0x1b6e
0c8abc  mov r13,#0x3f
0c8ac0  calls 0x0974f2
0c8ac4  mov r9,r4
0c8ac6  mov r12,r9
0c8ac8  mov r13,0xd0a8
0c8acc  calls 0x09909e
0c8ad0  cmp r4,0x1828
0c8ad4  jmpr cc_ULE,0x0c8ae8
0c8ad6  mov r12,0xd0a8
0c8ada  mov r13,0x1828
0c8ade  calls 0x09854e
0c8ae2  mov 0xd0a8,r4
0c8ae6  jmpr cc_UC,0x0c8af2
0c8ae8  LAB_0c8ae8: mov 0xd0a8,r9
0c8aec  jmpr cc_UC,0x0c8af2
0c8aee  LAB_0c8aee: mov 0xd0a8,0xff1c
0c8af2  LAB_0c8af2: mov r12,0xd0ac
0c8af6  mov r13,0xd0a8
0c8afa  calls 0x09854e
0c8afe  mov 0xd0b8,r4
0c8b02  mov r9,0xd0b2
0c8b06  cmp r9,0xd058
0c8b0a  jmpr cc_ULE,0x0c8b10
0c8b0c  mov r9,0xd058
0c8b10  LAB_0c8b10: mov r12,#0x87c
0c8b14  mov r13,#0x3d
0c8b18  mov r14,r9
0c8b1a  calls 0x09749e
0c8b1e  mov r12,#0x3102
0c8b22  mov r13,#0x3d
0c8b26  calls 0x0975ec
0c8b2a  movbz r14,RL4
0c8b2c  shl r14,#0x8
0c8b2e  mov r12,0xd0bc
0c8b32  mov r13,0xd0b8
0c8b36  calls 0x098580
0c8b3a  mov 0xd0bc,r4
0c8b3e  mov r12,r4
0c8b40  mov r13,0xc33a
0c8b44  calls 0x099016
0c8b48  mov r12,r4
0c8b4a  shr r12,#0x1
0c8b4c  mov r13,0xc340
0c8b50  ashr r13,#0x1
0c8b52  mov r4,0xd082
0c8b56  ashr r4,#0x1
0c8b58  add r13,r4
0c8b5a  add r13,#0x8000
0c8b5e  calls 0x098770
0c8b62  mov 0xd0ba,r4
0c8b66  mov r12,#0x11e0
0c8b6a  mov r13,#0x3d
0c8b6e  mov r14,0xd198
0c8b72  calls 0x09749e
0c8b76  mov r12,#0xa0
0c8b7a  mov r13,#0x3d
0c8b7e  mov r14,0xd0ba
0c8b82  calls 0x097440
0c8b86  mov r12,#0x1d86
0c8b8a  mov r13,#0x3f
0c8b8e  calls 0x0974f2
0c8b92  mov 0xd0be,r4
0c8b96  mov r12,#0x129f
0c8b9a  mov r13,#0x3d
0c8b9e  movbz r14,0xe2c0
0c8ba2  calls 0x0973ea
0c8ba6  mov r12,#0x486
0c8baa  mov r13,#0x3d
0c8bae  mov r14,0xd3e2
0c8bb2  calls 0x097440
0c8bb6  mov r12,#0x20a6
0c8bba  mov r13,#0x3f
0c8bbe  calls 0x0974f2
0c8bc2  mov 0xd0c0,r4
0c8bc6  movb RL4,0x22be
0c8bca  cmpb RL4,#0x0
0c8bcc  jmpr cc_EQ,0x0c8bd8
0c8bce  mov r4,0x206c
0c8bd2  mov 0xd0aa,r4
0c8bd6  jmpr cc_UC,0x0c8c2e
0c8bd8  LAB_0c8bd8: jb 0xfdaa.0xc,0x0c8c14
0c8bdc  jb 0xfd30.0x8,0x0c8c14
0c8be0  mov r12,#0x129f
0c8be4  mov r13,#0x3d
0c8be8  movbz r14,0xe2c0
0c8bec  calls 0x0973ea
0c8bf0  mov r12,#0x1caa
0c8bf4  mov r13,#0x3f
0c8bf8  calls 0x0975b4
0c8bfc  mov r9,r4
0c8bfe  cmp r9,0xd0be
0c8c02  jmpr cc_ULE,0x0c8c0c
0c8c04  jmpr cc_UC,0x0c8c06
0c8c06  LAB_0c8c06: mov r4,0xd0be
0c8c0a  jmpr cc_UC,0x0c8c0e
0c8c0c  LAB_0c8c0c: mov r4,r9
0c8c0e  LAB_0c8c0e: mov 0xd0aa,r4
0c8c12  jmpr cc_UC,0x0c8c2e
0c8c14  LAB_0c8c14: mov r4,0xd0be
0c8c18  cmp r4,0xd0c0
0c8c1c  jmpr cc_NC,0x0c8c26
0c8c1e  jmpr cc_UC,0x0c8c20
0c8c20  LAB_0c8c20: mov r4,0xd0be
0c8c24  jmpr cc_UC,0x0c8c2a
0c8c26  LAB_0c8c26: mov r4,0xd0c0
0c8c2a  LAB_0c8c2a: mov 0xd0aa,r4
0c8c2e  LAB_0c8c2e: mov r8,[r0+]
0c8c30  mov r9,[r0+]
0c8c32  rets
*/
