// kwp_boot_init @ 0a2a0e  (8 bytes)

/* Boot init (0dd90c) for KWP2000 diagnostic stack: calls kwp_state_reset(0) (0a2bd0) */

void kwp_boot_init(void)

{
  kwp_state_reset(0);
  return;
}


/* ---- disassembly ----
0a2a0e  mov r12,#0x0
0a2a10  calls 0x0a2bd0
0a2a14  rets
*/
