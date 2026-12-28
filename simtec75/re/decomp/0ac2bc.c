// evap_start_delay_calc @ 0ac2bc  (34 bytes)

/* purge start delay 0xD06A = step map 0x7198C(start_ect): 60 s <20 C, 30 s >=20 C */

void evap_start_delay_calc(void)

{
  lib_axis_idx_a_u8(0xa28,0x1c,v_ect_start);
  DAT_00d06a = lib_split1d_step_u16((short)&m_evap_start_delay,0x1c);
  return;
}


/* ---- disassembly ----
0ac2bc  mov r12,#0xa28
0ac2c0  mov r13,#0x1c
0ac2c4  movbz r14,0xcb57
0ac2c8  calls 0x0a33a8
0ac2cc  mov r12,#0x198c
0ac2d0  mov r13,#0x1c
0ac2d4  calls 0x0a3364
0ac2d8  mov 0xd06a,r4
0ac2dc  rets
*/
