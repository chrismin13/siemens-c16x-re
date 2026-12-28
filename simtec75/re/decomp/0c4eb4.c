// air_path_pi_ctrl @ 0c4eb4  (340 bytes)

/* throttle area PI from MAP (or MAF) error: D6F6=P+I; effective area D718 =
   E092*(1+D6F6+k(ratio)*D754)+D752 (Q15). Off for the first 706EE (3 s) of running */

void air_path_pi_ctrl(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  short sVar3;
  
  if (v_run_time_100ms < c_air_pi_min_time) {
LAB_0c4fa0:
    v_air_pi_p = 0;
    v_air_pi_i = 0;
    v_air_pi_out = 0;
  }
  else {
    if ((v_air_flags & 0x200) == 0) {
      if ((v_air_flags & 0x2000) != 0) goto LAB_0c4fa0;
      if ((v_air_sens_flags & 4) == 0) {
        if ((v_air_sens_flags & 8) == 0) goto LAB_0c4fa0;
        if ((v_air_flags & 0x1000) != 0) goto LAB_0c4f54;
        uVar2 = air_pi_int_step(v_air_pi_ki,v_air_map_err,0xc);
        uVar2 = lib_add_sat_s16(v_air_pi_i,uVar2);
        v_air_pi_i = lib_clamp_s16(uVar2,c_air_pi_i_min,c_air_pi_i_max);
        v_air_pi_p = lib_mul_s16_u16_shrn_sat(v_air_map_err,v_air_pi_kp,0xc);
      }
      else if ((v_air_flags & 0x1000) == 0) {
        uVar2 = air_pi_int_step(v_air_pi_ki,v_air_maf_err,9);
        uVar2 = lib_add_sat_s16(v_air_pi_i,uVar2);
        v_air_pi_i = lib_clamp_s16(uVar2,c_air_pi_i_min,c_air_pi_i_max);
        v_air_pi_p = lib_mul_s16_u16_shrn_sat(v_air_maf_err,v_air_pi_kp,9);
      }
      else {
LAB_0c4f54:
        v_air_pi_p = 0;
      }
    }
    else {
      sVar3 = c_air_pi_decay_step;
      if ((v_drv_misc_flags & 0x100) != 0) {
        sVar3 = c_air_pi_decay_step << 1;
      }
      v_air_pi_p = lib_ratelim_s16(0,v_air_pi_p,sVar3);
      v_air_pi_i = lib_ratelim_s16(0,v_air_pi_i,sVar3);
    }
    v_air_pi_out = lib_add_sat_s16(v_air_pi_p,v_air_pi_i);
  }
  lib_axis_set_a_u16(0x10b8,0x1c,v_air_pratio);
  uVar1 = lib_split1d_u8((short)&m_air_adapt_mul_weight,0x1c);
  v_air_adapt_mul_w = lib_mul_s16_u8_shr8(v_air_adapt_mul_nvm,uVar1);
  uVar2 = lib_add_sat_s16(v_air_adapt_mul_w,v_air_pi_out);
  uVar2 = lib_mul_s16_u16_shr15_sat(uVar2,v_air_thr_area_meas);
  uVar2 = lib_add_u16_s16_sat_u16(v_air_thr_area_meas,uVar2);
  v_air_thr_area_eff = lib_add_u16_s16_sat_u16(uVar2,v_air_adapt_add_nvm);
  return;
}


