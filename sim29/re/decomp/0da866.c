// tq_l1_soft_limiter @ 0da866  (312 bytes)

/* 40 ms (via 0da20e): active L1 soft-limiter; bound
   0xD41C=(v_mon_perm_tq_hi<<6)+(m_mon_tq_softlim_ofs_data 0xFF74E-0x8000); 2-pass debounce, 1.0 s
   hold (25), +64/40 ms recovery -> ign 0xD418 & air 0xD41A, counts in 0xC370 (S75 0d0ef2) */

void tq_l1_soft_limiter(void)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  undefined1 uVar4;
  byte bVar5;
  char cVar6;
  ushort uVar7;
  short sVar8;
  undefined2 uVar9;
  
  uVar7 = v_mon_enable_flags;
  if ((uVar7 & 0x8000) != 0) {
    uVar4 = v_rpm_u8;
    lib_axis_set_a_u8(0x577,0x3d,uVar4);
    uVar4 = v_mon_perm_tq._1_1_;
    lib_axis_set_b_u8(0xe1a,0x3d,uVar4);
    sVar8 = lib_split2d_u16(0x374e,0x3f);
    v_tq_l1_ofs = sVar8 + -0x8000;
    bVar5 = v_mon_perm_tq._1_1_;
    uVar9 = lib_add_sat_s16(sVar8 + -0x8000,(ushort)bVar5 << 6);
    v_tq_l1_bound = uVar9;
    if (c_tq_l1_softlim_dis == '\0') {
      sVar8 = v_tq_act_no_cylcut;
      sVar1 = v_tq_l1_bound;
      sVar2 = v_tq_l1_bound;
      if (sVar8 == sVar2 || sVar8 - sVar2 < 0 != SBORROW2(sVar8,sVar1)) {
        uVar7 = v_mon_tq_flags;
        v_mon_tq_flags = uVar7 & 0xfffb;
      }
      else {
        uVar7 = v_mon_tq_flags;
        v_mon_tq_flags = uVar7 | 4;
      }
    }
    else {
      uVar7 = v_mon_tq_flags;
      v_mon_tq_flags = uVar7 & 0xfffb;
    }
    cVar6 = v_tq_l1_trip_prev;
    if ((cVar6 == '\0') || (uVar7 = v_mon_tq_flags, (uVar7 & 4) == 0)) {
      uVar7 = v_mon_tq_flags;
      v_mon_tq_flags = uVar7 & 0xfff7;
    }
    else {
      uVar7 = v_mon_tq_flags;
      v_mon_tq_flags = uVar7 | 8;
    }
    uVar7 = v_mon_tq_flags;
    v_tq_l1_trip_prev = (char)((uVar7 & 4) >> 2);
    uVar7 = v_mon_tq_flags;
    if ((uVar7 & 8) == 0) {
      sVar8 = v_tq_l1_hold_cnt;
      if (sVar8 == 0) {
        uVar7 = v_mon_tq_flags;
        v_mon_tq_flags = uVar7 & 0xfffd;
      }
      else {
        sVar8 = v_tq_l1_hold_cnt;
        v_tq_l1_hold_cnt = sVar8 + -1;
      }
      v_tq_l1_target = c_tq_l1_idle_lim;
    }
    else {
      uVar7 = v_mon_tq_flags;
      v_mon_tq_flags = uVar7 | 2;
      v_tq_l1_hold_cnt = c_tq_l1_hold_passes;
      uVar9 = v_tq_l1_bound;
      v_tq_l1_target = uVar9;
    }
    uVar9 = v_tq_l1_target;
    uVar3 = v_tq_l1_ramped;
    uVar9 = lib_ratelim_up_s16(uVar9,uVar3,c_tq_l1_ramp_up);
    v_tq_l1_ramped = uVar9;
    if (c_tq_l1_ign_lim_dis == '\0') {
      uVar9 = v_tq_l1_ramped;
      v_tq_l1_ign_lim = uVar9;
    }
    else {
      v_tq_l1_ign_lim = 0x7fff;
    }
    if (c_tq_l1_air_lim_dis == '\0') {
      uVar9 = v_tq_l1_ramped;
      v_tq_l1_air_raw = uVar9;
    }
    else {
      v_tq_l1_air_raw = 0x7fff;
    }
    uVar3 = v_tq_l1_air_raw;
    uVar9 = v_tq_l1_air_lim;
    uVar9 = lib_ratelim_dn_s16(uVar3,uVar9,c_tq_l1_ramp_dn);
    v_tq_l1_air_lim = uVar9;
    cVar6 = v_tq_l1_act_prev;
    if (((cVar6 == '\0') && (uVar7 = v_mon_tq_flags, (uVar7 & 2) != 0)) &&
       (sVar8 = v_tq_l1_cnt, sVar8 != -1)) {
      v_tq_l1_cnt = sVar8 + 1;
    }
    uVar7 = v_mon_tq_flags;
    v_tq_l1_act_prev = (char)((uVar7 & 2) >> 1);
  }
  return;
}


