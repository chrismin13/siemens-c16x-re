// thr_tps_warmram_verify @ 0d7156  (18 bytes)

/* Warm-RAM check hook (0cdb20): verifies triple-protected TPS counter 0xE7C6..0xE7C8 via 09acbc */

void thr_tps_warmram_verify(void)

{
  sys_triple8_check(0xe7c6,0xe7c7,0xe7c8);
  return;
}


/* ---- disassembly ----
0d7156  mov r12,#0xe7c6
0d715a  mov r13,#0xe7c7
0d715e  mov r14,#0xe7c8
0d7162  calls 0x09acbc
0d7166  rets
*/
