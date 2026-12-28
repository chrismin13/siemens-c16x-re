// fuel_inj_calc_init @ 0d5d62  (74 bytes)

/* engine stop/init: quantity and angle defaults */

void fuel_inj_calc_init(void)

{
  v_catstart_lean_weight = 0xff;
  DAT_00fd86 = DAT_00fd86 & 0xfff7 | 0x10;
  v_inj_quantity = 0;
  v_start_inj_qty = 0;
  lib_axis_set_a_u8(0xc56,0x1c,0);
  lib_axis_set_b_u16(0x1206,0x1c,0);
  v_inj_start_tooth = lib_split2d_u8((short)&m_inj_angle_start_data,0x1c);
  DAT_00cd23 = 0x3c;
  DAT_00cd25 = 0;
  return;
}


/* ---- disassembly ----
0d5d62  movb 0xcbe3,0xff1e
0d5d66  bclr 0xfd86.0x3
0d5d68  bset 0xfd86.0x4
0d5d6a  mov 0xf6b2,0xff1c
0d5d6e  mov 0xe6f0,0xff1c
0d5d72  mov r12,#0xc56
0d5d76  mov r13,#0x1c
0d5d7a  mov r14,#0x0
0d5d7c  calls 0x0a3002
0d5d80  mov r12,#0x1206
0d5d84  mov r13,#0x1c
0d5d88  mov r14,#0x0
0d5d8a  calls 0x0a310a
0d5d8e  mov r12,#0x335d
0d5d92  mov r13,#0x1c
0d5d96  calls 0x0a31d8
0d5d9a  movb 0xcd22,RL4
0d5d9e  movb RL1,#0x3c
0d5da2  movb 0xcd23,RL1
0d5da6  movb 0xcd25,0xff1c
0d5daa  rets
*/
