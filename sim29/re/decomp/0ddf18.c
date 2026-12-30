// sys_app_boot_init @ 0ddf18  (22 bytes)

/* boot hook (via sys_main 0e9882): runs NVM/warm-RAM restore (0cd912), 0ab7b8, 0a7a1c, 099b12, then
   master boot init sys_boot_init_all (0dd90c) */

void sys_app_boot_init(void)

{
  nvm_boot_restore_mgr();
  nvm_boot_load_diag();
  cool_fan_nvm_boot_load();
  nvm_vid_overlay_check();
  sys_boot_init_all();
  return;
}


/* ---- disassembly ----
0ddf18  calls 0x0cd912
0ddf1c  calls 0x0ab7b8
0ddf20  calls 0x0a7a1c
0ddf24  calls 0x099b12
0ddf28  calls 0x0dd90c
0ddf2c  rets
*/
