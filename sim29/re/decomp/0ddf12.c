// sys_nvm_post_restore_hook @ 0ddf12  (6 bytes)

/* NVM hook (via 0cd912): thin wrapper calling 0d5198 */

void sys_nvm_post_restore_hook(void)

{
  thr_adapt_warmram_ok();
  return;
}


/* ---- disassembly ----
0ddf12  calls 0x0d5198
0ddf16  rets
*/
