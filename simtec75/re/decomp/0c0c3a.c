// cam_flush_hook @ 0c0c3a  (6 bytes)

/* 10 ms wrapper (from task 0x81 0ce720) -> cam_flush_wave_step (0be618) */

void cam_flush_hook(void)

{
  cam_flush_wave_step();
  return;
}


/* ---- disassembly ----
0c0c3a  calls 0x0be618
0c0c3e  rets
*/
