// fuel_comp_protect_enrich @ 0d636c  (494 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* 100 ms component protection (exhaust/cat temperature) enrichment 0xE70A; 0 in overrun, cut and
   idle */

void fuel_comp_protect_enrich(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  if (c_cpe_b_on <= v_cat_temp) {
    DAT_00fd7c = DAT_00fd7c | 4;
  }
  if ((v_cpe_suppress_cnt < c_cpe_suppress_time) && ((DAT_00fd7c & 4) != 0)) {
    v_cpe_suppress_cnt = v_cpe_suppress_cnt + 1;
  }
  if (c_cpe_suppress_vcancel < v_vehicle_speed) {
    v_cpe_suppress_cnt = c_cpe_suppress_time;
  }
  if ((((((v_trans_mode == '\x01') && (c_fuel_cp_holdoff_en != '\0')) ||
        ((v_trans_mode == '\0' && (c_cpe_suppress_en_man != '\0')))) ||
       ((v_trans_mode == '\x02' && (c_cpe_suppress_en_auto != '\0')))) &&
      (v_cpe_suppress_cnt < c_cpe_suppress_time)) && (c_cpe_suppress_vmin < v_vehicle_speed)) {
    DAT_00fd7c = DAT_00fd7c | 2;
  }
  else {
    DAT_00fd7c = DAT_00fd7c & 0xfffd;
  }
  sVar1 = lib_sub_u16_sat_s16(c_cpe_a_on,v_exh_temp);
  v_cpe_exh_margin = sVar1 + -0x8000;
  if ((((v_exh_temp < c_cpe_a_min) || ((v_tq_interv_flags & 2) != 0)) ||
      ((v_idle_revlim_flags & 0x40) != 0)) || ((v_cyl_cut_flags & 4) != 0)) {
    v_comp_prot_enrich_a = 0;
  }
  else {
    if ((c_cpe_a_on <= v_exh_temp) && ((DAT_00fd7a & 0x8000) == 0)) {
      DAT_00fd7a = DAT_00fd7a | 0x8000;
    }
    if ((DAT_00fd7a & 0x8000) != 0) {
      if (v_exh_temp < c_cpe_ramp_limit) {
        sVar1 = lib_map1d_u16_x16(0xa5fe,v_cpe_exh_margin);
        v_comp_prot_enrich_a = lib_add_u16_s16_sat_u16(v_comp_prot_enrich_a,sVar1 + -0x8000);
        if (v_comp_prot_enrich_a <= c_cpe_max) goto LAB_0d6458;
      }
      v_comp_prot_enrich_a = c_cpe_max;
    }
  }
LAB_0d6458:
  if (v_comp_prot_enrich_a == 0) {
    DAT_00fd7a = DAT_00fd7a & 0x7fff;
  }
  sVar1 = lib_sub_u16_sat_s16(c_cpe_b_on,v_cat_temp);
  v_cpe_cat_margin = sVar1 + -0x8000;
  uVar2 = lib_add_sat_u16(_v_exh_temp_target + -0x8000,DAT_00e466);
  v_cpe_cat_rise_to_come = lib_sub_sat_u16(uVar2,v_cat_temp);
  if (((v_cat_temp < c_cpe_b_min) || ((v_tq_interv_flags & 2) != 0)) ||
     (((v_idle_revlim_flags & 0x40) != 0 || ((v_cyl_cut_flags & 4) != 0)))) {
    v_comp_prot_enrich_b = 0;
  }
  else {
    if ((c_cpe_b_on <= v_cat_temp) && ((DAT_00fd7c & 1) == 0)) {
      DAT_00fd7c = DAT_00fd7c | 1;
      sVar1 = lib_map1d_u16_x16(0xa632,v_cpe_cat_rise_to_come);
      v_comp_prot_enrich_b = sVar1 + 0x8000;
    }
    if ((DAT_00fd7c & 1) != 0) {
      if (v_cat_temp < c_cpe_ramp_limit) {
        sVar1 = lib_map1d_u16_x16(0xa606,v_cpe_cat_margin);
        v_comp_prot_enrich_b = lib_add_u16_s16_sat_u16(v_comp_prot_enrich_b,sVar1 + -0x8000);
        if (v_comp_prot_enrich_b <= c_cpe_max) goto LAB_0d650c;
      }
      v_comp_prot_enrich_b = c_cpe_max;
    }
  }
LAB_0d650c:
  if (v_comp_prot_enrich_b == 0) {
    DAT_00fd7c = DAT_00fd7c & 0xfffe;
  }
  if ((((((v_eng_flags & 0x10) == 0) && ((v_eng_flags & 0x20) == 0)) && ((v_eng_flags & 4) == 0)) &&
      ((DAT_00fd7c & 2) == 0)) &&
     (((v_trans_mode != '\x02' || (c_cpe_off_on_tcu_en == '\0')) ||
      ((v_tq_interv_flags & 0x100) == 0)))) {
    uVar3 = lib_max_u16(v_comp_prot_enrich_a,v_comp_prot_enrich_b);
    v_comp_prot_enrich = uVar3 >> 4;
    v_eng_flags2 = v_eng_flags2 & 0xbfff | ((PSW & 4) >> 2) << 0xe;
    return;
  }
  v_comp_prot_enrich = 0;
  v_eng_flags2 = v_eng_flags2 & 0xbfff;
  return;
}


