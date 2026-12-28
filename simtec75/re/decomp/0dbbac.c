// obd_spi_chip_diag @ 0dbbac  (90 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CORRECTS obd_rom_ram_diag: checks the SPI links to the knock chip (FD94.14) and the two output
   driver chips (0xCDC8, 0xCDFD), not RAM or ROM. Score 0xCC18; at 10 it sets 0xE750 bit 11 and
   reports P0601 (0b7248) */

void obd_spi_chip_diag(void)

{
  if ((((v_mon_status & 0x4000) == 0) && (DAT_00cdfd == '\0')) && (DAT_00cdc8 == '\0')) {
    if (v_rom_err_cnt == 0) {
      _v_rom_fault_src = _v_rom_fault_src & 0xf7ff;
    }
    else {
      v_rom_err_cnt = v_rom_err_cnt - 1;
    }
  }
  else if (v_rom_err_cnt < 10) {
    v_rom_err_cnt = v_rom_err_cnt + 2;
  }
  else {
    v_mon_status = v_mon_status & 0xbfff;
    DAT_00cdc8 = '\0';
    DAT_00cdfd = '\0';
    _v_rom_fault_src = _v_rom_fault_src | 0x800;
  }
  obd_fault_report_rom();
  DAT_00fda6 = DAT_00fda6 & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
  return;
}


/* ---- disassembly ----
0dbbac  jb 0xfd94.0xe,0x0dbbc0
0dbbb0  movb RL1,0xcdfd
0dbbb4  cmpb RL1,#0x0
0dbbb6  jmpr cc_NE,0x0dbbc0
0dbbb8  movb RL1,0xcdc8
0dbbbc  cmpb RL1,#0x0
0dbbbe  jmpr cc_EQ,0x0dbbe8
0dbbc0  LAB_0dbbc0: movb RL1,0xcc18
0dbbc4  cmpb RL1,#0xa
0dbbc8  jmpr cc_C,0x0dbbde
0dbbca  bclr 0xfd94.0xe
0dbbcc  movb 0xcdc8,0xff1c
0dbbd0  movb 0xcdfd,0xff1c
0dbbd4  mov r12,#0x800
0dbbd8  or 0xe750,r12
0dbbdc  jmpr cc_UC,0x0dbbfc
0dbbde  LAB_0dbbde: subb 0xcc18,0xff1e
0dbbe2  subb 0xcc18,0xff1e
0dbbe6  jmpr cc_UC,0x0dbbfc
0dbbe8  LAB_0dbbe8: movb RL1,0xcc18
0dbbec  jmpr cc_EQ,0x0dbbf4
0dbbee  addb 0xcc18,0xff1e
0dbbf2  jmpr cc_UC,0x0dbbfc
0dbbf4  LAB_0dbbf4: mov r12,#0xf7ff
0dbbf8  and 0xe750,r12
0dbbfc  LAB_0dbbfc: calls 0x0b7248
0dbc00  bmov 0xfda6.0x8,0xfd9c.0x1
0dbc04  rets
*/
