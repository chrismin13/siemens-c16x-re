// sens_ect_warmram_verify @ 0d392a  (14 bytes)

/* Warm-RAM check hook (0cdb20): verifies complement-paired modelled ECT bytes 0xE7C4/0xE7C5 via
   09acd8 */

void sens_ect_warmram_verify(void)

{
  sys_pair8_check(0xe7c4,0xe7c5);
  return;
}


/* ---- disassembly ----
0d392a  mov r12,#0xe7c4
0d392e  mov r13,#0xe7c5
0d3932  calls 0x09acd8
0d3936  rets
*/
