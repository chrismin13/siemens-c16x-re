// FUN_0d4d2e @ 0d4d2e  (22 bytes)

void FUN_0d4d2e(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  
  uVar2 = DAT_00e2d4;
  uVar1 = DAT_00e30e;
  uVar2 = FUN_0978a6(0x794a,uVar2,uVar1);
  DAT_00e326 = uVar2;
  return;
}


/* ---- disassembly ----
0d4d2e  mov r12,#0x794a
0d4d32  movbz r13,0xe2d4
0d4d36  movbz r14,0xe30e
0d4d3a  calls 0x0978a6
0d4d3e  movb 0xe326,RL4
0d4d42  rets
*/
