// diag_ae_cpid33 @ 0b975a  (12 bytes)

/* Tester $AE 33: sets the idle speed to value x 16 rpm (up to 0x5D = 1488), idle only, the same as
   CPID 30 (0b963c) but without the 5 s tester timeout (FD02.10 and F604 cleared). It therefore
   stays until the engine leaves idle, the tester gives it back or all tests are stopped. Stores
   nothing */

void diag_ae_cpid33(void)

{
  DAT_00fd02 = DAT_00fd02 & 0xfbff;
  DAT_00f604 = 0;
  diag_ae_idle_rpm();
  return;
}


/* ---- disassembly ----
0b975a  bclr 0xfd02.0xa
0b975c  mov 0xf604,0xff1c
0b9760  calls 0x0b963c
0b9764  rets
*/
