// FUN_0b9318 @ 0b9318  (64 bytes)

void FUN_0b9318(void)

{
  short sVar1;
  byte bVar2;
  
  sVar1 = DAT_00cdac;
  if (sVar1 == (short)&DAT_00cb7e) {
    Ram00cc3c = 0xc2de;
  }
  if (sVar1 == (short)&DAT_00cc94) {
    Ram00cd52 = 0xc2fe;
  }
  bVar2 = 0;
  do {
    *(undefined2 *)(uint3)(*(short *)(uint3)(sVar1 + 0xbe) + (ushort)bVar2 * 2) = 0x8000;
    bVar2 = bVar2 + 1;
  } while (bVar2 < 0x10);
  return;
}


/* ---- disassembly ----
0b9318  mov [-r0],r6
0b931a  mov r12,0xcdac
0b931e  cmp r12,#0xcb7e
0b9322  jmpr cc_NE,0x0b932c
0b9324  mov r4,#0xc2de
0b9328  mov [r12+#0xbe],r4
0b932c  LAB_0b932c: cmp r12,#0xcc94
0b9330  jmpr cc_NE,0x0b933a
0b9332  mov r4,#0xc2fe
0b9336  mov [r12+#0xbe],r4
0b933a  LAB_0b933a: movb RL6,#0x0
0b933c  LAB_0b933c: mov r4,#0x8000
0b9340  mov r5,[r12+#0xbe]
0b9344  movbz r2,RL6
0b9346  shl r2,#0x1
0b9348  add r5,r2
0b934a  mov [r5],r4
0b934c  addb RL6,#0x1
0b934e  cmpb RL6,#0x10
0b9352  jmpr cc_C,0x0b933c
0b9354  mov r6,[r0+]
0b9356  rets
*/
