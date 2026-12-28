// air_charge_to_throttle @ 0c577a  (632 bytes)

/* inverse model: charge E50A*rpm -> flow -> manifold pressure -> pressure ratio -> area, PT1
   (73147), minus adaptation, /(1+PI), map 71FFE -> angle D75A; blend to 720BE above 97% of max
   charge */

void air_charge_to_throttle(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  
  v_air_flow_sp = lib_muldiv_u16_rnd_sat(v_air_charge_sp,v_rpm << 2,0xc000);
  DAT_00d768 = lib_add_u16_s16_sat_u16(v_air_p_amb,v_air_baro_pi_i_f);
  lib_axis_set_a_u16((short)&c_air_intake_dp_axis_inv,0x1c,v_air_flow_sp);
  uVar1 = lib_split1d_u16((short)&m_air_intake_dp,0x1c);
  v_air_p_up_sp = lib_sub_sat_u16(DAT_00d768,uVar1);
  uVar2 = lib_add_sat_u16(v_air_flow_sp,v_air_ve_offset);
  v_air_p_man_sp = lib_div_u32_u16_rnd_sat(uVar2 << 0xb,uVar2 >> 5,v_air_ve_slope);
  if (v_air_p_up_sp - 1U <= v_air_p_man_sp) {
    v_air_p_man_sp = v_air_p_up_sp - 1;
  }
  uVar2 = lib_div_shl16_rnd_sat(v_air_p_man_sp,v_air_p_up_sp);
  v_air_pratio_sp = c_thr_wot_blend_lo;
  if (uVar2 <= c_thr_wot_blend_lo) {
    v_air_pratio_sp = uVar2;
  }
  lib_axis_idx_a_u16((short)&c_air_psi_ratio_axis,0x1c,v_air_pratio_sp);
  uVar1 = lib_split1d_step_u16((short)&m_psi_outflow_b,0x1c);
  uVar1 = lib_mul_u16_shr16(uVar1,v_air_pratio_sp);
  uVar3 = lib_split1d_step_u16((short)&m_psi_outflow_a,0x1c);
  v_air_psi_sp = lib_sub_sat_u16(uVar3,uVar1);
  uVar2 = lib_mul_u16_u8_shr8(v_evap_purge_flow_reach,c_air_purge_flow_gain_inv);
  uVar1 = lib_mul_u16_shr16(v_air_p_up_sp,v_air_psi_sp);
  uVar1 = lib_mul_u16_shr16(uVar1,v_air_iat_density);
  uVar3 = lib_sub_sat_u16(v_air_flow_sp,uVar2 >> 8);
  v_air_thr_area_sp = lib_muldiv_u16_rnd_sat(uVar3,0x40,uVar1);
  uVar1 = v_air_thr_area_sp;
  if (c_thr_area_pt1_en != '\0') {
    uVar2 = v_air_pratio;
    if (v_air_pratio_sp <= v_air_pratio) {
      uVar2 = v_air_pratio_sp;
    }
    lib_axis_set_a_u16(0x110e,0x1c,uVar2);
    sVar4 = lib_split1d_step_u8((short)&m_thr_area_pt1_k,0x1c);
    uVar1 = lib_lerp_u16(v_air_thr_area_sp_f,v_air_thr_area_sp,sVar4 << 8);
  }
  v_air_thr_area_sp_f = uVar1;
  uVar1 = lib_add_u16_s16_sat_u16(0x7fff,v_air_adapt_mul_w);
  uVar1 = lib_add_u16_s16_sat_u16(uVar1,v_air_pi_i_f);
  uVar2 = lib_sub_u16_s16_sat_u16(v_air_thr_area_sp_f,v_air_adapt_add_nvm);
  v_air_thr_area_cmd = lib_div_u32_u16_rnd_sat(uVar2 << 0xf,uVar2 >> 1,uVar1);
  lib_axis_set_a_u8(0xb38,0x1c,v_rpm32);
  lib_axis_set_b_u16(0x10fa,0x1c,v_air_charge_sp);
  v_air_thr_wot = lib_split2d_u16((short)&m_thr_angle_wot,0x1c);
  v_air_thr_angle_map = lib_map2d_u16_x16y8(0x9dfc,v_air_thr_area_cmd,v_rpm32);
  v_air_rel_load_sp = lib_div_shl16_rnd_sat(v_air_charge_sp,v_air_max_charge);
  if ((c_thr_wot_blend_en == '\0') || (v_air_rel_load_sp < c_thr_wot_blend_lo)) {
    v_air_thr_angle_blend = v_air_thr_angle_map;
  }
  else {
    uVar1 = lib_sub_sat_u16(v_air_rel_load_sp,c_thr_wot_blend_lo);
    uVar1 = lib_div_shl16_rnd_sat(uVar1,-c_thr_wot_blend_lo);
    uVar3 = lib_sub_sat_u16(v_air_thr_wot,v_air_thr_angle_map);
    uVar1 = lib_mul_u16_shr16(uVar3,uVar1);
    v_air_thr_angle_blend = lib_add_sat_u16(v_air_thr_angle_map,uVar1);
  }
  v_air_thr_angle_sp = v_air_thr_angle_blend;
  if (v_air_thr_wot <= v_air_thr_angle_blend) {
    v_air_thr_angle_sp = v_air_thr_wot;
  }
  return;
}


