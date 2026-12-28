// io_ssc_tx_isr @ 0a1ac2  (6 bytes)

/* Interrupt "SPI byte sent": only switches itself off again (bfldl 0xFF72). The real work is done
   on receive (0a18dc) */

void io_ssc_tx_isr(void)

{
  SSCTIC = SSCTIC | 0xc0;
  return;
}


/* ---- disassembly ----
0a1ac2  bfldl 0xff72,#0x0,#0xc0
0a1ac6  reti
*/
