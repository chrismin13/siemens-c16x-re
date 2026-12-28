// FUN_0b85e4 @ 0b85e4  (78 bytes)

void FUN_0b85e4(void)

{
  char cVar1;
  
  FUN_0b8d96();
  cVar1 = DAT_00cb7e;
  if (cVar1 == '\0') {
    DAT_00cc78 = DAT_001864;
    DAT_00cc74 = DAT_001864;
    DAT_00cc71 = DAT_001864;
    DAT_00cc72 = DAT_001864;
    DAT_00cc73 = DAT_001864;
    DAT_00cc70 = DAT_001864;
  }
  cVar1 = DAT_00cc94;
  if (cVar1 == '\0') {
    DAT_00cd8e = DAT_001863;
    DAT_00cd8a = DAT_001863;
    DAT_00cd87 = DAT_001863;
    DAT_00cd88 = DAT_001863;
    DAT_00cd89 = DAT_001863;
    DAT_00cd86 = DAT_001863;
  }
  return;
}


/* ---- disassembly ----
0b85e4  calls 0x0b8d96
0b85e8  movb RL4,0xcb7e
0b85ec  cmpb RL4,#0x0
0b85ee  jmpr cc_NE,0x0b860c
0b85f0  movb RL5,0x1864
0b85f4  movb 0xcc78,RL5
0b85f8  movb 0xcc74,RL5
0b85fc  movb 0xcc71,RL5
0b8600  movb 0xcc72,RL5
0b8604  movb 0xcc73,RL5
0b8608  movb 0xcc70,RL5
0b860c  LAB_0b860c: movb RL4,0xcc94
0b8610  cmpb RL4,#0x0
0b8612  jmpr cc_NE,0x0b8630
0b8614  movb RL5,0x1863
0b8618  movb 0xcd8e,RL5
0b861c  movb 0xcd8a,RL5
0b8620  movb 0xcd87,RL5
0b8624  movb 0xcd88,RL5
0b8628  movb 0xcd89,RL5
0b862c  movb 0xcd86,RL5
0b8630  LAB_0b8630: rets
*/
