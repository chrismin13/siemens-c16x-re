// sys_vid_init_boot @ 0db280  (10 bytes)

/* boot init (0dd90c): validates VID block (0db294) and decodes vehicle config (0db2d6) */

void sys_vid_init_boot(void)

{
  sys_vid_checksum_verify();
  sys_vid_config_decode();
  return;
}


/* ---- disassembly ----
0db280  calls 0x0db294
0db284  calls 0x0db2d6
0db288  rets
*/
