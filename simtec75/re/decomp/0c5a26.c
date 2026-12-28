// air_ve_and_sensor_mgr @ 0c5a26  (166 bytes)

/* upstream pressure E098, VE sub-models, throttle area E092 (91EA8), max charge E0A8, relative load
   E0A6, MAF/MAP selection */

void air_ve_and_sensor_mgr(void)

{
  short sVar1;
  
  lib_axis_set_a_u16(0x142a,0x1c,v_air_flow_cyl);
  sVar1 = lib_split1d_u16(0x550,0x1e);
  v_air_p_up = v_air_p_amb_corr - sVar1;
  air_charge_temp_corr();
  air_ve_egr_resid_corr();
  air_ve_vvt_vis_interp();
  air_ve_apply_corr();
  v_air_thr_area_meas = lib_map2d_u16_x16y8(0x9ea8,v_thr_angle_fast,v_rpm32);
  sVar1 = lib_map1d_u8_x8(0x9eb4,v_rpm32);
  v_air_max_charge = lib_mul_u16_shr15_sat(sVar1 << 8,v_air_density);
  v_air_rel_load = lib_div_shl16_rnd_sat(v_air_charge_pred >> 1,v_air_max_charge);
  air_pulsation_detect();
  if (((((v_air_flags & 0x10) == 0) && ((v_eng_flags & 1) == 0)) && ((v_air_flags & 8) == 0)) &&
     (c_air_maf_en != '\0')) {
    v_air_sens_flags = v_air_sens_flags | 4;
  }
  else {
    if (((v_air_sens_flags & 0x400) == 0) && (c_air_map_en != '\0')) {
      v_air_sens_flags = v_air_sens_flags & 0xfffb | 8;
      return;
    }
    v_air_sens_flags = v_air_sens_flags & 0xfffb;
  }
  v_air_sens_flags = v_air_sens_flags & 0xfff7;
  return;
}


/* ---- disassembly ----
0c5a26  mov r12,#0x142a
0c5a2a  mov r13,#0x1c
0c5a2e  mov r14,0xd6e8
0c5a32  calls 0x0a30b6
0c5a36  mov r12,#0x550
0c5a3a  mov r13,#0x1e
0c5a3e  calls 0x0a31a0
0c5a42  mov r12,0xd708
0c5a46  sub r12,r4
0c5a48  mov 0xe098,r12
0c5a4c  calla cc_UC,0x0c5d28
0c5a50  calla cc_UC,0x0c5df8
0c5a54  calla cc_UC,0x0c5e78
0c5a58  calla cc_UC,0x0c65e0
0c5a5c  mov r12,#0x9ea8
0c5a60  mov r13,0xd0ba
0c5a64  movbz r14,0xcada
0c5a68  calls 0x0a3da2
0c5a6c  mov 0xe092,r4
0c5a70  mov r12,#0x9eb4
0c5a74  movbz r13,0xcada
0c5a78  calls 0x0a349a
0c5a7c  movbz r12,RL4
0c5a7e  shl r12,#0x8
0c5a80  mov r13,0xe0b0
0c5a84  calls 0x0a4b7c
0c5a88  mov 0xe0a8,r4
0c5a8c  mov r12,0xd6de
0c5a90  shr r12,#0x1
0c5a92  mov r13,r4
0c5a94  calls 0x0a4504
0c5a98  mov 0xe0a6,r4
0c5a9c  calls 0x0c47fa
0c5aa0  jb 0xfd54.0x4,0x0c5ab6
0c5aa4  jb 0xfdbe.0x0,0x0c5ab6
0c5aa8  jb 0xfd54.0x3,0x0c5ab6
0c5aac  movb RL1,0x4a5
0c5ab0  jmpr cc_EQ,0x0c5ab6
0c5ab2  bset 0xfd56.0x2
0c5ab4  jmpr cc_UC,0x0c5ac8
0c5ab6  LAB_0c5ab6: jb 0xfd56.0xa,0x0c5ac6
0c5aba  movb RL1,0x4a7
0c5abe  jmpr cc_EQ,0x0c5ac6
0c5ac0  bclr 0xfd56.0x2
0c5ac2  bset 0xfd56.0x3
0c5ac4  rets
0c5ac6  LAB_0c5ac6: bclr 0xfd56.0x2
0c5ac8  LAB_0c5ac8: bclr 0xfd56.0x3
0c5aca  rets
*/
