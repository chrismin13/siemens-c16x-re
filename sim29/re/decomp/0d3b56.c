// FUN_0d3b56 @ 0d3b56  (18 bytes)

void FUN_0d3b56(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  
  uVar1 = DAT_00d0d8;
  uVar2 = FUN_098116(0x78e2,uVar1);
  DAT_00e315 = uVar2;
  return;
}


/* ---- disassembly ----
0d3b56  mov r12,#0x78e2
0d3b5a  mov r13,0xd0d8
0d3b5e  calls 0x098116
0d3b62  movb 0xe315,RL4
0d3b66  rets
*/
