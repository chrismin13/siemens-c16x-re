// tq_revlim_init @ 0c8586  (10 bytes)

/* startup init (0ce88e): sets v_tq_revlim = cal 0x709CE (32767 = inactive) */

void tq_revlim_init(void)

{
  v_tq_revlim = c_revlim_tq_inactive;
  return;
}


/* ---- disassembly ----
0c8586  mov r12,0x9ce
0c858a  mov 0xe19e,r12
0c858e  rets
*/
