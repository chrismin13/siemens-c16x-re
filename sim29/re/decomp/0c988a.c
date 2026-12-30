// air_port_temp_boot_wrap @ 0c988a  (6 bytes)

/* Boot hook (0dd90c) calling air_port_temp_init (0c9a80) */

void air_port_temp_boot_wrap(void)

{
  air_port_temp_init();
  return;
}


/* ---- disassembly ----
0c988a  calla cc_UC,0x0c9a80
0c988e  rets
*/
