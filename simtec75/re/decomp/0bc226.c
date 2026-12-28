// cam_stop_reset @ 0bc226  (16 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* engine stop: zeroes 0xD3EA, 0xD3EC, timer 0xF666 and clears FD4E.6 */

void cam_stop_reset(void)

{
  v_cam_ctrl_state = 0;
  _v_cam_ctrl_reason = 0;
  v_cam_enable_delay = 0;
  v_idle_cl_flags = v_idle_cl_flags & 0xffbf;
  return;
}


/* ---- disassembly ----
0bc226  mov 0xd3ea,0xff1c
0bc22a  mov 0xd3ec,0xff1c
0bc22e  mov 0xf666,0xff1c
0bc232  bclr 0xfd4e.0x6
0bc234  rets
*/
