// kwp_session_exit_hook @ 0a21b0  (10 bytes)

/* 1 ms timer 3 callback (0xF7D0) & session-timeout cleanup (0a2c94/0a2cc6): calls 09a3cc to restore
   normal mode after diagnostic session exit */

void kwp_session_exit_hook(void)

{
  sys_rst_fallback_clear();
  __software_reset();
  return;
}


/* ---- disassembly ----
0a21b0  calls 0x09a3cc
0a21b4  srst
0a21b8  rets
*/
