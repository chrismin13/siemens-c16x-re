// sys_ubatt_coil_init @ 0dc7a6  (68 bytes)

/* init: 0xF6EC/0xF6F0 from 0x71E04/0x71E14 on ubatt axis 0x70C27 (coil dwell, NOT injector dead
   time), 0xF6EE = 0x701D3 (24), 0xF6EA = 0x9FFF */

void sys_ubatt_coil_init(void)

{
  v_pwr_flags = v_pwr_flags & 0xfdff;
  v_ign_dwell_factor = 0x9fff;
  lib_axis_set_a_u8(0xc27,0x1c,v_ubatt);
  v_coil_dwell = lib_split1d_u16((short)&m_coil_dwell_data,0x1c);
  v_coil_dwell_cold = lib_split1d_u16((short)&m_coil_dwell_cold_data,0x1c);
  DAT_00f6ee = (ushort)c_coil_multispark_pause;
  return;
}


/* ---- disassembly ----
0dc7a6  bclr 0xfd8a.0x9
0dc7a8  mov r12,#0x9fff
0dc7ac  mov 0xf6ea,r12
0dc7b0  mov r12,#0xc27
0dc7b4  mov r13,#0x1c
0dc7b8  movbz r14,0xcd3a
0dc7bc  calls 0x0a3002
0dc7c0  mov r12,#0x1e04
0dc7c4  mov r13,#0x1c
0dc7c8  calls 0x0a31a0
0dc7cc  mov 0xf6ec,r4
0dc7d0  mov r12,#0x1e14
0dc7d4  mov r13,#0x1c
0dc7d8  calls 0x0a31a0
0dc7dc  mov 0xf6f0,r4
0dc7e0  movbz r12,0x1d3
0dc7e4  mov 0xf6ee,r12
0dc7e8  rets
*/
