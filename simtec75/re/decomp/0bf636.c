// cam_diag_temp_limits @ 0bf636  (66 bytes)

/* 1 s lookup of cam diag rpm min/max (C950/C951) and temp factor (C952) vs oil temp CB19 */

void cam_diag_temp_limits(void)

{
  lib_axis_set_a_u8(0x18d,0x1d,v_oil_temp);
  v_cam_diag_rpm_min = lib_split1d_u8(0x30f1,0x1d);
  v_cam_diag_rpm_max = lib_split1d_u8(0x306f,0x1d);
  v_cam_diag_temp_fac = lib_map1d_u8_x8(0x9c7a,v_oil_temp);
  return;
}


/* ---- disassembly ----
0bf636  mov r12,#0x18d
0bf63a  mov r13,#0x1d
0bf63e  movbz r14,0xcb19
0bf642  calls 0x0a3002
0bf646  mov r12,#0x30f1
0bf64a  mov r13,#0x1d
0bf64e  calls 0x0a3168
0bf652  movb 0xc950,RL4
0bf656  mov r12,#0x306f
0bf65a  mov r13,#0x1d
0bf65e  calls 0x0a3168
0bf662  movb 0xc951,RL4
0bf666  mov r12,#0x9c7a
0bf66a  movbz r13,0xcb19
0bf66e  calls 0x0a349a
0bf672  movb 0xc952,RL4
0bf676  rets
*/
