// misf_temp_factor_calc @ 0cac2e  (34 bytes)

/* looks up coolant misfire roughness threshold multiplier 0xCB01 from 0x733C1(ECT) (128 = 1.0) */

void misf_temp_factor_calc(void)

{
  lib_axis_set_a_u8(0xb8a,0x1c,v_ect);
  v_misf_temp_fac = lib_split1d_u8((short)&m_misf_temp_fac,0x1c);
  return;
}


/* ---- disassembly ----
0cac2e  mov r12,#0xb8a
0cac32  mov r13,#0x1c
0cac36  movbz r14,0xcb55
0cac3a  calls 0x0a3002
0cac3e  mov r12,#0x33c1
0cac42  mov r13,#0x1c
0cac46  calls 0x0a3168
0cac4a  movb 0xcb01,RL4
0cac4e  rets
*/
