// cam_adapt_rec_clr_b @ 0aa738  (16 bytes)

/* duplicate of 0aa728 called from cam_sys_stop (0c0ac4): zeroes struct +0x89 and +0x8a */

void cam_adapt_rec_clr_b(void)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  *(undefined1 *)((uint3)(v_cam_struct_ptr + 0x8aU & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(sVar1 + 0x89U & 0x3fff) + 0x70000) = 0;
  return;
}


/* ---- disassembly ----
0aa738  mov r12,0xd676
0aa73c  movb RL1,#0x0
0aa73e  movb [r12+#0x8a],RL1
0aa742  movb [r12+#0x89],RL1
0aa746  rets
*/
