// air_baro_tmr16_cb @ 09ef44  (4 bytes)

/* 100 ms soft-timer 16 callback (0xF826): sets post-stop baro sampling ready flag 0xFD1C.1 */

void air_baro_tmr16_cb(void)

{
  ushort uVar1;
  
  uVar1 = v_baro_hist_flags;
  v_baro_hist_flags = uVar1 | 2;
  return;
}


/* ---- disassembly ----
09ef44  bset 0xfd1c.0x1
09ef46  rets
*/
