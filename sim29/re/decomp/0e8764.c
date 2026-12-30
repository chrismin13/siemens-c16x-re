// io_spi_init @ 0e8764  (30 bytes)

/* Init SSC SPI controller: SSCTIC=0x2A, SSCRIC=0x69, SSCEIC=0x68, SSCCON=0x4610, drives SCLK P3.13
   & MTSR P3.9 high push-pull, clears bus-busy 0xFD98.11 (S75 096494) */

void io_spi_init(void)

{
  ushort uVar1;
  
  SSCTIC = 0x2a;
  SSCRIC = 0x69;
  SSCEIC = 0x68;
  SSCCON = 0x4610;
  uVar1 = P3;
  P3 = uVar1 | 0x2000;
  uVar1 = DP3;
  DP3 = uVar1 | 0x2000;
  uVar1 = P3;
  P3 = uVar1 | 0x200;
  uVar1 = DP3;
  DP3 = uVar1 | 0x200;
  uVar1 = DAT_00fd98;
  DAT_00fd98 = uVar1 & 0xf7ff;
  return;
}


/* ---- disassembly ----
0e8764  mov 0xff72,#0x2a
0e8768  mov 0xff74,#0x69
0e876c  mov 0xff76,#0x68
0e8770  mov 0xffb2,#0x4610
0e8774  bset 0xffc4.0xd
0e8776  bset 0xffc6.0xd
0e8778  nop
0e877a  bset 0xffc4.0x9
0e877c  bset 0xffc6.0x9
0e877e  bclr 0xfd98.0xb
0e8780  rets
*/
