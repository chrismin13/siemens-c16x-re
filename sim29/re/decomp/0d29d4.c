// FUN_0d29d4 @ 0d29d4  (106 bytes)

void FUN_0d29d4(void)

{
  char cVar1;
  
  FUN_0b6fda();
  FUN_0d8d36();
  FUN_0cd7e6();
  FUN_0ac98a();
  FUN_0aca88();
  FUN_0b03d2();
  FUN_0cc4fc();
  FUN_0cc570();
  FUN_0b1394();
  FUN_0a7b84();
  FUN_0cef58();
  FUN_0d81a6();
  FUN_09c026();
  FUN_0d1e7e();
  FUN_09f37e();
  cVar1 = DAT_00d7f6;
  if ((cVar1 != '\0') || (cVar1 = DAT_00d7f7, cVar1 != '\0')) {
    FUN_0b6248();
  }
  FUN_09f63e();
  FUN_0a4d32();
  FUN_0a4dec();
  FUN_09d750();
  FUN_0dc6fa();
  FUN_0c682c();
  return;
}


/* ---- disassembly ----
0d29d4  calls 0x0b6fda
0d29d8  calls 0x0d8d36
0d29dc  calls 0x0cd7e6
0d29e0  calls 0x0ac98a
0d29e4  calls 0x0aca88
0d29e8  calls 0x0b03d2
0d29ec  calls 0x0cc4fc
0d29f0  calls 0x0cc570
0d29f4  calls 0x0b1394
0d29f8  calls 0x0a7b84
0d29fc  calls 0x0cef58
0d2a00  calls 0x0d81a6
0d2a04  calls 0x09c026
0d2a08  calls 0x0d1e7e
0d2a0c  calls 0x09f37e
0d2a10  movb RL4,0xd7f6
0d2a14  cmpb RL4,#0x0
0d2a16  jmpr cc_NE,0x0d2a20
0d2a18  movb RL5,0xd7f7
0d2a1c  cmpb RL5,#0x0
0d2a1e  jmpr cc_EQ,0x0d2a24
0d2a20  LAB_0d2a20: calls 0x0b6248
0d2a24  LAB_0d2a24: calls 0x09f63e
0d2a28  calls 0x0a4d32
0d2a2c  calls 0x0a4dec
0d2a30  calls 0x09d750
0d2a34  calls 0x0dc6fa
0d2a38  calls 0x0c682c
0d2a3c  rets
*/
