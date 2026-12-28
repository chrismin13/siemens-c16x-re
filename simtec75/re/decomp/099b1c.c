// sys_wdm_spi_err_check @ 099b1c  (24 bytes)

/* At start: is the check byte of 0xE7E4 (SPI error bits of the monitoring chip) right (0xE7E5 =
   0xE7E4 - 0x93)? If not, 099b5c clears all three pairs */

void sys_wdm_spi_err_check(void)

{
  sys_pair8_check(0xe7e4,0xe7e5);
  if ((PSW & 0x40) == 0) {
    PSW = PSW & 0xffbf;
    return;
  }
  PSW = PSW | 0x40;
  return;
}


/* ---- disassembly ----
099b1c  mov r12,#0xe7e4
099b20  mov r13,#0xe7e5
099b24  calls 0x099a76
099b28  jnb 0xff10.0x6,0x099b30
099b2c  bset 0xff10.0x6
099b2e  rets
099b30  LAB_099b30: bclr 0xff10.0x6
099b32  rets
*/
