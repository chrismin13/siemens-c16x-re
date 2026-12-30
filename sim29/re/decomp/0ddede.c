// sys_nvm_dtc_clear_wrap @ 0ddede  (6 bytes)

/* thin wrapper (via 0cd912) calling sys_nvm_dtc_clear_hook (0ddec8) */

void sys_nvm_dtc_clear_wrap(void)

{
  sys_nvm_dtc_clear_hook();
  return;
}


/* ---- disassembly ----
0ddede  calls 0x0ddec8
0ddee2  rets
*/
