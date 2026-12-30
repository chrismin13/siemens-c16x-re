// air_model_stall_init_wrap @ 0c7c32  (6 bytes)

/* Stall hook (0ddcb2) calling air_model_init (0c7dd4) */

void air_model_stall_init_wrap(void)

{
  air_model_init();
  return;
}


/* ---- disassembly ----
0c7c32  calla cc_UC,0x0c7dd4
0c7c36  rets
*/