/* ---- disassembly ----
0c577a  mov [-r0],r8
0c577c  mov r12,0xe50a
0c5780  mov r13,0xe15a
0c5784  shl r13,#0x2
0c5786  mov r14,#0xc000
0c578a  calls 0x0a461a
0c578e  mov 0xd760,r4
0c5792  mov r12,0xd706
0c5796  mov r13,0xd70e
0c579a  calls 0x0a42f4
0c579e  mov 0xd768,r4
0c57a2  mov r12,#0x1104
0c57a6  mov r13,#0x1c
0c57aa  mov r14,0xd760
0c57ae  calls 0x0a30b6
0c57b2  mov r12,#0x19b4
0c57b6  mov r13,#0x1c
0c57ba  calls 0x0a31a0
0c57be  mov r13,r4
0c57c0  mov r12,0xd768
0c57c4  calls 0x0a4eb2
0c57c8  mov 0xd76a,r4
0c57cc  mov r12,0xd760
0c57d0  mov r13,0xe094
0c57d4  calls 0x0a42e6
0c57d8  mov r12,r4
0c57da  mov r13,#0x0
0c57dc  mov r14,r12
0c57de  shl r12,#0xb
0c57e0  shl r13,#0xb
0c57e2  shr r14,#0x5
0c57e4  or r13,r14
0c57e6  mov r14,0xe096
0c57ea  calls 0x0a4528
0c57ee  mov r8,r4
0c57f0  mov r12,0xd76a
0c57f4  sub r12,#0x1
0c57f6  cmp r12,r8
0c57f8  jmpr cc_ULE,0x0c57fc
0c57fa  jmpr cc_UC,0x0c5802
0c57fc  LAB_0c57fc: mov r8,0xd76a
0c5800  sub r8,#0x1
0c5802  LAB_0c5802: mov 0xd762,r8
0c5806  mov r12,r8
0c5808  mov r13,0xd76a
0c580c  calls 0x0a4504
0c5810  mov r8,r4
0c5812  cmp r8,0x6b4
0c5816  jmpr cc_ULE,0x0c581e
0c5818  mov r12,0x6b4
0c581c  jmpr cc_UC,0x0c5820
0c581e  LAB_0c581e: mov r12,r8
0c5820  LAB_0c5820: mov 0xd764,r12
0c5824  mov r12,#0x1070
0c5828  mov r13,#0x1c
0c582c  mov r14,0xd764
0c5830  calls 0x0a3420
0c5834  mov r12,#0x172a
0c5838  mov r13,#0x1c
0c583c  calls 0x0a3364
0c5840  mov r12,r4
0c5842  mov r13,0xd764
0c5846  calls 0x0a4b74
0c584a  mov r8,r4
0c584c  mov r12,#0x170a
0c5850  mov r13,#0x1c
0c5854  calls 0x0a3364
0c5858  mov r12,r4
0c585a  mov r13,r8
0c585c  calls 0x0a4eb2
0c5860  mov 0xd766,r4
0c5864  mov r12,0xd072
0c5868  movbz r13,0x18b
0c586c  calls 0x0a4b1a
0c5870  mov r8,r4
0c5872  mov r12,0xd76a
0c5876  mov r13,0xd766
0c587a  calls 0x0a4b74
0c587e  mov r12,r4
0c5880  mov r13,0xd6f4
0c5884  calls 0x0a4b74
0c5888  mov [-r0],r4
0c588a  mov r12,0xd760
0c588e  mov r13,r8
0c5890  shr r13,#0x8
0c5892  calls 0x0a4eb2
0c5896  mov r12,r4
0c5898  mov r13,#0x40
0c589c  mov r14,[r0+]
0c589e  calls 0x0a461a
0c58a2  mov 0xd76c,r4
0c58a6  movb RL1,0x463
0c58aa  jmpr cc_EQ,0x0c58ee
0c58ac  mov r12,#0x110e
0c58b0  mov r13,#0x1c
0c58b4  mov r8,0xd6fe
0c58b8  cmp r8,0xd764
0c58bc  jmpr cc_NC,0x0c58c4
0c58be  mov r14,0xd6fe
0c58c2  jmpr cc_UC,0x0c58c8
0c58c4  LAB_0c58c4: mov r14,0xd764
0c58c8  LAB_0c58c8: calls 0x0a30b6
0c58cc  mov r12,#0x3147
0c58d0  mov r13,#0x1c
0c58d4  calls 0x0a3358
0c58d8  movbz r14,RL4
0c58da  shl r14,#0x8
0c58dc  mov r12,0xd76e
0c58e0  mov r13,0xd76c
0c58e4  calls 0x0a438a
0c58e8  mov 0xd76e,r4
0c58ec  jmpr cc_UC,0x0c58f6
0c58ee  LAB_0c58ee: mov r8,0xd76c
0c58f2  mov 0xd76e,r8
0c58f6  LAB_0c58f6: mov r12,#0x7fff
0c58fa  mov r13,0xd756
0c58fe  calls 0x0a42f4
0c5902  mov r12,r4
0c5904  mov r13,0xd6fc
0c5908  calls 0x0a42f4
0c590c  mov r8,r4
0c590e  mov r12,0xd76e
0c5912  mov r13,0xd752
0c5916  calls 0x0a4eda
0c591a  mov r12,r4
0c591c  mov r13,#0x0
0c591e  mov r14,r12
0c5920  shl r12,#0xf
0c5922  shl r13,#0xf
0c5924  shr r14,#0x1
0c5926  or r13,r14
0c5928  mov r14,r8
0c592a  calls 0x0a4528
0c592e  mov 0xd770,r4
0c5932  mov r12,#0xb38
0c5936  mov r13,#0x1c
0c593a  movbz r14,0xcada
0c593e  calls 0x0a3002
0c5942  mov r12,#0x10fa
0c5946  mov r13,#0x1c
0c594a  mov r14,0xe50a
0c594e  calls 0x0a310a
0c5952  mov r12,#0x20be
0c5956  mov r13,#0x1c
0c595a  calls 0x0a3296
0c595e  mov 0xd75c,r4
0c5962  mov r12,#0x9dfc
0c5966  mov r13,0xd770
0c596a  movbz r14,0xcada
0c596e  calls 0x0a3da2
0c5972  mov 0xd772,r4
0c5976  mov r12,0xe50a
0c597a  mov r13,0xe0a8
0c597e  calls 0x0a4504
0c5982  mov 0xd75e,r4
0c5986  movb RL1,0x4c8
0c598a  jmpr cc_EQ,0x0c59ce
0c598c  cmp r4,0x6b4
0c5990  jmpr cc_C,0x0c59ce
0c5992  mov r12,r4
0c5994  mov r13,0x6b4
0c5998  calls 0x0a4eb2
0c599c  mov r12,r4
0c599e  mov r13,0x6b4
0c59a2  neg r13
0c59a4  calls 0x0a4504
0c59a8  mov r8,r4
0c59aa  mov r12,0xd75c
0c59ae  mov r13,0xd772
0c59b2  calls 0x0a4eb2
0c59b6  mov r12,r4
0c59b8  mov r13,r8
0c59ba  calls 0x0a4b74
0c59be  mov r13,r4
0c59c0  mov r12,0xd772
0c59c4  calls 0x0a42e6
0c59c8  mov 0xd774,r4
0c59cc  jmpr cc_UC,0x0c59d6
0c59ce  LAB_0c59ce: mov r8,0xd772
0c59d2  mov 0xd774,r8
0c59d6  LAB_0c59d6: mov r8,0xd774
0c59da  cmp r8,0xd75c
0c59de  jmpr cc_NC,0x0c59e6
0c59e0  mov r8,0xd774
0c59e4  jmpr cc_UC,0x0c59ea
0c59e6  LAB_0c59e6: mov r8,0xd75c
0c59ea  LAB_0c59ea: mov 0xd75a,r8
0c59ee  mov r8,[r0+]
0c59f0  rets
*/
