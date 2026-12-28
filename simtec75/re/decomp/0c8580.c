// tq_revlim_clear_drpm @ 0c8580  (6 bytes)

/* shutdown/stop init (0dfd7c): clears rev-limiter delta-rpm lead state 0xE1B8 */

void tq_revlim_clear_drpm(void)

{
  DAT_00e1b8 = 0;
  return;
}


/* ---- disassembly ----
0c8580  mov 0xe1b8,0xff1c
0c8584  rets
*/
