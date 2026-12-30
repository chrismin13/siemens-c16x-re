// cam_ex_ramp_tmr_cb @ 0b8e1e  (6 bytes)

/* 10ms soft-timer 15 (0xF7F0) callback: clears exhaust target ramp latch 0xCD8D */

void cam_ex_ramp_tmr_cb(void)

{
  v_cam_ex_ramp_active = 0;
  return;
}


/* ---- disassembly ----
0b8e1e  movb 0xcd8d,0xff1c
0b8e22  rets
*/
