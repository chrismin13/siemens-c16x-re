// catstart_window_timer_cb @ 0dc7ea  (6 bytes)

/* 100 ms soft timer 0xF632 expired: clears FDC4.12/.13. Timer and bits are set by eng_state_machine
   at crank->run (0da0fc-0da14c) */

void catstart_window_timer_cb(void)

{
  v_start_gear_flags = v_start_gear_flags & 0xcfff;
  return;
}


/* ---- disassembly ----
0dc7ea  bclr 0xfdc4.0xd
0dc7ec  bclr 0xfdc4.0xc
0dc7ee  rets
*/
