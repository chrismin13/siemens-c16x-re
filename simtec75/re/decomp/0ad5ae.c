// diag_rx_obd_7df @ 0ad5ae  (8 bytes)

/* Receives scan tool requests on CAN 0x7DF (message 8, id at 0x931C4) and treats them as if sent to
   this ECU (FD02.4 = 0), then 0ad5cc */

void diag_rx_obd_7df(void)

{
  DAT_00fd02 = DAT_00fd02 & 0xffef;
  diag_rx_indication();
  return;
}


/* ---- disassembly ----
0ad5ae  bclr 0xfd02.0x4
0ad5b0  calls 0x0ad5cc
0ad5b4  rets
*/
