// cam_therm_adapt_tmr_cb @ 0ba0f8  (4 bytes)

/* 100ms soft-timer 15 (0xF824) callback: sets thermal re-adaptation flag 0xFD40.3 (S75 twin 0bd410)
    */

void cam_therm_adapt_tmr_cb(void)

{
  ushort uVar1;
  
  uVar1 = v_cam_flags_a;
  v_cam_flags_a = uVar1 | 8;
  return;
}


/* ---- disassembly ----
0ba0f8  bset 0xfd40.0x3
0ba0fa  rets
*/
