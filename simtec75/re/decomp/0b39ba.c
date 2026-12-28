// cru_controller_reset @ 0b39ba  (34 bytes)

/* clears 0xC7C7, 0xD190, 0xD198, 0xD18E, 0xD196, 0xD194, 0xC7C8, 0xD192 */

void cru_controller_reset(void)

{
  v_cru_ctrl_state = 0;
  v_cru_err_shaped = 0;
  v_cru_speed_err = 0;
  v_cru_demand = 0;
  v_cru_prop = 0;
  v_cru_integral = 0;
  v_cru_pedal_equiv = 0;
  v_cru_demand_f = 0;
  return;
}


/* ---- disassembly ----
0b39ba  movb 0xc7c7,0xff1c
0b39be  mov 0xd190,0xff1c
0b39c2  mov 0xd198,0xff1c
0b39c6  mov 0xd18e,0xff1c
0b39ca  mov 0xd196,0xff1c
0b39ce  mov 0xd194,0xff1c
0b39d2  movb 0xc7c8,0xff1c
0b39d6  mov 0xd192,0xff1c
0b39da  rets
*/
