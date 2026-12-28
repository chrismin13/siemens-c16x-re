// FUN_0b989c @ 0b989c  (70 bytes)

void FUN_0b989c(ushort param_1)

{
  short sVar1;
  
  sVar1 = DAT_00cdac;
  if (sVar1 == (short)&DAT_00cb7e) {
    Ram00cb88 = 0xc31e;
    Ram00cb8e = 0xc320;
  }
  if (sVar1 == (short)&DAT_00cc94) {
    Ram00cc9e = 0xc322;
    Ram00cca4 = 0xc324;
  }
  *(undefined1 *)(uint3)(*(short *)(uint3)(sVar1 + 10) + 1) =
       *(undefined1 *)(uint3)*(ushort *)(uint3)param_1;
  *(undefined2 *)(uint3)*(ushort *)(uint3)(sVar1 + 0x10) = 0;
  return;
}


/* ---- disassembly ----
0b989c  mov r13,0xcdac
0b98a0  cmp r13,#0xcb7e
0b98a4  jmpr cc_NE,0x0b98b6
0b98a6  mov r4,#0xc31e
0b98aa  mov [r13+#0xa],r4
0b98ae  mov r4,#0xc320
0b98b2  mov [r13+#0x10],r4
0b98b6  LAB_0b98b6: cmp r13,#0xcc94
0b98ba  jmpr cc_NE,0x0b98cc
0b98bc  mov r4,#0xc322
0b98c0  mov [r13+#0xa],r4
0b98c4  mov r4,#0xc324
0b98c8  mov [r13+#0x10],r4
0b98cc  LAB_0b98cc: mov r4,[r12]
0b98ce  movb RL5,[r4]
0b98d0  mov r4,[r13+#0xa]
0b98d4  movb [r4+#0x1],RL5
0b98d8  mov r4,#0x0
0b98da  mov r5,[r13+#0x10]
0b98de  mov [r5],r4
0b98e0  rets
*/
