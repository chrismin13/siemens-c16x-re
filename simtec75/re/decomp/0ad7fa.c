// diag_session_flag_clear @ 0ad7fa  (4 bytes)

/* clears 0xFD2A.1 (end of $10 02 diagnostic session) */

void diag_session_flag_clear(void)

{
  DAT_00fd2a = DAT_00fd2a & 0xfffd;
  return;
}


/* ---- disassembly ----
0ad7fa  bclr 0xfd2a.0x1
0ad7fc  rets
*/
