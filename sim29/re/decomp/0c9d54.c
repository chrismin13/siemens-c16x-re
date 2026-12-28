// FUN_0c9d54 @ 0c9d54  (68 bytes)

void FUN_0c9d54(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  byte bVar4;
  
  bVar4 = 0;
  do {
    sVar1 = (ushort)bVar4 * 2;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00c344 + sVar1) = 0;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00c348 + sVar1) = 0;
    sVar2 = (ushort)bVar4 * 4;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00d128 + sVar2) = 0;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00d12a + sVar2) = 0;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00d130 + sVar2) = 0;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00d132 + sVar2) = 0;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00c34c + sVar1) = 0;
    bVar4 = bVar4 + 1;
  } while (bVar4 < 2);
  uVar3 = DAT_00fdf6;
  DAT_00fdf6 = uVar3 & 0xf7ff;
  uVar3 = DAT_00fdf6;
  DAT_00fdf6 = uVar3 & 0xefff;
  DAT_00c350 = 0;
  DAT_00c352 = 0;
  return;
}


/* ---- disassembly ----
0c9d54  mov [-r0],r6
0c9d56  movb RL6,#0x0
0c9d58  LAB_0c9d58: mov r4,#0x0
0c9d5a  movbz r13,RL6
0c9d5c  shl r13,#0x1
0c9d5e  mov [r13+#0xc344],r4
0c9d62  mov [r13+#0xc348],r4
0c9d66  mov r5,#0x0
0c9d68  movbz r12,RL6
0c9d6a  shl r12,#0x2
0c9d6c  mov [r12+#0xd128],r4
0c9d70  mov [r12+#0xd12a],r5
0c9d74  mov [r12+#0xd130],r4
0c9d78  mov [r12+#0xd132],r5
0c9d7c  mov [r13+#0xc34c],r4
0c9d80  addb RL6,#0x1
0c9d82  movbz r4,RL6
0c9d84  cmp r4,#0x1
0c9d86  jmpr cc_SLE,0x0c9d58
0c9d88  bclr 0xfdf6.0xb
0c9d8a  bclr 0xfdf6.0xc
0c9d8c  mov 0xc350,0xff1c
0c9d90  mov 0xc352,0xff1c
0c9d94  mov r6,[r0+]
0c9d96  rets
*/
