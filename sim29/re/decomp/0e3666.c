// FUN_0e3666 @ 0e3666  (18 bytes)

void FUN_0e3666(short param_1)

{
  ushort uVar1;
  
  uVar1 = C2CSR;
  C2CSR = uVar1 | 1;
  *(undefined1 *)(uint3)(param_1 + 2) = 0;
  return;
}


/* ---- disassembly ----
0e3666  mov r13,#0xee00
0e366a  mov r4,[r13]
0e366c  or r4,#0x1
0e366e  mov [r13],r4
0e3670  movb RL4,#0x0
0e3672  movb [r12+#0x2],RL4
0e3676  rets
*/
