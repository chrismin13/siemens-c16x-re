// evap_flow_filter @ 0ac076  (252 bytes)

/* 2nd-order filter of cyl air flow 0xD6E8 -> 0xD04E, PT1 (0x70600) -> 0xD032 */

void evap_flow_filter(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  
  lib_axis_set_a_u16((short)&ax_evap_ctrl_transition_712ba,0x1c,v_air_flow_cyl);
  DAT_00d058 = lib_split1d_u16(0x12d8,0x1f);
  DAT_00d05a = lib_muldiv_u16_rnd_sat(DAT_00d058 >> 1,DAT_00d058 >> 1,0xc000);
  DAT_00d05c = lib_add_sat_u16((DAT_00d058 >> 6) + 0x10,DAT_00d05a);
  uVar1 = lib_sub_u16_sat_s16(0x10,DAT_00d058 >> 6);
  uVar1 = lib_add_u16_s16_sat_u16(DAT_00d05a,uVar1);
  uVar1 = lib_div_shl16_rnd_sat(uVar1,DAT_00d05c);
  uVar2 = lib_sub_u16_sat_s16(v_air_flow_cyl,DAT_00d050);
  uVar1 = lib_mul_s16_u16_shr16(uVar2,uVar1);
  uVar2 = lib_sub_u16_sat_s16(0x10,DAT_00d05a);
  uVar2 = lib_div_s16_u16_rnd_l(uVar2,DAT_00d05c << 1);
  uVar3 = lib_sub_u16_sat_s16(DAT_00d052,DAT_00d04e);
  uVar2 = lib_mul_q14_sat(uVar3,uVar2);
  DAT_00d050 = DAT_00d04e;
  uVar1 = lib_add_sat_s16(uVar1,uVar2);
  DAT_00d04e = lib_add_u16_s16_sat_u16(DAT_00d054,uVar1);
  DAT_00d054 = DAT_00d052;
  DAT_00d052 = v_air_flow_cyl;
  v_evap_air_flow_dly = lib_lerp_u16(v_evap_air_flow_dly,DAT_00d04e,c_evap_flow_pt1);
  return;
}


/* ---- disassembly ----
0ac076  mov [-r0],r9
0ac078  mov [-r0],r8
0ac07a  mov r12,#0x12ba
0ac07e  mov r13,#0x1c
0ac082  mov r14,0xd6e8
0ac086  calls 0x0a30b6
0ac08a  mov r12,#0x12d8
0ac08e  mov r13,#0x1f
0ac092  calls 0x0a31a0
0ac096  mov 0xd058,r4
0ac09a  mov r12,r4
0ac09c  shr r12,#0x1
0ac09e  mov r13,r4
0ac0a0  shr r13,#0x1
0ac0a2  mov r14,#0xc000
0ac0a6  calls 0x0a461a
0ac0aa  mov 0xd05a,r4
0ac0ae  mov r12,0xd058
0ac0b2  shr r12,#0x6
0ac0b4  add r12,#0x10
0ac0b8  mov r13,r4
0ac0ba  calls 0x0a42e6
0ac0be  mov 0xd05c,r4
0ac0c2  mov r12,#0x10
0ac0c6  caseD_ad: mov r13,0xd058
0ac0ca  shr r13,#0x6
0ac0cc  caseD_bd: calls 0x0a4e66
0ac0d0  mov r13,r4
0ac0d2  caseD_f7: mov r12,0xd05a
0ac0d6  calls 0x0a42f4
0ac0da  mov r12,r4
0ac0dc  mov r13,0xd05c
0ac0e0  calls 0x0a4504
0ac0e4  mov r9,r4
0ac0e6  mov r12,0xd6e8
0ac0ea  mov r13,0xd050
0ac0ee  calls 0x0a4e66
0ac0f2  mov r12,r4
0ac0f4  mov r13,r9
0ac0f6  calls 0x0a4a42
0ac0fa  mov r8,r4
0ac0fc  mov r12,#0x10
0ac100  caseD_9d: mov r13,0xd05a
0ac104  calls 0x0a4e66
0ac108  mov r12,r4
0ac10a  caseD_cd: mov r13,0xd05c
0ac10e  shl r13,#0x1
0ac110  calls 0x0a444a
0ac114  caseD_fd: mov [-r0],r4
0ac116  mov r12,0xd052
0ac11a  mov r13,0xd04e
0ac11e  caseD_ed: calls 0x0a4e66
0ac122  mov r12,r4
0ac124  mov r13,[r0+]
0ac126  calls 0x0a492e
0ac12a  mov r9,r4
0ac12c  mov r12,0xd04e
0ac130  mov 0xd050,r12
0ac134  mov r12,r8
0ac136  mov r13,r9
0ac138  calls 0x0a4270
0ac13c  mov r13,r4
0ac13e  mov r12,0xd054
0ac142  calls 0x0a42f4
0ac146  mov 0xd04e,r4
0ac14a  mov r8,0xd052
0ac14e  mov 0xd054,r8
0ac152  mov r9,0xd6e8
0ac156  mov 0xd052,r9
0ac15a  mov r12,0xd032
0ac15e  mov r13,r4
0ac160  mov r14,0x600
0ac164  calls 0x0a438a
0ac168  mov 0xd032,r4
0ac16c  mov r8,[r0+]
0ac16e  mov r9,[r0+]
0ac170  rets
*/
