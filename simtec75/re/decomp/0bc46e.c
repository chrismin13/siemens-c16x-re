// cam_enable_timer_cb @ 0bc46e  (4 bytes)

/* soft-timer 0xF666 callback: sets FD4E.6 (post-start VVT enable delay elapsed) */

void cam_enable_timer_cb(void)

{
  v_idle_cl_flags = v_idle_cl_flags | 0x40;
  return;
}


/* ---- disassembly ----
0bc46e  bset 0xfd4e.0x6
0bc470  rets
*/
