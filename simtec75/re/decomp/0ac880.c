// evap_flow_transport_model @ 0ac880  (508 bytes)

/* 2nd-order transport model of purge flow from valve to cylinder -> 0xD074/0xD076/0xD078 */

void evap_flow_transport_model(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  
  lib_axis_set_a_u8(0xd08,0x1c,v_rpm32);
  DAT_00d092 = lib_split1d_u16((short)&ax_evap_valve_model_712e4,0x1f);
  DAT_00d094 = lib_muldiv_u16_rnd_sat(DAT_00d092 >> 1,DAT_00d092 >> 1,0x4ccc);
  DAT_00d096 = lib_add_sat_u16((DAT_00d092 >> 7) + 1,DAT_00d094);
  uVar1 = lib_sub_u16_sat_s16(1,DAT_00d092 >> 7);
  uVar1 = lib_add_u16_s16_sat_u16(DAT_00d094,uVar1);
  uVar1 = lib_div_shl16_rnd_sat(uVar1,DAT_00d096);
  uVar2 = lib_sub_u16_sat_s16(DAT_00d08e,DAT_00d08c);
  uVar1 = lib_mul_s16_u16_shr16(uVar2,uVar1);
  uVar2 = lib_sub_u16_sat_s16(1,DAT_00d094);
  uVar2 = lib_div_s16_u16_rnd_l(uVar2,DAT_00d096 << 1);
  uVar3 = lib_sub_u16_sat_s16(DAT_00d090,DAT_00d08a);
  uVar2 = lib_mul_q14_sat(uVar3,uVar2);
  DAT_00d08c = DAT_00d08a;
  uVar1 = lib_add_sat_s16(uVar1,uVar2);
  DAT_00d08a = lib_add_u16_s16_sat_u16(DAT_00d088,uVar1);
  uVar1 = lib_split1d_u16(0x1228,0x1f);
  DAT_00d078 = lib_lerp_u16(DAT_00d078,DAT_00d08a,uVar1);
  DAT_00d080 = DAT_00d082;
  DAT_00d082 = v_evap_flow_cyl;
  v_evap_flow_cyl = lib_mul_u16_shrn_sat(DAT_00d078,v_air_flow_cyl,8);
  if (v_evap_purge_flow_reach <= v_evap_flow_cyl) {
    v_evap_flow_cyl = v_evap_purge_flow_reach;
  }
  lib_axis_set_a_u16((short)&ax_evap_ctrl_transition_712ba,0x1c,v_air_flow_cyl);
  DAT_00d092 = lib_split1d_u16(0x12d8,0x1f);
  DAT_00d094 = lib_muldiv_u16_rnd_sat(DAT_00d092 >> 1,DAT_00d092 >> 1,0x4ccc);
  DAT_00d096 = lib_add_sat_u16((DAT_00d092 >> 7) + 1,DAT_00d094);
  uVar1 = lib_sub_u16_sat_s16(1,DAT_00d092 >> 7);
  uVar1 = lib_add_u16_s16_sat_u16(DAT_00d094,uVar1);
  uVar1 = lib_div_shl16_rnd_sat(uVar1,DAT_00d096);
  uVar2 = lib_sub_u16_sat_s16(v_evap_flow_cyl,DAT_00d086);
  uVar1 = lib_mul_s16_u16_shr16(uVar2,uVar1);
  uVar2 = lib_sub_u16_sat_s16(1,DAT_00d094);
  uVar2 = lib_div_s16_u16_rnd_l(uVar2,DAT_00d096 << 1);
  uVar3 = lib_sub_u16_sat_s16(DAT_00d082,DAT_00d084);
  uVar2 = lib_mul_q14_sat(uVar3,uVar2);
  DAT_00d086 = DAT_00d084;
  uVar1 = lib_add_sat_s16(uVar1,uVar2);
  DAT_00d084 = lib_add_u16_s16_sat_u16(DAT_00d080,uVar1);
  DAT_00d076 = lib_lerp_u16(DAT_00d076,DAT_00d084,c_evap_trans_pt1);
  return;
}


