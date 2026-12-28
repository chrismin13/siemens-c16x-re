// FUN_0bb58e @ 0bb58e  (16 bytes)

void FUN_0bb58e(void)

{
  short sVar1;
  
  sVar1 = DAT_00cdac;
  *(undefined1 *)(uint3)(sVar1 + 0xa6) = 0;
  *(undefined1 *)(uint3)(sVar1 + 0xa5) = 0;
  return;
}


/* ---- disassembly ----
0bb58e  mov r12,0xcdac
0bb592  movb RL4,#0x0
0bb594  movb [r12+#0xa6],RL4
0bb598  movb [r12+#0xa5],RL4
0bb59c  rets
*/
