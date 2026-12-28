// io_spi_init @ 096494  (32 bytes)

/* Prepares the SPI bus manager: F90A = 0xF000 (which requests in FDEA may be served), F90C =
   0x0FFF, receive interrupt SSCRIC = 0x69, error interrupt SSCEIC = 0x68 and the software-triggered
   interrupt CC20IC = 0x6A (0964ac; not T6IC as the old text said). Called from 09796c */

void io_spi_init(void)

{
  DAT_00f90c = 0xfff;
  v_spi_dev_mask = 0xf000;
  SSCRIC = 0x69;
  SSCEIC = 0x68;
  T6IC = 0x6a;
  return;
}


/* ---- disassembly ----
096494  mov r12,#0xfff
096498  mov 0xf90c,r12
09649c  mov r13,#0xf000
0964a0  mov 0xf90a,r13
0964a4  mov 0xff74,#0x69
0964a8  mov 0xff76,#0x68
0964ac  extr #0x1
0964ae  mov 0xff68,#0x6a
0964b2  rets
*/
