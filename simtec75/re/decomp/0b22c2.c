// can_monitor_enable_cb @ 0b22c2  (4 bytes)

/* End of the wait timer 0xF642 (3 s after ignition on): sets 0xFD36.13, from now on a missing CAN
   message counts as a fault (0b22c2). Reached through the 100 ms timer callback table */

void can_monitor_enable_cb(void)

{
  v_can_flags = v_can_flags | 0x2000;
  return;
}


/* ---- disassembly ----
0b22c2  bset 0xfd36.0xd
0b22c4  rets
*/
