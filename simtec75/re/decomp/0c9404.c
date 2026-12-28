// obd_dc_delay_tmr_cb @ 0c9404  (4 bytes)

/* 100 ms timer slot 24 callback (0x92EA4): sets 0xFD60.5 (OBD drive-cycle monitor delay elapsed) */

void obd_dc_delay_tmr_cb(void)

{
  v_obd_dc_flags = v_obd_dc_flags | 0x20;
  return;
}


/* ---- disassembly ----
0c9404  bset 0xfd60.0x5
0c9406  rets
*/
