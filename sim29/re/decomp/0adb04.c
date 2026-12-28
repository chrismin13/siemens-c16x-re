// FUN_0adb04 @ 0adb04  (58 bytes)

void FUN_0adb04(void)

{
  short sVar1;
  byte bVar2;
  
  for (bVar2 = 0; bVar2 < DAT_00f3e9; bVar2 = bVar2 + 1) {
    sVar1 = (ushort)bVar2 * 0x18;
    if (*(short *)(uint3)(sVar1 + 0x6038U) == 0) {
      *(undefined2 *)(uint3)*(ushort *)(uint3)(sVar1 + 0x6036) = 0;
    }
    else {
      *(undefined2 *)(uint3)*(ushort *)(uint3)(sVar1 + 0x6038U) =
           *(undefined2 *)(uint3)*(ushort *)(uint3)(sVar1 + 0x6036);
    }
  }
  return;
}


/* ---- disassembly ----
0adb04  mov [-r0],r6
0adb06  movb RL6,#0x0
0adb08  jmpr cc_UC,0x0adb34
0adb0a  LAB_0adb0a: mov r13,#0x6038
0adb0e  movbz r4,RL6
0adb10  mov r12,r4
0adb12  shl r12,#0x2
0adb14  sub r12,r4
0adb16  shl r12,#0x3
0adb18  add r13,r12
0adb1a  mov r4,[r13]
0adb1c  cmp r4,#0x0
0adb1e  jmpr cc_NE,0x0adb2a
0adb20  mov r4,#0x0
0adb22  mov r5,[r12+#0x6036]
0adb26  mov [r5],r4
0adb28  jmpr cc_UC,0x0adb32
0adb2a  LAB_0adb2a: mov r4,[r12+#0x6036]
0adb2e  mov r5,[r13]
0adb30  mov [r5],[r4]
0adb32  LAB_0adb32: addb RL6,#0x1
0adb34  LAB_0adb34: cmpb RL6,0xf3e9
0adb38  jmpr cc_C,0x0adb0a
0adb3a  mov r6,[r0+]
0adb3c  rets
*/
