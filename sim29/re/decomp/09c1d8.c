// cool_byp_valve_stop_cb @ 09c1d8  (4 bytes)

/* Engine-stop hook (0ddcb2): latches stop flag 0xFD12.8 to reset coolant bypass valve activation
   window */

void cool_byp_valve_stop_cb(void)

{
  ushort uVar1;
  
  uVar1 = v_obd_byp_clutch_flags;
  v_obd_byp_clutch_flags = uVar1 | 0x100;
  return;
}


/* ---- disassembly ----
09c1d8  bset 0xfd12.0x8
09c1da  rets
*/
