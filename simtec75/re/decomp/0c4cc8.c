// air_upstream_pres_calc @ 0c4cc8  (42 bytes)

/* 10 ms (task 0x81) / init: upstream throttle pressure 0xD700 = ambient 0xD706 + intake pressure
   rise/drop 0xD758(0xD6E8) */

void air_upstream_pres_calc(void)

{
  lib_axis_set_a_u16(0x10c6,0x1c,v_air_flow_cyl);
  DAT_00d758 = lib_split1d_u16((short)&m_air_flow_dp,0x1c);
  v_air_p_up_nom = DAT_00d758 + v_air_p_amb;
  return;
}


/* ---- disassembly ----
0c4cc8  mov r12,#0x10c6
0c4ccc  mov r13,#0x1c
0c4cd0  mov r14,0xd6e8
0c4cd4  calls 0x0a30b6
0c4cd8  mov r12,#0x1cac
0c4cdc  mov r13,#0x1c
0c4ce0  calls 0x0a31a0
0c4ce4  mov 0xd758,r4
0c4ce8  add r4,0xd706
0c4cec  mov 0xd700,r4
0c4cf0  rets
*/
