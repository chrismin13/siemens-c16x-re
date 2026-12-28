// air_baro_pi_ctrl @ 0c5008  (316 bytes)

/* ambient pressure PI (active while FD54.9, ratio above 706A6): D708 = D706 + P + I */

void air_baro_pi_ctrl(void)

{
  undefined2 uVar1;
  short sVar2;
  
  if (v_run_time_100ms < c_baro_pi_min_time) {
LAB_0c5126:
    DAT_00d742 = 0;
    v_air_baro_pi_i = 0;
    v_air_baro_pi_out = 0;
  }
  else {
    if ((v_air_flags & 0x200) == 0) {
      sVar2 = c_baro_pi_decay_step;
      if ((v_drv_misc_flags & 0x100) != 0) {
        sVar2 = c_baro_pi_decay_step << 1;
      }
      DAT_00d742 = lib_ratelim_s16(0,DAT_00d742,sVar2);
      v_air_baro_pi_i = lib_ratelim_s16(0,v_air_baro_pi_i,sVar2);
    }
    else {
      if ((v_air_flags & 0x800) != 0) goto LAB_0c5126;
      if ((v_air_sens_flags & 4) == 0) {
        if ((v_air_sens_flags & 8) == 0) {
          DAT_00d742 = lib_ratelim_s16(0,DAT_00d742,c_baro_pi_decay_step);
          v_air_baro_pi_i = lib_ratelim_s16(0,v_air_baro_pi_i,c_baro_pi_decay_step);
        }
        else {
          if ((v_air_flags & 0x400) != 0) goto LAB_0c50ac;
          uVar1 = air_pi_int_step(c_baro_pi_a,v_air_map_err,0xc);
          uVar1 = lib_add_sat_s16(v_air_baro_pi_i,uVar1);
          v_air_baro_pi_i = lib_clamp_s16(uVar1,c_baro_pi_i_min,c_baro_pi_i_max);
          DAT_00d742 = lib_mul_s16_u16_shr16(v_air_map_err,c_baro_pi_kp_map);
        }
      }
      else if ((v_air_flags & 0x400) == 0) {
        uVar1 = air_pi_int_step(c_baro_pi_ki_maf,v_air_maf_err,0xc);
        uVar1 = lib_add_sat_s16(v_air_baro_pi_i,uVar1);
        v_air_baro_pi_i = lib_clamp_s16(uVar1,c_baro_pi_i_min,c_baro_pi_i_max);
        DAT_00d742 = lib_mul_s16_u16_shrn_sat(v_air_maf_err,c_baro_pi_kp_maf,0xc);
      }
      else {
LAB_0c50ac:
        DAT_00d742 = 0;
      }
    }
    v_air_baro_pi_out = lib_add_sat_s16(DAT_00d742,v_air_baro_pi_i);
  }
  v_air_p_amb_corr = lib_add_u16_s16_sat_u16(v_air_p_amb,v_air_baro_pi_out);
  return;
}


/* ---- disassembly ----
0c5008  mov r12,0xe742
0c500c  cmp r12,0x6ec
0c5010  jmpa cc_C,0x0c5126
0c5014  jnb 0xfd54.0x9,0x0c50dc
0c5018  jnb 0xfd54.0xb,0x0c5020
0c501c  jmpa cc_UC,0x0c5126
0c5020  LAB_0c5020: jnb 0xfd56.0x2,0x0c5068
0c5024  jb 0xfd54.0xa,0x0c50ac
0c5028  mov r12,0x506
0c502c  mov r13,0xd6f0
0c5030  mov r14,#0xc
0c5032  calla cc_UC,0x0c4e58
0c5036  mov r13,r4
0c5038  mov r12,0xd70c
0c503c  calls 0x0a4270
0c5040  mov r12,r4
0c5042  mov r13,0x8cc
0c5046  mov r14,0x8ca
0c504a  calls 0x0a4756
0c504e  mov 0xd70c,r4
0c5052  mov r12,0xd6f0
0c5056  mov r13,0x512
0c505a  mov r14,#0xc
0c505c  calls 0x0a4d58
0c5060  mov 0xd742,r4
0c5064  jmpa cc_UC,0x0c5114
0c5068  LAB_0c5068: jnb 0xfd56.0x3,0x0c50b2
0c506c  jb 0xfd54.0xa,0x0c50ac
0c5070  mov r12,0x508
0c5074  mov r13,0xd6f2
0c5078  mov r14,#0xc
0c507a  calla cc_UC,0x0c4e58
0c507e  mov r13,r4
0c5080  mov r12,0xd70c
0c5084  calls 0x0a4270
0c5088  mov r12,r4
0c508a  mov r13,0x8cc
0c508e  mov r14,0x8ca
0c5092  calls 0x0a4756
0c5096  mov 0xd70c,r4
0c509a  mov r12,0xd6f2
0c509e  mov r13,0x514
0c50a2  calls 0x0a4a42
0c50a6  mov 0xd742,r4
0c50aa  jmpr cc_UC,0x0c5114
0c50ac  LAB_0c50ac: mov 0xd742,0xff1c
0c50b0  jmpr cc_UC,0x0c5114
0c50b2  LAB_0c50b2: mov r12,0xff1c
0c50b6  mov r13,0xd742
0c50ba  mov r14,0x5f0
0c50be  calls 0x0a4800
0c50c2  mov 0xd742,r4
0c50c6  mov r12,0xff1c
0c50ca  mov r13,0xd70c
0c50ce  mov r14,0x5f0
0c50d2  calls 0x0a4800
0c50d6  mov 0xd70c,r4
0c50da  jmpr cc_UC,0x0c5114
0c50dc  LAB_0c50dc: jb 0xfd3a.0x8,0x0c50e6
0c50e0  mov r12,0x5f0
0c50e4  jmpr cc_UC,0x0c50ec
0c50e6  LAB_0c50e6: mov r12,0x5f0
0c50ea  shl r12,#0x1
0c50ec  LAB_0c50ec: mov [-r0],r12
0c50ee  mov r12,0xff1c
0c50f2  mov r13,0xd742
0c50f6  mov r14,[r0]
0c50f8  calls 0x0a4800
0c50fc  mov 0xd742,r4
0c5100  mov r13,[r0+]
0c5102  mov r12,0xff1c
0c5106  mov r14,r13
0c5108  mov r13,0xd70c
0c510c  calls 0x0a4800
0c5110  mov 0xd70c,r4
0c5114  LAB_0c5114: mov r12,0xd742
0c5118  mov r13,0xd70c
0c511c  calls 0x0a4270
0c5120  mov 0xd744,r4
0c5124  jmpr cc_UC,0x0c5132
0c5126  LAB_0c5126: mov 0xd742,0xff1c
0c512a  mov 0xd70c,0xff1c
0c512e  mov 0xd744,0xff1c
0c5132  LAB_0c5132: mov r12,0xd706
0c5136  mov r13,0xd744
0c513a  calls 0x0a42f4
0c513e  mov 0xd708,r4
0c5142  ret
*/
