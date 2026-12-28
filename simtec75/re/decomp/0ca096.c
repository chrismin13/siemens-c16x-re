// lam_trim_inhibit_dec @ 0ca096  (44 bytes)

/* KL15-off hook: saturating sub from trim-mon counter 0xCAF8 from step map 0x7310E(peak_oil_temp)
    */

void lam_trim_inhibit_dec(void)

{
  undefined1 uVar1;
  
  lib_axis_idx_a_u8(0xb5b,0x1c,v_oil_temp_peak);
  uVar1 = lib_split1d_step_u8((short)&m_lam_trim_inh_dec,0x1c);
  v_lam_trim_inhibit_cnt = lib_sub_sat_u8(v_lam_trim_inhibit_cnt,uVar1);
  return;
}


/* ---- disassembly ----
0ca096  mov r12,#0xb5b
0ca09a  mov r13,#0x1c
0ca09e  movbz r14,0xcb1a
0ca0a2  calls 0x0a33a8
0ca0a6  mov r12,#0x310e
0ca0aa  mov r13,#0x1c
0ca0ae  calls 0x0a3358
0ca0b2  movbz r13,RL4
0ca0b4  movbz r12,0xcaf8
0ca0b8  calls 0x0a4e94
0ca0bc  movb 0xcaf8,RL4
0ca0c0  rets
*/
