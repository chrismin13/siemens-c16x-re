// diag_dpid_tx_confirm @ 0ad71e  (6 bytes)

/* Runs when a data frame on CAN 0x5E8 has been sent (message 0x14 of table 0x93274): sends the next
   one with diag_dpid_tx 0ad75c */

void diag_dpid_tx_confirm(void)

{
  diag_dpid_tx();
  return;
}


/* ---- disassembly ----
0ad71e  calls 0x0ad75c
0ad722  rets
*/
