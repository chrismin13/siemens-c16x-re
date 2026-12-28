// ign_clr_fd82_11 @ 0dbc5a  (4 bytes)

/* At start-up: clears FD82.11 = "the hand-over from the cranking spark angle is still running".
   Called from 0d97a8 */

void ign_clr_fd82_11(void)

{
  DAT_00fd82 = DAT_00fd82 & 0xf7ff;
  return;
}


/* ---- disassembly ----
0dbc5a  bclr 0xfd82.0xb
0dbc5c  rets
*/
