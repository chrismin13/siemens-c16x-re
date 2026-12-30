// cam_stop_reset @ 0b83ca  (16 bytes)

/* Engine-stop reset (0bd082): clear VVT state 0xCB58, substate 0xCB5A, delay timer 0xF822, and
   timer-done flag 0xFD40.0 */

void cam_stop_reset(void)

{
  ushort uVar1;
  
  v_cam_ctrl_state = 0;
  v_cam_ctrl_substate = 0;
  DAT_00f822 = 0;
  uVar1 = v_cam_flags_a;
  v_cam_flags_a = uVar1 & 0xfffe;
  return;
}


/* ---- disassembly ----
0b83ca  mov 0xcb58,0xff1c
0b83ce  mov 0xcb5a,0xff1c
0b83d2  mov 0xf822,0xff1c
0b83d6  bclr 0xfd40.0x0
0b83d8  rets
*/
