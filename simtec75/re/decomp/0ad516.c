// diag_rx_phys_7e0 @ 0ad516  (8 bytes)

/* Receives tester requests on CAN 0x7E0 (message 6 of table 0x93274, id through 0x931F4 and
   0x9318C): marks them as sent to this ECU only (FD02.4 = 0) and passes them to diag_rx_indication
   0ad5cc */

void diag_rx_phys_7e0(void)

{
  DAT_00fd02 = DAT_00fd02 & 0xffef;
  diag_rx_indication();
  return;
}


/* ---- disassembly ----
0ad516  bclr 0xfd02.0x4
0ad518  calls 0x0ad5cc
0ad51c  rets
*/
