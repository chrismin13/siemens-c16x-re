// can2_init @ 09b75c  (14 bytes)

/* Boot, from sys_main 0979e0: prepares CAN2 (controller at 0xEE00, the chassis bus with ABS/ESP and
   the calibration tool): object pointers, message states, network manager (09b75c). The bus itself
   starts later with can2_nm_cmd(0) */

void can2_init(void)

{
  can2_msgstate_clear();
  can2_msgtab_init();
  can2_nm_init();
  return;
}


/* ---- disassembly ----
09b75c  calls 0x09bf4e
09b760  calls 0x09bf00
09b764  calls 0x09bf70
09b768  rets
*/
