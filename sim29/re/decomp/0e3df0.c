// FUN_0e3df0 @ 0e3df0  (48 bytes)

void FUN_0e3df0(undefined1 param_1)

{
  DAT_00e6ea = 0x22;
  DAT_00e6ec = param_1;
  FUN_0e3cb4((short)&DAT_00e6ea);
  DAT_00e6de = 0x22;
  DAT_00e6e0 = param_1;
  FUN_0e3c48((short)&DAT_00e6de);
  return;
}


/* ---- disassembly ----
0e3df0  mov [-r0],r6
0e3df2  mov r6,r12
0e3df4  movb RL4,#0x22
0e3df8  movb 0xe6ea,RL4
0e3dfc  movb 0xe6ec,RL6
0e3e00  mov r12,#0xe6ea
0e3e04  calls 0x0e3cb4
0e3e08  movb RL4,#0x22
0e3e0c  movb 0xe6de,RL4
0e3e10  movb 0xe6e0,RL6
0e3e14  mov r12,#0xe6de
0e3e18  calls 0x0e3c48
0e3e1c  mov r6,[r0+]
0e3e1e  rets
*/
