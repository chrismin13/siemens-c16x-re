// FUN_0bd39c @ 0bd39c  (34 bytes)

void FUN_0bd39c(void)

{
  char cVar1;
  
  cVar1 = DAT_00cb7e;
  if (cVar1 == '\0') {
    DAT_00cc6e = DAT_001864;
  }
  cVar1 = DAT_00cc94;
  if (cVar1 == '\0') {
    DAT_00cd84 = DAT_001863;
  }
  return;
}


/* ---- disassembly ----
0bd39c  movb RL4,0xcb7e
0bd3a0  cmpb RL4,#0x0
0bd3a2  jmpr cc_NE,0x0bd3ac
0bd3a4  movb RL5,0x1864
0bd3a8  movb 0xcc6e,RL5
0bd3ac  LAB_0bd3ac: movb RL4,0xcc94
0bd3b0  cmpb RL4,#0x0
0bd3b2  jmpr cc_NE,0x0bd3bc
0bd3b4  movb RL5,0x1863
0bd3b8  movb 0xcd84,RL5
0bd3bc  LAB_0bd3bc: rets
*/
