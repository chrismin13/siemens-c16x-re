// cam_sol_temp_init @ 0ab43a  (22 bytes)

/* At start-up, sets the estimated cam valve temperature 0xC1E1 from map 0x90AA0 (oil temperature
   0xCB19, coolant 0xCB55) */

void cam_sol_temp_init(void)

{
  v_cam_sol_temp = lib_map2d_u8_x8y8(0x8aa0,v_oil_temp,v_ect);
  return;
}


/* ---- disassembly ----
0ab43a  mov r12,#0x8aa0
0ab43e  movbz r13,0xcb19
0ab442  movbz r14,0xcb55
0ab446  calls 0x0a36bc
0ab44a  movb 0xc1e1,RL4
0ab44e  rets
*/
