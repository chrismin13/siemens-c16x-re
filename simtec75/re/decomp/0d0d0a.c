// tq_to_air_and_spark @ 0d0d0a  (442 bytes)

/* E508 = max(0, min(E578, E55E - E61E) + idle D D3B6 + anti-jerk E5FA) (704D3 = 1 forces this
   branch); air request from E576 + D3B4 */

void tq_to_air_and_spark(void)

{
  undefined2 uVar1;
  short sVar2;
  short sVar3;
  
  if ((v_tq_ctrl_flags & 2) == 0) {
    return;
  }
  v_tq_act_minus_catret = lib_sub_sat_s16(v_tq_act,v_cat_heat_retard);
  v_tq_spark_req_lim = v_tq_req_fast;
  if (v_tq_act_minus_catret <= v_tq_req_fast) {
    v_tq_spark_req_lim = v_tq_act_minus_catret;
  }
  uVar1 = lib_add_sat_s16(v_tq_spark_req_lim,v_idle_tq_spark);
  v_tq_spark_req_corr = lib_add_sat_s16(uVar1,v_antijerk_tq);
  if (v_tq_spark_req_corr < 1) {
    v_tq_spark_req_corr = 0;
  }
  if (v_tq_air_req_reserve < 1) {
    v_tq_spark_reserve_red = 0;
  }
  else {
    v_tq_spark_reserve_red =
         lib_muldiv_s16_u16_s16_rnd_sat(v_tq_ind_req,v_tq_act,v_tq_air_req_reserve);
  }
  sVar2 = lib_sub_sat_s16(v_tq_spark_req_corr,v_tq_spark_reserve_red);
  if ((v_eng_flags & 4) == 0) {
    if ((sVar2 < c_spark_win_lo_drive) || (c_spark_win_hi_drive < sVar2)) {
LAB_0d0dd0:
      v_tq_flags2 = v_tq_flags2 | 1;
      goto LAB_0d0dfe;
    }
    sVar3 = lib_add_sat_s16(c_spark_win_lo_drive,c_spark_win_hyst_lo_drive);
    if ((sVar2 < sVar3) && ((v_tq_flags2 & 1) != 0)) goto LAB_0d0dfe;
    sVar3 = lib_sub_sat_s16(c_spark_win_hi_drive,c_spark_win_hyst_hi_drive);
  }
  else {
    if ((sVar2 < c_spark_win_lo_idle) || (c_spark_win_hi_idle < sVar2)) goto LAB_0d0dd0;
    sVar3 = lib_add_sat_s16(c_spark_win_lo_idle,c_spark_win_hyst_lo_idle);
    if ((sVar2 < sVar3) && ((v_tq_flags2 & 1) != 0)) goto LAB_0d0dfe;
    sVar3 = lib_sub_sat_s16(c_spark_win_hi_idle,c_spark_win_hyst_hi_idle);
  }
  if ((sVar2 <= sVar3) || ((v_tq_flags2 & 1) == 0)) {
    v_tq_flags2 = v_tq_flags2 & 0xfffe;
  }
LAB_0d0dfe:
  if ((((bool)((byte)v_tq_flags2 & 1 & (byte)((v_tq_ctrl_flags & 4) >> 2))) ||
      (c_spark_interv_force != '\0')) && (c_tq_coord_spark_veto == '\0')) {
    v_tq_flags2 = v_tq_flags2 | 2;
  }
  else {
    v_tq_flags2 = v_tq_flags2 & 0xfffd;
  }
  if ((DAT_00fd24 & 0x2000) == 0) {
    v_tq_spark_req_res = v_tq_spark_reserve_red;
  }
  else {
    v_tq_spark_req_res = v_tq_ind_req;
  }
  if ((v_tq_flags2 & 2) == 0) {
    v_tq_spark_req_sel = v_tq_spark_req_res;
  }
  else {
    v_tq_spark_req_sel = v_tq_spark_req_corr;
  }
  if (c_tq_test_mode == '\0') {
    v_tq_req_spark = v_tq_spark_req_sel;
    v_tq_air_req = lib_add_sat_s16(v_tq_req_air,v_idle_tq_p);
    if (v_tq_air_req < 1) {
      v_tq_air_req = 0;
    }
  }
  else {
    v_tq_req_spark = c_tq_test_fixed_req;
    v_tq_air_req = c_tq_test_fixed_req;
  }
  v_tq_air_req_eff = lib_div_s16_u16_rnd_l(v_tq_air_req >> 1,v_tq_eff_air);
  v_tq_air_req_ind = v_tq_min_ind;
  if (v_tq_min_ind <= v_tq_air_req_eff) {
    v_tq_air_req_ind = v_tq_air_req_eff;
  }
  v_air_charge_sp = lib_map2d_u16_x8y16(0xa2a0,v_rpm32,v_tq_air_req_ind);
  return;
}


