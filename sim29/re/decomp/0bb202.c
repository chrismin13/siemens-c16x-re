// cam_flush_init @ 0bb202  (8 bytes)

/* Power-on init: sets cold-oil solenoid flush cycle counter 0xE1A0 = 1 (S75 twin 0be610) */

void cam_flush_init(void)

{
  v_cam_flush_cycle_cnt = 1;
  return;
}


/* ---- disassembly ----
0bb202  movb RL4,#0x1
0bb204  movb 0xe1a0,RL4
0bb208  rets
*/
