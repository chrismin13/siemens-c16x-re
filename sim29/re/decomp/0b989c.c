// cam_park_nvm_clear @ 0b989c  (70 bytes)

/* NVM clear: re-binds park pointers (0xC31E..0xC324), resets stored park byte to cal park and
   offset word to 0 */

void cam_park_nvm_clear(ushort param_1)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  if (sVar1 == -0x3482) {
    uRam0f0b88 = 0xc31e;
    uRam0f0b8e = 0xc320;
  }
  if (sVar1 == -0x336c) {
    uRam0f0c9e = 0xc322;
    uRam0f0ca4 = 0xc324;
  }
  *(undefined1 *)
   ((uint3)(*(short *)((uint3)(sVar1 + 10U & 0x3fff) + 0xf0000) + 1U & 0x3fff) + 0xf0000) =
       *(undefined1 *)((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000)
  ;
  *(undefined2 *)
   ((uint3)(*(ushort *)((uint3)(sVar1 + 0x10U & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) = 0;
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
