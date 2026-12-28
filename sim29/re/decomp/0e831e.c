// FUN_0e831e @ 0e831e  (16 bytes)

void FUN_0e831e(void)

{
  undefined1 uVar1;
  
  uVar1 = DAT_00e3be;
  uVar1 = FUN_099064(uVar1,1);
  DAT_00e3be = uVar1;
  return;
}


/* ---- disassembly ----
0e831e  movbz r12,0xe3be
0e8322  mov r13,#0x1
0e8324  calls 0x099064
0e8328  movb 0xe3be,RL4
0e832c  rets
*/
