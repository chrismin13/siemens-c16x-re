// FUN_0c39dc @ 0c39dc  (44 bytes)

void FUN_0c39dc(short param_1)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdb6;
  if ((uVar1 & 0x20) == 0) {
    *(undefined2 *)(uint3)(param_1 + 0x46) = 0;
  }
  *(undefined2 *)(uint3)(param_1 + 0x48) = 0;
  *(undefined2 *)(uint3)(param_1 + 0x4a) = 0;
  *(undefined2 *)(uint3)(param_1 + 0x36) = 0;
  *(undefined2 *)(uint3)(param_1 + 0x3a) = 0;
  *(undefined1 *)(uint3)(param_1 + 0x3e) = 0;
  uVar1 = DAT_00fdae;
  DAT_00fdae = uVar1 & 0xfeff;
  *(undefined1 *)(uint3)(param_1 + 0x5a) = 0;
  uVar1 = DAT_00fdb6;
  DAT_00fdb6 = uVar1 & 0xfbff;
  return;
}


/* ---- disassembly ----
0c39dc  jb 0xfdb6.0x5,0x0c39e6
0c39e0  mov r4,#0x0
0c39e2  mov [r12+#0x46],r4
0c39e6  LAB_0c39e6: mov r4,#0x0
0c39e8  mov [r12+#0x48],r4
0c39ec  mov [r12+#0x4a],r4
0c39f0  mov [r12+#0x36],r4
0c39f4  mov [r12+#0x3a],r4
0c39f8  movb RL4,#0x0
0c39fa  movb [r12+#0x3e],RL4
0c39fe  bclr 0xfdae.0x8
0c3a00  movb [r12+#0x5a],RL4
0c3a04  bclr 0xfdb6.0xa
0c3a06  ret
*/
