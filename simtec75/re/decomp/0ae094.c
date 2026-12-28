// diag_devctl_abort_e3 @ 0ae094  (52 bytes)

/* Ends every tester control because its conditions no longer hold: stops them all (0b908a), holds
   back the normal answer when one is being built (FD02.1 to .6) and queues the answer 7F AE E3 with
   two detail bytes that the caller has put at D0CD and D0CE (5 bytes from D0CB, length in D0CA;
   sent by 0ad45a) */

void diag_devctl_abort_e3(void)

{
  diag_devctl_stop_all();
  if ((DAT_00fd02 & 2) != 0) {
    DAT_00fd02 = DAT_00fd02 | 0x40;
  }
  DAT_00d0cb = 0x7f;
  DAT_00d0cc = 0xae;
  DAT_00d0cd = 0xe3;
  DAT_00d0ce = 0;
  DAT_00d0cf = 3;
  DAT_00d0ca = 5;
  return;
}


/* ---- disassembly ----
0ae094  calls 0x0b908a
0ae098  jnb 0xfd02.0x1,0x0ae09e
0ae09c  bset 0xfd02.0x6
0ae09e  LAB_0ae09e: movb RL1,#0x7f
0ae0a2  movb 0xd0cb,RL1
0ae0a6  movb RL2,#0xae
0ae0aa  movb 0xd0cc,RL2
0ae0ae  movb RL3,#0xe3
0ae0b2  movb 0xd0cd,RL3
0ae0b6  movb 0xd0ce,0xff1c
0ae0ba  movb RL4,#0x3
0ae0bc  movb 0xd0cf,RL4
0ae0c0  movb RL5,#0x5
0ae0c2  movb 0xd0ca,RL5
0ae0c6  rets
*/
