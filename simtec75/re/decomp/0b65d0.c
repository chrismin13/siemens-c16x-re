// cool_fan_switch_lock_cb @ 0b65d0  (4 bytes)

/* Runs when the 1 s timer 0xF67A ends (through the timer table entry 0x92EF0; the timer is set to
   cal 0x70309 = 1): clears 0xFD44.15, so the fan may move to its next stage. Together they keep at
   least 1 s between fan stages */

void cool_fan_switch_lock_cb(void)

{
  v_obd_mon_inhibit = v_obd_mon_inhibit & 0x7fff;
  return;
}


/* ---- disassembly ----
0b65d0  bclr 0xfd44.0xf
0b65d2  rets
*/
