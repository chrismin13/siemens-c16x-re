// FUN_0b1c22 @ 0b1c22  (70 bytes)

void FUN_0b1c22(short param_1)

{
  param_1 = param_1 * 0xc;
  *(undefined1 *)(uint3)(ushort)((short)&DAT_00f69f + param_1) = 0;
  *(undefined1 *)(uint3)(ushort)((short)&DAT_00f69e + param_1) = 0xff;
  *(undefined2 *)(uint3)(ushort)((short)&DAT_00f6a2 + param_1) = 0;
  *(undefined2 *)(uint3)(ushort)((short)&DAT_00f6a0 + param_1) = 0x1fe0;
  *(undefined1 *)(uint3)(ushort)((short)&DAT_00f699 + param_1) = 0;
  *(undefined1 *)(uint3)(ushort)((short)&DAT_00f698 + param_1) = 0xff;
  *(undefined2 *)(uint3)(ushort)((short)&DAT_00f69c + param_1) = 0;
  *(undefined2 *)(uint3)(ushort)((short)&DAT_00f69a + param_1) = 0x1fe0;
  return;
}


/* ---- disassembly ----
0b1c22  mov r13,#0xf698
0b1c26  mov r4,r12
0b1c28  shl r4,#0x2
0b1c2a  sub r4,r12
0b1c2c  shl r4,#0x2
0b1c2e  add r13,r4
0b1c30  movb RL4,#0x0
0b1c32  movb [r13+#0x7],RL4
0b1c36  movb RL4,#0xff
0b1c3a  movb [r13+#0x6],RL4
0b1c3e  mov r4,#0x0
0b1c40  mov [r13+#0xa],r4
0b1c44  mov r4,#0x1fe0
0b1c48  mov [r13+#0x8],r4
0b1c4c  movb RL4,#0x0
0b1c4e  movb [r13+#0x1],RL4
0b1c52  movb RL4,#0xff
0b1c56  movb [r13],RL4
0b1c58  mov r4,#0x0
0b1c5a  mov [r13+#0x4],r4
0b1c5e  mov r4,#0x1fe0
0b1c62  mov [r13+#0x2],r4
0b1c66  rets
*/