/* ---- disassembly ----
0d0d0a  mov [-r0],r8
0d0d0c  jb 0xfd6c.0x1,0x0d0d14
0d0d10  jmpa cc_UC,0x0d0ec0
0d0d14  LAB_0d0d14: mov r12,0xe55e
0d0d18  mov r13,0xe61e
0d0d1c  calls 0x0a4e2a
0d0d20  mov 0xe516,r4
0d0d24  mov r8,0xe578
0d0d28  cmp r8,0xe516
0d0d2c  jmpr cc_SGE,0x0d0d34
0d0d2e  mov r8,0xe578
0d0d32  jmpr cc_UC,0x0d0d38
0d0d34  LAB_0d0d34: mov r8,0xe516
0d0d38  LAB_0d0d38: mov 0xe506,r8
0d0d3c  mov r12,r8
0d0d3e  mov r13,0xd3b6
0d0d42  calls 0x0a4270
0d0d46  mov r12,r4
0d0d48  mov r13,0xe5fa
0d0d4c  calls 0x0a4270
0d0d50  mov r8,r4
0d0d52  cmp r8,#0x0
0d0d54  jmpr cc_SLE,0x0d0d58
0d0d56  jmpr cc_UC,0x0d0d5a
0d0d58  LAB_0d0d58: mov r8,#0x0
0d0d5a  LAB_0d0d5a: mov 0xe50e,r8
0d0d5e  mov r12,0xcffc
0d0d62  cmp r12,#0x0
0d0d64  jmpr cc_SLE,0x0d0d7c
0d0d66  mov r12,0xe588
0d0d6a  mov r13,0xe55e
0d0d6e  mov r14,0xcffc
0d0d72  calls 0x0a4550
0d0d76  mov 0xe514,r4
0d0d7a  jmpr cc_UC,0x0d0d80
0d0d7c  LAB_0d0d7c: mov 0xe514,0xff1c
0d0d80  LAB_0d0d80: mov r12,0xe50e
0d0d84  mov r13,0xe514
0d0d88  calls 0x0a4e2a
0d0d8c  mov r8,r4
0d0d8e  jnb 0xfdbe.0x2,0x0d0dc4
0d0d92  cmp r8,0x998
0d0d96  jmpr cc_SLT,0x0d0dd0
0d0d98  cmp r8,0x99a
0d0d9c  jmpr cc_SGT,0x0d0dd0
0d0d9e  mov r12,0x998
0d0da2  mov r13,0x994
0d0da6  calls 0x0a4270
0d0daa  cmp r4,r8
0d0dac  jmpr cc_SLE,0x0d0db2
0d0dae  jb 0xfd6e.0x0,0x0d0dfe
0d0db2  LAB_0d0db2: mov r12,0x99a
0d0db6  mov r13,0x996
0d0dba  calls 0x0a4e2a
0d0dbe  cmp r4,r8
0d0dc0  jmpr cc_SGE,0x0d0dfc
0d0dc2  jmpr cc_UC,0x0d0df8
0d0dc4  LAB_0d0dc4: cmp r8,0x986
0d0dc8  jmpr cc_SLT,0x0d0dd0
0d0dca  cmp r8,0x988
0d0dce  jmpr cc_SLE,0x0d0dd4
0d0dd0  LAB_0d0dd0: bset 0xfd6e.0x0
0d0dd2  jmpr cc_UC,0x0d0dfe
0d0dd4  LAB_0d0dd4: mov r12,0x986
0d0dd8  mov r13,0x990
0d0ddc  calls 0x0a4270
0d0de0  cmp r4,r8
0d0de2  jmpr cc_SLE,0x0d0de8
0d0de4  jb 0xfd6e.0x0,0x0d0dfe
0d0de8  LAB_0d0de8: mov r12,0x988
0d0dec  mov r13,0x992
0d0df0  calls 0x0a4e2a
0d0df4  cmp r4,r8
0d0df6  jmpr cc_SGE,0x0d0dfc
0d0df8  LAB_0d0df8: jb 0xfd6e.0x0,0x0d0dfe
0d0dfc  LAB_0d0dfc: bclr 0xfd6e.0x0
0d0dfe  LAB_0d0dfe: bcmp 0xfd6e.0x0,0xfd6c.0x2
0d0e02  jmpr cc_C,0x0d0e0a
0d0e04  movb RL1,0x4d3
0d0e08  jmpr cc_EQ,0x0d0e14
0d0e0a  LAB_0d0e0a: movb RL1,0x4d4
0d0e0e  jmpr cc_NE,0x0d0e14
0d0e10  bset 0xfd6e.0x1
0d0e12  jmpr cc_UC,0x0d0e16
0d0e14  LAB_0d0e14: bclr 0xfd6e.0x1
0d0e16  LAB_0d0e16: jnb 0xfd24.0xd,0x0d0e24
0d0e1a  mov r8,0xe588
0d0e1e  mov 0xe510,r8
0d0e22  jmpr cc_UC,0x0d0e2c
0d0e24  LAB_0d0e24: mov r8,0xe514
0d0e28  mov 0xe510,r8
0d0e2c  LAB_0d0e2c: jnb 0xfd6e.0x1,0x0d0e3a
0d0e30  mov r8,0xe50e
0d0e34  mov 0xe512,r8
0d0e38  jmpr cc_UC,0x0d0e42
0d0e3a  LAB_0d0e3a: mov r8,0xe510
0d0e3e  mov 0xe512,r8
0d0e42  LAB_0d0e42: movb RL1,0x4e0
0d0e46  jmpr cc_EQ,0x0d0e52
0d0e48  mov r8,0x9d6
0d0e4c  mov 0xe508,r8
0d0e50  jmpr cc_UC,0x0d0e5a
0d0e52  LAB_0d0e52: mov r8,0xe512
0d0e56  mov 0xe508,r8
0d0e5a  LAB_0d0e5a: movb RL1,0x4e0
0d0e5e  jmpr cc_EQ,0x0d0e6a
0d0e60  mov r8,0x9d6
0d0e64  mov 0xe518,r8
0d0e68  jmpr cc_UC,0x0d0e84
0d0e6a  LAB_0d0e6a: mov r12,0xe576
0d0e6e  mov r13,0xd3b4
0d0e72  calls 0x0a4270
0d0e76  mov r8,r4
0d0e78  cmp r8,#0x0
0d0e7a  jmpr cc_SLE,0x0d0e7e
0d0e7c  jmpr cc_UC,0x0d0e80
0d0e7e  LAB_0d0e7e: mov r8,#0x0
0d0e80  LAB_0d0e80: mov 0xe518,r8
0d0e84  LAB_0d0e84: mov r12,0xe518
0d0e88  ashr r12,#0x1
0d0e8a  mov r13,0xe570
0d0e8e  calls 0x0a444a
0d0e92  mov 0xe51a,r4
0d0e96  mov r8,0xe54e
0d0e9a  cmp r8,0xe51a
0d0e9e  jmpr cc_SLE,0x0d0ea6
0d0ea0  mov r8,0xe54e
0d0ea4  jmpr cc_UC,0x0d0eaa
0d0ea6  LAB_0d0ea6: mov r8,0xe51a
0d0eaa  LAB_0d0eaa: mov 0xe50c,r8
0d0eae  mov r12,#0xa2a0
0d0eb2  movbz r13,0xcada
0d0eb6  mov r14,r8
0d0eb8  calls 0x0a3c84
0d0ebc  mov 0xe50a,r4
0d0ec0  LAB_0d0ec0: mov r8,[r0+]
0d0ec2  rets
*/
