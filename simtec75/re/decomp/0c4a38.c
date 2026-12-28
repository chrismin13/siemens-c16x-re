// air_model_seg_task @ 0c4a38  (464 bytes)

/* each half rev: MAF/MAP errors, baro adapt, baro PI, VE, area PI, psi, manifold ODE, cylinder
   charge; then lagged MAP D736 and predicted charge D6DE (torque estimate and spark load input),
   filtered D6EC */

void air_model_seg_task(void)

{
  byte bVar1;
  ushort uVar2;
  short sVar3;
  undefined2 uVar4;
  short sVar5;
  
  sVar5 = v_air_charge_f;
  if (((v_drv_misc_flags & 0x200) == 0) && ((v_pwr_flags & 0x800) != 0)) {
    if ((v_drv_misc_flags & 0x100) == 0) {
      v_air_dt_seg = v_seg_dt_4us;
      uVar2 = DAT_00d72c;
    }
    else {
      v_air_dt_seg = v_seg_dt_4us << 1;
      uVar2 = DAT_00d738;
    }
    uVar2 = lib_lerp_u16(uVar2,v_air_flow_thr,v_air_flow_filt_k);
    if ((v_drv_misc_flags & 0x100) != 0) {
      uVar2 = lib_lerp_u16(uVar2,v_air_flow_thr,v_air_flow_filt_k);
    }
    DAT_00d6ee = (uVar2 >> 1) + (DAT_00d72c >> 1);
    DAT_00d738 = DAT_00d72c;
    if ((v_air_sens_flags & 4) == 0) {
      v_air_flow_ref = v_air_flow_thr;
    }
    else {
      v_air_flow_ref = v_air_maf_flow;
    }
    if ((v_air_sens_flags & 8) != 0) {
      v_air_map_err = -(v_air_p_man_lag - v_map_pres);
    }
    if ((v_air_sens_flags & 4) != 0) {
      v_air_maf_err = -(DAT_00d6ee - v_air_flow_ref);
    }
    DAT_00d72c = uVar2;
    air_pratio_high_hyst();
    air_baro_adapt();
    air_baro_pi_ctrl();
    air_ve_and_sensor_mgr();
    air_path_pi_ctrl();
    air_outflow_psi_lookup();
    air_manifold_pres_step();
    air_cyl_charge_step();
    if ((v_air_sens_flags & 8) != 0) {
      uVar4 = DAT_00d734;
      if ((v_drv_misc_flags & 0x100) != 0) {
        uVar4 = DAT_00d73a;
      }
      uVar4 = lib_lerp_u16(uVar4,v_air_p_man,(ushort)c_baro_adapt_flow_pt1._1_1_ << 8);
      if ((v_drv_misc_flags & 0x100) != 0) {
        uVar4 = lib_lerp_u16(uVar4,v_air_p_man,(ushort)c_baro_adapt_flow_pt1._1_1_ << 8);
      }
      lib_axis_set_a_u8(0x581,0x1d,v_rpm32);
      bVar1 = lib_split1d_u8((short)&m_air_map_lag_blend,0x1c);
      sVar5 = lib_mul_u16_u8_shr8(uVar4,bVar1);
      sVar3 = lib_mul_u16_u8_shr8(DAT_00d734,~bVar1);
      v_air_p_man_lag = sVar5 + sVar3;
      DAT_00d73a = DAT_00d734;
      DAT_00d734 = uVar4;
    }
    uVar4 = lib_mul_u16_shrn_sat_b(v_air_ve_slope,v_air_p_man_pred,0xb);
    v_air_flow_pred = lib_sub_sat_u16(uVar4,v_air_ve_offset);
    sVar5 = lib_muldiv_u16_rnd_sat(v_air_flow_pred,0xc000,v_rpm << 2);
    v_air_charge_grad = sVar5 - v_air_charge_pred;
    if ((v_drv_misc_flags & 0x100) == 0) {
      uVar2 = (ushort)c_air_charge_f_pt1;
    }
    else {
      v_air_charge_grad = v_air_charge_grad >> 1;
      uVar2 = (ushort)c_air_charge_f_pt1 << 1;
    }
    v_air_charge_pred = sVar5;
    if (v_air_charge_grad <= c_air_charge_f_bypass) {
      sVar5 = lib_lerp_u16(v_air_charge_f,sVar5,uVar2 << 8);
    }
  }
  v_air_charge_f = sVar5;
  return;
}


