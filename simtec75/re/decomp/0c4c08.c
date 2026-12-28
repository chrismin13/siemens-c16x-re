// air_model_10ms_gains @ 0c4c08  (192 bytes)

/* called from 0d5062 @ 0d510a after 0c5acc (which does NOT touch axis A): reads 0x71D3C via
   lib_split1d_u16 using caller's ubatt axis A (0..7) so idx 4..7 (>=10.8 V) spills into
   0x71D44..0x71D4B (32753..32766) */

void air_model_10ms_gains(void)

{
  undefined2 uVar1;
  
  air_model_flags_10ms();
  uVar1 = lib_split1d_u16((short)&m_air_flow_filt_time,0x1c);
  uVar1 = lib_div_shl16_rnd_sat(v_air_dt_seg >> 1,uVar1);
  lib_axis_set_a_u16(0x1092,0x1c,uVar1);
  v_air_flow_filt_k = lib_split1d_u16((short)&m_air_flow_filt_k,0x1c);
  lib_axis_set_a_u8(0x9fa,0x1c,v_rpm32);
  lib_axis_set_b_u16(0xfd2,0x1c,v_air_pratio);
  v_air_pred_lead = lib_split1d_u8((short)&m_air_pred_lead,0x1c);
  if ((v_air_sens_flags & 4) != 0) {
    v_air_pi_kp = lib_split2d_u16((short)&m_air_pi_maf_kp,0x1c);
    v_air_pi_ki = lib_split2d_u16((short)&m_air_pi_maf_ki,0x1c);
    return;
  }
  if ((v_air_sens_flags & 8) == 0) {
    v_air_pi_kp = 0;
    v_air_pi_ki = 0;
    return;
  }
  v_air_pi_kp = lib_split2d_u16((short)&m_air_pi_map_kp,0x1c);
  v_air_pi_ki = lib_split2d_u16((short)&m_air_pi_map_ki,0x1c);
  return;
}


/* ---- disassembly ----
0c4c08  calls 0x0c5acc
0c4c0c  mov r12,#0x1d3c
0c4c10  mov r13,#0x1c
0c4c14  calls 0x0a31a0
0c4c18  mov r13,r4
0c4c1a  mov r12,0xd716
0c4c1e  shr r12,#0x1
0c4c20  calls 0x0a4504
0c4c24  mov r14,r4
0c4c26  mov r12,#0x1092
0c4c2a  mov r13,#0x1c
0c4c2e  calls 0x0a30b6
0c4c32  mov r12,#0x1a7c
0c4c36  mov r13,#0x1c
0c4c3a  calls 0x0a31a0
0c4c3e  mov 0xd74a,r4
0c4c42  mov r12,#0x9fa
0c4c46  mov r13,#0x1c
0c4c4a  movbz r14,0xcada
0c4c4e  calls 0x0a3002
0c4c52  mov r12,#0xfd2
0c4c56  mov r13,#0x1c
0c4c5a  mov r14,0xd6fe
0c4c5e  calls 0x0a310a
0c4c62  mov r12,#0x32ff
0c4c66  mov r13,#0x1c
0c4c6a  calls 0x0a3168
0c4c6e  movb 0xca82,RL4
0c4c72  jnb 0xfd56.0x2,0x0c4c98
0c4c76  mov r12,#0x1a1c
0c4c7a  mov r13,#0x1c
0c4c7e  calls 0x0a3296
0c4c82  mov 0xd746,r4
0c4c86  mov r12,#0x19bc
0c4c8a  mov r13,#0x1c
0c4c8e  calls 0x0a3296
0c4c92  mov 0xd748,r4
0c4c96  rets
0c4c98  LAB_0c4c98: jnb 0xfd56.0x3,0x0c4cbe
0c4c9c  mov r12,#0x1a4c
0c4ca0  mov r13,#0x1c
0c4ca4  calls 0x0a3296
0c4ca8  mov 0xd746,r4
0c4cac  mov r12,#0x19ec
0c4cb0  mov r13,#0x1c
0c4cb4  calls 0x0a3296
0c4cb8  mov 0xd748,r4
0c4cbc  rets
0c4cbe  LAB_0c4cbe: mov 0xd746,0xff1c
0c4cc2  mov 0xd748,0xff1c
0c4cc6  rets
*/
