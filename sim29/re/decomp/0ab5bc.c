// odo_triple_check @ 0ab5bc  (18 bytes)

/* Called from 0cdb20: validates/repairs triplicated rolling distance bytes 0xE7A6/E7A7/E7A8 via
   09acbc */

void odo_triple_check(void)

{
  sys_triple8_check(0xe7a6,0xe7a7,0xe7a8);
  return;
}


/* ---- disassembly ----
0ab5bc  mov r12,#0xe7a6
0ab5c0  mov r13,#0xe7a7
0ab5c4  mov r14,#0xe7a8
0ab5c8  calls 0x09acbc
0ab5cc  rets
*/
