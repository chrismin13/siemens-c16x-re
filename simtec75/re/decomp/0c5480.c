// air_manifold_pres_step @ 0c5480  (494 bytes)

/* filling/emptying step: D74C = (IAT+300)*706CA*128 / V, V from four maps by idle/part and pressure
   rising/falling; trapezoidal pressure update D702, ratio D6FE */

void air_manifold_pres_step(void)

{
  int iVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  short sVar6;
  undefined2 uVar7;
  ushort uVar8;
  
  v_air_const_div = v_air_const_div + -1;
  if (v_air_const_div == '\0') {
    v_air_const_div = '\x01';
    if (c_air_vman_update_div != 0) {
      v_air_const_div = (char)(1 << (ushort)c_air_vman_update_div);
    }
    lib_axis_set_a_u16((short)&c_air_vman_charge_axis,0x1c,v_air_charge_sp);
    if (v_eng_state == '\x02') {
      lib_axis_set_b_u8(0xb28,0x1c,v_rpm32);
      if (v_air_p_man_dp < 0) {
        uVar3 = lib_split2d_u16((short)&m_air_vman_idle_fall_data,0x1c);
      }
      else {
        uVar3 = lib_split2d_u16((short)&m_air_vman_idle_rise_data,0x1c);
      }
    }
    else {
      lib_axis_set_b_u8(0xb1f,0x1c,v_rpm32);
      if (v_air_p_man_dp < 0) {
        uVar3 = lib_split2d_u16((short)&m_air_vman_part_fall_data,0x1c);
      }
      else {
        uVar3 = lib_split2d_u16((short)&m_air_vman_part_rise_data,0x1c);
      }
    }
    iVar1 = (uint)(v_iat + 300) * (uint)c_air_gas_const * 0x80;
    v_air_man_const = lib_div_u32_u16_rnd_sat((short)iVar1,(short)((uint)iVar1 >> 0x10),uVar3);
  }
  v_air_area_x_temp = lib_mul_u16_shr16(v_air_thr_area_eff,v_air_iat_density);
  uVar3 = lib_mul_u16_shrn_sat_b(v_air_area_x_temp,v_air_psi_m,0xb);
  uVar3 = lib_add_sat_u16(uVar3,v_air_ve_slope);
  uVar4 = lib_mul_u16_shrn_sat_b(v_air_area_x_temp,v_air_psi_b,0xb);
  uVar4 = lib_mul_u16_shrn_sat_b(uVar4,v_air_p_up,0xf);
  uVar4 = lib_add_sat_u16(uVar4,v_air_ve_offset >> 4);
  uVar5 = lib_mul_u16_u8_shr8(v_evap_purge_flow_reach,c_air_purge_flow_gain_fwd);
  uVar4 = lib_add_sat_u16(uVar4,uVar5 >> 0xc);
  uVar5 = lib_mul_u16_shrn_sat_b(v_air_dt_seg,v_air_man_const,0xb);
  sVar6 = lib_mul_u16_shr16(uVar5 >> 1,uVar3);
  uVar5 = lib_muldiv_u16_rnd_sat(uVar4,uVar5 >> 1,sVar6 + 0x800);
  uVar7 = lib_mul_s16_u16_shrn_sat(v_air_p_man_dp,v_air_dt_seg,0xe);
  uVar7 = lib_add_u16_s16_sat_s16(v_air_p_man,uVar7);
  uVar7 = lib_muldiv_u16_s16_u16_rnd_sat(0x801,uVar7,sVar6 + 0x800);
  uVar5 = lib_add_u16_s16_sat_u16(uVar5 >> 1,uVar7);
  uVar2 = v_air_p_up;
  uVar8 = lib_mul_u16_shr16(c_thr_wot_blend_hi,v_air_p_up);
  if ((uVar8 <= uVar5) && ((v_eng_flags & 2) == 0)) {
    uVar5 = lib_div_shl16_rnd_sat(uVar4,uVar3);
    uVar5 = uVar5 >> 1;
  }
  if ((uVar2 <= uVar5) && (uVar5 != 0)) {
    uVar5 = uVar2 - 1;
  }
  v_air_p_man = uVar5;
  v_air_pratio = lib_div_shl16_rnd_sat(uVar5,uVar2);
  return;
}


