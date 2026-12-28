// ac_restart_delay_cb @ 0aee9a  (6 bytes)

/* end of the compressor restart delay (timer 0xF652) after an idle-droop cut-out or an engine
   start: the compressor may run again (0xFD9A.12 = 1, .13 = 0). Was ac_timer_cb_fd9a */

void ac_restart_delay_cb(void)

{
  v_ac_flags = v_ac_flags & 0xdfff | 0x1000;
  return;
}


/* ---- disassembly ----
0aee9a  bset 0xfd9a.0xc
0aee9c  bclr 0xfd9a.0xd
0aee9e  rets
*/
