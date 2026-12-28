// FUN_0b33ee @ 0b33ee  (22 bytes)

void FUN_0b33ee(void)

{
  undefined1 uVar1;
  char cVar2;
  
  uVar1 = DAT_00e30e;
  cVar2 = FUN_0979ca(0x6d14,uVar1);
  DAT_00e15f = cVar2 + -0x80;
  return;
}


/* ---- disassembly ----
0b33ee  mov r12,#0x6d14
0b33f2  movbz r13,0xe30e
0b33f6  calls 0x0979ca
0b33fa  subb RL4,#0x80
0b33fe  movb 0xe15f,RL4
0b3402  rets
*/
