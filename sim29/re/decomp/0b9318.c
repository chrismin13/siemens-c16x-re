// cam_hold_adapt_nvm_clear @ 0b9318  (64 bytes)

/* NVM clear: binds bank hold-duty table ptr (+0xBE -> 0xC2DE in / 0xC2FE ex) and seeds 16 words to
   0x8000 (50%) */

void cam_hold_adapt_nvm_clear(void)

{
  short sVar1;
  byte bVar2;
  
  sVar1 = v_cam_struct_ptr;
  if (sVar1 == -0x3482) {
    uRam0f0c3c = 0xc2de;
  }
  if (sVar1 == -0x336c) {
    uRam0f0d52 = 0xc2fe;
  }
  bVar2 = 0;
  do {
    *(undefined2 *)
     ((uint3)(*(short *)((uint3)(sVar1 + 0xbeU & 0x3fff) + 0xf0000) + (ushort)bVar2 * 2 & 0x3fff) +
     0xf0000) = 0x8000;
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
