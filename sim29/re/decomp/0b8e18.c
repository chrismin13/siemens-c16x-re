// cam_in_chg_timer_cb @ 0b8e18  (6 bytes)

/* 10 ms soft-timer 14 (0xF7EE) callback: clear intake target-change latch 0xCC77 = 0 */

void cam_in_chg_timer_cb(void)

{
  v_cam_in_ramp_active = 0;
  return;
}


/* ---- disassembly ----
0b8e18  movb 0xcc77,0xff1c
0b8e1c  rets
*/