/* ---- disassembly ----
0c4a38  mov [-r0],r8
0c4a3a  mov [-r0],r6
0c4a3c  jnb 0xfd3a.0x9,0x0c4a44
0c4a40  jmpa cc_UC,0x0c4c02
0c4a44  LAB_0c4a44: jb 0xfd8a.0xb,0x0c4a4c
0c4a48  jmpa cc_UC,0x0c4c02
0c4a4c  LAB_0c4a4c: jb 0xfd3a.0x8,0x0c4a5e
0c4a50  mov r12,0xe15c
0c4a54  mov 0xd716,r12
0c4a58  mov r8,0xd72c
0c4a5c  jmpr cc_UC,0x0c4a6c
0c4a5e  LAB_0c4a5e: mov r8,0xe15c
0c4a62  shl r8,#0x1
0c4a64  mov 0xd716,r8
0c4a68  mov r8,0xd738
0c4a6c  LAB_0c4a6c: mov r12,r8
0c4a6e  mov r13,0xd6e6
0c4a72  mov r14,0xd74a
0c4a76  calls 0x0a438a
0c4a7a  mov r8,r4
0c4a7c  jnb 0xfd3a.0x8,0x0c4a90
0c4a80  mov r12,r8
0c4a82  mov r13,0xd6e6
0c4a86  mov r14,0xd74a
0c4a8a  calls 0x0a438a
0c4a8e  mov r8,r4
0c4a90  LAB_0c4a90: mov r6,r8
0c4a92  shr r6,#0x1
0c4a94  mov r12,0xd72c
0c4a98  shr r12,#0x1
0c4a9a  add r6,r12
0c4a9c  mov 0xd6ee,r6
0c4aa0  mov r12,0xd72c
0c4aa4  mov 0xd738,r12
0c4aa8  mov 0xd72c,r8
0c4aac  jnb 0xfd56.0x2,0x0c4aba
0c4ab0  mov r12,0xd6d0
0c4ab4  mov 0xd6e4,r12
0c4ab8  jmpr cc_UC,0x0c4ac2
0c4aba  LAB_0c4aba: mov r8,0xd6e6
0c4abe  mov 0xd6e4,r8
0c4ac2  LAB_0c4ac2: jnb 0xfd56.0x3,0x0c4ad4
0c4ac6  mov r8,0xd736
0c4aca  sub r8,0xe0da
0c4ace  neg r8
0c4ad0  mov 0xd6f2,r8
0c4ad4  LAB_0c4ad4: jnb 0xfd56.0x2,0x0c4ae6
0c4ad8  mov r8,0xd6ee
0c4adc  sub r8,0xd6e4
0c4ae0  neg r8
0c4ae2  mov 0xd6f0,r8
0c4ae6  LAB_0c4ae6: calla cc_UC,0x0c4e94
0c4aea  calla cc_UC,0x0c5144
0c4aee  calla cc_UC,0x0c5008
0c4af2  calls 0x0c5a26
0c4af6  calla cc_UC,0x0c4eb4
0c4afa  calla cc_UC,0x0c53fa
0c4afe  calla cc_UC,0x0c5480
0c4b02  calla cc_UC,0x0c566e
0c4b06  jnb 0xfd56.0x3,0x0c4b88
0c4b0a  jb 0xfd3a.0x8,0x0c4b14
0c4b0e  mov r8,0xd734
0c4b12  jmpr cc_UC,0x0c4b18
0c4b14  LAB_0c4b14: mov r8,0xd73a
0c4b18  LAB_0c4b18: mov r12,r8
0c4b1a  mov r13,0xd702
0c4b1e  movbz r14,0x12e
0c4b22  shl r14,#0x8
0c4b24  calls 0x0a438a
0c4b28  mov r8,r4
0c4b2a  jnb 0xfd3a.0x8,0x0c4b40
0c4b2e  mov r12,r8
0c4b30  mov r13,0xd702
0c4b34  movbz r14,0x12e
0c4b38  shl r14,#0x8
0c4b3a  calls 0x0a438a
0c4b3e  mov r8,r4
0c4b40  LAB_0c4b40: mov r12,#0x581
0c4b44  mov r13,#0x1d
0c4b48  movbz r14,0xcada
0c4b4c  calls 0x0a3002
0c4b50  mov r12,#0x329d
0c4b54  mov r13,#0x1c
0c4b58  calls 0x0a3168
0c4b5c  movb RL6,RL4
0c4b5e  mov r12,r8
0c4b60  movbz r13,RL6
0c4b62  calls 0x0a4b1a
0c4b66  mov [-r0],r4
0c4b68  mov r12,0xd734
0c4b6c  cplb RL6
0c4b6e  movbz r13,RL6
0c4b70  calls 0x0a4b1a
0c4b74  mov r6,[r0+]
0c4b76  add r6,r4
0c4b78  mov 0xd736,r6
0c4b7c  mov r12,0xd734
0c4b80  mov 0xd73a,r12
0c4b84  mov 0xd734,r8
0c4b88  LAB_0c4b88: mov r12,0xe096
0c4b8c  mov r13,0xd722
0c4b90  mov r14,#0xb
0c4b92  calls 0x0a4d2e
0c4b96  mov r12,r4
0c4b98  mov r13,0xe094
0c4b9c  calls 0x0a4eb2
0c4ba0  mov 0xd6e0,r4
0c4ba4  mov r12,r4
0c4ba6  mov r13,#0xc000
0c4baa  mov r14,0xe15a
0c4bae  shl r14,#0x2
0c4bb0  calls 0x0a461a
0c4bb4  mov r8,r4
0c4bb6  mov r6,r8
0c4bb8  sub r6,0xd6de
0c4bbc  mov 0xd6e2,r6
0c4bc0  mov 0xd6de,r8
0c4bc4  jnb 0xfd3a.0x8,0x0c4bd6
0c4bc8  ashr r6,#0x1
0c4bca  mov 0xd6e2,r6
0c4bce  movbz r8,0x203
0c4bd2  shl r8,#0x1
0c4bd4  jmpr cc_UC,0x0c4bda
0c4bd6  LAB_0c4bd6: movbz r8,0x203
0c4bda  LAB_0c4bda: mov r6,0x63e
0c4bde  cmp r6,0xd6e2
0c4be2  jmpr cc_SGE,0x0c4bee
0c4be4  mov r8,0xd6de
0c4be8  mov 0xd6ec,r8
0c4bec  jmpr cc_UC,0x0c4c02
0c4bee  LAB_0c4bee: mov r12,0xd6ec
0c4bf2  mov r13,0xd6de
0c4bf6  mov r14,r8
0c4bf8  shl r14,#0x8
0c4bfa  calls 0x0a438a
0c4bfe  mov 0xd6ec,r4
0c4c02  LAB_0c4c02: mov r6,[r0+]
0c4c04  mov r8,[r0+]
0c4c06  rets
*/
