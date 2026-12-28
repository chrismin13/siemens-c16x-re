// cam_sol_temp_task @ 0ab450  (60 bytes)

/* Every second: works out the estimated cam valve temperature 0xC1E1 again (map 0x90AA0 of oil and
   coolant temperature) and the cell of the learned holding drive that goes with it (axis 0x74222,
   0xC1E2). When the cell changes, 0xFD24.12 is set for one pass; the cam position control 0bc4b0
   then takes care not to carry over the old correction */

void cam_sol_temp_task(void)

{
  v_cam_sol_temp = lib_map2d_u8_x8y8(0x8aa0,v_oil_temp,v_ect);
  if ((DAT_00fd24 & 0x1000) != 0) {
    DAT_00fd24 = DAT_00fd24 & 0xefff;
  }
  lib_axis_set_a_u8(0x222,0x1d,v_cam_sol_temp);
  if (v_lib_axis_a_idx != v_cam_sol_temp_bin) {
    DAT_00fd24 = DAT_00fd24 | 0x1000;
    v_cam_sol_temp_bin = v_lib_axis_a_idx;
  }
  return;
}


/* ---- disassembly ----
0ab450  mov r12,#0x8aa0
0ab454  movbz r13,0xcb19
0ab458  movbz r14,0xcb55
0ab45c  calls 0x0a36bc
0ab460  movb 0xc1e1,RL4
0ab464  jnb 0xfd24.0xc,0x0ab46a
0ab468  bclr 0xfd24.0xc
0ab46a  LAB_0ab46a: mov r12,#0x222
0ab46e  mov r13,#0x1d
0ab472  movbz r14,0xc1e1
0ab476  calls 0x0a3002
0ab47a  movb RL1,0xcc45
0ab47e  cmpb RL1,0xc1e2
0ab482  jmpr cc_EQ,0x0ab48a
0ab484  bset 0xfd24.0xc
0ab486  movb 0xc1e2,RL1
0ab48a  LAB_0ab48a: rets
*/
