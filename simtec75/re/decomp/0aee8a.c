// ac_load_on_delay_cb @ 0aee8a  (4 bytes)

/* end of c_ac_on_flag_delay (timer 0xF5FE): from now on the compressor load is counted (0xFD2A.5 =
   1). Was ac_timer_cb_fd2a5 */

void ac_load_on_delay_cb(void)

{
  DAT_00fd2a = DAT_00fd2a | 0x20;
  return;
}


/* ---- disassembly ----
0aee8a  bset 0xfd2a.0x5
0aee8c  rets
*/
