// FUN_0c2d42 @ 0c2d42  (130 bytes)

void FUN_0c2d42(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = DAT_00fd48;
  if ((uVar2 & 8) == 0) {
    uVar2 = (short)&DAT_00ce04 + (ushort)DAT_00f429 * 2;
    bVar1 = DAT_001adf;
    if ((ushort)*(byte *)(uint3)(DAT_00f429 + 0xe1ff) <=
        (*(ushort *)(uint3)uVar2 >> 8) + (ushort)DAT_001ae5) {
      bVar1 = DAT_001ae1;
    }
    uVar3 = FUN_098580(*(undefined2 *)(uint3)uVar2,
                       (ushort)*(byte *)(uint3)(DAT_00f429 + 0xe1ff) << 8,(ushort)bVar1 << 8);
    *(undefined2 *)(uint3)((short)&DAT_00ce04 + (ushort)DAT_00f429 * 2) = uVar3;
  }
  else {
    uVar3 = FUN_09854e(*(undefined2 *)(uint3)((short)&DAT_00ce04 + (ushort)DAT_00f429 * 2),
                       (ushort)DAT_001ae3 * 0x101);
    *(undefined2 *)(uint3)((short)&DAT_00ce04 + (ushort)DAT_00f429 * 2) = uVar3;
  }
  return;
}


/* ---- disassembly ----
0c2d42  mov [-r0],r9
0c2d44  mov [-r0],r7
0c2d46  mov [-r0],r6
0c2d48  jnb 0xfd48.0x3,0x0c2d70
0c2d4c  movbz r4,0xf429
0c2d50  shl r4,#0x1
0c2d52  mov r12,[r4+#0xce04]
0c2d56  movbz r4,0x1ae3
0c2d5a  mov r13,r4
0c2d5c  shl r13,#0x8
0c2d5e  add r13,r4
0c2d60  calls 0x09854e
0c2d64  movbz r5,0xf429
0c2d68  shl r5,#0x1
0c2d6a  mov [r5+#0xce04],r4
0c2d6e  jmpr cc_UC,0x0c2dbc
0c2d70  LAB_0c2d70: mov r6,#0xe1ff
0c2d74  movbz r4,0xf429
0c2d78  add r6,r4
0c2d7a  movb RL4,[r6]
0c2d7c  movbz r4,RL4
0c2d7e  mov r7,#0xce04
0c2d82  movbz r5,0xf429
0c2d86  shl r5,#0x1
0c2d88  add r7,r5
0c2d8a  mov r5,[r7]
0c2d8c  shr r5,#0x8
0c2d8e  movbz r2,0x1ae5
0c2d92  add r5,r2
0c2d94  cmp r4,r5
0c2d96  jmpr cc_ULE,0x0c2d9e
0c2d98  movbz r9,0x1adf
0c2d9c  jmpr cc_UC,0x0c2da2
0c2d9e  LAB_0c2d9e: movbz r9,0x1ae1
0c2da2  LAB_0c2da2: mov r12,[r7]
0c2da4  movb RL4,[r6]
0c2da6  movbz r13,RL4
0c2da8  shl r13,#0x8
0c2daa  mov r14,r9
0c2dac  shl r14,#0x8
0c2dae  calls 0x098580
0c2db2  movbz r5,0xf429
0c2db6  shl r5,#0x1
0c2db8  mov [r5+#0xce04],r4
0c2dbc  LAB_0c2dbc: mov r6,[r0+]
0c2dbe  mov r7,[r0+]
0c2dc0  mov r9,[r0+]
0c2dc2  ret
*/
