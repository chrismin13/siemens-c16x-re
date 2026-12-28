// FUN_0b8e24 @ 0b8e24  (24 bytes)

void FUN_0b8e24(void)

{
  short sVar1;
  
  sVar1 = DAT_00cdac;
  *(undefined1 *)(uint3)(sVar1 + 0xb9) = 1;
  *(undefined1 *)(uint3)(sVar1 + 0xb8) = 1;
  *(undefined2 *)(uint3)(sVar1 + 0xae) = 0xffff;
  return;
}


/* ---- disassembly ----
0b8e24  mov r12,0xcdac
0b8e28  movb RL4,#0x1
0b8e2a  movb [r12+#0xb9],RL4
0b8e2e  movb [r12+#0xb8],RL4
0b8e32  mov r4,#0xffff
0b8e36  mov [r12+#0xae],r4
0b8e3a  rets
*/
