// sys_wdm_ssc_recover @ 099ae6  (54 bytes)

/* Restarts the serial link to the monitoring chip after a frame went missing: link off, interrupt
   levels set again, chip select off (latch 0xA000 bit 6), missing-frame counter 0xCF15 cleared,
   request moved from 0xFD94.9 to .13. Called by 099b88 */

void sys_wdm_ssc_recover(void)

{
  SSCCON = SSCCON & 0x7fff;
  __atomic(3);
  SSCRIC = 0x69;
  SSCTIC = 0x2a;
  T6IC = 0x6a;
  v_ext_latch = v_ext_latch | 0x40;
  __atomic(3);
  DAT_00a000 = v_ext_latch;
  v_spi_dev_mask = 0x4000;
  DAT_00cf15 = 0;
  DAT_00fd92 = DAT_00fd92 & 0xefff;
  v_mon_status = v_mon_status & 0xfdff | 0x2000;
  return;
}


/* ---- disassembly ----
099ae6  bclr 0xffb2.0xf
099ae8  atomic #0x3
099aea  mov 0xff74,#0x69
099aee  mov 0xff72,#0x2a
099af2  extr #0x1
099af4  mov 0xff68,#0x6a
099af8  bset 0xfd06.0x6
099afa  atomic #0x3
099afc  mov r12,0xfd06
099b00  extp 0x2, #0x1
099b04  mov 0x2000,r12
099b08  mov r12,#0x4000
099b0c  mov 0xf90a,r12
099b10  bclr 0xfd94.0x9
099b12  movb 0xcf15,0xff1c
099b16  bclr 0xfd92.0xc
099b18  bset 0xfd94.0xd
099b1a  rets
*/
