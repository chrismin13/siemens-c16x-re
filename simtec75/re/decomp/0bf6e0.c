// cam_vel_state_reset @ 0bf6e0  (34 bytes)

/* clear cam velocity (+0xF4, param+0x36), sample count (+0x3A) and seed prev angle */

void cam_vel_state_reset(undefined1 param_1)

{
  short sVar1;
  
  sVar1 = v_cam_param_ptr;
  *(undefined2 *)((uint3)(v_cam_struct_ptr + 0xf4U & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(sVar1 + 0x36U & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(sVar1 + 0x3aU & 0x3fff) + 0x70000) = 0;
  cam_vel_pos_seed(param_1);
  return;
}


/* ---- disassembly ----
0bf6e0  mov r14,0xd676
0bf6e4  mov r13,0xd674
0bf6e8  mov r15,#0x0
0bf6ea  mov [r14+#0xf4],r15
0bf6ee  mov [r13+#0x36],r15
0bf6f2  movb RL1,#0x0
0bf6f4  movb [r13+#0x3a],RL1
0bf6f8  mov r2,r12
0bf6fa  movbz r12,RL2
0bf6fc  calls 0x0bf6c8
0bf700  rets
*/
