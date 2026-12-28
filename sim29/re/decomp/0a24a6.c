// FUN_0a24a6 @ 0a24a6  (14 bytes)

void FUN_0a24a6(void)

{
  char cVar1;
  
  cVar1 = DAT_00e075;
  if (cVar1 != '\0') {
    FUN_0a8a7e();
  }
  return;
}


/* ---- disassembly ----
0a24a6  movb RL4,0xe075
0a24aa  cmpb RL4,#0x0
0a24ac  jmpr cc_EQ,0x0a24b2
0a24ae  calls 0x0a8a7e
0a24b2  LAB_0a24b2: rets
*/
