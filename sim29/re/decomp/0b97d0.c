// FUN_0b97d0 @ 0b97d0  (162 bytes)

void FUN_0b97d0(ushort param_1)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  
  sVar6 = DAT_00cdac;
  sVar5 = DAT_00cdaa;
  if (sVar6 == (short)&DAT_00cb7e) {
    Ram00cb88 = 0xc31e;
    Ram00cb8e = 0xc320;
    uVar3 = DAT_00c320;
    Ram00cb90 = uVar3;
  }
  if (sVar6 == (short)&DAT_00cc94) {
    Ram00cc9e = 0xc322;
    Ram00cca4 = 0xc324;
    sVar4 = DAT_00c324;
    Ram00cca6 = -sVar4;
  }
  *(undefined1 *)(uint3)(sVar6 + 0x1e) = 0;
  uVar2 = sVar6 + 0xe;
  *(ushort *)(uint3)uVar2 =
       (ushort)*(byte *)(uint3)*(ushort *)(uint3)param_1 -
       (ushort)*(byte *)(uint3)(*(short *)(uint3)(sVar6 + 10) + 1);
  if (sVar5 == (short)&DAT_00cc6c) {
    *(undefined2 *)(uint3)(sVar6 + 0xc) = *(undefined2 *)(uint3)uVar2;
  }
  if (sVar5 == (short)&DAT_00cd82) {
    *(short *)(uint3)(sVar6 + 0xc) = -*(short *)(uint3)uVar2;
  }
  uVar1 = *(undefined1 *)(uint3)*(ushort *)(uint3)param_1;
  *(undefined1 *)(uint3)(sVar5 + 0x25) = uVar1;
  *(undefined1 *)(uint3)(sVar5 + 0x24) = uVar1;
  *(undefined1 *)(uint3)(sVar6 + 0x17) = uVar1;
  *(undefined1 *)(uint3)(sVar6 + 0x16) = uVar1;
  *(undefined1 *)(uint3)(sVar6 + 0x14) = uVar1;
  DAT_00e19c = 0x40;
  return;
}


/* ---- disassembly ----
0b97d0  mov r14,0xcdac
0b97d4  mov r13,0xcdaa
0b97d8  cmp r14,#0xcb7e
0b97dc  jmpr cc_NE,0x0b97f6
0b97de  mov r4,#0xc31e
0b97e2  mov [r14+#0xa],r4
0b97e6  mov r4,#0xc320
0b97ea  mov [r14+#0x10],r4
0b97ee  mov r4,0xc320
0b97f2  mov [r14+#0x12],r4
0b97f6  LAB_0b97f6: cmp r14,#0xcc94
0b97fa  jmpr cc_NE,0x0b9816
0b97fc  mov r4,#0xc322
0b9800  mov [r14+#0xa],r4
0b9804  mov r4,#0xc324
0b9808  mov [r14+#0x10],r4
0b980c  mov r4,0xc324
0b9810  neg r4
0b9812  mov [r14+#0x12],r4
0b9816  LAB_0b9816: movb RL4,#0x0
0b9818  movb [r14+#0x1e],RL4
0b981c  mov r4,[r14+#0xa]
0b9820  movb RL5,[r4+#0x1]
0b9824  movbz r4,RL5
0b9826  mov r5,[r12]
0b9828  movb RL3,[r5]
0b982a  movbz r5,RL3
0b982c  sub r5,r4
0b982e  mov r15,r14
0b9830  add r15,#0xe
0b9834  mov [r15],r5
0b9836  cmp r13,#0xcc6c
0b983a  jmpr cc_NE,0x0b9842
0b983c  mov r4,[r15]
0b983e  mov [r14+#0xc],r4
0b9842  LAB_0b9842: cmp r13,#0xcd82
0b9846  jmpr cc_NE,0x0b9850
0b9848  mov r4,[r15]
0b984a  neg r4
0b984c  mov [r14+#0xc],r4
0b9850  LAB_0b9850: mov r4,[r12]
0b9852  movb RL5,[r4]
0b9854  movb [r13+#0x25],RL5
0b9858  movb [r13+#0x24],RL5
0b985c  movb [r14+#0x17],RL5
0b9860  movb [r14+#0x16],RL5
0b9864  movb [r14+#0x14],RL5
0b9868  movb RL4,#0x40
0b986c  movb 0xe19c,RL4
0b9870  rets
*/
