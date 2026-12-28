// can2_buf_reset_entry @ 09c362  (6 bytes)

/* calls can2_buf_reset */

void can2_buf_reset_entry(void)

{
  can2_buf_reset();
  return;
}


/* ---- disassembly ----
09c362  calls 0x09c548
09c366  rets
*/
