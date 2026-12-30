// air_cyl_step_and_pred @ 0c8162  (280 bytes)

/* Segment (0c7c3e): computes instantaneous cylinder flow 0xD04A & charge 0xD04C, throttle flow
   0xD048, dp/dt 0xD062, and lead-predicted manifold pressure 0xD060 (lead 0xE255) */

void air_cyl_step_and_pred(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  byte bVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  ushort uVar8;
  
  uVar6 = v_air_map_model;
  uVar6 = air_cyl_flow_calc(uVar6);
  v_air_cyl_flow = uVar6;
  sVar4 = v_rpm_u16;
  uVar6 = lib_muldiv_u16_rnd_sat(uVar6,0xc000,sVar4 << 2);
  DAT_00d04c = uVar6;
  uVar6 = v_air_map_dpdt;
  DAT_00d072 = uVar6;
  uVar8 = v_air_pratio;
  if ((DAT_0f1d4e < uVar8) || (c_air_maf_direct_en != '\0')) {
    uVar8 = v_air_flags;
    v_air_flags = uVar8 | 1;
    uVar6 = v_air_cyl_flow;
    uVar8 = DAT_00c990;
    uVar6 = lib_sub_sat_u16(uVar6,uVar8 >> 8);
    v_air_thr_flow = uVar6;
    v_air_map_dpdt = 0;
  }
  else {
    uVar8 = v_air_flags;
    v_air_flags = uVar8 & 0xfffe;
    uVar6 = v_air_psi_slope;
    uVar7 = v_air_pratio;
    uVar7 = lib_mul_u16_shr16(uVar6,uVar7);
    uVar6 = v_air_psi_intercept;
    uVar7 = lib_sub_sat_u16(uVar6,uVar7);
    uVar6 = DAT_00d076;
    uVar7 = lib_mul_u16_shrn_sat_b(uVar6,uVar7,0xb);
    uVar6 = v_air_p_upstream;
    uVar7 = lib_mul_u16_shrn_sat_b(uVar7,uVar6,0xb);
    v_air_thr_flow = uVar7;
    uVar6 = v_air_cyl_flow;
    uVar6 = lib_sub_u16_sat_s16(uVar7,uVar6);
    uVar8 = DAT_00c990;
    uVar7 = lib_add_u16_s16_sat_s16(uVar8 >> 8,uVar6);
    uVar6 = v_air_manif_vol_fac;
    uVar6 = lib_mul_s16_u16_shrn_sat(uVar7,uVar6,0xe);
    v_air_map_dpdt = uVar6;
  }
  uVar6 = DAT_00d0c6;
  bVar5 = v_air_pred_lead;
  uVar6 = lib_mul_u16_shr8_sat(uVar6,(ushort)bVar5 << 5);
  uVar8 = v_air_maf_fault_flags;
  if ((uVar8 & 0x40) == 0) {
    uVar7 = v_air_map_dpdt;
    uVar3 = DAT_00d072;
    uVar7 = lib_add_sat_s16(uVar7,uVar3);
    uVar7 = lib_mul_s16_u16_shr16(uVar7,uVar6);
    uVar6 = v_air_map_model;
    uVar8 = lib_add_u16_s16_sat_u16(uVar6,uVar7);
  }
  else {
    uVar8 = v_air_map_model;
  }
  uVar1 = DAT_00d06c;
  if (uVar8 < uVar1) {
    uVar1 = DAT_00d06e;
    uVar2 = DAT_00d06e;
    if (uVar8 == uVar2 || uVar8 < uVar1) {
      uVar6 = DAT_00d06e;
      v_air_map_pred = uVar6;
    }
    else {
      v_air_map_pred = uVar8;
    }
  }
  else {
    uVar6 = DAT_00d06c;
    v_air_map_pred = uVar6;
  }
  return;
}


/* ---- disassembly ----
0c8162  mov [-r0],r9
0c8164  mov [-r0],r8
0c8166  mov r12,0xd05c
0c816a  calla cc_UC,0x0c827a
0c816e  mov 0xd04a,r4
0c8172  mov r12,r4
0c8174  mov r13,#0xc000
0c8178  mov r14,0xd198
0c817c  shl r14,#0x2
0c817e  calls 0x098794
0c8182  mov 0xd04c,r4
0c8186  mov r5,0xd062
0c818a  mov 0xd072,r5
0c818e  mov r2,0xd058
0c8192  cmp r2,0x1d4e
0c8196  jmpr cc_UGT,0x0c81a0
0c8198  movb RL4,0x225d
0c819c  cmpb RL4,#0x0
0c819e  jmpr cc_EQ,0x0c81ba
0c81a0  LAB_0c81a0: bset 0xfd4e.0x0
0c81a2  mov r12,0xd04a
0c81a6  mov r13,0xc990
0c81aa  shr r13,#0x8
0c81ac  calls 0x09909e
0c81b0  mov 0xd048,r4
0c81b4  mov 0xd062,0xff1c
0c81b8  jmpr cc_UC,0x0c8216
0c81ba  LAB_0c81ba: bclr 0xfd4e.0x0
0c81bc  mov r12,0xd056
0c81c0  mov r13,0xd058
0c81c4  calls 0x098c20
0c81c8  mov r13,r4
0c81ca  mov r12,0xd054
0c81ce  calls 0x09909e
0c81d2  mov r9,r4
0c81d4  mov r12,0xd076
0c81d8  mov r13,r9
0c81da  mov r14,#0xb
0c81dc  calls 0x098e68
0c81e0  mov r12,r4
0c81e2  mov r13,0xd0d6
0c81e6  mov r14,#0xb
0c81e8  calls 0x098e68
0c81ec  mov 0xd048,r4
0c81f0  mov r12,r4
0c81f2  mov r13,0xd04a
0c81f6  calls 0x098ffa
0c81fa  mov r13,r4
0c81fc  mov r12,0xc990
0c8200  shr r12,#0x8
0c8202  calls 0x098570
0c8206  mov r12,r4
0c8208  mov r13,0xd070
0c820c  mov r14,#0xe
0c820e  calls 0x098ece
0c8212  mov 0xd062,r4
0c8216  LAB_0c8216: mov r12,0xd0c6
0c821a  movbz r13,0xe255
0c821e  shl r13,#0x5
0c8220  calls 0x098df0
0c8224  mov r8,r4
0c8226  jnb 0xfd50.0x6,0x0c8230
0c822a  mov r9,0xd05c
0c822e  jmpr cc_UC,0x0c8250
0c8230  LAB_0c8230: mov r12,0xd062
0c8234  mov r13,0xd072
0c8238  calls 0x0984b2
0c823c  mov r12,r4
0c823e  mov r13,r8
0c8240  calls 0x098cfc
0c8244  mov r13,r4
0c8246  mov r12,0xd05c
0c824a  calls 0x0984de
0c824e  mov r9,r4
0c8250  LAB_0c8250: cmp r9,0xd06c
0c8254  jmpr cc_C,0x0c8260
0c8256  mov r4,0xd06c
0c825a  mov 0xd060,r4
0c825e  jmpr cc_UC,0x0c8274
0c8260  LAB_0c8260: cmp r9,0xd06e
0c8264  jmpr cc_UGT,0x0c8270
0c8266  mov r4,0xd06e
0c826a  mov 0xd060,r4
0c826e  jmpr cc_UC,0x0c8274
0c8270  LAB_0c8270: mov 0xd060,r9
0c8274  LAB_0c8274: mov r8,[r0+]
0c8276  mov r9,[r0+]
0c8278  ret
*/
