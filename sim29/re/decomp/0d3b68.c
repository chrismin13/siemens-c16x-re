// FUN_0d3b68 @ 0d3b68  (18 bytes)

void FUN_0d3b68(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  
  uVar1 = DAT_00d0d8;
  uVar2 = FUN_098116(0x78e2,uVar1);
  DAT_00e315 = uVar2;
  return;
}


/* ---- disassembly ----
0d3b68  mov r12,#0x78e2
0d3b6c  mov r13,0xd0d8
0d3b70  calls 0x098116
0d3b74  movb 0xe315,RL4
0d3b78  rets
*/
