// cam_enable_timer_cb @ 0b85e0  (4 bytes)

/* 100 ms soft-timer 14 (0xF822) callback: set post-start delay complete flag 0xFD40.0 (homolog S75
   0bc46e) */

void cam_enable_timer_cb(void)

{
  ushort uVar1;
  
  uVar1 = v_cam_flags_a;
  v_cam_flags_a = uVar1 | 1;
  return;
}


/* ---- disassembly ----
0b85e0  bset 0xfd40.0x0
0b85e2  rets
*/
