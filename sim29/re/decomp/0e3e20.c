// can2_rx_timeout_init @ 0e3e20  (24 bytes)

/* Initializes CAN2 RX timeout bytes 0xE404..0xE405 to 0xFF (S75 09c2b8) */

void can2_rx_timeout_init(void)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    (&DAT_00e404)[bVar1] = 0xff;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 2);
  return;
}


/* ---- disassembly ----
0e3e20  mov [-r0],r6
0e3e22  movb RL6,#0x0
0e3e24  LAB_0e3e24: movb RL4,#0xff
0e3e28  movbz r5,RL6
0e3e2a  movb [r5+#0xe404],RL4
0e3e2e  addb RL6,#0x1
0e3e30  cmpb RL6,#0x2
0e3e32  jmpr cc_C,0x0e3e24
0e3e34  mov r6,[r0+]
0e3e36  rets
*/
