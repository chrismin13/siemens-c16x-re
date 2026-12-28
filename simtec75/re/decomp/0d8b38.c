// lam_heater_delay_start @ 0d8b38  (46 bytes)

/* run-up init: clear 0xFD7E.6/.7, 0xCBF9=step map 0x73116(start_ect), 0xE734=cal 0x70742 (verified)
    */

void lam_heater_delay_start(void)

{
  v_eng_flags3 = v_eng_flags3 & 0xffbf;
  lib_axis_idx_a_u8(0xad6,0x1c,v_ect_start);
  v_o2_heat_tmr = lib_split1d_step_u8((short)&m_lam_heater_delay,0x1c);
  v_eng_flags3 = v_eng_flags3 & 0xff7f;
  v_o2_ready_tmr = c_o2_ready_tmr_init;
  return;
}


/* ---- disassembly ----
0d8b38  bclr 0xfd7e.0x6
0d8b3a  mov r12,#0xad6
0d8b3e  mov r13,#0x1c
0d8b42  movbz r14,0xcb57
0d8b46  calls 0x0a33a8
0d8b4a  mov r12,#0x3116
0d8b4e  mov r13,#0x1c
0d8b52  calls 0x0a3358
0d8b56  movb 0xcbf9,RL4
0d8b5a  bclr 0xfd7e.0x7
0d8b5c  mov r12,0x742
0d8b60  mov 0xe734,r12
0d8b64  rets
*/