/* ---- disassembly ----
0c4eb4  mov [-r0],r8
0c4eb6  mov r12,0xe742
0c4eba  cmp r12,0x6ee
0c4ebe  jmpa cc_C,0x0c4fa0
0c4ec2  jb 0xfd54.0x9,0x0c4f5a
0c4ec6  jb 0xfd54.0xd,0x0c4fa0
0c4eca  jnb 0xfd56.0x2,0x0c4f10
0c4ece  jb 0xfd54.0xc,0x0c4f54
0c4ed2  mov r12,0xd748
0c4ed6  mov r13,0xd6f0
0c4eda  mov r14,#0x9
0c4edc  callr 0x0c4e58
0c4ede  mov r13,r4
0c4ee0  mov r12,0xd6fa
0c4ee4  calls 0x0a4270
0c4ee8  mov r12,r4
0c4eea  mov r13,0x8de
0c4eee  mov r14,0x516
0c4ef2  calls 0x0a4756
0c4ef6  mov 0xd6fa,r4
0c4efa  mov r12,0xd6f0
0c4efe  mov r13,0xd746
0c4f02  mov r14,#0x9
0c4f04  calls 0x0a4d58
0c4f08  mov 0xd71c,r4
0c4f0c  jmpa cc_UC,0x0c4f8e
0c4f10  LAB_0c4f10: jnb 0xfd56.0x3,0x0c4fa0
0c4f14  jb 0xfd54.0xc,0x0c4f54
0c4f18  mov r12,0xd748
0c4f1c  mov r13,0xd6f2
0c4f20  mov r14,#0xc
0c4f22  callr 0x0c4e58
0c4f24  mov r13,r4
0c4f26  mov r12,0xd6fa
0c4f2a  calls 0x0a4270
0c4f2e  mov r12,r4
0c4f30  mov r13,0x8de
0c4f34  mov r14,0x516
0c4f38  calls 0x0a4756
0c4f3c  mov 0xd6fa,r4
0c4f40  mov r12,0xd6f2
0c4f44  mov r13,0xd746
0c4f48  mov r14,#0xc
0c4f4a  calls 0x0a4d58
0c4f4e  mov 0xd71c,r4
0c4f52  jmpr cc_UC,0x0c4f8e
0c4f54  LAB_0c4f54: mov 0xd71c,0xff1c
0c4f58  jmpr cc_UC,0x0c4f8e
0c4f5a  LAB_0c4f5a: jb 0xfd3a.0x8,0x0c4f64
0c4f5e  mov r8,0x5f2
0c4f62  jmpr cc_UC,0x0c4f6a
0c4f64  LAB_0c4f64: mov r8,0x5f2
0c4f68  shl r8,#0x1
0c4f6a  LAB_0c4f6a: mov r12,0xff1c
0c4f6e  mov r13,0xd71c
0c4f72  mov r14,r8
0c4f74  calls 0x0a4800
0c4f78  mov 0xd71c,r4
0c4f7c  mov r12,0xff1c
0c4f80  mov r13,0xd6fa
0c4f84  mov r14,r8
0c4f86  calls 0x0a4800
0c4f8a  mov 0xd6fa,r4
0c4f8e  LAB_0c4f8e: mov r12,0xd71c
0c4f92  mov r13,0xd6fa
0c4f96  calls 0x0a4270
0c4f9a  mov 0xd6f6,r4
0c4f9e  jmpr cc_UC,0x0c4fac
0c4fa0  LAB_0c4fa0: mov 0xd71c,0xff1c
0c4fa4  mov 0xd6fa,0xff1c
0c4fa8  mov 0xd6f6,0xff1c
0c4fac  LAB_0c4fac: mov r12,#0x10b8
0c4fb0  mov r13,#0x1c
0c4fb4  mov r14,0xd6fe
0c4fb8  calls 0x0a30b6
0c4fbc  mov r12,#0x3163
0c4fc0  mov r13,#0x1c
0c4fc4  calls 0x0a3168
0c4fc8  movbz r13,RL4
0c4fca  mov r12,0xd754
0c4fce  calls 0x0a4970
0c4fd2  mov 0xd756,r4
0c4fd6  mov r12,r4
0c4fd8  mov r13,0xd6f6
0c4fdc  calls 0x0a4270
0c4fe0  mov r12,r4
0c4fe2  mov r13,0xe092
0c4fe6  calls 0x0a4a5a
0c4fea  mov r13,r4
0c4fec  mov r12,0xe092
0c4ff0  calls 0x0a42f4
0c4ff4  mov r8,r4
0c4ff6  mov r12,r8
0c4ff8  mov r13,0xd752
0c4ffc  calls 0x0a42f4
0c5000  mov 0xd718,r4
0c5004  mov r8,[r0+]
0c5006  ret
*/
