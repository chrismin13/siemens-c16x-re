// air_model_boot_init_wrap @ 0c7c38  (6 bytes)

/* Boot hook (0dd90c) calling air_model_init (0c7dd4) */

void air_model_boot_init_wrap(void)

{
  air_model_init();
  return;
}


/* ---- disassembly ----
0c7c38  calla cc_UC,0x0c7dd4
0c7c3c  rets
*/
