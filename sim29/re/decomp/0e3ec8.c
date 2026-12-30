// can2_buf_reset_entry @ 0e3ec8  (6 bytes)

/* Wrapper calling can2_buf_reset 0e40f4 (S75 09c362) */

void can2_buf_reset_entry(void)

{
  can2_buf_reset();
  return;
}


/* ---- disassembly ----
0e3ec8  calls 0x0e40f4
0e3ecc  rets
*/