/* ---- disassembly ----
0c5480  mov [-r0],r9
0c5482  mov [-r0],r8
0c5484  mov [-r0],r7
0c5486  mov [-r0],r6
0c5488  addb 0xca81,0xff1e
0c548c  movb RL1,0xca81
0c5490  jmpa cc_NE,0x0c555a
0c5494  movb RL2,#0x1
0c5496  movb 0xca81,RL2
0c549a  movb RL1,0x2c8
0c549e  jmpr cc_EQ,0x0c54aa
0c54a0  movbz r12,RL1
0c54a2  mov r3,#0x1
0c54a4  shl r3,r12
0c54a6  movb 0xca81,RL3
0c54aa  LAB_0c54aa: mov r12,#0x10aa
0c54ae  mov r13,#0x1c
0c54b2  mov r14,0xe50a
0c54b6  calls 0x0a30b6
0c54ba  movb RL6,0xcc01
0c54be  cmpb RL6,#0x2
0c54c0  jmpr cc_EQ,0x0c54fa
0c54c2  mov r12,#0xb1f
0c54c6  mov r13,#0x1c
0c54ca  movbz r14,0xcada
0c54ce  calls 0x0a3058
0c54d2  mov r8,0xd704
0c54d6  cmp r8,#0x0
0c54d8  jmpr cc_SLT,0x0c54ea
0c54da  mov r12,#0x22d6
0c54de  mov r13,#0x1c
0c54e2  calls 0x0a3296
0c54e6  mov r6,r4
0c54e8  jmpr cc_UC,0x0c5530
0c54ea  LAB_0c54ea: mov r12,#0x2276
0c54ee  mov r13,#0x1c
0c54f2  calls 0x0a3296
0c54f6  mov r6,r4
0c54f8  jmpr cc_UC,0x0c5530
0c54fa  LAB_0c54fa: mov r12,#0xb28
0c54fe  mov r13,#0x1c
0c5502  movbz r14,0xcada
0c5506  calls 0x0a3058
0c550a  mov r8,0xd704
0c550e  cmp r8,#0x0
0c5510  jmpr cc_SLT,0x0c5522
0c5512  mov r12,#0x2216
0c5516  mov r13,#0x1c
0c551a  calls 0x0a3296
0c551e  mov r6,r4
0c5520  jmpr cc_UC,0x0c5530
0c5522  LAB_0c5522: mov r12,#0x21b6
0c5526  mov r13,#0x1c
0c552a  calls 0x0a3296
0c552e  mov r6,r4
0c5530  LAB_0c5530: movbz r12,0xcb4f
0c5534  add r12,#0x12c
0c5538  mov r8,0x6ca
0c553c  mulu r12,r8
0c553e  mov r13,0xfe0c
0c5542  mov r12,0xfe0e
0c5546  mov r9,r12
0c5548  shl r12,#0x7
0c554a  shl r13,#0x7
0c554c  shr r9,#0x9
0c554e  or r13,r9
0c5550  mov r14,r6
0c5552  calls 0x0a4528
0c5556  mov 0xd74c,r4
0c555a  LAB_0c555a: mov r12,0xd718
0c555e  mov r13,0xd6f4
0c5562  calls 0x0a4b74
0c5566  mov 0xd740,r4
0c556a  mov r12,r4
0c556c  mov r13,0xd732
0c5570  mov r14,#0xb
0c5572  calls 0x0a4d2e
0c5576  mov r12,r4
0c5578  mov r13,0xe096
0c557c  calls 0x0a42e6
0c5580  mov r9,r4
0c5582  mov r12,0xd740
0c5586  mov r13,0xd730
0c558a  mov r14,#0xb
0c558c  calls 0x0a4d2e
0c5590  mov r8,r4
0c5592  mov r12,r8
0c5594  mov r13,0xe098
0c5598  mov r14,#0xf
0c559a  calls 0x0a4d2e
0c559e  mov r8,r4
0c55a0  mov r12,r8
0c55a2  mov r13,0xe094
0c55a6  shr r13,#0x4
0c55a8  calls 0x0a42e6
0c55ac  mov r8,r4
0c55ae  mov r12,0xd072
0c55b2  movbz r13,0x18a
0c55b6  calls 0x0a4b1a
0c55ba  mov r12,r4
0c55bc  mov r6,r12
0c55be  mov r12,r8
0c55c0  mov r13,r6
0c55c2  shr r13,#0xc
0c55c4  calls 0x0a42e6
0c55c8  mov r8,r4
0c55ca  mov r12,0xd716
0c55ce  mov r13,0xd74c
0c55d2  mov r14,#0xb
0c55d4  calls 0x0a4d2e
0c55d8  mov r6,r4
0c55da  shr r6,#0x1
0c55dc  mov r12,r6
0c55de  mov r13,r9
0c55e0  calls 0x0a4b74
0c55e4  mov r7,r4
0c55e6  add r7,#0x800
0c55ea  mov r12,r8
0c55ec  mov r13,r6
0c55ee  mov r14,r7
0c55f0  calls 0x0a461a
0c55f4  mov r6,r4
0c55f6  shr r6,#0x1
0c55f8  mov r12,0xd704
0c55fc  mov r13,0xd716
0c5600  mov r14,#0xe
0c5602  calls 0x0a4d58
0c5606  mov r13,r4
0c5608  mov r12,0xd702
0c560c  calls 0x0a4280
0c5610  mov r13,r4
0c5612  mov r12,#0x801
0c5616  mov r14,r7
0c5618  calls 0x0a45be
0c561c  mov r13,r4
0c561e  mov r12,r6
0c5620  calls 0x0a42f4
0c5624  mov r6,r4
0c5626  mov r7,0xe098
0c562a  mov r12,0x6b6
0c562e  mov r13,r7
0c5630  calls 0x0a4b74
0c5634  cmp r4,r6
0c5636  jmpr cc_UGT,0x0c5648
0c5638  jb 0xfdbe.0x1,0x0c5648
0c563c  mov r12,r8
0c563e  mov r13,r9
0c5640  calls 0x0a4504
0c5644  mov r6,r4
0c5646  shr r6,#0x1
0c5648  LAB_0c5648: cmp r6,r7
0c564a  jmpr cc_C,0x0c5654
0c564c  cmp r6,#0x0
0c564e  jmpr cc_EQ,0x0c5654
0c5650  mov r6,r7
0c5652  sub r6,#0x1
0c5654  LAB_0c5654: mov 0xd702,r6
0c5658  mov r12,r6
0c565a  mov r13,r7
0c565c  calls 0x0a4504
0c5660  mov 0xd6fe,r4
0c5664  mov r6,[r0+]
0c5666  mov r7,[r0+]
0c5668  mov r8,[r0+]
0c566a  mov r9,[r0+]
0c566c  ret
*/
