// FUN_0e3f42 @ 0e3f42  (26 bytes)

void FUN_0e3f42(void)

{
  DAT_00e6e6 = 0x30;
  DAT_00e6e8 = 0x8c;
  FUN_0e3cb4((short)&DAT_00e6e6);
  return;
}


/* ---- disassembly ----
0e3f42  movb RL4,#0x30
0e3f46  movb 0xe6e6,RL4
0e3f4a  movb RL5,#0x8c
0e3f4e  movb 0xe6e8,RL5
0e3f52  mov r12,#0xe6e6
0e3f56  calls 0x0e3cb4
0e3f5a  rets
*/
