// sys_vid_init_kl15 @ 0db28a  (10 bytes)

/* KL15-on init (0ddb62): validates VID block (0db294) and decodes vehicle config (0db2d6) */

void sys_vid_init_kl15(void)

{
  sys_vid_checksum_verify();
  sys_vid_config_decode();
  return;
}


/* ---- disassembly ----
0db28a  calls 0x0db294
0db28e  calls 0x0db2d6
0db292  rets
*/
