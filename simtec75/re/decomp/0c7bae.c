// sys_wdm_reset_diag_cb @ 0c7bae  (56 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* 10 ms timer slot 20 callback (0x92E2C): sets ROM/WDM fault source bit 6 (_v_rom_fault_src) if
   reset counters v_rstcnt_mon >= 2 or 0xCF10 >= 2, calls obd_fault_report_rom */

void sys_wdm_reset_diag_cb(void)

{
  if (((v_rstcnt_a == '\0') || (v_rstcnt_mon < 2)) && ((DAT_00cf0f == '\0' || (DAT_00cf10 < 2)))) {
    _v_rom_fault_src = _v_rom_fault_src & 0xffbf;
  }
  else {
    _v_rom_fault_src = _v_rom_fault_src | 0x40;
  }
  obd_fault_report_rom();
  DAT_00fda6 = DAT_00fda6 & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
  return;
}


/* ---- disassembly ----
0c7bae  movb RL1,0xe7e1
0c7bb2  jmpr cc_EQ,0x0c7bbc
0c7bb4  movb RL2,0xe7e2
0c7bb8  cmpb RL2,#0x1
0c7bba  jmpr cc_UGT,0x0c7bca
0c7bbc  LAB_0c7bbc: movb RL1,0xcf0f
0c7bc0  jmpr cc_EQ,0x0c7bd4
0c7bc2  movb RL2,0xcf10
0c7bc6  cmpb RL2,#0x1
0c7bc8  jmpr cc_ULE,0x0c7bd4
0c7bca  LAB_0c7bca: mov r12,#0x40
0c7bce  or 0xe750,r12
0c7bd2  jmpr cc_UC,0x0c7bdc
0c7bd4  LAB_0c7bd4: mov r12,#0xffbf
0c7bd8  and 0xe750,r12
0c7bdc  LAB_0c7bdc: calls 0x0b7248
0c7be0  bmov 0xfda6.0x8,0xfd9c.0x1
0c7be4  rets
*/
