// lam_trim_inhibit_inc @ 0ca036  (44 bytes)

/* eng_state_machine: saturating add to trim-mon warm-up counter 0xCAF8 from step map
   0x73112(start_ect) */

void lam_trim_inhibit_inc(void)

{
  undefined1 uVar1;
  
  lib_axis_idx_a_u8(0xb60,0x1c,v_ect_start);
  uVar1 = lib_split1d_step_u8((short)&m_lam_trim_inh_inc,0x1c);
  v_lam_trim_inhibit_cnt = lib_add_sat_u8(v_lam_trim_inhibit_cnt,uVar1);
  return;
}


/* ---- disassembly ----
0ca036  mov r12,#0xb60
0ca03a  mov r13,#0x1c
0ca03e  movbz r14,0xcb57
0ca042  calls 0x0a33a8
0ca046  mov r12,#0x3112
0ca04a  mov r13,#0x1c
0ca04e  calls 0x0a3358
0ca052  movbz r13,RL4
0ca054  movbz r12,0xcaf8
0ca058  calls 0x0a42ce
0ca05c  movb 0xcaf8,RL4
0ca060  rets
*/
