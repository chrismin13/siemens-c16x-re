// diag_ae_cpida1 @ 0b9a3c  (48 bytes)

/* Tester $AE A1: switches on the calibration link over CAN (CCP, 0a8ca8): F449 = 0xAA and CC41 = 10
   (0b9a5a; not 16 as the old text said). CC41 is stored (+0x4C4) and goes down by 1 at each save
   with the ignition off (0df2ca), so the link comes back after the next 9 key cycles and is off
   after that (0ddf76). Needs security level 2 (F433.2) or a blank boot byte 0x03D00, otherwise NRC
   31. Any engine state */

void diag_ae_cpida1(void)

{
  if ((DAT_003d00 != -1) && ((v_diag_sec_state & 4) == 0)) {
    v_diag_nrc = 0x31;
    return;
  }
  DAT_00f449 = 0xaa;
  DAT_00cc41 = 10;
  return;
}


/* ---- disassembly ----
0b9a3c  extp 0x0, #0x1
0b9a40  movb RL1,0x3d00
0b9a44  cmpb RL1,#0xff
0b9a48  jmpr cc_EQ,0x0b9a52
0b9a4a  movb RL2,0xf433
0b9a4e  jnb r2.0x2,0x0b9a62
0b9a52  LAB_0b9a52: movb RL1,#0xaa
0b9a56  movb 0xf449,RL1
0b9a5a  movb RL2,#0xa
0b9a5c  movb 0xcc41,RL2
0b9a60  rets
0b9a62  LAB_0b9a62: movb RL1,#0x31
0b9a66  movb 0xf435,RL1
0b9a6a  rets
*/
