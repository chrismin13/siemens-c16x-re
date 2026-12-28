// FUN_0c2242 @ 0c2242  (130 bytes)

void FUN_0c2242(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = DAT_00fd46;
  if ((uVar2 & 0x800) == 0) {
    uVar2 = (short)&DAT_00ce04 + (ushort)DAT_00f429 * 2;
    bVar1 = DAT_001ade;
    if ((ushort)*(byte *)(uint3)(DAT_00f429 + 0xe1ff) <=
        (*(ushort *)(uint3)uVar2 >> 8) + (ushort)DAT_001ae4) {
      bVar1 = DAT_001ae0;
    }
    uVar3 = FUN_098580(*(undefined2 *)(uint3)uVar2,
                       (ushort)*(byte *)(uint3)(DAT_00f429 + 0xe1ff) << 8,(ushort)bVar1 << 8);
    *(undefined2 *)(uint3)((short)&DAT_00ce04 + (ushort)DAT_00f429 * 2) = uVar3;
  }
  else {
    uVar3 = FUN_09854e(*(undefined2 *)(uint3)((short)&DAT_00ce04 + (ushort)DAT_00f429 * 2),
                       (ushort)DAT_001ae2 * 0x101);
    *(undefined2 *)(uint3)((short)&DAT_00ce04 + (ushort)DAT_00f429 * 2) = uVar3;
  }
  return;
}


/* ---- disassembly ----
0c2242  mov [-r0],r9
0c2244  mov [-r0],r7
0c2246  mov [-r0],r6
0c2248  jnb 0xfd46.0xb,0x0c2270
0c224c  movbz r4,0xf429
0c2250  shl r4,#0x1
0c2252  mov r12,[r4+#0xce04]
0c2256  movbz r4,0x1ae2
0c225a  mov r13,r4
0c225c  shl r13,#0x8
0c225e  add r13,r4
0c2260  calls 0x09854e
0c2264  movbz r5,0xf429
0c2268  shl r5,#0x1
0c226a  mov [r5+#0xce04],r4
0c226e  jmpr cc_UC,0x0c22bc
0c2270  LAB_0c2270: mov r6,#0xe1ff
0c2274  movbz r4,0xf429
0c2278  add r6,r4
0c227a  movb RL4,[r6]
0c227c  movbz r4,RL4
0c227e  mov r7,#0xce04
0c2282  movbz r5,0xf429
0c2286  shl r5,#0x1
0c2288  add r7,r5
0c228a  mov r5,[r7]
0c228c  shr r5,#0x8
0c228e  movbz r2,0x1ae4
0c2292  add r5,r2
0c2294  cmp r4,r5
0c2296  jmpr cc_ULE,0x0c229e
0c2298  movbz r9,0x1ade
0c229c  jmpr cc_UC,0x0c22a2
0c229e  LAB_0c229e: movbz r9,0x1ae0
0c22a2  LAB_0c22a2: mov r12,[r7]
0c22a4  movb RL4,[r6]
0c22a6  movbz r13,RL4
0c22a8  shl r13,#0x8
0c22aa  mov r14,r9
0c22ac  shl r14,#0x8
0c22ae  calls 0x098580
0c22b2  movbz r5,0xf429
0c22b6  shl r5,#0x1
0c22b8  mov [r5+#0xce04],r4
0c22bc  LAB_0c22bc: mov r6,[r0+]
0c22be  mov r7,[r0+]
0c22c0  mov r9,[r0+]
0c22c2  ret
*/
