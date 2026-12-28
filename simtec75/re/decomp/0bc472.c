// cam_adapt_reset_a @ 0bc472  (24 bytes)

/* per cam struct (0xD676): sets +0xa1 = +0xa0 = 1 and +0x94 = 0xFFFF */

void cam_adapt_reset_a(void)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  *(undefined1 *)((uint3)(v_cam_struct_ptr + 0xa1U & 0x3fff) + 0x70000) = 1;
  *(undefined1 *)((uint3)(sVar1 + 0xa0U & 0x3fff) + 0x70000) = 1;
  *(undefined2 *)((uint3)(sVar1 + 0x94U & 0x3fff) + 0x70000) = 0xffff;
  return;
}


/* ---- disassembly ----
0bc472  mov r12,0xd676
0bc476  movb RL1,#0x1
0bc478  movb [r12+#0xa1],RL1
0bc47c  movb [r12+#0xa0],RL1
0bc480  mov r13,#0xffff
0bc484  mov [r12+#0x94],r13
0bc488  rets
*/
