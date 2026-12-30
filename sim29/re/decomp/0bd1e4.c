// cam_flush_hook @ 0bd1e4  (6 bytes)

/* Wrapper called by cam_flush_enable_mgr (0bcd7e) -> cam_flush_wave_step (0bb20a; S75 twin 0c0c3a)
    */

void cam_flush_hook(void)

{
  cam_flush_wave_step();
  return;
}


/* ---- disassembly ----
0bd1e4  calls 0x0bb20a
0bd1e8  rets
*/
