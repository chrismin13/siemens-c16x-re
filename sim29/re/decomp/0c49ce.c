// FUN_0c49ce @ 0c49ce  (98 bytes)

void FUN_0c49ce(void)

{
  char cVar1;
  
  cVar1 = DAT_00e244;
  if (cVar1 == '\0') {
    FUN_0c4f3e();
  }
  FUN_0c64c6();
  cVar1 = DAT_00e244;
  if (cVar1 == '\0') {
    FUN_0dbecc();
    FUN_0dbb3e();
  }
  cVar1 = DAT_00e245;
  if (cVar1 == '\0') {
    FUN_0c751a();
    FUN_0ce87c();
    FUN_0ceff6();
  }
  cVar1 = DAT_00e244;
  if (cVar1 == '\0') {
    FUN_0c4e74();
  }
  FUN_0c5d5c();
  cVar1 = DAT_00e245;
  if (cVar1 == '\0') {
    FUN_0c573c();
  }
  cVar1 = DAT_00e243;
  if (cVar1 == '\0') {
    FUN_0b2602();
    FUN_0c5590();
  }
  return;
}


/* ---- disassembly ----
0c49ce  movb RL4,0xe244
0c49d2  cmpb RL4,#0x0
0c49d4  jmpr cc_NE,0x0c49da
0c49d6  calls 0x0c4f3e
0c49da  LAB_0c49da: calls 0x0c64c6
0c49de  movb RL4,0xe244
0c49e2  cmpb RL4,#0x0
0c49e4  jmpr cc_NE,0x0c49ee
0c49e6  calls 0x0dbecc
0c49ea  calls 0x0dbb3e
0c49ee  LAB_0c49ee: movb RL4,0xe245
0c49f2  cmpb RL4,#0x0
0c49f4  jmpr cc_NE,0x0c4a02
0c49f6  calls 0x0c751a
0c49fa  calls 0x0ce87c
0c49fe  calls 0x0ceff6
0c4a02  LAB_0c4a02: movb RL4,0xe244
0c4a06  cmpb RL4,#0x0
0c4a08  jmpr cc_NE,0x0c4a0e
0c4a0a  calls 0x0c4e74
0c4a0e  LAB_0c4a0e: calls 0x0c5d5c
0c4a12  movb RL4,0xe245
0c4a16  cmpb RL4,#0x0
0c4a18  jmpr cc_NE,0x0c4a1e
0c4a1a  calls 0x0c573c
0c4a1e  LAB_0c4a1e: movb RL4,0xe243
0c4a22  cmpb RL4,#0x0
0c4a24  jmpr cc_NE,0x0c4a2e
0c4a26  calls 0x0b2602
0c4a2a  calls 0x0c5590
0c4a2e  LAB_0c4a2e: rets
*/
