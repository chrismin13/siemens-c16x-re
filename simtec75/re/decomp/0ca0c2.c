// lam_trim_flags_clear @ 0ca0c2  (6 bytes)

/* called by obd_mode04_clear: clears fuel-trim lean/rich latch flags 0xFD62.3..4 */

void lam_trim_flags_clear(void)

{
  v_mon_flags_1 = v_mon_flags_1 & 0xffe7;
  return;
}


/* ---- disassembly ----
0ca0c2  bclr 0xfd62.0x4
0ca0c4  bclr 0xfd62.0x3
0ca0c6  rets
*/
