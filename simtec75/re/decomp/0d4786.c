// fuel_transient_comp @ 0d4786  (1258 bytes)

/* CORRECTS sens_e6b4_model in 11_tq.tsv: per-segment transient (wall-film) fuel compensation;
   recomputes base fuel, filters its step change into a fast and a slow PT1 part, result 0xE6B4 is
   added to each injection by 0d5f32 */

void fuel_transient_comp(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  ushort uVar4;
  short sVar5;
  undefined2 uVar6;
  ushort uVar7;
  undefined4 uVar8;
  
  fuel_base_quantity();
  if ((bool)((byte)((v_eng_flags & 2) >> 1) | (byte)v_eng_flags & 1)) {
    v_fuel_tc_neg_hold = 0xff;
    v_fuel_tc = 0;
    v_fuel_tc_step = 0;
    v_fuel_tc_in_fast = 0;
    v_fuel_tc_in_slow = 0;
    v_fuel_tc_fast_x = 0;
    v_fuel_tc_slow_x = 0;
    v_fuel_tc_fast_frac = 0;
    v_fuel_tc_fast = 0;
    v_fuel_tc_slow_frac = 0;
    v_fuel_tc_slow = 0;
    v_fuel_tc_fast_out = 0;
    v_fuel_tc_slow_out = 0;
    v_fuel_tc_sum = 0;
    v_fuel_tc_adapt_fac = 0;
    v_fuel_tc_base_prev = 0;
    DAT_00fd76 = DAT_00fd76 & 0x7fff;
    return;
  }
  uVar6 = v_fuel_tc_base_prev;
  if ((DAT_00fd76 & 0x8000) == 0) {
    DAT_00fd76 = DAT_00fd76 | 0x8000;
    uVar6 = v_fuel_base;
  }
  uVar4 = lib_sub_u16_sat_s16(v_fuel_base,uVar6);
  uVar7 = uVar4;
  if ((short)uVar4 < 0) {
    uVar7 = -uVar4;
  }
  if (uVar7 < v_fuel_tc_step_min) {
    v_fuel_tc_step = 0;
LAB_0d4818:
    DAT_00fd78 = DAT_00fd78 | 1;
  }
  else {
    if (-1 < (short)uVar4) {
      v_fuel_tc_step = (short)uVar4 >> 3;
      goto LAB_0d4818;
    }
    v_fuel_tc_step = -((short)-uVar4 >> 3);
    DAT_00fd78 = DAT_00fd78 & 0xfffe;
  }
  v_fuel_tc_base_prev = v_fuel_base;
  if ((DAT_00fd78 & 1) == 0) {
    lib_axis_set_a_u8(0xc07,0x1c,v_rpm32);
    lib_axis_set_b_u8(0xc10,0x1c,v_air_charge_pred._1_1_);
    uVar1 = lib_split2d_u8((short)&m_fuel_tc_fast_load_dn,0x1c);
    lib_axis_set_b_u8(0xc19,0x1c,v_ect);
    uVar2 = lib_split2d_u8((short)&m_fuel_tc_fast_ect_dn,0x1c);
    sVar5 = lib_mul_s16_u16_sat(v_fuel_tc_step,uVar2);
    v_fuel_tc_in_fast = lib_mul_s16_u8_shr7_sat(sVar5 >> 1,uVar1);
  }
  else {
    lib_axis_set_a_u8(0xc07,0x1c,v_rpm32);
    lib_axis_set_b_u8(0xc10,0x1c,v_air_charge_pred._1_1_);
    uVar1 = lib_split2d_u8((short)&m_fuel_tc_fast_load_up,0x1c);
    lib_axis_set_b_u8(0xc19,0x1c,v_ect);
    uVar2 = lib_split2d_u8((short)&m_fuel_tc_fast_ect_up,0x1c);
    sVar5 = lib_mul_s16_u16_sat(v_fuel_tc_step,uVar2);
    v_fuel_tc_in_fast = lib_mul_s16_u8_shr7_sat(sVar5 >> 1,uVar1);
  }
  if ((DAT_00fd78 & 1) == 0) {
    lib_axis_set_b_u8(0xc10,0x1c,v_air_charge_pred._1_1_);
    uVar1 = lib_split2d_u8((short)&m_fuel_tc_slow_load_dn,0x1c);
    lib_axis_set_b_u8(0xc19,0x1c,v_ect);
    uVar2 = lib_split2d_u8((short)&m_fuel_tc_slow_ect_dn,0x1c);
    sVar5 = lib_mul_s16_u16_sat(v_fuel_tc_step,uVar2);
    v_fuel_tc_in_slow = lib_mul_s16_u8_shr7_sat(sVar5 >> 1,uVar1);
  }
  else {
    lib_axis_set_b_u8(0xc10,0x1c,v_air_charge_pred._1_1_);
    uVar1 = lib_split2d_u8((short)&m_fuel_tc_slow_load_up,0x1c);
    lib_axis_set_b_u8(0xc19,0x1c,v_ect);
    uVar2 = lib_split2d_u8((short)&m_fuel_tc_slow_ect_up,0x1c);
    sVar5 = lib_mul_s16_u16_sat(v_fuel_tc_step,uVar2);
    v_fuel_tc_in_slow = lib_mul_s16_u8_shr7_sat(sVar5 >> 1,uVar1);
  }
  uVar6 = v_fuel_tc_in_slow;
  if (((v_eng_flags & 0x10) == 0) && ((v_eng_flags & 0x20) == 0)) {
    v_fuel_tc_slow_x = v_fuel_tc_in_slow;
    v_fuel_tc_fast_x = v_fuel_tc_in_fast;
  }
  else {
    bVar3 = c_fuel_tc_overrun_slow_frac;
    if ((v_eng_flags & 0x10) == 0) {
      bVar3 = c_fuel_tc_fc_slow_frac;
    }
    v_fuel_tc_slow_x = lib_mul_s16_u16_shr16(v_fuel_tc_in_slow,(ushort)bVar3 << 8);
    uVar6 = lib_sub_sat_s16(uVar6,v_fuel_tc_slow_x);
    v_fuel_tc_fast_x = lib_add_sat_s16(v_fuel_tc_in_fast,uVar6);
  }
  if ((DAT_00fd78 & 1) == 0) {
    lib_axis_set_a_u8(0xc07,0x1c,v_rpm32);
    bVar3 = lib_split1d_u8((short)&m_fuel_tc_fast_k_dn,0x1c);
  }
  else {
    lib_axis_set_a_u8(0xc07,0x1c,v_rpm32);
    bVar3 = lib_split1d_u8((short)&m_fuel_tc_fast_k_up,0x1c);
  }
  if ((v_eng_flags & 4) != 0) {
    bVar3 = lib_sub_sat_u8(bVar3,c_fuel_tc_idle_fast_k_sub);
  }
  uVar6 = lib_shl3_sat_s16(v_fuel_tc_fast_x);
  uVar8 = lib_pt1_hl32(v_fuel_tc_fast_frac,v_fuel_tc_fast,uVar6,(ushort)bVar3 << 7);
  v_fuel_tc_fast = (ushort)((uint)uVar8 >> 0x10);
  v_fuel_tc_fast_frac = (undefined2)uVar8;
  lib_axis_set_a_u16(0x11e0,0x1c,v_fuel_base);
  uVar4 = lib_split1d_u16((short)&m_fuel_tc_fast_db,0x1c);
  uVar7 = v_fuel_tc_fast;
  if ((short)v_fuel_tc_fast < 0) {
    uVar7 = -v_fuel_tc_fast;
  }
  if (uVar7 < uVar4) {
    v_fuel_tc_fast_out = 0;
  }
  else {
    v_fuel_tc_fast_out = v_fuel_tc_fast;
  }
  if ((DAT_00fd78 & 1) == 0) {
    lib_axis_set_a_u8(0xc07,0x1c,v_rpm32);
    bVar3 = lib_split1d_u8((short)&m_fuel_tc_slow_k_dn,0x1c);
  }
  else {
    lib_axis_set_a_u8(0xc07,0x1c,v_rpm32);
    bVar3 = lib_split1d_u8((short)&m_fuel_tc_slow_k_up,0x1c);
  }
  uVar6 = lib_shl3_sat_s16(v_fuel_tc_slow_x);
  uVar8 = lib_pt1_hl32(v_fuel_tc_slow_frac,v_fuel_tc_slow,uVar6,(ushort)bVar3 << 7);
  v_fuel_tc_slow = (ushort)((uint)uVar8 >> 0x10);
  v_fuel_tc_slow_frac = (undefined2)uVar8;
  lib_axis_set_a_u16(0x11e0,0x1c,v_fuel_base);
  uVar4 = lib_split1d_u16((short)&m_fuel_tc_slow_db,0x1c);
  uVar7 = v_fuel_tc_slow;
  if ((short)v_fuel_tc_slow < 0) {
    uVar7 = -v_fuel_tc_slow;
  }
  if (uVar7 < uVar4) {
    v_fuel_tc_slow_out = 0;
  }
  else {
    v_fuel_tc_slow_out = v_fuel_tc_slow;
  }
  v_fuel_tc_sum = lib_add_sat_s16(v_fuel_tc_fast_out,v_fuel_tc_slow_out);
  if ((v_drv_flags2 & 0x2000) == 0) {
    lib_axis_set_a_u16(0x12a6,0x1c,v_misf_warmup_blend);
    v_fuel_tc_warmup_aux = lib_split1d_u8((short)&m_fuel_tc_aux_gain,0x1c);
  }
  else {
    v_fuel_tc_warmup_aux = 0;
  }
  if ((v_mon_faults_b & 0x80) != 0) {
    if (0 < v_fuel_tc_sum) {
      v_fuel_tc = lib_muldiv_s16_u16_u16_trunc_sat(v_fuel_tc_sum,v_fuel_tc_adapt_fac,0x2000);
      goto LAB_0d4bd4;
    }
    if (c_fuel_tc_adapt_neg_en != '\0') {
      v_fuel_tc = lib_muldiv_u16_s16_u16_rnd_sat(0x2000,v_fuel_tc_sum,v_fuel_tc_adapt_fac);
      goto LAB_0d4bd4;
    }
  }
  v_fuel_tc = v_fuel_tc_sum;
LAB_0d4bd4:
  if ((0 < v_fuel_tc_sum) && (v_fuel_tc_astart_cnt != 0)) {
    lib_axis_set_a_u16(0x11d6,0x1c,v_fuel_tc_astart_cnt);
    uVar1 = lib_split1d_u8((short)&m_fuel_tc_astart_gain,0x1c);
    lib_axis_set_a_u8(0xc22,0x1c,v_ect_start);
    uVar2 = lib_split1d_u8((short)&m_fuel_tc_astart_ect,0x1c);
    uVar7 = lib_mul_u8_shr8(uVar1,uVar2);
    sVar5 = lib_add_sat_u16((uVar7 & 0xff) << 6,(ushort)v_fuel_tc_warmup_aux << 6);
    v_fuel_tc = lib_muldiv_s16_u16_u16_trunc_sat(v_fuel_tc,sVar5 + 0x4000,0x4000);
  }
  if ((v_fuel_tc_neg_hold != '\0') &&
     (v_fuel_tc_neg_hold = v_fuel_tc_neg_hold + -1, v_fuel_tc_sum < 0)) {
    v_fuel_tc = 0;
  }
  if (v_fuel_tc_astart_cnt != 0) {
    v_fuel_tc_astart_cnt = v_fuel_tc_astart_cnt + -1;
  }
  return;
}


