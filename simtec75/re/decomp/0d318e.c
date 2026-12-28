// tq_tcu_intervention @ 0d318e  (1114 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* task 0x83 (10 ms): TCU max/min torque arbitration from CAN 0x150 (0xD138/36/3C/3A, FD2E.9-12) ->
   0xE634/36/38/3A; inactive on manual unless cal 0x700C1!=0 */

void tq_tcu_intervention(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  short sVar6;
  undefined2 uVar7;
  short sVar8;
  ushort uVar9;
  undefined4 uVar10;
  
  uVar9 = (PSW & 8) >> 3 ^ 1;
  uVar2 = uVar9 << 0xb;
  if (((((DAT_00fd2e & 0x200) == 0) && ((DAT_00fd2e & 0x400) == 0)) && ((DAT_00fd2e & 0x800) == 0))
     && (((DAT_00fd2e & 0x1000) == 0 && (uVar9 == 0)))) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar9 = ((PSW & 0x40) >> 6) << 0xd;
  if ((((DAT_00fda4 & 0x8000) == 0) && ((v_tps_start_flags & 0x100) == 0)) &&
     (((v_mon_faults_a & 0x800) == 0 && ((v_ped_start_cat_flags & 2) == 0)))) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar3 = ((PSW & 0x40) >> 6) << 0xc;
  if ((((((v_tq_interv_flags & 0x1000) == 0x1000) || ((v_eng_flags & 1) != 0)) ||
       ((v_eng_flags & 2) != 0)) ||
      (((v_flt_active_50 & 0x10) != 0 || ((v_flt_active_50 & 4) != 0)))) ||
     ((v_flt_active_50 & 0x80) != 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar4 = ((PSW & 0x40) >> 6) << 10;
  uVar1 = v_tq_interv_flags & 0xc3ff | uVar2 | uVar9 | uVar3 | uVar4;
  if (v_trans_mode == '\x02') {
    if ((DAT_00fd2e & 0x2000) == 0) {
      DAT_00e644 = 0;
      DAT_00cbb3 = '\0';
      uVar1 = v_tq_interv_flags & 0x83ff | uVar2 | uVar9 | uVar3 | uVar4;
    }
    else {
      v_tq_interv_flags = uVar1;
      if ((v_can_tcu_gear == '\0') && (DAT_00cbb4 != '\0')) {
        DAT_00cbb3 = c_tq_tcu_auto_delay;
        DAT_00e644 = 0;
        v_tq_interv_flags = uVar1 | 0x4000;
      }
      uVar1 = v_tq_interv_flags;
      if (DAT_00cbb3 == '\0') {
        if ((v_tq_interv_flags & 0x4000) != 0) {
          sVar5 = lib_map1d_u16_x16(0xa564,v_tq_target + -0x8000);
          DAT_00e644 = sVar5 + -0x8000;
          uVar1 = v_tq_interv_flags;
        }
      }
      else {
        DAT_00cbb3 = DAT_00cbb3 + -1;
      }
    }
  }
  v_tq_interv_flags = uVar1;
  if (DAT_00cbb1 != '\0') {
    if (DAT_00cbb1 == '\x01') {
      if ((v_tq_interv_flags & 0x400) == 0) {
        DAT_00cbb1 = '\x02';
        goto LAB_0d32ba;
      }
      if ((v_tq_interv_flags & 0x2000) != 0) goto LAB_0d32ba;
LAB_0d32b6:
      DAT_00cbb1 = '\0';
      goto LAB_0d32ba;
    }
    if (DAT_00cbb1 == '\x02') {
      if (DAT_00cbb2 == '\0') {
        DAT_00cbb1 = '\x03';
        goto LAB_0d32ba;
      }
    }
    else if ((DAT_00cbb1 != '\x03') ||
            ((((v_tcu_tq_min_fast == 0 && (v_tcu_tq_min_slow == 0)) && (v_tcu_tq_max_fast == 0x7fff)
              ) && (v_tcu_tq_max_slow == 0x7fff)))) goto LAB_0d32b6;
  }
  if (((v_tq_interv_flags & 0x2000) != 0) && ((v_tq_interv_flags & 0x400) != 0)) {
    DAT_00cbb1 = '\x01';
  }
LAB_0d32ba:
  if (DAT_00cbb1 == '\0') {
    v_tcu_tq_max_slow = 0x7fff;
    v_tcu_tq_max_fast = 0x7fff;
    v_tcu_tq_min_slow = 0;
    v_tcu_tq_min_fast = 0;
    DAT_00e63c = 0;
    DAT_00e640 = 0;
    DAT_00e642 = 0;
    DAT_00e63e = 0;
    DAT_00cbb2 = c_tq_tcu_hold;
    v_tq_interv_flags = v_tq_interv_flags & 0xfcff;
  }
  else if (DAT_00cbb1 == '\x01') {
    uVar2 = v_tq_interv_flags & 0xfcff;
    if ((((DAT_00fd2e & 0x200) == 0) && ((DAT_00fd2e & 0x400) == 0)) &&
       ((v_tq_interv_flags & 0x800) == 0)) {
      v_tcu_tq_max_fast = 0x7fff;
      v_tcu_tq_max_slow = 0x7fff;
      v_tq_interv_flags = uVar2;
    }
    else {
      if (((DAT_00fd2e & 0x200) == 0) && ((v_tq_interv_flags & 0x800) == 0)) {
        v_tcu_tq_max_fast = v_tq_act;
        v_tq_interv_flags = uVar2;
      }
      else {
        v_tq_interv_flags = uVar2;
        sVar5 = lib_add3_sat_s16(DAT_00d138,_c_tq_tcu_max_fast_ofs,-v_tq_loss);
        sVar6 = lib_map1d_u16_x8(0xa55c,v_rpm32);
        if (sVar5 < sVar6 + -0x8000) {
          sVar5 = lib_map1d_u16_x8(0xa55c,v_rpm32);
          v_tcu_tq_max_fast = sVar5 + -0x8000;
        }
        else {
          v_tcu_tq_max_fast = lib_add3_sat_s16(DAT_00d138,_c_tq_tcu_max_fast_ofs,-v_tq_loss);
        }
      }
      if (((DAT_00fd2e & 0x400) == 0) && ((v_tq_interv_flags & 0x800) == 0)) {
        v_tcu_tq_max_slow = 0x7fff;
      }
      else {
        uVar7 = lib_add3_sat_s16(DAT_00d136,c_tq_tcu_max_slow_ofs,-v_tq_loss);
        sVar5 = lib_add_sat_s16(uVar7,DAT_00e644);
        sVar6 = lib_map1d_u16_x8(0xa55c,v_rpm32);
        if (sVar5 < sVar6 + -0x8000) {
          sVar5 = lib_map1d_u16_x8(0xa55c,v_rpm32);
          v_tcu_tq_max_slow = sVar5 + -0x8000;
        }
        else {
          uVar7 = lib_add3_sat_s16(DAT_00d136,c_tq_tcu_max_slow_ofs,-v_tq_loss);
          v_tcu_tq_max_slow = lib_add_sat_s16(uVar7,DAT_00e644);
        }
      }
      v_tq_interv_flags = v_tq_interv_flags | 0x100;
    }
    if (((((DAT_00fd2e & 0x800) != 0) || ((DAT_00fd2e & 0x1000) != 0)) ||
        ((v_tq_interv_flags & 0x800) != 0)) && ((v_can_flags & 0x200) == 0)) {
      sVar5 = lib_add3_sat_s16(DAT_00d13c,_c_tq_tcu_min_fast_ofs,-v_tq_loss);
      if (sVar5 < 0) {
        sVar5 = 0;
      }
      else {
        sVar5 = lib_add3_sat_s16(DAT_00d13c,_c_tq_tcu_min_fast_ofs,-v_tq_loss);
      }
      sVar6 = lib_add3_sat_s16(DAT_00d13a,c_tq_tcu_min_slow_ofs,-v_tq_loss);
      if (sVar6 < 0) {
        sVar6 = 0;
      }
      else {
        sVar6 = lib_add3_sat_s16(DAT_00d13a,c_tq_tcu_min_slow_ofs,-v_tq_loss);
      }
      sVar8 = sVar6;
      if (sVar6 <= sVar5) {
        sVar8 = sVar5;
      }
      DAT_00e63e = lib_sub_sat_u16(sVar8,v_tq_ind_req);
      sVar8 = lib_sub_sat_s16(DAT_00e63e,c_tq_tcu_excess_thr);
      sVar8 = lib_add_sat_s32(DAT_00e640,DAT_00e642,sVar8 >> 0xf);
      if (sVar8 < 0) {
        uVar10 = 0;
      }
      else {
        sVar8 = lib_sub_sat_s16(DAT_00e63e,c_tq_tcu_excess_thr);
        uVar10 = lib_add_sat_s32(DAT_00e640,DAT_00e642,sVar8 >> 0xf);
      }
      sVar8 = (short)((uint)uVar10 >> 0x10);
      uVar9 = (ushort)uVar10;
      uVar2 = (ushort)(uVar9 < 0xff9c);
      if (sVar8 - 0x31U == uVar2 && uVar9 == 0xff9c ||
          (short)((sVar8 - 0x31U) - uVar2) < 0 !=
          (SBORROW2(sVar8,0x31) != SBORROW2(sVar8 + -0x31,(ushort)(uVar9 < 0xff9c)))) {
        sVar8 = lib_sub_sat_s16(DAT_00e63e,c_tq_tcu_excess_thr);
        sVar8 = lib_add_sat_s32(DAT_00e640,DAT_00e642,sVar8 >> 0xf);
        if (sVar8 < 0) {
          uVar10 = 0;
        }
        else {
          sVar8 = lib_sub_sat_s16(DAT_00e63e,c_tq_tcu_excess_thr);
          uVar10 = lib_add_sat_s32(DAT_00e640,DAT_00e642,sVar8 >> 0xf);
        }
      }
      else {
        uVar10 = 0x31ff9c;
      }
      DAT_00e642 = (undefined2)((uint)uVar10 >> 0x10);
      DAT_00e640 = (undefined2)uVar10;
      DAT_00e63c = lib_div_s32_s16_rnd_sat(100);
      if (DAT_00e63c < c_tq_tcu_excess_sum_max) {
        v_tcu_tq_min_fast = sVar5;
        if (((DAT_00fd2e & 0x800) == 0) && ((v_tq_interv_flags & 0x800) == 0)) {
          v_tcu_tq_min_fast = v_tq_act;
        }
        v_tcu_tq_min_slow = sVar6;
        if (((DAT_00fd2e & 0x1000) == 0) && ((v_tq_interv_flags & 0x800) == 0)) {
          v_tcu_tq_min_slow = 0;
        }
        DAT_00cbb4 = v_can_tcu_gear;
        v_tq_interv_flags = v_tq_interv_flags | 0x300;
        return;
      }
    }
    v_tcu_tq_min_fast = 0;
    v_tcu_tq_min_slow = 0;
  }
  else if (DAT_00cbb1 == '\x02') {
    if (DAT_00cbb2 != '\0') {
      DAT_00cbb2 = DAT_00cbb2 + -1;
    }
  }
  else if (DAT_00cbb1 == '\x03') {
    v_tcu_tq_min_slow = lib_sub_sat_u16(v_tcu_tq_min_slow,c_tq_tcu_rampout_step);
    v_tcu_tq_min_fast = lib_sub_sat_u16(v_tcu_tq_min_fast,c_tq_tcu_rampout_step);
    v_tcu_tq_max_slow = lib_add_sat_s16(v_tcu_tq_max_slow,c_tq_tcu_rampout_step);
    v_tcu_tq_max_fast = lib_add_sat_s16(v_tcu_tq_max_fast,c_tq_tcu_rampout_step);
  }
  DAT_00cbb4 = v_can_tcu_gear;
  return;
}


/* ---- disassembly ----
0d318e  mov [-r0],r9
0d3190  mov [-r0],r8
0d3192  movb RL1,0xc1
0d3196  bmovn 0xfd72.0xb,0xff10.0x3
0d319a  jb 0xfd2e.0x9,0x0d31b0
0d319e  jb 0xfd2e.0xa,0x0d31b0
0d31a2  jb 0xfd2e.0xb,0x0d31b0
0d31a6  jb 0xfd2e.0xc,0x0d31b0
0d31aa  jb 0xfd72.0xb,0x0d31b0
0d31ae  jmpr cc_UC,0x0d31b4
0d31b0  LAB_0d31b0: bset 0xff10.0x6
0d31b2  jmpr cc_UC,0x0d31b6
0d31b4  LAB_0d31b4: bclr 0xff10.0x6
0d31b6  LAB_0d31b6: bmov 0xfd72.0xd,0xff10.0x6
0d31ba  jb 0xfda4.0xf,0x0d31cc
0d31be  jb 0xfd6a.0x8,0x0d31cc
0d31c2  jb 0xfd20.0xb,0x0d31cc
0d31c6  jb 0xfd66.0x1,0x0d31cc
0d31ca  jmpr cc_UC,0x0d31d0
0d31cc  LAB_0d31cc: bset 0xff10.0x6
0d31ce  jmpr cc_UC,0x0d31d2
0d31d0  LAB_0d31d0: bclr 0xff10.0x6
0d31d2  LAB_0d31d2: bmov 0xfd72.0xc,0xff10.0x6
0d31d6  jmpr cc_N,0x0d31f2
0d31d8  jb 0xfdbe.0x0,0x0d31f2
0d31dc  jb 0xfdbe.0x1,0x0d31f2
0d31e0  jb 0xfda8.0x4,0x0d31f2
0d31e4  jb 0xfda8.0x2,0x0d31f2
0d31e8  jnb 0xfda8.0x7,0x0d31ee
0d31ec  jmpr cc_UC,0x0d31f2
0d31ee  LAB_0d31ee: bset 0xff10.0x6
0d31f0  jmpr cc_UC,0x0d31f4
0d31f2  LAB_0d31f2: bclr 0xff10.0x6
0d31f4  LAB_0d31f4: bmov 0xfd72.0xa,0xff10.0x6
0d31f8  movb RL1,0xcbba
0d31fc  cmpb RL1,#0x2
0d31fe  jmpr cc_NE,0x0d3252
0d3200  jnb 0xfd2e.0xd,0x0d3248
0d3204  movb RL2,0xc77f
0d3208  jmpr cc_NE,0x0d321e
0d320a  movb RL3,0xcbb4
0d320e  jmpr cc_EQ,0x0d321e
0d3210  movb RL4,0x2fb
0d3214  movb 0xcbb3,RL4
0d3218  mov 0xe644,0xff1c
0d321c  bset 0xfd72.0xe
0d321e  LAB_0d321e: movb RL1,0xcbb3
0d3222  jmpr cc_EQ,0x0d322a
0d3224  addb 0xcbb3,0xff1e
0d3228  jmpr cc_UC,0x0d3252
0d322a  LAB_0d322a: jnb 0xfd72.0xe,0x0d3252
0d322e  mov r12,#0xa564
0d3232  mov r13,0xe4e6
0d3236  add r13,#0x8000
0d323a  calls 0x0a363a
0d323e  sub r4,#0x8000
0d3242  mov 0xe644,r4
0d3246  jmpr cc_UC,0x0d3252
0d3248  LAB_0d3248: mov 0xe644,0xff1c
0d324c  bclr 0xfd72.0xe
0d324e  movb 0xcbb3,0xff1c
0d3252  LAB_0d3252: movb RL1,0xcbb1
0d3256  jmpr cc_EQ,0x0d32a6
0d3258  cmpb RL1,#0x1
0d325a  jmpr cc_EQ,0x0d3266
0d325c  cmpb RL1,#0x2
0d325e  jmpr cc_EQ,0x0d3278
0d3260  cmpb RL1,#0x3
0d3262  jmpr cc_EQ,0x0d3286
0d3264  jmpr cc_UC,0x0d32b6
0d3266  LAB_0d3266: jb 0xfd72.0xa,0x0d3272
0d326a  movb RL1,#0x2
0d326c  movb 0xcbb1,RL1
0d3270  jmpr cc_UC,0x0d32ba
0d3272  LAB_0d3272: jb 0xfd72.0xd,0x0d32ba
0d3276  jmpr cc_UC,0x0d32b6
0d3278  LAB_0d3278: movb RL1,0xcbb2
0d327c  jmpr cc_NE,0x0d32a6
0d327e  movb RL2,#0x3
0d3280  movb 0xcbb1,RL2
0d3284  jmpr cc_UC,0x0d32ba
0d3286  LAB_0d3286: mov r8,0xe638
0d328a  jmpr cc_NE,0x0d32a6
0d328c  mov r9,0xe63a
0d3290  jmpr cc_NE,0x0d32a6
0d3292  mov r12,0xe634
0d3296  cmp r12,#0x7fff
0d329a  jmpr cc_NE,0x0d32a6
0d329c  mov r13,0xe636
0d32a0  cmp r13,#0x7fff
0d32a4  jmpr cc_EQ,0x0d32b6
0d32a6  LAB_0d32a6: jnb 0xfd72.0xd,0x0d32ba
0d32aa  jnb 0xfd72.0xa,0x0d32ba
0d32ae  movb RL1,#0x1
0d32b0  movb 0xcbb1,RL1
0d32b4  jmpr cc_UC,0x0d32ba
0d32b6  LAB_0d32b6: movb 0xcbb1,0xff1c
0d32ba  LAB_0d32ba: movb RL1,0xcbb1
0d32be  jmpr cc_EQ,0x0d32d4
0d32c0  cmpb RL1,#0x1
0d32c2  jmpr cc_EQ,0x0d3308
0d32c4  cmpb RL1,#0x2
0d32c6  jmpa cc_EQ,0x0d358e
0d32ca  cmpb RL1,#0x3
0d32cc  jmpa cc_EQ,0x0d359a
0d32d0  jmpa cc_UC,0x0d35da
0d32d4  LAB_0d32d4: mov r8,#0x7fff
0d32d8  mov 0xe636,r8
0d32dc  mov 0xe634,r8
0d32e0  mov 0xe63a,0xff1c
0d32e4  mov 0xe638,0xff1c
0d32e8  mov 0xe63c,0xff1c
0d32ec  mov 0xe640,0xff1c
0d32f0  mov 0xe642,0xff1c
0d32f4  mov 0xe63e,0xff1c
0d32f8  movb RL1,0x2e9
0d32fc  movb 0xcbb2,RL1
0d3300  bclr 0xfd72.0x8
0d3302  bclr 0xfd72.0x9
0d3304  jmpa cc_UC,0x0d35da
0d3308  LAB_0d3308: bclr 0xfd72.0x8
0d330a  bclr 0xfd72.0x9
0d330c  jb 0xfd2e.0x9,0x0d331c
0d3310  jb 0xfd2e.0xa,0x0d331c
0d3314  jb 0xfd72.0xb,0x0d331c
0d3318  jmpa cc_UC,0x0d33f8
0d331c  LAB_0d331c: jb 0xfd2e.0x9,0x0d3324
0d3320  jnb 0xfd72.0xb,0x0d3376
0d3324  LAB_0d3324: mov r12,0xd138
0d3328  mov r13,0xb4
0d332c  mov r14,0xe646
0d3330  neg r14
0d3332  calls 0x0a432e
0d3336  mov r8,r4
0d3338  mov r12,#0xa55c
0d333c  movbz r13,0xcada
0d3340  calls 0x0a35ae
0d3344  sub r4,#0x8000
0d3348  cmp r8,r4
0d334a  jmpr cc_SGE,0x0d335e
0d334c  mov r12,#0xa55c
0d3350  movbz r13,0xcada
0d3354  calls 0x0a35ae
0d3358  sub r4,#0x8000
0d335c  jmpr cc_UC,0x0d3370
0d335e  LAB_0d335e: mov r12,0xd138
0d3362  mov r13,0xb4
0d3366  mov r14,0xe646
0d336a  neg r14
0d336c  calls 0x0a432e
0d3370  LAB_0d3370: mov 0xe634,r4
0d3374  jmpr cc_UC,0x0d337e
0d3376  LAB_0d3376: mov r8,0xe55e
0d337a  mov 0xe634,r8
0d337e  LAB_0d337e: jb 0xfd2e.0xa,0x0d3386
0d3382  jnb 0xfd72.0xb,0x0d33ec
0d3386  LAB_0d3386: mov r12,0xd136
0d338a  mov r13,0xb8
0d338e  mov r14,0xe646
0d3392  neg r14
0d3394  calls 0x0a432e
0d3398  mov r12,r4
0d339a  mov r13,0xe644
0d339e  calls 0x0a4270
0d33a2  mov r8,r4
0d33a4  mov r12,#0xa55c
0d33a8  movbz r13,0xcada
0d33ac  calls 0x0a35ae
0d33b0  sub r4,#0x8000
0d33b4  cmp r8,r4
0d33b6  jmpr cc_SGE,0x0d33ca
0d33b8  mov r12,#0xa55c
0d33bc  movbz r13,0xcada
0d33c0  calls 0x0a35ae
0d33c4  sub r4,#0x8000
0d33c8  jmpr cc_UC,0x0d33e6
0d33ca  LAB_0d33ca: mov r12,0xd136
0d33ce  mov r13,0xb8
0d33d2  mov r14,0xe646
0d33d6  neg r14
0d33d8  calls 0x0a432e
0d33dc  mov r12,r4
0d33de  mov r13,0xe644
0d33e2  calls 0x0a4270
0d33e6  LAB_0d33e6: mov 0xe636,r4
0d33ea  jmpr cc_UC,0x0d33f4
0d33ec  LAB_0d33ec: mov r8,#0x7fff
0d33f0  mov 0xe636,r8
0d33f4  LAB_0d33f4: bset 0xfd72.0x8
0d33f6  jmpr cc_UC,0x0d3404
0d33f8  LAB_0d33f8: mov r8,#0x7fff
0d33fc  mov 0xe634,r8
0d3400  mov 0xe636,r8
0d3404  LAB_0d3404: jb 0xfd2e.0xb,0x0d3414
0d3408  jb 0xfd2e.0xc,0x0d3414
0d340c  jb 0xfd72.0xb,0x0d3414
0d3410  jmpa cc_UC,0x0d3584
0d3414  LAB_0d3414: jnb 0xfd36.0x9,0x0d341c
0d3418  jmpa cc_UC,0x0d3584
0d341c  LAB_0d341c: mov r12,0xd13c
0d3420  mov r13,0xb6
0d3424  mov r14,0xe646
0d3428  neg r14
0d342a  calls 0x0a432e
0d342e  cmp r4,#0x0
0d3430  jmpr cc_SGE,0x0d3436
0d3432  mov r9,#0x0
0d3434  jmpr cc_UC,0x0d344a
0d3436  LAB_0d3436: mov r12,0xd13c
0d343a  mov r13,0xb6
0d343e  mov r14,0xe646
0d3442  neg r14
0d3444  calls 0x0a432e
0d3448  mov r9,r4
0d344a  LAB_0d344a: mov r8,r9
0d344c  mov r12,0xd13a
0d3450  mov r13,0xba
0d3454  mov r14,0xe646
0d3458  neg r14
0d345a  calls 0x0a432e
0d345e  cmp r4,#0x0
0d3460  jmpr cc_SGE,0x0d3466
0d3462  mov r12,#0x0
0d3464  jmpr cc_UC,0x0d347a
0d3466  LAB_0d3466: mov r12,0xd13a
0d346a  mov r13,0xba
0d346e  mov r14,0xe646
0d3472  neg r14
0d3474  calls 0x0a432e
0d3478  mov r12,r4
0d347a  LAB_0d347a: mov r9,r12
0d347c  cmp r9,r8
0d347e  jmpr cc_SLE,0x0d3484
0d3480  mov r12,r9
0d3482  jmpr cc_UC,0x0d3486
0d3484  LAB_0d3484: mov r12,r8
0d3486  LAB_0d3486: mov r13,0xe588
0d348a  calls 0x0a4eb2
0d348e  mov 0xe63e,r4
0d3492  mov r12,r4
0d3494  mov r13,0x9cc
0d3498  calls 0x0a4e2a
0d349c  mov r14,r4
0d349e  mov r15,r14
0d34a0  ashr r15,#0xf
0d34a2  mov r12,0xe640
0d34a6  mov r13,0xe642
0d34aa  calls 0x0a4290
0d34ae  sub r4,#0x0
0d34b0  subc r5,#0x0
0d34b2  jmpr cc_SGE,0x0d34ba
0d34b4  mov r12,#0x0
0d34b6  mov r13,#0x0
0d34b8  jmpr cc_UC,0x0d34dc
0d34ba  LAB_0d34ba: mov r12,0xe63e
0d34be  mov r13,0x9cc
0d34c2  calls 0x0a4e2a
0d34c6  mov r14,r4
0d34c8  mov r15,r14
0d34ca  ashr r15,#0xf
0d34cc  mov r12,0xe640
0d34d0  mov r13,0xe642
0d34d4  calls 0x0a4290
0d34d8  mov r12,r4
0d34da  mov r13,r5
0d34dc  LAB_0d34dc: sub r12,#0xff9c
0d34e0  subc r13,#0x31
0d34e4  jmpr cc_SLE,0x0d34f0
0d34e6  mov r12,#0xff9c
0d34ea  mov r13,#0x31
0d34ee  jmpr cc_UC,0x0d353c
0d34f0  LAB_0d34f0: mov r12,0xe63e
0d34f4  mov r13,0x9cc
0d34f8  calls 0x0a4e2a
0d34fc  mov r14,r4
0d34fe  mov r15,r14
0d3500  ashr r15,#0xf
0d3502  mov r12,0xe640
0d3506  mov r13,0xe642
0d350a  calls 0x0a4290
0d350e  sub r4,#0x0
0d3510  subc r5,#0x0
0d3512  jmpr cc_SGE,0x0d351a
0d3514  mov r12,#0x0
0d3516  mov r13,#0x0
0d3518  jmpr cc_UC,0x0d353c
0d351a  LAB_0d351a: mov r12,0xe63e
0d351e  mov r13,0x9cc
0d3522  calls 0x0a4e2a
0d3526  mov r14,r4
0d3528  mov r15,r14
0d352a  ashr r15,#0xf
0d352c  mov r12,0xe640
0d3530  mov r13,0xe642
0d3534  calls 0x0a4290
0d3538  mov r12,r4
0d353a  mov r13,r5
0d353c  LAB_0d353c: mov 0xe640,r12
0d3540  mov 0xe642,r13
0d3544  mov r14,#0x64
0d3548  calls 0x0a4400
0d354c  mov 0xe63c,r4
0d3550  cmp r4,0x918
0d3554  jmpr cc_SGE,0x0d3584
0d3556  jb 0xfd2e.0xb,0x0d355e
0d355a  jnb 0xfd72.0xb,0x0d3564
0d355e  LAB_0d355e: mov 0xe638,r8
0d3562  jmpr cc_UC,0x0d356c
0d3564  LAB_0d3564: mov r8,0xe55e
0d3568  mov 0xe638,r8
0d356c  LAB_0d356c: jb 0xfd2e.0xc,0x0d3574
0d3570  jnb 0xfd72.0xb,0x0d357a
0d3574  LAB_0d3574: mov 0xe63a,r9
0d3578  jmpr cc_UC,0x0d357e
0d357a  LAB_0d357a: mov 0xe63a,0xff1c
0d357e  LAB_0d357e: bset 0xfd72.0x8
0d3580  bset 0xfd72.0x9
0d3582  jmpr cc_UC,0x0d35da
0d3584  LAB_0d3584: mov 0xe638,0xff1c
0d3588  mov 0xe63a,0xff1c
0d358c  jmpr cc_UC,0x0d35da
0d358e  LAB_0d358e: movb RL1,0xcbb2
0d3592  jmpr cc_EQ,0x0d35da
0d3594  addb 0xcbb2,0xff1e
0d3598  jmpr cc_UC,0x0d35da
0d359a  LAB_0d359a: mov r12,0xe63a
0d359e  mov r13,0x92c
0d35a2  calls 0x0a4eb2
0d35a6  mov 0xe63a,r4
0d35aa  mov r12,0xe638
0d35ae  mov r13,0x92c
0d35b2  calls 0x0a4eb2
0d35b6  mov 0xe638,r4
0d35ba  mov r12,0xe636
0d35be  mov r13,0x92c
0d35c2  calls 0x0a4270
0d35c6  mov 0xe636,r4
0d35ca  mov r12,0xe634
0d35ce  mov r13,0x92c
0d35d2  calls 0x0a4270
0d35d6  mov 0xe634,r4
0d35da  LAB_0d35da: movb RL1,0xc77f
0d35de  movb 0xcbb4,RL1
0d35e2  mov r8,[r0+]
0d35e4  mov r9,[r0+]
0d35e6  rets
*/
