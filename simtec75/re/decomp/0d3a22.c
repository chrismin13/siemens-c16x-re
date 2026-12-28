// tq_cyl_cut_request @ 0d3a22  (590 bytes)

/* Decides every 10 ms whether single injections are skipped to bring the torque down. Skipping is
   allowed (0xFD74.4, 0d3b28) in stock while the first-level limiter, a stability-control request
   (0xFD72.1) or the soft rev limiter (0xFD5E.5) is active; the first never happens in stock. If the
   torque that full spark retard still leaves, 0xE66C, is above the request 0xE578, 0xE668 = 0xE578
   / 0xE66C (32768 = 1.0), else 1.0; hard rev cut (0xFD5E.6) = 0. 0xE666 follows it and picks the
   pattern 0xCBB6 from map 0x92594, or cal 0x73A3B (8 = all) when 0xFD5E.6 and 0xFD5E.10 are both
   set (0d3c52). Also writes 0xE66E (always 1.0 in stock) and the smoothed retard factors
   0xE672/0xE676/0xE674. No part in normal driving */

void tq_cyl_cut_request(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  if (c_cyl_cut_lam_ovr_en == '\0') {
    if ((v_tq_ctrl_flags & 0x80) == 0) {
      v_cyl_eff_default = 0x8000;
    }
    else {
      v_cyl_eff_default = DAT_00e4f6;
    }
  }
  else {
    v_cyl_eff_default = c_cyl_cut_lam_ovr_val;
  }
  if ((((v_tq_interv_flags & 2) == 0) || (c_cyl_cut_esp_eff_en == '\0')) ||
     ((v_tq_ctrl_flags & 0x400) != 0)) {
    if (((v_cyl_eff_default < 0x8000) ||
        ((((((v_tq_interv_flags & 0x100) != 0 && (c_cyl_cut_tcu_eff_en != '\0')) &&
           ((v_tq_ctrl_flags & 0x200) != 0)) ||
          (((v_tq_ctrl_flags & 8) != 0 && (c_cyl_cut_flag3_eff_en != '\0')))) ||
         (((v_tq_ctrl_flags & 0x10) != 0 && (c_cyl_cut_flag4_eff_en != '\0')))))) ||
       (((v_idle_revlim_flags & 0x20) != 0 && (c_cyl_cut_revlim_eff_en != '\0')))) {
      v_cyl_cut_eff_weight = 0x8000;
    }
    else {
      v_cyl_cut_eff_weight = c_cyl_cut_eff_base;
    }
  }
  else {
    v_cyl_cut_eff_weight = DAT_00e4f8;
  }
  DAT_00e67c = lib_map1d_u16_x8(0xa59c,v_rpm32);
  if ((((((c_cyl_cut_force_allow == '\0') && ((v_tq_flags2 & 4) == 0)) &&
        (((v_tq_ctrl_flags & 0x40) != 0 ||
         ((c_cyl_cut_flag5_dis != '\0' || ((v_tq_ctrl_flags & 0x20) == 0)))))) &&
       (((v_tq_interv_flags & 2) == 0 ||
        ((c_cyl_cut_esp_dis != '\0' || ((v_tq_ctrl_flags & 0x400) != 0)))))) &&
      (((((v_idle_revlim_flags & 0x20) == 0 || (c_cyl_cut_revlim_dis != '\0')) &&
        (((v_tq_ctrl_flags & 8) == 0 || (c_cyl_cut_flag3_en != '\0')))) &&
       (((v_tq_ctrl_flags & 0x10) == 0 || (c_cyl_cut_flag4_en != '\0')))))) &&
     ((((((v_tq_interv_flags & 0x100) == 0 || (DAT_00e644 != 0)) || (c_cyl_cut_tcu_dis != '\0')) ||
       (((v_tq_ctrl_flags & 0x100) != 0 && (c_cyl_cut_tcu_flag8_en == '\0')))) ||
      (v_tq_target <= DAT_00e67c + -0x8000)))) {
    DAT_00fd74 = DAT_00fd74 & 0xffef;
  }
  else {
    DAT_00fd74 = DAT_00fd74 | 0x10;
  }
  if (v_ign_retard_eff <= DAT_00e672) {
    v_ign_retard_eff_lag =
         lib_ratelim_dn_u16(v_ign_retard_eff,v_ign_retard_eff_lag,c_cyl_cut_ign_ratelim_a);
    uVar1 = lib_sub_sat_u16(v_ign_retard_eff_lag,v_ign_retard_eff);
    uVar4 = v_ign_retard_eff_lag;
    if (uVar1 < c_cyl_cut_ign_gap) goto LAB_0d3b66;
  }
  uVar4 = v_ign_retard_eff;
LAB_0d3b66:
  v_ign_retard_eff_slow = lib_ratelim_dn_u16(uVar4,v_ign_retard_eff_slow,c_cyl_cut_ign_ratelim_b);
  DAT_00e672 = v_ign_retard_eff;
  uVar2 = lib_sub_sat_u16(0x8000,v_cyl_cut_eff_weight);
  uVar2 = lib_mul_u16_shr15_sat(uVar2,v_ign_retard_eff_slow);
  uVar3 = lib_mul_u16_shr15_sat(v_ign_eff_base,v_cyl_cut_eff_weight);
  DAT_00e66a = lib_add_sat_u16(uVar3,uVar2);
  uVar2 = lib_mul_u16_shr15_sat(0x8000,DAT_00e66a);
  uVar2 = lib_mul_u16_shr15_sat(v_tq_lam_eff_base,uVar2);
  v_tq_reach_ign = lib_mul_s16_u16_shr15_sat(v_tq_act_base,uVar2);
  if ((v_idle_revlim_flags & 0x40) == 0) {
    if (c_cyl_cut_force_en == '\0') {
      if (((DAT_00fd74 & 0x10) == 0) || (v_tq_reach_ign <= v_tq_req_fast)) {
        DAT_00e668 = 0x8000;
      }
      else {
        uVar4 = lib_div_shl16_rnd_sat(v_tq_req_fast,v_tq_reach_ign);
        DAT_00e668 = uVar4 >> 1;
      }
    }
    else {
      DAT_00e668 = c_cyl_cut_force_val;
    }
  }
  else {
    DAT_00e668 = 0;
  }
  uVar4 = lib_sub_sat_u16(DAT_00e668,v_cyl_cut_eff);
  if (((c_cyl_cut_hyst < uVar4) || (0x8000 - c_cyl_cut_hyst <= DAT_00e668)) ||
     (DAT_00e668 < v_cyl_cut_eff)) {
    v_cyl_cut_eff = DAT_00e668;
  }
  if (((v_idle_revlim_flags & 0x40) == 0) || ((v_idle_revlim_flags & 0x400) == 0)) {
    v_cyl_cut_pattern_req = lib_step1d_u8_x16(0xa594,v_cyl_cut_eff);
  }
  else {
    v_cyl_cut_pattern_req = c_cyl_cut_hard_n;
  }
  tq_cyl_cut_apply();
  return;
}


