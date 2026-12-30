// knk_trans_and_final_retard @ 0c1e72  (976 bytes)

/* Proactive load-gradient transient spark retard state machine (0..27 counts = 0..10.125 degCA ->
   0xE21E) and final per-cyl signed retard 0xE1FA[0..3] */

void knk_trans_and_final_retard(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  char cVar6;
  byte bVar7;
  byte bVar8;
  short sVar9;
  ushort unaff_r7;
  ushort uVar10;
  
  cVar6 = v_knk_trans_state;
  if (cVar6 == '\0') {
    uVar5 = v_rpm_u8;
    lib_axis_idx_a_u8(0x12f2,0x3d,uVar5);
    sVar9 = lib_split1d_step_u16(0x1e6a,0x3d);
    sVar1 = v_air_thr_rate;
    sVar2 = v_air_thr_rate;
    if (sVar9 == sVar2 || sVar9 - sVar2 < 0 != SBORROW2(sVar9,sVar1)) {
      v_knk_trans_state = 1;
      uVar5 = v_rpm_u8;
      lib_axis_idx_a_u8(0x12f2,0x3d,uVar5);
      uVar5 = v_air_charge._1_1_;
      lib_axis_idx_b_u8(0x361,0x3d,uVar5);
      uVar4 = lib_split2d_step_u8((short)&DAT_0f197e,0x3d);
      uVar5 = v_iat;
      lib_axis_idx_a_u8(0x2a5,0x3d,uVar5);
      uVar5 = lib_split1d_step_u8((short)&c_fan_hw_mode,0x3d);
      uVar5 = lib_mul_u8_shr8(uVar4,uVar5);
      v_knk_trans_ret = uVar5;
    }
  }
  else if (cVar6 == '\x01') {
    uVar5 = v_rpm_u8;
    lib_axis_idx_a_u8(0x12f2,0x3d,uVar5);
    uVar5 = v_air_charge._1_1_;
    lib_axis_idx_b_u8(0x361,0x3d,uVar5);
    uVar4 = lib_split2d_step_u8((short)&DAT_0f197e,0x3d);
    uVar5 = v_iat;
    lib_axis_idx_a_u8(0x2a5,0x3d,uVar5);
    uVar5 = lib_split1d_step_u8((short)&c_fan_hw_mode,0x3d);
    bVar8 = lib_mul_u8_shr8(uVar4,uVar5);
    uVar5 = v_rpm_u8;
    lib_axis_idx_a_u8(0x12f2,0x3d,uVar5);
    sVar9 = lib_split1d_step_u16(0x1e6a,0x3d);
    sVar1 = v_air_thr_rate;
    sVar2 = v_air_thr_rate;
    if ((sVar9 == sVar2 || sVar9 - sVar2 < 0 != SBORROW2(sVar9,sVar1)) &&
       (bVar7 = v_knk_trans_ret, bVar7 <= bVar8)) {
      v_knk_trans_ret = bVar8;
    }
    else {
      uVar5 = v_rpm_u8;
      lib_axis_idx_a_u8(0x12f2,0x3d,uVar5);
      cVar6 = lib_split1d_step_u8((short)&c_app1_pwm_min_norm,0x3d);
      DAT_00e21f = cVar6;
      if (cVar6 == '\0') {
        bVar8 = v_knk_trans_ret;
        if (c_knk_trans_ramp_step < bVar8) {
          v_knk_trans_state = 3;
          v_knk_trans_ret = bVar8 - c_knk_trans_ramp_step;
        }
        else {
          v_knk_trans_state = 0;
          v_knk_trans_ret = 0;
        }
      }
      else {
        v_knk_trans_state = 2;
        DAT_00e21f = cVar6 + -1;
      }
    }
  }
  else if (cVar6 == '\x02') {
    uVar5 = v_rpm_u8;
    lib_axis_idx_a_u8(0x12f2,0x3d,uVar5);
    uVar5 = v_air_charge._1_1_;
    lib_axis_idx_b_u8(0x361,0x3d,uVar5);
    uVar4 = lib_split2d_step_u8((short)&DAT_0f197e,0x3d);
    uVar5 = v_iat;
    lib_axis_idx_a_u8(0x2a5,0x3d,uVar5);
    uVar5 = lib_split1d_step_u8((short)&c_fan_hw_mode,0x3d);
    bVar7 = lib_mul_u8_shr8(uVar4,uVar5);
    bVar8 = v_knk_trans_ret;
    if (bVar8 <= bVar7) {
      uVar5 = v_rpm_u8;
      lib_axis_idx_a_u8(0x12f2,0x3d,uVar5);
      sVar9 = lib_split1d_step_u16(0x1e6a,0x3d);
      sVar1 = v_air_thr_rate;
      sVar2 = v_air_thr_rate;
      if (sVar9 == sVar2 || sVar9 - sVar2 < 0 != SBORROW2(sVar9,sVar1)) {
        v_knk_trans_state = 1;
        v_knk_trans_ret = bVar7;
        goto LAB_0c216a;
      }
    }
    cVar6 = DAT_00e21f;
    if (cVar6 == '\0') {
      bVar8 = v_knk_trans_ret;
      if (c_knk_trans_ramp_step < bVar8) {
        v_knk_trans_state = 3;
        v_knk_trans_ret = bVar8 - c_knk_trans_ramp_step;
      }
      else {
        v_knk_trans_state = 0;
        v_knk_trans_ret = 0;
      }
    }
    else {
      cVar6 = DAT_00e21f;
      DAT_00e21f = cVar6 + -1;
    }
  }
  else if (cVar6 == '\x03') {
    uVar5 = v_rpm_u8;
    lib_axis_idx_a_u8(0x12f2,0x3d,uVar5);
    uVar5 = v_air_charge._1_1_;
    lib_axis_idx_b_u8(0x361,0x3d,uVar5);
    uVar4 = lib_split2d_step_u8((short)&DAT_0f197e,0x3d);
    uVar5 = v_iat;
    lib_axis_idx_a_u8(0x2a5,0x3d,uVar5);
    uVar5 = lib_split1d_step_u8((short)&c_fan_hw_mode,0x3d);
    bVar7 = lib_mul_u8_shr8(uVar4,uVar5);
    bVar8 = v_knk_trans_ret;
    if (bVar8 <= bVar7) {
      uVar5 = v_rpm_u8;
      lib_axis_idx_a_u8(0x12f2,0x3d,uVar5);
      sVar9 = lib_split1d_step_u16(0x1e6a,0x3d);
      sVar1 = v_air_thr_rate;
      sVar2 = v_air_thr_rate;
      if (sVar9 == sVar2 || sVar9 - sVar2 < 0 != SBORROW2(sVar9,sVar1)) {
        v_knk_trans_state = 1;
        v_knk_trans_ret = bVar7;
        goto LAB_0c216a;
      }
    }
    bVar8 = v_knk_trans_ret;
    if (c_knk_trans_ramp_step < bVar8) {
      cVar6 = v_knk_trans_ret;
      v_knk_trans_ret = cVar6 - c_knk_trans_ramp_step;
    }
    else {
      v_knk_trans_state = 0;
      v_knk_trans_ret = 0;
    }
  }
  else {
    v_knk_trans_state = 0;
  }
LAB_0c216a:
  uVar10 = 0;
  do {
    if (uVar10 == 0) {
      uVar3 = v_knk_flags_a;
      if ((uVar3 & 8) == 0) {
        uVar3 = v_cam_flags_c;
        unaff_r7 = (uVar3 & 0x4000) >> 0xe;
      }
      else {
        uVar3 = v_knk_flags_a;
        unaff_r7 = (uVar3 & 2) >> 1;
      }
    }
    else if (uVar10 == 1) {
      uVar3 = v_knk_flags_a;
      if ((uVar3 & 0x10) == 0) {
        uVar3 = v_cam_flags_c;
        unaff_r7 = (uVar3 & 0x4000) >> 0xe;
      }
      else {
        uVar3 = v_knk_flags_a;
        unaff_r7 = (uVar3 & 2) >> 1;
      }
    }
    else if (uVar10 == 2) {
      uVar3 = v_knk_flags_a;
      if ((uVar3 & 0x20) == 0) {
        uVar3 = v_cam_flags_c;
        unaff_r7 = (uVar3 & 0x4000) >> 0xe;
      }
      else {
        uVar3 = v_knk_flags_a;
        unaff_r7 = (uVar3 & 2) >> 1;
      }
    }
    else if (uVar10 == 3) {
      uVar3 = v_knk_flags_a;
      if ((uVar3 & 0x40) == 0) {
        uVar3 = v_cam_flags_c;
        unaff_r7 = (uVar3 & 0x4000) >> 0xe;
      }
      else {
        uVar3 = v_knk_flags_a;
        unaff_r7 = (uVar3 & 2) >> 1;
      }
    }
    if ((char)unaff_r7 == '\0') {
      uVar3 = v_eng_state_flags;
      if (((uVar3 & 0x800) == 0) ||
         (((uVar3 = DAT_00fd72, (uVar3 & 0x100) != 0 || (bVar8 = v_ect, bVar8 <= DAT_0f1aba)) &&
          ((uVar3 = DAT_00fd72, (uVar3 & 0x100) == 0 || (bVar8 = v_ect, bVar8 <= DAT_0f1abb)))))) {
        (&v_knk_final_ret)[uVar10] = 0;
      }
      else {
        uVar5 = v_knk_trans_ret;
        bVar8 = lib_add_sat_u8((&v_knk_fast_ret)[uVar10],uVar5);
        uVar3 = v_knk_flags_a;
        if ((uVar3 & 0x2000) != 0) {
          bVar8 = lib_add_sat_u8(bVar8,(&v_knk_adapt_ret)[uVar10]);
        }
        if (0x7f < bVar8) {
          bVar8 = 0x7f;
        }
        (&v_knk_final_ret)[uVar10] = -bVar8;
      }
    }
    uVar10 = uVar10 + 1;
  } while (uVar10 < 4);
  return;
}


