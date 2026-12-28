// air_cyl_charge_step @ 0c566e  (258 bytes)

/* computes cylinder mass flow 0xD6E8 = (D702*E096>>11)-E094, charge 0xD6EA, throttle mass flow
   0xD6E6 (via psi + EVAP 0xD072), manifold dp/dt 0xD704, predicted p_man 0xD722 */

void air_cyl_charge_step(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar1 = lib_mul_u16_shrn_sat_b(v_air_p_man,v_air_ve_slope,0xb);
  v_air_flow_cyl = lib_sub_sat_u16(uVar1,v_air_ve_offset);
  v_air_charge_cyl = lib_muldiv_u16_rnd_sat(v_air_flow_cyl,0xc000,v_rpm << 2);
  DAT_00d720 = v_air_p_man_dp;
  uVar2 = lib_mul_u16_u8_shr8(v_evap_purge_flow_reach,c_air_purge_flow_gain_fwd);
  if (c_thr_wot_blend_hi < v_air_pratio) {
    v_air_flow_thr = lib_sub_sat_u16(v_air_flow_cyl,uVar2 >> 8);
    v_air_p_man_dp = 0;
  }
  else {
    uVar1 = lib_mul_u16_shr16(v_air_psi_m,v_air_pratio);
    uVar1 = lib_sub_sat_u16(v_air_psi_b,uVar1);
    uVar1 = lib_mul_u16_shrn_sat_b(v_air_area_x_temp,uVar1,0xb);
    v_air_flow_thr = lib_mul_u16_shrn_sat_b(uVar1,v_air_p_up,0xb);
    uVar1 = lib_add_u16_s16_sat_s16(uVar2 >> 8,v_air_flow_thr - v_air_flow_cyl);
    v_air_p_man_dp = lib_mul_s16_u16_shrn_sat(uVar1,v_air_man_const,0xe);
  }
  uVar1 = lib_mul_u16_shr8_sat(v_seg_dt_4us,(ushort)v_air_pred_lead << 5);
  uVar3 = lib_add_sat_s16(v_air_p_man_dp,DAT_00d720);
  uVar1 = lib_mul_s16_u16_shr16(uVar3,uVar1);
  v_air_p_man_pred = lib_add_u16_s16_sat_u16(v_air_p_man,uVar1);
  if (v_air_p_up < v_air_p_man_pred) {
    v_air_p_man_pred = v_air_p_up - 1;
  }
  return;
}


/* ---- disassembly ----
0c566e  mov [-r0],r9
0c5670  mov [-r0],r8
0c5672  mov r12,0xd702
0c5676  mov r13,0xe096
0c567a  mov r14,#0xb
0c567c  calls 0x0a4d2e
0c5680  mov r12,r4
0c5682  mov r13,0xe094
0c5686  calls 0x0a4eb2
0c568a  mov 0xd6e8,r4
0c568e  mov r12,r4
0c5690  mov r13,#0xc000
0c5694  mov r14,0xe15a
0c5698  shl r14,#0x2
0c569a  calls 0x0a461a
0c569e  mov 0xd6ea,r4
0c56a2  mov r8,0xd704
0c56a6  mov 0xd720,r8
0c56aa  mov r12,0xd072
0c56ae  movbz r13,0x18a
0c56b2  calls 0x0a4b1a
0c56b6  mov r9,r4
0c56b8  mov r8,0xd6fe
0c56bc  cmp r8,0x6b6
0c56c0  jmpr cc_UGT,0x0c5714
0c56c2  mov r12,0xd732
0c56c6  mov r13,r8
0c56c8  calls 0x0a4b74
0c56cc  mov r13,r4
0c56ce  mov r12,0xd730
0c56d2  calls 0x0a4eb2
0c56d6  mov r8,r4
0c56d8  mov r12,0xd740
0c56dc  mov r13,r8
0c56de  mov r14,#0xb
0c56e0  calls 0x0a4d2e
0c56e4  mov r12,r4
0c56e6  mov r13,0xe098
0c56ea  mov r14,#0xb
0c56ec  calls 0x0a4d2e
0c56f0  mov 0xd6e6,r4
0c56f4  mov r12,r9
0c56f6  shr r12,#0x8
0c56f8  mov r13,r4
0c56fa  sub r13,0xd6e8
0c56fe  calls 0x0a4280
0c5702  mov r12,r4
0c5704  mov r13,0xd74c
0c5708  mov r14,#0xe
0c570a  calls 0x0a4d58
0c570e  mov 0xd704,r4
0c5712  jmpr cc_UC,0x0c5728
0c5714  LAB_0c5714: mov r12,0xd6e8
0c5718  mov r13,r9
0c571a  shr r13,#0x8
0c571c  calls 0x0a4eb2
0c5720  mov 0xd6e6,r4
0c5724  mov 0xd704,0xff1c
0c5728  LAB_0c5728: mov r12,0xe15c
0c572c  movbz r13,0xca82
0c5730  shl r13,#0x5
0c5732  calls 0x0a4b02
0c5736  mov r12,r4
0c5738  mov r9,r12
0c573a  mov r12,0xd704
0c573e  mov r13,0xd720
0c5742  calls 0x0a4270
0c5746  mov r12,r4
0c5748  mov r13,r9
0c574a  calls 0x0a4a42
0c574e  mov r13,r4
0c5750  mov r12,0xd702
0c5754  calls 0x0a42f4
0c5758  mov r8,r4
0c575a  cmp r8,0xe098
0c575e  jmpr cc_ULE,0x0c5766
0c5760  mov r8,0xe098
0c5764  sub r8,#0x1
0c5766  LAB_0c5766: mov 0xd722,r8
0c576a  mov r8,[r0+]
0c576c  mov r9,[r0+]
0c576e  ret
*/
