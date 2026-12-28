// diag_rx_func @ 0ad5b8  (8 bytes)

/* Receives requests on CAN 0x102 (message 9, id at 0x9319C) and marks them as sent to several
   control units (FD02.4 = 1). The dispatcher 0ad206 then only allows $1A and $A9 (flag 0xAA in the
   service table), other services get NRC 11 */

void diag_rx_func(void)

{
  DAT_00fd02 = DAT_00fd02 | 0x10;
  diag_rx_indication();
  return;
}


/* ---- disassembly ----
0ad5b8  bset 0xfd02.0x4
0ad5ba  calls 0x0ad5cc
0ad5be  rets
*/
