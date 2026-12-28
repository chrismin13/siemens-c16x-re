// FUN_0bcf58 @ 0bcf58  (86 bytes)

void FUN_0bcf58(void)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  
  sVar2 = DAT_00cdac;
  sVar1 = DAT_00cdaa;
  if (sVar1 == (short)&DAT_00cc6c) {
    uVar3 = FUN_0989e8((ushort)*(byte *)(uint3)(sVar2 + 0x14) - (ushort)DAT_001864,(short)&PECC5,
                       0x1c7);
    *(undefined2 *)(uint3)(sVar2 + 8) = uVar3;
  }
  if (sVar1 == (short)&DAT_00cd82) {
    uVar3 = FUN_0989e8((ushort)DAT_001863 - (ushort)*(byte *)(uint3)(sVar2 + 0x14),(short)&PECC5,
                       0x1c7);
    *(undefined2 *)(uint3)(sVar2 + 8) = uVar3;
  }
  return;
}


/* ---- disassembly ----
0bcf58  mov [-r0],r9
0bcf5a  mov [-r0],r8
0bcf5c  mov r8,0xcdac
0bcf60  mov r9,0xcdaa
0bcf64  cmp r9,#0xcc6c
0bcf68  jmpr cc_NE,0x0bcf86
0bcf6a  movb RL4,[r8+#0x14]
0bcf6e  movbz r12,RL4
0bcf70  movbz r4,0x1864
0bcf74  sub r12,r4
0bcf76  mov r13,#0xfeca
0bcf7a  mov r14,#0x1c7
0bcf7e  calls 0x0989e8
0bcf82  mov [r8+#0x8],r4
0bcf86  LAB_0bcf86: cmp r9,#0xcd82
0bcf8a  jmpr cc_NE,0x0bcfa8
0bcf8c  movb RL4,[r8+#0x14]
0bcf90  movbz r4,RL4
0bcf92  movbz r12,0x1863
0bcf96  sub r12,r4
0bcf98  mov r13,#0xfeca
0bcf9c  mov r14,#0x1c7
0bcfa0  calls 0x0989e8
0bcfa4  mov [r8+#0x8],r4
0bcfa8  LAB_0bcfa8: mov r8,[r0+]
0bcfaa  mov r9,[r0+]
0bcfac  rets
*/
