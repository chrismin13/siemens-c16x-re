// cam_adapt_reset_b @ 0bc48a  (38 bytes)

/* per cam struct (0xD676): sets +0xa1 = +0xa0 = 1, +0x94 = 0xFFFF, zeroes +0x98/+0x9c/+0x9e */

void cam_adapt_reset_b(void)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  *(undefined1 *)((uint3)(v_cam_struct_ptr + 0xa1U & 0x3fff) + 0x70000) = 1;
  *(undefined1 *)((uint3)(sVar1 + 0xa0U & 0x3fff) + 0x70000) = 1;
  *(undefined2 *)((uint3)(sVar1 + 0x9cU & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x98U & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x94U & 0x3fff) + 0x70000) = 0xffff;
  *(undefined2 *)((uint3)(sVar1 + 0x9eU & 0x3fff) + 0x70000) = 0;
  return;
}


/* ---- disassembly ----
0bc48a  mov r12,0xd676
0bc48e  movb RL1,#0x1
0bc490  movb [r12+#0xa1],RL1
0bc494  movb [r12+#0xa0],RL1
0bc498  mov r13,#0x0
0bc49a  mov [r12+#0x9c],r13
0bc49e  mov [r12+#0x98],r13
0bc4a2  mov r14,#0xffff
0bc4a6  mov [r12+#0x94],r14
0bc4aa  mov [r12+#0x9e],r13
0bc4ae  rets
*/
