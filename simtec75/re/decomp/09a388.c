// sys_wdm_ssc_start @ 09a388  (30 bytes)

/* Lays the finished 9 bytes ready for the monitoring chip: clears the error flag FDEA.6, sets the
   lengths 0xCDD7/0xCDD8 = 9 and the time limit, marks the job (FDEA.14) and starts the software
   interrupt CC20 (0a1722), which hands out the SPI */

void sys_wdm_ssc_start(void)

{
  DAT_00cdd7 = 9;
  DAT_00cdd8 = 9;
  DAT_00f930 = 0x2f;
  v_spi_req = v_spi_req & 0xffbf | 0x4000;
  T6IC = T6IC & 0xff7f | 0x80;
  return;
}


/* ---- disassembly ----
09a388  bclr 0xfdea.0x6
09a38a  movb RL1,#0x9
09a38c  movb 0xcdd7,RL1
09a390  movb 0xcdd8,RL1
09a394  mov r12,#0x2f
09a398  mov 0xf930,r12
09a39c  bset 0xfdea.0xe
09a39e  extr #0x1
09a3a0  bfldl 0xff68,#0x80,#0x80
09a3a4  rets
*/
