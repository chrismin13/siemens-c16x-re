// FUN_0d28f4 @ 0d28f4  (30 bytes)

void FUN_0d28f4(void)

{
  FUN_0d25b8();
  FUN_09e576();
  if (DAT_002230 == '\0') {
    FUN_09ef48();
  }
  FUN_0d3d4e();
  FUN_0b3336();
  return;
}


/* ---- disassembly ----
0d28f4  calls 0x0d25b8
0d28f8  calls 0x09e576
0d28fc  movb RL4,0x2230
0d2900  cmpb RL4,#0x0
0d2902  jmpr cc_NE,0x0d2908
0d2904  calls 0x09ef48
0d2908  LAB_0d2908: calls 0x0d3d4e
0d290c  calls 0x0b3336
0d2910  rets
*/