/* ---- disassembly ----
0ac880  mov [-r0],r9
0ac882  mov [-r0],r8
0ac884  mov r12,#0xd08
0ac888  mov r13,#0x1c
0ac88c  movbz r14,0xcada
0ac890  calls 0x0a3002
0ac894  mov r12,#0x12e4
0ac898  mov r13,#0x1f
0ac89c  calls 0x0a31a0
0ac8a0  mov 0xd092,r4
0ac8a4  mov r12,r4
0ac8a6  shr r12,#0x1
0ac8a8  mov r13,r4
0ac8aa  shr r13,#0x1
0ac8ac  mov r14,#0x4ccc
0ac8b0  calls 0x0a461a
0ac8b4  mov 0xd094,r4
0ac8b8  mov r12,0xd092
0ac8bc  shr r12,#0x7
0ac8be  add r12,#0x1
0ac8c0  mov r13,r4
0ac8c2  calls 0x0a42e6
0ac8c6  mov 0xd096,r4
0ac8ca  mov r12,#0x1
0ac8cc  mov r13,0xd092
0ac8d0  shr r13,#0x7
0ac8d2  calls 0x0a4e66
0ac8d6  mov r13,r4
0ac8d8  mov r12,0xd094
0ac8dc  calls 0x0a42f4
0ac8e0  mov r12,r4
0ac8e2  mov r13,0xd096
0ac8e6  calls 0x0a4504
0ac8ea  mov r9,r4
0ac8ec  mov r12,0xd08e
0ac8f0  mov r13,0xd08c
0ac8f4  calls 0x0a4e66
0ac8f8  mov r12,r4
0ac8fa  mov r13,r9
0ac8fc  calls 0x0a4a42
0ac900  mov r8,r4
0ac902  mov r12,#0x1
0ac904  mov r13,0xd094
0ac908  calls 0x0a4e66
0ac90c  mov r12,r4
0ac90e  mov r13,0xd096
0ac912  shl r13,#0x1
0ac914  calls 0x0a444a
0ac918  mov [-r0],r4
0ac91a  mov r12,0xd090
0ac91e  mov r13,0xd08a
0ac922  calls 0x0a4e66
0ac926  mov r12,r4
0ac928  mov r13,[r0+]
0ac92a  calls 0x0a492e
0ac92e  mov r9,r4
0ac930  mov r12,0xd08a
0ac934  mov 0xd08c,r12
0ac938  mov r12,r8
0ac93a  mov r13,r9
0ac93c  calls 0x0a4270
0ac940  mov r13,r4
0ac942  mov r12,0xd088
0ac946  calls 0x0a42f4
0ac94a  mov 0xd08a,r4
0ac94e  mov r12,#0x1228
0ac952  mov r13,#0x1f
0ac956  calls 0x0a31a0
0ac95a  mov r14,r4
0ac95c  mov r12,0xd078
0ac960  mov r13,0xd08a
0ac964  calls 0x0a438a
0ac968  mov 0xd078,r4
0ac96c  mov r8,0xd082
0ac970  mov 0xd080,r8
0ac974  mov r9,0xd074
0ac978  mov 0xd082,r9
0ac97c  mov r12,r4
0ac97e  mov r13,0xd6e8
0ac982  mov r14,#0x8
0ac984  calls 0x0a4b52
0ac988  mov r8,r4
0ac98a  cmp r8,0xd072
0ac98e  jmpr cc_NC,0x0ac992
0ac990  jmpr cc_UC,0x0ac996
0ac992  LAB_0ac992: mov r8,0xd072
0ac996  LAB_0ac996: mov 0xd074,r8
0ac99a  mov r12,#0x12ba
0ac99e  mov r13,#0x1c
0ac9a2  mov r14,0xd6e8
0ac9a6  calls 0x0a30b6
0ac9aa  mov r12,#0x12d8
0ac9ae  mov r13,#0x1f
0ac9b2  calls 0x0a31a0
0ac9b6  mov 0xd092,r4
0ac9ba  mov r12,r4
0ac9bc  shr r12,#0x1
0ac9be  mov r13,r4
0ac9c0  shr r13,#0x1
0ac9c2  mov r14,#0x4ccc
0ac9c6  calls 0x0a461a
0ac9ca  mov 0xd094,r4
0ac9ce  mov r12,0xd092
0ac9d2  shr r12,#0x7
0ac9d4  add r12,#0x1
0ac9d6  mov r13,r4
0ac9d8  calls 0x0a42e6
0ac9dc  mov 0xd096,r4
0ac9e0  mov r12,#0x1
0ac9e2  mov r13,0xd092
0ac9e6  shr r13,#0x7
0ac9e8  calls 0x0a4e66
0ac9ec  mov r13,r4
0ac9ee  mov r12,0xd094
0ac9f2  calls 0x0a42f4
0ac9f6  mov r12,r4
0ac9f8  mov r13,0xd096
0ac9fc  calls 0x0a4504
0aca00  mov r9,r4
0aca02  mov r12,0xd074
0aca06  mov r13,0xd086
0aca0a  calls 0x0a4e66
0aca0e  mov r12,r4
0aca10  mov r13,r9
0aca12  calls 0x0a4a42
0aca16  mov r8,r4
0aca18  mov r12,#0x1
0aca1a  mov r13,0xd094
0aca1e  calls 0x0a4e66
0aca22  mov r12,r4
0aca24  mov r13,0xd096
0aca28  shl r13,#0x1
0aca2a  calls 0x0a444a
0aca2e  mov [-r0],r4
0aca30  mov r12,0xd082
0aca34  mov r13,0xd084
0aca38  calls 0x0a4e66
0aca3c  mov r12,r4
0aca3e  mov r13,[r0+]
0aca40  calls 0x0a492e
0aca44  mov r9,r4
0aca46  mov r12,0xd084
0aca4a  mov 0xd086,r12
0aca4e  mov r12,r8
0aca50  mov r13,r9
0aca52  calls 0x0a4270
0aca56  mov r13,r4
0aca58  mov r12,0xd080
0aca5c  calls 0x0a42f4
0aca60  mov 0xd084,r4
0aca64  mov r12,0xd076
0aca68  mov r13,r4
0aca6a  mov r14,0x5f8
0aca6e  calls 0x0a438a
0aca72  mov 0xd076,r4
0aca76  mov r8,[r0+]
0aca78  mov r9,[r0+]
0aca7a  rets
*/
