// tq_cyl_cut_request @ 0d8e4c  (192 bytes)

/* 10 ms (task 0x15): computes required cyl-cut efficiency v_tq_cyl_cut_req_eff (0xD388) and cut
   count v_tq_cyl_cut_cnt (0xE34F, 0..4) with hyst 0xF19B0 when L1 soft-lim (0xFD84.1) or 0xFD14.8/9
   active (S75 0d3a22) */

void tq_cyl_cut_request(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  byte bVar4;
  char cVar5;
  undefined2 uVar6;
  ushort uVar7;
  undefined2 uVar8;
  ushort uVar9;
  
  uVar7 = v_tq_revlim_ac_flags;
  if (((uVar7 & 0x200) == 0) &&
     ((uVar7 = v_tq_flags_b, (uVar7 & 0x8000) == 0 ||
      (((uVar7 = v_tq_flags_a, (uVar7 & 0x40) == 0 || (DAT_0f2233 == '\0')) &&
       ((uVar7 = v_baro_hist_flags, (uVar7 & 0x8000) == 0 || (DAT_0f2269 == '\0')))))))) {
    sVar3 = v_tq_spark_req;
    sVar1 = v_tq_act_min_ign;
    sVar2 = v_tq_act_min_ign;
    if ((sVar3 - sVar2 < 0 == SBORROW2(sVar3,sVar1)) ||
       ((uVar7 = v_mon_tq_flags, (uVar7 & 2) == 0 &&
        ((uVar7 = v_tq_revlim_ac_flags, (uVar7 & 0x100) == 0 || (DAT_0f2296 == '\0')))))) {
      v_tq_cyl_cut_req_eff = 0x8000;
    }
    else {
      uVar8 = v_tq_act_no_cylcut;
      uVar6 = lib_s16_max0(uVar8);
      uVar8 = v_tq_spark_req;
      uVar8 = lib_s16_max0(uVar8);
      uVar7 = lib_div_shl16_rnd_sat(uVar8,uVar6);
      v_tq_cyl_cut_req_eff = uVar7 >> 1;
    }
  }
  else {
    v_tq_cyl_cut_req_eff = 0;
  }
  uVar7 = v_tq_cyl_cut_req_eff;
  uVar7 = lib_sub_sat_u16(4,uVar7 >> 0xd);
  bVar4 = v_tq_cyl_cut_cnt;
  cVar5 = (char)uVar7;
  if (bVar4 < uVar7) {
    uVar8 = lib_mul_u16_shrn_sat((5 - uVar7) * 0x100,0x2000,8);
    uVar9 = lib_sub_sat_u16(uVar8,c_tq_cylcut_eff_hyst);
    uVar7 = v_tq_cyl_cut_req_eff;
    if (uVar9 < uVar7) {
      v_tq_cyl_cut_cnt = cVar5 + -1;
    }
    else {
      v_tq_cyl_cut_cnt = cVar5;
    }
  }
  else {
    v_tq_cyl_cut_cnt = cVar5;
  }
  return;
}


/* ---- disassembly ----
0d8e4c  mov [-r0],r9
0d8e4e  jb 0xfd14.0x9,0x0d8e6e
0d8e52  jnb 0xfd82.0xf,0x0d8e74
0d8e56  jnb 0xfd80.0x6,0x0d8e62
0d8e5a  movb RL4,0x2233
0d8e5e  cmpb RL4,#0x0
0d8e60  jmpr cc_NE,0x0d8e6e
0d8e62  LAB_0d8e62: jnb 0xfd1c.0xf,0x0d8e74
0d8e66  movb RL4,0x2269
0d8e6a  cmpb RL4,#0x0
0d8e6c  jmpr cc_EQ,0x0d8e74
0d8e6e  LAB_0d8e6e: mov 0xd388,0xff1c
0d8e72  jmpr cc_UC,0x0d8eb8
0d8e74  LAB_0d8e74: mov r4,0xd3e4
0d8e78  cmp r4,0xd3cc
0d8e7c  jmpr cc_SGE,0x0d8eb0
0d8e7e  jb 0xfd84.0x1,0x0d8e8e
0d8e82  jnb 0xfd14.0x8,0x0d8eb0
0d8e86  movb RL4,0x2296
0d8e8a  cmpb RL4,#0x0
0d8e8c  jmpr cc_EQ,0x0d8eb0
0d8e8e  LAB_0d8e8e: mov r12,0xd3c4
0d8e92  calls 0x098e8e
0d8e96  mov [-r0],r4
0d8e98  mov r12,0xd3e4
0d8e9c  calls 0x098e8e
0d8ea0  mov r12,r4
0d8ea2  mov r13,[r0+]
0d8ea4  calls 0x098770
0d8ea8  shr r4,#0x1
0d8eaa  mov 0xd388,r4
0d8eae  jmpr cc_UC,0x0d8eb8
0d8eb0  LAB_0d8eb0: mov r4,#0x8000
0d8eb4  mov 0xd388,r4
0d8eb8  LAB_0d8eb8: mov r12,#0x4
0d8eba  mov r13,0xd388
0d8ebe  shr r13,#0xd
0d8ec0  calls 0x09909e
0d8ec4  mov r9,r4
0d8ec6  movbz r4,0xe34f
0d8eca  cmp r9,r4
0d8ecc  jmpr cc_ULE,0x0d8f02
0d8ece  mov r12,#0x4
0d8ed0  sub r12,r9
0d8ed2  add r12,#0x1
0d8ed4  shl r12,#0x8
0d8ed6  mov r13,#0x2000
0d8eda  mov r14,#0x8
0d8edc  calls 0x098cda
0d8ee0  mov r12,r4
0d8ee2  mov r13,0x19b0
0d8ee6  calls 0x09909e
0d8eea  cmp r4,0xd388
0d8eee  jmpr cc_C,0x0d8ef8
0d8ef0  mov r4,r9
0d8ef2  movb 0xe34f,RL4
0d8ef6  jmpr cc_UC,0x0d8f08
0d8ef8  LAB_0d8ef8: mov r4,r9
0d8efa  subb RL4,#0x1
0d8efc  movb 0xe34f,RL4
0d8f00  jmpr cc_UC,0x0d8f08
0d8f02  LAB_0d8f02: mov r4,r9
0d8f04  movb 0xe34f,RL4
0d8f08  LAB_0d8f08: mov r9,[r0+]
0d8f0a  rets
*/
