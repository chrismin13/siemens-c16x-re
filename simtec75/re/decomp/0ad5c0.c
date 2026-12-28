// diag_tx_confirm_7e8 @ 0ad5c0  (6 bytes)

/* Runs when an answer on CAN 0x7E8 has been sent (message 0x13 of table 0x93274): frees the request
   buffer through 0ad664 */

void diag_tx_confirm_7e8(void)

{
  diag_buf_reset();
  return;
}


/* ---- disassembly ----
0ad5c0  calls 0x0ad664
0ad5c4  rets
*/