/* ---- disassembly ----
0c1e72  mov [-r0],r9
0c1e74  mov [-r0],r8
0c1e76  mov [-r0],r7
0c1e78  mov [-r0],r6
0c1e7a  movb RL4,0xe21d
0c1e7e  cmpb RL4,#0x0
0c1e80  jmpr cc_EQ,0x0c1e96
0c1e82  cmpb RL4,#0x1
0c1e84  jmpr cc_EQ,0x0c1f1a
0c1e86  cmpb RL4,#0x2
0c1e88  jmpa cc_EQ,0x0c1ffe
0c1e8c  cmpb RL4,#0x3
0c1e8e  jmpa cc_EQ,0x0c20bc
0c1e92  jmpa cc_UC,0x0c2166
0c1e96  LAB_0c1e96: mov r12,#0x12f2
0c1e9a  mov r13,#0x3d
0c1e9e  movbz r14,0xe2c0
0c1ea2  calls 0x097756
0c1ea6  mov r12,#0x1e6a
0c1eaa  mov r13,#0x3d
0c1eae  calls 0x097748
0c1eb2  cmp r4,0xd0ca
0c1eb6  jmpa cc_SGT,0x0c216a
0c1eba  movb RL4,#0x1
0c1ebc  movb 0xe21d,RL4
0c1ec0  mov r12,#0x12f2
0c1ec4  mov r13,#0x3d
0c1ec8  movbz r14,0xe2c0
0c1ecc  calls 0x097756
0c1ed0  mov r12,#0x361
0c1ed4  mov r13,#0x3d
0c1ed8  movbz r14,0xd047
0c1edc  calls 0x0976e2
0c1ee0  mov r12,#0x197e
0c1ee4  mov r13,#0x3d
0c1ee8  calls 0x09772e
0c1eec  movb RL6,RL4
0c1eee  mov r12,#0x2a5
0c1ef2  mov r13,#0x3d
0c1ef6  movbz r14,0xe311
0c1efa  calls 0x097756
0c1efe  mov r12,#0x1992
0c1f02  mov r13,#0x3d
0c1f06  calls 0x097722
0c1f0a  movbz r13,RL4
0c1f0c  movbz r12,RL6
0c1f0e  calls 0x098dca
0c1f12  movb 0xe21e,RL4
0c1f16  jmpa cc_UC,0x0c216a
0c1f1a  LAB_0c1f1a: mov r12,#0x12f2
0c1f1e  mov r13,#0x3d
0c1f22  movbz r14,0xe2c0
0c1f26  calls 0x097756
0c1f2a  mov r12,#0x361
0c1f2e  mov r13,#0x3d
0c1f32  movbz r14,0xd047
0c1f36  calls 0x0976e2
0c1f3a  mov r12,#0x197e
0c1f3e  mov r13,#0x3d
0c1f42  calls 0x09772e
0c1f46  movb RL6,RL4
0c1f48  mov r12,#0x2a5
0c1f4c  mov r13,#0x3d
0c1f50  movbz r14,0xe311
0c1f54  calls 0x097756
0c1f58  mov r12,#0x1992
0c1f5c  mov r13,#0x3d
0c1f60  calls 0x097722
0c1f64  movbz r13,RL4
0c1f66  movbz r12,RL6
0c1f68  calls 0x098dca
0c1f6c  mov r8,r4
0c1f6e  mov r12,#0x12f2
0c1f72  mov r13,#0x3d
0c1f76  movbz r14,0xe2c0
0c1f7a  calls 0x097756
0c1f7e  mov r12,#0x1e6a
0c1f82  mov r13,#0x3d
0c1f86  calls 0x097748
0c1f8a  cmp r4,0xd0ca
0c1f8e  jmpr cc_SGT,0x0c1f98
0c1f90  mov r4,r8
0c1f92  cmpb RL4,0xe21e
0c1f96  jmpr cc_NC,0x0c1ff4
0c1f98  LAB_0c1f98: mov r12,#0x12f2
0c1f9c  mov r13,#0x3d
0c1fa0  movbz r14,0xe2c0
0c1fa4  calls 0x097756
0c1fa8  mov r12,#0x198e
0c1fac  mov r13,#0x3d
0c1fb0  calls 0x097722
0c1fb4  movb 0xe21f,RL4
0c1fb8  cmpb RL4,#0x0
0c1fba  jmpr cc_EQ,0x0c1fcc
0c1fbc  movb RL5,#0x2
0c1fbe  movb 0xe21d,RL5
0c1fc2  subb RL4,#0x1
0c1fc4  movb 0xe21f,RL4
0c1fc8  jmpa cc_UC,0x0c216a
0c1fcc  LAB_0c1fcc: movb RL4,0xe21e
0c1fd0  cmpb RL4,0x1a8d
0c1fd4  jmpr cc_ULE,0x0c1fe8
0c1fd6  movb RL5,#0x3
0c1fd8  movb 0xe21d,RL5
0c1fdc  subb RL4,0x1a8d
0c1fe0  movb 0xe21e,RL4
0c1fe4  jmpa cc_UC,0x0c216a
0c1fe8  LAB_0c1fe8: movb 0xe21d,0xff1c
0c1fec  movb 0xe21e,0xff1c
0c1ff0  jmpa cc_UC,0x0c216a
0c1ff4  LAB_0c1ff4: mov r4,r8
0c1ff6  movb 0xe21e,RL4
0c1ffa  jmpa cc_UC,0x0c216a
0c1ffe  LAB_0c1ffe: mov r12,#0x12f2
0c2002  mov r13,#0x3d
0c2006  movbz r14,0xe2c0
0c200a  calls 0x097756
0c200e  mov r12,#0x361
0c2012  mov r13,#0x3d
0c2016  movbz r14,0xd047
0c201a  calls 0x0976e2
0c201e  mov r12,#0x197e
0c2022  mov r13,#0x3d
0c2026  calls 0x09772e
0c202a  movb RL6,RL4
0c202c  mov r12,#0x2a5
0c2030  mov r13,#0x3d
0c2034  movbz r14,0xe311
0c2038  calls 0x097756
0c203c  mov r12,#0x1992
0c2040  mov r13,#0x3d
0c2044  calls 0x097722
0c2048  movbz r13,RL4
0c204a  movbz r12,RL6
0c204c  calls 0x098dca
0c2050  mov r8,r4
0c2052  mov r4,r8
0c2054  cmpb RL4,0xe21e
0c2058  jmpr cc_C,0x0c208a
0c205a  mov r12,#0x12f2
0c205e  mov r13,#0x3d
0c2062  movbz r14,0xe2c0
0c2066  calls 0x097756
0c206a  mov r12,#0x1e6a
0c206e  mov r13,#0x3d
0c2072  calls 0x097748
0c2076  cmp r4,0xd0ca
0c207a  jmpr cc_SGT,0x0c208a
0c207c  movb RL4,#0x1
0c207e  movb 0xe21d,RL4
0c2082  mov r5,r8
0c2084  movb 0xe21e,RL5
0c2088  jmpr cc_UC,0x0c216a
0c208a  LAB_0c208a: movb RL4,0xe21f
0c208e  cmpb RL4,#0x0
0c2090  jmpr cc_NE,0x0c20b6
0c2092  movb RL5,0xe21e
0c2096  cmpb RL5,0x1a8d
0c209a  jmpr cc_ULE,0x0c20ac
0c209c  movb RL3,#0x3
0c209e  movb 0xe21d,RL3
0c20a2  subb RL5,0x1a8d
0c20a6  movb 0xe21e,RL5
0c20aa  jmpr cc_UC,0x0c216a
0c20ac  LAB_0c20ac: movb 0xe21d,0xff1c
0c20b0  movb 0xe21e,0xff1c
0c20b4  jmpr cc_UC,0x0c216a
0c20b6  LAB_0c20b6: addb 0xe21f,0xff1e
0c20ba  jmpr cc_UC,0x0c216a
0c20bc  LAB_0c20bc: mov r12,#0x12f2
0c20c0  mov r13,#0x3d
0c20c4  movbz r14,0xe2c0
0c20c8  calls 0x097756
0c20cc  mov r12,#0x361
0c20d0  mov r13,#0x3d
0c20d4  movbz r14,0xd047
0c20d8  calls 0x0976e2
0c20dc  mov r12,#0x197e
0c20e0  mov r13,#0x3d
0c20e4  calls 0x09772e
0c20e8  movb RL6,RL4
0c20ea  mov r12,#0x2a5
0c20ee  mov r13,#0x3d
0c20f2  movbz r14,0xe311
0c20f6  calls 0x097756
0c20fa  mov r12,#0x1992
0c20fe  mov r13,#0x3d
0c2102  calls 0x097722
0c2106  movbz r13,RL4
0c2108  movbz r12,RL6
0c210a  calls 0x098dca
0c210e  mov r8,r4
0c2110  mov r4,r8
0c2112  cmpb RL4,0xe21e
0c2116  jmpr cc_C,0x0c2148
0c2118  mov r12,#0x12f2
0c211c  mov r13,#0x3d
0c2120  movbz r14,0xe2c0
0c2124  calls 0x097756
0c2128  mov r12,#0x1e6a
0c212c  mov r13,#0x3d
0c2130  calls 0x097748
0c2134  cmp r4,0xd0ca
0c2138  jmpr cc_SGT,0x0c2148
0c213a  movb RL4,#0x1
0c213c  movb 0xe21d,RL4
0c2140  mov r5,r8
0c2142  movb 0xe21e,RL5
0c2146  jmpr cc_UC,0x0c216a
0c2148  LAB_0c2148: movb RL4,0xe21e
0c214c  cmpb RL4,0x1a8d
0c2150  jmpr cc_UGT,0x0c215c
0c2152  movb 0xe21d,0xff1c
0c2156  movb 0xe21e,0xff1c
0c215a  jmpr cc_UC,0x0c216a
0c215c  LAB_0c215c: movb RL4,0x1a8d
0c2160  subb 0xe21e,RL4
0c2164  jmpr cc_UC,0x0c216a
0c2166  LAB_0c2166: movb 0xe21d,0xff1c
0c216a  LAB_0c216a: mov r9,#0x0
0c216c  LAB_0c216c: cmp r9,#0x0
0c216e  jmpr cc_EQ,0x0c217e
0c2170  cmp r9,#0x1
0c2172  jmpr cc_EQ,0x0c2192
0c2174  cmp r9,#0x2
0c2176  jmpr cc_EQ,0x0c21a6
0c2178  cmp r9,#0x3
0c217a  jmpr cc_EQ,0x0c21ba
0c217c  jmpr cc_UC,0x0c21cc
0c217e  LAB_0c217e: jb 0xfd46.0x3,0x0c218a
0c2182  movb RL7,#0x0
0c2184  bmov r7.0x0,0xfd44.0xe
0c2188  jmpr cc_UC,0x0c21cc
0c218a  LAB_0c218a: movb RL7,#0x0
0c218c  bmov r7.0x0,0xfd46.0x1
0c2190  jmpr cc_UC,0x0c21cc
0c2192  LAB_0c2192: jb 0xfd46.0x4,0x0c219e
0c2196  movb RL7,#0x0
0c2198  bmov r7.0x0,0xfd44.0xe
0c219c  jmpr cc_UC,0x0c21cc
0c219e  LAB_0c219e: movb RL7,#0x0
0c21a0  bmov r7.0x0,0xfd46.0x1
0c21a4  jmpr cc_UC,0x0c21cc
0c21a6  LAB_0c21a6: jb 0xfd46.0x5,0x0c21b2
0c21aa  movb RL7,#0x0
0c21ac  bmov r7.0x0,0xfd44.0xe
0c21b0  jmpr cc_UC,0x0c21cc
0c21b2  LAB_0c21b2: movb RL7,#0x0
0c21b4  bmov r7.0x0,0xfd46.0x1
0c21b8  jmpr cc_UC,0x0c21cc
0c21ba  LAB_0c21ba: jb 0xfd46.0x6,0x0c21c6
0c21be  movb RL7,#0x0
0c21c0  bmov r7.0x0,0xfd44.0xe
0c21c4  jmpr cc_UC,0x0c21cc
0c21c6  LAB_0c21c6: movb RL7,#0x0
0c21c8  bmov r7.0x0,0xfd46.0x1
0c21cc  LAB_0c21cc: cmpb RL7,#0x0
0c21ce  jmpr cc_NE,0x0c2230
0c21d0  jnb 0xfd30.0xb,0x0c21f0
0c21d4  jb 0xfd72.0x8,0x0c21e2
0c21d8  movb RL4,0xe30e
0c21dc  cmpb RL4,0x1aba
0c21e0  jmpr cc_UGT,0x0c21f8
0c21e2  LAB_0c21e2: jnb 0xfd72.0x8,0x0c21f0
0c21e6  movb RL4,0xe30e
0c21ea  cmpb RL4,0x1abb
0c21ee  jmpr cc_UGT,0x0c21f8
0c21f0  LAB_0c21f0: movb RL4,#0x0
0c21f2  movb [r9+#0xe1fa],RL4
0c21f6  jmpr cc_UC,0x0c2230
0c21f8  LAB_0c21f8: movb RL4,[r9+#0xe216]
0c21fc  movbz r12,RL4
0c21fe  movbz r13,0xe21e
0c2202  calls 0x09853e
0c2206  movb RL6,RL4
0c2208  jnb 0xfd46.0xd,0x0c221a
0c220c  movbz r12,RL6
0c220e  movb RL4,[r9+#0xe790]
0c2212  movbz r13,RL4
0c2214  calls 0x09853e
0c2218  movb RL6,RL4
0c221a  LAB_0c221a: cmpb RL6,#0x7f
0c221e  jmpr cc_ULE,0x0c2228
0c2220  jmpr cc_UC,0x0c2222
0c2222  LAB_0c2222: movb RL4,#0x7f
0c2226  jmpr cc_UC,0x0c222a
0c2228  LAB_0c2228: movb RL4,RL6
0c222a  LAB_0c222a: negb RL4
0c222c  movb [r9+#0xe1fa],RL4
0c2230  LAB_0c2230: add r9,#0x1
0c2232  cmp r9,#0x4
0c2234  jmpa cc_C,0x0c216c
0c2238  mov r6,[r0+]
0c223a  mov r7,[r0+]
0c223c  mov r8,[r0+]
0c223e  mov r9,[r0+]
0c2240  ret
*/
