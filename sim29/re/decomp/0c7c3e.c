// air_model_seg_task @ 0c7c3e  (252 bytes)

/* 180 degCA segment group B (0d273e): runs MAF-closed manifold-filling + Dual-VVT VE forward model,
   selects predicted (0xD06A) vs inst (0xD04A, <400 segs) vs direct MAF (0xD0E6) -> cylinder charge
   0xD046 (hi byte 0xE254), max charge 0xD050, rel load 0xD052 */

void air_model_seg_task(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  
  sVar1 = v_air_seg_cnt;
  v_air_seg_cnt = sVar1 + 1;
  sVar1 = v_air_seg_cnt;
  if (sVar1 == 0) {
    v_air_seg_cnt = 0xffff;
  }
  air_maf_ref_select();
  air_thr_flow_map_seg();
  air_manif_vol_corr_calc();
  air_maf_model_err_calc();
  air_area_pi_ctrl();
  air_pratio_psi_calc();
  air_manifold_pres_step();
  air_maf_implied_map_calc();
  air_cyl_step_and_pred();
  air_ve_dual_vvt_update();
  uVar4 = v_air_map_pred;
  uVar4 = air_cyl_flow_calc(uVar4);
  v_air_cyl_flow_pred = uVar4;
  if ((c_air_maf_direct_en == '\0') && (uVar5 = v_air_seg_cnt, c_air_model_seg_min <= uVar5)) {
    uVar5 = v_air_seg_cnt;
    if (uVar5 < c_air_pred_seg_min) {
      uVar4 = v_air_cyl_flow;
    }
    else {
      uVar4 = v_air_cyl_flow_pred;
    }
  }
  else {
    uVar4 = v_air_maf_filt;
  }
  sVar1 = v_rpm_u16;
  uVar4 = lib_muldiv_u16_rnd_sat(uVar4,0xc000,sVar1 << 2);
  v_air_charge = uVar4;
  uVar3 = v_air_charge._1_1_;
  v_air_load_u8 = uVar3;
  air_charge_filt_deriv();
  uVar2 = v_rpm_u8;
  uVar3 = v_air_port_temp_cyl;
  uVar5 = lib_map2d_u8_x8y8(0x744a,uVar2,uVar3);
  uVar4 = v_air_p_ambient;
  uVar6 = lib_map1d_u8_x16(0x7456,uVar4);
  uVar5 = (uVar5 & 0xff) * (uVar6 & 0xff);
  if (uVar5 < 0x7fff) {
    DAT_00d078 = uVar5 * 2;
  }
  else {
    DAT_00d078 = 0xffff;
  }
  uVar4 = v_rpm_u16;
  uVar3 = lib_map1d_u8_x16(0x745e,uVar4);
  uVar4 = DAT_00d078;
  uVar4 = lib_mul_u16_u8_shr7_sat(uVar4,uVar3);
  v_air_charge_max = uVar4;
  uVar5 = v_air_charge;
  uVar4 = lib_div_shl16_rnd_sat(uVar5 >> 1,uVar4);
  v_air_rel_load = uVar4;
  return;
}


/* ---- disassembly ----
0c7c3e  mov [-r0],r9
0c7c40  sub 0xd064,0xff1e
0c7c44  mov r4,0xd064
0c7c48  cmp r4,#0x0
0c7c4a  jmpr cc_NE,0x0c7c50
0c7c4c  mov 0xd064,0xff1e
0c7c50  LAB_0c7c50: calls 0x0c8f2e
0c7c54  calls 0x0d14a8
0c7c58  calls 0x0c8c66
0c7c5c  calls 0x0c83f8
0c7c60  calls 0x0c8432
0c7c64  calla cc_UC,0x0c7e2e
0c7c68  calla cc_UC,0x0c7f3e
0c7c6c  calla cc_UC,0x0c813a
0c7c70  calla cc_UC,0x0c8162
0c7c74  calls 0x0c88b4
0c7c78  mov r12,0xd060
0c7c7c  calla cc_UC,0x0c827a
0c7c80  mov 0xd06a,r4
0c7c84  movb RL4,0x225d
0c7c88  cmpb RL4,#0x0
0c7c8a  jmpr cc_NE,0x0c7c96
0c7c8c  mov r4,0xd064
0c7c90  cmp r4,0x1918
0c7c94  jmpr cc_NC,0x0c7c9c
0c7c96  LAB_0c7c96: mov r9,0xd0e6
0c7c9a  jmpr cc_UC,0x0c7cb0
0c7c9c  LAB_0c7c9c: mov r4,0xd064
0c7ca0  cmp r4,0x1916
0c7ca4  jmpr cc_NC,0x0c7cac
0c7ca6  mov r9,0xd04a
0c7caa  jmpr cc_UC,0x0c7cb0
0c7cac  LAB_0c7cac: mov r9,0xd06a
0c7cb0  LAB_0c7cb0: mov r12,r9
0c7cb2  mov r13,#0xc000
0c7cb6  mov r14,0xd198
0c7cba  shl r14,#0x2
0c7cbc  calls 0x098794
0c7cc0  mov r9,r4
0c7cc2  mov 0xd046,r9
0c7cc6  movb RL4,0xd047
0c7cca  movb 0xe254,RL4
0c7cce  calls 0x0c8f48
0c7cd2  mov r12,#0x744a
0c7cd6  movbz r13,0xe2c0
0c7cda  movbz r14,0xe26a
0c7cde  calls 0x0978a6
0c7ce2  movbz r9,RL4
0c7ce4  mov r12,#0x7456
0c7ce8  mov r13,0xd0d8
0c7cec  calls 0x098116
0c7cf0  movbz r4,RL4
0c7cf2  mulu r9,r4
0c7cf4  mov r9,0xfe0e
0c7cf8  cmp r9,#0x7fff
0c7cfc  jmpr cc_C,0x0c7d04
0c7cfe  mov 0xd078,0xff1e
0c7d02  jmpr cc_UC,0x0c7d0c
0c7d04  LAB_0c7d04: mov r4,r9
0c7d06  shl r4,#0x1
0c7d08  mov 0xd078,r4
0c7d0c  LAB_0c7d0c: mov r12,#0x745e
0c7d10  mov r13,0xd198
0c7d14  calls 0x098116
0c7d18  movbz r13,RL4
0c7d1a  mov r12,0xd078
0c7d1e  calls 0x098e08
0c7d22  mov 0xd050,r4
0c7d26  mov r12,0xd046
0c7d2a  shr r12,#0x1
0c7d2c  mov r13,r4
0c7d2e  calls 0x098770
0c7d32  mov 0xd052,r4
0c7d36  mov r9,[r0+]
0c7d38  rets
*/
