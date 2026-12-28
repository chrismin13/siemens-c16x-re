// cam_struct_stop @ 0bcb2a  (32 bytes)

/* engine stop: zeroes struct +0x1b/+0x1c/+0x1d, timer 0xF668, and clears FD4E.7/.8/.10/.11 */

void cam_struct_stop(void)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  *(undefined1 *)((uint3)(v_cam_struct_ptr + 0x1cU & 0x3fff) + 0x70000) = 0;
  DAT_00f668 = 0;
  v_idle_cl_flags = v_idle_cl_flags & 0xf67f;
  *(undefined1 *)((uint3)(sVar1 + 0x1dU & 0x3fff) + 0x70000) = 0;
  v_idle_cl_flags = v_idle_cl_flags & 0xfbff;
  *(undefined1 *)((uint3)(sVar1 + 0x1bU & 0x3fff) + 0x70000) = 0;
  return;
}


/* ---- disassembly ----
0bcb2a  mov r12,0xd676
0bcb2e  movb RL1,#0x0
0bcb30  movb [r12+#0x1c],RL1
0bcb34  bclr 0xfd4e.0xb
0bcb36  mov 0xf668,0xff1c
0bcb3a  bclr 0xfd4e.0x8
0bcb3c  bclr 0xfd4e.0x7
0bcb3e  movb [r12+#0x1d],RL1
0bcb42  bclr 0xfd4e.0xa
0bcb44  movb [r12+#0x1b],RL1
0bcb48  rets
*/
