// cam_flag_cb @ 0bd410  (4 bytes)

/* soft-timer 0xF668 callback: sets FD4E.8 (park re-adaptation dwell elapsed) */

void cam_flag_cb(void)

{
  v_idle_cl_flags = v_idle_cl_flags | 0x100;
  return;
}


/* ---- disassembly ----
0bd410  bset 0xfd4e.0x8
0bd412  rets
*/