/* ---- disassembly ----
0d3a22  mov [-r0],r8
0d3a24  movb RL1,0x481
0d3a28  jmpr cc_EQ,0x0d3a34
0d3a2a  mov r12,0x58e
0d3a2e  mov 0xe66e,r12
0d3a32  jmpr cc_UC,0x0d3a4a
0d3a34  LAB_0d3a34: jnb 0xfd6c.0x7,0x0d3a42
0d3a38  mov r8,0xe4f6
0d3a3c  mov 0xe66e,r8
0d3a40  jmpr cc_UC,0x0d3a4a
0d3a42  LAB_0d3a42: mov r8,#0x8000
0d3a46  mov 0xe66e,r8
0d3a4a  LAB_0d3a4a: jnb 0xfd72.0x1,0x0d3a62
0d3a4e  movb RL1,0x482
0d3a52  jmpr cc_EQ,0x0d3a62
0d3a54  jb 0xfd6c.0xa,0x0d3a62
0d3a58  mov r8,0xe4f8
0d3a5c  mov 0xe678,r8
0d3a60  jmpr cc_UC,0x0d3aaa
0d3a62  LAB_0d3a62: mov r8,0xe66e
0d3a66  cmp r8,#0x8000
0d3a6a  jmpr cc_C,0x0d3a98
0d3a6c  jnb 0xfd72.0x8,0x0d3a7a
0d3a70  movb RL1,0x484
0d3a74  jmpr cc_EQ,0x0d3a7a
0d3a76  jb 0xfd6c.0x9,0x0d3a98
0d3a7a  LAB_0d3a7a: jnb 0xfd6c.0x3,0x0d3a84
0d3a7e  movb RL1,0x483
0d3a82  jmpr cc_NE,0x0d3a98
0d3a84  LAB_0d3a84: jnb 0xfd6c.0x4,0x0d3a8e
0d3a88  movb RL1,0x486
0d3a8c  jmpr cc_NE,0x0d3a98
0d3a8e  LAB_0d3a8e: jnb 0xfd5e.0x5,0x0d3aa2
0d3a92  movb RL1,0x485
0d3a96  jmpr cc_EQ,0x0d3aa2
0d3a98  LAB_0d3a98: mov r8,#0x8000
0d3a9c  mov 0xe678,r8
0d3aa0  jmpr cc_UC,0x0d3aaa
0d3aa2  LAB_0d3aa2: mov r8,0x59c
0d3aa6  mov 0xe678,r8
0d3aaa  LAB_0d3aaa: mov r12,#0xa59c
0d3aae  movbz r13,0xcada
0d3ab2  calls 0x0a35ae
0d3ab6  mov 0xe67c,r4
0d3aba  movb RL1,0x4da
0d3abe  jmpa cc_NE,0x0d3b28
0d3ac2  jb 0xfd6e.0x2,0x0d3b28
0d3ac6  jb 0xfd6c.0x6,0x0d3ad4
0d3aca  movb RL2,0x4db
0d3ace  jmpr cc_NE,0x0d3ad4
0d3ad0  jb 0xfd6c.0x5,0x0d3b28
0d3ad4  LAB_0d3ad4: jnb 0xfd72.0x1,0x0d3ae2
0d3ad8  movb RL1,0x496
0d3adc  jmpr cc_NE,0x0d3ae2
0d3ade  jnb 0xfd6c.0xa,0x0d3b28
0d3ae2  LAB_0d3ae2: jnb 0xfd5e.0x5,0x0d3aec
0d3ae6  movb RL1,0x49a
0d3aea  jmpr cc_EQ,0x0d3b28
0d3aec  LAB_0d3aec: jnb 0xfd6c.0x3,0x0d3af6
0d3af0  movb RL1,0x497
0d3af4  jmpr cc_EQ,0x0d3b28
0d3af6  LAB_0d3af6: jnb 0xfd6c.0x4,0x0d3b00
0d3afa  movb RL1,0x49b
0d3afe  jmpr cc_EQ,0x0d3b28
0d3b00  LAB_0d3b00: jnb 0xfd72.0x8,0x0d3b2c
0d3b04  mov r8,0xe644
0d3b08  jmpr cc_NE,0x0d3b2c
0d3b0a  movb RL1,0x498
0d3b0e  jmpr cc_NE,0x0d3b2c
0d3b10  jnb 0xfd6c.0x8,0x0d3b1a
0d3b14  movb RL2,0x499
0d3b18  jmpr cc_EQ,0x0d3b2c
0d3b1a  LAB_0d3b1a: mov r8,0xe67c
0d3b1e  add r8,#0x8000
0d3b22  cmp r8,0xe4e6
0d3b26  jmpr cc_SGE,0x0d3b2c
0d3b28  LAB_0d3b28: bset 0xfd74.0x4
0d3b2a  jmpr cc_UC,0x0d3b2e
0d3b2c  LAB_0d3b2c: bclr 0xfd74.0x4
0d3b2e  LAB_0d3b2e: mov r8,0xe672
0d3b32  cmp r8,0xd380
0d3b36  jmpr cc_C,0x0d3b5c
0d3b38  mov r12,0xd380
0d3b3c  mov r13,0xe676
0d3b40  mov r14,0x652
0d3b44  calls 0x0a479e
0d3b48  mov 0xe676,r4
0d3b4c  mov r12,r4
0d3b4e  mov r13,0xd380
0d3b52  calls 0x0a4eb2
0d3b56  cmp r4,0x5dc
0d3b5a  jmpr cc_C,0x0d3b62
0d3b5c  LAB_0d3b5c: mov r8,0xd380
0d3b60  jmpr cc_UC,0x0d3b66
0d3b62  LAB_0d3b62: mov r8,0xe676
0d3b66  LAB_0d3b66: mov r12,r8
0d3b68  mov r13,0xe674
0d3b6c  mov r14,0x654
0d3b70  calls 0x0a479e
0d3b74  mov 0xe674,r4
0d3b78  mov r8,0xd380
0d3b7c  mov 0xe672,r8
0d3b80  mov r12,#0x8000
0d3b84  mov r13,0xe678
0d3b88  calls 0x0a4eb2
0d3b8c  mov r12,r4
0d3b8e  mov r13,0xe674
0d3b92  calls 0x0a4b7c
0d3b96  mov r8,r4
0d3b98  mov r12,0xe766
0d3b9c  mov r13,0xe678
0d3ba0  calls 0x0a4b7c
0d3ba4  mov r12,r4
0d3ba6  mov r13,r8
0d3ba8  calls 0x0a42e6
0d3bac  mov 0xe66a,r4
0d3bb0  mov r12,#0x8000
0d3bb4  mov r13,r4
0d3bb6  calls 0x0a4b7c
0d3bba  mov r13,r4
0d3bbc  mov r12,0xcfd6
0d3bc0  calls 0x0a4b7c
0d3bc4  mov r13,r4
0d3bc6  mov r12,0xe55c
0d3bca  calls 0x0a4a5a
0d3bce  mov 0xe66c,r4
0d3bd2  jnb 0xfd5e.0x6,0x0d3bdc
0d3bd6  mov 0xe668,0xff1c
0d3bda  jmpr cc_UC,0x0d3c14
0d3bdc  LAB_0d3bdc: movb RL1,0x47e
0d3be0  jmpr cc_EQ,0x0d3bec
0d3be2  mov r8,0x592
0d3be6  mov 0xe668,r8
0d3bea  jmpr cc_UC,0x0d3c14
0d3bec  LAB_0d3bec: jnb 0xfd74.0x4,0x0d3c0c
0d3bf0  mov r8,0xe66c
0d3bf4  cmp r8,0xe578
0d3bf8  jmpr cc_SLE,0x0d3c0c
0d3bfa  mov r12,0xe578
0d3bfe  mov r13,r8
0d3c00  calls 0x0a4504
0d3c04  shr r4,#0x1
0d3c06  mov 0xe668,r4
0d3c0a  jmpr cc_UC,0x0d3c14
0d3c0c  LAB_0d3c0c: mov r8,#0x8000
0d3c10  mov 0xe668,r8
0d3c14  LAB_0d3c14: mov r12,0xe668
0d3c18  mov r13,0xe666
0d3c1c  calls 0x0a4eb2
0d3c20  cmp r4,0x590
0d3c24  jmpr cc_UGT,0x0d3c3e
0d3c26  mov r8,#0x8000
0d3c2a  sub r8,0x590
0d3c2e  cmp r8,0xe668
0d3c32  jmpr cc_ULE,0x0d3c3e
0d3c34  mov r8,0xe668
0d3c38  cmp r8,0xe666
0d3c3c  jmpr cc_NC,0x0d3c46
0d3c3e  LAB_0d3c3e: mov r8,0xe668
0d3c42  mov 0xe666,r8
0d3c46  LAB_0d3c46: jnb 0xfd5e.0x6,0x0d3c58
0d3c4a  jnb 0xfd5e.0xa,0x0d3c58
0d3c4e  movb RL1,0x3a3b
0d3c52  movb 0xcbb6,RL1
0d3c56  jmpr cc_UC,0x0d3c68
0d3c58  LAB_0d3c58: mov r12,#0xa594
0d3c5c  mov r13,0xe666
0d3c60  calls 0x0a4014
0d3c64  movb 0xcbb6,RL4
0d3c68  LAB_0d3c68: calls 0x0d0ce4
0d3c6c  mov r8,[r0+]
0d3c6e  rets
*/
