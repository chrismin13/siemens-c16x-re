// obd_boot_init_group @ 0b031c  (22 bytes)

/* Boot init wrapper: calls obd_simcond_reset_all, 0addec, 0b0bfc, 0b1586, 0b158a */

void obd_boot_init_group(void)

{
  obd_simcond_reset_all();
  obd_fault_boot_init();
  obd_mil_boot_stub();
  obd_diag_inh_boot_clr();
  obd_warmup_inh_boot_clr();
  return;
}


/* ---- disassembly ----
0b031c  calls 0x0b182c
0b0320  calls 0x0addec
0b0324  calls 0x0b0bfc
0b0328  calls 0x0b1586
0b032c  calls 0x0b158a
0b0330  rets
*/
