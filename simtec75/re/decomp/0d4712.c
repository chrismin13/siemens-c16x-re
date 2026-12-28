// fuel_tc_thresh_init @ 0d4712  (38 bytes)

/* CORRECTS sens_coolant_thresh_init in 11_tq.tsv: init: 0xCBC9 = 255, 0xE6D4 = minimum base-fuel
   step vs coolant */

void fuel_tc_thresh_init(void)

{
  v_fuel_tc_neg_hold = 0xff;
  lib_axis_set_a_u8(0xc02,0x1c,v_ect);
  v_fuel_tc_step_min = lib_split1d_u16((short)&m_fuel_tc_step_min,0x1c);
  return;
}


/* ---- disassembly ----
0d4712  movb 0xcbc9,0xff1e
0d4716  mov r12,#0xc02
0d471a  mov r13,#0x1c
0d471e  movbz r14,0xcb55
0d4722  calls 0x0a3002
0d4726  mov r12,#0x1e94
0d472a  mov r13,#0x1c
0d472e  calls 0x0a31a0
0d4732  mov 0xe6d4,r4
0d4736  rets
*/