/* ---- disassembly ----
0d636c  mov r12,0xe45a
0d6370  cmp r12,0x7a0
0d6374  jmpr cc_C,0x0d6378
0d6376  bset 0xfd7c.0x2
0d6378  LAB_0d6378: mov r12,0xe6f2
0d637c  cmp r12,0x726
0d6380  jmpr cc_NC,0x0d638a
0d6382  jnb 0xfd7c.0x2,0x0d638a
0d6386  sub 0xe6f2,0xff1e
0d638a  LAB_0d638a: movb RL1,0xcbc6
0d638e  cmpb RL1,0x42b
0d6392  jmpr cc_ULE,0x0d639c
0d6394  mov r12,0x726
0d6398  mov 0xe6f2,r12
0d639c  LAB_0d639c: movb RL1,0xcbba
0d63a0  cmpb RL1,#0x1
0d63a2  jmpr cc_NE,0x0d63aa
0d63a4  movb RL2,0x464
0d63a8  jmpr cc_NE,0x0d63c4
0d63aa  LAB_0d63aa: movb RL1,0xcbba
0d63ae  jmpr cc_NE,0x0d63b6
0d63b0  movb RL2,0x4ac
0d63b4  jmpr cc_NE,0x0d63c4
0d63b6  LAB_0d63b6: movb RL1,0xcbba
0d63ba  cmpb RL1,#0x2
0d63bc  jmpr cc_NE,0x0d63dc
0d63be  movb RL2,0x4ad
0d63c2  jmpr cc_EQ,0x0d63dc
0d63c4  LAB_0d63c4: mov r12,0xe6f2
0d63c8  cmp r12,0x726
0d63cc  jmpr cc_NC,0x0d63dc
0d63ce  movb RL1,0xcbc6
0d63d2  cmpb RL1,0x42a
0d63d6  jmpr cc_ULE,0x0d63dc
0d63d8  bset 0xfd7c.0x1
0d63da  jmpr cc_UC,0x0d63de
0d63dc  LAB_0d63dc: bclr 0xfd7c.0x1
0d63de  LAB_0d63de: mov r12,0x7a2
0d63e2  mov r13,0xe458
0d63e6  calls 0x0a4e66
0d63ea  add r4,#0x8000
0d63ee  mov 0xe710,r4
0d63f2  mov r12,0xe458
0d63f6  cmp r12,0x79e
0d63fa  jmpr cc_C,0x0d6408
0d63fc  jb 0xfd72.0x1,0x0d6408
0d6400  jb 0xfd5e.0x6,0x0d6408
0d6404  jnb 0xfd4c.0x2,0x0d640e
0d6408  LAB_0d6408: mov 0xe70c,0xff1c
0d640c  jmpr cc_UC,0x0d6458
0d640e  LAB_0d640e: mov r12,0xe458
0d6412  cmp r12,0x7a2
0d6416  jmpr cc_C,0x0d641e
0d6418  jb 0xfd7a.0xf,0x0d641e
0d641c  bset 0xfd7a.0xf
0d641e  LAB_0d641e: jnb 0xfd7a.0xf,0x0d6458
0d6422  mov r12,0xe458
0d6426  cmp r12,0x78a
0d642a  jmpr cc_NC,0x0d6450
0d642c  mov r12,#0xa5fe
0d6430  mov r13,0xe710
0d6434  calls 0x0a363a
0d6438  mov r13,r4
0d643a  add r13,#0x8000
0d643e  mov r12,0xe70c
0d6442  calls 0x0a42f4
0d6446  mov 0xe70c,r4
0d644a  cmp r4,0x7b8
0d644e  jmpr cc_ULE,0x0d6458
0d6450  LAB_0d6450: mov r12,0x7b8
0d6454  mov 0xe70c,r12
0d6458  LAB_0d6458: mov r12,0xe70c
0d645c  jmpr cc_NE,0x0d6460
0d645e  bclr 0xfd7a.0xf
0d6460  LAB_0d6460: mov r12,0x7a0
0d6464  mov r13,0xe45a
0d6468  calls 0x0a4e66
0d646c  add r4,#0x8000
0d6470  mov 0xe712,r4
0d6474  mov r12,0xe456
0d6478  add r12,#0x8000
0d647c  mov r13,0xe466
0d6480  calls 0x0a42e6
0d6484  mov r12,r4
0d6486  mov r13,0xe45a
0d648a  calls 0x0a4eb2
0d648e  mov 0xe714,r4
0d6492  mov r12,0xe45a
0d6496  cmp r12,0x79c
0d649a  jmpr cc_C,0x0d64a8
0d649c  jb 0xfd72.0x1,0x0d64a8
0d64a0  jb 0xfd5e.0x6,0x0d64a8
0d64a4  jnb 0xfd4c.0x2,0x0d64ae
0d64a8  LAB_0d64a8: mov 0xe70e,0xff1c
0d64ac  jmpr cc_UC,0x0d650c
0d64ae  LAB_0d64ae: mov r12,0xe45a
0d64b2  cmp r12,0x7a0
0d64b6  jmpr cc_C,0x0d64d2
0d64b8  jb 0xfd7c.0x0,0x0d64d2
0d64bc  bset 0xfd7c.0x0
0d64be  mov r12,#0xa632
0d64c2  mov r13,0xe714
0d64c6  calls 0x0a363a
0d64ca  add r4,#0x8000
0d64ce  mov 0xe70e,r4
0d64d2  LAB_0d64d2: jnb 0xfd7c.0x0,0x0d650c
0d64d6  mov r12,0xe45a
0d64da  cmp r12,0x78a
0d64de  jmpr cc_NC,0x0d6504
0d64e0  mov r12,#0xa606
0d64e4  mov r13,0xe712
0d64e8  calls 0x0a363a
0d64ec  mov r13,r4
0d64ee  add r13,#0x8000
0d64f2  mov r12,0xe70e
0d64f6  calls 0x0a42f4
0d64fa  mov 0xe70e,r4
0d64fe  cmp r4,0x7b8
0d6502  jmpr cc_ULE,0x0d650c
0d6504  LAB_0d6504: mov r12,0x7b8
0d6508  mov 0xe70e,r12
0d650c  LAB_0d650c: mov r12,0xe70e
0d6510  jmpr cc_NE,0x0d6514
0d6512  bclr 0xfd7c.0x0
0d6514  LAB_0d6514: jb 0xfdbe.0x4,0x0d6536
0d6518  jb 0xfdbe.0x5,0x0d6536
0d651c  jb 0xfdbe.0x2,0x0d6536
0d6520  jb 0xfd7c.0x1,0x0d6536
0d6524  movb RL1,0xcbba
0d6528  cmpb RL1,#0x2
0d652a  jmpr cc_NE,0x0d653e
0d652c  movb RL2,0x48f
0d6530  jmpr cc_EQ,0x0d653e
0d6532  jnb 0xfd72.0x8,0x0d653e
0d6536  LAB_0d6536: mov 0xe70a,0xff1c
0d653a  bclr 0xfdc2.0xe
0d653c  rets
0d653e  LAB_0d653e: mov r12,0xe70c
0d6542  mov r13,0xe70e
0d6546  calls 0x0a483c
0d654a  shr r4,#0x4
0d654c  mov 0xe70a,r4
0d6550  bcmp 0xfd7a.0xf,0xfd7c.0x0
0d6554  bmov 0xfdc2.0xe,0xff10.0x2
0d6558  rets
*/
