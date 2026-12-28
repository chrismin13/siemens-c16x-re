// cam_struct_init_b @ 0bcb4a  (70 bytes)

/* binds NVM park ptrs +0x08 (0xD3EE/0xD3F2) and +0x0e (0xD3F0/0xD3F4); seeds park [+0x08]+1 to
   nominal park and zeroes [+0x0e] */

void cam_struct_init_b(ushort *param_1)

{
  short sVar1;
  
  sVar1 = v_cam_struct_ptr;
  if (v_cam_struct_ptr == -0x2bf4) {
    uRam071414 = 0xd3ee;
    uRam07141a = 0xd3f0;
  }
  if (v_cam_struct_ptr == -0x2ac0) {
    uRam071548 = 0xd3f2;
    uRam07154e = 0xd3f4;
  }
  *(undefined1 *)
   ((uint3)(*(short *)((uint3)(v_cam_struct_ptr + 8U & 0x3fff) + 0x70000) + 1U & 0x3fff) + 0x70000)
       = *(undefined1 *)((uint3)(*param_1 & 0x3fff) + 0x70000);
  *(undefined2 *)((uint3)(*(ushort *)((uint3)(sVar1 + 0xeU & 0x3fff) + 0x70000) & 0x3fff) + 0x70000)
       = 0;
  return;
}


/* ---- disassembly ----
0bcb4a  mov r13,0xd676
0bcb4e  cmp r13,#0xd40c
0bcb52  jmpr cc_NE,0x0bcb64
0bcb54  mov r14,#0xd3ee
0bcb58  mov [r13+#0x8],r14
0bcb5c  mov r14,#0xd3f0
0bcb60  mov [r13+#0xe],r14
0bcb64  LAB_0bcb64: cmp r13,#0xd540
0bcb68  jmpr cc_NE,0x0bcb7a
0bcb6a  mov r14,#0xd3f2
0bcb6e  mov [r13+#0x8],r14
0bcb72  mov r14,#0xd3f4
0bcb76  mov [r13+#0xe],r14
0bcb7a  LAB_0bcb7a: mov r12,[r12]
0bcb7c  movb RL1,[r12]
0bcb7e  mov r12,[r13+#0x8]
0bcb82  movb [r12+#0x1],RL1
0bcb86  mov r12,#0x0
0bcb88  mov r14,[r13+#0xe]
0bcb8c  mov [r14],r12
0bcb8e  rets
*/
