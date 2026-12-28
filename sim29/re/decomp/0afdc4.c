// FUN_0afdc4 @ 0afdc4  (118 bytes)

void FUN_0afdc4(ushort param_1)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  undefined2 uVar4;
  
  sVar3 = (param_1 & 0xff) * 10;
  sVar1 = *(short *)(uint3)(ushort)((short)&DAT_00c3ec + sVar3);
  if ((*(ushort *)(uint3)(sVar1 * 10 + 0x631e) & 0xf) != 3) {
    uVar2 = (short)&DAT_00c3ee + sVar3;
    *(ushort *)(uint3)uVar2 =
         *(ushort *)(uint3)uVar2 & 0xffe1 |
         (*(ushort *)(uint3)*(ushort *)(uint3)(sVar1 * 10 + 0x631c) & 0xf) << 1;
    return;
  }
  if (sVar1 == 0x79) {
    uVar4 = DAT_00c886;
    DAT_00c650 = uVar4;
    return;
  }
  if (sVar1 == 0x7a) {
    uVar4 = DAT_00c888;
    DAT_00c652 = uVar4;
    return;
  }
  if (sVar1 == 0x7b) {
    uVar4 = DAT_00c88a;
    DAT_00c654 = uVar4;
  }
  return;
}


/* ---- disassembly ----
0afdc4  mov r4,r12
0afdc6  movbz r4,RL4
0afdc8  mov r15,r4
0afdca  shl r15,#0x2
0afdcc  add r15,r4
0afdce  shl r15,#0x1
0afdd0  mov r13,[r15+#0xc3ec]
0afdd4  mov r14,r13
0afdd6  shl r14,#0x2
0afdd8  add r14,r13
0afdda  shl r14,#0x1
0afddc  mov r4,[r14+#0x631e]
0afde0  and r4,#0xf
0afde4  cmp r4,#0x3
0afde6  jmpr cc_EQ,0x0afe0a
0afde8  mov r4,[r14+#0x631c]
0afdec  mov r5,[r4]
0afdee  and r5,#0xf
0afdf2  mov r4,#0xc3ee
0afdf6  add r4,r15
0afdf8  and r5,#0xf
0afdfc  shl r5,#0x1
0afdfe  mov r2,[r4]
0afe00  and r2,#0xffe1
0afe04  or r2,r5
0afe06  mov [r4],r2
0afe08  rets
0afe0a  LAB_0afe0a: cmp r13,#0x79
0afe0e  jmpr cc_NE,0x0afe1a
0afe10  mov r4,0xc886
0afe14  mov 0xc650,r4
0afe18  rets
0afe1a  LAB_0afe1a: cmp r13,#0x7a
0afe1e  jmpr cc_NE,0x0afe2a
0afe20  mov r4,0xc888
0afe24  mov 0xc652,r4
0afe28  rets
0afe2a  LAB_0afe2a: cmp r13,#0x7b
0afe2e  jmpr cc_NE,0x0afe38
0afe30  mov r4,0xc88a
0afe34  mov 0xc654,r4
0afe38  LAB_0afe38: rets
*/