/* ---- disassembly ----
0da866  jb 0xfd58.0xf,0x0da86e
0da86a  jmpa cc_UC,0x0da99c
0da86e  LAB_0da86e: mov r12,#0x577
0da872  mov r13,#0x3d
0da876  movbz r14,0xe2c0
0da87a  calls 0x0973ea
0da87e  mov r12,#0xe1a
0da882  mov r13,#0x3d
0da886  movbz r14,0xd46b
0da88a  calls 0x09738c
0da88e  mov r12,#0x374e
0da892  mov r13,#0x3f
0da896  calls 0x0974f2
0da89a  add r4,#0x8000
0da89e  mov 0xd41e,r4
0da8a2  mov r12,r4
0da8a4  movbz r13,0xd46b
0da8a8  shl r13,#0x6
0da8aa  calls 0x0984b2
0da8ae  mov 0xd41c,r4
0da8b2  movb RL4,0x22c8
0da8b6  cmpb RL4,#0x0
0da8b8  jmpr cc_EQ,0x0da8be
0da8ba  bclr 0xfd84.0x2
0da8bc  jmpr cc_UC,0x0da8ce
0da8be  LAB_0da8be: mov r4,0xd3c4
0da8c2  cmp r4,0xd41c
0da8c6  jmpr cc_SLE,0x0da8cc
0da8c8  bset 0xfd84.0x2
0da8ca  jmpr cc_UC,0x0da8ce
0da8cc  LAB_0da8cc: bclr 0xfd84.0x2
0da8ce  LAB_0da8ce: movb RL4,0xe35e
0da8d2  cmpb RL4,#0x0
0da8d4  jmpr cc_EQ,0x0da8de
0da8d6  jnb 0xfd84.0x2,0x0da8de
0da8da  bset 0xfd84.0x3
0da8dc  jmpr cc_UC,0x0da8e0
0da8de  LAB_0da8de: bclr 0xfd84.0x3
0da8e0  LAB_0da8e0: movb RL4,#0x0
0da8e2  bmov r4.0x0,0xfd84.0x2
0da8e6  movb 0xe35e,RL4
0da8ea  jnb 0xfd84.0x3,0x0da902
0da8ee  bset 0xfd84.0x1
0da8f0  mov r4,0x1f0a
0da8f4  mov 0xd426,r4
0da8f8  mov r5,0xd41c
0da8fc  mov 0xd420,r5
0da900  jmpr cc_UC,0x0da91a
0da902  LAB_0da902: mov r4,0xd426
0da906  cmp r4,#0x0
0da908  jmpr cc_NE,0x0da90e
0da90a  bclr 0xfd84.0x1
0da90c  jmpr cc_UC,0x0da912
0da90e  LAB_0da90e: add 0xd426,0xff1e
0da912  LAB_0da912: mov r4,0x20e4
0da916  mov 0xd420,r4
0da91a  LAB_0da91a: mov r12,0xd420
0da91e  mov r13,0xd422
0da922  mov r14,0x20b4
0da926  calls 0x0989d2
0da92a  mov 0xd422,r4
0da92e  movb RL4,0x22c9
0da932  cmpb RL4,#0x0
0da934  jmpr cc_NE,0x0da940
0da936  mov r4,0xd422
0da93a  mov 0xd418,r4
0da93e  jmpr cc_UC,0x0da948
0da940  LAB_0da940: mov r4,#0x7fff
0da944  mov 0xd418,r4
0da948  LAB_0da948: movb RL4,0x22cb
0da94c  cmpb RL4,#0x0
0da94e  jmpr cc_NE,0x0da95a
0da950  mov r4,0xd422
0da954  mov 0xd424,r4
0da958  jmpr cc_UC,0x0da962
0da95a  LAB_0da95a: mov r4,#0x7fff
0da95e  mov 0xd424,r4
0da962  LAB_0da962: mov r12,0xd424
0da966  mov r13,0xd41a
0da96a  mov r14,0x20b2
0da96e  calls 0x098a40
0da972  mov 0xd41a,r4
0da976  movb RL4,0xe35d
0da97a  cmpb RL4,#0x0
0da97c  jmpr cc_NE,0x0da992
0da97e  jnb 0xfd84.0x1,0x0da992
0da982  mov r4,0xc370
0da986  cmp r4,#0xffff
0da98a  jmpr cc_NC,0x0da992
0da98c  add r4,#0x1
0da98e  mov 0xc370,r4
0da992  LAB_0da992: movb RL4,#0x0
0da994  bmov r4.0x0,0xfd84.0x1
0da998  movb 0xe35d,RL4
0da99c  LAB_0da99c: rets
*/
