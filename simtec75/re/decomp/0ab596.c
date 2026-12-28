// tq_air_req_reserve @ 0ab596  (560 bytes)

/* air request = damped request plus reserves, capped at what max spark retard could still take
   back; no output to the spark angle */

void tq_air_req_reserve(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  
  sVar1 = lib_muldiv_u16_s16_u16_rnd_sat(v_ign_eff_base,v_tq_ind_req_b,v_ign_eff_retlim);
  DAT_00d00c = v_tq_ind_req_b;
  if (v_tq_ind_req_b < sVar1) {
    DAT_00d00c = sVar1;
  }
  if (v_tq_max_ind <= DAT_00d00c) {
    DAT_00d00c = v_tq_max_ind;
  }
  DAT_00cffe = lib_sub_sat_s16(DAT_00d00c,v_idle_res_extra);
  if (DAT_00cffe < 1) {
    DAT_00cffe = 0;
  }
  DAT_00d008 = lib_div_shl16_rnd_sat(v_tq_ind_req_b,DAT_00cffe << 1);
  DAT_00d00a = lib_sub_sat_s16(DAT_00cffe,v_tq_ind_req_b);
  DAT_00d006 = lib_map2d_u16_x8y16(0x8aec,v_rpm32,DAT_00cffe);
  DAT_00d004 = lib_muldiv_u16_rnd_sat(DAT_00d006,v_rpm << 2,0xc000);
  if (c_tq_res_cat_off == '\0') {
    DAT_00d01a = DAT_00e4f2;
    if (DAT_00e4f2 <= v_cat_heat_reserve) {
      DAT_00d01a = v_cat_heat_reserve;
    }
  }
  else {
    DAT_00d01a = 0;
  }
  if (c_tq_res_cat_flag_thr < DAT_00d01a) {
    DAT_00fd24 = DAT_00fd24 | 0x2000;
  }
  else {
    DAT_00fd24 = DAT_00fd24 & 0xdfff | ((DAT_00fd24 & 0x4000) >> 0xe) << 0xd;
  }
  DAT_00d014 = lib_add_sat_s16(v_tq_ind_req_b,DAT_00d01a);
  if (DAT_00cffe <= DAT_00d014) {
    DAT_00d014 = DAT_00cffe;
  }
  sVar1 = lib_muldiv_u16_s16_u16_rnd_sat(v_ign_eff_base,v_tq_ind_req_b,v_ign_retard_eff);
  DAT_00d016 = v_tq_ind_req_b;
  if (v_tq_ind_req_b < sVar1) {
    DAT_00d016 = sVar1;
  }
  if (v_tq_max_ind <= DAT_00d016) {
    DAT_00d016 = v_tq_max_ind;
  }
  sVar1 = v_idle_tq_reserve;
  if (v_idle_tq_reserve <= v_tq_standstill_addon) {
    sVar1 = v_tq_standstill_addon;
  }
  sVar2 = DAT_00e4ee;
  if (DAT_00e4ee < sVar1) {
    sVar2 = sVar1;
  }
  sVar1 = DAT_00d01c;
  if (DAT_00d01c < sVar2) {
    sVar1 = sVar2;
  }
  sVar2 = v_ac_reserve;
  if (v_ac_reserve < sVar1) {
    sVar2 = sVar1;
  }
  sVar1 = DAT_00e4f0;
  if (DAT_00e4f0 < sVar2) {
    sVar1 = sVar2;
  }
  sVar2 = c_tq_res_on_hyst_cruise;
  sVar3 = c_tq_res_on_thr_cruise;
  if ((v_tq_flags & 0x80) == 0) {
    sVar2 = c_tq_res_on_hyst;
    sVar3 = c_tq_res_on_thr;
  }
  if (sVar3 < sVar1) {
    DAT_00fd24 = DAT_00fd24 | 0x8000;
  }
  sVar4 = sVar3;
  if (sVar2 <= sVar3) {
    sVar4 = sVar2;
  }
  sVar2 = lib_sub_sat_s16(sVar3,sVar4);
  if (sVar1 <= sVar2) {
    DAT_00fd24 = DAT_00fd24 & 0x7fff;
  }
  if ((c_tq_res_air_off == '\0') && ((DAT_00fd24 & 0x8000) != 0)) {
    DAT_00fd24 = DAT_00fd24 | 0x4000;
    DAT_00d00e = sVar1;
  }
  else {
    DAT_00d00e = 0;
    DAT_00fd24 = DAT_00fd24 & 0xbfff;
  }
  sVar1 = lib_add_sat_s16(v_tq_ind_req_b,DAT_00d00e);
  if (sVar1 < 1) {
    sVar1 = 0;
  }
  DAT_00d012 = DAT_00d016;
  if (sVar1 < DAT_00d016) {
    DAT_00d012 = sVar1;
  }
  if (DAT_00cffe <= DAT_00d012) {
    DAT_00d012 = DAT_00cffe;
  }
  DAT_00d010 = DAT_00d012;
  if (DAT_00d012 <= DAT_00d014) {
    DAT_00d010 = DAT_00d014;
  }
  DAT_00d018 = lib_sub_sat_s16(DAT_00d012,v_tq_ind_req_b);
  if ((v_tq_ctrl_flags & 2) == 0) {
    v_tq_air_req_reserve = v_tq_ind_req_b;
  }
  else {
    v_tq_air_req_reserve = DAT_00d010;
  }
  DAT_00d002 = lib_sub_sat_s16(v_tq_air_req_reserve,v_tq_ind_req_b);
  DAT_00d000 = lib_add_sat_s16(v_tq_air_req_reserve,v_tq_loss);
  return;
}


