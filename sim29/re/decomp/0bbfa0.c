// FUN_0bbfa0 @ 0bbfa0  (50 bytes)

void FUN_0bbfa0(void)

{
  undefined1 uVar1;
  
  uVar1 = DAT_00e2d4;
  FUN_0973ea(0x16a7,0x3d,uVar1);
  uVar1 = FUN_0975ec(0x3cae,0x3e);
  DAT_00e1a5 = uVar1;
  uVar1 = FUN_0975ec(0x3c4c,0x3e);
  DAT_00e1a6 = uVar1;
  return;
}


/* ---- disassembly ----
0bbfa0  mov r12,#0x16a7
0bbfa4  mov r13,#0x3d
0bbfa8  movbz r14,0xe2d4
0bbfac  calls 0x0973ea
0bbfb0  mov r12,#0x3cae
0bbfb4  mov r13,#0x3e
0bbfb8  calls 0x0975ec
0bbfbc  movb 0xe1a5,RL4
0bbfc0  mov r12,#0x3c4c
0bbfc4  mov r13,#0x3e
0bbfc8  calls 0x0975ec
0bbfcc  movb 0xe1a6,RL4
0bbfd0  rets
*/