/* ---- disassembly ----
0d4786  mov [-r0],r8
0d4788  mov [-r0],r6
0d478a  calls 0x0aac5e
0d478e  bcmp 0xfdbe.0x1,0xfdbe.0x0
0d4792  jmpr cc_NV,0x0d47da
0d4794  mov 0xe6d2,0xff1c
0d4798  bclr 0xfd76.0xf
0d479a  mov 0xe6b6,0xff1c
0d479e  mov 0xe6ba,0xff1c
0d47a2  mov 0xe6b8,0xff1c
0d47a6  mov 0xe6bc,0xff1c
0d47aa  mov 0xe6be,0xff1c
0d47ae  mov 0xe6c0,0xff1c
0d47b2  mov 0xe6c2,0xff1c
0d47b6  mov 0xe6c4,0xff1c
0d47ba  mov 0xe6c6,0xff1c
0d47be  mov 0xe6c8,0xff1c
0d47c2  mov 0xe6ca,0xff1c
0d47c6  mov 0xe6cc,0xff1c
0d47ca  movb 0xcbc9,0xff1e
0d47ce  mov 0xe6b4,0xff1c
0d47d2  mov 0xe6d0,0xff1c
0d47d6  jmpa cc_UC,0x0d4c6a
0d47da  LAB_0d47da: jnb 0xfd76.0xf,0x0d47e4
0d47de  mov r8,0xe6d2
0d47e2  jmpr cc_UC,0x0d47ea
0d47e4  LAB_0d47e4: mov r8,0xcc74
0d47e8  bset 0xfd76.0xf
0d47ea  LAB_0d47ea: mov r12,0xcc74
0d47ee  mov r13,r8
0d47f0  calls 0x0a4e66
0d47f4  mov r8,r4
0d47f6  cmp r8,#0x0
0d47f8  jmpr cc_SGE,0x0d4800
0d47fa  mov r6,r8
0d47fc  neg r6
0d47fe  jmpr cc_UC,0x0d4802
0d4800  LAB_0d4800: mov r6,r8
0d4802  LAB_0d4802: cmp r6,0xe6d4
0d4806  jmpr cc_NC,0x0d480e
0d4808  mov 0xe6b6,0xff1c
0d480c  jmpr cc_UC,0x0d4818
0d480e  LAB_0d480e: cmp r8,#0x0
0d4810  jmpr cc_SLT,0x0d481c
0d4812  ashr r8,#0x3
0d4814  mov 0xe6b6,r8
0d4818  LAB_0d4818: bset 0xfd78.0x0
0d481a  jmpr cc_UC,0x0d4828
0d481c  LAB_0d481c: neg r8
0d481e  ashr r8,#0x3
0d4820  neg r8
0d4822  mov 0xe6b6,r8
0d4826  bclr 0xfd78.0x0
0d4828  LAB_0d4828: mov r8,0xcc74
0d482c  mov 0xe6d2,r8
0d4830  jnb 0xfd78.0x0,0x0d4898
0d4834  mov r12,#0xc07
0d4838  mov r13,#0x1c
0d483c  movbz r14,0xcada
0d4840  calls 0x0a3002
0d4844  mov r12,#0xc10
0d4848  mov r13,#0x1c
0d484c  movbz r14,0xd6df
0d4850  calls 0x0a3058
0d4854  mov r12,#0x3657
0d4858  mov r13,#0x1c
0d485c  calls 0x0a31d8
0d4860  movb RL6,RL4
0d4862  mov r12,#0xc19
0d4866  mov r13,#0x1c
0d486a  movbz r14,0xcb55
0d486e  calls 0x0a3058
0d4872  mov r12,#0x37af
0d4876  mov r13,#0x1c
0d487a  calls 0x0a31d8
0d487e  movbz r13,RL4
0d4880  mov r12,0xe6b6
0d4884  calls 0x0a49da
0d4888  mov r12,r4
0d488a  ashr r12,#0x1
0d488c  movbz r13,RL6
0d488e  calls 0x0a4996
0d4892  mov 0xe6b8,r4
0d4896  jmpr cc_UC,0x0d48fa
0d4898  LAB_0d4898: mov r12,#0xc07
0d489c  mov r13,#0x1c
0d48a0  movbz r14,0xcada
0d48a4  calls 0x0a3002
0d48a8  mov r12,#0xc10
0d48ac  mov r13,#0x1c
0d48b0  movbz r14,0xd6df
0d48b4  calls 0x0a3058
0d48b8  mov r12,#0x35d7
0d48bc  mov r13,#0x1c
0d48c0  calls 0x0a31d8
0d48c4  movb RL6,RL4
0d48c6  mov r12,#0xc19
0d48ca  mov r13,#0x1c
0d48ce  movbz r14,0xcb55
0d48d2  calls 0x0a3058
0d48d6  mov r12,#0x372f
0d48da  mov r13,#0x1c
0d48de  calls 0x0a31d8
0d48e2  movbz r13,RL4
0d48e4  mov r12,0xe6b6
0d48e8  calls 0x0a49da
0d48ec  mov r12,r4
0d48ee  ashr r12,#0x1
0d48f0  movbz r13,RL6
0d48f2  calls 0x0a4996
0d48f6  mov 0xe6b8,r4
0d48fa  LAB_0d48fa: jnb 0xfd78.0x0,0x0d4952
0d48fe  mov r12,#0xc10
0d4902  mov r13,#0x1c
0d4906  movbz r14,0xd6df
0d490a  calls 0x0a3058
0d490e  mov r12,#0x3697
0d4912  mov r13,#0x1c
0d4916  calls 0x0a31d8
0d491a  movb RL6,RL4
0d491c  mov r12,#0xc19
0d4920  mov r13,#0x1c
0d4924  movbz r14,0xcb55
0d4928  calls 0x0a3058
0d492c  mov r12,#0x37ef
0d4930  mov r13,#0x1c
0d4934  calls 0x0a31d8
0d4938  movbz r13,RL4
0d493a  mov r12,0xe6b6
0d493e  calls 0x0a49da
0d4942  mov r12,r4
0d4944  ashr r12,#0x1
0d4946  movbz r13,RL6
0d4948  calls 0x0a4996
0d494c  mov 0xe6ba,r4
0d4950  jmpr cc_UC,0x0d49a4
0d4952  LAB_0d4952: mov r12,#0xc10
0d4956  mov r13,#0x1c
0d495a  movbz r14,0xd6df
0d495e  calls 0x0a3058
0d4962  mov r12,#0x3617
0d4966  mov r13,#0x1c
0d496a  calls 0x0a31d8
0d496e  movb RL6,RL4
0d4970  mov r12,#0xc19
0d4974  mov r13,#0x1c
0d4978  movbz r14,0xcb55
0d497c  calls 0x0a3058
0d4980  mov r12,#0x376f
0d4984  mov r13,#0x1c
0d4988  calls 0x0a31d8
0d498c  movbz r13,RL4
0d498e  mov r12,0xe6b6
0d4992  calls 0x0a49da
0d4996  mov r12,r4
0d4998  ashr r12,#0x1
0d499a  movbz r13,RL6
0d499c  calls 0x0a4996
0d49a0  mov 0xe6ba,r4
0d49a4  LAB_0d49a4: jb 0xfdbe.0x4,0x0d49ac
0d49a8  jnb 0xfdbe.0x5,0x0d49e6
0d49ac  LAB_0d49ac: jnb 0xfdbe.0x4,0x0d49b6
0d49b0  movb RL6,0x1b4
0d49b4  jmpr cc_UC,0x0d49ba
0d49b6  LAB_0d49b6: movb RL6,0x1b5
0d49ba  LAB_0d49ba: mov r8,0xe6ba
0d49be  mov r12,0xe6ba
0d49c2  movbz r13,RL6
0d49c4  shl r13,#0x8
0d49c6  calls 0x0a4a42
0d49ca  mov 0xe6be,r4
0d49ce  mov r12,r8
0d49d0  mov r13,r4
0d49d2  calls 0x0a4e2a
0d49d6  mov r13,r4
0d49d8  mov r12,0xe6b8
0d49dc  calls 0x0a4270
0d49e0  mov 0xe6bc,r4
0d49e4  jmpr cc_UC,0x0d49f6
0d49e6  LAB_0d49e6: mov r8,0xe6ba
0d49ea  mov 0xe6be,r8
0d49ee  mov r6,0xe6b8
0d49f2  mov 0xe6bc,r6
0d49f6  LAB_0d49f6: jnb 0xfd78.0x0,0x0d4a1a
0d49fa  mov r12,#0xc07
0d49fe  mov r13,#0x1c
0d4a02  movbz r14,0xcada
0d4a06  calls 0x0a3002
0d4a0a  mov r12,#0x35be
0d4a0e  mov r13,#0x1c
0d4a12  calls 0x0a3168
0d4a16  movb RL6,RL4
0d4a18  jmpr cc_UC,0x0d4a38
0d4a1a  LAB_0d4a1a: mov r12,#0xc07
0d4a1e  mov r13,#0x1c
0d4a22  movbz r14,0xcada
0d4a26  calls 0x0a3002
0d4a2a  mov r12,#0x35ae
0d4a2e  mov r13,#0x1c
0d4a32  calls 0x0a3168
0d4a36  movb RL6,RL4
0d4a38  LAB_0d4a38: jnb 0xfdbe.0x2,0x0d4a48
0d4a3c  movbz r12,RL6
0d4a3e  movbz r13,0x3a7
0d4a42  calls 0x0a4e94
0d4a46  movb RL6,RL4
0d4a48  LAB_0d4a48: mov r12,0xe6bc
0d4a4c  calls 0x0a4c48
0d4a50  mov r14,r4
0d4a52  mov r12,0xe6c0
0d4a56  mov r13,0xe6c2
0d4a5a  movbz r15,RL6
0d4a5c  shl r15,#0x7
0d4a5e  calls 0x0a43d6
0d4a62  mov 0xe6c0,r4
0d4a66  mov 0xe6c2,r5
0d4a6a  mov r12,#0x11e0
0d4a6e  mov r13,#0x1c
0d4a72  mov r14,0xcc74
0d4a76  calls 0x0a30b6
0d4a7a  mov r12,#0x1e9c
0d4a7e  mov r13,#0x1c
0d4a82  calls 0x0a31a0
0d4a86  mov r8,r4
0d4a88  mov r6,0xe6c2
0d4a8c  cmp r6,#0x0
0d4a8e  jmpr cc_SGE,0x0d4a98
0d4a90  mov r6,0xe6c2
0d4a94  neg r6
0d4a96  jmpr cc_UC,0x0d4a9c
0d4a98  LAB_0d4a98: mov r6,0xe6c2
0d4a9c  LAB_0d4a9c: cmp r8,r6
0d4a9e  jmpr cc_ULE,0x0d4aa6
0d4aa0  mov 0xe6c8,0xff1c
0d4aa4  jmpr cc_UC,0x0d4aae
0d4aa6  LAB_0d4aa6: mov r8,0xe6c2
0d4aaa  mov 0xe6c8,r8
0d4aae  LAB_0d4aae: jnb 0xfd78.0x0,0x0d4ad2
0d4ab2  mov r12,#0xc07
0d4ab6  mov r13,#0x1c
0d4aba  movbz r14,0xcada
0d4abe  calls 0x0a3002
0d4ac2  mov r12,#0x35c6
0d4ac6  mov r13,#0x1c
0d4aca  calls 0x0a3168
0d4ace  movb RL6,RL4
0d4ad0  jmpr cc_UC,0x0d4af0
0d4ad2  LAB_0d4ad2: mov r12,#0xc07
0d4ad6  mov r13,#0x1c
0d4ada  movbz r14,0xcada
0d4ade  calls 0x0a3002
0d4ae2  mov r12,#0x35b6
0d4ae6  mov r13,#0x1c
0d4aea  calls 0x0a3168
0d4aee  movb RL6,RL4
0d4af0  LAB_0d4af0: mov r12,0xe6be
0d4af4  calls 0x0a4c48
0d4af8  mov r14,r4
0d4afa  mov r12,0xe6c4
0d4afe  mov r13,0xe6c6
0d4b02  movbz r15,RL6
0d4b04  shl r15,#0x7
0d4b06  calls 0x0a43d6
0d4b0a  mov 0xe6c4,r4
0d4b0e  mov 0xe6c6,r5
0d4b12  mov r12,#0x11e0
0d4b16  mov r13,#0x1c
0d4b1a  mov r14,0xcc74
0d4b1e  calls 0x0a30b6
0d4b22  mov r12,#0x1ef6
0d4b26  mov r13,#0x1c
0d4b2a  calls 0x0a31a0
0d4b2e  mov r8,r4
0d4b30  mov r6,0xe6c6
0d4b34  cmp r6,#0x0
0d4b36  jmpr cc_SGE,0x0d4b40
0d4b38  mov r6,0xe6c6
0d4b3c  neg r6
0d4b3e  jmpr cc_UC,0x0d4b44
0d4b40  LAB_0d4b40: mov r6,0xe6c6
0d4b44  LAB_0d4b44: cmp r8,r6
0d4b46  jmpr cc_ULE,0x0d4b4e
0d4b48  mov 0xe6ca,0xff1c
0d4b4c  jmpr cc_UC,0x0d4b56
0d4b4e  LAB_0d4b4e: mov r8,0xe6c6
0d4b52  mov 0xe6ca,r8
0d4b56  LAB_0d4b56: mov r12,0xe6c8
0d4b5a  mov r13,0xe6ca
0d4b5e  calls 0x0a4270
0d4b62  mov 0xe6cc,r4
0d4b66  jb 0xfd42.0xd,0x0d4b8c
0d4b6a  mov r12,#0x12a6
0d4b6e  mov r13,#0x1c
0d4b72  mov r14,0xd1d4
0d4b76  calls 0x0a30b6
0d4b7a  mov r12,#0x36d7
0d4b7e  mov r13,#0x1c
0d4b82  calls 0x0a3168
0d4b86  movb 0xcbca,RL4
0d4b8a  jmpr cc_UC,0x0d4b90
0d4b8c  LAB_0d4b8c: movb 0xcbca,0xff1c
0d4b90  LAB_0d4b90: jnb 0xfd22.0x7,0x0d4bb6
0d4b94  mov r8,0xe6cc
0d4b98  cmp r8,#0x0
0d4b9a  jmpr cc_SLE,0x0d4bb0
0d4b9c  mov r12,r8
0d4b9e  mov r13,0xe6d0
0d4ba2  mov r14,#0x2000
0d4ba6  calls 0x0a4a12
0d4baa  mov 0xe6b4,r4
0d4bae  jmpr cc_UC,0x0d4bd4
0d4bb0  LAB_0d4bb0: movb RL6,0x4e7
0d4bb4  jmpr cc_NE,0x0d4bc0
0d4bb6  LAB_0d4bb6: mov r8,0xe6cc
0d4bba  mov 0xe6b4,r8
0d4bbe  jmpr cc_UC,0x0d4bd4
0d4bc0  LAB_0d4bc0: mov r12,#0x2000
0d4bc4  mov r13,0xe6cc
0d4bc8  mov r14,0xe6d0
0d4bcc  calls 0x0a45be
0d4bd0  mov 0xe6b4,r4
0d4bd4  LAB_0d4bd4: mov r8,0xe6cc
0d4bd8  cmp r8,#0x0
0d4bda  jmpr cc_SLE,0x0d4c4a
0d4bdc  mov r6,0xe6ce
0d4be0  cmp r6,#0x0
0d4be2  jmpr cc_ULE,0x0d4c4a
0d4be4  mov r12,#0x11d6
0d4be8  mov r13,#0x1c
0d4bec  mov r14,r6
0d4bee  calls 0x0a30b6
0d4bf2  mov r12,#0x3305
0d4bf6  mov r13,#0x1c
0d4bfa  calls 0x0a3168
0d4bfe  movb RL6,RL4
0d4c00  mov r12,#0xc22
0d4c04  mov r13,#0x1c
0d4c08  movbz r14,0xcb57
0d4c0c  calls 0x0a3002
0d4c10  mov r12,#0x382f
0d4c14  mov r13,#0x1c
0d4c18  calls 0x0a3168
0d4c1c  movbz r13,RL4
0d4c1e  movbz r12,RL6
0d4c20  calls 0x0a4ad0
0d4c24  movbz r12,RL4
0d4c26  shl r12,#0x6
0d4c28  movbz r13,0xcbca
0d4c2c  shl r13,#0x6
0d4c2e  calls 0x0a42e6
0d4c32  mov r8,r4
0d4c34  add r8,#0x4000
0d4c38  mov r12,0xe6b4
0d4c3c  mov r13,r8
0d4c3e  mov r14,#0x4000
0d4c42  calls 0x0a4a12
0d4c46  mov 0xe6b4,r4
0d4c4a  LAB_0d4c4a: movb RL6,0xcbc9
0d4c4e  jmpr cc_EQ,0x0d4c60
0d4c50  addb 0xcbc9,0xff1e
0d4c54  mov r8,0xe6cc
0d4c58  cmp r8,#0x0
0d4c5a  jmpr cc_SGE,0x0d4c60
0d4c5c  mov 0xe6b4,0xff1c
0d4c60  LAB_0d4c60: mov r8,0xe6ce
0d4c64  jmpr cc_EQ,0x0d4c6a
0d4c66  add 0xe6ce,0xff1e
0d4c6a  LAB_0d4c6a: mov r6,[r0+]
0d4c6c  mov r8,[r0+]
0d4c6e  rets
*/
