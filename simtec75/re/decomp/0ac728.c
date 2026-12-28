// evap_valve_model @ 0ac728  (344 bytes)

/* wanted flow 0xD07C -> baro/IAT corr -> map 0x78780 -> duty 0xD07E; reachable flow 0xD072 (feeds
   air model 0c5480/0c566e/0c577a!) */

void evap_valve_model(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  ushort uVar4;
  short sVar5;
  
  uVar4 = v_evap_ratio_lim;
  if (v_evap_purge_ratio <= v_evap_ratio_lim) {
    uVar4 = v_evap_purge_ratio;
  }
  DAT_00d07c = lib_mul_u16_shrn_sat(uVar4,v_air_flow_cyl,8);
  lib_axis_set_a_u16(0xfdc,0x1c,v_air_p_amb);
  uVar1 = lib_split1d_u8((short)&m_evap_flow_baro_corr,0x1c);
  lib_axis_set_a_u8(0xa2d,0x1c,v_iat);
  uVar2 = lib_split1d_u8((short)&m_evap_flow_iat_corr,0x1c);
  bVar3 = lib_mul_u8_shr7_sat(uVar1,uVar2);
  DAT_00d07a = lib_mul_u16_shr15_sat(DAT_00d07c,(ushort)bVar3 << 8);
  lib_axis_set_a_u16((short)&ax_evap_valve_model_71306,0x1c,DAT_00d07a);
  lib_axis_set_b_u16((short)&ax_evap_valve_model_712e4,0x1c,v_evap_dp_man + -0x8000);
  uVar4 = lib_split2d_u16(0x780,0x1e);
  if (0x7fff < uVar4) {
    uVar4 = 0x7fff;
  }
  DAT_00d07e = lib_sub_sat_u16(uVar4,0);
  lib_axis_set_a_u16((short)&ax_evap_valve_model_712e4,0x1c,v_evap_dp_man + -0x8000);
  uVar4 = lib_split1d_u16(0xa88,0x1f);
  v_evap_purge_flow_reach = lib_div_shl16_rnd_sat(uVar4 >> 1,(ushort)bVar3 << 8);
  if (DAT_00d07c <= v_evap_purge_flow_reach) {
    v_evap_purge_flow_reach = DAT_00d07c;
  }
  DAT_00d088 = DAT_00d090;
  DAT_00d090 = DAT_00d08e;
  DAT_00d08e = lib_muldiv_u16_rnd_sat(v_evap_purge_flow_reach,0x100,v_air_flow_cyl);
  lib_axis_set_a_u8(0xcff,0x1c,v_ubatt);
  sVar5 = lib_split1d_u16(0x900,0x1e);
  DAT_00d06e = lib_add_u16_s16_sat_u16(DAT_00d07e,sVar5 + -0x4000);
  return;
}


/* ---- disassembly ----
0ac728  mov [-r0],r8
0ac72a  mov [-r0],r6
0ac72c  mov r12,0xd066
0ac730  cmp r12,0xd026
0ac734  jmpr cc_NC,0x0ac73c
0ac736  mov r6,0xd066
0ac73a  jmpr cc_UC,0x0ac740
0ac73c  LAB_0ac73c: mov r6,0xd026
0ac740  LAB_0ac740: mov r8,r6
0ac742  mov r12,r8
0ac744  mov r13,0xd6e8
0ac748  mov r14,#0x8
0ac74a  calls 0x0a4b52
0ac74e  mov 0xd07c,r4
0ac752  mov r12,#0xfdc
0ac756  mov r13,#0x1c
0ac75a  mov r14,0xd706
0ac75e  calls 0x0a30b6
0ac762  mov r12,#0x315d
0ac766  mov r13,#0x1c
0ac76a  calls 0x0a3168
0ac76e  movb RL6,RL4
0ac770  mov r12,#0xa2d
0ac774  mov r13,#0x1c
0ac778  movbz r14,0xcb4f
0ac77c  calls 0x0a3002
0ac780  mov r12,#0x3255
0ac784  mov r13,#0x1c
0ac788  calls 0x0a3168
0ac78c  movbz r13,RL4
0ac78e  movbz r12,RL6
0ac790  calls 0x0a4ae0
0ac794  movb RL6,RL4
0ac796  mov r12,0xd07c
0ac79a  movbz r13,RL6
0ac79c  shl r13,#0x8
0ac79e  calls 0x0a4b7c
0ac7a2  mov 0xd07a,r4
0ac7a6  mov r12,#0x1306
0ac7aa  mov r13,#0x1c
0ac7ae  mov r14,r4
0ac7b0  calls 0x0a30b6
0ac7b4  mov r12,#0x12e4
0ac7b8  mov r13,#0x1c
0ac7bc  mov r14,0xd060
0ac7c0  add r14,#0x8000
0ac7c4  calls 0x0a310a
0ac7c8  mov r12,#0x780
0ac7cc  mov r13,#0x1e
0ac7d0  calls 0x0a3296
0ac7d4  mov r8,r4
0ac7d6  cmp r8,#0x7fff
0ac7da  jmpr cc_ULE,0x0ac7e0
0ac7dc  mov r8,#0x7fff
0ac7e0  LAB_0ac7e0: mov r12,r8
0ac7e2  mov r13,#0x0
0ac7e4  calls 0x0a4eb2
0ac7e8  mov 0xd07e,r4
0ac7ec  mov r12,#0x12e4
0ac7f0  mov r13,#0x1c
0ac7f4  mov r14,0xd060
0ac7f8  add r14,#0x8000
0ac7fc  calls 0x0a30b6
0ac800  mov r12,#0xa88
0ac804  mov r13,#0x1f
0ac808  calls 0x0a31a0
0ac80c  mov r12,r4
0ac80e  shr r12,#0x1
0ac810  movbz r13,RL6
0ac812  shl r13,#0x8
0ac814  calls 0x0a4504
0ac818  mov r8,r4
0ac81a  cmp r8,0xd07c
0ac81e  jmpr cc_NC,0x0ac822
0ac820  jmpr cc_UC,0x0ac826
0ac822  LAB_0ac822: mov r8,0xd07c
0ac826  LAB_0ac826: mov 0xd072,r8
0ac82a  mov r6,0xd090
0ac82e  mov 0xd088,r6
0ac832  mov r12,0xd08e
0ac836  mov 0xd090,r12
0ac83a  mov r12,r8
0ac83c  mov r13,#0x100
0ac840  mov r14,0xd6e8
0ac844  calls 0x0a461a
0ac848  mov 0xd08e,r4
0ac84c  mov r12,#0xcff
0ac850  mov r13,#0x1c
0ac854  movbz r14,0xcd3a
0ac858  calls 0x0a3002
0ac85c  mov r12,#0x900
0ac860  mov r13,#0x1e
0ac864  calls 0x0a31a0
0ac868  mov r13,r4
0ac86a  sub r13,#0x4000
0ac86e  mov r12,0xd07e
0ac872  calls 0x0a42f4
0ac876  mov 0xd06e,r4
0ac87a  mov r6,[r0+]
0ac87c  mov r8,[r0+]
0ac87e  rets
*/
