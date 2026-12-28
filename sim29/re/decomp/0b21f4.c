// FUN_0b21f4 @ 0b21f4  (22 bytes)

void FUN_0b21f4(void)

{
  char cVar1;
  
  cVar1 = DAT_00c3e8;
  if (cVar1 != -1) {
    DAT_00c3e8 = cVar1 + '\x01';
  }
  FUN_0b15a0();
  return;
}


/* ---- disassembly ----
0b21f4  movb RL4,0xc3e8
0b21f8  cmpb RL4,#0xff
0b21fc  jmpr cc_NC,0x0b2204
0b21fe  addb RL4,#0x1
0b2200  movb 0xc3e8,RL4
0b2204  LAB_0b2204: calls 0x0b15a0
0b2208  rets
*/
