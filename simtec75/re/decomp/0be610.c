// cam_flush_init @ 0be610  (8 bytes)

/* init cold-oil solenoid flush cycle counter v_cam_flush_cyc = 1 */

void cam_flush_init(void)

{
  v_cam_flush_cyc = 1;
  return;
}


/* ---- disassembly ----
0be610  movb RL1,#0x1
0be612  movb 0xc945,RL1
0be616  rets
*/