/* ---- disassembly ----
0ab596  mov [-r0],r8
0ab598  mov r12,0xe766
0ab59c  mov r13,0xe58e
0ab5a0  mov r14,0xe768
0ab5a4  calls 0x0a45be
0ab5a8  mov r8,r4
0ab5aa  cmp r8,0xe58e
0ab5ae  jmpr cc_SGT,0x0ab5b4
0ab5b0  mov r8,0xe58e
0ab5b4  LAB_0ab5b4: cmp r8,0xe4ce
0ab5b8  jmpr cc_SGE,0x0ab5bc
0ab5ba  jmpr cc_UC,0x0ab5c0
0ab5bc  LAB_0ab5bc: mov r8,0xe4ce
0ab5c0  LAB_0ab5c0: mov 0xd00c,r8
0ab5c4  mov r12,r8
0ab5c6  mov r13,0xd3e2
0ab5ca  calls 0x0a4e2a
0ab5ce  mov r8,r4
0ab5d0  cmp r8,#0x0
0ab5d2  jmpr cc_SLE,0x0ab5d6
0ab5d4  jmpr cc_UC,0x0ab5d8
0ab5d6  LAB_0ab5d6: mov r8,#0x0
0ab5d8  LAB_0ab5d8: mov 0xcffe,r8
0ab5dc  mov r12,0xe58e
0ab5e0  mov r13,r8
0ab5e2  shl r13,#0x1
0ab5e4  calls 0x0a4504
0ab5e8  mov 0xd008,r4
0ab5ec  mov r12,0xcffe
0ab5f0  mov r13,0xe58e
0ab5f4  calls 0x0a4e2a
0ab5f8  mov 0xd00a,r4
0ab5fc  mov r12,#0x8aec
0ab600  movbz r13,0xcada
0ab604  mov r14,0xcffe
0ab608  calls 0x0a3c84
0ab60c  mov 0xd006,r4
0ab610  mov r12,r4
0ab612  mov r13,0xe15a
0ab616  shl r13,#0x2
0ab618  mov r14,#0xc000
0ab61c  calls 0x0a461a
0ab620  mov 0xd004,r4
0ab624  movb RL1,0x4a1
0ab628  jmpr cc_EQ,0x0ab630
0ab62a  mov 0xd01a,0xff1c
0ab62e  jmpr cc_UC,0x0ab648
0ab630  LAB_0ab630: mov r8,0xe4f2
0ab634  cmp r8,0xe61c
0ab638  jmpr cc_SLE,0x0ab640
0ab63a  mov r8,0xe4f2
0ab63e  jmpr cc_UC,0x0ab644
0ab640  LAB_0ab640: mov r8,0xe61c
0ab644  LAB_0ab644: mov 0xd01a,r8
0ab648  LAB_0ab648: mov r8,0xd01a
0ab64c  cmp r8,0x976
0ab650  jmpr cc_SLE,0x0ab656
0ab652  bset 0xfd24.0xd
0ab654  jmpr cc_UC,0x0ab65a
0ab656  LAB_0ab656: bmov 0xfd24.0xd,0xfd24.0xe
0ab65a  LAB_0ab65a: mov r12,0xe58e
0ab65e  mov r13,0xd01a
0ab662  calls 0x0a4270
0ab666  mov r8,r4
0ab668  cmp r8,0xcffe
0ab66c  jmpr cc_SGE,0x0ab670
0ab66e  jmpr cc_UC,0x0ab674
0ab670  LAB_0ab670: mov r8,0xcffe
0ab674  LAB_0ab674: mov 0xd014,r8
0ab678  mov r12,0xe766
0ab67c  mov r13,0xe58e
0ab680  mov r14,0xd380
0ab684  calls 0x0a45be
0ab688  mov r8,r4
0ab68a  cmp r8,0xe58e
0ab68e  jmpr cc_SGT,0x0ab694
0ab690  mov r8,0xe58e
0ab694  LAB_0ab694: cmp r8,0xe4ce
0ab698  jmpr cc_SGE,0x0ab69c
0ab69a  jmpr cc_UC,0x0ab6a0
0ab69c  LAB_0ab69c: mov r8,0xe4ce
0ab6a0  LAB_0ab6a0: mov 0xd016,r8
0ab6a4  mov r12,0xd3e0
0ab6a8  cmp r12,0xe596
0ab6ac  jmpr cc_SLE,0x0ab6b4
0ab6ae  mov r12,0xd3e0
0ab6b2  jmpr cc_UC,0x0ab6b8
0ab6b4  LAB_0ab6b4: mov r12,0xe596
0ab6b8  LAB_0ab6b8: mov r8,r12
0ab6ba  cmp r8,0xe4ee
0ab6be  jmpr cc_SGT,0x0ab6c4
0ab6c0  mov r8,0xe4ee
0ab6c4  LAB_0ab6c4: cmp r8,0xd01c
0ab6c8  jmpr cc_SGT,0x0ab6ce
0ab6ca  mov r8,0xd01c
0ab6ce  LAB_0ab6ce: cmp r8,0xe5f4
0ab6d2  jmpr cc_SGT,0x0ab6d8
0ab6d4  mov r8,0xe5f4
0ab6d8  LAB_0ab6d8: cmp r8,0xe4f0
0ab6dc  jmpr cc_SGT,0x0ab6e2
0ab6de  mov r8,0xe4f0
0ab6e2  LAB_0ab6e2: jnb 0xfd70.0x7,0x0ab6f0
0ab6e6  mov r12,0x96e
0ab6ea  mov r13,0x978
0ab6ee  jmpr cc_UC,0x0ab6f8
0ab6f0  LAB_0ab6f0: mov r12,0x96c
0ab6f4  mov r13,0x974
0ab6f8  LAB_0ab6f8: cmp r8,r13
0ab6fa  jmpr cc_SLE,0x0ab6fe
0ab6fc  bset 0xfd24.0xf
0ab6fe  LAB_0ab6fe: mov [-r0],r12
0ab700  mov [-r0],r13
0ab702  mov r14,[r0]
0ab704  mov r12,[r0+#0x2]
0ab708  cmp r13,r12
0ab70a  jmpr cc_SGE,0x0ab710
0ab70c  mov r13,[r0]
0ab70e  jmpr cc_UC,0x0ab714
0ab710  LAB_0ab710: mov r13,[r0+#0x2]
0ab714  LAB_0ab714: add r0,#0x4
0ab716  mov r12,r14
0ab718  calls 0x0a4e2a
0ab71c  cmp r4,r8
0ab71e  jmpr cc_SLT,0x0ab722
0ab720  bclr 0xfd24.0xf
0ab722  LAB_0ab722: movb RL1,0x4a0
0ab726  jmpr cc_NE,0x0ab734
0ab728  jnb 0xfd24.0xf,0x0ab734
0ab72c  mov 0xd00e,r8
0ab730  bset 0xfd24.0xe
0ab732  jmpr cc_UC,0x0ab73a
0ab734  LAB_0ab734: mov 0xd00e,0xff1c
0ab738  bclr 0xfd24.0xe
0ab73a  LAB_0ab73a: mov r12,0xe58e
0ab73e  mov r13,0xd00e
0ab742  calls 0x0a4270
0ab746  mov r8,r4
0ab748  cmp r8,#0x0
0ab74a  jmpr cc_SGT,0x0ab74e
0ab74c  mov r8,#0x0
0ab74e  LAB_0ab74e: cmp r8,0xd016
0ab752  jmpr cc_SLT,0x0ab758
0ab754  mov r8,0xd016
0ab758  LAB_0ab758: cmp r8,0xcffe
0ab75c  jmpr cc_SGE,0x0ab760
0ab75e  jmpr cc_UC,0x0ab764
0ab760  LAB_0ab760: mov r8,0xcffe
0ab764  LAB_0ab764: mov 0xd012,r8
0ab768  cmp r8,0xd014
0ab76c  jmpr cc_SLE,0x0ab774
0ab76e  mov r8,0xd012
0ab772  jmpr cc_UC,0x0ab778
0ab774  LAB_0ab774: mov r8,0xd014
0ab778  LAB_0ab778: mov 0xd010,r8
0ab77c  mov r12,0xd012
0ab780  mov r13,0xe58e
0ab784  calls 0x0a4e2a
0ab788  mov 0xd018,r4
0ab78c  jnb 0xfd6c.0x1,0x0ab79a
0ab790  mov r8,0xd010
0ab794  mov 0xcffc,r8
0ab798  jmpr cc_UC,0x0ab7a2
0ab79a  LAB_0ab79a: mov r8,0xe58e
0ab79e  mov 0xcffc,r8
0ab7a2  LAB_0ab7a2: mov r12,0xcffc
0ab7a6  mov r13,0xe58e
0ab7aa  calls 0x0a4e2a
0ab7ae  mov 0xd002,r4
0ab7b2  mov r12,0xcffc
0ab7b6  mov r13,0xe646
0ab7ba  calls 0x0a4270
0ab7be  mov 0xd000,r4
0ab7c2  mov r8,[r0+]
0ab7c4  rets
*/
