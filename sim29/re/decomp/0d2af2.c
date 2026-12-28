// FUN_0d2af2 @ 0d2af2  (50 bytes)

void FUN_0d2af2(void)

{
  char cVar1;
  
  FUN_0b396a();
  FUN_0b039e();
  FUN_0b1354();
  FUN_0cff58();
  FUN_0ce662();
  FUN_0cf764();
  FUN_0d33b4();
  cVar1 = DAT_00d7f8;
  if (cVar1 != '\0') {
    FUN_0b649c();
  }
  FUN_09d7d0();
  FUN_0dc746();
  return;
}


/* ---- disassembly ----
0d2af2  calls 0x0b396a
0d2af6  calls 0x0b039e
0d2afa  calls 0x0b1354
0d2afe  calls 0x0cff58
0d2b02  calls 0x0ce662
0d2b06  calls 0x0cf764
0d2b0a  calls 0x0d33b4
0d2b0e  movb RL4,0xd7f8
0d2b12  cmpb RL4,#0x0
0d2b14  jmpr cc_EQ,0x0d2b1a
0d2b16  calls 0x0b649c
0d2b1a  LAB_0d2b1a: calls 0x09d7d0
0d2b1e  calls 0x0dc746
0d2b22  rets
*/
