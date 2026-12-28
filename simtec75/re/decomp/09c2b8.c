// can2_rx_timeout_init @ 09c2b8  (22 bytes)

/* Sets the two CAN2 supervision bytes 0xCEFD and 0xCEFE to 0xFF at start */

void can2_rx_timeout_init(void)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    (&DAT_00cefd)[bVar1] = 0xff;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 2);
  return;
}


/* ---- disassembly ----
09c2b8  movb RL1,#0x0
09c2ba  LAB_09c2ba: movb RL2,#0xff
09c2be  movbz r12,RL1
09c2c0  movb [r12+#0xcefd],RL2
09c2c4  addb RL1,#0x1
09c2c6  movbz r12,RL1
09c2c8  cmp r12,#0x2
09c2ca  jmpr cc_C,0x09c2ba
09c2cc  rets
*/
