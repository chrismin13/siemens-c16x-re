// cool_oil_temp_init @ 0cf966  (66 bytes)

/* called by sys_app_init: initializes modeled oil temp 0xCB19/0xCB1A/0xCB69 and Q8 0xE488 from 2D
   map 0x73873(ECT 0xCB55, IAT 0xCB4F); scale raw - 40 C (1 K/bit) */

void cool_oil_temp_init(void)

{
  lib_axis_set_a_u8(0xbcc,0x1c,v_ect);
  lib_axis_set_b_u8(0xbd5,0x1c,v_iat);
  v_oil_temp_peak = lib_split2d_u8((short)&m_oil_init_temp,0x1c);
  v_oil_temp_max_run = v_oil_temp_peak;
  v_oil_temp = v_oil_temp_peak;
  v_oil_temp_q8 = (ushort)v_oil_temp_peak << 8;
  return;
}


/* ---- disassembly ----
0cf966  mov r12,#0xbcc
0cf96a  mov r13,#0x1c
0cf96e  movbz r14,0xcb55
0cf972  calls 0x0a3002
0cf976  mov r12,#0xbd5
0cf97a  mov r13,#0x1c
0cf97e  movbz r14,0xcb4f
0cf982  calls 0x0a3058
0cf986  mov r12,#0x3873
0cf98a  mov r13,#0x1c
0cf98e  calls 0x0a31d8
0cf992  movb 0xcb1a,RL4
0cf996  movb 0xcb69,RL4
0cf99a  movb 0xcb19,RL4
0cf99e  movbz r12,RL4
0cf9a0  shl r12,#0x8
0cf9a2  mov 0xe488,r12
0cf9a6  rets
*/
